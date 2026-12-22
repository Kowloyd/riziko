#pragma once
#include "../Source/SynthEngine/Engine.h"
#include <chrono>
#include <complex>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace tk
{
inline int failures = 0, checks = 0;
inline void check (bool ok, const std::string& what, const std::string& info = "")
{
    ++checks; if (! ok) ++failures;
    std::printf ("  [%s] %s%s%s\n", ok ? " ok " : "FAIL", what.c_str(), info.empty() ? "" : "  - ", info.c_str());
}
inline std::string f (const char* fmt, double a, double b = 0) { char t[160]; std::snprintf (t, sizeof t, fmt, a, b); return t; }
inline void section (const char* s) { std::printf ("\n%s\n", s); }

using cd = std::complex<double>;
inline void fft (std::vector<cd>& a)
{
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; ++i) { size_t b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) std::swap (a[i], a[j]); }
    for (size_t len = 2; len <= n; len <<= 1)
    {
        const cd w = std::polar (1.0, -2 * M_PI / (double) len);
        for (size_t i = 0; i < n; i += len) { cd x = 1; for (size_t k = 0; k < len / 2; ++k) { const cd u = a[i + k], v = a[i + k + len / 2] * x; a[i + k] = u + v; a[i + k + len / 2] = u - v; x *= w; } }
    }
}
// Blackman-Harris magnitude spectrum, amplitude normalised
inline std::vector<double> spectrum (const std::vector<float>& x, size_t start, size_t n)
{
    std::vector<cd> a (n);
    for (size_t i = 0; i < n; ++i) { const double t = 2 * M_PI * (double) i / (double) n;
        a[i] = (start + i < x.size() ? (double) x[start + i] : 0.0) * (0.35875 - 0.48829 * std::cos (t) + 0.14128 * std::cos (2 * t) - 0.01168 * std::cos (3 * t)); }
    fft (a); std::vector<double> m (n / 2);
    for (size_t i = 0; i < n / 2; ++i) m[i] = std::abs (a[i]) * 2 / ((double) n * 0.35875);
    return m;
}
inline double peakAt (const std::vector<double>& m, double hz, double fs)
{ const double b = hz / fs * 2 * (double) m.size(); double p = 0; for (int k = (int) b - 3; k <= (int) b + 4; ++k) if (k >= 0 && k < (int) m.size()) p = std::max (p, m[(size_t) k]); return p; }
inline double strongestHz (const std::vector<double>& m, double fs, double lo = 15)
{
    size_t b = (size_t) (lo / fs * 2 * (double) m.size()) + 1;
    for (size_t i = b; i + 1 < m.size(); ++i) if (m[i] > m[b]) b = i;
    const double l = std::log (m[b - 1] + 1e-30), c = std::log (m[b] + 1e-30), r = std::log (m[b + 1] + 1e-30);
    return ((double) b + 0.5 * (l - r) / (l - 2 * c + r)) * fs / (2.0 * (double) m.size());
}
inline double db (double x) { return 20 * std::log10 (x + 1e-12); }
inline double rms (const std::vector<float>& x, size_t a, size_t b) { double s = 0; for (size_t i = a; i < b; ++i) s += (double) x[i] * x[i]; return std::sqrt (s / (double) (b - a)); }

// Host simulator around the engine
struct Rig
{
    std::unique_ptr<mpx::Engine> own = std::make_unique<mpx::Engine>(); mpx::Engine& e = *own; mpx::ParamBlock p = mpx::defaultParams(); double fs; int block;
    std::vector<float> L, R; mpx::Transport tr; std::vector<std::pair<long, mpx::MidiEvent>> out; long now = 0;
    std::vector<mpx::MidiEvent> q;                      // offsets are absolute sample times
    explicit Rig (double sr = 48000, int bs = 256) : fs (sr), block (bs) { e.prepare (sr, bs); clean(); }
    void clean()
    {
        using namespace mpx;
        p = defaultParams(); p[P::chProfile] = 0; p[P::mstOn] = 0; p[P::masterVolume] = 0; p[P::fltACutoff] = 20000; p[P::fltARes] = 0; p[P::fltAEnv] = 0; p[P::fltADrive] = 0; p[P::fltAKey] = 0;
        p[P::env (0, Env::sustain)] = 1; p[P::env (0, Env::vel)] = 0; p[P::env (0, Env::release)] = 0.02f; p[P::stereoDist] = 0;
        for (int i = 0; i < 4; ++i) p[P::osc (i, Osc::level)] = i == 0 ? 0.8f : 0.f;
    }
    float& operator[] (int i) { return p[(size_t) i]; }
    void midi (double sec, int s, int a, int b) { q.push_back ({ (int) std::lround (sec * fs), (uint8_t) s, (uint8_t) a, (uint8_t) b }); }
    void on (double t, int n, int v = 100, int ch = 0) { midi (t, 0x90 | ch, n, v); }
    void off (double t, int n, int ch = 0) { midi (t, 0x80 | ch, n, 0); }
    void run (double sec, const std::function<void (double)>& each = {})
    {
        long end = now + std::lround (sec * fs);
        std::stable_sort (q.begin(), q.end(), [] (auto& a, auto& b) { return a.offset < b.offset; });
        while (now < end)
        {
            const int n = (int) std::min<long> (block, end - now);
            if (each) each ((double) now / fs);
            std::vector<mpx::MidiEvent> ev; while (! q.empty() && q.front().offset < now + n) { auto x = q.front(); x.offset = std::max (0, (int) (x.offset - now)); ev.push_back (x); q.erase (q.begin()); }
            std::vector<float> l ((size_t) n), r ((size_t) n);
            e.process (p, ev.data(), (int) ev.size(), tr, l.data(), r.data(), n);
            for (auto& m : e.midiOut()) out.push_back ({ now + m.offset, m });
            L.insert (L.end(), l.begin(), l.end()); R.insert (R.end(), r.begin(), r.end());
            if (tr.playing) tr.ppq += n * tr.bpm / 60 / fs;
            now += n;
        }
    }
};
}
