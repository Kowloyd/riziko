#include "Voice.h"

namespace mpx
{
void Voice::prepare (float baseRate, int oversample, int index)
{
    baseFs = baseRate; os = oversample; fs = baseRate * (float) oversample; idx = index;
    reseed (81); reset();
}
void Voice::reseed (int serial)
{
    ch.seed (serial, idx);
    rng.seed ((uint32_t) (serial * 7 + idx)); noiseRng.seed ((uint32_t) (serial * 13 + idx + 100));
    for (int i = 0; i < 3; ++i) lfo[(size_t) i].seed ((uint32_t) (serial * 31 + idx * 5 + i));
    for (auto& o : osc) o.setPhase (rng.uni());       // free-running VCOs never start aligned
}
void Voice::reset()
{
    amp.reset(); env2.reset(); env3.reset(); env4.reset();
    for (auto& f : fa) f.reset();
    for (auto& f : fb) f.reset();
    gate.fill (false); isGated = false; fresh = true; cur = {}; tag = -1;
}
void Voice::start (const Start& s, const float* p)
{
    const bool wasActive = active();
    velocity = s.vel; channel = s.channel; pan = s.pan; detune = s.detuneCents; gain = s.gain; slideNow = s.slide; legatoNow = s.legato;
    noteRnd = rng.bi(); key = -1.f;
    for (int i = 0; i < kNumOsc; ++i)
    {
        const auto k = (size_t) i;
        gate[k] = (s.oscMask >> i & 1) != 0; target[k] = s.notes[k];
        if (gate[k]) key = std::max (key, target[k]);
        if (fresh) glide[k] = target[k];              // very first note of a voice does not slide in
        if (s.retrigger && ! s.legato && p[P::osc (i, Osc::phaseReset)] > 0.5f) osc[k].setPhase (p[P::osc (i, Osc::phase)]);
    }
    if (key < 0) key = s.notes[0];
    if (! wasActive) { for (auto& f : fa) f.reset(); for (auto& f : fb) f.reset(); }
    isGated = true;
    if (s.retrigger || ! wasActive)
    {
        const auto rt = [&] (int e) { return (int) p[P::env (e, Env::retrig)]; };
        amp.gateOn (rt (0), s.legato); env2.gateOn (rt (1), s.legato); env3.gateOn (rt (2), s.legato); env4.gateOn (rt (3), s.legato);
        if (! s.legato)
        {
            for (int i = 0; i < 3; ++i) lfo[(size_t) i].noteOn (p[P::lfo (i, Lfo::retrig)] > 0.5f, p[P::lfo (i, Lfo::phase)]);
            motion.noteOn(); mm.noteOn();
        }
    }
    fresh = false;
}
void Voice::setOsc (int o, float note, bool on, bool snap)
{
    target[(size_t) o] = note; gate[(size_t) o] = on; if (snap) glide[(size_t) o] = note;
    float hi = -1.f;
    for (size_t i = 0; i < kNumOsc; ++i) if (gate[i]) hi = std::max (hi, target[i]);
    if (hi >= 0) key = hi;                           // filter tracks the highest sounding note
}
void Voice::release() { isGated = false; amp.gateOff(); env2.gateOff(); env3.gateOff(); env4.gateOff(); }

void Voice::render (float* outL, float* outR, int n, const SharedContext& c)
{
    const float* p = c.p;
    const float dt = (float) n / baseFs;
    ch.update (dt, p, cs);

    // --- modulation sources -------------------------------------------------
    auto times = [&] (int e)
    {
        const float* q = p + P::env (e, 0);
        Envelope::Times t { q[Env::attack], q[Env::decay], q[Env::sustain], q[Env::release], (int) q[Env::loop] };
        if (q[Env::sync] > 0.5f)      // snap the times to the nearest musical length
        {
            auto snap = [&] (float s) { const float beats = s * c.bpm / 60.f; return exp2f_fast (std::round (std::log2 (std::max (beats, 0.03f)))) * 60.f / c.bpm; };
            if (t.a > 0.02f) t.a = snap (t.a);
            t.d = snap (t.d); t.r = snap (t.r);
        }
        t.a *= cs.envTime; t.d *= cs.envTime; t.r *= cs.envTime;
        return t;
    };
    auto velGain = [&] (int e) { return lerp (1.f, velocity, p[P::env (e, Env::vel)]); };
    const float e1 = amp.advance (dt, times (0)) * velGain (0) * p[P::env (0, Env::amount)];
    const float e2 = env2.advance (dt, times (1)) * velGain (1) * p[P::env (1, Env::amount)];
    const float e3 = env3.advance (dt, times (2)) * velGain (2);
    const float e4 = env4.advance (dt, times (3)) * velGain (3) * p[P::env (3, Env::amount)];
    const float r1 = modToSemis (md[(size_t) MDst::Lfo1Rate]) / 6.f, r2 = modToSemis (md[(size_t) MDst::Lfo2Rate]) / 6.f;
    const float* user = p + P::kLfoUser;
    auto set = [&] (MSrc s, float v) { ms[(size_t) s] = v; };
    set (MSrc::Lfo1, lfo[0].advance (dt, p + P::lfo (0, 0), user, c.bpm, r1));
    set (MSrc::Lfo2, lfo[1].advance (dt, p + P::lfo (1, 0), user, c.bpm, r2));
    set (MSrc::Lfo3, lfo[2].advance (dt, p + P::lfo (2, 0), user, c.bpm, 0));
    set (MSrc::GlobalLfo, c.globalLfo);
    set (MSrc::Env1, e1); set (MSrc::Env2, e2); set (MSrc::Env3, e3); set (MSrc::Env4, e4);
    set (MSrc::Velocity, velocity);
    const bool mpe = p[P::mpeOn] > 0.5f && channel > 0;
    set (MSrc::Aftertouch, std::max (c.aftertouch, mpe ? c.chPressure[(size_t) channel] : 0.f));
    set (MSrc::PolyAT, mpe ? c.chPressure[(size_t) channel] : c.polyAT[(size_t) clampf (key, 0, 127)]);
    set (MSrc::Slide, c.chSlide[(size_t) channel]);
    set (MSrc::ModWheel, c.modWheel); set (MSrc::PitchBend, c.bendRaw); set (MSrc::Expression, c.expression);
    set (MSrc::KeyPos, clampf ((key - 60.f) / 48.f, -1, 1));
    set (MSrc::Random, rng.bi()); set (MSrc::NoteRandom, noteRnd);
    set (MSrc::MidiCC, c.cc); set (MSrc::SeqMod, c.seqMod);
    mm.process (dt, p, ms, md);
    const auto& mo = motion.advance (dt, p, c.bpm, c.beatPos);
    auto D = [&] (MDst d) { return md[(size_t) d]; };

    // --- oscillator control -------------------------------------------------
    matrix.build (p, D (MDst::XmodAmt) + mo[(size_t) MoLane::Xmod], D (MDst::FmAmt), D (MDst::RingAmt), D (MDst::SyncAmt));
    const float bend = c.bendSemis + (mpe ? c.chBend[(size_t) channel] * p[P::mpeRange] : 0.f);
    const float common = bend + p[P::masterTune] * 0.01f + modToSemis (D (MDst::Pitch)) + D (MDst::Fine) + e3 * p[P::env (2, Env::amount)]
                       + mo[(size_t) MoLane::Pitch] * 12.f + detune * 0.01f;
    const float fmSrc = p[P::freqModSource] < 0.5f ? e2 : ms[(size_t) MSrc::Lfo1];
    const float slave = modToSemis (D (MDst::SlavePitch)) * 2.f + (p[P::fxOn] > 0.5f ? fmSrc * p[P::freqModAmount] * p[P::freqModAmount] * 48.f : 0.f);
    const int slaveMask = matrix.slavePitchMask();
    const float pwmSrcs[] = { e2, ms[(size_t) MSrc::Lfo1], ms[(size_t) MSrc::Lfo2], ms[(size_t) MSrc::Lfo3], c.globalLfo };
    const float pwmV = pwmSrcs[(int) p[P::pwmSource]];
    // Panel DETUNE spreads VCO 2 and VCO 4 by +/-35 cents in opposite directions (service manual, specifications).
    const float det[] = { 0, 35.f * p[P::detune], 0, -35.f * p[P::detune] };

    float gt = p[P::glideTime];
    if (p[P::glideMode] > 0.5f && ! legatoNow) gt = 0;
    if (slideNow) gt = std::max (gt, 0.12f);
    const float gk = gt < 0.002f ? 1.f : 1.f - std::exp (-dt * 4.6f / gt);

    Ctl next;
    const auto aud = OscMixer::audible (p);
    const auto routing = (FltRouting) (int) p[P::fltRouting];
    const float panMod = pan + D (MDst::Pan) + mo[(size_t) MoLane::Stereo];
    const float widthMod = 1.f + D (MDst::Width);
    const float lvlMod = 1.f + D (MDst::OscLevel) + mo[(size_t) MoLane::OscLevel];
    std::array<float, kNumOsc> lv {}, pn {};
    for (int i = 0; i < kNumOsc; ++i)
    {
        const auto k = (size_t) i; const float* q = p + P::osc (i, 0);
        glide[k] += (target[k] - glide[k]) * gk;
        if (std::abs (glide[k] - target[k]) < 0.0005f) glide[k] = target[k];
        osc[k].setWave ((int) q[Osc::wave], q[Osc::morph]);
        float note = glide[k] + (q[Osc::octave] - 1.f) * 12.f + q[Osc::semi] + (q[Osc::tune] + det[i] + cs.cents[k]) * 0.01f + common
                   + modToSemis (md[(size_t) MDst::Osc1Pitch + k]);
        if (slaveMask >> i & 1) note += slave;
        next.inc[k] = clampf (noteToHz (note) / fs, 0.f, 0.45f);
        next.pw[k] = clampf (q[Osc::pw] + cs.pw[k] + 0.48f * (pwmV * q[Osc::pwm] + D (MDst::PulseWidth) + mo[(size_t) MoLane::PWM]), 0.01f, 0.99f);
        lv[k] = aud[k] && gate[k] ? clampf (q[Osc::level] * lvlMod + md[(size_t) MDst::Osc1Level + k], 0.f, 1.5f) * cs.level[k] * 0.42f : 0.f;
        pn[k] = clampf (q[Osc::pan] * widthMod + panMod, -1, 1);
    }
    // The filters only run in stereo when audible VCOs sit at different positions;
    // otherwise the voice is filtered once and panned afterwards.
    bool stereo = false; int ref = -1;
    for (int i = 0; i < kNumOsc; ++i)
    {
        const auto k = (size_t) i;
        if (lv[k] <= 0 && cur.s[k].aL + cur.s[k].aR + cur.s[k].bL + cur.s[k].bR <= 0) continue;
        if (ref < 0) ref = i; else stereo |= std::abs (pn[k] - pn[(size_t) ref]) > 0.0005f;
    }
    const float centre = ref < 0 ? clampf (panMod, -1, 1) : pn[(size_t) ref];
    if (! stereo) { next.oL = std::sqrt (1.f - centre); next.oR = std::sqrt (1.f + centre); }
    for (int i = 0; i < kNumOsc; ++i)
        next.s[(size_t) i] = OscMixer::sends (i, lv[(size_t) i], stereo ? pn[(size_t) i] : 0.f, (Route) (int) p[P::osc (i, Osc::route)], routing);
    next.noise = (clampf (p[P::noiseLevel] + D (MDst::NoiseLevel), 0.f, 1.f) * 0.5f + cs.noise);

    // --- filters ------------------------------------------------------------
    const float keyOct = (key + bend - 60.f) / 12.f;
    const float oct = 6.f * mo[(size_t) MoLane::Cutoff] * 0.7f + 6.f * D (MDst::CutoffAB) + cs.cutoffOct;
    const float hzA = p[P::fltACutoff] * exp2f_fast (oct + 8.f * p[P::fltAEnv] * e2 + p[P::fltAKey] * keyOct + 6.f * D (MDst::CutoffA));
    const float hzB = p[P::fltBCutoff] * exp2f_fast (oct + 8.f * p[P::fltBEnv] * e2 + p[P::fltBKey] * keyOct + 6.f * D (MDst::CutoffB));
    const float drv = D (MDst::Drive), resM = mo[(size_t) MoLane::Resonance];
    ClassicLadder::set (ca, clampf (hzA, 12.f, 20000.f), (p[P::fltARes] + D (MDst::ResA) + resM) * cs.resScale, clampf (p[P::fltADrive] + drv, 0, 1), p[P::fltASat], fs);
    ca.mis = cs.mis;
    ExtendedFilter::set (cb, (FltBMode) (int) p[P::fltBMode], p[P::fltBMorph], clampf (hzB, 12.f, 20000.f), p[P::fltBRes] + D (MDst::ResB) + resM, clampf (p[P::fltBDrive] + drv, 0, 1), p[P::fltBSat], fs);
    const float blend = clampf (p[P::fltBlend] + D (MDst::Blend), 0, 1);
    next.wA = std::min (1.f, 2.f - 2.f * blend); next.wB = std::min (1.f, 2.f * blend);      // both at unity in the middle
    if (routing == FltRouting::Serial) { next.wA = 1.f - blend; next.wB = blend; }
    next.amp = e1 * gain * cs.gain * clampf (1.f + D (MDst::Amp), 0.f, 2.f) * c.expression;

    // --- audio loop at the oversampled rate ----------------------------------
    const int N = n * os; const float inv = 1.f / (float) N;
    if (cur.inc[0] == 0.f) { const float a = cur.amp; cur = next; cur.amp = a; gA = ca.g; gB = cb.g; }
    const bool runB = next.wB > 0.f || cur.wB > 0.f;
    if (runB && ! bRunning) for (auto& f : fb) f.reset();
    bRunning = runB;
    if (stereo != wasStereo) { if (stereo) { fa[1] = fa[0]; fb[1] = fb[0]; } wasStereo = stereo; }

    Ctl d;                                            // per-sample increments
    for (size_t i = 0; i < kNumOsc; ++i)
    {
        d.inc[i] = (next.inc[i] - cur.inc[i]) * inv; d.pw[i] = (next.pw[i] - cur.pw[i]) * inv;
        d.s[i] = { (next.s[i].aL - cur.s[i].aL) * inv, (next.s[i].aR - cur.s[i].aR) * inv, (next.s[i].bL - cur.s[i].bL) * inv, (next.s[i].bR - cur.s[i].bR) * inv };
    }
    d.amp = (next.amp - cur.amp) * inv; d.oL = (next.oL - cur.oL) * inv; d.oR = (next.oR - cur.oR) * inv; d.noise = (next.noise - cur.noise) * inv; d.wA = (next.wA - cur.wA) * inv; d.wB = (next.wB - cur.wB) * inv;
    const float dgA = (ca.g - gA) * inv, dgB = (cb.g - gB) * inv;
    ca.g = gA; cb.g = gB;
    const bool links = ! matrix.empty(), serial = routing == FltRouting::Serial;

    for (int s = 0; s < N; ++s)
    {
        float aL = 0, aR = 0, bL = 0, bR = 0;
        std::array<float, kNumOsc> y;
        for (int i = 0; i < kNumOsc; ++i)
        {
            const auto k = (size_t) i;
            float inc = cur.inc[k] += d.inc[k];
            cur.pw[k] += d.pw[k];
            VcoOscillator::Event sy; float syAmt = 0, ring = 0; int ringSrc = -1;
            if (links)
                for (const auto& l : matrix)
                {
                    if (l.dst != i) continue;
                    const auto& m = osc[(size_t) l.src];
                    switch (l.type)
                    {
                        case MatType::Sync: if (m.wrapEvent.on) { sy = m.wrapEvent; syAmt = l.amount; } break;
                        case MatType::Xmod: inc *= exp2f_fast (m.last * l.amount * l.amount * 3.f); break;   // exponential
                        case MatType::FM:   inc += m.last * l.amount * l.amount * 3.f * cur.inc[(size_t) l.src]; break;  // linear
                        case MatType::Ring: ring = l.amount; ringSrc = l.src; break;
                        case MatType::Off:  break;
                    }
                }
            y[k] = osc[k].tick (clampf (inc, 0.f, 0.45f), cur.pw[k], sy, syAmt);
            if (ringSrc >= 0) y[k] = lerp (y[k], y[k] * osc[(size_t) ringSrc].last * 1.4f, ring);
            auto& g = cur.s[k]; const auto& dg = d.s[k];
            g.aL += dg.aL; g.aR += dg.aR; g.bL += dg.bL; g.bR += dg.bR;
            aL += y[k] * g.aL; aR += y[k] * g.aR; bL += y[k] * g.bL; bR += y[k] * g.bR;
        }
        cur.noise += d.noise; cur.amp += d.amp; cur.wA += d.wA; cur.wB += d.wB; cur.oL += d.oL; cur.oR += d.oR; ca.g += dgA; cb.g += dgB;
        const float nz = noiseRng.bi() * cur.noise;
        float l, r;
        if (stereo)
        {
            const float fl = fa[0].process (aL + nz, ca), fr = fa[1].process (aR + nz, ca);
            l = fl * cur.wA; r = fr * cur.wA;
            if (runB)
            {
                l += cur.wB * fb[0].process (serial ? bL + fl : bL, cb);
                r += cur.wB * fb[1].process (serial ? bR + fr : bR, cb);
            }
        }
        else
        {
            const float f = fa[0].process (aL + nz, ca);
            float m = f * cur.wA;
            if (runB) m += cur.wB * fb[0].process (serial ? bL + f : bL, cb);
            l = r = m;
        }
        outL[s] += l * cur.amp * cur.oL; outR[s] += r * cur.amp * cur.oR;
    }
    gA = ca.g; gB = cb.g;
    cur = next;
    if (! std::isfinite (outL[N - 1] + outR[N - 1]))      // never let one voice poison the bus
    {
        for (int s = 0; s < N; ++s) { outL[s] = std::isfinite (outL[s]) ? outL[s] : 0; outR[s] = std::isfinite (outR[s]) ? outR[s] : 0; }
        reset();
    }
}
}
