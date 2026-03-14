/*
  ==============================================================================

    HighPass.h
    Created: 10 Mar 2026 12:30:26pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace Filters::HighPass
{
    void initialise(juce::Label& label, juce::ComboBox& slopeBox, juce::Slider& freqSlider);
    void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::ComboBox& slopeBox, juce::Slider& freqSlider);
}
