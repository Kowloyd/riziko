#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
// FILTER B - trapezoidal state-variable filter with a saturating band-pass
// integrator. 24 dB modes cascade two sections (Butterworth Q split).
class ExtendedFilter
{
public:
    struct Coefs { FltBMode mode = FltBMode::LP12; float morph = 0, k = 2, k2 = 2, g = .1f, in = 1, out = 1, sat = 0; };
    static void set (Coefs& c, FltBMode mode, float morph, float hz, float res, float drive, float sat, float fs)
    {
        c.mode = mode; c.morph = morph; c.sat = sat;
        c.g = std::tan (kPi * clampf (hz, 8.f, fs * 0.42f) / fs);
        const float r = clampf (res, 0.f, 1.f), q = 1.f - r;
        const bool four = mode == FltBMode::LP24 || mode == FltBMode::HP24 || mode == FltBMode::BP24;
        c.k  = (four ? 0.765f : 1.414f) * q * q + 0.03f;
        c.k2 = 1.848f;
        c.in = 1.f + drive * drive * 6.f; c.out = 1.f / (1.f + drive * 2.f);
    }
    void reset() { a1 = a2 = b1 = b2 = 0; }
    float process (float x, const Coefs& c)
    {
        x *= c.in;
        float y = section (x, c, c.k, a1, a2);
        if (c.mode == FltBMode::LP24 || c.mode == FltBMode::HP24 || c.mode == FltBMode::BP24) y = section (y, c, c.k2, b1, b2);
        y *= c.out;
        if (c.sat > 0.f) y = lerp (y, softSat (y * (1.f + 4.f * c.sat)) / (1.f + 1.6f * c.sat), c.sat);
        return y;
    }
private:
    static float section (float v0, const Coefs& c, float k, float& i1, float& i2)
    {
        // Level dependent damping keeps high resonance bounded and musical.
        k += 0.12f * std::min (i1 * i1, 25.f);
        const float d = 1.f / (1.f + c.g * (c.g + k));
        const float v3 = v0 - i2;
        const float v1 = d * (i1 + c.g * v3), v2 = i2 + c.g * v1;
        i1 = clampf (2.f * v1 - i1, -12.f, 12.f); i2 = clampf (2.f * v2 - i2, -12.f, 12.f);
        const float hp = v0 - k * v1 - v2;
        switch (c.mode)
        {
            case FltBMode::LP12: case FltBMode::LP24: return v2;
            case FltBMode::HP12: case FltBMode::HP24: return hp;
            case FltBMode::BP12: case FltBMode::BP24: return v1 * 1.2f;
            case FltBMode::Notch: return v2 + hp;
            case FltBMode::SVF: break;
        }
        return c.morph < 0.5f ? lerp (v2, v1 * 1.2f, c.morph * 2.f) : lerp (v1 * 1.2f, hp, c.morph * 2.f - 1.f);
    }
    float a1 = 0, a2 = 0, b1 = 0, b2 = 0;
};
}
