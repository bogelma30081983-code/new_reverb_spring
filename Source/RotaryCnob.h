/*
  ==============================================================================

    RotaryCnob.h
    Created: 7 Apr 2025 2:28:02pm
    Author:  bogel

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class RotaryCnob  : public juce::Component
{
public:
    RotaryCnob(const juce::String& text, juce::AudioProcessorValueTreeState& apvts,
        const juce::ParameterID& parameterID);
    ~RotaryCnob() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    juce::Slider slider;
    juce::Label label;
    juce::AudioProcessorValueTreeState::SliderAttachment attachment;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RotaryCnob)
};
