#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
// Component tolerances are fixed per "unit serial" (seed) so a preset always
// recalls the same instrument; only slow drift evolves over time, and its sum is
// hard limited to +/-35 cents. CLEAN (or amount 0) bypasses the whole engine.
struct AnalogCharacter
{
    struct VoiceState
    {
        std::array<float, kNumOsc> cents {}, level { 1, 1, 1, 1 }, pw {};
        float cutoffOct = 0, gain = 1, envTime = 1, resScale = 1, noise = 0;
        std::array<float, 4> mis { 1, 1, 1, 1 };
    };
    void seed (int serial, int voice)
    {
        Rng r; r.seed ((uint32_t) (serial * 131 + voice * 17 + 7));
        for (int i = 0; i < kNumOsc; ++i)
        {
            sPitch[(size_t) i] = r.bi(); sLevel[(size_t) i] = r.bi(); sPw[(size_t) i] = r.bi(); sMis[(size_t) i] = r.bi();
            dPhase[(size_t) i] = r.uni(); dRate[(size_t) i] = 0.05f + 0.11f * r.uni(); d0[(size_t) i] = r.bi(); d1[(size_t) i] = r.bi();
            j0[(size_t) i] = r.bi(); j1[(size_t) i] = r.bi();
        }
        vPitch = r.bi(); vCut = r.bi(); vGain = r.bi(); vEnv = r.bi(); fAge = r.bi(); jPhase = r.uni(); rng = r;
    }
    void update (float dt, const float* p, VoiceState& o)
    {
        const int prof = (int) p[P::chProfile];
        const float k = (prof == 0 ? 0.f : prof == 1 ? 1.f : 1.9f) * p[P::chAmount];
        if (k <= 0.f) { if (wasOn) { o = {}; wasOn = false; } return; }
        wasOn = true;
        jPhase += dt * 7.f; const bool jw = jPhase >= 1.f; if (jw) jPhase -= std::floor (jPhase);
        for (size_t i = 0; i < kNumOsc; ++i)
        {
            dPhase[i] += dt * dRate[i];
            if (dPhase[i] >= 1.f) { dPhase[i] -= 1.f; d0[i] = d1[i]; d1[i] = rng.bi(); }
            if (jw) { j0[i] = j1[i]; j1[i] = rng.bi(); }
            const float t = dPhase[i] * dPhase[i] * (3 - 2 * dPhase[i]);
            const float drift = lerp (d0[i], d1[i], t), jit = lerp (j0[i], j1[i], jPhase);
            o.cents[i] = clampf (k * (drift * 8.f * p[P::chDrift] * 2.f * p[P::osc ((int) i, Osc::drift)] + sPitch[i] * 9.f * p[P::chSpread]
                                      + jit * 3.f * p[P::chInstability] + vPitch * 4.f * p[P::chVoiceVar]), -35.f, 35.f);
            o.level[i] = 1.f + k * 0.12f * sLevel[i] * p[P::chTolerance];
            o.pw[i] = k * 0.03f * sPw[i] * p[P::chTolerance];
            o.mis[i] = 1.f + k * 0.10f * sMis[i] * p[P::chFilterAge];
        }
        o.cutoffOct = k * (0.12f * vCut * p[P::chTolerance] + 0.10f * vCut * p[P::chVoiceVar] - 0.15f * (1.f + 0.5f * fAge) * p[P::chFilterAge]);
        o.gain = 1.f + k * 0.10f * vGain * p[P::chVoiceVar];
        o.envTime = 1.f + k * 0.12f * vEnv * (p[P::chTolerance] + p[P::chVoiceVar]);
        o.resScale = 1.f - k * 0.05f * p[P::chFilterAge];
        o.noise = k * 0.006f * p[P::chNoise];
    }
private:
    std::array<float, kNumOsc> sPitch {}, sLevel {}, sPw {}, sMis {}, dPhase {}, dRate {}, d0 {}, d1 {}, j0 {}, j1 {};
    float vPitch = 0, vCut = 0, vGain = 0, vEnv = 0, fAge = 0, jPhase = 0;
    bool wasOn = true;
    Rng rng;
};
}
