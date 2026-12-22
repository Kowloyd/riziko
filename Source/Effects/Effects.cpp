#include "Effects.h"

namespace mpx
{
void EffectsEngine::prepare (float s)
{
    sr = s;
    for (auto* f : { &fc, &fv, &fd, &fr, &fm }) f->prepare (s);
    cL.prepare ((int) (0.05f * s)); cR.prepare ((int) (0.05f * s));
    dL.prepare ((int) (4.2f * s)); dR.prepare ((int) (4.2f * s));
    for (auto& d : rv) d.prepare ((int) (0.25f * s));
    for (auto& a : ap) a.prepare ((int) (0.03f * s));
    pre.prepare ((int) (0.25f * s)); shim.prepare ((int) (0.2f * s));
    for (auto& d : dDc) d.prepare (s);
    for (auto& o : cLp) o.setHz (7500, s);
    for (auto& o : rHp) o.setHz (90, s);
    shLp.setHz (5200, s);
    reset();
}
void EffectsEngine::reset()
{
    for (auto* d : { &cL, &cR, &dL, &dR, &pre, &shim }) d->clear();
    for (auto& d : rv) d.clear();
    for (auto& a : ap) a.clear();
    for (auto& o : dOs) o.reset();
    for (auto& o : rvLp) o.z = 0;
    env = 0; limG = 1; shOut = 0; dPrimed = rPrimed = false;
    for (auto* f : { &fc, &fv, &fd, &fr, &fm }) { f->gate = 0; f->asleep = f->fresh = true; }
    masterFresh = true;
}
void EffectsEngine::process (float* l, float* r, int n, const float* p, float bpm, const FxMods& m)
{
    static constexpr char orders[][5] = { "VCDR", "CVDR", "VDCR", "VCRD", "CDVR", "DVCR", "DCRV", "RDCV" };   // same order as fx_order
    for (int i = 0; i < 4; ++i)
        switch (orders[std::clamp ((int) p[P::fxOrder], 0, 7)][i])
        {
            case 'V': drive (l, r, n, p, m.driveAmt); break;
            case 'C': chorus (l, r, n, p, m.chorusMix); break;
            case 'D': delay (l, r, n, p, bpm, m.delayMix, m.delayFb); break;
            case 'R': reverb (l, r, n, p, m.reverbMix); break;
        }
    master (l, r, n, p);
}

void EffectsEngine::chorus (float* l, float* r, int n, const float* p, float mm)
{
    fc.targets (p[P::choOn] > 0.5f, p[P::choMix] + mm, p[P::choIn], p[P::choOut]);
    if (fc.idle()) { if (! fc.asleep) { cL.clear(); cR.clear(); fc.asleep = true; } return; }
    if (fc.asleep) fc.wake (28);
    const int mode = (int) p[P::choMode]; const float depth = p[P::choDepth];
    const float inc = p[P::choRate] / sr, ms = sr * 0.001f;
    for (int i = 0; i < n; ++i)
    {
        fc.step(); cPh += inc; if (cPh >= 1.f) cPh -= 1.f;
        const float xl = l[i] * fc.in, xr = r[i] * fc.in;
        cL.push (cLp[0].lp (xl * fc.send)); cR.push (cLp[1].lp (xr * fc.send));
        float wl, wr;
        auto tri = [] (float x) { x -= std::floor (x); return x < 0.5f ? 4 * x - 1 : 3 - 4 * x; };
        if (mode == 0)                                             // two anti-phase bucket brigades
        {
            const float t = tri (cPh);
            wl = cL.read ((7.f + 3.2f * depth * t) * ms); wr = cR.read ((7.f - 3.2f * depth * t) * ms);
        }
        else if (mode == 1)                                        // three phases, slow + fast modulation
        {
            float s[3];
            for (int k = 0; k < 3; ++k)
            {
                const float ph = cPh + (float) k / 3.f;
                const float mo = std::sin (kTwoPi * ph) + 0.22f * std::sin (kTwoPi * (ph * 9.f));
                s[k] = (k == 1 ? cR : cL).read ((9.f + 1.6f * (float) k + 2.6f * depth * mo) * ms);
            }
            wl = 0.62f * (s[0] + 0.7f * s[1] + 0.2f * s[2]); wr = 0.62f * (s[2] + 0.7f * s[1] + 0.2f * s[0]);
        }
        else                                                       // wide, almost static image
        {
            const float t = std::sin (kTwoPi * cPh);
            const float a = cL.read ((5.5f + 1.1f * depth * t) * ms), b = cR.read ((6.8f - 1.1f * depth * t) * ms);
            wl = xl * 0.6f + a - 0.55f * cLp[2].lp (b); wr = xr * 0.6f + b - 0.55f * cLp[3].lp (a);
        }
        l[i] = lerp (l[i], ((1.f - fc.mix) * xl + fc.mix * wl) * fc.out, fc.gate); r[i] = lerp (r[i], ((1.f - fc.mix) * xr + fc.mix * wr) * fc.out, fc.gate);
    }
}

void EffectsEngine::drive (float* l, float* r, int n, const float* p, float mm)
{
    fv.targets (p[P::drvOn] > 0.5f, p[P::drvMix], p[P::drvIn], p[P::drvOut]);
    if (fv.idle()) { if (! fv.asleep) { for (auto& o : dOs) o.reset(); fv.asleep = true; } return; }
    if (fv.asleep) dAmt = clampf (p[P::drvAmount] + mm, 0, 1);
    if (fv.asleep) fv.wake (4);
    const int mode = (int) p[P::drvMode];
    const float target = clampf (p[P::drvAmount] + mm, 0, 1), hz = 900.f * std::pow (20.f, p[P::drvTone]);
    for (auto& t : dTone) t.setHz (hz, sr);
    auto shape = [mode] (float x)
    {
        switch (mode)
        {
            case 0:  { const float b = x + 0.22f; const float y = b > 0 ? b / (1.f + b) : b / (1.f - 0.55f * b); return 1.25f * (y - 0.18033f); }  // asymmetric tube curve
            case 1:  return 1.1f * x / std::sqrt (1.f + x * x * 1.4f) + 0.12f * softSat (x * 3.f);                                                    // transistor: harder knee, odd
            case 2:  return softSat (x);
            default: return clampf (x, -0.8f, 0.8f);
        }
    };
    for (int i = 0; i < n; ++i)
    {
        fv.step(); dAmt += (target - dAmt) * fv.k;
        const float g = 1.f + dAmt * dAmt * 24.f, comp = 1.f / std::sqrt (1.f + dAmt * dAmt * 9.f);
        float* ch[2] = { l, r };
        for (int c = 0; c < 2; ++c)
        {
            const float x = ch[c][i] * fv.in;
            auto& o = dOs[(size_t) c]; float a[2], b[4];
            o.u1.up (x, a[0], a[1]); o.u2.up (a[0], b[0], b[1]); o.u2.up (a[1], b[2], b[3]);
            for (auto& v : b) v = lerp (v, shape (v * g) * comp, fv.mix);       // dry path shares the oversampler: no comb filtering
            const float h1 = o.d2.down (b[0], b[1]), h2 = o.d2.down (b[2], b[3]);
            float y = dDc[(size_t) c].process (o.d1.down (h1, h2));
            y = lerp (y, dTone[(size_t) c].lp (y), fv.mix);
            ch[c][i] = lerp (ch[c][i], y * fv.out, fv.gate);
        }
    }
}

void EffectsEngine::delay (float* l, float* r, int n, const float* p, float bpm, float mm, float mf)
{
    fd.targets (p[P::dlyOn] > 0.5f, p[P::dlyMix] + mm, p[P::dlyIn], p[P::dlyOut]);
    if (fd.idle()) { if (! fd.asleep) { dL.clear(); dR.clear(); fd.asleep = true; } dPrimed = false; return; }
    if (fd.asleep) fd.wake (0);
    const int mode = (int) p[P::dlyMode];
    const float t = p[P::dlySync] > 0.5f ? divisionBeats ((int) p[P::dlyDivision]) * 60.f / bpm : p[P::dlyTime];
    const float target = clampf (t, 0.005f, 4.f) * sr;
    if (! dPrimed) { dTime = target; dPrimed = true; }
    const float slew = 1.f - std::exp (-1.f / (0.08f * sr));
    const float tone = p[P::dlyTone], hz = mode == 1 ? 3000.f * std::pow (6.f, tone) : mode == 3 ? 2000.f * std::pow (8.f, tone) : 900.f * std::pow (9.f, tone);
    for (auto& o : dLp) o.setHz (hz, sr);
    for (auto& o : dHp) o.setHz (mode == 2 ? 120.f : 30.f, sr);
    const float fbT = clampf (p[P::dlyFeedback] + mf, 0, 0.97f);
    for (int i = 0; i < n; ++i)
    {
        fd.step(); dTime += (target - dTime) * slew; dFb += (fbT - dFb) * fd.k;
        float mod = 0;
        if (mode == 2) { wow += 0.7f / sr; wow2 += 6.3f / sr; if (wow > 1) wow -= 1; if (wow2 > 1) wow2 -= 1;
                         mod = (0.0011f * std::sin (kTwoPi * wow) + 0.00013f * std::sin (kTwoPi * wow2)) * sr; }
        const float d = dTime + mod;
        float a = dL.read (d), b = dR.read (d);
        const float xl = l[i] * fd.in, xr = r[i] * fd.in;
        float fa = dHp[0].hp (dLp[0].lp (a)), fb = dHp[1].hp (dLp[1].lp (b));
        if (mode == 0) { fa = softSat (fa * 1.15f) * 0.95f; fb = softSat (fb * 1.15f) * 0.95f; }
        if (mode == 2) { fa = softSat (fa * 1.5f) * 0.72f; fb = softSat (fb * 1.5f) * 0.72f; }
        if (mode == 3) { dL.push (clampf (0.7f * (xl + xr) * fd.send + fb * dFb, -4, 4)); dR.push (clampf (fa * 0.95f, -4, 4)); }
        else           { dL.push (clampf (xl * fd.send + fa * dFb, -4, 4)); dR.push (clampf (xr * fd.send + fb * dFb, -4, 4)); }
        const float dry = std::min (1.f, 2.f - 2.f * fd.mix), wet = std::min (1.f, 2.f * fd.mix);
        l[i] = lerp (l[i], (xl * dry + fa * wet) * fd.out, fd.gate); r[i] = lerp (r[i], (xr * dry + fb * wet) * fd.out, fd.gate);
    }
}

void EffectsEngine::reverb (float* l, float* r, int n, const float* p, float mm)
{
    fr.targets (p[P::revOn] > 0.5f, p[P::revMix] + mm, p[P::revIn], p[P::revOut]);
    if (fr.idle()) { if (! fr.asleep) { for (auto& d : rv) d.clear(); for (auto& a : ap) a.clear(); pre.clear(); shim.clear(); shOut = 0; fr.asleep = true; } rPrimed = false; return; }
    if (fr.asleep) fr.wake (0);
    const int mode = (int) p[P::revMode]; const float size = p[P::revSize];
    static constexpr float ms[kLines] = { 29.7f, 37.1f, 41.1f, 43.7f, 53.3f, 59.9f, 67.1f, 73.3f };
    static constexpr float scale[] = { 0.42f, 0.72f, 1.35f, 1.3f }, rt[] = { 0.35f, 0.7f, 1.5f, 2.2f }, rtMax[] = { 1.4f, 4.f, 9.f, 14.f };
    static constexpr float diff[] = { 0.45f, 0.7f, 0.62f, 0.65f };
    const float sc = scale[mode] * (0.6f + 0.8f * size), t60 = rt[mode] * std::pow (rtMax[mode] / rt[mode], size);
    const float damp = 14000.f * std::pow (0.09f, p[P::revDamp]);
    for (auto& o : rvLp) o.setHz (damp, sr);
    std::array<float, kLines> tgt, fb;
    for (size_t i = 0; i < kLines; ++i)
    {
        tgt[i] = ms[i] * sc * 0.001f * sr; fb[i] = std::pow (10.f, -3.f * ms[i] * sc * 0.001f / t60);
        if (! rPrimed) rvLen[i] = tgt[i];
    }
    rPrimed = true;
    static constexpr float apMs[] = { 4.77f, 3.59f, 12.73f, 9.31f };
    const float preD = std::max (1.f, p[P::revPre] * sr), slew = 1.f - std::exp (-1.f / (0.15f * sr));
    const float g = diff[mode], modD = (mode == 0 ? 0.05f : 0.35f) * 0.001f * sr;
    for (int i = 0; i < n; ++i)
    {
        fr.step(); rPh += 0.55f / sr; if (rPh >= 1.f) rPh -= 1.f;
        const float xl = l[i] * fr.in, xr = r[i] * fr.in;
        pre.push (rHp[0].hp (0.5f * (xl + xr) * fr.send));
        float x = pre.read (preD) + shOut;
        for (size_t a = 0; a < 4; ++a)
        {
            const float d = ap[a].tap ((int) (apMs[a] * 0.001f * sr));
            const float v = x - g * d; ap[a].push (v); x = d + g * v;
        }
        std::array<float, kLines> o; float sum = 0;
        const float lf = std::sin (kTwoPi * rPh), lf2 = std::cos (kTwoPi * rPh);
        for (size_t k = 0; k < kLines; ++k)
        {
            rvLen[k] += (tgt[k] - rvLen[k]) * slew;
            const float md = (k & 1 ? lf : lf2) * modD * (k & 2 ? 1.f : -1.f);
            o[k] = rvLp[k].lp (rv[k].read (rvLen[k] + md)) * fb[k]; sum += o[k];
        }
        sum *= 2.f / kLines;                                      // Householder feedback matrix: lossless, dense
        const float side = 0.35f * (xl - xr) * fr.send;
        for (size_t k = 0; k < kLines; ++k) rv[k].push (o[k] - sum + x + (k & 1 ? side : -side));
        float wl = 0.34f * (o[0] + o[2] - o[4] + o[6]) + 0.2f * (o[1] - o[5]), wr = 0.34f * (o[1] + o[3] - o[5] + o[7]) + 0.2f * (o[2] - o[6]);
        if (mode == 3)                                            // octave-up grains fed back into the tank
        {
            shim.push (0.5f * (wl + wr));
            const float grain = 0.09f * sr; shPos += 1.f; if (shPos >= grain) shPos -= grain;
            const float p1 = shPos, p2 = p1 + grain * 0.5f >= grain ? p1 - grain * 0.5f : p1 + grain * 0.5f;
            auto win = [grain] (float q) { return 0.5f - 0.5f * std::cos (kTwoPi * q / grain); };
            const float up = shim.read (grain - p1 + 2.f) * win (p1) + shim.read (grain - p2 + 2.f) * win (p2);
            shOut = softSat (shLp.lp (up) * 0.55f);
        }
        else shOut *= 0.999f;
        const float dry = std::min (1.f, 2.f - 2.f * fr.mix), wet = std::min (1.f, 2.f * fr.mix);
        l[i] = lerp (l[i], (xl * dry + wl * wet) * fr.out, fr.gate); r[i] = lerp (r[i], (xr * dry + wr * wet) * fr.out, fr.gate);
    }
}

void EffectsEngine::master (float* l, float* r, int n, const float* p)
{
    fm.targets (p[P::mstOn] > 0.5f, p[P::mstMix], p[P::mstIn], p[P::mstOut]);
    if (fm.idle()) { gainReduction = 0; return; }
    const float thr = p[P::mstCompThresh], slope = 1.f - 1.f / p[P::mstCompRatio], makeup = dbToGain (-thr * slope * 0.4f);
    const float atk = 1.f - std::exp (-1.f / (0.008f * sr)), rel = 1.f - std::exp (-1.f / (0.13f * sr)), lrel = 1.f - std::exp (-1.f / (0.08f * sr));
    const float ceil = dbToGain (p[P::mstCeiling]);
    const float cT = p[P::mstCompOn] > 0.5f ? 1.f : 0.f, lT = p[P::mstLimitOn] > 0.5f ? 1.f : 0.f;
    float minG = 1;
    if (masterFresh) { width = p[P::mstWidth]; compOn = cT; limOn = lT; masterFresh = false; }
    for (int i = 0; i < n; ++i)
    {
        fm.step(); width += (p[P::mstWidth] - width) * fm.k; compOn += (cT - compOn) * fm.k; limOn += (lT - limOn) * fm.k;
        const float m = 0.5f * (l[i] + r[i]) * fm.in, s = 0.5f * (l[i] - r[i]) * fm.in * width;
        float xl = m + s, xr = m - s, g = 1;
        const float pk = std::max (std::abs (xl), std::abs (xr));
        env += (pk - env) * (pk > env ? atk : rel);
        if (compOn > 1e-4f)
        {
            const float db = 20.f * std::log10 (env + 1e-6f), over = db - thr, knee = 6.f;
            const float red = over <= -knee ? 0.f : over < knee ? slope * (over + knee) * (over + knee) / (4.f * knee) : slope * over;
            g = lerp (1.f, dbToGain (-red) * makeup, compOn);
            minG = std::min (minG, dbToGain (-red));
        }
        xl *= g * fm.out; xr *= g * fm.out;
        l[i] = lerp (l[i], lerp (l[i], xl, fm.mix), fm.gate); r[i] = lerp (r[i], lerp (r[i], xr, fm.mix), fm.gate);
        // Peak limiter: instantaneous attack, smooth release - output never exceeds the ceiling.
        const float q = std::max (std::abs (l[i]), std::abs (r[i])), need = q > ceil ? ceil / q : 1.f;
        limG = need < limG ? need : limG + (need - limG) * lrel;
        const float lg = lerp (1.f, std::min (limG, need), limOn * fm.gate);
        l[i] *= lg; r[i] *= lg;
    }
    gainReduction = 20.f * std::log10 (std::max (minG * limG, 1e-3f));
}
}
