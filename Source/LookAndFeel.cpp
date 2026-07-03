/*
  ==============================================================================

    LookAndFeel.cpp
    Created: 7 Apr 2025 3:47:25pm
    Author:  bogel

  ==============================================================================
*/

#include "LookAndFeel.h"



RotaryKnobLookAndFeel::RotaryKnobLookAndFeel()
{
    setColour(juce::Label::textColourId, Colors::Knob::label);
    setColour(juce::Slider::textBoxTextColourId, Colors::Knob::label);

    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
}
void RotaryKnobLookAndFeel::drawRotarySlider(
    juce::Graphics& g,
    int x, int y, int width, [[maybe_unused]] int height,
    float sliderPos,
    float rotaryStartAngle, float rotaryEndAngle, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int>(x, y, width, width).toFloat();
    auto knobRect = bounds.reduced(10.0f, 10.0f);
    /*g.setColour(Colors::Knob::outline);
    g.fillEllipse(knobRect);*/


    // add these three new lines 

    auto path = juce::Path();
    path.addEllipse(knobRect);
    dropShadow.drawForPath(g, path);
    g.setColour(Colors::Knob::outline);
    g.fillEllipse(knobRect);

    //gradient-teni
    auto innerRect = knobRect.reduced(2.0f, 2.0f);
    auto gradient = juce::ColourGradient(Colors::Knob::gradientTop, 0.0f,
        innerRect.getY(),
        Colors::Knob::gradientBottom, 0.0f, innerRect.getBottom(), false); g.setGradientFill(gradient);
    g.fillEllipse(innerRect);

    //duga
    auto center = bounds.getCentre();
    auto radius = bounds.getWidth() / 2.0f;
    auto lineWidth = 3.0f;
    auto arcRadius = radius - lineWidth / 2.0f;
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(center.x,
        center.y,
        arcRadius,
        arcRadius, 0.0f,
        rotaryStartAngle,
        rotaryEndAngle,
        true);
    auto strokeType = juce::PathStrokeType(
        lineWidth, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);
    g.setColour(Colors::Knob::trackBackground);
    g.strokePath(backgroundArc, strokeType);

    //risuem ciferblat
    auto dialRadius = innerRect.getHeight() / 2.0f;
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    juce::Point<float> dialStart(center.x, center.y);
    juce::Point<float> dialEnd(center.x + dialRadius * std::sin(toAngle),
        center.y - dialRadius * std::cos(toAngle));

    juce::Path dialPath;
    dialPath.startNewSubPath(dialStart);
    dialPath.lineTo(dialEnd);
    g.setColour(Colors::Knob::dial); g.strokePath(dialPath,
        strokeType);

    //risovanie znacheniya dugi
    if (slider.isEnabled()) {
        juce::Path
            valueArc;
        valueArc.addCentredArc(center.x,
            center.y,
            arcRadius,
            arcRadius,
            0.0f,
            rotaryStartAngle,
            toAngle,
            true);
        g.setColour(Colors::Knob::trackActive); g.strokePath(valueArc,
            strokeType);

        //float fromAngle = rotaryStartAngle;
        //if (slider.getProperties()["drawFromMiddle"]) {
        //    fromAngle += (rotaryEndAngle - rotaryStartAngle) / 2.0f;
        //}
        //juce::Path valueArc;
        //valueArc.addCentredArc(center.x,
        //    center.y,
        //    arcRadius,
        //    arcRadius,
        //    0.0f,
        //    fromAngle, // this also changed!
        //    toAngle,
        //    true);
        //g.setColour(Colors::Knob::trackActive); g.strokePath(valueArc,
        //    strokeType);
    }



}

