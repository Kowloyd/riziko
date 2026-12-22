#include "Panels.h"

namespace gui
{
using SP = std::unique_ptr<Section>;

Paged::Paged (MonoPolyXProcessor& p, juce::StringArray n, int w, std::function<SP (int)> f) : Section (p, {}), tabs (std::move (n)), tw (w), make (std::move (f)) { setInterceptsMouseClicks (true, true); }
int Paged::tabAt (juce::Point<float> p) const { return p.y < 20 ? (int) (p.x / (float) tw) : -1; }
void Paged::show (int i) { if (i == current || i < 0 || i >= tabs.size()) return; current = i; page = make (i); addAndMakeVisible (*page); resized(); repaint(); }
void Paged::mouseDown (const juce::MouseEvent& e) { show (tabAt (e.position)); }
void Paged::paint (juce::Graphics& g)
{
    g.setColour (theme::ink.withAlpha (0.7f)); g.fillRect (Rf (0, 18.f, (float) getWidth(), 1.f));
    for (int i = 0; i < tabs.size(); ++i)
    {
        const Rf r ((float) (i * tw), 0, (float) tw, 18.f); const bool on = i == current;
        if (on) { g.setColour (theme::ink); g.fillRoundedRectangle (r.withTrimmedRight (3).withHeight (19), 2.f); }
        theme::label (g, tabs[i], r.withTrimmedRight (3), 13.5f, juce::Justification::centred, on ? theme::pointer : theme::ink, theme::Face::Title);
    }
}

// ------------------------------------------------------------------- LEFT ----
SP makeOscillators (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Section> (p, "OSCILLATORS");
    for (int i = 0; i < 4; ++i)
    {
        const int y = 24 + i * 56; auto P_ = [i] (int f) { return P::osc (i, f); };
        s->live (s->put<VcoLamps> (0, y + 1, 18, 18, p.engine, i)); s->text (juce::String (i + 1), 0, y + 18, 18, juce::Justification::centred, 17.f, theme::ink, theme::Face::Title);
        s->segs (22, y + 1, 112, P_ (Osc::wave), {}, true); s->segs (22, y + 24, 112, P_ (Osc::octave), { "16", "8", "4", "2" });
        const char* n[] = { "TUNE", "SEMI", "WIDTH", "PWM", "PAN", "LEVEL" }; const int f[] = { Osc::tune, Osc::semi, Osc::pw, Osc::pwm, Osc::pan, Osc::level };
        for (int k = 0; k < 6; ++k) s->knob (142 + k * 43, y - 2, 37, P_ (f[k]), n[k], k == 5 ? Knob::Metal : Knob::Black);
        s->put<MiniKey> (402, y + 1, 20, 18, p, P_ (Osc::mute), "M"); s->put<MiniKey> (402, y + 24, 20, 18, p, P_ (Osc::solo), "S");
    }
    return s;
}
SP makeInteraction (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Section> (p, "SYNC / CROSS MOD");
    s->lamp (0, 27, 70, P::fxOn, "EFFECT"); s->segs (76, 27, 124, P::fxMode, { "SYNC", "S & X", "X-MOD" }); s->segs (206, 27, 96, P::fxDouble, { "SINGLE", "DOUBLE" });
    s->segs (308, 27, 114, P::freqModSource, { "VCF EG", "LFO 1" });
    s->knob (0, 53, 44, P::xmodAmount, "X-MOD"); s->knob (54, 53, 44, P::freqModAmount, "FREQ MOD");
    s->knob (122, 53, 44, P::detune, "DETUNE"); s->knob (176, 53, 44, P::noiseLevel, "NOISE"); s->knob (230, 53, 44, P::glideTime, "PORTAMENTO");
    s->segs (290, 60, 132, P::glideMode, { "ALWAYS", "LEGATO" }); s->text ("PWM BY", 290, 86, 46); s->menu (334, 84, 88, P::pwmSource);
    return s;
}

// ----------------------------------------------------------------- CENTRE ----
SP makeFilterA (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Section> (p, "FILTER A  24 dB");
    s->live (s->put<FrequencyWindow> (0, 25, 196, 84, p)); s->knob (50, 109, 96, P::fltACutoff, "CUTOFF", Knob::Large);
    s->live (s->put<NeedleMeter> (212, 26, 140, 82, p.engine));
    s->knob (204, 112, 48, P::fltARes, "RESONANCE"); s->knob (258, 112, 48, P::fltAEnv, "EG INT"); s->knob (312, 112, 48, P::fltAKey, "KBD TRACK");
    s->knob (0, 172, 38, P::fltADrive, "DRIVE"); s->knob (156, 172, 38, P::fltASat, "SATURATE");
    s->text ("ROUTING", 204, 180, 60); s->segs (204, 195, 156, P::fltRouting, { "SERIAL", "PARALLEL", "SPLIT" });
    return s;
}
SP makeFilterB (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Section> (p, "FILTER B  MULTIMODE");
    const char* n[] = { "CUTOFF", "RESO", "EG INT", "KBD", "DRIVE", "SAT", "MORPH" }; const int f[] = { P::fltBCutoff, P::fltBRes, P::fltBEnv, P::fltBKey, P::fltBDrive, P::fltBSat, P::fltBMorph };
    s->segs (0, 24, 300, P::fltBMode, { "LP12", "LP24", "HP12", "HP24", "BP12", "BP24", "NOTCH", "SVF" });
    for (int i = 0; i < 7; ++i) s->knob (i * 43, 46, 38, f[i], n[i]);
    s->knob (306, 34, 54, P::fltBlend, "A / B", Knob::Metal);
    return s;
}
SP makeVoice (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Section> (p, "KEY ASSIGN");
    s->segs (0, 25, 120, P::voiceEngine, { "CLASSIC", "EXPANDED" }); s->menu (126, 25, 104, P::voiceMode); s->segs (236, 25, 124, P::trigMode, { "SINGLE", "MULTIPLE" });
    s->lamp (0, 48, 58, P::hold, "HOLD"); s->lamp (62, 48, 82, P::autoDamp, "AUTO DAMP"); s->text ("PRIORITY", 152, 50, 50); s->menu (200, 48, 58, P::priority);
    auto* b = s->button (264, 48, 96, "LEARN CHORD", [&p]
    {
        const int n = p.engine.display.heldNotes[0]; if (n < 1) return; const int root = p.engine.display.heldNotes[1];
        auto set = [&p] (int i, float v) { auto* q = p.state.getParameter (paramTable()[(size_t) i].id); q->beginChangeGesture(); q->setValueNotifyingHost (paramTable()[(size_t) i].toNorm (v)); q->endChangeGesture(); };
        set (P::chordSize, (float) n); for (int i = 1; i < n; ++i) set (P::chord2 + i - 1, (float) juce::jlimit (-24, 24, p.engine.display.heldNotes[(size_t) i + 1] - root));
    });
    b->setTooltip ("Hold up to four keys, then press: the chord is memorised and played by CHORD mode");
    return s;
}

// ------------------------------------------------------------------ RIGHT ----
SP makeEnvelopes (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Paged> (p, juce::StringArray { "EG 1 VCA", "EG 2 VCF", "EG 3 PITCH", "EG 4 MOD" }, 87, [&p] (int e)
    {
        auto c = std::make_unique<Section> (p, ""); auto P_ = [e] (int f) { return P::env (e, f); };
        c->live (c->put<EnvelopeView> (0, 2, 216, 62, p, e));
        c->menu (224, 2, 60, P_ (Env::loop)); c->menu (288, 2, 60, P_ (Env::retrig)); c->lamp (224, 24, 60, P_ (Env::sync), "SYNC");
        const char* n[] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE", "AMOUNT", "VELOCITY" }; const int f[] = { Env::attack, Env::decay, Env::sustain, Env::release, Env::amount, Env::vel };
        for (int i = 0; i < 4; ++i) c->knob (i * 55, 66, 48, P_ (f[i]), n[i]);
        for (int i = 4; i < 6; ++i) c->knob (238 + (i - 4) * 55, 66, 48, P_ (f[i]), n[i], Knob::Metal);
        return c;
    });
    s->show (0); return s;
}
SP makeLfos (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Paged> (p, juce::StringArray { "LFO 1", "LFO 2", "LFO 3", "GLOBAL", "USER WAVE" }, 69, [&p] (int e)
    {
        auto c = std::make_unique<Section> (p, "");
        if (e == 4) { auto* l = c->lane (0, 2, 348, 74, 16, StepLane::Bars, [] (int i) { return P::lfoUser (i); }); l->curve = true; c->text ("Shape of the USER waveform, shared by all LFOs", 0, 78, 348, juce::Justification::centredLeft, 10.8f, theme::text, theme::Face::Plain); return c; }
        auto P_ = [e] (int f) { return P::lfo (e, f); };
        c->menu (0, 2, 84, P_ (Lfo::wave)); c->lamp (90, 2, 52, P_ (Lfo::sync), "SYNC"); c->menu (146, 2, 62, P_ (Lfo::division)); c->lamp (214, 2, 64, P_ (Lfo::retrig), "RETRIG"); c->lamp (284, 2, 64, P_ (Lfo::unipolar), "UNI");
        const char* n[] = { "RATE", "DEPTH", "FADE IN", "DELAY", "PHASE" }; const int f[] = { Lfo::rate, Lfo::depth, Lfo::fade, Lfo::delay, Lfo::phase };
        for (int i = 0; i < 5; ++i) c->knob (8 + i * 71, 25, 46, P_ (f[i]), n[i]);
        return c;
    });
    s->show (0); return s;
}
SP makeCharacter (MonoPolyXProcessor& p)
{
    auto s = std::make_unique<Section> (p, "ANALOG CHARACTER");
    s->segs (0, 26, 168, P::chProfile, { "CLEAN", "VINTAGE", "AGED" }); s->text ("UNIT SERIAL", 224, 28, 60, juce::Justification::centredRight); s->menu (290, 26, 58, P::chSeed);
    const char* n[] = { "AMOUNT", "DRIFT", "SPREAD", "TOLER.", "FILTER", "NOISE", "VOICE", "INSTAB." };
    for (int i = 0; i < 8; ++i) s->knob (i * 44, 48, 38, P::chAmount + i, n[i], i == 0 ? Knob::Metal : Knob::Black);
    return s;
}

// ----------------------------------------------------------------- BOTTOM ----
static SP arpPage (MonoPolyXProcessor& p)
{
    auto c = std::make_unique<Section> (p, "");
    c->lamp (0, 4, 66, P::arpOn, "ARP ON"); c->lamp (72, 4, 62, P::arpLatch, "LATCH"); c->menu (140, 4, 78, P::arpPattern); c->text ("OCT", 226, 6, 22); c->segs (250, 4, 76, P::arpOctaves, { "1", "2", "3", "4" });
    c->lamp (0, 27, 66, P::arpSync, "SYNC"); c->menu (72, 27, 62, P::arpDivision); c->menu (140, 27, 78, P::arpDirection); c->menu (226, 27, 100, P::arpPriority);
    c->lamp (0, 50, 130, P::arpOscSeq, "OSC SEQUENCE"); c->lamp (140, 50, 78, P::arpMidiOut, "MIDI OUT");
    const char* n[] = { "RATE", "GATE", "SWING", "ACCENT", "VELOCITY", "LENGTH" }; const int f[] = { P::arpRate, P::arpGate, P::arpSwing, P::arpAccent, P::arpVelocity, P::arpLength };
    for (int i = 0; i < 6; ++i) c->knob (i * 55, 78, 46, f[i], n[i]);
    const int x = 400, w = 748; const char* rows[] = { "STEP", "ACCENT", "RATCHET", "OSC 1-4" }; const int ys[] = { 14, 48, 78, 108 }, hs[] = { 26, 22, 22, 24 }; const StepLane::Kind ks[] = { StepLane::Toggles, StepLane::Accents, StepLane::Counts, StepLane::Masks }; const int fs[] = { ArpS::on, ArpS::accent, ArpS::ratchet, ArpS::oscMask };
    for (int r = 0; r < 4; ++r)
    {
        c->text (rows[r], x - 56, ys[r] + hs[r] / 2 - 7, 50, juce::Justification::centredRight);
        auto* l = c->lane (x, ys[r], w, hs[r], 16, ks[r], [r, fs] (int i) { return P::arpS (i, fs[r]); }); l->playhead = [&p] { return p.engine.display.arpStep.load(); };
        auto* len = p.state.getRawParameterValue ("arp_length"); l->length = [len] { return (int) len->load(); };
    }
    for (int i = 0; i < 16; ++i) c->text (juce::String (i + 1), x + i * w / 16, 0, w / 16, juce::Justification::centred, 9.8f, i % 4 == 0 ? theme::red : theme::text);
    return c;
}

struct SeqPage : Section
{
    explicit SeqPage (MonoPolyXProcessor& p) : Section (p, "")
    {
        lamp (0, 4, 66, P::seqOn, "SEQ ON"); menu (72, 4, 62, P::seqDivision); lamp (140, 4, 56, P::seqSync, "SYNC"); menu (202, 4, 80, P::seqDirection);
        menu (0, 27, 134, P::seqPolicy); lamp (140, 27, 78, P::seqMidiOut, "MIDI OUT");
        button (0, 50, 52, "COPY", [this] { clip().clear(); each ([&] (int i) { clip().push_back (value (i)); }); });
        button (56, 50, 52, "PASTE", [this] { size_t k = 0; if (! clip().empty()) each ([&] (int i) { set (i, clip()[k++]); }); });
        button (112, 50, 62, "RANDOM", [this] { static const int sc[] = { 0, 0, 0, 3, 5, 7, 10, 12, -5, 12, 7, -12 }; auto& r = juce::Random::getSystemRandom(); for (int s = 0; s < 16; ++s) { set (P::seqS (s, SeqS::pitch), (float) sc[r.nextInt (12)]); set (P::seqS (s, SeqS::on), r.nextFloat() < 0.8f ? 1.f : 0.f); set (P::seqS (s, SeqS::vel), 0.5f + 0.5f * r.nextFloat()); set (P::seqS (s, SeqS::slide), r.nextFloat() < 0.15f ? 1.f : 0.f); } });
        button (178, 50, 48, "CLEAR", [this] { each ([&] (int i) { set (i, paramTable()[(size_t) i].def); }); });
        button (230, 50, 92, "EXPORT MIDI", [this] { exportMidi(); });
        const char* n[] = { "RATE", "SWING", "RANDOMIZE", "VARIATION", "LENGTH" }; const int f[] = { P::seqRate, P::seqSwing, P::seqRandom, P::seqVariation, P::seqLength };
        for (int i = 0; i < 5; ++i) knob (4 + i * 64, 78, 46, f[i], n[i]);
        const char* t[] = { "PITCH", "GATE", "VEL", "PROB", "MOD" };
        for (int i = 0; i < 5; ++i) { auto* b = button (338, 14 + i * 14, 50, t[i], [this, i] { choose (i); }); b->setSize (50, 14); tabs.push_back (b); }
        const int x = 400, w = 748; auto wire = [&] (StepLane* l) { l->playhead = [&p] { return p.engine.display.seqStep.load(); }; auto* len = p.state.getRawParameterValue ("seq_length"); l->length = [len] { return (int) len->load(); }; };
        const int fs[] = { SeqS::pitch, SeqS::gate, SeqS::vel, SeqS::prob, SeqS::mod };
        for (int k = 0; k < 5; ++k) { const int ff = fs[k]; auto* l = lane (x, 14, w, 70, 16, StepLane::Bars, [ff] (int i) { return P::seqS (i, ff); }); wire (l); big.push_back (l); }
        const char* rows[] = { "ON", "SLIDE", "RATCHET" }; const StepLane::Kind ks[] = { StepLane::Toggles, StepLane::Accents, StepLane::Counts }; const int fr[] = { SeqS::on, SeqS::slide, SeqS::ratchet };
        for (int r = 0; r < 3; ++r) { const int ff = fr[r]; text (rows[r], x - 62, 90 + r * 16, 50, juce::Justification::centredRight); wire (lane (x, 88 + r * 16, w, 15, 16, ks[r], [ff] (int i) { return P::seqS (i, ff); })); }
        for (int i = 0; i < 16; ++i) text (juce::String (i + 1), x + i * w / 16, 0, w / 16, juce::Justification::centred, 9.8f, i % 4 == 0 ? theme::red : theme::text);
        choose (0);
    }
    void choose (int k) { for (int i = 0; i < 5; ++i) { big[(size_t) i]->setVisible (i == k); tabs[(size_t) i]->setToggleState (i == k, juce::dontSendNotification); } }
    static std::vector<float>& clip() { static std::vector<float> c; return c; }
    template <class F> void each (F f) { for (int s = 0; s < 16; ++s) for (int k = 0; k < SeqS::COUNT; ++k) f (P::seqS (s, k)); }
    float value (int i) const { return proc.state.getRawParameterValue (paramTable()[(size_t) i].id)->load(); }
    void set (int i, float v) { auto* q = proc.state.getParameter (paramTable()[(size_t) i].id); q->beginChangeGesture(); q->setValueNotifyingHost (paramTable()[(size_t) i].toNorm (v)); q->endChangeGesture(); }
    juce::MidiFile midiFile() const
    {
        juce::MidiMessageSequence m; const double tpq = 960, st = divisionBeats ((int) value (P::seqDivision)) * tpq; const int len = (int) value (P::seqLength); const double sw = value (P::seqSwing) * 0.5;
        m.addEvent (juce::MidiMessage::tempoMetaEvent (juce::roundToInt (60000000.0 / juce::jmax (1.f, proc.engine.display.bpm.load()))), 0);
        for (int s = 0; s < len; ++s)
        {
            if (value (P::seqS (s, SeqS::on)) < 0.5f) continue; const int r = (int) value (P::seqS (s, SeqS::ratchet)), note = juce::jlimit (0, 127, 60 + (int) value (P::seqS (s, SeqS::pitch))); const double t0 = (s + (s & 1 ? sw : 0)) * st, dur = (s & 1 ? 1 - sw : 1 + sw) * st / r;
            for (int k = 0; k < r; ++k) { const bool sl = value (P::seqS (s, SeqS::slide)) > 0.5f && k == r - 1; m.addEvent (juce::MidiMessage::noteOn (1, note, (juce::uint8) juce::jlimit (1, 127, juce::roundToInt (127.f * value (P::seqS (s, SeqS::vel))))), t0 + k * dur); m.addEvent (juce::MidiMessage::noteOff (1, note), t0 + k * dur + dur * (sl ? 1.02 : 0.98 * value (P::seqS (s, SeqS::gate)))); }
        }
        m.updateMatchedPairs(); juce::MidiFile f; f.setTicksPerQuarterNote (960); f.addTrack (m); return f;
    }
    void exportMidi()
    {
        chooser = std::make_unique<juce::FileChooser> ("Export pattern", juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile (proc.presets.currentName() + ".mid"), "*.mid");
        juce::Component::SafePointer<SeqPage> self (this);
        chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting, [self] (const juce::FileChooser& c) { if (! self || c.getResult() == juce::File()) return; auto f = c.getResult().withFileExtension ("mid"); f.deleteFile(); if (auto o = f.createOutputStream()) self->midiFile().writeTo (*o); });
    }
    std::vector<StepLane*> big; std::vector<juce::TextButton*> tabs; std::unique_ptr<juce::FileChooser> chooser;
};

static SP fxPage (MonoPolyXProcessor& p)
{
    auto c = std::make_unique<Section> (p, "");
    struct M { const char* n; int on, mode, first, count, mix; std::vector<const char*> k; };
    const std::vector<M> ms { { "CHORUS", P::choOn, P::choMode, P::choRate, 2, P::choMix, { "RATE", "DEPTH" } }, { "DRIVE", P::drvOn, P::drvMode, P::drvAmount, 2, P::drvMix, { "AMOUNT", "TONE" } },
                              { "DELAY", P::dlyOn, P::dlyMode, P::dlyFeedback, 2, P::dlyMix, { "FEEDB.", "TONE" } }, { "REVERB", P::revOn, P::revMode, P::revSize, 3, P::revMix, { "SIZE", "DAMP", "PRE" } } };
    const int xs[] = { 0, 184, 368, 602 }; int k = 0;
    for (auto& m : ms)
    {
        const int x = xs[k]; c->lamp (x, 4, 74, m.on, m.n); c->menu (x + 80, 4, 84, m.mode);
        int kx = x; if (k == 2) { c->knob (kx, 30, 44, P::dlyTime, "TIME"); kx += 53; c->lamp (x, 90, 50, P::dlySync, "SYNC"); c->menu (x + 54, 90, 60, P::dlyDivision); }
        for (int i = 0; i < m.count; ++i) c->knob (kx + i * 53, 30, 44, m.first + i, m.k[(size_t) i]);
        c->knob (kx + m.count * 53, 30, 44, m.mix, "MIX", Knob::Metal);
        const int io = k == 2 ? x + 124 : x; c->knob (io, 92, 34, m.mix + 1, "IN"); c->knob (io + 44, 92, 34, m.mix + 2, "OUT");
        if (k == 0) { c->text ("ORDER", x + 92, 92, 60); c->menu (x + 92, 107, 72, P::fxOrder); }
        ++k;
    }
    const int x = 836; c->lamp (x, 4, 90, P::mstOn, "MASTER FX"); c->lamp (x + 96, 4, 100, P::mstCompOn, "COMPRESSOR"); c->lamp (x + 202, 4, 72, P::mstLimitOn, "LIMITER");
    const char* n[] = { "WIDTH", "THRESH.", "RATIO", "CEILING", "MIX" }; const int f[] = { P::mstWidth, P::mstCompThresh, P::mstCompRatio, P::mstCeiling, P::mstMix };
    for (int i = 0; i < 5; ++i) c->knob (x + i * 57, 30, 44, f[i], n[i], i == 4 ? Knob::Metal : Knob::Black);
    c->knob (x, 92, 34, P::mstIn, "IN"); c->knob (x + 44, 92, 34, P::mstOut, "OUT");
    return c;
}
static SP modPage (MonoPolyXProcessor& p)
{
    auto c = std::make_unique<Section> (p, "");
    for (int col = 0; col < 2; ++col)
    {
        const int x = col * 582; const char* h[] = { "SOURCE", "VIA", "DESTINATION", "AMOUNT", "POLARITY", "CURVE", "SMOOTH" }; const int hx[] = { 20, 124, 212, 320, 370, 436, 514 }, hw[] = { 100, 84, 104, 44, 62, 74, 44 };
        for (int i = 0; i < 7; ++i) c->text (h[i], x + hx[i], 0, hw[i], i == 3 || i == 6 ? juce::Justification::centred : juce::Justification::centredLeft, 10.f, theme::ink);
        for (int r = 0; r < 8; ++r)
        {
            const int s = col * 8 + r, y = 13 + r * 16; auto P_ = [s] (int f) { return P::mod (s, f); }; c->text (juce::String (s + 1), x, y, 15, juce::Justification::centredRight, 11.f, theme::ink);
            const int fs[] = { Mod::source, Mod::via, Mod::dest, -1, Mod::polarity, Mod::curve }; for (int i = 0; i < 6; ++i) if (fs[i] >= 0) c->put<Menu> (x + hx[i], y, hw[i], 15, p, P_ (fs[i]));
            for (int i : { 3, 6 }) c->lane (x + hx[i], y, hw[i], 15, 1, StepLane::Bars, [s, i] (int) { return P::mod (s, i == 3 ? Mod::amount : Mod::smooth); });
        }
    }
    return c;
}
struct MotionPage : Section
{
    explicit MotionPage (MonoPolyXProcessor& p) : Section (p, "")
    {
        lamp (0, 4, 88, P::moOn, "MOTION ON"); lamp (94, 4, 56, P::moLoop, "LOOP"); lamp (156, 4, 56, P::moSync, "SYNC"); menu (0, 27, 88, P::moShape); menu (94, 27, 56, P::moDivision); knob (166, 28, 48, P::moLength, "LENGTH");
        const char* n[] = { "PITCH", "PWM", "OSC LEVEL", "CUTOFF", "RESONANCE", "X-MOD", "STEREO" };
        for (int i = 0; i < 7; ++i) { const int x = 250 + i * 129; auto* l = lane (x, 4, 121, 78, 8, StepLane::Bars, [i] (int k) { return P::moPt (i, k); }); l->curve = true; knob (x + 38, 84, 46, P::moAmt (i), n[i]); }
        text ("Runs over the life of", 0, 86, 160, juce::Justification::centredLeft, 11.f, theme::text, theme::Face::Plain); text ("a note, or with the bar", 0, 99, 160, juce::Justification::centredLeft, 11.f, theme::text, theme::Face::Plain); text ("when SYNC + LOOP are on", 0, 112, 160, juce::Justification::centredLeft, 11.f, theme::text, theme::Face::Plain);
    }
};
static SP vcoPage (MonoPolyXProcessor& p)
{
    auto c = std::make_unique<Section> (p, "");
    c->text ("OSCILLATOR MATRIX", 0, 0, 200, juce::Justification::centredLeft, 12.f, theme::ink, theme::Face::Title);
    for (int i = 0; i < 4; ++i)
    {
        const int y = 20 + i * 28; auto P_ = [i] (int f) { return P::omat (i, f); };
        c->text (juce::String (i + 1), 0, y + 2, 12, juce::Justification::centredLeft, 12.f, theme::ink); c->segs (18, y, 80, P_ (OMat::src), { "1", "2", "3", "4" }); c->text (">", 101, y + 2, 12, juce::Justification::centred, 13.f, theme::ink);
        c->segs (116, y, 80, P_ (OMat::dst), { "1", "2", "3", "4" }); c->segs (204, y, 176, P_ (OMat::type), { "OFF", "SYNC", "RING", "X-MOD", "FM" }); c->lane (388, y, 88, 18, 1, StepLane::Bars, [i] (int) { return P::omat (i, OMat::amount); });
    }
    c->text ("FROM", 18, 7, 80, juce::Justification::centredRight, 10.f); c->text ("TO", 116, 7, 80, juce::Justification::centredRight, 10.f); c->text ("INTENSITY", 388, 7, 88, juce::Justification::centred, 10.f);
    for (int i = 0; i < 4; ++i)
    {
        const int x = 512 + i * 162; auto P_ = [i] (int f) { return P::osc (i, f); };
        c->text ("OSC " + juce::String (i + 1), x, 0, 60, juce::Justification::centredLeft, 12.f, theme::ink, theme::Face::Title); c->lamp (x, 20, 66, P_ (Osc::on), "ENABLE"); c->segs (x + 72, 20, 76, P_ (Osc::route), { "A+B", "A", "B" });
        c->knob (x, 48, 44, P_ (Osc::morph), "MORPH"); c->knob (x + 52, 48, 44, P_ (Osc::drift), "DRIFT"); c->knob (x + 104, 48, 44, P_ (Osc::phase), "PHASE"); c->lamp (x, 112, 148, P_ (Osc::phaseReset), "PHASE RESET");
    }
    return c;
}
static SP setupPage (MonoPolyXProcessor& p)
{
    auto c = std::make_unique<Section> (p, "");
    auto head = [&] (const char* t, int x) { c->text (t, x, 0, 200, juce::Justification::centredLeft, 12.f, theme::ink, theme::Face::Title); };
    head ("UNISON / STACK", 0); c->knob (0, 18, 46, P::uniVoices, "VOICES"); c->knob (55, 18, 46, P::uniDetune, "DETUNE"); c->knob (110, 18, 46, P::uniSpread, "SPREAD"); c->knob (165, 18, 46, P::stereoDist, "STEREO");
    c->text ("STACK", 0, 88, 34); c->segs (38, 86, 66, P::stackSize, { "2", "3", "4" }); c->text ("STEAL", 0, 112, 34); c->menu (38, 110, 78, P::stealMode);
    head ("CHORD MEMORY", 246); c->text ("NOTES", 246, 24, 34); c->segs (286, 22, 92, P::chordSize, { "1", "2", "3", "4" }); c->knob (246, 50, 44, P::chord2, "2ND"); c->knob (296, 50, 44, P::chord3, "3RD"); c->knob (346, 50, 44, P::chord4, "4TH");
    head ("KEYBOARD", 424); c->knob (424, 18, 46, P::transpose, "TRANSPOSE"); c->knob (480, 18, 46, P::octaveShift, "OCTAVE"); c->knob (536, 18, 46, P::velCurve, "VEL CURVE"); c->lamp (424, 86, 60, P::splitOn, "SPLIT"); c->menu (490, 86, 60, P::splitNote); c->text ("Split divides DUO into two zones", 424, 112, 190, juce::Justification::centredLeft, 11.f, theme::text, theme::Face::Plain);
    head ("WHEELS & MPE", 640); c->knob (640, 18, 46, P::bendRange, "BEND"); c->knob (696, 18, 46, P::mpeRange, "MPE BEND"); c->lamp (640, 86, 60, P::mpeOn, "MPE"); c->text ("MATRIX CC", 640, 112, 58); c->menu (700, 110, 48, P::ccNumber);
    head ("CLOCK", 800); c->segs (800, 22, 186, P::clockSource, { "HOST", "MIDI", "INTERNAL" }); c->knob (800, 50, 46, P::clockBpm, "TEMPO");
    c->text ("Right-click any control for MIDI Learn,", 880, 60, 270, juce::Justification::centredLeft, 11.f, theme::text, theme::Face::Plain); c->text ("reset or exact entry. Shift = fine.", 880, 74, 270, juce::Justification::centredLeft, 11.f, theme::text, theme::Face::Plain);
    c->button (1016, 22, 132, "ALL NOTES OFF", [&p] { p.keyboard.allNotesOff (0); p.reset(); });
    return c;
}
SP makeBottom (MonoPolyXProcessor& p, int start)
{
    auto s = std::make_unique<Paged> (p, juce::StringArray { "ARPEGGIATOR", "SEQUENCER", "EFFECTS", "MOD MATRIX", "MOTION", "OSC MATRIX", "VOICE & MIDI" }, 116, [&p] (int i) -> SP
    { switch (i) { case 0: return arpPage (p); case 1: return std::make_unique<SeqPage> (p); case 2: return fxPage (p); case 3: return modPage (p); case 4: return std::make_unique<MotionPage> (p); case 5: return vcoPage (p); default: return setupPage (p); } });
    s->show (start); return s;
}
}
