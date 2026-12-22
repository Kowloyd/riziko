// MONO/POLY X - central parameter layout (no JUCE dependency).
// Every parameter lives in one flat float array; these helpers turn a
// module/slot/field triple into an index. String IDs live in ParamTable.cpp and
// must never change once released - only append.
#pragma once
#include <array>
#include <string>
#include <vector>

namespace mpx
{
constexpr int kNumOsc = 4, kNumVoices = 8, kNumEnv = 4, kNumLfo = 4;
constexpr int kNumModSlots = 16, kNumMatrixSlots = 4, kNumSteps = 16;
constexpr int kNumMotionLanes = 7, kNumMotionPoints = 8;

namespace Osc    { enum { on, wave, morph, octave, semi, tune, level, pan, mute, solo, route, pw, pwm, phaseReset, phase, drift, COUNT }; }
namespace OMat   { enum { src, dst, type, amount, COUNT }; }
namespace Env    { enum { attack, decay, sustain, release, amount, vel, retrig, loop, sync, COUNT }; }
namespace Lfo    { enum { wave, rate, depth, fade, delay, phase, retrig, sync, division, unipolar, COUNT }; }
namespace Mod    { enum { source, via, dest, amount, polarity, curve, smooth, COUNT }; }
namespace ArpS   { enum { on, accent, oscMask, ratchet, COUNT }; }
namespace SeqS   { enum { on, pitch, gate, vel, ratchet, prob, slide, mod, COUNT }; }

namespace P
{
enum : int
{
    // --- global / performance
    masterVolume = 0, masterTune, transpose, octaveShift, bendRange, velCurve,
    splitOn, splitNote, mpeOn, mpeRange, clockSource, clockBpm, ccNumber,
    // --- shared oscillator controls
    noiseLevel, pwmSource, detune,
    // --- one-touch effects (sync / cross-mod), as on the original panel
    fxOn, fxMode, fxDouble, xmodAmount, freqModAmount, freqModSource,
    // --- filter A
    fltACutoff, fltARes, fltAEnv, fltAKey, fltADrive, fltASat,
    // --- filter B
    fltBMode, fltBMorph, fltBCutoff, fltBRes, fltBEnv, fltBKey, fltBDrive, fltBSat,
    fltRouting, fltBlend,
    // --- voice allocation
    voiceEngine, voiceMode, priority, trigMode, autoDamp, hold, glideTime, glideMode,
    stealMode, uniVoices, uniDetune, uniSpread, stereoDist, stackSize,
    chordSize, chord2, chord3, chord4,
    // --- analog character
    chProfile, chAmount, chDrift, chSpread, chTolerance, chFilterAge, chNoise, chVoiceVar, chInstability, chSeed,
    // --- motion modulation (global)
    moOn, moLength, moSync, moDivision, moLoop, moShape,
    // --- arpeggiator
    arpOn, arpLatch, arpPattern, arpOctaves, arpRate, arpSync, arpDivision, arpGate, arpSwing, arpAccent,
    arpVelocity, arpLength, arpDirection, arpPriority, arpOscSeq, arpMidiOut,
    // --- sequencer
    seqOn, seqPolicy, seqLength, seqDirection, seqRate, seqSync, seqDivision, seqSwing, seqRandom, seqVariation, seqMidiOut,
    // --- effects
    fxOrder,
    choOn, choMode, choRate, choDepth, choMix, choIn, choOut,
    drvOn, drvMode, drvAmount, drvTone, drvMix, drvIn, drvOut,
    dlyOn, dlyMode, dlyTime, dlySync, dlyDivision, dlyFeedback, dlyTone, dlyMix, dlyIn, dlyOut,
    revOn, revMode, revSize, revDamp, revPre, revMix, revIn, revOut,
    mstOn, mstWidth, mstCompOn, mstCompThresh, mstCompRatio, mstLimitOn, mstCeiling, mstMix, mstIn, mstOut,
    kScalarCount
};
constexpr int kOsc     = kScalarCount;
constexpr int kOMat    = kOsc  + kNumOsc * mpx::Osc::COUNT;
constexpr int kEnv     = kOMat + kNumMatrixSlots * OMat::COUNT;
constexpr int kLfo     = kEnv  + kNumEnv * Env::COUNT;
constexpr int kLfoUser = kLfo  + kNumLfo * Lfo::COUNT;
constexpr int kMod     = kLfoUser + kNumSteps;
constexpr int kMoAmt   = kMod  + kNumModSlots * Mod::COUNT;
constexpr int kMoPt    = kMoAmt + kNumMotionLanes;
constexpr int kArpS    = kMoPt + kNumMotionLanes * kNumMotionPoints;
constexpr int kSeqS    = kArpS + kNumSteps * ArpS::COUNT;
constexpr int kCount   = kSeqS + kNumSteps * SeqS::COUNT;

constexpr int osc (int i, int f)      { return kOsc  + i * mpx::Osc::COUNT + f; }
constexpr int omat (int i, int f)     { return kOMat + i * OMat::COUNT + f; }
constexpr int env (int i, int f)      { return kEnv  + i * Env::COUNT + f; }
constexpr int lfo (int i, int f)      { return kLfo  + i * Lfo::COUNT + f; }
constexpr int lfoUser (int i)         { return kLfoUser + i; }
constexpr int mod (int i, int f)      { return kMod  + i * Mod::COUNT + f; }
constexpr int moAmt (int lane)        { return kMoAmt + lane; }
constexpr int moPt (int lane, int pt) { return kMoPt + lane * kNumMotionPoints + pt; }
constexpr int arpS (int s, int f)     { return kArpS + s * ArpS::COUNT + f; }
constexpr int seqS (int s, int f)     { return kSeqS + s * SeqS::COUNT + f; }
}

// ---- choice enumerations (order is part of the preset format: append only)
enum class Wave { Saw, Square, Triangle, Pulse, Morph };
enum class Route { AB, A, B };
enum class FxMode { Sync, SyncXmod, Xmod };
enum class MatType { Off, Sync, Ring, Xmod, FM };
enum class FltBMode { LP12, LP24, HP12, HP24, BP12, BP24, Notch, SVF };
enum class FltRouting { Serial, Parallel, Split };
enum class VMode { ClassicMono, ClassicPoly, UnisonShare, Poly8, Unison, Duo, Chord, Stack };
enum class Prio { Last, First, Low, High };
enum class Steal { Oldest, Quietest, Lowest, Highest };
enum class ArpPat { Up, Down, UpDown, Random, Played, Chord };
enum class Dir { Forward, Reverse, PingPong, Random };
enum class SeqPolicy { TransposeArp, ArpWins, SeqWins };
enum class LfoWave { Sine, Triangle, Square, SawUp, SawDown, Random, SampleHold, SmoothRandom, User };

enum class MSrc { None, Lfo1, Lfo2, Lfo3, GlobalLfo, Env1, Env2, Env3, Env4, Velocity, Aftertouch, PolyAT, Slide,
                  ModWheel, PitchBend, Expression, KeyPos, Random, NoteRandom, MidiCC, SeqMod, COUNT };
enum class MDst { None, Pitch, Osc1Pitch, Osc2Pitch, Osc3Pitch, Osc4Pitch, SlavePitch, Fine,
                  OscLevel, Osc1Level, Osc2Level, Osc3Level, Osc4Level, PulseWidth, XmodAmt, FmAmt, RingAmt, SyncAmt,
                  CutoffA, CutoffB, CutoffAB, ResA, ResB, Drive, Blend, Pan, Width, Amp, NoiseLevel, Lfo1Rate, Lfo2Rate,
                  ChorusMix, DriveAmt, DelayMix, DelayFb, ReverbMix, COUNT };
enum class MoLane { Pitch, PWM, OscLevel, Cutoff, Resonance, Xmod, Stereo };

enum class Skew { Lin, Log, Pow3 };   // Pow3: fine resolution near min (times)

struct ParamDef
{
    std::string id, name, unit;
    float min = 0, max = 1, def = 0;
    Skew skew = Skew::Lin;
    bool isInt = false, isBool = false;
    std::vector<std::string> choices;

    float toNorm (float v) const;
    float fromNorm (float n) const;
    float clamp (float v) const;
};

const std::vector<ParamDef>& paramTable();     // size == P::kCount, index == P::...
int paramIndex (const std::string& id);        // -1 if unknown

using ParamBlock = std::array<float, (size_t) P::kCount>;
ParamBlock defaultParams();

const std::vector<std::string>& divisionNames();
float divisionBeats (int index);               // quarter notes per step
}
