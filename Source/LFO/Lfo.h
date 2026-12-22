#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
class LfoUnit
{
public:
    void seed (uint32_t s) { rng.seed (s); r0 = rng.bi(); r1 = rng.bi(); }
    void noteOn (bool retrig, float startPhase) { age = 0; if (retrig) { phase = startPhase; r0 = r1; r1 = rng.bi(); } }
    float value() const { return out; }

    // f: pointer to this LFO's parameter block; user: 16-step wave table
    float advance (float dt, const float* f, const float* user, float bpm, float rateOct)
    {
        float hz = f[Lfo::sync] > 0.5f ? bpm / 60.f / divisionBeats ((int) f[Lfo::division]) : f[Lfo::rate];
        hz = clampf (hz * (rateOct != 0 ? exp2f_fast (rateOct) : 1.f), 0.001f, 100.f);
        phase += hz * dt; age += dt;
        while (phase >= 1.f) { phase -= 1.f; r0 = r1; r1 = rng.bi(); drunk = clampf (drunk + rng.bi() * 0.5f, -1.f, 1.f); }
        float v = 0; const float p = phase;
        switch ((LfoWave) (int) f[Lfo::wave])
        {
            case LfoWave::Sine:         v = std::sin (kTwoPi * p); break;
            case LfoWave::Triangle:     v = p < 0.25f ? 4 * p : p < 0.75f ? 2 - 4 * p : 4 * p - 4; break;
            case LfoWave::Square:       v = p < 0.5f ? 1.f : -1.f; break;
            case LfoWave::SawUp:        v = 2 * p - 1; break;
            case LfoWave::SawDown:      v = 1 - 2 * p; break;
            case LfoWave::Random:       v = drunk; break;                                 // stepped random walk
            case LfoWave::SampleHold:   v = r1; break;
            case LfoWave::SmoothRandom: v = lerp (r0, r1, p * p * (3 - 2 * p)); break;
            case LfoWave::User:
            {
                const float x = p * kNumSteps; const int i = std::min ((int) x, kNumSteps - 1);
                v = lerp (user[i], user[(i + 1) % kNumSteps], x - (float) i); break;
            }
        }
        if (f[Lfo::unipolar] > 0.5f) v = 0.5f * v + 0.5f;
        float g = f[Lfo::depth];
        if (age < f[Lfo::delay]) g = 0;
        else if (f[Lfo::fade] > 0.001f) g *= std::min (1.f, (age - f[Lfo::delay]) / f[Lfo::fade]);
        const float tgt = v * g;
        out += (tgt - out) * (1.f - std::exp (-dt / 0.0008f));     // de-click square / S&H edges
        return out;
    }
private:
    Rng rng;
    float phase = 0, age = 0, out = 0, r0 = 0, r1 = 0, drunk = 0;
};
}
