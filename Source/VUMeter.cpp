/*
  ==============================================================================

    VUMeter.cpp
    Created: 10 Mar 2026 12:31:14pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "VUMeter.h"
#include <JuceHeader.h>

namespace VUMeter
{
    // Draw a simple vertical bar meter inside `area` using `level` (0..1)
    void drawMeter(juce::Graphics& g, const juce::Rectangle<int>& area, float level)
    {
        const int numBars = 16;
        auto r = area.reduced(4);
        const int barW = juce::jmax(2, r.getWidth() / numBars - 2);
        const int gap = 2;

        const int fullH = r.getHeight();
        for (int b = 0; b < numBars; ++b)
        {
            const float t = (float) b / (float) (numBars - 1);
            const bool on = t < level;
            juce::Rectangle<int> br(r.getX() + b * (barW + gap), r.getY(), barW, fullH);
            g.setColour(on ? juce::Colour(0xff2ecc40) : juce::Colour(0xff3b3b3b));
            g.fillRect(br.reduced(2));
        }

        // outline
        g.setColour(juce::Colour(0xff2b3136));
        g.drawRect(area);
    }
}
