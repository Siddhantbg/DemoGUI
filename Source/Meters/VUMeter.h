/*
  ==============================================================================

    VUMeter.h - VU meter rendering
    Created: 10 Mar 2026
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace VUMeter
{
    inline void drawMeter(juce::Graphics& g, const juce::Rectangle<int>& meter, int activeSegments)
    {
        g.setColour(juce::Colour(0xff6d7279));
        g.fillRect(meter);
        g.setColour(juce::Colour(0xff1c1f23));
        g.drawRect(meter, 1);

        constexpr int segments = 14;
        constexpr int segGap = 2;
        constexpr int outerPad = 4;

        const int segWidth = (meter.getWidth() - (2 * outerPad) - ((segments - 1) * segGap)) / segments;
        const int segHeight = meter.getHeight() - (2 * outerPad);

        for (int i = 0; i < segments; ++i)
        {
            juce::Colour c = juce::Colour(0xff1c6f2a);
            if (i >= 9)  c = juce::Colour(0xffb9a442);
            if (i >= 12) c = juce::Colour(0xffb33b38);

            const auto segX = meter.getX() + outerPad + i * (segWidth + segGap);
            const auto segRect = juce::Rectangle<int>(segX, meter.getY() + outerPad, segWidth, segHeight);

            g.setColour(i < activeSegments ? c : c.withAlpha(0.25f));
            g.fillRect(segRect);
            g.setColour(juce::Colour(0xff0f1114));
            g.drawRect(segRect, 1);
        }
    }
}
