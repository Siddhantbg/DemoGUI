/*
  ==============================================================================

    LowPass.cpp
    Created: 10 Mar 2026 12:30:36pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "LowPass.h"
#include "Components/CustomKnobLookAndFeel.h"

namespace Filters::LowPass
{
    static CustomKnobLookAndFeel& getCustomKnobLF()
    {
        static CustomKnobLookAndFeel customLF;
        return customLF;
    }

    void initialise(juce::Label& label, juce::Slider& slopeSlider, juce::Slider& freqSlider)
    {
        label.setColour(juce::Label::textColourId, juce::Colours::white);
        label.setJustificationType(juce::Justification::centred);
        label.setFont(juce::FontOptions(14.0f));

        auto setupKnob = [](juce::Slider& s, double min, double max, double value, bool isFreq = false)
        {
            s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
            s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 22);
            s.setRange(min, max, 0.1);
            s.setValue(value);
            
            // Apply custom knob look and feel
            s.setLookAndFeel(&getCustomKnobLF());
            
            // Add log scaling for frequency knobs
            if (isFreq)
                s.setSkewFactorFromMidPoint(1000.0);
            
            s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff3b82f6));
            s.setColour(juce::Slider::thumbColourId, juce::Colour(0xff3b82f6));
            s.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
            s.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
            s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
            s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
            s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
        };

        // First knob in output section (under HPF) acts as HPF cutoff frequency.
        setupKnob(slopeSlider, 20.0, 1200.0, 80.0, true);
        // Second knob (under LPF) acts as LPF cutoff frequency.
        setupKnob(freqSlider, 20.0, 20000.0, 20000.0, true);
    }

    void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::Slider& slopeSlider, juce::Slider& freqSlider)
    {
        auto area = bounds.reduced(8, 4);
        label.setBounds(area.removeFromTop(24));
        area.removeFromTop(4);

        auto row = area.reduced(8, 0);
        slopeSlider.setBounds(row.removeFromLeft(row.getWidth() / 2).reduced(4, 0));
        freqSlider.setBounds(row.reduced(4, 0));
    }
}
