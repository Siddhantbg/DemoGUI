/*
  ==============================================================================

    LowPass.h
    Created: 10 Mar 2026 12:30:36pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace Filters::LowPass
{
    void initialise(juce::Label& label, juce::Slider& slopeSlider, juce::Slider& freqSlider);
    void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::Slider& slopeSlider, juce::Slider& freqSlider);
}
