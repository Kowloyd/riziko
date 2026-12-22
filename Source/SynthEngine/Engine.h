#pragma once
#include "../Arpeggiator/Arpeggiator.h"
#include "../Effects/Effects.h"
#include "../Sequencer/StepSequencer.h"
#include "../VoiceManager/VoiceManager.h"
#include <atomic>

namespace mpx
{
// Complete instrument. No JUCE, no allocation or locking after prepare().
class Engine
{
public:
    Engine();
    void prepare (double sampleRate, int maxBlock);
    void reset();                                    // panic + clears tails
    // Adds nothing, overwrites outL/outR. Events must be sorted by offset.
    void process (const ParamBlock& target, const MidiEvent* events, int numEvents, const Transport& host, float* outL, float* outR, int n);

    const FixedList<MidiEvent, 512>& midiOut() const { return generated; }
    int latencySamples() const { return os == 2 ? HalfBand::kLatencyHi / 2 + 1 : 0; }
    int oversampling() const { return os; }

    struct Display                                  // written by audio, read by GUI
    {
        std::atomic<int> vcoMask { 0 }, voices { 0 }, arpStep { -1 }, seqStep { -1 };
        std::atomic<float> levelL { 0 }, levelR { 0 }, gr { 0 }, lfo { 0 };
        std::array<std::atomic<int>, 5> heldNotes {};   // [0] count, [1..4] lowest held notes (chord learn)
        std::atomic<float> bpm { 120 };
    } display;

    const VoiceManager& manager() const { return vm; }
    const Voice& voice (int i) const { return voices[(size_t) i]; }
    bool anyActive() const { for (auto& v : voices) if (v.active()) return true; return false; }

private:
    void handleMidi (const MidiEvent& e, int offset);
    void keyOn (int note, float vel, int ch);
    void keyOff (int note, int ch);
    void updatePolicy (int offset);
    void dispatch (const GenList& l, bool toMidi, int offset);
    void setTransport (const Transport& host, int n);
    void renderSegment (float* l, float* r, int n);
    void smoothParams (int n);
    bool latched() const { return p[P::arpLatch] > 0.5f || p[P::hold] > 0.5f || sustain; }

    std::array<Voice, kNumVoices> voices;
    VoiceManager vm { voices };
    Arpeggiator arp; StepSequencer seq; EffectsEngine fx;
    LfoUnit globalLfo; SharedContext ctx;
    ParamBlock p {}, tgt {}; std::vector<int> smoothIdx; bool snapNext = true;
    double fs = 48000; int os = 2, seg = 16; int serial = -1;
    std::array<HalfBand, 2> dec; std::array<DcBlocker, 2> dc;
    std::array<float, 2 * Voice::kMaxSeg> bl {}, br {};
    bool sustain = false; std::array<bool, 16> chSustain {};
    bool useArp = false, useSeqNotes = false, useSeq = false, wasLatched = false, preferSeqMod = false;
    Transport tr; double beat = 0; float arpPitchLatch = 0; float vol = 0;
    // incoming MIDI clock
    double mcSamplesSince = 0, mcInterval = 0, mcBeats = 0; int64_t mcTicks = -1; bool mcRunning = false, mcSeen = false;
    int octave = 0, transposeSt = 0; std::array<int8_t, 128 * 16> playedAs {}; std::array<uint8_t, 128 * 16> playCount {};   // note-offs always match their note-on
    FixedList<MidiEvent, 512> generated; FxMods fxm;
    float pkL = 0, pkR = 0;
};
}
