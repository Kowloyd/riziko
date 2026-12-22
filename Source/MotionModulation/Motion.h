#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
// Seven editable eight-point curves running over the life of a note, or locked
// to the host timeline when sync is on.
struct Motion
{
    using Out = std::array<float, kNumMotionLanes>;
    float t = 0; Out sm {};
    void noteOn() { t = 0; }
    const Out& advance (float dt, const float* p, float bpm, double beatPos)
    {
        Out v {};
        if (p[P::moOn] > 0.5f)
        {
            float x;
            const bool loop = p[P::moLoop] > 0.5f;
            if (p[P::moSync] > 0.5f)
            {
                const double len = divisionBeats ((int) p[P::moDivision]);
                t += dt * bpm / 60.f;
                const double pos = (loop ? beatPos : (double) t) / len;
                x = loop ? (float) (pos - std::floor (pos)) : (float) std::min (pos, 1.0);
            }
            else { t += dt; const float q = t / p[P::moLength]; x = loop ? q - std::floor (q) : std::min (q, 1.f); }
            const float s = x * (float) (loop ? kNumMotionPoints : kNumMotionPoints - 1);
            const int i = std::min ((int) s, kNumMotionPoints - 1);
            const int j = loop ? (i + 1) % kNumMotionPoints : std::min (i + 1, kNumMotionPoints - 1);
            float f = s - (float) i;
            const int shape = (int) p[P::moShape];
            if (shape == 0) f = f * f * (3 - 2 * f); else if (shape == 2) f = 0;
            for (int l = 0; l < kNumMotionLanes; ++l)
                if (p[P::moAmt (l)] != 0.f) v[(size_t) l] = p[P::moAmt (l)] * lerp (p[P::moPt (l, i)], p[P::moPt (l, j)], f);
        }
        const float a = 1.f - std::exp (-dt / 0.003f);          // hides step edges and preset changes
        for (size_t l = 0; l < v.size(); ++l) sm[l] += (v[l] - sm[l]) * a;
        return sm;
    }
};
}
