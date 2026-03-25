/*
  ==============================================================================

    CompressorGraph.h - Compressor transfer curve rendering
    Created: 10 Mar 2026
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

struct CompressorTransferParams
{
    double thresholdDb { -20.0 };
    double ratio { 2.0 };
    double kneeDb { 0.0 };
    double minDb { -60.0 };
    double maxDb { 0.0 };
};

namespace CompressorGraph
{
    inline void draw(juce::Graphics& g, const juce::Rectangle<int>& curveRect, const CompressorTransferParams& params)
    {
        // Dark gradient background
        juce::ColourGradient bgGrad(juce::Colour(0xff0a0f1a),
                                    curveRect.getCentreX(), curveRect.getY(),
                                    juce::Colour(0xff151d2a),
                                    curveRect.getCentreX(), curveRect.getBottom(),
                                    false);
        g.setGradientFill(bgGrad);
        g.fillRect(curveRect);
        
        // Glowing cyan border
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.8f));
        g.drawRect(curveRect, 2);
        
        // Border glow effect
        for (float i = 1.5f; i > 0.2f; i -= 0.5f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.06f / i));
            g.drawRect(juce::Rectangle<int>(curveRect.getX() - (int)i, curveRect.getY() - (int)i,
                                           curveRect.getWidth() + (int)(i*2), 
                                           curveRect.getHeight() + (int)(i*2)), 1);
        }
        
        // Grid lines with subtle glow
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.15f));
        for (int i = 1; i < 4; ++i)
        {
            g.drawVerticalLine(curveRect.getX() + i * curveRect.getWidth() / 4,
                               (float) curveRect.getY(),
                               (float) curveRect.getBottom());
            g.drawHorizontalLine(curveRect.getY() + i * curveRect.getHeight() / 4,
                                (float) curveRect.getX(),
                                (float) curveRect.getRight());
        }
        
        // Diagonal reference line (1:1 no compression)
        {
            juce::Path refLine;
            refLine.startNewSubPath((float)curveRect.getX(), (float)curveRect.getBottom());
            refLine.lineTo((float)curveRect.getRight(), (float)curveRect.getY());
            
            // Reference line glow
            for (float i = 2.0f; i > 0.3f; i -= 0.6f)
            {
                g.setColour(juce::Colour(0xff3aa76d).withAlpha(0.08f / i));
                g.strokePath(refLine, juce::PathStrokeType(1.2f + i));
            }
            
            g.setColour(juce::Colour(0xff3aa76d).withAlpha(0.4f));
            g.strokePath(refLine, juce::PathStrokeType(1.0f));
        }

        const auto ratio = juce::jmax(1.0, params.ratio);
        const auto kneeDb = juce::jmax(0.0, params.kneeDb);
        const auto dbRange = params.maxDb - params.minDb;

        juce::Path path;
        constexpr int numPoints = 256;

        for (int i = 0; i <= numPoints; ++i)
        {
            const auto inNorm = (double) i / (double) numPoints;
            const auto inDb = params.minDb + inNorm * dbRange;
            const auto diff = inDb - params.thresholdDb;

            double outDb = inDb;

            if (kneeDb > 0.001 && (2.0 * std::abs(diff)) <= kneeDb)
            {
                const auto t = diff + kneeDb * 0.5;
                outDb = inDb + (1.0 / ratio - 1.0) * (t * t) / (2.0 * kneeDb);
            }
            else if (diff >= -kneeDb * 0.5)
            {
                outDb = params.thresholdDb + diff / ratio;
            }

            const auto outNorm = juce::jlimit(0.0, 1.0, (outDb - params.minDb) / dbRange);
            const auto x = (float) (curveRect.getX() + inNorm * curveRect.getWidth());
            const auto y = (float) (curveRect.getBottom() - outNorm * curveRect.getHeight());

            if (i == 0) path.startNewSubPath(x, y);
            else        path.lineTo(x, y);
        }

        // Draw thick glowing effect (multiple strokes for glow)
        for (float i = 5.0f; i > 0.3f; i -= 0.8f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.12f / i));
            g.strokePath(path, juce::PathStrokeType(2.0f + i));
        }
        
        // Draw main bright curve (cyan)
        g.setColour(juce::Colour(0xff00d9ff));
        g.strokePath(path, juce::PathStrokeType(2.5f));
        
        // Threshold indicator line (vertical at threshold)
        {
            const auto threshNorm = juce::jlimit(0.0, 1.0, (params.thresholdDb - params.minDb) / dbRange);
            const auto threshX = (float)(curveRect.getX() + threshNorm * curveRect.getWidth());
            
            // Glow
            for (float i = 2.0f; i > 0.3f; i -= 0.5f)
            {
                g.setColour(juce::Colour(0xffff9f4a).withAlpha(0.08f / i));
                g.drawVerticalLine((int)threshX,
                                  (float)curveRect.getY() - i,
                                  (float)curveRect.getBottom() + i);
            }
            
            // Main line (warm orange)
            g.setColour(juce::Colour(0xffff9f4a).withAlpha(0.6f));
            g.drawVerticalLine((int)threshX,
                              (float)curveRect.getY(),
                              (float)curveRect.getBottom());
        }
    }
}
