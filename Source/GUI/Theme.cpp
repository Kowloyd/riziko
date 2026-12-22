#include "Theme.h"
#include <BinaryData.h>

namespace theme
{
juce::Font font (Face f, float h)
{
    static auto load = [] (const char* d, int n) { return juce::Typeface::createSystemTypefaceFor (d, (size_t) n); };
    static const juce::Typeface::Ptr t[] = { load (BinaryData::texgyreheroscnbold_otf, BinaryData::texgyreheroscnbold_otfSize), load (BinaryData::texgyreheroscnbolditalic_otf, BinaryData::texgyreheroscnbolditalic_otfSize),
                                             load (BinaryData::texgyreheroscnregular_otf, BinaryData::texgyreheroscnregular_otfSize), load (BinaryData::texgyreherosbold_otf, BinaryData::texgyreherosbold_otfSize) };
    return juce::Font (juce::FontOptions (t[(int) f]).withHeight (h));
}
void label (juce::Graphics& g, const juce::String& s, juce::Rectangle<float> r, float h, juce::Justification j, juce::Colour c, Face f)
{
    g.setColour (c); g.setFont (font (f, h)); g.drawText (s, r, j, false);
}
void led (juce::Graphics& g, juce::Point<float> c, float r, float b)
{
    b = juce::jlimit (0.f, 1.f, b);
    if (b > 0.05f) { g.setGradientFill (juce::ColourGradient (amber.withAlpha (0.55f * b), c.x, c.y, amber.withAlpha (0.f), c.x + r * 2.6f, c.y, true)); g.fillEllipse (juce::Rectangle<float> (r * 5.2f, r * 5.2f).withCentre (c)); }
    const auto e = juce::Rectangle<float> (r * 2, r * 2).withCentre (c);
    g.setColour (juce::Colour (0xff8a8478).interpolatedWith (amber.brighter (0.25f), b)); g.fillEllipse (e);
    g.setColour (frameDark.withAlpha (0.75f)); g.drawEllipse (e, 0.9f);
    g.setColour (juce::Colours::white.withAlpha (0.25f + 0.4f * b)); g.fillEllipse (juce::Rectangle<float> (r * 0.7f, r * 0.7f).withCentre (c.translated (-r * 0.3f, -r * 0.35f)));
}
void drawKnob (juce::Graphics& g, juce::Rectangle<float> a, float pos, bool metal, bool large, bool bipolar)
{
    const float d = juce::jmin (a.getWidth(), a.getHeight()); a = a.withSizeKeepingCentre (d, d);
    const auto c = a.getCentre(); const float R = d * 0.5f, start = juce::MathConstants<float>::pi * 1.25f, end = juce::MathConstants<float>::pi * 2.75f, ang = start + pos * (end - start);
    // tick ring
    const int ticks = 10; g.setColour (ink.withAlpha (0.75f));
    for (int i = 0; i <= ticks; ++i)
    {
        const float t = start + (float) i / (float) ticks * (end - start); const bool major = i == 0 || i == ticks || (bipolar && i == ticks / 2);
        g.drawLine (juce::Line<float> (c.getPointOnCircumference (R * 0.88f, t), c.getPointOnCircumference (major ? R : R * 0.95f, t)), major ? 1.3f : 0.8f);
    }
    const float r = R * 0.80f; auto body = juce::Rectangle<float> (r * 2, r * 2).withCentre (c);
    g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.33f), c.x, c.y + r * 0.22f, juce::Colours::transparentBlack, c.x, c.y + r * 1.38f, true)); g.fillEllipse (body.expanded (r * 0.2f).translated (0, r * 0.18f));
    if (large)                                   // fluted edge of the big tuning knob
    {
        juce::Path p; const int n = 48; for (int i = 0; i < n * 2; ++i) { const auto q = c.getPointOnCircumference (i & 1 ? r : r * 0.955f, ang + juce::MathConstants<float>::pi * (float) i / (float) n); if (i == 0) p.startNewSubPath (q); else p.lineTo (q); } p.closeSubPath();
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3a3b3d), c.x - r, c.y - r, knob.darker (0.5f), c.x + r, c.y + r, false)); g.fillPath (p);
        auto in = body.reduced (r * 0.16f); g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2b2c2e), in.getX(), in.getY(), juce::Colour (0xff0d0e0f), in.getRight(), in.getBottom(), false)); g.fillEllipse (in);
        in = body.reduced (r * 0.55f); g.setGradientFill (juce::ColourGradient (juce::Colour (0xff0c0c0d), in.getX(), in.getY(), juce::Colour (0xff303133), in.getRight(), in.getBottom(), false)); g.fillEllipse (in);
    }
    else
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3d3e41), c.x - r * 0.6f, c.y - r, juce::Colour (0xff0c0c0d), c.x + r * 0.5f, c.y + r, false)); g.fillEllipse (body);
        const auto cap = body.reduced (r * 0.24f);
        if (metal) { g.setGradientFill (juce::ColourGradient (juce::Colour (0xffd9d8d2), cap.getX(), cap.getY(), juce::Colour (0xff8d8d88), cap.getRight(), cap.getBottom(), false)); g.fillEllipse (cap); g.setColour (juce::Colours::black.withAlpha (0.35f)); g.drawEllipse (cap, 0.8f); }
        else       { g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2a2b2d), cap.getX(), cap.getY(), juce::Colour (0xff151617), cap.getRight(), cap.getBottom(), false)); g.fillEllipse (cap); }
    }
    g.setColour (metal ? red : pointer);
    const float w = juce::jmax (1.8f, r * (large ? 0.055f : 0.12f));
    g.drawLine (juce::Line<float> (c.getPointOnCircumference (r * (large ? 0.6f : metal ? 0.3f : 0.36f), ang), c.getPointOnCircumference (r * 0.95f, ang)), w);
}
void drawDisplay (juce::Graphics& g, juce::Rectangle<float> r, float corner)
{
    g.setColour (juce::Colours::white.withAlpha (0.55f)); g.drawRoundedRectangle (r.translated (0, 0.8f), corner, 1.f);
    g.setColour (display); g.fillRoundedRectangle (r, corner);
    g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.055f), r.getX(), r.getY(), juce::Colours::transparentWhite, r.getX(), r.getCentreY(), false)); g.fillRoundedRectangle (r.withTrimmedBottom (r.getHeight() * 0.5f), corner);
}

Look::Look()
{
    setColour (juce::PopupMenu::backgroundColourId, display); setColour (juce::PopupMenu::textColourId, glow);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, ink.brighter (0.25f)); setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour (juce::TextEditor::backgroundColourId, display); setColour (juce::TextEditor::textColourId, glow); setColour (juce::TextEditor::outlineColourId, ink);
    setColour (juce::TextEditor::focusedOutlineColourId, amber); setColour (juce::CaretComponent::caretColourId, amber); setColour (juce::TextEditor::highlightColourId, ink.brighter (0.4f));
    setColour (juce::AlertWindow::backgroundColourId, panel); setColour (juce::AlertWindow::textColourId, text); setColour (juce::AlertWindow::outlineColourId, ink);
    setColour (juce::Label::textColourId, text);
    setColour (juce::ComboBox::backgroundColourId, display); setColour (juce::ComboBox::textColourId, glow); setColour (juce::ComboBox::outlineColourId, ink);
}
juce::Typeface::Ptr Look::getTypefaceForFont (const juce::Font& f)
{
    if (f.getTypefaceName() == juce::Font::getDefaultSansSerifFontName()) return font (Face::Label, 14.f).getTypefacePtr();
    return LookAndFeel_V4::getTypefaceForFont (f);
}
void Look::drawPopupMenuBackground (juce::Graphics& g, int w, int h) { g.fillAll (display); g.setColour (ink.brighter (0.4f)); g.drawRect (0, 0, w, h); }
void Look::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& a, bool sep, bool act, bool hi, bool tick, bool sub, const juce::String& s, const juce::String&, const juce::Drawable*, const juce::Colour*)
{
    if (sep) { g.setColour (glowDim.withAlpha (0.4f)); g.fillRect (a.reduced (8, 0).withSizeKeepingCentre (a.getWidth() - 16, 1)); return; }
    if (hi && act) { g.setColour (ink.brighter (0.25f)); g.fillRect (a); }
    if (tick) led (g, { (float) a.getX() + 11.f, (float) a.getCentreY() }, 3.f, 1.f);
    label (g, s, a.toFloat().withTrimmedLeft (22).withTrimmedRight (14), 14.f, juce::Justification::centredLeft, act ? glow : glowDim.withAlpha (0.6f), Face::Label);
    if (sub) label (g, ">", a.toFloat().withTrimmedRight (6), 14.f, juce::Justification::centredRight, glowDim);
}
void Look::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (0.7f); const bool on = b.getToggleState();
    g.setColour (on ? ink : down ? well.darker (0.15f) : over ? well.brighter (0.4f) : well); g.fillRoundedRectangle (r, 2.5f);
    g.setColour (ink.withAlpha (0.8f)); g.drawRoundedRectangle (r, 2.5f, 1.f);
}
void Look::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    label (g, b.getButtonText(), b.getLocalBounds().toFloat(), juce::jmin (12.5f, (float) b.getHeight() * 0.62f), juce::Justification::centred, b.getToggleState() ? pointer : ink.withAlpha (b.isEnabled() ? 1.f : 0.4f));
}
void Look::drawScrollbar (juce::Graphics& g, juce::ScrollBar&, int x, int y, int w, int h, bool vertical, int ts, int tl, bool over, bool)
{
    g.setColour (glowDim.withAlpha (over ? 0.8f : 0.45f));
    auto r = vertical ? juce::Rectangle<int> (x, ts, w, tl) : juce::Rectangle<int> (ts, y, tl, h); g.fillRoundedRectangle (r.toFloat().reduced (3.f), 2.f);
}
}
