#pragma once
#include "Instruments.h"

namespace gui
{
// A titled area of the front panel that owns its controls.
class Section : public juce::Component
{
public:
    Section (MonoPolyXProcessor& p, juce::String t) : proc (p), title (std::move (t)) { setInterceptsMouseClicks (false, true); }
    void paint (juce::Graphics& g) override
    {
        if (title.isNotEmpty()) { theme::label (g, title, Rf (0, 0, (float) getWidth(), 17), 15.f, juce::Justification::centredLeft, theme::ink, theme::Face::Title); g.setColour (theme::ink.withAlpha (0.7f)); g.fillRect (Rf (0, 18.f, (float) getWidth(), 1.f)); }
        for (auto& t : texts) theme::label (g, t.s, t.r, t.h, t.j, t.c, t.f);
    }
    template <class T, class... A> T* put (int x, int y, int w, int h, A&&... a) { auto* c = new T (std::forward<A> (a)...); owned.add (c); addAndMakeVisible (c); c->setBounds (x, y, w, h); return c; }
    Knob* knob (int x, int y, int d, int idx, const char* t, Knob::Style s = Knob::Black) { return put<Knob> (x, y, d, d + (*t ? 12 : 0), proc, idx, juce::String (t), s); }
    Menu* menu (int x, int y, int w, int idx, const char* t = "") { return put<Menu> (x, y, w, *t ? 30 : 18, proc, idx, juce::String (t)); }
    Segments* segs (int x, int y, int w, int idx, juce::StringArray n = {}, bool icons = false) { return put<Segments> (x, y, w, 18, proc, idx, n, icons); }
    Lamp* lamp (int x, int y, int w, int idx, const char* t) { return put<Lamp> (x, y, w, 18, proc, idx, juce::String (t)); }
    juce::TextButton* button (int x, int y, int w, const char* t, std::function<void()> f) { auto* b = put<juce::TextButton> (x, y, w, 18, juce::String (t)); b->onClick = std::move (f); b->setWantsKeyboardFocus (false); return b; }
    StepLane* lane (int x, int y, int w, int h, int n, StepLane::Kind k, std::function<int (int)> f) { auto* l = put<StepLane> (x, y, w, h, proc, n, k, std::move (f)); lanes.add (l); return l; }
    void text (juce::String s, int x, int y, int w, juce::Justification j = juce::Justification::centredLeft, float h = 11.f, juce::Colour c = theme::text, theme::Face f = theme::Face::Label) { texts.push_back ({ std::move (s), Rf ((float) x, (float) y, (float) w, h + 3), h, j, c, f }); }
    virtual void refresh() { for (auto* l : lanes) l->refresh(); for (auto& f : tickers) f(); }
    template <class T> T* live (T* t) { tickers.push_back ([t] { t->refresh(); }); return t; }
protected:
    struct Text { juce::String s; Rf r; float h; juce::Justification j; juce::Colour c; theme::Face f; };
    MonoPolyXProcessor& proc; juce::String title; std::vector<Text> texts; juce::OwnedArray<juce::Component> owned; juce::Array<StepLane*> lanes; std::vector<std::function<void()>> tickers;
};

// Section with pages; the content is rebuilt when another page is chosen.
class Paged : public Section
{
public:
    Paged (MonoPolyXProcessor& p, juce::StringArray names, int tabWidth, std::function<std::unique_ptr<Section> (int)> f);
    void paint (juce::Graphics&) override;
    void resized() override { if (page) page->setBounds (0, 24, getWidth(), getHeight() - 24); }
    void mouseDown (const juce::MouseEvent&) override;
    void show (int i);
    void refresh() override { if (page) page->refresh(); }
    int current = -1;
private:
    int tabAt (juce::Point<float>) const;
    juce::StringArray tabs; int tw; std::function<std::unique_ptr<Section> (int)> make; std::unique_ptr<Section> page;
};

std::unique_ptr<Section> makeOscillators (MonoPolyXProcessor&);
std::unique_ptr<Section> makeInteraction (MonoPolyXProcessor&);
std::unique_ptr<Section> makeFilterA (MonoPolyXProcessor&);
std::unique_ptr<Section> makeFilterB (MonoPolyXProcessor&);
std::unique_ptr<Section> makeVoice (MonoPolyXProcessor&);
std::unique_ptr<Section> makeEnvelopes (MonoPolyXProcessor&);
std::unique_ptr<Section> makeLfos (MonoPolyXProcessor&);
std::unique_ptr<Section> makeCharacter (MonoPolyXProcessor&);
std::unique_ptr<Section> makeBottom (MonoPolyXProcessor&, int startPage = 0);
}
