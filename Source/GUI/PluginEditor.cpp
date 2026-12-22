#include "PluginEditor.h"
using namespace gui;

struct MonoPolyXEditor::Canvas : juce::Component
{
    void paint (juce::Graphics& g) override
    {
        const auto r = getLocalBounds().toFloat();
        g.setGradientFill (juce::ColourGradient (theme::frame.brighter (0.08f), 0, 0, theme::frameDark, 0, r.getBottom(), false)); g.fillRect (r);
        juce::Random rnd (7);                              // brushed grain of the frame
        for (int y = 0; y < H; ++y) { g.setColour ((rnd.nextBool() ? juce::Colours::white : juce::Colours::black).withAlpha (0.035f * rnd.nextFloat())); g.fillRect (0, y, W, 1); }
        const auto p = Rf (12, 70, W - 24, 622); g.setColour (juce::Colours::black.withAlpha (0.35f)); g.fillRoundedRectangle (p.expanded (1.5f).translated (0, 1), 6.f);
        g.setGradientFill (juce::ColourGradient (theme::panel.brighter (0.35f), 0, p.getY(), theme::panel, 0, p.getBottom(), false)); g.fillRoundedRectangle (p, 5.f);
        g.setColour (theme::ink.withAlpha (0.7f)); for (float x : { 450.f, 824.f }) g.fillRect (Rf (x, 80, 1, 402)); g.fillRect (Rf (12, 492, W - 24, 1));
        for (auto c : { juce::Point<float> (21, 79), { W - 21.f, 79 }, { 21, 683 }, { W - 21.f, 683 } })        // panel screws
        {
            const auto s = Rf (9, 9).withCentre (c); g.setGradientFill (juce::ColourGradient (juce::Colour (0xffd8d6cf), s.getX(), s.getY(), juce::Colour (0xff94928b), s.getRight(), s.getBottom(), false)); g.fillEllipse (s); g.setColour (theme::frameDark); g.drawEllipse (s, 0.7f); g.drawLine (juce::Line<float> (c.translated (-3, 2), c.translated (3, -2)), 1.1f);
        }
    }
};
struct MonoPolyXEditor::Header : Section
{
    Header (MonoPolyXProcessor& p, MonoPolyXEditor& e) : Section (p, {}), ed (e)
    {
        setInterceptsMouseClicks (true, true);
        button (300, 11, 26, "<", [&p] { p.presets.step (-1); }); button (300, 33, 26, ">", [&p] { p.presets.step (1); });
        button (704, 11, 54, "SAVE", [this, &p] { auto* c = p.presets.current(); if (c && ! c->factory) p.presets.save(); else ed.browser->saveAsDialog(); }); button (704, 33, 54, "BROWSE", [this] { ed.showBrowser (! ed.browser->isVisible()); });
        a = button (770, 11, 26, "A", [&p] { p.presets.selectSlot (0); }); b = button (770, 33, 26, "B", [&p] { p.presets.selectSlot (1); }); button (800, 11, 48, "COPY", [&p] { p.presets.copySlotToOther(); })->setTooltip ("Copy this sound to the other slot");
        button (800, 33, 48, "ZOOM", [this] { juce::PopupMenu m; const int z[] = { 50, 75, 100, 125, 150 }; for (int i : z) m.addItem (i, juce::String (i) + " %", true, juce::roundToInt (100.f * (float) ed.getWidth() / W) == i); m.showMenuAsync (juce::PopupMenu::Options(), [this] (int r) { if (r) ed.setSize (W * r / 100, H * r / 100); }); });
        tune = std::make_unique<Knob> (p, P::masterTune, ""); vol = std::make_unique<Knob> (p, P::masterVolume, "", Knob::Metal); addAndMakeVisible (*tune); addAndMakeVisible (*vol); tune->setBounds (1016, 6, 46, 46); vol->setBounds (1114, 2, 54, 54);
    }
    void mouseDown (const juce::MouseEvent& e) override { if (disp.contains (e.position)) ed.showBrowser (! ed.browser->isVisible()); }
    void refresh() override
    {
        auto& pm = proc.presets; a->setToggleState (pm.slot() == 0, juce::dontSendNotification); b->setToggleState (pm.slot() == 1, juce::dontSendNotification); if (++n % 6) return;
        const auto* c = pm.current(); auto& d = proc.engine.display; const juce::String nm = pm.currentName() + (pm.isModified() ? " *" : ""), sub = c ? (c->factory ? "FACTORY   " : "USER   ") + c->category.toUpperCase() + (c->family.isNotEmpty() ? "   " + c->family : juce::String()) : juce::String ("INIT");
        const juce::String st = "VOICES " + juce::String (d.voices.load()) + "   CPU " + juce::String (juce::roundToInt (proc.cpu.load() * 100.f)) + "%", st2 = proc.learning() >= 0 ? "MOVE A MIDI CONTROLLER" : juce::String (d.bpm.load(), 1) + " BPM";
        if (nm + sub + st + st2 != all) { all = nm + sub + st + st2; name = nm; info = sub; right = st; right2 = st2; repaint(); }
    }
    void paint (juce::Graphics& g) override
    {
        theme::label (g, "MONO/POLY", Rf (12, 8, 190, 32), 33.f, juce::Justification::centredLeft, theme::pointer, theme::Face::Title); const float w = juce::GlyphArrangement::getStringWidth (theme::font (theme::Face::Title, 33.f), "MONO/POLY "); theme::label (g, "X", Rf (12 + w, 8, 40, 32), 33.f, juce::Justification::centredLeft, theme::amber, theme::Face::Title);
        theme::label (g, "FOUR OSCILLATOR SYNTHESIZER", Rf (13, 38, 240, 14), 10.f, juce::Justification::centredLeft, theme::pointer.withAlpha (0.7f), theme::Face::Wide);
        theme::drawDisplay (g, disp); theme::label (g, name, disp.reduced (12, 0).withHeight (27).translated (0, 2), 20.f, juce::Justification::centredLeft, theme::glow); theme::label (g, info, disp.reduced (12, 0).withTrimmedTop (25).withHeight (13), 11.5f, juce::Justification::centredLeft, theme::amber.withAlpha (0.9f));
        theme::label (g, right, disp.reduced (12, 0).withHeight (25).translated (0, 2), 11.5f, juce::Justification::centredRight, theme::glowDim); theme::label (g, right2, disp.reduced (12, 0).withTrimmedTop (25).withHeight (13), 11.5f, juce::Justification::centredRight, proc.learning() >= 0 ? theme::amber : theme::glowDim);
        theme::label (g, "TUNE", Rf (972, 14, 40, 14), 11.f, juce::Justification::centredRight, theme::pointer); theme::label (g, tune->valueText(), Rf (962, 28, 50, 14), 11.f, juce::Justification::centredRight, theme::amber, theme::Face::Plain);
        theme::label (g, "VOLUME", Rf (1064, 14, 46, 14), 11.f, juce::Justification::centredRight, theme::pointer); theme::label (g, vol->valueText(), Rf (1060, 28, 50, 14), 11.f, juce::Justification::centredRight, theme::amber, theme::Face::Plain);
    }
    MonoPolyXEditor& ed; const Rf disp { 332, 11, 364, 41 }; juce::TextButton *a = nullptr, *b = nullptr; std::unique_ptr<Knob> tune, vol; juce::String name { "Init" }, info, right, right2, all; int n = 5;
};
// Playable keyboard; key height sets the velocity. Shows arpeggiated and external notes too.
struct MonoPolyXEditor::Keys : juce::Component
{
    static constexpr int lo = 24, hi = 96, whites = 43;
    explicit Keys (juce::MidiKeyboardState& s) : state (s) {}
    static bool black (int n) { return (0b010101001010 >> (n % 12) & 1) != 0; }
    Rf key (int n) const
    {
        static constexpr int idx[] = { 0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6 }; const float w = (float) getWidth() / whites, x = (float) ((n - lo) / 12 * 7 + idx[n % 12]) * w;
        return black (n) ? Rf (x + w * 0.68f, 0, w * 0.64f, (float) getHeight() * 0.6f) : Rf (x, 0, w, (float) getHeight());
    }
    int at (juce::Point<float> p) const { for (bool b : { true, false }) for (int n = lo; n <= hi; ++n) if (black (n) == b && key (n).contains (p)) return n; return -1; }
    void refresh() { std::array<bool, 128> d {}; for (size_t n = 0; n < 128; ++n) d[n] = state.isNoteOnForChannels (0xffff, (int) n); if (d != down) { down = d; repaint(); } }
    void paint (juce::Graphics& g) override
    {
        for (bool b : { false, true })
            for (int n = lo; n <= hi; ++n)
            {
                if (black (n) != b) continue; const auto r = key (n).reduced (b ? 0.f : 0.6f, 0); const bool d = down[(size_t) n];
                const auto c = b ? theme::knob : juce::Colour (0xfff6f3ea); g.setGradientFill (juce::ColourGradient (d ? theme::amber.darker (b ? 0.35f : 0.f) : c.darker (b ? 0.f : 0.12f), 0, 0, d ? theme::amber : b ? c.brighter (0.16f) : c, 0, r.getHeight() * (b ? 1.f : 0.18f), false)); g.fillRoundedRectangle (r.withTrimmedTop (-3), b ? 2.f : 2.5f);
                if (! b && n % 12 == 0) theme::label (g, "C" + juce::String (n / 12 - 1), r.withTrimmedTop (r.getHeight() - 16), 10.f, juce::Justification::centred, theme::ink);
            }
        g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.4f), 0, 0, juce::Colours::transparentBlack, 0, 6, false)); g.fillRect (0, 0, getWidth(), 6);
    }
    void mouseDown (const juce::MouseEvent& e) override { move (e); }
    void mouseDrag (const juce::MouseEvent& e) override { move (e); }
    void mouseUp (const juce::MouseEvent&) override { if (cur >= 0) state.noteOff (1, cur, 0); cur = -1; }
    void move (const juce::MouseEvent& e) { const int n = at (e.position); if (n == cur) return; if (cur >= 0) state.noteOff (1, cur, 0); cur = n; if (n >= 0) state.noteOn (1, n, juce::jlimit (0.15f, 1.f, 0.25f + 0.8f * e.position.y / key (n).getHeight())); }
    juce::MidiKeyboardState& state; std::array<bool, 128> down {}; int cur = -1;
};
// Spring-loaded pitch wheel and modulation wheel, sent as ordinary MIDI.
struct Wheel : juce::Component
{
    Wheel (bool b, std::function<void (float)> f) : bend (b), send (std::move (f)) {}
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (1); theme::label (g, bend ? "BEND" : "MOD", r.removeFromBottom (12), 10.5f, juce::Justification::centred, theme::pointer); r = r.withSizeKeepingCentre (26, r.getHeight()); g.setColour (juce::Colours::black.withAlpha (0.5f)); g.fillRoundedRectangle (r, 4); r.reduce (3, 3);
        juce::ColourGradient gr (juce::Colour (0xff0a0a0b), 0, r.getY(), juce::Colour (0xff0a0a0b), 0, r.getBottom(), false); gr.addColour (0.5, juce::Colour (0xff4a4b4e)); g.setGradientFill (gr); g.fillRoundedRectangle (r, 3);
        const float y = r.getBottom() - 5 - (bend ? v * 0.5f + 0.5f : v) * (r.getHeight() - 10); g.setColour (theme::pointer); g.fillRect (Rf (r.getX() + 1, y - 1.2f, r.getWidth() - 2, 2.4f));
    }
    void mouseDown (const juce::MouseEvent& e) override { mouseDrag (e); }
    void mouseDrag (const juce::MouseEvent& e) override { const float t = juce::jlimit (0.f, 1.f, 1.f - (e.position.y - 6) / ((float) getHeight() - 26)); v = bend ? t * 2 - 1 : t; send (v); repaint(); }
    void mouseUp (const juce::MouseEvent&) override { if (bend) { v = 0; send (0); repaint(); } }
    bool bend; float v = 0; std::function<void (float)> send;
};

MonoPolyXEditor::MonoPolyXEditor (MonoPolyXProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    juce::LookAndFeel::setDefaultLookAndFeel (&look); setLookAndFeel (&look); setWantsKeyboardFocus (false);
    canvas = std::make_unique<Canvas>(); addAndMakeVisible (*canvas); canvas->setBounds (0, 0, W, H); canvas->setBufferedToImage (false);
    header = std::make_unique<Header> (p, *this); canvas->addAndMakeVisible (*header); header->setBounds (0, 6, W, 60);
    auto add = [this] (std::unique_ptr<Section> s, int x, int y, int w, int h) { canvas->addAndMakeVisible (*s); s->setBounds (x, y, w, h); panels.push_back (std::move (s)); };
    add (makeOscillators (p), 20, 88, 424, 252); add (makeInteraction (p), 20, 352, 424, 130);
    add (makeFilterA (p), 457, 88, 360, 226); add (makeFilterB (p), 457, 318, 360, 100); add (makeVoice (p), 457, 418, 360, 70);
    add (makeEnvelopes (p), 832, 88, 348, 156); add (makeLfos (p), 832, 256, 348, 112); add (makeCharacter (p), 832, 378, 348, 104);
    bottom = makeBottom (p); canvas->addAndMakeVisible (*bottom); bottom->setBounds (26, 500, W - 52, 188);
    keys = std::make_unique<Keys> (p.keyboard); canvas->addAndMakeVisible (*keys); keys->setBounds (12 + 112, 700, W - 24 - 112, 92);
    auto wheel = [&] (bool b, int x, std::function<void (float)> f) { auto s = std::make_unique<Section> (p, juce::String()); s->put<Wheel> (0, 0, 50, 92, b, std::move (f)); add (std::move (s), x, 700, 50, 92); };
    wheel (true, 14, [&p] (float v) { p.uiBend (v); }); wheel (false, 66, [&p] (float v) { p.uiMod (v); });
    browser = std::make_unique<PresetBrowser> (p); canvas->addChildComponent (*browser); browser->setBounds (12, 70, W - 24, 622);
    setResizable (true, true); limits.setFixedAspectRatio ((double) W / H); limits.setSizeLimits (W / 2, H / 2, W * 3 / 2, H * 3 / 2); setConstrainer (&limits);
    setSize (p.editorSize.x, p.editorSize.x * H / W); startTimerHz (30);
}
MonoPolyXEditor::~MonoPolyXEditor() { stopTimer(); setLookAndFeel (nullptr); juce::LookAndFeel::setDefaultLookAndFeel (nullptr); }
void MonoPolyXEditor::paint (juce::Graphics& g) { g.fillAll (theme::frameDark); }
void MonoPolyXEditor::resized() { canvas->setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) W)); proc.editorSize = { getWidth(), getHeight() }; }
void MonoPolyXEditor::timerCallback() { header->refresh(); for (auto& s : panels) s->refresh(); bottom->refresh(); keys->refresh(); }
