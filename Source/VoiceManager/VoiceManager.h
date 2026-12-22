#pragma once
#include "../MIDI/MidiTypes.h"
#include "../SynthEngine/Voice.h"

namespace mpx
{
// Maps notes to voices. Two philosophies:
//  CLASSIC  - one shared filter/VCA voice; the four VCOs themselves are assigned
//             to keys exactly as in the owner's manual charts (Poly, Unison/Share,
//             Unison, Chord Memory).
//  EXPANDED - eight complete voices (Poly 8, Unison, Duo, Chord, Stack).
class VoiceManager
{
public:
    explicit VoiceManager (std::array<Voice, kNumVoices>& v) : voices (v) {}
    void reset();
    void noteOn (const NoteOn& n, const float* p);
    void noteOff (int note, int channel, const float* p);
    void setSustain (bool on, const float* p);
    void sync (const float* p);                 // reacts to mode / hold changes
    void allNotesOff (bool hard);
    static VMode effectiveMode (const float* p);
    static bool isClassic (VMode m) { return m == VMode::ClassicMono || m == VMode::ClassicPoly || m == VMode::UnisonShare; }
    int ledMask() const;                        // VCO-assign LEDs
    int lastNote() const { return keys.keys.empty() ? -1 : keys.keys[keys.keys.n - 1].note; }
    const KeyState& state() const { return keys; }

private:
    using Key = KeyState::Key;
    bool usesOneVoice (VMode m, const float* p) const { return isClassic (m) || (m == VMode::Chord && p[P::voiceEngine] < 0.5f); }
    void releaseKey (int index, const float* p);
    void classicOn (const NoteOn&, VMode, const float*);
    void classicRefresh (VMode, const float*, bool gateRise, const NoteOn* n);
    void monoRefresh (VMode, const float*, const NoteOn* n);
    void duoRefresh (const float*, const NoteOn* n);
    void polyOn (const NoteOn&, int layers, const float*);
    const Key* pick (Prio, int lo, int hi) const;
    int allocate (const float*, int count, int* out);
    Voice& start (int v, const Voice::Start& s, int tag, const float* p);

    std::array<Voice, kNumVoices>& voices;
    KeyState keys;
    std::array<int, kNumOsc> oscKey { -1, -1, -1, -1 };   // classic poly: note owned by each VCO
    std::array<uint32_t, kNumOsc> oscAge {};
    int rotate = 0, chordBank = 0, lastMonoNote = -1; std::array<int, 2> lastDuo { -1, -1 };
    VMode lastMode = VMode::Poly8; bool lastHold = false, lastOne = false;
    uint32_t clock = 0;
};
}
