#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// All colours, type and drawing primitives live here: the visual design can be
// changed without touching panels or DSP.
namespace theme
{
const juce::Colour frame { 0xff565850 }, frameDark { 0xff3b3d37 }, panel { 0xffece9df }, well { 0xffdedacd }, ink { 0xff1b3557 },
                   text { 0xff24272b }, red { 0xffc23b2a }, amber { 0xfff4a52a }, knob { 0xff17181a }, pointer { 0xfff5f2ea },
                   display { 0xff0f1520 }, glow { 0xffcfe4ee }, glowDim { 0xff8fa8b8 };

enum class Face { Label, Title, Plain, Wide };       // condensed bold / condensed bold italic / condensed regular / wide bold
juce::Font font (Face, float height);
void label (juce::Graphics&, const juce::String&, juce::Rectangle<float>, float h = 10.5f, juce::Justification = juce::Justification::centred, juce::Colour = text, Face = Face::Label);
void led (juce::Graphics&, juce::Point<float> centre, float radius, float brightness);
void drawKnob (juce::Graphics&, juce::Rectangle<float> area, float pos, bool metal, bool large, bool bipolar);
void drawDisplay (juce::Graphics&, juce::Rectangle<float>, float corner = 4.f);

struct Look : juce::LookAndFeel_V4
{
    Look();
    juce::Typeface::Ptr getTypefaceForFont (const juce::Font&) override;
    void drawPopupMenuBackground (juce::Graphics&, int, int) override;
    juce::Font getPopupMenuFont() override { return font (Face::Label, 14.f); }
    void drawPopupMenuItem (juce::Graphics&, const juce::Rectangle<int>&, bool, bool, bool, bool, bool, const juce::String&, const juce::String&, const juce::Drawable*, const juce::Colour*) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool, bool) override;
    void drawScrollbar (juce::Graphics&, juce::ScrollBar&, int, int, int, int, bool, int, int, bool, bool) override;
};
}
