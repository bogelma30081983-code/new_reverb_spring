/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


//==============================================================================
New_reverb_springAudioProcessorEditor::New_reverb_springAudioProcessorEditor (New_reverb_springAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    addAndMakeVisible(mixCnob);
    addAndMakeVisible(delayCnob);
    addAndMakeVisible(feedCnob);
    addAndMakeVisible(freqCnob);
    addAndMakeVisible(springCnob);



    setSize(700, 250);

    /*setResizable(true, true);

    setResizeLimits(700, 250, 1200, 600);
    getConstrainer()->setFixedAspectRatio(2.0f);*/

    



}

New_reverb_springAudioProcessorEditor::~New_reverb_springAudioProcessorEditor()
{
}

//==============================================================================
void New_reverb_springAudioProcessorEditor::paint (juce::Graphics& g)
{
   /* g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    g.setColour(juce::Colours::darkgrey);
    g.setFont(15.0f);*/
    // Здесь можно рисовать фон и другие элементы UI
    g.fillAll(juce::Colours::darkgrey);


    auto image = juce::ImageCache::getFromMemory(
        BinaryData::spring_rev_png, BinaryData::spring_rev_pngSize);
    int destWidth = image.getWidth() * 0.45;
    int destHeight = image.getHeight() * 0.45;
    g.drawImage(image,
        460, 12, destWidth, destHeight, 0, 0,
        image.getWidth(), image.getHeight());


}

void New_reverb_springAudioProcessorEditor::resized()
{
    mixCnob.setTopLeftPosition(getHeight() * 0.1, getWidth() * 0.07);
    delayCnob.setTopLeftPosition(getHeight() * 0.45, getWidth() * 0.07);
    feedCnob.setTopLeftPosition(getHeight() * 0.8, getWidth() * 0.07);
    freqCnob.setTopLeftPosition(getHeight() * 1.15, getWidth() * 0.07);
    springCnob.setTopLeftPosition(getHeight() * 1.5, getWidth() * 0.07);
    //springCnob.setSize(250,250);
}

