#pragma once
#include "../Plugin/PluginProcessor.h"
#include "Theme.h"

// Generic parameter-bound controls. They know parameter indices, never DSP.
namespace gui
{
using namespace mpx;
using Rf = juce::Rectangle<float>;

class ParamControl : public juce::Component, public juce::SettableTooltipClient
{
public:
    ParamControl (MonoPolyXProcessor& p, int idx, juce::String text = {})
        : proc (p), index (idx), def (paramTable()[(size_t) idx]), param (*p.state.getParameter (def.id)), caption (std::move (text)),
          attach (param, [this] (float v) { value = v; repaint(); if (onChange) onChange(); })
    {
        setTitle (def.name); setTooltip (def.name); attach.sendInitialUpdate(); setWantsKeyboardFocus (false); setRepaintsOnMouseActivity (true);
    }
    float get() const { return value; }
    void set (float v) { attach.setValueAsCompleteGesture (def.clamp (v)); }
    juce::String valueText() const { return valueToText (def, value); }
    std::function<void()> onChange;
    void mouseDown (const juce::MouseEvent& e) override { if (e.mods.isPopupMenu()) showMenu(); else press (e); }
    void mouseDoubleClick (const juce::MouseEvent&) override { if (resets()) set (def.def); }
    int parameterIndex() const { return index; }
protected:
    virtual void press (const juce::MouseEvent&) {}
    virtual bool resets() const { return false; }
    void showMenu()
    {
        juce::PopupMenu m; const int cc = proc.ccFor (index); juce::Component::SafePointer<ParamControl> self (this);
        m.addSectionHeader (def.name + "   " + valueText().toStdString());
        m.addItem (proc.learning() == index ? "Waiting for a controller..." : "MIDI Learn", [self] { if (self) self->proc.learn (self->index); });
        if (cc >= 0) m.addItem ("Forget CC " + juce::String (cc), [self] { if (self) self->proc.forget (self->index); });
        m.addItem ("Reset to default", [self] { if (self) self->set (self->def.def); });
        m.addItem ("Enter value...", [self] { if (self) self->typeValue(); });
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this));
    }
    void typeValue()
    {
        auto* w = new juce::AlertWindow (def.name, {}, juce::MessageBoxIconType::NoIcon, getTopLevelComponent()); w->addTextEditor ("v", valueText());
        w->addButton ("OK", 1, juce::KeyPress (juce::KeyPress::returnKey)); w->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey));
        juce::Component::SafePointer<ParamControl> self (this);
        w->enterModalState (true, juce::ModalCallbackFunction::create ([self, w] (int r) { if (r && self) self->set (textToValue (self->def, w->getTextEditorContents ("v"))); }), true);
    }
    bool showsValue() const { return isMouseOverOrDragging(); }
    MonoPolyXProcessor& proc; const int index; const ParamDef& def; juce::RangedAudioParameter& param; juce::String caption; float value = 0;
    juce::ParameterAttachment attach;
};

class Knob : public ParamControl
{
public:
    enum Style { Black, Metal, Large };
    Knob (MonoPolyXProcessor& p, int i, juce::String t, Style s = Black) : ParamControl (p, i, std::move (t)), style (s) {}
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); const auto cap = caption.isEmpty() ? Rf() : r.removeFromBottom (12.f);
        theme::drawKnob (g, r, def.toNorm (value), style == Metal, style == Large, def.min < 0 && def.max > 0);
        if (! cap.isEmpty()) theme::label (g, showsValue() ? valueText() : caption, cap.expanded (8, 0), 10.8f, juce::Justification::centred, showsValue() ? theme::red : theme::text);
    }
    void press (const juce::MouseEvent& e) override { attach.beginGesture(); start = def.toNorm (value); lastY = (float) e.y; down = true; e.source.enableUnboundedMouseMovement (true); }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (! down) return;
        start += (lastY - (float) e.position.y) / (e.mods.isShiftDown() || e.mods.isCommandDown() ? 1100.f : 170.f); lastY = e.position.y;
        start = juce::jlimit (0.f, 1.f, start); attach.setValueAsPartOfGesture (def.fromNorm (start));
    }
    void mouseUp (const juce::MouseEvent&) override { if (down) attach.endGesture(); down = false; }
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& w) override
    {
        const float d = (w.isReversed ? -w.deltaY : w.deltaY); if (d == 0.f) return;
        if (def.isInt || ! def.choices.empty()) set (value + (d > 0 ? 1.f : -1.f)); else set (def.fromNorm (def.toNorm (value) + d * 0.12f));
    }
    bool resets() const override { return true; }
private:
    Style style; float start = 0, lastY = 0; bool down = false;
};

class Menu : public ParamControl
{
public:
    using ParamControl::ParamControl;
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); if (caption.isNotEmpty()) theme::label (g, caption, r.removeFromBottom (12.f).expanded (6, 0), 10.8f);
        r = r.reduced (0.6f); g.setColour (isMouseOver() ? theme::well.brighter (0.5f) : theme::well); g.fillRoundedRectangle (r, 2.f);
        g.setColour (theme::ink.withAlpha (0.75f)); g.drawRoundedRectangle (r, 2.f, 1.f);
        juce::Path t; t.addTriangle (r.getRight() - 9, r.getCentreY() - 2, r.getRight() - 4, r.getCentreY() - 2, r.getRight() - 6.5f, r.getCentreY() + 2); g.fillPath (t);
        theme::label (g, valueText(), r.withTrimmedLeft (4).withTrimmedRight (10), juce::jmin (11.5f, r.getHeight() * 0.72f), juce::Justification::centredLeft, theme::ink.withAlpha (valueText() == "-" ? 0.4f : 1.f));
    }
    void press (const juce::MouseEvent&) override
    {
        juce::PopupMenu m; const int n = juce::roundToInt (def.max - def.min) + 1;
        for (int i = 0; i < n; ++i) m.addItem (i + 1, valueToText (def, def.min + (float) i), true, juce::roundToInt (value - def.min) == i);
        juce::Component::SafePointer<Menu> self (this);
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withMaximumNumColumns (3), [self] (int r) { if (r && self) self->set (self->def.min + (float) (r - 1)); });
    }
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& w) override { if (std::abs (w.deltaY) > 0.01f) set (value + (w.deltaY > 0 ? -1.f : 1.f)); }
};

class Segments : public ParamControl
{
public:
    Segments (MonoPolyXProcessor& p, int i, juce::StringArray names = {}, bool waves = false, juce::String cap = {}) : ParamControl (p, i, std::move (cap)), items (std::move (names)), icons (waves)
    { if (items.isEmpty()) for (auto& c : def.choices) items.add (c); }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); if (caption.isNotEmpty()) theme::label (g, caption, r.removeFromBottom (12.f), 10.8f);
        r = r.reduced (0.6f); const int n = items.size(); const float w = r.getWidth() / (float) n;
        g.setColour (theme::well); g.fillRoundedRectangle (r, 2.f);
        for (int i = 0; i < n; ++i)
        {
            auto c = r.withX (r.getX() + w * (float) i).withWidth (w); const bool on = juce::roundToInt (value - def.min) == i;
            if (on) { g.setColour (theme::ink); g.fillRoundedRectangle (c.reduced (0.5f), 2.f); }
            else if (i > 0 && juce::roundToInt (value - def.min) != i - 1) { g.setColour (theme::ink.withAlpha (0.25f)); g.fillRect (Rf (c.getX(), c.getY() + 3, 1.f, c.getHeight() - 6)); }
            const auto col = on ? theme::pointer : theme::ink;
            if (icons) { g.setColour (col); g.strokePath (wave (i, c.withSizeKeepingCentre (13.f, 7.f)), juce::PathStrokeType (1.4f)); }
            else theme::label (g, items[i], c, juce::jmin (11.f, r.getHeight() * 0.68f), juce::Justification::centred, col);
        }
        g.setColour (theme::ink.withAlpha (0.75f)); g.drawRoundedRectangle (r, 2.f, 1.f);
    }
    void press (const juce::MouseEvent& e) override { set (def.min + (float) juce::jlimit (0, items.size() - 1, (int) (e.position.x / (float) getWidth() * (float) items.size()))); }
private:
    static juce::Path wave (int k, Rf r)
    {
        juce::Path p; const float x = r.getX(), y = r.getY(), w = r.getWidth(), h = r.getHeight(), b = r.getBottom();
        auto line = [&] (std::initializer_list<std::pair<float, float>> q) { bool f = true; for (auto& [a, c] : q) { if (f) p.startNewSubPath (x + a * w, y + c * h); else p.lineTo (x + a * w, y + c * h); f = false; } };
        switch (k) { case 0: line ({ { 0, 1 }, { .95f, 0 }, { .95f, 1 } }); break; case 1: line ({ { 0, 1 }, { 0, 0 }, { .5f, 0 }, { .5f, 1 }, { 1, 1 }, { 1, 0 } }); break; case 2: line ({ { 0, 1 }, { .5f, 0 }, { 1, 1 } }); break;
                     case 3: line ({ { 0, 1 }, { 0, 0 }, { .25f, 0 }, { .25f, 1 }, { 1, 1 }, { 1, 0 } }); break; default: line ({ { 0, 1 }, { .25f, 0 }, { .5f, 1 } }); line ({ { .5f, 1 }, { .8f, 0 }, { .8f, 1 }, { 1, 1 } }); }
        juce::ignoreUnused (b); return p;
    }
    juce::StringArray items; bool icons;
};

class Lamp : public ParamControl          // push button with an amber lamp
{
public:
    using ParamControl::ParamControl;
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.6f); const bool on = value > 0.5f;
        g.setColour (isMouseOver() ? theme::well.brighter (0.5f) : theme::well); g.fillRoundedRectangle (r, 2.f); g.setColour (theme::ink.withAlpha (0.75f)); g.drawRoundedRectangle (r, 2.f, 1.f);
        theme::led (g, { r.getX() + 8.f, r.getCentreY() }, 3.f, on ? 1.f : 0.f);
        theme::label (g, caption, r.withTrimmedLeft (14), juce::jmin (11.f, r.getHeight() * 0.7f), juce::Justification::centred, theme::ink);
    }
    void press (const juce::MouseEvent&) override { set (value > 0.5f ? 0.f : 1.f); }
};
class MiniKey : public ParamControl        // tiny M / S style key
{
public:
    using ParamControl::ParamControl;
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.6f); const bool on = value > 0.5f;
        g.setColour (on ? theme::amber : theme::well); g.fillRoundedRectangle (r, 2.f); g.setColour (theme::ink.withAlpha (0.75f)); g.drawRoundedRectangle (r, 2.f, 1.f);
        theme::label (g, caption, r, 11.f, juce::Justification::centred, on ? theme::text : theme::ink);
    }
    void press (const juce::MouseEvent&) override { set (value > 0.5f ? 0.f : 1.f); }
};

// Row of editable steps / curve points, one parameter per cell.
class StepLane : public juce::Component, public juce::SettableTooltipClient
{
public:
    enum Kind { Bars, Toggles, Accents, Counts, Masks };
    StepLane (MonoPolyXProcessor& p, int num, Kind k, std::function<int (int)> indexOf) : proc (p), n (num), kind (k)
    { for (int i = 0; i < n; ++i) { idx.push_back (indexOf (i)); par.push_back (p.state.getParameter (paramTable()[(size_t) idx.back()].id)); } setRepaintsOnMouseActivity (true); }
    std::function<int()> playhead, length;
    bool curve = false;
    void refresh()                             // polled by the editor timer
    {
        bool dirty = false; std::vector<float> v; for (auto* q : par) v.push_back (q->getValue());
        const int ph = playhead ? playhead() : -1, ln = length ? length() : n; dirty = v != shown || ph != lastPh || ln != lastLen; shown = v; lastPh = ph; lastLen = ln; if (dirty) repaint();
    }
    float real (int i) const { return paramTable()[(size_t) idx[(size_t) i]].fromNorm (par[(size_t) i]->getValue()); }
    void setReal (int i, float v) { auto* q = par[(size_t) i]; q->beginChangeGesture(); q->setValueNotifyingHost (paramTable()[(size_t) idx[(size_t) i]].toNorm (paramTable()[(size_t) idx[(size_t) i]].clamp (v))); q->endChangeGesture(); }
    int steps() const { return n; }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); const float w = r.getWidth() / (float) n; const int len = length ? length() : n, ph = playhead ? playhead() : -1;
        if (kind == Bars) theme::drawDisplay (g, r.reduced (0.5f), 2.5f);
        juce::Path line;
        for (int i = 0; i < n; ++i)
        {
            auto c = r.withX (w * (float) i).withWidth (w); const auto& d = paramTable()[(size_t) idx[(size_t) i]]; const float v = real (i), nv = d.toNorm (v); const float al = i < len ? 1.f : 0.3f;
            if (kind == Bars)
            {
                const bool bip = d.min < 0; c = c.reduced (juce::jmin (2.5f, w * 0.12f), 4.f); const float mid = bip ? c.getCentreY() : c.getBottom(), y = c.getBottom() - nv * c.getHeight();
                g.setColour (theme::glowDim.withAlpha (0.14f * al)); g.fillRect (c);
                if (curve) { const juce::Point<float> q (c.getCentreX(), y); if (i == 0) line.startNewSubPath (q); else line.lineTo (q); g.setColour (theme::glow.withAlpha (0.5f)); }
                g.setColour ((i == ph ? theme::amber : theme::glow).withAlpha ((curve ? 0.28f : 0.8f) * al)); g.fillRect (Rf (c.getX(), juce::jmin (mid, y), c.getWidth(), juce::jmax (1.5f, std::abs (mid - y))));
                if (isMouseOver() && hover == i) theme::label (g, valueToText (d, v), Rf (c.getX() - 14, r.getY() + 1, c.getWidth() + 28, 12), 10.5f, juce::Justification::centred, theme::amber);
            }
            else if (kind == Masks)
                for (int b = 0; b < 4; ++b) { const auto dot = Rf (w * 0.25f, r.getHeight()).withX (c.getX() + w * 0.25f * (float) b).withY (0).withSizeKeepingCentre (juce::jmin (6.5f, w * 0.2f), juce::jmin (6.5f, w * 0.2f)); g.setColour (((int) v >> b & 1) ? theme::ink.withAlpha (al) : theme::ink.withAlpha (0.18f * al)); g.fillRoundedRectangle (dot, 1.5f); }
            else
            {
                c = c.reduced (2.f, 1.f); const bool on = kind == Counts ? v > 1.5f : v > 0.5f; g.setColour ((on ? (i == ph ? theme::amber : kind == Accents ? theme::red : theme::ink) : theme::well).withAlpha (al)); g.fillRoundedRectangle (c, 2.f);
                g.setColour (theme::ink.withAlpha (0.7f * al)); g.drawRoundedRectangle (c, 2.f, 1.f);
                if (kind == Counts) theme::label (g, juce::String ((int) v), c, juce::jmin (11.f, c.getHeight() * 0.8f), juce::Justification::centred, (on ? theme::pointer : theme::ink).withAlpha (al));
                else if (i == ph) { g.setColour (theme::amber); g.fillRoundedRectangle (c.withSizeKeepingCentre (c.getWidth(), 3.f), 1.f); }
            }
        }
        if (curve) { g.setColour (theme::amber); g.strokePath (line, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved)); }
    }
    void mouseMove (const juce::MouseEvent& e) override { hover = cell (e); repaint(); }
    void mouseDown (const juce::MouseEvent& e) override
    {
        const int i = cell (e); last = i;
        if (e.mods.isPopupMenu()) { setReal (i, paramTable()[(size_t) idx[(size_t) i]].def); return; }
        if (kind == Bars) { drag (e); return; }
        if (kind == Masks) { const float w = (float) getWidth() / (float) n; const int b = juce::jlimit (0, 3, (int) ((e.position.x - w * (float) i) / w * 4.f)); int m = (int) real (i) ^ (1 << b); if (m > 0) setReal (i, (float) m); return; }
        if (kind == Counts) { setReal (i, real (i) >= 3.5f ? 1.f : real (i) + 1.f); return; }
        paintValue = real (i) > 0.5f ? 0.f : 1.f; setReal (i, paintValue);
    }
    void mouseDrag (const juce::MouseEvent& e) override { hover = cell (e); if (kind == Bars) drag (e); else if ((kind == Toggles || kind == Accents) && hover != last && ! e.mods.isPopupMenu()) { last = hover; setReal (last, paintValue); } }
private:
    int cell (const juce::MouseEvent& e) const { return juce::jlimit (0, n - 1, (int) (e.position.x / (float) getWidth() * (float) n)); }
    void drag (const juce::MouseEvent& e)
    {
        const int i = cell (e); const auto& d = paramTable()[(size_t) idx[(size_t) i]]; float v = 1.f - (e.position.y - 4.f) / ((float) getHeight() - 8.f); v = juce::jlimit (0.f, 1.f, v);
        if (d.min < 0 && ! d.isInt && std::abs (v - 0.5f) < 0.03f) v = 0.5f;
        setReal (i, d.fromNorm (v));
    }
    MonoPolyXProcessor& proc; int n; Kind kind; std::vector<int> idx; std::vector<juce::RangedAudioParameter*> par; std::vector<float> shown; int lastPh = -2, lastLen = -1, hover = -1, last = -1; float paintValue = 1;
};
}
