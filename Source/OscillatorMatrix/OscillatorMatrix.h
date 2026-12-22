#pragma once
#include "../Oscillators/VcoOscillator.h"

namespace mpx
{
// Resolves the one-touch SYNC / X-MOD section and the four free matrix slots
// into a short, flat connection list which the voice walks once per sample.
//   Single : VCO1 -> VCO2, VCO3, VCO4        Double : VCO1 -> VCO2, VCO3 -> VCO4
class OscillatorMatrix
{
public:
    struct Link { int src, dst; MatType type; float amount; };

    void build (const float* p, float xmodMod, float fmMod, float ringMod, float syncMod)
    {
        count = 0; slaveMask = 0;
        const bool dbl = p[P::fxDouble] > 0.5f;
        if (p[P::fxOn] > 0.5f)
        {
            slaveMask = dbl ? 0b1010 : 0b1110;
            const auto mode = (FxMode) (int) p[P::fxMode];
            for (int d = 1; d < 4; ++d)
            {
                if (! (slaveMask >> d & 1)) continue;
                const int s = dbl ? d - 1 : 0;
                if (mode != FxMode::Xmod) add (s, d, MatType::Sync, 1.f + syncMod);
                if (mode != FxMode::Sync) add (s, d, MatType::Xmod, p[P::xmodAmount] + xmodMod);
            }
        }
        for (int i = 0; i < kNumMatrixSlots; ++i)
        {
            const auto t = (MatType) (int) p[P::omat (i, OMat::type)];
            const int s = (int) p[P::omat (i, OMat::src)] - 1, d = (int) p[P::omat (i, OMat::dst)] - 1;
            if (t == MatType::Off || (s == d && t == MatType::Sync)) continue;
            const float m = t == MatType::Sync ? syncMod : t == MatType::Ring ? ringMod : t == MatType::Xmod ? xmodMod : fmMod;
            add (s, d, t, p[P::omat (i, OMat::amount)] + m);
        }
    }
    const Link* begin() const { return links.data(); }
    const Link* end() const   { return links.data() + count; }
    bool empty() const { return count == 0; }
    // VCOs addressed by "slave pitch": the slaves while effects are on, VCO 1 otherwise.
    int slavePitchMask() const { return slaveMask ? slaveMask : 1; }

private:
    void add (int s, int d, MatType t, float a)
    {
        a = clampf (a, 0.f, 1.f);
        if (a > 0.0001f && count < (int) links.size()) links[(size_t) count++] = { s, d, t, a };
    }
    std::array<Link, 12> links {};
    int count = 0, slaveMask = 0;
};
}
