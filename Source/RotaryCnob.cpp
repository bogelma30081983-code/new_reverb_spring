/*
  ==============================================================================

    RotaryCnob.cpp
    Created: 7 Apr 2025 2:28:02pm
    Author:  bogel

  ==============================================================================
*/

#include <JuceHeader.h>
#include "RotaryCnob.h"

#include "LookAndFeel.h"

//==============================================================================
RotaryCnob::RotaryCnob(const juce::String& text, juce::AudioProcessorValueTreeState& apvts,
    const juce::ParameterID& parameterID) : attachment(apvts, parameterID.getParamID(), slider)
{
    slider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 16);
    slider.setBounds(0, 0, 70, 86);


    addAndMakeVisible(slider);

    label.setText(text, juce::NotificationType::dontSendNotification);

    label.setJustificationType(juce::Justification::horizontallyCentred);
    
    label.setBorderSize(juce::BorderSize<int>(0));
    label.attachToComponent(&slider,
        false);


    setLookAndFeel(RotaryKnobLookAndFeel::get());
    //korrektirovka dugi
    float pi = juce::MathConstants<float>::pi;
    slider.setRotaryParameters(1.25f * pi, 2.75f * pi, true);

    /*slider.getProperties().set("drawFromMiddle", drawFromMiddle);*/

    setSize(90, 120);

}

RotaryCnob::~RotaryCnob()
{
}

void RotaryCnob::paint (juce::Graphics& g)
{
    

    //g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));   // clear the background

    //g.setColour (juce::Colours::grey);
    //g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

    //g.setColour (juce::Colours::white);
    //g.setFont (juce::FontOptions (14.0f));
    //g.drawText ("RotaryCnob", getLocalBounds(),
    //            juce::Justification::centred, true);   // draw some placeholder text


    //g.fillAll(juce::Colours::green);
    //g.setOpacity(0.5f);
}

void RotaryCnob::resized()
{
    slider.setTopLeftPosition(2.5f, 32);

}
