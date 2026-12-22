#pragma once
#include "ParamLayout.h"
#include <juce_audio_processors/juce_audio_processors.h>

namespace mpx
{
// Bridges the JUCE-free table to AudioProcessorValueTreeState.
juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
juce::String valueToText (const ParamDef& d, float v);
float textToValue (const ParamDef& d, const juce::String& t);
}
