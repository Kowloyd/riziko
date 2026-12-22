// Repeatable test-suite for the DSP core. No JUCE needed.
#include "TestKit.h"
#include <set>
using namespace mpx; using namespace tk;

static std::string chart (Rig& r) { std::string s; for (int i = 0; i < 4; ++i) { char t[16]; std::snprintf (t, 16, "%d ", r.e.voice (0).oscGate (i) ? (int) r.e.voice (0).oscNote (i) : -1); s += t; } return s; }

static void oscillators()
{
    section ("Oscillators");
    double worst = 0; for (float x = -8; x < 8; x += 0.0137f) worst = std::max (worst, std::abs (1200 * std::log2 ((double) exp2f_fast (x) / std::exp2 ((double) x))));
    check (worst < 0.05, "exp2 approximation", f ("max %.4f cent", worst));
    for (int n : { 24, 48, 69, 96 })
    {
        Rig r; r.on (0, n); r.run (1.6); const auto m = spectrum (r.L, 9600, 65536);
        const double want = 440 * std::exp2 ((n - 69) / 12.0), hz = strongestHz (m, r.fs);
        const double ct = 1200 * std::log2 (hz / want); check (std::abs (ct) < 0.5, "pitch tracking note " + std::to_string (n), f ("%.3f cent", ct));
    }
    struct W { int wave; const char* nm; std::function<double (int)> h; };
    const std::vector<W> ws = { { 0, "saw 1/n", [] (int k) { return 1.0 / k; } }, { 1, "square odd 1/n", [] (int k) { return k % 2 ? 1.0 / k : 0.0; } },
                                { 2, "triangle odd 1/n^2", [] (int k) { return k % 2 ? 1.0 / (k * k) : 0.0; } } };
    for (auto& w : ws)      // raw oscillator, before the filter
    {
        VcoOscillator o; o.setWave (w.wave, 0); std::vector<float> x; const double fs = 96000, hz = 750; for (int i = 0; i < 40000; ++i) x.push_back (o.tick ((float) (hz / fs), 0.5f, {}, 0));
        const auto m = spectrum (x, 2000, 32768); const double f1 = peakAt (m, hz, fs); double err = 0;
        for (int k = 2; k <= 9; ++k) { const double a = peakAt (m, k * hz, fs) / f1, t = w.h (k); err = std::max (err, t > 0 ? std::abs (db (a) - db (t)) : (a > 1e-3 ? 99.0 : 0.0)); }
        check (err < 0.3, std::string ("waveform ") + w.nm, f ("max error %.2f dB over 9 harmonics", err));
    }
    for (int sync = 0; sync < 2; ++sync)
    {
        VcoOscillator m, s; m.setWave (0, 0); s.setWave (0, 0); std::vector<float> x; const double fs = 96000; const float fm = 1318.5f, fsv = 3307.f;
        for (int i = 0; i < 80000; ++i) { m.tick ((float) (fm / fs), .5f, {}, 0); x.push_back (s.tick ((float) ((sync ? fsv : fm) / fs), .5f, sync ? m.wrapEvent : VcoOscillator::Event {}, 1.f)); }
        auto sp = spectrum (x, 2000, 65536); double top = 0, bad = 0;
        for (size_t i = 8; i < sp.size(); ++i) { const double hz = (double) i * fs / 131072 * 2; if (hz > 15000) break; const double k = hz / fm, d = std::abs (k - std::round (k)) * fm; if (d < 12) top = std::max (top, sp[i]); else bad = std::max (bad, sp[i]); }
        check (db (bad / top) < -50, sync ? "hard sync: only master harmonics, aliasing below 15 kHz" : "saw aliasing below 15 kHz", f ("%.1f dB", db (bad / top)));
    }
}
static void interactions()
{
    section ("Oscillator matrix");
    auto band = [] (Rig& r, double hz) { return peakAt (spectrum (r.L, 24000, 65536), hz, r.fs); };
    {   // ring modulation of two triangles filtered to near sine -> sum and difference
        Rig r; r[P::osc (0, Osc::wave)] = 2; r[P::osc (1, Osc::wave)] = 2; r[P::osc (0, Osc::level)] = 0; r[P::osc (1, Osc::level)] = 0.8f; r[P::osc (1, Osc::semi)] = 5;
        r[P::omat (0, OMat::type)] = 2; r[P::omat (0, OMat::amount)] = 1; r.on (0, 69); r.run (2);
        const double f1 = 440, f2 = 440 * std::exp2 (5 / 12.0); check (band (r, f2 - f1) > 20 * band (r, f2) && band (r, f1 + f2) > 20 * band (r, f1), "ring mod gives sum/difference, carrier suppressed", f ("%.1f dB", db (band (r, f2 - f1) / band (r, f2))));
    }
    auto fxRig = [] (int mode, int dbl, float x) { Rig r; r[P::fxOn] = 1; r[P::fxMode] = (float) mode; r[P::fxDouble] = (float) dbl; r[P::xmodAmount] = x; r[P::osc (0, Osc::level)] = 0; r[P::osc (1, Osc::level)] = 0.8f; r[P::osc (1, Osc::semi)] = 7; return r; };
    { Rig r = fxRig (0, 0, 0); r.on (0, 57); r.run (2); auto m = spectrum (r.L, 24000, 65536); check (peakAt (m, 220, r.fs) > 100 * peakAt (m, 220 * std::exp2 (7 / 12.0), r.fs), "sync locks the slave to VCO 1 pitch"); }
    { Rig a = fxRig (2, 0, 0.f), b = fxRig (2, 0, 0.6f); for (auto* r : { &a, &b }) { r->on (0, 57); r->run (2); }
      auto flat = [] (Rig& r) { auto m = spectrum (r.L, 24000, 65536); int c = 0; double pk = 0; for (auto v : m) pk = std::max (pk, v); for (size_t i = 4; i + 1 < m.size(); ++i) c += m[i] > pk * 0.003 && m[i] > m[i - 1] && m[i] > m[i + 1]; return c; };
      check (flat (b) > 2 * flat (a), "cross modulation adds inharmonic side bands", f ("%.0f -> %.0f partials", flat (a), flat (b))); }
    { OscillatorMatrix m; auto p = defaultParams(); p[P::fxOn] = 1; p[P::fxMode] = 0; m.build (p.data(), 0, 0, 0, 0); std::string s, d; for (auto& l : m) s += std::to_string (l.src + 1) + ">" + std::to_string (l.dst + 1) + " ";
      p[P::fxDouble] = 1; m.build (p.data(), 0, 0, 0, 0); for (auto& l : m) d += std::to_string (l.src + 1) + ">" + std::to_string (l.dst + 1) + " ";
      check (s == "1>2 1>3 1>4 " && d == "1>2 3>4 ", "single / double master-slave wiring as in the owner's manual", s + "| " + d); }
    { Rig r; for (int i = 0; i < 4; ++i) { r[P::omat (i, OMat::src)] = (float) (i + 1); r[P::omat (i, OMat::dst)] = (float) ((i + 1) % 4 + 1); r[P::omat (i, OMat::type)] = (float) (i + 1); r[P::omat (i, OMat::amount)] = 1; r[P::osc (i, Osc::level)] = 1; }
      r[P::fltARes] = 1; r[P::fltADrive] = 1; r.on (0, 100); r.on (0, 30); r.run (2); double pk = 0; bool fin = true; for (auto v : r.L) { pk = std::max (pk, (double) std::abs (v)); fin &= std::isfinite (v); } check (fin && pk < 6, "circular matrix at full intensity stays bounded", f ("peak %.2f", pk)); }
}
static void filters()
{
    section ("Filters");
    const float fs = 96000;
    auto resp = [&] (auto&& proc, double hz) { double s = 0, c = 0; const int N = 48000; for (int i = 0; i < 2 * N; ++i) { const double w = 2 * M_PI * hz * i / fs; const double y = proc ((float) (0.01 * std::sin (w))); if (i >= N) { s += y * std::sin (w); c += y * std::cos (w); } } return db (std::hypot (s, c) * 2 / N / 0.01); };
    ClassicLadder::Coefs c; ClassicLadder::set (c, 500, 0, 0, 0, fs);
    auto lad = [&] (double hz) { ClassicLadder l; return resp ([&] (float x) { return l.process (x, c); }, hz); };
    const double slope = lad (8000) - lad (4000); check (std::abs (slope + 24) < 1.2, "filter A slope", f ("%.1f dB/oct", slope));
    check (std::abs (lad (500) - lad (20) + 12.04) < 0.6, "filter A cutoff accuracy (-12 dB at fc, 4 poles)", f ("%.2f dB", lad (500) - lad (20)));
    auto osc = [&] (float res, float hz) { ClassicLadder l; ClassicLadder::Coefs k; ClassicLadder::set (k, hz, res, 0, 0, fs); std::vector<float> y; for (int i = 0; i < 300000; ++i) y.push_back (l.process (i == 0 ? 1.f : 0.f, k)); return y; };
    { auto lo = osc (0.62f, 1000), hi = osc (0.76f, 1000); check (rms (lo, 230000, 299000) < 1e-4 && rms (hi, 230000, 299000) > 0.02, "self-oscillation starts around 7 of 10 (service manual, step 6)", f ("%.5f / %.3f rms", rms (lo, 230000, 299000), rms (hi, 230000, 299000))); }
    { double w = 0; for (float hz : { 110.f, 440.f, 1760.f, 7000.f }) { auto y = osc (1.f, hz); w = std::max (w, std::abs (1200 * std::log2 (strongestHz (spectrum (y, 200000, 65536), fs) / hz))); } check (w < 60, "self-oscillation tracks cutoff 110 Hz - 7 kHz", f ("max %.1f cent", w)); }
    struct M { FltBMode m; double lo, hi; const char* n; };
    for (auto& t : { M { FltBMode::LP12, 0, -24, "LP12" }, M { FltBMode::LP24, 0, -48, "LP24" }, M { FltBMode::HP12, -24, 0, "HP12" }, M { FltBMode::HP24, -48, 0, "HP24" }, M { FltBMode::BP12, -12, -12, "BP12" }, M { FltBMode::Notch, 0, 0, "Notch" } })
    {
        ExtendedFilter::Coefs k; ExtendedFilter::set (k, t.m, 0, 1000, 0, 0, 0, fs); auto g = [&] (double hz) { ExtendedFilter q; return resp ([&] (float x) { return q.process (x, k); }, hz); };
        const double a = g (250), b = g (4000); check (std::abs (a - t.lo) < 4 && std::abs (b - t.hi) < 4 && (t.m != FltBMode::Notch || g (1000) < -40), std::string ("filter B ") + t.n, f ("-2oct %.1f dB, +2oct %.1f dB", a, b));
    }
    for (double sr : { 44100., 48000., 88200., 96000., 192000. })
    {
        Rig r (sr, 333); Rng g; r[P::fltBlend] = 0.5f; r[P::fltBMode] = 7; for (int i = 0; i < 4; ++i) r[P::osc (i, Osc::level)] = 1;
        for (int i = 0; i < 8; ++i) r.on (0.01 * i, 30 + 9 * i);
        r.run (1.5, [&] (double) { r[P::fltACutoff] = 16 * std::pow (1250.f, g.uni()); r[P::fltBCutoff] = 16 * std::pow (1250.f, g.uni()); r[P::fltARes] = g.uni(); r[P::fltBRes] = g.uni(); r[P::fltADrive] = g.uni(); r[P::fltBMorph] = g.uni(); r[P::fltRouting] = (float) (g.next() % 3); });
        double pk = 0; bool fin = true; for (auto v : r.L) { fin &= std::isfinite (v); pk = std::max (pk, (double) std::abs (v)); }
        check (fin && pk < 20 && rms (r.L, 100, r.L.size()) > 0.01, "stability under random cutoff/res/drive jumps @" + std::to_string ((int) sr), f ("peak %.1f", pk));
    }
}
static void envelopes()
{
    section ("Envelopes and LFO");
    for (float dt : { 0.0003f, 0.00033f, 0.005f })
    {
        Envelope e; Envelope::Times t { 0.1f, 0.5f, 0.4f, 0.3f, 0 }; e.gateOn (0, false); float at = 0; while (e.value() < 0.999f && at < 1) { e.advance (dt, t); at += dt; }
        for (float x = 0; x < 1.5f; x += dt) e.advance (dt, t);
        const float sus = e.value(); e.gateOff(); float rel = 0; while (e.value() > sus * 0.01f && rel < 2) { e.advance (dt, t); rel += dt; }
        check (std::abs (at - 0.1f) < 0.006f && std::abs (sus - 0.4f) < 0.002f && std::abs (rel - 0.3f) < 0.02f, f ("ADSR timing independent of control rate (dt %.2f ms)", dt * 1000), f ("attack %.3f s, release %.3f s", at, rel));
    }
    { Envelope e; Envelope::Times t { 0.01f, 0.05f, 0.0f, 0.1f, 1 }; e.gateOn (0, false); e.advance (.001f, t); e.gateOff(); float pk = 0; for (int i = 0; i < 400; ++i) pk = std::max (pk, e.advance (.001f, t)); check (pk > 0.99f && ! e.active(), "one-shot ignores note-off"); }
    { Envelope e; Envelope::Times t { 0.01f, 0.05f, 0.0f, 0.1f, 2 }; e.gateOn (0, false); int pks = 0; float a = 0, b = 0; for (int i = 0; i < 1000; ++i) { const float c = e.advance (.001f, t); pks += b > a && b >= c && b > .9f; a = b; b = c; } check (pks > 8, "loop mode cycles while held", f ("%.0f cycles/s", pks)); }
    auto p = defaultParams();
    for (int w = 0; w < 9; ++w) { LfoUnit l; l.seed (5); p[P::lfo (0, Lfo::wave)] = (float) w; p[P::lfo (0, Lfo::rate)] = 5; double mx = -9, mn = 9, s = 0; for (int i = 0; i < 60000; ++i) { const float v = l.advance (.0005f, p.data() + P::lfo (0, 0), p.data() + P::kLfoUser, 120, 0); if (i > 100) { mx = std::max (mx, (double) v); mn = std::min (mn, (double) v); s += v; } }
      check (mx <= 1.0001 && mn >= -1.0001 && mx - mn > 1.2 && (w >= 5 && w <= 7 || std::abs (s / 60000) < 0.05), "LFO " + paramTable()[(size_t) P::lfo (0, Lfo::wave)].choices[(size_t) w], f ("%.2f .. %.2f", mn, mx)); }
}
static void allocation()
{
    section ("Voice allocation (owner's manual charts)");
    auto play = [] (Rig& r, std::vector<int> ns) { std::string s; for (int n : ns) { r.on (r.now / r.fs, n); r.run (0.02); s += chart (r) + "| "; } return s; };
    { Rig r; r[P::voiceEngine] = 0; r[P::voiceMode] = 1; const auto s = play (r, { 48, 52, 55, 60, 64 }); check (s == "48 -1 -1 -1 | 48 52 -1 -1 | 48 52 55 -1 | 48 52 55 60 | 64 52 55 60 | ", "CLASSIC POLY chart (page 21)", s); }
    { Rig r; r[P::voiceMode] = 2; const auto s = play (r, { 48, 52, 55, 59, 60 }); check (s == "48 48 48 48 | 52 52 48 48 | 55 52 48 -1 | 55 52 48 59 | 60 52 48 59 | ", "UNISON/SHARE chart (page 20)", s); }
    { Rig r; r[P::voiceMode] = 0; std::string s; auto at = [&] (int n, bool on) { if (on) r.on (r.now / r.fs, n); else r.off (r.now / r.fs, n); r.run (0.02); s += std::to_string ((int) r.e.voice (0).oscNote (0)) + " "; };
      for (int n : { 60, 64, 62, 67, 65 }) at (n, true); for (int n : { 65, 67, 62, 64 }) at (n, false); check (s == "60 64 62 67 65 67 62 64 60 ", "UNISON last-note priority with return to previous note", s); }
    { Rig r; r[P::voiceEngine] = 0; r[P::voiceMode] = 1; r[P::autoDamp] = 1; play (r, { 48, 52, 55 }); r.off (r.now / r.fs, 52); r.run (.02); const auto a = chart (r); r.on (r.now / r.fs, 71); r.run (.02); const auto b = chart (r); check (a == "48 -1 55 -1 " && b == "48 71 55 -1 ", "reset assign reuses the lowest free VCO, auto damp on", a + "| " + b); }
    { Rig r; r[P::voiceEngine] = 0; r[P::voiceMode] = 1; r[P::autoDamp] = 0; play (r, { 48, 52 }); r.off (r.now / r.fs, 52); r.run (.02); check (chart (r) == "48 52 -1 -1 ", "auto damp off keeps partial releases sounding", chart (r)); }
    { Rig r; r[P::voiceMode] = 0; r[P::splitOn] = 0; for (int pr = 0; pr < 4; ++pr) { Rig q; q[P::voiceMode] = 0; q[P::priority] = (float) pr; play (q, { 60, 72, 50, 64 }); const int want[] = { 64, 60, 50, 72 }; check ((int) q.e.voice (0).oscNote (0) == want[pr], "priority " + paramTable()[P::priority].choices[(size_t) pr]); } }
    auto act = [] (Rig& r) { int c = 0; for (int i = 0; i < 8; ++i) c += r.e.voice (i).gated(); return c; };
    { Rig r; play (r, { 40, 43, 47, 50, 54, 57, 61, 64 }); const int a = act (r); play (r, { 68 }); bool low = false; for (int i = 0; i < 8; ++i) low |= r.e.voice (i).gated() && (int) r.e.voice (i).oscNote (0) == 40; check (a == 8 && act (r) == 8 && ! low, "POLY 8: ninth note steals the oldest"); }
    { Rig r; r[P::stealMode] = 3; play (r, { 40, 43, 47, 80, 54, 57, 61, 64 }); play (r, { 45 }); bool hi = false; for (int i = 0; i < 8; ++i) hi |= (int) r.e.voice (i).oscNote (0) == 80; check (! hi, "steal highest"); }
    { Rig r; r[P::voiceMode] = 4; r[P::uniVoices] = 6; play (r, { 40 }); check (act (r) == 6, "UNISON voices"); }
    { Rig r; r[P::voiceMode] = 5; play (r, { 60, 48 }); check (act (r) == 2 && (int) r.e.voice (0).oscNote (0) == 60 && (int) r.e.voice (1).oscNote (0) == 48 && ! r.e.voice (0).oscGate (2) && r.e.voice (1).oscGate (2), "DUO: two layers, VCO 1+2 high / 3+4 low"); }
    { Rig r; r[P::voiceMode] = 6; play (r, { 60 }); std::set<int> s; for (int i = 0; i < 8; ++i) if (r.e.voice (i).gated()) s.insert ((int) r.e.voice (i).oscNote (0)); check (s == std::set<int> { 60, 64, 67 }, "CHORD (expanded)"); }
    { Rig r; r[P::voiceEngine] = 0; r[P::voiceMode] = 6; r[P::chordSize] = 4; play (r, { 60 }); check (chart (r) == "60 64 67 72 ", "CHORD memory (classic, one VCO per tone)"); }
    { Rig r; r[P::voiceMode] = 7; r[P::stackSize] = 4; play (r, { 60, 64 }); check (act (r) == 8, "STACK: 4 layers x 2 notes"); }

    section ("Note handling");
    for (int mode = 0; mode < 8; ++mode)
        for (int eng = 0; eng < 2; ++eng)
        {
            Rig r (48000, 97); r[P::voiceMode] = (float) mode; r[P::voiceEngine] = (float) eng; Rng g; g.seed ((uint32_t) (mode * 2 + eng)); std::vector<int> down;
            for (int i = 0; i < 500; ++i) { const double t = i * 0.004; if (down.size() < 12 && (g.next() & 1)) { const int n = 30 + (int) (g.next() % 60); r.on (t, n); down.push_back (n); } else if (! down.empty()) { const size_t k = g.next() % down.size(); r.off (t, down[k]); down.erase (down.begin() + (long) k); } if (i % 60 == 20) r.midi (t, 0xB0, 64, 127); if (i % 60 == 50) r.midi (t, 0xB0, 64, 0); }
            for (int n : down) r.off (2.05, n); r.midi (2.06, 0xB0, 64, 0); r.run (2.6);
            if (r.e.anyActive() || ! r.e.manager().state().keys.empty()) check (false, "stuck notes in mode " + std::to_string (mode)); else if (eng == 1) check (true, "500 random events with pedal, no stuck notes: " + paramTable()[P::voiceMode].choices[(size_t) mode]);
        }
    { Rig r; r.midi (0, 0xB0, 64, 127); r.on (0.01, 60); r.off (0.1, 60); r.run (0.3); const bool a = r.e.anyActive(); r.midi (0.3, 0xB0, 64, 0); r.run (0.3); check (a && ! r.e.anyActive(), "sustain pedal holds and releases"); }
    { Rig r; r.on (0, 60); r.on (0.01, 60); r.off (0.05, 60); r.run (0.2); const bool a = r.e.anyActive(); r.off (0.2, 60); r.run (0.2); check (a && ! r.e.anyActive(), "overlapping equal notes"); }
    { Rig r; r.on (0, 60); r.run (0.1, [&] (double t) { if (t > 0.05) r[P::transpose] = 7; }); r.off (0.1, 60); r.run (0.3); check (! r.e.anyActive(), "note-off matches after transpose changed while held"); }
    { Rig r; r.on (100.4 / 48000, 60); r[P::osc (0, Osc::phaseReset)] = 1; r.run (0.01); size_t i = 0; while (i < r.L.size() && std::abs (r.L[i]) < 1e-6f) ++i; check (i >= 100 && i <= 114, "note-on is sample accurate (offset 100 + decimator)", f ("first sound at %.0f", (double) i)); }
    { Rig r; r[P::mpeOn] = 1; r.on (0, 60, 100, 1); r.on (0, 67, 100, 2); r.midi (0.01, 0xE1, 0, 96); r.midi (0.01, 0xD2, 90, 0); r.midi (0.01, 0xB1, 74, 127); r.run (1.6); const auto m = spectrum (r.L, 9600, 65536); const double up = 261.6256 * std::exp2 (48 * 4096. / 8191 / 12), st = 391.995;
      check (peakAt (m, up, r.fs) > 0.05 && peakAt (m, st, r.fs) > 0.05 && peakAt (m, 261.63, r.fs) < 0.01, "MPE: per-note bend moves only its own note"); }
    { Rig a, b; for (auto* r : { &a, &b }) { (*r)[P::mpeOn] = 1; (*r)[P::fltACutoff] = 300; (*r)[P::mod (1, Mod::source)] = (float) MSrc::Slide; (*r)[P::mod (1, Mod::dest)] = (float) MDst::CutoffA; (*r)[P::mod (1, Mod::amount)] = 0.8f; r->on (0, 60, 100, 1); } b.midi (0.01, 0xB1, 74, 127); a.midi (0.01, 0xB2, 74, 127); a.run (.5); b.run (.5); check (rms (b.L, 12000, 24000) > 1.3 * rms (a.L, 12000, 24000), "MPE: slide is per note"); }
}
static void modulation()
{
    section ("Modulation");
    int dead = 0; std::string names;
    for (int d = 1; d < (int) MDst::COUNT; ++d)
    {
        auto mk = [&] (float amt) { Rig r; for (int i = 0; i < 4; ++i) r[P::osc (i, Osc::level)] = 0.6f; r[P::osc (0, Osc::wave)] = 3; r[P::osc (3, Osc::pan)] = 0.3f; r[P::fltACutoff] = 900; r[P::fltBlend] = 0.4f; r[P::fltBCutoff] = 400; r[P::fxOn] = 1; r[P::fxMode] = 1; r[P::omat (0, OMat::type)] = 2; r[P::omat (1, OMat::type)] = 4; r[P::omat (2, OMat::type)] = 1; r[P::omat (2, OMat::dst)] = 4; r[P::omat (2, OMat::amount)] = .5f;
            r[P::choOn] = r[P::drvOn] = r[P::dlyOn] = r[P::revOn] = 1; r[P::osc (0, Osc::pwm)] = 0.3f; r[P::osc (0, Osc::pwm)] = 0.5f; r[P::pwmSource] = 1; r[P::mod (2, Mod::source)] = (float) MSrc::Lfo2; r[P::mod (2, Mod::dest)] = (float) MDst::Fine; r[P::mod (2, Mod::amount)] = .5f;
            r[P::mod (1, Mod::source)] = (float) MSrc::Velocity; r[P::mod (1, Mod::dest)] = (float) d; r[P::mod (1, Mod::amount)] = amt; r.on (0, 50); r.run (1.2); return r; };
        Rig a = mk (0), b = mk (0.35f); double df = 0; for (size_t i = 0; i < a.L.size(); ++i) df += std::pow (a.L[i] - b.L[i], 2) + std::pow (a.R[i] - b.R[i], 2);
        if (std::sqrt (df / a.L.size()) < 1e-3) { ++dead; names += paramTable()[(size_t) P::mod (0, Mod::dest)].choices[(size_t) d] + ", "; }
    }
    check (dead == 0, "every matrix destination changes the sound", dead ? names : "35 destinations");
    dead = 0; names.clear();
    for (int s = 1; s < (int) MSrc::COUNT; ++s)
    {
        auto mk = [&] (float amt) { Rig r; r[P::fltACutoff] = 600; r[P::mod (1, Mod::source)] = (float) s; r[P::mod (1, Mod::dest)] = (float) MDst::CutoffA; r[P::mod (1, Mod::amount)] = amt; if (s == (int) MSrc::SeqMod) { r[P::seqOn] = 1; for (int k = 0; k < 16; ++k) r[P::seqS (k, SeqS::mod)] = 0.8f; }
            r.midi (0, 0xB0, 1, 100); r.midi (0, 0xB0, 2, 100); r.midi (0, 0xB0, 11, 100); r.midi (0, 0xB0, 74, 100); r.midi (0, 0xE0, 0, 100); r.midi (0, 0xD0, 100, 0); r.on (0.001, 50); r.midi (0.002, 0xA0, 50, 100); r.run (0.5); return r; };
        Rig a = mk (0), b = mk (0.5f); double df = 0; for (size_t i = 0; i < a.L.size(); ++i) df += std::pow (a.L[i] - b.L[i], 2); if (std::sqrt (df / a.L.size()) < 1e-3) { ++dead; names += paramTable()[(size_t) P::mod (0, Mod::source)].choices[(size_t) s] + ", "; }
    }
    check (dead == 0, "every matrix source works", dead ? names : "20 sources");
    for (int l = 0; l < kNumMotionLanes; ++l)
    {
        auto mk = [&] (float a) { Rig r; r[P::moOn] = 1; r[P::moLength] = 0.4f; r[P::osc (0, Osc::wave)] = 3; r[P::osc (1, Osc::level)] = .5f; r[P::fxOn] = 1; r[P::fxMode] = 2; r[P::fltACutoff] = 800; r[P::moAmt (l)] = a; for (int k = 0; k < 8; ++k) r[P::moPt (l, k)] = k < 4 ? 0.8f : -0.5f; r.on (0, 50); r.run (.6); return r; };
        Rig a = mk (0), b = mk (.7f); double df = 0; for (size_t i = 0; i < a.L.size(); ++i) df += std::pow (a.L[i] - b.L[i], 2); check (std::sqrt (df / a.L.size()) > 1e-3, "motion lane " + paramTable()[(size_t) P::moAmt (l)].name);
    }
    { Rig a, b; for (auto* r : { &a, &b }) { (*r)[P::chProfile] = 2; (*r)[P::chAmount] = 1; r->on (0, 50); r->run (.5); } check (a.L == b.L, "character engine is deterministic (same serial = same render)");
      Rig c; c[P::chProfile] = 2; c[P::chAmount] = 1; c[P::chSeed] = 7; c.on (0, 50); c.run (.5); check (a.L != c.L, "different unit serial = different unit");
      AnalogCharacter ch; ch.seed (3, 1); AnalogCharacter::VoiceState o; auto p = defaultParams(); for (int i = P::chAmount; i < P::chSeed; ++i) p[(size_t) i] = 1; p[P::chProfile] = 2; float mx = 0; for (int i = 0; i < 400000; ++i) { ch.update (.001f, p.data(), o); for (float x : o.cents) mx = std::max (mx, std::abs (x)); } check (mx <= 35.f, "worst-case drift stays bounded", f ("%.1f cent", mx)); }
}
static void sequencing()
{
    section ("Arpeggiator, sequencer, clock");
    auto onsets = [] (Rig& r) { std::vector<std::pair<long, int>> v; for (auto& e : r.out) if ((e.second.status & 0xF0) == 0x90) v.push_back ({ e.first, e.second.d1 }); return v; };
    auto notes = [] (const std::vector<std::pair<long, int>>& v, size_t n) { std::string s; for (size_t i = 0; i < std::min (n, v.size()); ++i) s += std::to_string (v[i].second) + " "; return s; };
    auto arp = [] { Rig r (48000, 441); r[P::arpOn] = 1; r[P::arpMidiOut] = 1; r.tr.bpm = 120; r.on (0, 60); r.on (0, 64); r.on (0, 67); return r; };
    const char* want[] = { "60 64 67 72 76 79 60 64 ", "79 76 72 67 64 60 79 76 ", "60 64 67 72 76 79 76 72 67 64 60 64 " };
    for (int pt = 0; pt < 3; ++pt) { Rig r = arp(); r[P::arpPattern] = (float) pt; r[P::arpOctaves] = 2; r.run (2); const auto s = notes (onsets (r), pt == 2 ? 12 : 8); check (s == want[pt], "arp " + paramTable()[P::arpPattern].choices[(size_t) pt] + " over 2 octaves", s); }
    { Rig r = arp(); r.run (4); auto v = onsets (r); long err = 0; for (size_t i = 0; i < v.size(); ++i) err = std::max (err, std::abs (v[i].first - (long) i * 6000)); check (v.size() == 32 && err <= 1, "arp 1/16 at 120 bpm is sample accurate over 4 s", f ("max %.0f samples", (double) err)); }
    { Rig r = arp(); r[P::arpSwing] = 0.5f; r.run (1); auto v = onsets (r); check (std::abs (v[1].first - 7500) <= 1 && std::abs (v[2].first - 12000) <= 1, "swing"); }
    { Rig r = arp(); r[P::arpS (1, ArpS::ratchet)] = 3; r[P::arpS (2, ArpS::on)] = 0; r.run (1); auto v = onsets (r); check (std::abs (v[1].first - 6000) <= 1 && std::abs (v[2].first - 8000) <= 1 && std::abs (v[3].first - 10000) <= 1 && std::abs (v[4].first - 18000) <= 1, "ratchet x3 and step skip"); }
    { Rig r = arp(); r[P::arpLatch] = 1; r.off (.3, 60); r.off (.3, 64); r.off (.3, 67); r.run (1); const auto a = onsets (r).size(); r.on (1, 50); r.run (.5); check (a == 8 && onsets (r).back().second == 50, "latch continues, new key replaces pattern"); }
    { Rig r = arp(); r.off (.5, 60); r.off (.5, 64); r.off (.5, 67); r.run (1.5); int bal = 0; for (auto& e : r.out) bal += (e.second.status & 0xF0) == 0x90 ? 1 : -1; check (bal == 0 && ! r.e.anyActive(), "every generated note-on gets its note-off"); }
    { Rig r (48000, 512); r[P::arpOn] = 1; r[P::arpMidiOut] = 1; r.tr = { 137.0, 7.33, true, true }; r.on (.05, 60); r.run (3); auto v = onsets (r); double e = 0; for (auto& x : v) { const double q = (7.33 + (double) x.first / 48000 * 137 / 60) * 4; e = std::max (e, std::abs (q - std::round (q)) / 4 * 60 / 137 * 48000); } check (v.size() > 20 && e < 1.5, "arp locks to host timeline (start at ppq 7.33, 137 bpm)", f ("max %.2f samples off grid", e)); }
    { Rig r (48000, 480); r[P::arpOn] = 1; r[P::arpMidiOut] = 1; r.tr = { 120, 0, true, true }; r.on (0, 60); r.run (1.03); r.tr.ppq = 4; const long j = r.now; r.run (1); auto v = onsets (r); bool ok = false; for (auto& x : v) ok |= std::abs (x.first - j) <= 1; int bal = 0; for (auto& e : r.out) bal += (e.second.status & 0xF0) == 0x90 ? 1 : -1; check (ok && bal <= 1, "host loop/locate re-aligns immediately"); }
    { Rig r (48000, 256); r[P::clockSource] = 1; r[P::arpOn] = 1; r[P::arpMidiOut] = 1; const double iv = 60.0 / 100 / 24; for (int i = 0; i < 24 * 2; ++i) r.midi (i * iv, 0xF8, 0, 0); r.midi (48 * iv - 1e-4, 0xFA, 0, 0); for (int i = 48; i < 24 * 10; ++i) r.midi (i * iv, 0xF8, 0, 0); r.on (47 * iv, 60); r.run (5.5); auto v = onsets (r); std::vector<long> g; for (auto& x : v) if (x.first > 1.25 * 48000) g.push_back (x.first); double e = 0; for (size_t i = 1; i < g.size(); ++i) e = std::max (e, std::abs ((double) (g[i] - g[i - 1]) - 7200)); check (g.size() > 20 && e < 40, "arp follows external MIDI clock at 100 bpm", f ("max jitter %.1f samples", e)); }
    { Rig r (48000, 300); r[P::seqOn] = 1; r[P::seqMidiOut] = 1; r[P::seqLength] = 4; const int pt[] = { 0, 12, 7, -5 }; for (int i = 0; i < 4; ++i) r[P::seqS (i, SeqS::pitch)] = (float) pt[i]; r.tr.bpm = 120; r.on (0, 48); r.run (1.2); const auto v = onsets (r); check (notes (v, 8) == "48 60 55 43 48 60 55 43 " && std::abs (v[7].first - 42000) <= 1, "sequencer pitch, length and timing", notes (v, 8)); }
    { Rig r; r[P::seqOn] = 1; r[P::arpOn] = 1; r[P::arpMidiOut] = r[P::seqMidiOut] = 1; r[P::seqLength] = 2; r[P::seqDivision] = 6; r[P::seqS (1, SeqS::pitch)] = 5; r.on (0, 60); r.run (1); const auto s = notes (onsets (r), 99); check (s == "60 60 60 60 65 65 65 65 ", "policy: sequencer transposes arp, single note source", s); }
    { Rig r; r[P::seqOn] = 1; r[P::seqMidiOut] = 1; for (int i = 0; i < 16; ++i) r[P::seqS (i, SeqS::prob)] = 0.5f; r.on (0, 60); r.run (16); const double n = (double) onsets (r).size(); check (n > 45 && n < 83, "step probability 50 %", f ("%.0f of 128 steps", n)); }
    { Rig r; r[P::voiceMode] = 0; r[P::seqOn] = 1; r[P::seqLength] = 2; r[P::seqS (0, SeqS::slide)] = 1; r[P::seqS (1, SeqS::pitch)] = 12; r[P::trigMode] = 0; r.on (0, 48); r.run (.145); const float a = r.e.voice (0).loudness(); check (r.e.voice (0).gated() && a > .9f, "slide overlaps into a legato glide"); }
    { Rig r = arp(); r[P::voiceEngine] = 0; r[P::voiceMode] = 1; std::string s; for (int i = 0; i < 5; ++i) { r.run (0.02); const int m = r.e.voice (0).oscGate (0) | r.e.voice (0).oscGate (1) << 1 | r.e.voice (0).oscGate (2) << 2 | r.e.voice (0).oscGate (3) << 3; s += std::to_string (m) + " "; r.run (.105); } check (s == "1 2 4 8 1 ", "classic poly + arp plays VCO 1-2-3-4 in turn (continuous assign)", s); }
    { Rig r = arp(); r[P::arpOscSeq] = 1; r[P::voiceMode] = 0; r[P::arpS (0, ArpS::oscMask)] = 5; r[P::arpS (1, ArpS::oscMask)] = 10; r.run (.02); const bool a = r.e.voice (0).oscGate (0) && ! r.e.voice (0).oscGate (1) && r.e.voice (0).oscGate (2); r.run (.125); const bool b = ! r.e.voice (0).oscGate (0) && r.e.voice (0).oscGate (1); check (a && b, "oscillator sequence masks VCOs per step"); }
    { Rng g; g.seed (9); Rig r (48000, 128); r[P::arpOn] = 1; std::vector<int> d; for (int i = 0; i < 300; ++i) { const double t = i * .01; if (g.next() & 1) { const int n = 40 + (int) (g.next() % 40); r.on (t, n); d.push_back (n); } else if (! d.empty()) { r.off (t, d[0]); d.erase (d.begin()); } } for (int n : d) r.off (3.01, n);
      r.run (3.2, [&] (double) { if (g.next() % 20 == 0) { r[P::arpOn] = (float) (g.next() & 1); r[P::seqOn] = (float) (g.next() & 1); r[P::seqPolicy] = (float) (g.next() % 3); r[P::voiceMode] = (float) (g.next() % 8); r[P::arpPattern] = (float) (g.next() % 6); r[P::arpLatch] = (float) (g.next() & 1); } }); r[P::arpLatch] = 0; r.run (.5); check (! r.e.anyActive(), "random mode/arp/seq switching while playing leaves no stuck notes"); }
}
static void effects()
{
    section ("Effects and output");
    auto note = [] (Rig& r) { r[P::fltACutoff] = 2500; r[P::osc (1, Osc::level)] = 0.6f; r.on (0, 57); r.off (1.0, 57); };
    const int on[] = { P::choOn, P::drvOn, P::dlyOn, P::revOn }; const char* nm[] = { "chorus", "drive", "delay", "reverb" }; const int md[] = { P::choMode, P::drvMode, P::dlyMode, P::revMode }; const int modes[] = { 3, 4, 4, 4 };
    for (int x = 0; x < 4; ++x)
    {
        std::vector<std::vector<float>> rs; bool fin = true; double lo = 99, hi = -99;
        for (int m = -1; m < modes[x]; ++m) { Rig r; note (r); if (m >= 0) { r[on[x]] = 1; r[md[x]] = (float) m; } r.run (2); for (auto v : r.L) fin &= std::isfinite (v); rs.push_back (r.L); if (m >= 0) { const double d = db (rms (r.L, 4800, 48000) / rms (rs[0], 4800, 48000)); lo = std::min (lo, d); hi = std::max (hi, d); } }
        double mind = 9; for (size_t a = 0; a < rs.size(); ++a) for (size_t b = a + 1; b < rs.size(); ++b) { double d = 0; for (size_t i = 0; i < rs[a].size(); ++i) d += std::pow (rs[a][i] - rs[b][i], 2); mind = std::min (mind, std::sqrt (d / rs[a].size())); }
        check (fin && mind > 2e-3, std::string (nm[x]) + ": every mode differs from the others and from bypass", f ("level %+.1f..%+.1f dB", lo, hi));
    }
    for (int x = 0; x < 4; ++x)      // click-free bypass: largest sample-to-sample step on a sine-like tone
    {
        Rig r; r[P::osc (0, Osc::wave)] = 2; r[P::fltACutoff] = 300; r.on (0, 57); r[md[x]] = 0; auto st = [] (const std::vector<float>& v, size_t a, size_t b) { double m = 0; for (size_t i = a + 2; i < b; ++i) m = std::max (m, (double) std::abs (v[i] - 2 * v[i - 1] + v[i - 2])); return m; };
        r.run (.5); r[on[x]] = 1; r.run (.7); r[on[x]] = 0; r.run (.4); const double base = std::max (st (r.L, 12000, 24000), st (r.L, 40000, 57000)), sw = std::max (st (r.L, 24000, 30000), st (r.L, 57600, 63000)); check (sw < base * 2 + 0.002, std::string (nm[x]) + ": click-free on/off", f ("2nd difference %.4f vs %.4f", sw, base));
    }
    { Rig r; for (int i = 0; i < 4; ++i) r[P::osc (i, Osc::level)] = 1; r[P::masterVolume] = 6; r[P::mstOn] = 1; r[P::mstCeiling] = -1; for (int i = 0; i < 8; ++i) r.on (0, 36 + 5 * i); r.run (1); float pk = 0; for (size_t i = 0; i < r.L.size(); ++i) pk = std::max ({ pk, std::abs (r.L[i]), std::abs (r.R[i]) }); check (db (pk) < -0.99, "limiter never exceeds its ceiling", f ("%.2f dBFS", db (pk))); }
    { Rig r; for (int i = 0; i < 4; ++i) { r[P::osc (i, Osc::level)] = 1; r[P::osc (i, Osc::wave)] = 3; r[P::osc (i, Osc::pw)] = .1f; } r[P::fltADrive] = 1; r[P::fltASat] = 1; r[P::drvOn] = 1; r[P::drvAmount] = 1; r.on (0, 33); r.run (3); double s = 0; for (size_t i = 48000; i < r.L.size(); ++i) s += r.L[i]; s /= (double) (r.L.size() - 48000); check (std::abs (s) < 0.004, "DC offset with asymmetric waves and tube drive", f ("%.5f", s)); }
    { Rig r; r[P::osc (0, Osc::pan)] = -1; r.on (0, 57); r.run (.5); check (rms (r.R, 5000, 24000) < 1e-4 && rms (r.L, 5000, 24000) > .05, "hard pan is clean"); Rig q; q.on (0, 57); q.run (.5); check (q.L == q.R, "centred patch is exactly mono"); }
    { Rig r; r[P::voiceMode] = 4; r[P::uniVoices] = 8; r[P::uniSpread] = 1; r.on (0, 57); r.run (1); double lr = 0, ll = 0, rr = 0; for (size_t i = 9600; i < r.L.size(); ++i) { lr += r.L[i] * r.R[i]; ll += r.L[i] * r.L[i]; rr += r.R[i] * r.R[i]; } check (lr / std::sqrt (ll * rr) < .8 && std::abs (db (std::sqrt (ll / rr))) < 2, "unison spread is wide and balanced", f ("correlation %.2f, L/R %.2f dB", lr / std::sqrt (ll * rr), db (std::sqrt (ll / rr)))); }
    { Rig r; r.on (0, 57); r[P::osc (0, Osc::wave)] = 2; r[P::fltACutoff] = 300; r.run (.5); const size_t a = r.L.size(); r[P::masterVolume] = -20; r[P::fltACutoff] = 1500; r[P::osc (0, Osc::level)] = .3f; r.run (.3); double m = 0; for (size_t i = a - 200; i < r.L.size(); ++i) m = std::max (m, (double) std::abs (r.L[i] - r.L[i - 1])); double b = 0; for (size_t i = 10000; i < a; ++i) b = std::max (b, (double) std::abs (r.L[i] - r.L[i - 1])); check (m < 1.6 * b, "parameter jumps are smoothed", f ("%.4f vs %.4f", m, b)); }
    { Rig a (48000, 64), b (48000, 1024); for (auto* r : { &a, &b }) { note (*r); (*r)[P::arpOn] = 1; (*r)[P::revOn] = 1; r->run (1.2); } double d = 0; for (size_t i = 0; i < a.L.size(); ++i) d = std::max (d, (double) std::abs (a.L[i] - b.L[i])); check (d < 0.02, "result independent of host block size", f ("max difference %.5f", d)); }
}
static void performance()
{
    section ("CPU (single core, this machine)");
    for (double sr : { 48000., 96000. })
    {
        Rig r (sr, 256); for (int i = 0; i < 4; ++i) { r[P::osc (i, Osc::level)] = .7f; r[P::osc (i, Osc::pan)] = i * .3f - .4f; } r[P::fltBlend] = .5f; r[P::fxOn] = 1; r[P::fxMode] = 1; r[P::chProfile] = 1; r[P::choOn] = r[P::drvOn] = r[P::dlyOn] = r[P::revOn] = r[P::mstOn] = 1; for (int i = 0; i < 8; ++i) r.on (0, 40 + 5 * i);
        const auto t0 = std::chrono::steady_clock::now(); r.run (4); const double worst = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count() / 4;
        Rig q (sr, 256); q[P::voiceMode] = 0; q[P::osc (1, Osc::level)] = .7f; q.on (0, 40); const auto t1 = std::chrono::steady_clock::now(); q.run (4); const double lite = std::chrono::duration<double> (std::chrono::steady_clock::now() - t1).count() / 4;
        check (worst < .8, "worst case: 8 voices, 32 VCOs, 32 stereo filters, S&X, all effects @" + std::to_string ((int) sr), f ("%.1f %% (mono patch %.1f %%)", worst * 100, lite * 100));
    }
}
int main()
{
    section ("Parameters");
    { std::set<std::string> ids; bool ok = true; for (auto& d : paramTable()) { ok &= ! d.id.empty() && ids.insert (d.id).second && d.def >= d.min && d.def <= d.max; for (float n : { 0.f, .3f, 1.f }) ok &= std::abs (d.toNorm (d.fromNorm (n)) - n) < (d.isInt || d.isBool || ! d.choices.empty() ? 1.f : 1e-3f); } check (ok, "table complete, unique IDs, ranges invertible", f ("%.0f parameters", (double) paramTable().size())); }
    oscillators(); interactions(); filters(); envelopes(); allocation(); modulation(); sequencing(); effects(); performance();
    std::printf ("\n%d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
