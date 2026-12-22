#include "PluginParameters.h"

namespace mpx
{
juce::String valueToText (const ParamDef& d, float v)
{
    if (! d.choices.empty()) return d.choices[(size_t) juce::jlimit (0, (int) d.choices.size() - 1, juce::roundToInt (v))];
    if (d.isBool) return v > 0.5f ? "On" : "Off";
    if (d.unit == "%")  return juce::String (juce::roundToInt (v * 100.f)) + " %";
    if (d.unit == "Hz") return v >= 1000.f ? juce::String (v / 1000.f, 2) + " kHz" : juce::String (v, v < 20.f ? 2 : 0) + " Hz";
    if (d.unit == "s")  return v < 1.f ? juce::String (v * 1000.f, v < 0.01f ? 1 : 0) + " ms" : juce::String (v, 2) + " s";
    if (d.unit == "note") return juce::MidiMessage::getMidiNoteName (juce::roundToInt (v), true, true, 4);
    if (d.isInt) return juce::String (juce::roundToInt (v)) + (d.unit.empty() ? "" : " " + d.unit);
    return juce::String (v, 1) + (d.unit.empty() ? "" : " " + d.unit);
}
float textToValue (const ParamDef& d, const juce::String& text)
{
    const auto t = text.trim();
    for (size_t i = 0; i < d.choices.size(); ++i) if (t.equalsIgnoreCase (juce::String (d.choices[i]))) return (float) i;
    if (d.isBool) return t.equalsIgnoreCase ("on") || t.getFloatValue() > 0.5f ? 1.f : 0.f;
    float v = t.getFloatValue();
    if (d.unit == "%") v /= 100.f;
    if (d.unit == "Hz" && t.containsIgnoreCase ("k")) v *= 1000.f;
    if (d.unit == "s" && t.containsIgnoreCase ("ms")) v /= 1000.f;
    if (d.unit == "note" && ! t.containsOnly ("0123456789.")) for (int n = 0; n < 128; ++n) if (t.equalsIgnoreCase (juce::MidiMessage::getMidiNoteName (n, true, true, 4))) return (float) n;
    return d.clamp (v);
}
juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& d : paramTable())
    {
        const juce::ParameterID id (d.id, 1);
        const auto* dp = &d;                                   // the table is static, pointers stay valid
        if (d.isBool) layout.add (std::make_unique<juce::AudioParameterBool> (id, d.name, d.def > 0.5f));
        else if (! d.choices.empty())
        {
            juce::StringArray c; for (auto& s : d.choices) c.add (s);
            layout.add (std::make_unique<juce::AudioParameterChoice> (id, d.name, c, (int) d.def));
        }
        else if (d.isInt)
            layout.add (std::make_unique<juce::AudioParameterInt> (id, d.name, (int) d.min, (int) d.max, (int) d.def,
                        juce::AudioParameterIntAttributes().withStringFromValueFunction ([dp] (int v, int) { return valueToText (*dp, (float) v); })
                                                           .withValueFromStringFunction ([dp] (const juce::String& s) { return (int) textToValue (*dp, s); })));
        else
        {
            juce::NormalisableRange<float> r (d.min, d.max, [dp] (float, float, float n) { return dp->fromNorm (n); }, [dp] (float, float, float v) { return dp->toNorm (v); });
            layout.add (std::make_unique<juce::AudioParameterFloat> (id, d.name, r, d.def,
                        juce::AudioParameterFloatAttributes().withStringFromValueFunction ([dp] (float v, int) { return valueToText (*dp, v); })
                                                             .withValueFromStringFunction ([dp] (const juce::String& s) { return textToValue (*dp, s); })));
        }
    }
    return layout;
}
}
