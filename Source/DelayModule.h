/*
  ==============================================================================

    DelayModule.h
    Created: 10 Mar 2026 12:31:00pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace Filters::DelayModule
{
    void initialise(juce::Label& label, juce::Slider& delaySlider);
    void layout(juce::Rectangle<int> bounds, juce::Label& label, juce::Slider& delaySlider);
}
