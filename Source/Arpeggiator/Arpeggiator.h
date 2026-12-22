#pragma once
#include "StepClock.h"

namespace mpx
{
class Arpeggiator
{
public:
    StepClock clock;
    int step = -1;                         // for the display
    void reset() { held.clear(); down = 0; sounding.clear(); clock.restart(); index = 0; step = -1; rng.seed (4711); }
    bool running() const { return ! held.empty(); }
    int heldCount() const { return held.n; }

    void keyOn (const NoteOn& n, bool latch, bool locked)
    {
        if (down == 0 && latch) held.clear();         // first new key starts a new latched pattern
        if (held.empty()) { index = 0; if (! locked) { clock.restart(); } }
        ++down;
        for (auto& h : held) if (h.note == n.note) { h.vel = n.vel; return; }
        held.push (n);
    }
    void keyOff (int note, bool latch)
    {
        if (down > 0) --down;
        if (latch) return;
        for (int i = 0; i < held.n; ++i) if (held[i].note == note) { held.remove (i); break; }
    }
    void dropLatched() { if (down == 0) held.clear(); }
    void flush (GenList& out) { for (auto& s : sounding) out.push ({ false, s.n }); sounding.clear(); }

    // Samples until something has to happen (0 = now).
    int due (int cap) const
    {
        int d = cap;
        for (auto& s : sounding) d = std::min (d, clock.samplesTo (s.off, cap));
        if (running()) d = std::min (d, clock.samplesTo (clock.nextTime(), cap));
        return d;
    }
    void fire (const float* p, int transpose, GenList& out)
    {
        for (int i = sounding.n; --i >= 0;)
            if (clock.samplesTo (sounding[i].off, 1) == 0) { out.push ({ false, sounding[i].n }); sounding.remove (i); }
        if (! running() || clock.samplesTo (clock.nextTime(), 1) > 0) return;

        const int len = (int) p[P::arpLength];
        if (clock.sub == 0)
        {
            step = StepClock::patternIndex (clock.next, len, (Dir) (int) p[P::arpDirection], rng);
            stepOn = p[P::arpS (step, ArpS::on)] > 0.5f;
            clock.subs = stepOn ? (int) p[P::arpS (step, ArpS::ratchet)] : 1;
            chosen.clear();
            if (stepOn) choose (p, transpose);
        }
        const double off = clock.nextTime() + clock.subLength() * std::min (0.98f, p[P::arpGate]);
        const bool acc = p[P::arpS (step, ArpS::accent)] > 0.5f;
        for (auto c : chosen)
        {
            float v = p[P::arpVelocity] > 0.f ? p[P::arpVelocity] : c.vel;
            v = acc ? lerp (v, 1.f, p[P::arpAccent]) : v * (1.f - 0.5f * p[P::arpAccent]);
            c.vel = clampf (v, 0.01f, 1.f); c.fromArp = true;
            c.oscMask = p[P::arpOscSeq] > 0.5f ? (int) p[P::arpS (step, ArpS::oscMask)] : 15;
            for (int i = sounding.n; --i >= 0;) if (sounding[i].n.note == c.note) { out.push ({ false, sounding[i].n }); sounding.remove (i); }
            out.push ({ true, c }); sounding.push ({ c, off });
        }
        clock.stepDone();
    }
private:
    void choose (const float* p, int transpose)
    {
        FixedList<NoteOn, 64> pool;
        const int pr = (int) p[P::arpPriority], first = pr == 3 ? std::max (0, held.n - 4) : 0;
        for (int i = first; i < held.n; ++i) pool.push (held[i]);
        const auto pat = (ArpPat) (int) p[P::arpPattern];
        auto byNote = [] (const NoteOn& a, const NoteOn& b) { return a.note < b.note; };
        if (pat != ArpPat::Played || pr == 1 || pr == 2) std::sort (pool.begin(), pool.end(), byNote);
        if (pr == 1 && pool.n > 4) pool.n = 4;
        if (pr == 2) while (pool.n > 4) pool.remove (0);
        const int octs = (int) p[P::arpOctaves], n = pool.n, total = n * octs;
        auto get = [&] (int k) { NoteOn x = pool[k % n]; x.note = std::clamp (x.note + 12 * (k / n) + transpose, 0, 127); return x; };
        if (pat == ArpPat::Chord)
        {
            const int o = index % octs;
            for (int i = 0; i < std::min (n, 8); ++i) chosen.push (get (o * n + i));
        }
        else
        {
            int k = index % total;
            if (pat == ArpPat::Down) k = total - 1 - k;
            else if (pat == ArpPat::Random) k = (int) (rng.next() % (uint32_t) total);
            else if (pat == ArpPat::UpDown && total > 1) { const int per = 2 * total - 2, q = index % per; k = q < total ? q : per - q; }
            chosen.push (get (k));
        }
        ++index;
    }
    struct Sounding { NoteOn n; double off; };
    FixedList<NoteOn, 32> held; FixedList<Sounding, 32> sounding; FixedList<NoteOn, 8> chosen;
    int down = 0, index = 0; bool stepOn = true; Rng rng;
};
}
