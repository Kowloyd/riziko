#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace mpx
{
constexpr float kPi = 3.14159265358979f, kTwoPi = 6.28318530717959f;

inline float lerp (float a, float b, float t) { return a + (b - a) * t; }
inline float clampf (float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
inline float dbToGain (float db) { return std::pow (10.f, db * 0.05f); }

// 2^x, relative error < 1e-5 (well below 0.02 cent), portable and branch-free.
inline float exp2f_fast (float x)
{
    x = clampf (x, -60.f, 60.f);
    const float fi = std::floor (x);
    const float f = x - fi;
    const float m = 1.f + f * (0.69315168f + f * (0.24015361f + f * (0.05582631f + f * (0.00898934f + f * 0.00187758f))));
    const int32_t bits = ((int32_t) fi + 127) << 23;
    float e; std::memcpy (&e, &bits, 4);
    return m * e;
}
inline float noteToHz (float note) { return 440.f * exp2f_fast ((note - 69.f) * (1.f / 12.f)); }

// tanh(x)/x rational approximation, used by the linearised zero-delay filters.
inline float tanhXdX (float x)
{
    const float a = x * x;
    return ((a + 105.f) * a + 945.f) / ((15.f * a + 420.f) * a + 945.f);
}
// Bounded, monotonic soft saturation.
inline float softSat (float x) { x = clampf (x, -3.f, 3.f); return x * (27.f + x * x) / (27.f + 9.f * x * x); }

// Small deterministic generator (xorshift32), identical on every platform.
struct Rng
{
    uint32_t s = 0x9E3779B9u;
    void seed (uint32_t v) { s = v * 2654435761u ^ 0xA5A5F00Du; if (! s) s = 1; for (int i = 0; i < 6; ++i) next(); }
    uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    float uni() { return (float) (next() >> 8) * (1.f / 16777216.f); }   // 0..1
    float bi()  { return uni() * 2.f - 1.f; }                             // -1..1
};

// Linear-phase half-band FIR for 2x up/down conversion (~80 dB rejection).
class HalfBand
{
public:
    static constexpr int kPairs = 12;                 // taps = 4 * kPairs - 1 = 47
    static constexpr int kLatencyHi = 2 * kPairs - 1; // samples at the high rate
    void reset() { buf.fill (0); pos = 0; }
    float down (float a, float b) { push (a); push (b); return read(); }
    void up (float x, float& a, float& b)
    {
        push (x); a = 2.f * read();
        push (0); b = 2.f * read();
    }
private:
    static constexpr int kSize = 64;
    static const std::array<float, kPairs>& coefs()
    {
        static const auto c = []
        {
            std::array<float, kPairs> h {};
            auto i0 = [] (double x) { double s = 1, t = 1; for (int k = 1; k < 30; ++k) { t *= (x / (2 * k)) * (x / (2 * k)); s += t; } return s; };
            const double beta = 8.0, M = 2 * kPairs; double sum = 0;
            for (int i = 0; i < kPairs; ++i)
            {
                const double n = 2 * i + 1, r = n / M;
                h[(size_t) i] = (float) (std::sin (3.14159265358979 * n / 2) / (3.14159265358979 * n) * i0 (beta * std::sqrt (1 - r * r)) / i0 (beta));
                sum += 2 * h[(size_t) i];
            }
            for (auto& v : h) v = (float) (v * 0.5 / sum);
            return h;
        }();
        return c;
    }
    void push (float x) { pos = (pos + 1) & (kSize - 1); buf[(size_t) pos] = x; }
    float at (int d) const { return buf[(size_t) ((pos - d) & (kSize - 1))]; }
    float read() const
    {
        static const auto& h = coefs();
        const int c = kLatencyHi;
        float y = 0.5f * at (c);
        for (int i = 0; i < kPairs; ++i) y += h[(size_t) i] * (at (c - (2 * i + 1)) + at (c + (2 * i + 1)));
        return y;
    }
    std::array<float, kSize> buf {};
    int pos = 0;
};

struct DcBlocker
{
    float x1 = 0, y1 = 0, r = 0.9995f;
    void prepare (float sr) { r = 1.f - kTwoPi * 4.f / sr; x1 = y1 = 0; }
    float process (float x) { y1 = x - x1 + r * y1; x1 = x; return y1; }
};
struct OnePole
{
    float z = 0, a = 1;
    void setHz (float hz, float sr) { a = 1.f - std::exp (-kTwoPi * std::min (hz, sr * 0.45f) / sr); }
    float lp (float x) { z += a * (x - z); return z; }
    float hp (float x) { return x - lp (x); }
};
}
