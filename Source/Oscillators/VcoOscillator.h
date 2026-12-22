#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
// Band-limited VCO. All edges (wrap, pulse edge, triangle corner and *sync
// resets*, including partial ones) receive a sub-sample polyBLEP/polyBLAMP, so
// hard sync stays clean while the pitch is modulated at audio rate.
class VcoOscillator
{
public:
    struct Event { bool on = false; float t = 0; };     // t: time from the edge to the current sample, 0..1

    void setWave (int wave, float morph)
    {
        wT = wS = wP = 0; squareOnly = false;
        switch ((Wave) wave)
        {
            case Wave::Saw:      wS = 1; break;
            case Wave::Square:   wP = 1; squareOnly = true; break;
            case Wave::Triangle: wT = 1; break;
            case Wave::Pulse:    wP = 1; break;
            case Wave::Morph:    // triangle -> saw -> pulse (pulse width still active)
                if (morph < 0.5f) { wS = morph * 2.f; wT = 1.f - wS; }
                else              { wP = morph * 2.f - 1.f; wS = 1.f - wP; }
                break;
        }
    }
    void setPhase (float p) { phase = p - std::floor (p); }
    float getPhase() const { return phase; }

    // inc: cycles per sample (0..0.45). sync: master edge inside this sample.
    float tick (float inc, float pwIn, Event sync, float syncAmount)
    {
        pw = squareOnly ? 0.5f : clampf (pwIn, 0.01f, 0.99f);
        wrapEvent.on = false;
        cur = nxt; nxt = 0;
        if (! sync.on || syncAmount <= 0.f) advance (inc, 1.f, 0.f);
        else
        {
            advance (inc, 1.f - sync.t, sync.t);
            const float before = shape (phase);
            float np = phase * (1.f - syncAmount);
            if (np < 0) np = 0;
            phase = np;
            step (shape (phase) - before, sync.t);
            advance (inc, sync.t, 0.f);
        }
        nxt += shape (phase);
        return last = cur;
    }
    Event wrapEvent;      // valid after tick(): this VCO as a sync master
    float last = 0;       // last output, source for cross modulation

private:
    float shape (float p) const
    {
        float y = 0;
        if (wT != 0) y += wT * (p < 0.5f ? 4.f * p - 1.f : 3.f - 4.f * p);
        if (wS != 0) y += wS * (2.f * p - 1.f);
        if (wP != 0) y += wP * ((p < pw ? 1.f : -1.f) - (2.f * pw - 1.f));   // AC coupled
        return y;
    }
    void step (float h, float t) { cur += h * 0.5f * t * t; nxt -= h * 0.5f * (1.f - t) * (1.f - t); }
    void corner (float s, float t) { const float u = 1.f - t; cur += s * t * t * t / 6.f; nxt += s * u * u * u / 6.f; }

    // Move the phase over a fraction 'dt' of the sample; 'after' is the time
    // left between the end of this span and the sample instant.
    void advance (float inc, float dt, float after)
    {
        float remain = dt;
        for (int guard = 0; guard < 4 && remain > 0.f && inc > 0.f; ++guard)
        {
            float target = 1.f; int kind = 0;
            if (wP != 0 && phase < pw) { target = pw; kind = 1; }
            if (wT != 0 && phase < 0.5f && target > 0.5f) { target = 0.5f; kind = 2; }
            const float need = (target - phase) / inc;
            if (need > remain) { phase += inc * remain; return; }
            remain -= need;
            const float t = clampf (remain + after, 0.f, 1.f);
            if (kind == 0)
            {
                phase = 0;
                const float h = -2.f * wS + 2.f * wP;
                if (h != 0) step (h, t);
                if (wT != 0) corner (8.f * inc * wT, t);
                wrapEvent = { true, t };
            }
            else if (kind == 1) { phase = pw; step (-2.f * wP, t); if (wT != 0 && pw == 0.5f) corner (-8.f * inc * wT, t); }
            else                { phase = 0.5f; corner (-8.f * inc * wT, t); }
        }
        if (phase >= 1.f) phase -= std::floor (phase);
    }
    float phase = 0, cur = 0, nxt = 0, pw = 0.5f;
    float wT = 0, wS = 1, wP = 0;
    bool squareOnly = false;
};
}
