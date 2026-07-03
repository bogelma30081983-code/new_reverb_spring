/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Parameters.h"

inline void protectYourEars(juce::AudioBuffer<float>& buffer)
{
    bool firstWarning = true;
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        float* channelData = buffer.getWritePointer(channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            float x = channelData[sample];
            bool silence = false;
            if
                (std::isnan(x)) {
                DBG("!!! WARNING: nan detected in audio buffer, silencing !!!");
                silence =
                    true;
            }
            else if (std::isinf(x)) {
                DBG("!!! WARNING: inf detected in audio buffer, silencing !!!");
                silence = true;
            }
            else if (x < -2.0f || x > 2.0f) {
                DBG("!!!  WARNING: sample out of range, silencing !!!");

                silence = true;
            }
            else if (x < -1.0f || x > 1.0f) {
                if (firstWarning) {
                    DBG("!!! WARNING: sample out of range: " << x << " !!!");
                    firstWarning =
                        false;
                }
            }
            if (silence) {
                buffer.clear();
                return;
            }
        }
    }
}


class New_reverb_springAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    New_reverb_springAudioProcessor();
    ~New_reverb_springAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts{
        *this, nullptr, "Parameters", Parameters::createParameterLayout()
    };

    Parameters params;

private:

    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delayLine;


    float feedbackL = 0.0f;
    float feedbackR = 0.0f;

    juce::dsp::IIR::Filter<float> lowPassFilterSteel;
    juce::dsp::IIR::Filter<float> lowPassFilterCopper;
    juce::dsp::IIR::Filter<float> lowPassFilterBrass;

    juce::dsp::IIR::Filter<float> lowPassFilterTitanium;
    juce::dsp::IIR::Filter<float> lowPassFilterStainlessSteel;
    juce::dsp::IIR::Filter<float> lowPassFilterBronze;
    juce::dsp::IIR::Filter<float> lowPassFilterAluminum;
    juce::dsp::IIR::Filter<float> lowPassFilterTungsten;
    juce::dsp::IIR::Filter<float> lowPassFilterSilver;
    juce::dsp::IIR::Filter<float> lowPassFilterGold;

    juce::dsp::IIR::Filter<float> lowPassFilterCustom;
    //juce::dsp::IIR::Filter<float> higPassFilterCustom;

    float cutoffFrequencyCustom = 3500.0f;

    //juce::dsp::IIR::Filter<float> bandPassFilterSteel;
    //const float centreFrequencybandPassFilterSteel = 1200.0f; // Пример центральной частоты 
    //const float widthbandPassFilterSteel = 400.0f;     // Пример ширины полосы 
    //const float delTimebandPassFilterSteel = 90.0f;
    //const float feedBackbandPassFilterSteel = 0.65f;

    //juce::dsp::IIR::Filter<float> bandPassFilterCopper;
    //const float centreFrequencybandPassFilterCopper = 800.0f; 
    //const float widthbandPassFilterCopper = 300.0f;     
    //const float delTimebandPassFilterCopper = 125.0f;
    //const float feedBackbandPassFilterCopper = 0.70f;



    juce::dsp::IIR::Filter<float> higPassFilterSteel;
    const float cutoffFrequencyHightSteel = 150.0f;

    juce::dsp::IIR::Filter<float> higPassFilterCopper;
    const float cutoffFrequencyHightCopper = 200.0f;

    juce::dsp::IIR::Filter<float> higPassFilterBrass;
    const float cutoffFrequencyHightBrass = 100.0f;


    const float cutoffFrequencySteel = 3500.0f;
    const float cutoffFrequencyCopper = 2800.0f;
    const float cutoffFrequencyBrass = 4200.0f;
    const float cutoffFrequencyTitanium = 3100.0f;
    const float cutoffFrequencyStainlessSteel = 3300.0f;
    const float cutoffFrequencyBronze = 2500.0f;
    const float cutoffFrequencyAluminum = 4500.0f;
    const float cutoffFrequencyTungsten = 2200.0f;
    const float cutoffFrequencySilver = 3800.0f;
    const float cutoffFrequencyGold = 3000.0f;

    const float delTimeSteel = 85.0f;
    const float feedBackSteel = 0.65f;

    const float delTimeCopper = 120.0f;
    const float feedBackCoper = 0.72f;

    const float delTimeBrass = 60.0f;
    const float feedBackBrass = 0.58f;

    const float delTimeTitanium = 105.0f;
    const float feedBackTitanium = 0.68f;

    const float delTimeStainlessSteel = 95.0f;
    const float feedBackStainlessSteel = 0.70f;

    const float delTimeBronze = 135.0f;
    const float feedBackBronze = 0.75f;

    const float delTimeAluminum = 50.0f;
    const float feedBackAluminum = 0.55f;

    const float delTimeTungsten = 150.0f;
    const float feedBackTungsten = 0.78f;

    const float delTimeSilver = 75.0f;
    const float feedBackSilver = 0.62f;

    const float delTimeGold = 110.0f;
    const float feedBackGold = 0.70f;




    const float delTimeSteelHigh = 70.0f;
    const float feedBackSteelHigh = 0.60f;

    const float delTimeCopperHigh = 115.0f;
    const float feedBackCopperHigh = 0.68f;

    const float delTimeBrassHigh = 55.0f;
    const float feedBacBrassHigh = 0.55f;

    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (New_reverb_springAudioProcessor)
};
