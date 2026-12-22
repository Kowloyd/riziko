#include "VoiceManager.h"

namespace mpx
{
VMode VoiceManager::effectiveMode (const float* p)
{
    const auto m = (VMode) (int) p[P::voiceMode];
    if (p[P::voiceEngine] > 0.5f) return m;
    switch (m)                                   // CLASSIC keeps to what four VCOs can do
    {
        case VMode::Poly8:  return VMode::ClassicPoly;
        case VMode::Unison: return VMode::ClassicMono;
        case VMode::Duo: case VMode::Stack: return VMode::UnisonShare;
        default: return m;
    }
}
void VoiceManager::reset()
{
    keys.keys.clear(); keys.sustain = false; oscKey.fill (-1); rotate = 0; lastMonoNote = -1; lastDuo = { -1, -1 };
    for (auto& v : voices) v.reset();
}
void VoiceManager::allNotesOff (bool hard)
{
    keys.keys.clear(); keys.sustain = false; oscKey.fill (-1); rotate = 0; lastMonoNote = -1; lastDuo = { -1, -1 };
    for (auto& v : voices) { if (hard) v.reset(); else if (v.gated()) v.release(); }
}
void VoiceManager::sync (const float* p)
{
    const auto m = effectiveMode (p); const bool one = usesOneVoice (m, p), h = p[P::hold] > 0.5f;
    if (m != lastMode || one != lastOne) { const bool s = keys.sustain; allNotesOff (false); keys.sustain = s; lastMode = m; lastOne = one; }
    if (lastHold && ! h && ! keys.sustain)
        for (int i = keys.keys.n; --i >= 0;) if (i < keys.keys.n && ! keys.keys[i].down) releaseKey (i, p);
    lastHold = h;
}
void VoiceManager::setSustain (bool on, const float* p)
{
    keys.sustain = on;
    if (! on && p[P::hold] < 0.5f)
        for (int i = keys.keys.n; --i >= 0;) if (i < keys.keys.n && ! keys.keys[i].down) releaseKey (i, p);
}
Voice& VoiceManager::start (int v, const Voice::Start& s, int tag, const float* p)
{
    auto& x = voices[(size_t) v]; x.start (s, p); x.tag = tag; x.stamp = ++clock; return x;
}
static int tagOf (int note, int ch) { return note | (ch << 8); }

void VoiceManager::noteOn (const NoteOn& n, const float* p)
{
    sync (p);
    const auto m = effectiveMode (p);
    // Hold / sustain: a fresh chord replaces notes latched by Hold in monophonic modes only;
    // Poly modes layer them, as described in the owner's manual.
    if (keys.keys.n >= 60) releaseKey (0, p);
    if (isClassic (m)) { classicOn (n, m, p); return; }
    keys.keys.push ({ n.note, n.channel, n.vel, true });
    switch (m)
    {
        case VMode::Unison: case VMode::Chord: monoRefresh (m, p, &n); break;
        case VMode::Duo:   duoRefresh (p, &n); break;
        case VMode::Stack: polyOn (n, (int) p[P::stackSize], p); break;
        default:           polyOn (n, 1, p); break;
    }
}
void VoiceManager::noteOff (int note, int channel, const float* p)
{
    for (int i = 0; i < keys.keys.n; ++i)                    // first played, first released
    {
        auto& k = keys.keys[i];
        if (k.note != note || k.channel != channel || ! k.down) continue;
        k.down = false;
        if (! keys.sustain && p[P::hold] < 0.5f) releaseKey (i, p);
        return;
    }
}
void VoiceManager::releaseKey (int index, const float* p)
{
    const Key k = keys.keys[index];
    keys.keys.remove (index);
    for (auto& o : keys.keys) if (o.note == k.note && o.channel == k.channel && ! isClassic (effectiveMode (p))) return;   // still held by an overlap
    switch (effectiveMode (p))
    {
        case VMode::ClassicMono: case VMode::ClassicPoly: case VMode::UnisonShare: classicRefresh (effectiveMode (p), p, false, nullptr); break;
        case VMode::Unison: case VMode::Chord: monoRefresh (effectiveMode (p), p, nullptr); break;
        case VMode::Duo: duoRefresh (p, nullptr); break;
        default: for (auto& v : voices) if (v.gated() && v.tag == tagOf (k.note, k.channel)) v.release(); break;
    }
}
const VoiceManager::Key* VoiceManager::pick (Prio pr, int lo, int hi) const
{
    const Key* b = nullptr;
    for (auto& k : keys.keys)
    {
        if (k.note < lo || k.note > hi) continue;
        if (! b || pr == Prio::Last || (pr == Prio::Low && k.note < b->note) || (pr == Prio::High && k.note > b->note)) b = &k;
    }
    return b;
}

// ---------------------------------------------------------------- CLASSIC ----
void VoiceManager::classicOn (const NoteOn& n, VMode m, const float* p)
{
    const bool first = keys.keys.empty();
    keys.keys.push ({ n.note, n.channel, n.vel, true });
    if (m == VMode::ClassicPoly)
    {
        // "Reset" assign: lowest free VCO, otherwise the oldest note is replaced.
        // While arpeggiating the original switches to "continuous" (round robin) assign.
        int o = -1;
        if (n.fromArp) { o = rotate; rotate = (rotate + 1) & 3; }
        else
        {
            if (first) oscKey.fill (-1);
            for (int i = 0; i < 4 && o < 0; ++i) if (oscKey[(size_t) i] < 0) o = i;
            if (o < 0) o = (int) (std::min_element (oscAge.begin(), oscAge.end()) - oscAge.begin());
        }
        oscKey[(size_t) o] = tagOf (n.note, n.channel); oscAge[(size_t) o] = ++clock;
        auto& v = voices[0];
        Voice::Start s; s.vel = n.vel; s.channel = n.channel; s.slide = n.slide; s.legato = ! first; s.retrigger = first || n.fromArp || p[P::trigMode] > 0.5f;
        s.oscMask = 0;
        for (int i = 0; i < 4; ++i)
        {
            const auto k = (size_t) i;
            const bool keepOld = p[P::autoDamp] < 0.5f && ! first && v.oscGate (i);    // auto damp off: partial releases keep sounding
            if (oscKey[k] >= 0 || keepOld) s.oscMask |= 1 << i;
            s.notes[k] = oscKey[k] >= 0 ? (float) (oscKey[k] & 255) : v.oscNote (i);
        }
        if (s.retrigger) s.legato = false;
        start (0, s, 0, p);
        return;
    }
    classicRefresh (m, p, first || p[P::trigMode] > 0.5f || n.fromArp, &n);
}

void VoiceManager::classicRefresh (VMode m, const float* p, bool retrigger, const NoteOn* n)
{
    auto& v = voices[0];
    const int cnt = keys.keys.n;
    if (cnt == 0) { if (v.gated()) v.release(); oscKey.fill (-1); lastMonoNote = -1; return; }

    if (m == VMode::ClassicPoly)                      // key released while others are held
    {
        for (int i = 0; i < 4; ++i)
        {
            auto& ok = oscKey[(size_t) i]; if (ok < 0) continue;
            bool held = false;
            for (auto& k : keys.keys) held |= tagOf (k.note, k.channel) == ok;
            if (! held) { ok = -1; if (p[P::autoDamp] > 0.5f) v.setOsc (i, v.oscNote (i), false); }
        }
        return;
    }
    Voice::Start s; s.oscMask = n ? n->oscMask : 15; s.retrigger = retrigger; s.legato = ! retrigger; s.slide = n && n->slide;
    if (m == VMode::ClassicMono)
    {
        const Key* k = pick ((Prio) (int) p[P::priority], 0, 127);
        if (! n && k->note == lastMonoNote) return;
        if (n && k->note == lastMonoNote && k->note != n->note) return;     // priority keeps the old note
        if (! n) { for (int i = 0; i < 4; ++i) v.setOsc (i, (float) k->note, v.oscGate (i)); lastMonoNote = k->note; return; }   // return to previous note
        s.vel = k->vel; s.channel = k->channel; s.notes.fill ((float) k->note); lastMonoNote = k->note;
        start (0, s, 0, p);
        return;
    }
    // UNISON/SHARE - chart on page 20 of the owner's manual:
    //   1 key: all VCOs | 2 keys: VCO1+2 = newest, VCO3+4 = first | 3 keys: newest, 2nd, 1st, - |
    //   4 keys: 3rd, 2nd, 1st, 4th | more: VCO1 follows the newest key, the others stay.
    if (! n && p[P::autoDamp] < 0.5f) return;         // auto damp off: hold the chord until the last key is up
    auto note = [&] (int i) { return (float) keys.keys[i].note; };
    std::array<float, 4> t {}; int mask = 15;
    if (cnt == 1)      t.fill (note (0));
    else if (cnt == 2) t = { note (1), note (1), note (0), note (0) };
    else if (cnt == 3) { t = { note (2), note (1), note (0), v.oscNote (3) }; mask = 7; }
    else if (cnt == 4) t = { note (2), note (1), note (0), note (3) };
    else               t = { note (cnt - 1), note (1), note (0), note (3) };
    if (n) { s.vel = n->vel; s.channel = n->channel; s.notes = t; s.oscMask = mask & n->oscMask; start (0, s, 0, p); }
    else for (int i = 0; i < 4; ++i) v.setOsc (i, t[(size_t) i], (mask >> i & 1) != 0);
}

// --------------------------------------------------------------- EXPANDED ----
int VoiceManager::allocate (const float* p, int count, int* out)
{
    std::array<bool, kNumVoices> used {};
    const auto mode = (Steal) (int) p[P::stealMode];
    for (int c = 0; c < count; ++c)
    {
        int best = -1; double score = 0;
        for (int i = 0; i < kNumVoices; ++i)
        {
            if (used[(size_t) i]) continue;
            const auto& v = voices[(size_t) i];
            double s;                                 // lowest score wins: idle, then releasing, then the steal rule
            if (! v.active()) s = -2e12 + v.stamp;
            else if (! v.gated()) s = -1e12 + v.loudness() * 1e6;
            else switch (mode)
            {
                case Steal::Quietest: s = v.loudness(); break;
                case Steal::Lowest:   s = v.keyNote(); break;
                case Steal::Highest:  s = -v.keyNote(); break;
                default:              s = v.stamp; break;
            }
            if (best < 0 || s < score) { best = i; score = s; }
        }
        used[(size_t) best] = true; out[c] = best;
    }
    return count;
}
void VoiceManager::polyOn (const NoteOn& n, int layers, const float* p)
{
    int ids[4]; allocate (p, layers, ids);
    int held = 0; for (auto& k : keys.keys) held += k.down;
    for (int l = 0; l < layers; ++l)
    {
        Voice::Start s; s.vel = n.vel; s.channel = n.channel; s.oscMask = n.oscMask; s.slide = n.slide; s.notes.fill ((float) n.note);
        s.legato = held > 1 && p[P::trigMode] < 0.5f;
        const float pos = layers > 1 ? 2.f * (float) l / (float) (layers - 1) - 1.f : 0.f;
        s.detuneCents = pos * p[P::uniDetune] * 30.f;
        s.gain = 1.f / std::sqrt ((float) layers);
        static constexpr float seat[] = { -.3f, .4f, -.7f, .8f, -.1f, .15f, -.95f, 1.f };
        s.pan = layers > 1 ? pos * p[P::uniSpread] : seat[ids[l]] * p[P::stereoDist];
        auto& v = start (ids[l], s, tagOf (n.note, n.channel), p); (void) v;
    }
}
void VoiceManager::monoRefresh (VMode m, const float* p, const NoteOn* n)
{
    const bool classicChord = usesOneVoice (m, p);
    if (keys.keys.empty()) { for (auto& v : voices) if (v.gated()) v.release(); lastMonoNote = -1; return; }
    const Key* k = pick ((Prio) (int) p[P::priority], 0, 127);
    if (k->note == lastMonoNote && ! (n && n->note == k->note)) return;
    const bool first = keys.keys.n == 1 && n;
    const bool trig = n && (first || n->fromArp || p[P::trigMode] > 0.5f);
    lastMonoNote = k->note;
    const int iv[] = { 0, (int) p[P::chord2], (int) p[P::chord3], (int) p[P::chord4] };
    const int size = (int) p[P::chordSize];
    Voice::Start s; s.vel = k->vel; s.channel = k->channel; s.oscMask = n ? n->oscMask : 15; s.retrigger = trig; s.legato = ! trig; s.slide = n && n->slide;
    if (classicChord)                                // Chord Memory: each VCO holds one chord tone
    {
        for (int i = 0; i < 4; ++i) s.notes[(size_t) i] = (float) (k->note + iv[i]);
        s.oscMask &= (1 << size) - 1;
        start (0, s, 0, p);
        return;
    }
    if (m == VMode::Chord)                           // full voice per chord tone, two banks so tails overlap
    {
        if (trig) { chordBank ^= 1; for (auto& v : voices) if (v.gated()) v.release(); }
        for (int i = 0; i < size; ++i)
        {
            s.notes.fill ((float) (k->note + iv[i])); s.gain = 1.f / std::sqrt ((float) size);
            s.pan = size > 1 ? (2.f * (float) i / (float) (size - 1) - 1.f) * p[P::stereoDist] : 0.f;
            start (chordBank * 4 + i, s, 0, p);
        }
        return;
    }
    const int nv = (int) p[P::uniVoices];
    for (int i = 0; i < kNumVoices; ++i)
    {
        if (i >= nv) { if (voices[(size_t) i].gated()) voices[(size_t) i].release(); continue; }
        const float pos = nv > 1 ? 2.f * (float) i / (float) (nv - 1) - 1.f : 0.f;
        s.notes.fill ((float) k->note); s.detuneCents = pos * p[P::uniDetune] * 40.f;
        s.pan = ((i & 1) ? -1.f : 1.f) * std::abs (pos) * p[P::uniSpread]; s.gain = 1.f / std::sqrt ((float) nv);
        start (i, s, 0, p);
    }
}
void VoiceManager::duoRefresh (const float* p, const NoteOn* n)
{
    // Layer 1 = VCO 1+2, layer 2 = VCO 3+4. With Split on each layer owns a keyboard
    // zone; otherwise layer 1 follows the highest key and layer 2 the lowest.
    const bool split = p[P::splitOn] > 0.5f; const int sp = (int) p[P::splitNote];
    const auto pr = (Prio) (int) p[P::priority];
    const Key* k[2] = { split ? pick (pr, sp, 127) : pick (Prio::High, 0, 127), split ? pick (pr, 0, sp - 1) : pick (Prio::Low, 0, 127) };
    for (int l = 0; l < 2; ++l)
    {
        auto& v = voices[(size_t) l]; auto& last = lastDuo[(size_t) l];
        if (! k[l]) { if (v.gated()) v.release(); last = -1; continue; }
        const bool isNew = n && n->note == k[l]->note;
        if (k[l]->note == last && ! isNew) continue;
        Voice::Start s; s.vel = k[l]->vel; s.channel = k[l]->channel; s.notes.fill ((float) k[l]->note);
        s.oscMask = (l == 0 ? 0b0011 : 0b1100) & (n ? n->oscMask : 15); s.slide = n && n->slide;
        s.retrigger = ! v.gated() || (n && isNew && p[P::trigMode] > 0.5f); s.legato = ! s.retrigger;
        s.pan = (l == 0 ? 1.f : -1.f) * p[P::stereoDist];
        last = k[l]->note; start (l, s, l, p);
    }
}
int VoiceManager::ledMask() const
{
    int m = 0;
    for (auto& v : voices) if (v.gated()) for (int i = 0; i < 4; ++i) if (v.oscGate (i)) m |= 1 << i;
    return m;
}
}
