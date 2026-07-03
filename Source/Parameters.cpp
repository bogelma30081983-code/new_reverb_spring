/*
  ==============================================================================

    Parameters.cpp
    Created: 5 Apr 2025 2:17:14pm
    Author:  bogel

  ==============================================================================
*/

#include "Parameters.h"


static juce::String stringFromMilliseconds(float value, int)
{
    if (value < 10.0f) {
        return juce::String(value, 2) + " ms";
    }
    else if (value < 100.0f) {
        return juce::String(value, 1) + " ms";
    }
    else if (value < 1000.0f) {
        return juce::String(int(value)) + " ms";
    }
    else {
        return juce::String(value * 0.001f, 2) + " s";
    }
}


static juce::String stringFromProcent(float value, int)
{
    //return juce::String(value, 1) + " %";
    return juce::String::formatted("%.0f%%", value * 100.0f);


}

static juce::String stringFromFreq(float value, int)
{
    return juce::String(value, 1) + " hz";


}


//static juce::String stringFromDecibels(float value, int)
//{
//    return juce::String(value, 1) + " dB";
//
//
//}




template<typename T>
static void castParameter(juce::AudioProcessorValueTreeState& apvts,
    const juce::ParameterID& id, T& destination)
{
    destination = dynamic_cast<T>(apvts.getParameter(id.getParamID()));
    jassert(destination); // parameter does not exist or wrong type
}


Parameters::Parameters(juce::AudioProcessorValueTreeState& apvts) :mix{ 0.0f }, delayTime{ 0.0f },
    feedback{ 0.0f }, springType {0}

{
    castParameter(apvts, mixParamID, mixParam);
    castParameter(apvts, springTypeParamID, springTypeParam);

    castParameter(apvts, delayTimeParamID, delayTimeParam);
    castParameter(apvts, feedbackParamID, feedbackParam);

    //castParameter(apvts, feedbackRParamID, feedbackParamR);

    castParameter(apvts, freqCustomParamID, freqCustomParam);

}

juce::AudioProcessorValueTreeState::ParameterLayout Parameters::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        mixParamID,
        "MIX",
        juce::NormalisableRange<float> { 0.0f, 1.0f }, 0.0f,
        juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction(stringFromProcent)
    ));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        delayTimeParamID,
        "Delay Time",
        juce::NormalisableRange<float> { minDelayTime, maxDelayTime, 1.0f }, 55.0f,
        juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction(stringFromMilliseconds)
    ));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        feedbackParamID,
        "Feedback",
        juce::NormalisableRange<float> { 0.f, 0.80f, 0.01f}, 0.45f,
        /*make sure this is zero!*/
        juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction(stringFromProcent)
    ));
    //layout.add(std::make_unique<juce::AudioParameterFloat>(
    //    feedbackRParamID,
    //    "Feedback R",
    //    juce::NormalisableRange<float> { 0.f, 0.80f, 0.01f}, 0.45f,
    //    /*make sure this is zero!*/
    //    juce::AudioParameterFloatAttributes()
    //    .withStringFromValueFunction(stringFromProcent)
    //));



    layout.add(std::make_unique<juce::AudioParameterFloat>(
        freqCustomParamID,
        "FREQ",
        juce::NormalisableRange<float> { 200.0f, 20000.0f }, 10000.0f,
        juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction(stringFromFreq)
    ));


    layout.add(std::make_unique<juce::AudioParameterChoice>(
        springTypeParamID,
        "Spring Type",
        juce::StringArray{ "Steel", "Copper", "Brass", "Steel HP", "Copper HP",
         "Brass HP", "Titanium", "Stainless steel", "Bronze", "Aluminum",
          "Tungsten", "Silver", "Gold", "Custom"},
        0 
    ));

    



    return layout;
}

void Parameters::prepareToPlay(double sampleRate) noexcept
{
    double duration = 0.25; //0.02
    mixSmoother.reset(sampleRate, duration);
    

    coeff = 1.0f - std::exp(-1.0f / (0.65f * float(sampleRate)));



}


void Parameters::update() noexcept
{
    //mixSmoother.setTargetValue(juce::Decibels::decibelsToGain(mixParam->get()));
    
    mixSmoother.setTargetValue(mixParam->get());

    springType = springTypeParam->getIndex();
    freqFreq = freqCustomParam->get();
    feedback = feedbackParam->get();

    //feedbackR = feedbackParamR->get();


    /*targetFeedTime = feedbackParam->get();
    if (feedback == 0.0f) {
        feedback = targetFeedTime;
    }

    targetFeedTimeR = feedbackParamR->get();
    if (feedbackR == 0.0f) {
        feedbackR = targetFeedTimeR;
    }*/


    targetDelayTime = delayTimeParam->get();
    if (delayTime == 0.0f) {
        delayTime = targetDelayTime;
    }
}

void Parameters::smoothen() noexcept
{
    mix = mixSmoother.getNextValue();
    
    

    /*feedback += (targetFeedTime - feedback) * coeff;
    feedbackR += (targetFeedTimeR - feedbackR) * coeff;*/

    delayTime += (targetDelayTime - delayTime) * coeff;

    //feedback = feedbackParam->get(); //feedbackSmoother.getNextValue();

}

void Parameters::reset() noexcept
{
    mix = 0.0f;
    mixSmoother.setCurrentAndTargetValue(
        juce::Decibels::decibelsToGain(mixParam->get()));
    

    delayTime = 0.0f;

    feedback = 0.0f;
    //feedbackR = 0.0f;

    

    

}