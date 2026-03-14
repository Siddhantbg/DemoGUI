/*
  ==============================================================================

    CompressorSliders.h - Compressor slider setup
    Created: 10 Mar 2026
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace CompressorSliders
{
    inline void configureThresholdRatioKnee(juce::OwnedArray<juce::Slider>& sliders,
                                            std::function<void()> onChanged)
    {
        if (sliders.size() < 3)
            return;

        sliders[0]->setRange(-60.0, 0.0, 0.1);
        sliders[0]->setValue(-20.0);

        sliders[1]->setRange(1.0, 20.0, 0.1);
        sliders[1]->setValue(2.0);

        sliders[2]->setRange(0.0, 30.0, 0.1);
        sliders[2]->setValue(0.0);

        for (int i = 0; i < 3; ++i)
            sliders[i]->onValueChange = [onChanged] { if (onChanged) onChanged(); };
    }
}
