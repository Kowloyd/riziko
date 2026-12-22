#include "Engine.h"

namespace mpx
{
Engine::Engine()
{
    auto add = [this] (int a, int b) { for (int i = a; i <= b; ++i) { auto& d = paramTable()[(size_t) i]; if (! d.isInt && ! d.isBool && d.choices.empty()) smoothIdx.push_back (i); } };
    add (P::masterVolume, P::masterTune); add (P::noiseLevel, P::fltBlend); add (P::fxOrder, P::mstOut);
    add (P::kOsc, P::kEnv - 1);
    playedAs.fill (-1);
}
void Engine::prepare (double sampleRate, int)
{
    fs = sampleRate; os = sampleRate < 80000 ? 2 : 1;                      // VCOs, sync/x-mod and filters run at >= 88 kHz
    seg = std::clamp ((int) std::lround (16 * sampleRate / 48000.0), 16, Voice::kMaxSeg);
    for (int i = 0; i < kNumVoices; ++i) voices[(size_t) i].prepare ((float) fs, os, i);
    fx.prepare ((float) fs); globalLfo.seed (99);
    for (auto& d : dc) d.prepare ((float) fs);
    serial = -1; snapNext = true; reset();
}
void Engine::reset()
{
    vm.reset(); arp.reset(); seq.reset(); fx.reset(); playedAs.fill (-1); sustain = false; chSustain.fill (false);
    for (auto& d : dec) d.reset();
    ctx.chBend.fill (0); ctx.chPressure.fill (0); ctx.chSlide.fill (0); ctx.polyAT.fill (0);
    ctx.bendRaw = ctx.modWheel = ctx.aftertouch = ctx.cc = ctx.seqMod = 0; ctx.expression = 1;
    pkL = pkR = 0; mcRunning = false; mcSeen = false; mcInterval = 0;
}
void Engine::smoothParams (int n)
{
    if (snapNext) { p = tgt; snapNext = false; vol = dbToGain (p[P::masterVolume]); return; }
    const float a = 1.f - std::exp (-(float) n / (0.005f * (float) fs));
    for (int i : smoothIdx) { auto& v = p[(size_t) i]; const float t = tgt[(size_t) i]; v += (t - v) * a; if (std::abs (t - v) < 1e-6f * (1.f + std::abs (t))) v = t; }
}

void Engine::keyOn (int note, float vel, int ch)
{
    const float c = p[P::velCurve]; vel = std::pow (vel, exp2f_fast (-c * 1.5f));
    const int out = std::clamp (note + (int) p[P::transpose] + 12 * (int) p[P::octaveShift], 0, 127);
    auto& slot = playedAs[(size_t) (ch * 128 + note)];
    auto& cnt = playCount[(size_t) (ch * 128 + note)];
    if (slot < 0) cnt = 0;
    while (slot >= 0 && slot != out) keyOff (note, ch);        // transposed since: release the old pitch first
    slot = (int8_t) out; if (cnt < 255) ++cnt;
    const NoteOn n { out, vel, ch, 15, false, false };
    if (useArp) arp.keyOn (n, latched(), tr.locked && p[P::arpSync] > 0.5f);
    if (useSeq) seq.keyOn (n, tr.locked && p[P::seqSync] > 0.5f);
    if (! useArp && ! useSeqNotes) vm.noteOn (n, p.data());
}
void Engine::keyOff (int note, int ch)
{
    auto& slot = playedAs[(size_t) (ch * 128 + note)];
    if (slot < 0) return;
    auto& cnt = playCount[(size_t) (ch * 128 + note)];
    const int out = slot; if (cnt <= 1) { slot = -1; cnt = 0; } else --cnt;
    if (useArp) arp.keyOff (out, latched());
    if (useSeq && ! (p[P::hold] > 0.5f || sustain)) seq.keyOff (out);
    vm.noteOff (out, ch, p.data());
}
void Engine::handleMidi (const MidiEvent& e, int offset)
{
    const int type = e.status & 0xF0, rawCh = e.status & 0x0F;
    const bool mpe = p[P::mpeOn] > 0.5f; const int ch = mpe ? rawCh : 0; const bool member = mpe && rawCh > 0;
    switch (type)
    {
        case 0x90: if (e.d2 > 0) { keyOn (e.d1, (float) e.d2 / 127.f, ch); break; } keyOff (e.d1, ch); break;
        case 0x80: keyOff (e.d1, ch); break;
        case 0xA0: ctx.polyAT[(size_t) std::clamp (e.d1 + (int) p[P::transpose] + 12 * (int) p[P::octaveShift], 0, 127)] = (float) e.d2 / 127.f; break;
        case 0xD0: (member ? ctx.chPressure[(size_t) rawCh] : ctx.aftertouch) = (float) e.d1 / 127.f; break;
        case 0xE0:
        {
            const int raw = (e.d1 | (e.d2 << 7)) - 8192; const float v = raw < 0 ? (float) raw / 8192.f : (float) raw / 8191.f;
            if (member) ctx.chBend[(size_t) rawCh] = v; else ctx.bendRaw = v;
            break;
        }
        case 0xB0:
        {
            const float v = (float) e.d2 / 127.f;
            if (e.d1 == (int) p[P::ccNumber]) ctx.cc = v;
            switch (e.d1)
            {
                case 1:  ctx.modWheel = v; break;
                case 11: ctx.expression = v; break;
                case 74: ctx.chSlide[(size_t) ch] = v; break;
                case 64:
                    sustain = e.d2 >= 64; vm.setSustain (sustain, p.data());
                    if (! sustain && ! latched()) { arp.dropLatched(); }
                    if (! sustain && p[P::hold] < 0.5f) updatePolicy (offset);
                    break;
                case 120: case 123:
                {
                    GenList l; arp.flush (l); seq.flush (l); dispatch (l, true, offset);
                    playedAs.fill (-1); arp.reset(); seq.reset(); sustain = false; vm.allNotesOff (e.d1 == 120); break;
                }
                case 121: ctx.modWheel = 0; ctx.bendRaw = 0; ctx.aftertouch = 0; ctx.expression = 1; ctx.polyAT.fill (0); break;
                default: break;
            }
            break;
        }
        case 0xF0:
            if (e.status == 0xF8)
            {
                if (mcSeen && mcSamplesSince > 0) { const double iv = mcSamplesSince; mcInterval = mcInterval <= 0 || std::abs (iv / mcInterval - 1) > 0.25 ? iv : mcInterval + 0.15 * (iv - mcInterval); }
                if (mcRunning) mcBeats = (double) ++mcTicks / 24.0;       // 24 ppqn, interpolated in between
                mcSeen = true; mcSamplesSince = 0;
            }
            else if (e.status == 0xFA) { mcRunning = true; mcTicks = -1; mcBeats = 0; mcSeen = false; }
            else if (e.status == 0xFB) { mcRunning = true; mcSeen = false; }
            else if (e.status == 0xFC) mcRunning = false;
            break;
        default: break;
    }
}
// Arp / sequencer interaction policy. Exactly one module may generate notes at a time.
void Engine::updatePolicy (int offset)
{
    const bool a = p[P::arpOn] > 0.5f, s = p[P::seqOn] > 0.5f; const auto pol = (SeqPolicy) (int) p[P::seqPolicy];
    const bool nArp = a && ! (s && pol == SeqPolicy::SeqWins), nSeq = s && ! (a && pol == SeqPolicy::ArpWins), nNotes = nSeq && ! nArp;
    const bool lat = latched();
    if (nArp != useArp || nSeq != useSeq || nNotes != useSeqNotes)
    {
        GenList l; if (nArp != useArp) arp.flush (l); if (nNotes != useSeqNotes) seq.flush (l);
        dispatch (l, true, offset);
        const bool wasDirect = ! useArp && ! useSeqNotes, nowDirect = ! nArp && ! nNotes;
        if (wasDirect && ! nowDirect) vm.allNotesOff (false);
        const bool startArp = nArp && ! useArp, startSeq = nSeq && ! useSeq;
        if (nArp != useArp) arp.reset();
        if (nSeq != useSeq) seq.reset();
        useArp = nArp; useSeq = nSeq; useSeqNotes = nNotes;
        for (int c = 0; c < 16; ++c)                          // hand keys that are physically down to the new owner
            for (int k = 0; k < 128; ++k)
                if (const int o = playedAs[(size_t) (c * 128 + k)]; o >= 0)
                {
                    const NoteOn n { o, 0.8f, c, 15, false, false };
                    if (startArp) arp.keyOn (n, lat, false);
                    if (startSeq) seq.keyOn (n, false);
                    if (nowDirect && ! wasDirect) vm.noteOn (n, p.data());
                }
    }
    if (wasLatched && ! lat)                                  // latch released: keep only keys that are down
    {
        GenList l; arp.dropLatched(); if (! arp.running()) arp.flush (l);
        bool any = false; for (auto v : playedAs) any |= v >= 0;
        if (! any) { seq.flush (l); if (useSeq) seq.reset(); }
        dispatch (l, true, offset);
    }
    wasLatched = lat;
}
void Engine::dispatch (const GenList& l, bool toMidi, int offset)
{
    for (auto& e : l)
    {
        if (e.on) vm.noteOn (e.n, p.data()); else vm.noteOff (e.n.note, e.n.channel, p.data());
        if (toMidi && ((useArp && p[P::arpMidiOut] > 0.5f) || (useSeqNotes && p[P::seqMidiOut] > 0.5f)))
            generated.push ({ offset, (uint8_t) ((e.on ? 0x90 : 0x80) | e.n.channel), (uint8_t) e.n.note, (uint8_t) (e.on ? std::clamp ((int) std::lround (e.n.vel * 127.f), 1, 127) : 0) });
    }
}
void Engine::setTransport (const Transport& host, int)
{
    tr = host;
    switch ((int) p[P::clockSource])
    {
        case 1:
            if (mcInterval > 0) tr.bpm = std::clamp (60.0 * fs / (mcInterval * 24.0), 20.0, 400.0);
            tr.playing = mcRunning; tr.ppq = mcBeats; break;
        case 2: tr.bpm = p[P::clockBpm]; tr.playing = false; break;
        default: break;
    }
    if (! (tr.bpm > 1.0)) tr.bpm = 120;
    tr.locked = tr.playing;
    if (tr.playing) beat = tr.ppq;
}

void Engine::renderSegment (float* l, float* r, int n)
{
    const int N = n * os;
    std::fill (bl.begin(), bl.begin() + N, 0.f); std::fill (br.begin(), br.begin() + N, 0.f);
    ctx.p = p.data(); ctx.bpm = (float) tr.bpm; ctx.beatPos = beat; ctx.bendSemis = ctx.bendRaw * p[P::bendRange];
    ctx.globalLfo = globalLfo.advance ((float) (n / fs), p.data() + P::lfo (3, 0), p.data() + P::kLfoUser, (float) tr.bpm, 0);
    ctx.seqMod = useSeq ? seq.modOut : 0;
    const Voice* newest = nullptr;
    for (auto& v : voices)
        if (v.active()) { v.render (bl.data(), br.data(), n, ctx); if (! newest || v.stamp > newest->stamp) newest = &v; }
    const float a = 1.f - std::exp (-(float) n / (0.01f * (float) fs));
    auto md = [&] (MDst d) { return newest ? newest->dests()[(size_t) d] : 0.f; };
    fxm.chorusMix += (md (MDst::ChorusMix) - fxm.chorusMix) * a; fxm.driveAmt += (md (MDst::DriveAmt) - fxm.driveAmt) * a;
    fxm.delayMix += (md (MDst::DelayMix) - fxm.delayMix) * a; fxm.delayFb += (md (MDst::DelayFb) - fxm.delayFb) * a; fxm.reverbMix += (md (MDst::ReverbMix) - fxm.reverbMix) * a;

    const float v1 = dbToGain (p[P::masterVolume]), dv = (v1 - vol) / (float) n;
    for (int i = 0; i < n; ++i)
    {
        float x, y;
        if (os == 2) { x = dec[0].down (bl[(size_t) (2 * i)], bl[(size_t) (2 * i + 1)]); y = dec[1].down (br[(size_t) (2 * i)], br[(size_t) (2 * i + 1)]); }
        else { x = bl[(size_t) i]; y = br[(size_t) i]; }
        vol += dv;
        l[i] = dc[0].process (x) * vol; r[i] = dc[1].process (y) * vol;
    }
    vol = v1;
    fx.process (l, r, n, p.data(), (float) tr.bpm, fxm);
    for (int i = 0; i < n; ++i)
    {
        if (! std::isfinite (l[i] + r[i])) { std::fill (l, l + n, 0.f); std::fill (r, r + n, 0.f); fx.reset(); break; }
        pkL = std::max (std::abs (l[i]), pkL); pkR = std::max (std::abs (r[i]), pkR);
    }
}

void Engine::process (const ParamBlock& target, const MidiEvent* ev, int numEv, const Transport& host, float* L, float* R, int n)
{
    tgt = target;
    for (size_t i = 0; i < tgt.size(); ++i)                   // discrete values switch at the block edge, continuous ones glide
        if (! std::isfinite (tgt[i])) tgt[i] = paramTable()[i].def;
    {
        ParamBlock keep = p; if (! snapNext) { p = tgt; for (int i : smoothIdx) p[(size_t) i] = keep[(size_t) i]; }
    }
    if (snapNext) smoothParams (n);
    generated.clear();
    if ((int) p[P::chSeed] != serial) { serial = (int) p[P::chSeed]; for (auto& v : voices) v.reseed (serial); }
    setTransport (host, n);
    updatePolicy (0); vm.sync (p.data());

    int pos = 0, e = 0;
    bool relocate = true;
    while (pos < n)
    {
        while (e < numEv && ev[e].offset <= pos) { handleMidi (ev[e], pos); ++e; if (p[P::clockSource] == 1.f) { setTransport (host, n); relocate = true; } }

        const double beatsPerSample = tr.bpm / 60.0 / fs;
        auto drive = [&] (StepClock& c, bool sync, int division, float rate, float swing)
        {
            const double div = divisionBeats (division);
            c.setRate (sync ? beatsPerSample / div : rate / fs, swing);
            return sync && tr.locked && relocate ? c.lock (beat / div) : false;
        };
        const bool jA = drive (arp.clock, p[P::arpSync] > 0.5f, (int) p[P::arpDivision], p[P::arpRate], p[P::arpSwing]);
        const bool jS = drive (seq.clock, p[P::seqSync] > 0.5f, (int) p[P::seqDivision], p[P::seqRate], p[P::seqSwing]);
        relocate = false;
        if (jA || jS) { GenList l; if (jA) arp.flush (l); if (jS) seq.flush (l); dispatch (l, true, pos); }

        int len = std::min (seg, n - pos);
        if (e < numEv) len = std::min (len, ev[e].offset - pos);
        // The sequencer fires first so the arpeggiator already sees its transposition.
        for (int guard = 0; guard < 8 && useSeq && seq.due (1) == 0; ++guard) { GenList l; seq.fire (p.data(), useSeqNotes, l); dispatch (l, true, pos); }
        for (int guard = 0; guard < 8 && useArp && arp.due (1) == 0; ++guard)
        { GenList l; arp.fire (p.data(), useSeq ? seq.transposeOut : 0, l); dispatch (l, true, pos); }
        if (useSeq) len = std::min (len, std::max (1, seq.due (len)));
        if (useArp) len = std::min (len, std::max (1, arp.due (len)));

        smoothParams (len);
        renderSegment (L + pos, R + pos, len);
        arp.clock.pos += arp.clock.inc * len; seq.clock.pos += seq.clock.inc * len;
        beat += beatsPerSample * len; mcSamplesSince += len; if (mcRunning) mcBeats += beatsPerSample * len;
        pos += len;
    }
    while (e < numEv) handleMidi (ev[e++], n - 1);

    // --- display -------------------------------------------------------------
    const float fall = std::exp (-(float) n / (0.3f * (float) fs));
    display.levelL = pkL; display.levelR = pkR; pkL *= fall; pkR *= fall; display.gr = fx.gainReduction;
    display.vcoMask = vm.ledMask(); int c = 0; for (auto& v : voices) c += v.active(); display.voices = c;
    display.arpStep = useArp && arp.running() ? arp.step : -1; display.seqStep = useSeq && seq.running() ? seq.step : -1;
    display.lfo = ctx.globalLfo; display.bpm = (float) tr.bpm;
    int cnt = 0;
    for (int k = 0; k < 128 && cnt < 4; ++k) { bool on = false; for (int ch = 0; ch < 16; ++ch) on |= playedAs[(size_t) (ch * 128 + k)] >= 0; if (on) display.heldNotes[(size_t) ++cnt] = k; }
    display.heldNotes[0] = cnt;
}
}
