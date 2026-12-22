#pragma once
#include "Controls.h"

namespace gui
{
// Fan-shaped frequency window: the printed disc turns behind a fixed hairline,
// driven by the big cutoff knob; the red index shows filter B on the same scale.
class FrequencyWindow : public juce::Component
{
public:
    explicit FrequencyWindow (MonoPolyXProcessor& p) : a (*p.state.getParameter ("flta_cutoff")), b (*p.state.getParameter ("fltb_cutoff")) { setInterceptsMouseClicks (false, false); }
    void refresh() { const float x = a.getValue(), y = b.getValue(); if (x != sa || y != sb) { sa = x; sb = y; repaint(); } }
    void paint (juce::Graphics& g) override
    {
        const auto r = getLocalBounds().toFloat().reduced (1.5f); const float half = 0.62f, rOut = r.getHeight() * 1.62f, rIn = rOut - r.getHeight() * 0.86f; const juce::Point<float> c (r.getCentreX(), r.getY() + rOut);
        juce::Path w; w.addCentredArc (c.x, c.y, rOut, rOut, 0, -half, half, true); w.addCentredArc (c.x, c.y, rIn, rIn, 0, half, -half); w.closeSubPath();
        g.setColour (juce::Colours::black.withAlpha (0.25f)); g.strokePath (w, juce::PathStrokeType (4.f)); g.setColour (juce::Colour (0xfffaf8f1)); g.fillPath (w);
        {
            juce::Graphics::ScopedSaveState ss (g); g.reduceClipRegion (w);
            const float span = 2.9f;                            // radians for the full 16 Hz .. 20 kHz travel
            auto ang = [&] (float hz) { return (std::log (hz / 16.f) / std::log (1250.f) - sa) * span; };
            const float r1 = rOut - 5, r2 = rOut - (rOut - rIn) * 0.52f;
            g.setColour (theme::text.withAlpha (0.55f)); juce::Path arc; arc.addCentredArc (c.x, c.y, r2, r2, 0, -half, half, true); g.strokePath (arc, juce::PathStrokeType (0.8f));
            for (float dec : { 10.f, 100.f, 1000.f, 10000.f })
                for (int k = 1; k < 10; ++k)
                {
                    const float hz = dec * (float) k; if (hz < 16 || hz > 20000) continue; const float t = ang (hz); if (std::abs (t) > half + 0.1f) continue; const bool big = k == 1 || k == 2 || k == 5;
                    g.setColour (theme::text); g.drawLine (juce::Line<float> (c.getPointOnCircumference (r1 + 5, t), c.getPointOnCircumference (r1 - (big ? 5.f : 1.f), t)), big ? 1.2f : 0.7f);
                    if (big) turned (g, hz >= 1000 ? juce::String ((int) (hz / 1000)) + "k" : juce::String ((int) hz), c, r1 - 12, t, 12.f, theme::text);
                }
            for (int o = 0; o < 10; ++o)                        // lower scale: octaves of C
            {
                const float t = ang (16.352f * (float) (1 << o)); if (std::abs (t) > half + 0.1f) continue;
                g.setColour (theme::ink); g.drawLine (juce::Line<float> (c.getPointOnCircumference (r2, t), c.getPointOnCircumference (r2 - 5, t)), 1.1f); turned (g, "C" + juce::String (o), c, r2 - 12, t, 10.5f, theme::ink);
            }
            const float tb = (sb - sa) * span; if (std::abs (tb) < half) { juce::Path m; m.addTriangle (c.getPointOnCircumference (rIn + 13, tb), c.getPointOnCircumference (rIn + 2, tb - 0.045f), c.getPointOnCircumference (rIn + 2, tb + 0.045f)); g.setColour (theme::red); g.fillPath (m); }
            g.setColour (theme::text.withAlpha (0.9f)); g.fillRect (Rf (c.x - 0.6f, r.getY(), 1.2f, r.getHeight()));
            g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.13f), r.getCentreX(), r.getY(), juce::Colours::transparentBlack, r.getCentreX(), r.getY() + 14, false)); g.fillRect (r);
        }
        g.setColour (theme::frameDark); g.strokePath (w, juce::PathStrokeType (1.2f));
    }
private:
    static void turned (juce::Graphics& g, const juce::String& s, juce::Point<float> c, float rad, float t, float h, juce::Colour col)
    {
        const auto p = c.getPointOnCircumference (rad, t); juce::Graphics::ScopedSaveState ss (g); g.addTransform (juce::AffineTransform::rotation (t, p.x, p.y)); theme::label (g, s, Rf (34, h + 2).withCentre (p), h, juce::Justification::centred, col);
    }
    juce::RangedAudioParameter &a, &b; float sa = 0.5f, sb = 0;
};

class NeedleMeter : public juce::Component        // moving-coil output meter
{
public:
    explicit NeedleMeter (Engine& e) : eng (e) { setInterceptsMouseClicks (false, false); }
    void refresh()
    {
        const float pk = juce::jmax (eng.display.levelL.load(), eng.display.levelR.load()), db = juce::Decibels::gainToDecibels (pk, -60.f);
        const float t = pos (db); vel += (t - x) * 0.22f; vel *= 0.62f; const float nx = juce::jlimit (-0.02f, 1.04f, x + vel); if (std::abs (nx - x) > 0.0005f) { x = nx; repaint(); }
    }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat(); g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2b2c2d), 0, 0, juce::Colour (0xff101112), 0, r.getBottom(), false)); g.fillRoundedRectangle (r, 4.f);
        const auto f = r.reduced (5.f).withTrimmedBottom (13.f); g.setGradientFill (juce::ColourGradient (juce::Colour (0xfffdfbf5), 0, f.getY(), juce::Colour (0xffe9e5d8), 0, f.getBottom(), false)); g.fillRoundedRectangle (f, 2.f);
        theme::label (g, "OUTPUT", r.removeFromBottom (15.f), 9.5f, juce::Justification::centred, theme::pointer.withAlpha (0.8f), theme::Face::Wide);
        juce::Graphics::ScopedSaveState ss (g); g.reduceClipRegion (f.toNearestInt());
        const float R = f.getHeight() * 1.05f; const juce::Point<float> c (f.getCentreX(), f.getBottom() + f.getHeight() * 0.28f); auto an = [] (float v) { return -0.86f + v * 1.72f; };
        juce::Path arc; arc.addCentredArc (c.x, c.y, R, R, 0, an (0), an (pos (-6)), true); g.setColour (theme::text); g.strokePath (arc, juce::PathStrokeType (1.f)); arc.clear(); arc.addCentredArc (c.x, c.y, R, R, 0, an (pos (-6)), an (1), true); g.setColour (theme::red); g.strokePath (arc, juce::PathStrokeType (2.4f));
        for (int db : { -40, -30, -20, -12, -6, 0 }) { const float t = an (pos ((float) db)); g.setColour (db >= -6 ? theme::red : theme::text); g.drawLine (juce::Line<float> (c.getPointOnCircumference (R, t), c.getPointOnCircumference (R + 4, t)), 1.1f); theme::label (g, juce::String (std::abs (db)), Rf (20, 10).withCentre (c.getPointOnCircumference (R - 8, t)), 9.8f, juce::Justification::centred, db >= -6 ? theme::red : theme::text); }
        theme::label (g, "dB", f.withTrimmedTop (f.getHeight() * 0.62f).withHeight (12), 10.f, juce::Justification::centred, theme::text.withAlpha (0.7f));
        g.setColour (juce::Colours::black.withAlpha (0.15f)); g.drawLine (juce::Line<float> (c.translated (1.5f, 1.5f), c.translated (1.5f, 1.5f).getPointOnCircumference (R + 2, an (x))), 1.4f); g.setColour (theme::red); g.drawLine (juce::Line<float> (c, c.getPointOnCircumference (R + 2, an (x))), 1.3f);
    }
private:
    static float pos (float db) { return juce::jlimit (0.f, 1.f, std::pow (juce::jlimit (0.f, 1.f, (db + 50.f) / 50.f), 1.35f)); }
    Engine& eng; float x = 0, vel = 0;
};

class VcoLamps : public juce::Component
{
public:
    VcoLamps (Engine& e, int i) : eng (e), n (i) { setInterceptsMouseClicks (false, false); }
    void refresh() { const float t = (eng.display.vcoMask >> n & 1) ? 1.f : 0.f; const float nb = b + (t - b) * (t > b ? 0.9f : 0.35f); if (std::abs (nb - b) > 0.01f) { b = nb; repaint(); } }
    void paint (juce::Graphics& g) override { theme::led (g, getLocalBounds().toFloat().getCentre(), 4.2f, b); }
private:
    Engine& eng; int n; float b = 0;
};

class EnvelopeView : public juce::Component
{
public:
    EnvelopeView (MonoPolyXProcessor& p, int e) { for (int i : { Env::attack, Env::decay, Env::sustain, Env::release }) q.push_back (p.state.getParameter (paramTable()[(size_t) P::env (e, i)].id)); }
    void refresh() { std::vector<float> v; for (auto* x : q) v.push_back (x->getValue()); if (v != s) { s = v; repaint(); } }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.5f); theme::drawDisplay (g, r, 3.f); if (s.size() < 4) return; r = r.reduced (7, 7);
        const float w = r.getWidth() / 3.4f, a = 3 + s[0] * w, d = 3 + s[1] * w, rl = 3 + s[3] * w, y0 = r.getBottom(), y1 = r.getY(), ys = y0 - s[2] * r.getHeight(), xs = r.getRight() - rl;
        juce::Path p; p.startNewSubPath (r.getX(), y0); p.quadraticTo (r.getX() + a * 0.35f, y0 - r.getHeight() * 0.7f, r.getX() + a, y1); p.quadraticTo (r.getX() + a + d * 0.25f, ys, r.getX() + a + d, ys); p.lineTo (juce::jmax (xs, r.getX() + a + d), ys); p.quadraticTo (juce::jmax (xs, r.getX() + a + d) + rl * 0.25f, y0, r.getRight(), y0);
        g.setColour (theme::amber); g.strokePath (p, juce::PathStrokeType (1.7f)); p.closeSubPath(); g.setColour (theme::amber.withAlpha (0.1f)); g.fillPath (p);
    }
private:
    std::vector<juce::RangedAudioParameter*> q; std::vector<float> s;
};
}
