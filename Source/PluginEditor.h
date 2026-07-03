/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Parameters.h"
#include "RotaryCnob.h"

#include "LookAndFeel.h"

//==============================================================================
/**
*/
class New_reverb_springAudioProcessorEditor  : public juce::AudioProcessorEditor 
{
public:
    New_reverb_springAudioProcessorEditor (New_reverb_springAudioProcessor&);
    ~New_reverb_springAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    New_reverb_springAudioProcessor& audioProcessor;

    RotaryCnob mixCnob{ "Mix", audioProcessor.apvts, mixParamID };
    RotaryCnob delayCnob{ "Delay", audioProcessor.apvts, delayTimeParamID };
    RotaryCnob feedCnob{ "Feedback", audioProcessor.apvts, feedbackParamID };
    RotaryCnob freqCnob{ "Frequency", audioProcessor.apvts, freqCustomParamID };

    RotaryCnob springCnob{ "Spring", audioProcessor.apvts, springTypeParamID };

    

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (New_reverb_springAudioProcessorEditor)
};
