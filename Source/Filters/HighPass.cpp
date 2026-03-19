/*
  ==============================================================================

    HighPass.cpp - High-pass filter UI implementation
    Created: 10 Mar 2026 12:30:26pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "HighPass.h"
#include "../Components/CustomKnobLookAndFeel.h"

namespace Filters::HighPass
{
    static CustomKnobLookAndFeel& getCustomKnobLF()
    {
        static CustomKnobLookAndFeel customLF;
        return customLF;
    }

    void initialise(juce::Label& label, juce::ComboBox& slopeBox, juce::Slider& freqSlider)
    {
        label.setColour(juce::Label::textColourId, juce::Colours::white);
        label.setJustificationType(juce::Justification::centred);
        label.setFont(juce::FontOptions(14.0f));

        slopeBox.addItem("12 dB/oct", 1);
        slopeBox.addItem("24 dB/oct", 2);
        slopeBox.setSelectedId(1);
        slopeBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff26323d));
        slopeBox.setColour(juce::ComboBox::textColourId, juce::Colours::white);
        slopeBox.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff5d6670));
        slopeBox.setColour(juce::ComboBox::buttonColourId, juce::Colour(0xff2d3740));
        slopeBox.setColour(juce::ComboBox::arrowColourId, juce::Colours::white.withAlpha(0.85f));

        freqSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        freqSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 22);
        freqSlider.setRange(1.0, 20000.0, 1.0);
        freqSlider.setValue(1.0);
        freqSlider.setSkewFactorFromMidPoint(1000.0);
        
        // Apply custom knob look and feel
        freqSlider.setLookAndFeel(&getCustomKnobLF());
        
        freqSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff3b82f6));
        freqSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff3b82f6));
        freqSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
        freqSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
        freqSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
        freqSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
        freqSlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
    }

    void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::ComboBox& slopeBox, juce::Slider& freqSlider)
    {
        auto area = bounds.reduced(8, 4);
        label.setBounds(area.removeFromTop(24));
        area.removeFromTop(6);
        slopeBox.setBounds(area.removeFromTop(30));
        freqSlider.setBounds({});
    }
}
