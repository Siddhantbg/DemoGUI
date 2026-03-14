/*
  ==============================================================================

    DelayModule.h - Delay module UI
    Created: 10 Mar 2026 12:31:00pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace Filters::DelayModule
{
    inline void initialise(juce::Label& label, juce::Slider& delaySlider)
    {
        label.setColour(juce::Label::textColourId, juce::Colours::white);
        label.setJustificationType(juce::Justification::centred);

        delaySlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        delaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 56, 20);
        delaySlider.setRange(0.0, 500.0, 0.1);
        delaySlider.setValue(0.0);
        delaySlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5f1f));
        delaySlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
        delaySlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
        delaySlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
        delaySlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
        delaySlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
        delaySlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
    }

    inline void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::Slider& delaySlider)
    {
        auto area = bounds.reduced(4);
        label.setBounds(area.removeFromTop(20));
        delaySlider.setBounds(area);
    }
}
