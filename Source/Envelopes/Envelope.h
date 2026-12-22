#pragma once
#include "../Parameters/ParamLayout.h"
#include "../Utilities/DspMath.h"

namespace mpx
{
// RC-shaped ADSR with loop / one-shot. Evaluated per control segment, exact for
// any segment length (exponential solution), so timing is sample-rate independent.
class Envelope
{
public:
    enum class Stage { Idle, Kill, Attack, Decay, Release };
    struct Times { float a, d, s, r; int loop; };

    void gateOn (int retrig, bool legato)
    {
        gate = true;
        if (retrig == 1 && legato && stage != Stage::Idle && stage != Stage::Release) return;
        stage = (retrig == 2 && level > 0.001f) ? Stage::Kill : Stage::Attack;
    }
    void gateOff() { gate = false; }
    void reset() { stage = Stage::Idle; level = 0; gate = false; }
    bool active() const { return stage != Stage::Idle; }
    float value() const { return level; }

    float advance (float dt, const Times& t)
    {
        for (int guard = 0; guard < 4 && dt > 0; ++guard)
        {
            if (! gate && t.loop != 1 && (stage == Stage::Attack || stage == Stage::Decay)) stage = Stage::Release;
            switch (stage)
            {
                case Stage::Idle: level = 0; return 0;
                case Stage::Kill:
                {
                    const float need = level * 0.002f;
                    if (need > dt) { level -= dt / 0.002f; return level; }
                    dt -= need; level = 0; stage = Stage::Attack; break;
                }
                case Stage::Attack:
                {
                    const float tau = t.a / 1.7917595f;                       // charges towards 1.2, stops at 1
                    const float need = tau * std::log ((kTop - level) / (kTop - 1.f));
                    if (need > dt) { level = kTop + (level - kTop) * std::exp (-dt / tau); return level; }
                    dt -= std::max (need, 0.f); level = 1; stage = Stage::Decay; break;
                }
                case Stage::Decay:
                {
                    const float tau = t.d / 4.6f, target = t.loop == 1 ? 0.f : t.s;
                    level = target + (level - target) * std::exp (-dt / tau);
                    if (t.loop == 2 && std::abs (level - target) < 0.01f) { stage = Stage::Attack; level = std::min (level, 0.999f); return level; }
                    if (t.loop == 1 && level < 0.0005f) { stage = Stage::Idle; level = 0; }
                    return level;
                }
                case Stage::Release:
                {
                    level *= std::exp (-dt * 4.6f / t.r);
                    if (level < 0.0005f) { level = 0; stage = Stage::Idle; }
                    return level;
                }
            }
        }
        return level;
    }
private:
    static constexpr float kTop = 1.2f;
    Stage stage = Stage::Idle;
    float level = 0;
    bool gate = false;
};
}
