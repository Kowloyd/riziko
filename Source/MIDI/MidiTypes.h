#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace mpx
{
using std::size_t;
struct MidiEvent { int offset = 0; uint8_t status = 0, d1 = 0, d2 = 0; };

template <typename T, int N> struct FixedList          // audio-thread safe, never allocates
{
    std::array<T, (size_t) N> v {}; int n = 0;
    bool push (const T& x) { if (n >= N) return false; v[(size_t) n++] = x; return true; }
    void remove (int i) { for (int k = i; k + 1 < n; ++k) v[(size_t) k] = v[(size_t) k + 1]; --n; }
    void clear() { n = 0; }
    bool empty() const { return n == 0; }
    T* begin() { return v.data(); } T* end() { return v.data() + n; }
    const T* begin() const { return v.data(); } const T* end() const { return v.data() + n; }
    T& operator[] (int i) { return v[(size_t) i]; } const T& operator[] (int i) const { return v[(size_t) i]; }
};

struct NoteOn { int note = 60; float vel = 0.8f; int channel = 0; int oscMask = 15; bool slide = false; bool fromArp = false; };

// Physical key state with sustain pedal, Hold and overlapping equal notes.
struct KeyState
{
    struct Key { int note, channel; float vel; bool down; };
    FixedList<Key, 64> keys;             // in the order they were played
    bool sustain = false;
    int downCount() const { int c = 0; for (auto& k : keys) c += k.down; return c; }
};
}
