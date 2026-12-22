#pragma once
#include "../Arpeggiator/StepClock.h"

namespace mpx
{
// Independent 16-step sequencer. Plays relative to the most recent held key.
class StepSequencer
{
public:
    StepClock clock;
    int step = -1; float modOut = 0; int transposeOut = 0;
    void reset() { held.clear(); active = false; clock.restart(); step = -1; modOut = 0; transposeOut = 0; rng.seed (1234); slidePending = false; }
    bool running() const { return ! held.empty(); }

    void keyOn (const NoteOn& n, bool locked) { if (held.empty() && ! locked) clock.restart(); held.push (n); }
    void keyOff (int note) { for (int i = 0; i < held.n; ++i) if (held[i].note == note) { held.remove (i); break; } if (held.empty()) { modOut = 0; transposeOut = 0; } }
    void flush (GenList& out) { if (active) out.push ({ false, cur }); active = false; slidePending = false; }

    int due (int cap) const
    {
        int d = cap;
        if (active) d = std::min (d, clock.samplesTo (off, cap));
        if (running()) d = std::min (d, clock.samplesTo (clock.nextTime(), cap));
        return d;
    }
    void fire (const float* p, bool emit, GenList& out)
    {
        const bool stepNow = running() && clock.samplesTo (clock.nextTime(), 1) == 0;
        if (active && ! (stepNow && slidePending) && clock.samplesTo (off, 1) == 0) { out.push ({ false, cur }); active = false; }
        if (! stepNow) return;
        const int len = (int) p[P::seqLength];
        if (clock.sub == 0)
        {
            step = StepClock::patternIndex (clock.next, len, (Dir) (int) p[P::seqDirection], rng);
            const float* s = p + P::seqS (step, 0);
            stepOn = s[SeqS::on] > 0.5f && rng.uni() < s[SeqS::prob] + 1e-6f;
            clock.subs = stepOn ? (int) s[SeqS::ratchet] : 1;
            pitch = (int) s[SeqS::pitch]; vel = s[SeqS::vel];
            if (rng.uni() < p[P::seqVariation] * 0.5f)             // variation: borrow a neighbour's pitch or jump an octave
                pitch = (rng.next() & 1) ? (int) p[P::seqS ((step + 1) % len, SeqS::pitch)] : std::clamp (pitch + ((rng.next() & 1) ? 12 : -12), -24, 24);
            if (p[P::seqRandom] > 0.f)
            {
                static constexpr int scale[] = { -12, -5, 0, 3, 5, 7, 10, 12 };
                if (rng.uni() < p[P::seqRandom]) pitch = scale[rng.next() & 7];
                vel = clampf (vel + rng.bi() * 0.4f * p[P::seqRandom], 0.05f, 1.f);
            }
            if (stepOn) transposeOut = pitch;
            modOut = s[SeqS::mod];
        }
        if (stepOn && emit)
        {
            const float* s = p + P::seqS (step, 0);
            const auto& root = held[held.n - 1];
            NoteOn n = root; n.note = std::clamp (root.note + pitch, 0, 127); n.vel = clampf (vel * (0.4f + 0.6f * root.vel), 0.01f, 1.f);
            n.slide = active && slidePending; n.fromArp = ! n.slide;
            const NoteOn prev = cur; const bool wasActive = active;
            const double end = clock.nextTime() + clock.subLength() * std::min (0.98f, s[SeqS::gate]);
            if (wasActive && prev.note == n.note) { out.push ({ false, prev }); out.push ({ true, n }); }
            else { out.push ({ true, n }); if (wasActive) out.push ({ false, prev }); }      // overlap gives a true legato slide
            const bool last = clock.sub + 1 >= clock.subs;
            slidePending = s[SeqS::slide] > 0.5f && last;
            cur = n; active = true; off = slidePending ? clock.nextTime() + clock.subLength() * 1.02 : end;
        }
        else if (active && slidePending) { out.push ({ false, cur }); active = false; slidePending = false; }
        clock.stepDone();
    }
private:
    FixedList<NoteOn, 32> held;
    NoteOn cur; double off = 0; bool active = false, slidePending = false, stepOn = true; int pitch = 0; float vel = 0.8f; Rng rng;
};
}
