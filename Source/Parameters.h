/*
  ==============================================================================

    Parameters.h
    Created: 5 Apr 2025 2:17:14pm
    Author:  bogel

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

const juce::ParameterID freqCustomParamID{ "FreqCustom", 1 };

const juce::ParameterID mixParamID{ "mix", 1 };

const juce::ParameterID delayTimeParamID{ "delayTime", 1 };

const juce::ParameterID feedbackParamID{ "feedback", 1 };

//const juce::ParameterID feedbackRParamID{ "feedbackR", 1 };


const juce::ParameterID springTypeParamID{ "springType", 1 };


class Parameters
{
public:
    
    
    Parameters(juce::AudioProcessorValueTreeState& apvts);
    // 5
    static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();


    void update() noexcept;
    // 2
    float mix = 0.0f;

    float freqFreq = 5000.f;
    

    float delayTime = 0.0f;

    float feedback = 0.0f;
    //float feedbackR = 0.0f;
    int springType = 0;


    void prepareToPlay(double sampleRate) noexcept;
    void reset() noexcept;
    void smoothen() noexcept;

    static constexpr float minDelayTime = 50.0f;
    static constexpr float maxDelayTime = 200.0f;


private:

    juce::AudioParameterFloat* freqCustomParam;

    

    juce::AudioParameterFloat* mixParam;

    juce::AudioParameterFloat* delayTimeParam;

    juce::AudioParameterFloat* feedbackParam;

    //juce::AudioParameterFloat* feedbackParamR;

    juce::AudioParameterChoice* springTypeParam;

    juce::LinearSmoothedValue<float> mixSmoother;



    

    float targetDelayTime = 0.0f;
    
    float coeff = 0.0f; // one-pole smoothing

    /*float targetFeedTime = 0.0f;
    float targetFeedTimeR = 0.0f;*/
};
