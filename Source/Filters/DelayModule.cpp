/*
  ==============================================================================

    DelayModule.cpp - Delay module UI implementation
    Created: 10 Mar 2026 12:31:00pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "DelayModule.h"
#include "../Components/CustomKnobLookAndFeel.h"

namespace Filters::DelayModule
{
    static CustomKnobLookAndFeel& getCustomKnobLF()
    {
        static CustomKnobLookAndFeel customLF;
        return customLF;
    }

    void initialise(juce::Label& label, juce::Slider& delaySlider)
    {
        label.setColour(juce::Label::textColourId, juce::Colours::white);
        label.setJustificationType(juce::Justification::centred);
        label.setFont(juce::FontOptions(14.0f));

        delaySlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        delaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 22);
        delaySlider.setRange(0.0, 500.0, 0.1);
        delaySlider.setValue(0.0);
        
        // Apply custom knob look and feel
        delaySlider.setLookAndFeel(&getCustomKnobLF());
        
        // Add text suffix for milliseconds
        delaySlider.setTextValueSuffix(" ms");
        
        delaySlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff3b82f6));
        delaySlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff3b82f6));
        delaySlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
        delaySlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
        delaySlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
        delaySlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
        delaySlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
    }

    void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::Slider& delaySlider)
    {
        auto area = bounds.reduced(8, 4);
        label.setBounds(area.removeFromTop(24));
        area.removeFromTop(4);
        delaySlider.setBounds(area.reduced(16, 0));
    }
}
