#pragma once
#include "../MIDI/MidiTypes.h"
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
struct Transport { double bpm = 120, ppq = 0; bool playing = false; bool locked = false; };

struct GenEvent { bool on = false; NoteOn n; };
using GenList = FixedList<GenEvent, 64>;

// Sample-accurate step timeline in units of steps, with swing and ratchets.
// Free running it restarts on the first key; locked it follows the host position.
class StepClock
{
public:
    double pos = 0, inc = 0; int64_t next = 0; int sub = 0, subs = 1; double swing = 0;

    void restart() { pos = 0; next = 0; sub = 0; subs = 1; }
    double startOf (int64_t i) const { return (double) i + ((i & 1) ? swing * 0.5 : 0.0); }
    double subLength() const { return (startOf (next + 1) - startOf (next)) / subs; }
    double nextTime() const { return startOf (next) + sub * subLength(); }
    void setRate (double stepsPerSample, double sw) { inc = stepsPerSample; if (sub == 0) swing = sw; }

    // Returns true when the position jumped (start, loop, locate).
    bool lock (double hostPos)
    {
        const bool jump = std::abs (hostPos - pos) > 0.02;
        pos = hostPos;
        if (jump) { next = (int64_t) std::floor (pos) - 1; while (startOf (next) < pos - 1e-4) ++next; sub = 0; subs = 1; }
        return jump;
    }
    int samplesTo (double t, int cap) const
    {
        const double s = std::ceil ((t - pos) / inc - 1e-6);
        return s <= 0 ? 0 : (s > cap ? cap : (int) s);
    }
    void stepDone() { if (++sub >= subs) { sub = 0; subs = 1; ++next; } }

    static int patternIndex (int64_t i, int len, Dir d, Rng& r)
    {
        const int n = (int) (((i % len) + len) % len);
        switch (d)
        {
            case Dir::Reverse:  return len - 1 - n;
            case Dir::PingPong: { if (len < 2) return 0; const int per = 2 * len - 2; const int q = (int) (((i % per) + per) % per); return q < len ? q : per - q; }
            case Dir::Random:   return (int) (r.next() % (uint32_t) len);
            default:            return n;
        }
    }
};
}
