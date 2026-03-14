/*
  ==============================================================================

    LowPass.cpp - Low-pass filter UI implementation
    Created: 10 Mar 2026 12:30:36pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "LowPass.h"

namespace Filters
{
    namespace LowPass
    {
        void initialise(juce::Label& label, juce::Slider& slopeSlider, juce::Slider& freqSlider)
        {
            label.setColour(juce::Label::textColourId, juce::Colours::white);
            label.setJustificationType(juce::Justification::centred);

            auto setupKnob = [](juce::Slider& s, double min, double max, double value)
            {
                s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
                s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 56, 20);
                s.setRange(min, max, 0.1);
                s.setValue(value);
                s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5f1f));
                s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
                s.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
                s.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
                s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
                s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
                s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
            };

            setupKnob(slopeSlider, 1.0, 12.0, 4.0);
            setupKnob(freqSlider, 20.0, 20000.0, 20000.0);
        }

        void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::Slider& slopeSlider, juce::Slider& freqSlider)
        {
            auto area = bounds.reduced(4);
            label.setBounds(area.removeFromTop(20));
            auto row = area.removeFromTop(100);
            slopeSlider.setBounds(row.removeFromLeft(row.getWidth() / 2));
            freqSlider.setBounds(row);
        }
    }
}
