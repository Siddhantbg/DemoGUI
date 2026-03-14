/*
  ==============================================================================

    HighPass.cpp - High-pass filter UI implementation
    Created: 10 Mar 2026 12:30:26pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "HighPass.h"

namespace Filters
{
    namespace HighPass
    {
        void initialise(juce::Label& label, juce::ComboBox& slopeBox, juce::Slider& freqSlider)
        {
            label.setColour(juce::Label::textColourId, juce::Colours::white);
            label.setJustificationType(juce::Justification::centred);

            slopeBox.addItem("12 dB/oct", 1);
            slopeBox.addItem("24 dB/oct", 2);
            slopeBox.setSelectedId(1);
            slopeBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff26323d));
            slopeBox.setColour(juce::ComboBox::textColourId, juce::Colours::white);
            slopeBox.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff5d6670));

            freqSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
            freqSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 56, 20);
            freqSlider.setRange(1.0, 20000.0, 0.1);
            freqSlider.setValue(1.0);
            freqSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5f1f));
            freqSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
            freqSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
            freqSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
            freqSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
            freqSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
            freqSlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
        }

        void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::ComboBox& slopeBox, juce::Slider& freqSlider)
        {
            auto area = bounds.reduced(4);
            label.setBounds(area.removeFromTop(20));
            slopeBox.setBounds(area.removeFromTop(32).reduced(0, 2));
            freqSlider.setBounds(area);
        }
    }
}
