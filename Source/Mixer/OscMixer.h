#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
// Turns level / pan / mute / solo / enable / route into send gains per VCO.
struct OscMixer
{
    struct Sends { float aL = 0, aR = 0, bL = 0, bR = 0; };
    static std::array<bool, kNumOsc> audible (const float* p)
    {
        std::array<bool, kNumOsc> a {}; bool anySolo = false;
        for (int i = 0; i < kNumOsc; ++i) anySolo |= p[P::osc (i, Osc::solo)] > 0.5f && p[P::osc (i, Osc::on)] > 0.5f;
        for (int i = 0; i < kNumOsc; ++i)
            a[(size_t) i] = p[P::osc (i, Osc::on)] > 0.5f && p[P::osc (i, Osc::mute)] < 0.5f
                          && (! anySolo || p[P::osc (i, Osc::solo)] > 0.5f);
        return a;
    }
    static Sends sends (int osc, float gain, float pan, Route r, FltRouting routing)
    {
        // Split: VCO 1+2 feed A and 3+4 feed B unless the VCO is routed explicitly.
        bool a = r != Route::B, b = r != Route::A;
        if (routing == FltRouting::Split && r == Route::AB) { a = osc < 2; b = ! a; }
        if (routing == FltRouting::Serial && r == Route::AB) b = false;      // reaches B through A
        pan = clampf (pan, -1.f, 1.f);
        const float l = gain * std::sqrt (1.f - pan), rr = gain * std::sqrt (1.f + pan);   // unity at centre
        return { a ? l : 0, a ? rr : 0, b ? l : 0, b ? rr : 0 };
    }
};
}
