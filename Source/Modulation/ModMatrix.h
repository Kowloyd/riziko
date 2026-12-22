#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
using ModSources = std::array<float, (size_t) MSrc::COUNT>;
using ModDests   = std::array<float, (size_t) MDst::COUNT>;

inline bool isBipolarSource (MSrc s)
{
    switch (s) { case MSrc::Lfo1: case MSrc::Lfo2: case MSrc::Lfo3: case MSrc::GlobalLfo: case MSrc::PitchBend: case MSrc::KeyPos:
                 case MSrc::Random: case MSrc::NoteRandom: case MSrc::SeqMod: return true; default: return false; }
}

// One matrix per voice (smoothing state is per voice). Results are normalised
// -1..1 per destination; each consumer applies its own musical range.
struct ModMatrix
{
    std::array<float, kNumModSlots> sm {};
    bool primed = false;
    void noteOn() { primed = false; }

    void process (float dt, const float* p, const ModSources& src, ModDests& out)
    {
        out.fill (0);
        for (int i = 0; i < kNumModSlots; ++i)
        {
            const float* s = p + P::mod (i, 0);
            const int si = (int) s[Mod::source], di = (int) s[Mod::dest];
            if (si == 0 || di == 0 || s[Mod::amount] == 0.f) { sm[(size_t) i] = 0; continue; }
            float v = src[(size_t) si]; const bool bip = isBipolarSource ((MSrc) si);
            switch ((int) s[Mod::polarity])
            {
                case 1: if (bip) v = 0.5f * v + 0.5f; break;
                case 2: if (! bip) v = 2.f * v - 1.f; break;
                case 3: v = bip ? -v : 1.f - v; break;
                default: break;
            }
            const float m = std::min (std::abs (v), 1.f), sg = v < 0 ? -1.f : 1.f;
            switch ((int) s[Mod::curve])
            {
                case 1: v = sg * m * m; break;
                case 2: v = sg * std::sqrt (m); break;
                case 3: v = sg * m * m * (3 - 2 * m); break;
                default: break;
            }
            if (const int vi = (int) s[Mod::via]) v *= src[(size_t) vi];
            auto& z = sm[(size_t) i];
            if (s[Mod::smooth] > 0.0005f && primed) z += (v - z) * (1.f - std::exp (-dt / s[Mod::smooth])); else z = v;
            out[(size_t) di] += z * s[Mod::amount];
        }
        primed = true;
        for (auto& d : out) d = clampf (d, -2.f, 2.f);
    }
};
// Pitch style depth: fine control near zero, up to +/-24 semitones at full scale.
inline float modToSemis (float v) { return v * std::abs (v) * 24.f; }
}
