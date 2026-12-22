#include "PluginProcessor.h"
#include "../GUI/PluginEditor.h"

using namespace mpx;

MonoPolyXProcessor::MonoPolyXProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "MPX", createLayout()), presets (state)
{
    for (size_t i = 0; i < raw.size(); ++i) { raw[i] = state.getRawParameterValue (paramTable()[i].id); jassert (raw[i] != nullptr); }
    for (auto& m : ccMap) m = -1;
    for (auto& v : ccValue) v = 0;
    for (auto& d : ccDirty) d = false;
    startTimerHz (50);
}
void MonoPolyXProcessor::prepareToPlay (double sr, int bs)
{
    engine.prepare (sr, bs); setLatencySamples (engine.latencySamples());
}
void MonoPolyXProcessor::processBlock (juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const auto t0 = juce::Time::getHighResolutionTicks();
    const int n = audio.getNumSamples();
    if (n == 0 || audio.getNumChannels() < 2) return;
    if (resetRequest.exchange (false)) engine.reset();
    if (const int b = bendUi.exchange (-1); b >= 0) midi.addEvent (juce::MidiMessage::pitchWheel (1, b), 0);
    if (const int m = modUi.exchange (-1); m >= 0) midi.addEvent (juce::MidiMessage::controllerEvent (1, 1, m), 0);
    keyboard.processNextMidiBuffer (midi, 0, n, true);

    for (size_t i = 0; i < raw.size(); ++i) block[i] = raw[i]->load (std::memory_order_relaxed);
    events.clear();
    for (const auto m : midi)
    {
        const auto* d = m.data; if (m.numBytes < 1 || m.numBytes > 3) continue;
        const MidiEvent e { m.samplePosition, d[0], m.numBytes > 1 ? d[1] : (juce::uint8) 0, m.numBytes > 2 ? d[2] : (juce::uint8) 0 };
        if ((e.status & 0xF0) == 0xB0 && e.d1 < 120)
        {
            if (const int t = learnTarget.exchange (-1); t >= 0) { for (auto& x : ccMap) if (x == t) x = -1; ccMap[e.d1] = t; }
            if (ccMap[e.d1] >= 0) { ccValue[e.d1] = (float) e.d2 / 127.f; ccDirty[e.d1] = true; }
        }
        events.push (e);
    }
    // Learned controllers act in this very block; the message thread informs the host afterwards.
    for (size_t c = 0; c < 128; ++c)
        if (ccDirty[c]) if (const int t = ccMap[c]; t >= 0) block[(size_t) t] = paramTable()[(size_t) t].fromNorm (ccValue[c]);

    Transport tr;
    if (auto* ph = getPlayHead())
        if (const auto pos = ph->getPosition())
        {
            tr.bpm = pos->getBpm().orFallback (120.0); tr.playing = pos->getIsPlaying() && pos->getPpqPosition().hasValue(); tr.ppq = pos->getPpqPosition().orFallback (0.0);
        }
    engine.process (block, events.v.data(), events.n, tr, audio.getWritePointer (0), audio.getWritePointer (1), n);
    midi.clear();
    for (const auto& e : engine.midiOut()) midi.addEvent (juce::MidiMessage (e.status, e.d1, e.d2), e.offset);
    for (int c = 2; c < audio.getNumChannels(); ++c) audio.clear (c, 0, n);
    const double used = juce::Time::highResolutionTicksToSeconds (juce::Time::getHighResolutionTicks() - t0) / (n / getSampleRate());
    cpu = cpu + 0.05f * ((float) used - cpu);
}
void MonoPolyXProcessor::timerCallback()
{
    for (size_t c = 0; c < 128; ++c)
        if (ccDirty[c].exchange (false)) if (const int t = ccMap[c]; t >= 0) if (auto* p = state.getParameter (paramTable()[(size_t) t].id)) p->setValueNotifyingHost (p->convertTo0to1 (paramTable()[(size_t) t].fromNorm (ccValue[c])));
}
void MonoPolyXProcessor::getStateInformation (juce::MemoryBlock& out)
{
    auto v = presets.getState(); auto* o = v.getDynamicObject();
    juce::Array<juce::var> cc; for (auto& m : ccMap) cc.add (m >= 0 ? juce::String (paramTable()[(size_t) m.load()].id) : juce::String());
    o->setProperty ("midiMap", cc); o->setProperty ("width", editorSize.x); o->setProperty ("height", editorSize.y);
    juce::MemoryOutputStream s (out, false); s.writeText (juce::JSON::toString (v, true), false, false, nullptr);
}
void MonoPolyXProcessor::setStateInformation (const void* data, int size)
{
    const auto v = juce::JSON::parse (juce::String::fromUTF8 ((const char*) data, size));
    if (! v.isObject()) return;
    if (auto* a = v.getProperty ("midiMap", {}).getArray()) for (int i = 0; i < juce::jmin (128, a->size()); ++i) ccMap[(size_t) i] = paramIndex ((*a)[i].toString().toStdString());
    editorSize = { juce::jlimit (600, 1800, (int) v.getProperty ("width", 1200)), juce::jlimit (400, 1200, (int) v.getProperty ("height", 800)) };
    presets.setState (v);
}
juce::AudioProcessorEditor* MonoPolyXProcessor::createEditor() { return new MonoPolyXEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new MonoPolyXProcessor(); }
