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
        // Dark background with subtle gradient
        juce::ColourGradient bgGrad(juce::Colour(0xff0a0f1a),
                                    meter.getCentreX(), meter.getY(),
                                    juce::Colour(0xff151d2a),
                                    meter.getCentreX(), meter.getBottom(),
                                    false);
        g.setGradientFill(bgGrad);
        g.fillRect(meter);
        
        // Glowing border with cyan accent
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.8f));
        g.drawRect(meter, 2);
        
        // Glow effect on border
        for (float i = 1.5f; i > 0.2f; i -= 0.5f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.06f / i));
            g.drawRect(juce::Rectangle<int>(meter.getX() - (int)i, meter.getY() - (int)i,
                                           meter.getWidth() + (int)(i*2), 
                                           meter.getHeight() + (int)(i*2)), 1);
        }

        constexpr int segments = 14;
        constexpr int segGap = 2;
        constexpr int outerPad = 4;

        const int segWidth = (meter.getWidth() - (2 * outerPad) - ((segments - 1) * segGap)) / segments;
        const int segHeight = meter.getHeight() - (2 * outerPad);

        for (int i = 0; i < segments; ++i)
        {
            // Modern cyberpunk color scheme
            juce::Colour c;
            if (i < 6)
            {
                // Green zone - bright neon green
                c = juce::Colour(0xff00ff41);
            }
            else if (i < 10)
            {
                // Yellow zone - warm yellow
                c = juce::Colour(0xffffff00);
            }
            else if (i < 12)
            {
                // Orange zone - warning
                c = juce::Colour(0xffff9f4a);
            }
            else
            {
                // Red zone - peak
                c = juce::Colour(0xffff1744);
            }

            const auto segX = meter.getX() + outerPad + i * (segWidth + segGap);
            const auto segRect = juce::Rectangle<int>(segX, meter.getY() + outerPad, segWidth, segHeight);

            if (i < activeSegments)
            {
                // Active segment - full bright color with glow
                for (float glow = 2.0f; glow > 0.3f; glow -= 0.6f)
                {
                    g.setColour(c.withAlpha(0.15f / glow));
                    g.fillRect(juce::Rectangle<int>(segX - (int)glow, meter.getY() + outerPad,
                                                   segWidth + (int)(glow*2), segHeight));
                }
                
                // Main segment
                g.setColour(c);
                g.fillRect(segRect);
            }
            else
            {
                // Inactive segment - dim with cyan outline
                g.setColour(c.withAlpha(0.15f));
                g.fillRect(segRect);
            }
            
            // Segment border (cyan for active, dark for inactive)
            g.setColour(i < activeSegments ? juce::Colour(0xff00d9ff) : juce::Colour(0xff1a2f4a));
            g.drawRect(segRect, 1);
        }
    }
}
