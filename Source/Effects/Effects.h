#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"
#include <vector>

namespace mpx
{
class DelayLine
{
public:
    void prepare (int maxLen) { size = 1; while (size < maxLen + 4) size <<= 1; buf.assign ((size_t) size, 0.f); pos = 0; }
    void clear() { std::fill (buf.begin(), buf.end(), 0.f); }
    void push (float x) { pos = (pos + 1) & (size - 1); buf[(size_t) pos] = x; }
    float tap (int d) const { return buf[(size_t) ((pos - d) & (size - 1))]; }
    float read (float d) const                                   // cubic Hermite
    {
        d = clampf (d, 1.f, (float) (size - 4));
        const int i = (int) d; const float f = d - (float) i;
        const float a = tap (i - 1), b = tap (i), c = tap (i + 1), e = tap (i + 2);
        const float c1 = 0.5f * (c - a), c2 = a - 2.5f * b + 2.f * c - 0.5f * e, c3 = 0.5f * (e - a) + 1.5f * (b - c);
        return ((c3 * f + c2) * f + c1) * f + b;
    }
private:
    std::vector<float> buf; int size = 1, pos = 0;
};

struct FxMods { float chorusMix = 0, driveAmt = 0, delayMix = 0, delayFb = 0, reverbMix = 0; };

// Common wrapper: smoothed on/off, mix, input and output level -> click-free bypass.
struct FxFrame
{
    float gate = 0, mix = 0, in = 1, out = 1, k = 0.01f; float sr = 48000, send = 1; int warm = 0; bool asleep = true, fresh = true;
    void prepare (float s) { sr = s; k = 1.f - std::exp (-1.f / (0.006f * s)); gate = 0; asleep = true; fresh = true; }
    // Lines are filled with a ramped input before the output opens, so waking up is silent.
    void wake (float ms) { asleep = false; if (gate > 0.5f) { send = 1; warm = 0; } else { send = 0; warm = (int) (ms * 0.001f * sr); } }
    void targets (bool on, float m, float inDb, float outDb) { tg = on ? 1.f : 0.f; tm = clampf (m, 0, 1); ti = dbToGain (inDb); to = dbToGain (outDb);
                                                                     if (fresh) { gate = tg; mix = tm; in = ti; out = to; fresh = false; } }
    bool idle() { if (tg == 0 && gate < 1e-4f) { gate = 0; mix = tm; in = ti; out = to; return true; } return false; }
    void step() { send += (1.f - send) * k; if (warm > 0) --warm; else gate += (tg - gate) * k; mix += (tm - mix) * k; in += (ti - in) * k; out += (to - out) * k; }
    float tg = 0, tm = 0, ti = 1, to = 1;
};

class EffectsEngine
{
public:
    void prepare (float sampleRate);
    void reset();
    void process (float* l, float* r, int n, const float* p, float bpm, const FxMods& m);
    float gainReduction = 0;                 // dB, for the meter
private:
    void chorus (float*, float*, int, const float*, float);
    void drive  (float*, float*, int, const float*, float);
    void delay  (float*, float*, int, const float*, float bpm, float, float);
    void reverb (float*, float*, int, const float*, float);
    void master (float*, float*, int, const float*);

    float sr = 48000;
    FxFrame fc, fv, fd, fr, fm;
    // chorus
    DelayLine cL, cR; float cPh = 0; std::array<OnePole, 4> cLp;
    // drive (4x oversampled)
    struct Os4 { HalfBand u1, u2, d2, d1; void reset() { u1.reset(); u2.reset(); d1.reset(); d2.reset(); } };
    std::array<Os4, 2> dOs; std::array<OnePole, 2> dTone; std::array<DcBlocker, 2> dDc; float dAmt = 0; int dMode = 0;
    // delay
    DelayLine dL, dR; float dTime = 0.3f, dFb = 0, wow = 0, wow2 = 0; std::array<OnePole, 2> dLp, dHp; bool dPrimed = false;
    // reverb
    static constexpr int kLines = 8;
    std::array<DelayLine, kLines> rv; std::array<OnePole, kLines> rvLp; std::array<float, kLines> rvLen {}; std::array<DelayLine, 4> ap; DelayLine pre, shim;
    float rPh = 0, shPos = 0, rDc = 0, shOut = 0; OnePole shLp; std::array<OnePole, 2> rHp; bool rPrimed = false; float rFb = 0.8f;
    // master
    float env = 0, limG = 1, width = 1, compOn = 0, limOn = 0; bool masterFresh = true;
};
}
