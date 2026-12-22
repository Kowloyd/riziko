#pragma once
#include "../AnalogCharacter/AnalogCharacter.h"
#include "../Envelopes/Envelope.h"
#include "../Filters/ClassicLadder.h"
#include "../Filters/ExtendedFilter.h"
#include "../LFO/Lfo.h"
#include "../Mixer/OscMixer.h"
#include "../Modulation/ModMatrix.h"
#include "../MotionModulation/Motion.h"
#include "../OscillatorMatrix/OscillatorMatrix.h"

namespace mpx
{
// Values shared by all voices during one control segment.
struct SharedContext
{
    const float* p = nullptr;            // smoothed parameter block
    float bpm = 120; double beatPos = 0;
    float bendSemis = 0, bendRaw = 0, modWheel = 0, expression = 1, aftertouch = 0, cc = 0, seqMod = 0, globalLfo = 0;
    std::array<float, 16> chBend {}, chPressure {}, chSlide {};   // MPE member channels
    std::array<float, 128> polyAT {};
    int maxSeg = 16;
};

// One complete signal path: 4 VCOs -> matrix -> mixer -> filters A/B -> VCA.
// Every VCO owns its pitch and gate, so a single Voice can also behave like the
// original four-VCO / one-filter paraphonic instrument.
class Voice
{
public:
    static constexpr int kMaxSeg = 128;
    void prepare (float baseRate, int oversample, int index);
    void reseed (int serial);
    void reset();

    struct Start
    {
        float vel = 0.8f; int channel = 0; int oscMask = 15; float pan = 0; float detuneCents = 0; float gain = 1;
        bool legato = false; bool retrigger = true; bool slide = false;
        std::array<float, kNumOsc> notes {};      // target key per VCO
    };
    void start (const Start& s, const float* p);
    void setOsc (int osc, float note, bool gateOn, bool snap = false);  // classic modes: single VCO
    void setOscMask (int mask) { for (int i = 0; i < kNumOsc; ++i) gate[(size_t) i] = (mask >> i & 1) != 0; }
    void release();
    void forceSlide (bool s) { slideNow = s; }

    bool active() const { return amp.active(); }
    bool gated() const { return isGated; }
    float loudness() const { return amp.value(); }
    float keyNote() const { return key; }
    float oscNote (int i) const { return target[(size_t) i]; }
    bool oscGate (int i) const { return gate[(size_t) i]; }
    const ModDests& dests() const { return md; }

    // Adds n base-rate samples (n * oversample output samples) into l / r.
    void render (float* l, float* r, int n, const SharedContext& c);

    uint32_t stamp = 0;  int tag = -1;            // owned by the VoiceManager

private:
    struct Ctl { std::array<float, kNumOsc> inc {}, pw {}; std::array<OscMixer::Sends, kNumOsc> s {}; float amp = 0, noise = 0, wA = 1, wB = 0, oL = 1, oR = 1; };
    float fs = 96000, baseFs = 48000; int os = 2, idx = 0;
    std::array<VcoOscillator, kNumOsc> osc;
    std::array<float, kNumOsc> target {}, glide {};
    std::array<bool, kNumOsc> gate {};
    OscillatorMatrix matrix;
    std::array<ClassicLadder, 2> fa; std::array<ExtendedFilter, 2> fb;
    ClassicLadder::Coefs ca; ExtendedFilter::Coefs cb;
    float gA = 0.1f, gB = 0.1f;
    Envelope amp, env2, env3, env4;
    std::array<LfoUnit, 3> lfo;
    ModMatrix mm; Motion motion; AnalogCharacter ch; AnalogCharacter::VoiceState cs;
    ModSources ms {}; ModDests md {};
    Ctl cur;
    Rng rng, noiseRng;
    float velocity = 0.8f, noteRnd = 0, pan = 0, detune = 0, gain = 1, key = 60;
    int channel = 0; bool isGated = false, slideNow = false, legatoNow = false, fresh = true, bRunning = false, wasStereo = false;
};
}
