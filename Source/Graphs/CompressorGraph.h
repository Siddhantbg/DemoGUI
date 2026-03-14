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
        g.setColour(juce::Colours::black);
        g.fillRect(curveRect);
        g.setColour(juce::Colour(0xff8d6e63));
        g.drawRect(curveRect, 1);
        g.setColour(juce::Colour(0xff303844));

        for (int i = 1; i < 4; ++i)
        {
            g.drawVerticalLine(curveRect.getX() + i * curveRect.getWidth() / 4,
                               (float) curveRect.getY(),
                               (float) curveRect.getBottom());
            g.drawHorizontalLine(curveRect.getY() + i * curveRect.getHeight() / 4,
                                 (float) curveRect.getX(),
                                 (float) curveRect.getRight());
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

        g.setColour(juce::Colours::white);
        g.strokePath(path, juce::PathStrokeType(2.0f));
    }
}
