#pragma once
#include "../Utilities/DspMath.h"

namespace mpx
{
// FILTER A - four cascaded saturating transconductor stages with a saturating
// resonance path (the topology family of the original's 24 dB filter chip),
// solved with zero-delay feedback, linearised around the previous state.
// Behaviour calibrated to the service manual: oscillation starts at 7 of 10 on
// the resonance control, and the pass band is largely retained as Q rises.
class ClassicLadder
{
public:
    struct Coefs { float g = 0.1f, k = 0, in = 1, out = 1, sat = 0; std::array<float, 4> mis { 1, 1, 1, 1 }; };

    static float resonanceToK (float r) { r = clampf (r, 0.f, 1.f); return r < 0.7f ? r * (4.02f / 0.7f) : 4.02f + (r - 0.7f) * 3.6f; }

    static void set (Coefs& c, float hz, float res, float drive, float sat, float fs)
    {
        c.g = std::tan (kPi * clampf (hz, 8.f, fs * 0.42f) / fs);
        c.k = resonanceToK (res);
        if (c.k > 4.02f)          // stage saturation flattens the oscillating filter; keep it in tune
        {
            const float x = c.k - 4.02f;
            c.g *= exp2f_fast (x * (255.f - 50.f * x) / (1200.f * (1.f + 4.2f * c.g)));
        }
        const float d = 0.55f + drive * drive * 6.f;
        c.in = d * (1.f + 0.72f * c.k);
        c.out = 1.f / (0.55f + drive * drive * 1.6f + drive * 0.5f);
        c.sat = sat;
    }
    void reset() { s.fill (0); }

    float process (float x, const Coefs& c)
    {
        x = kIn * softSat (x * c.in * (1.f / kIn)) + 1.0e-6f;          // input pair runs out of headroom first
        const float g0 = c.g * c.mis[0] * tanhXdX (kSt * (x - c.k * s[3] - s[0]));
        const float g1 = c.g * c.mis[1] * tanhXdX (kSt * (s[0] - s[1]));
        const float g2 = c.g * c.mis[2] * tanhXdX (kSt * (s[1] - s[2]));
        const float g3 = c.g * c.mis[3] * tanhXdX (kSt * (s[2] - s[3]));
        const float kf = c.k * tanhXdX (s[3]);
        const float d0 = 1.f / (1.f + g0), d1 = 1.f / (1.f + g1), d2 = 1.f / (1.f + g2), d3 = 1.f / (1.f + g3);
        // y3 = G x0 + S
        const float a0 = g0 * d0, a1 = g1 * d1, a2 = g2 * d2, a3 = g3 * d3;
        const float S = d3 * s[3] + a3 * (d2 * s[2] + a2 * (d1 * s[1] + a1 * d0 * s[0]));
        const float G = a0 * a1 * a2 * a3;
        const float x0 = (x - kf * S) / (1.f + kf * G);
        const float y0 = d0 * s[0] + a0 * x0, y1 = d1 * s[1] + a1 * y0, y2 = d2 * s[2] + a2 * y1, y3 = d3 * s[3] + a3 * y2;
        s[0] = lim (2.f * y0 - s[0]); s[1] = lim (2.f * y1 - s[1]); s[2] = lim (2.f * y2 - s[2]); s[3] = lim (2.f * y3 - s[3]);
        float y = y3 * c.out;
        if (c.sat > 0.f) y = lerp (y, softSat (y * (1.f + 4.f * c.sat)) / (1.f + 1.6f * c.sat), c.sat);
        return y;
    }
private:
    static constexpr float kIn = 2.4f, kSt = 0.4f;   // headroom of the input pair / of the stages
    static float lim (float v) { return clampf (v, -12.f, 12.f); }
    std::array<float, 4> s {};
};
}
