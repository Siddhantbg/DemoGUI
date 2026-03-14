/*
  ==============================================================================

    EQGraph.h - EQ spectrum graph rendering
    Created: 10 Mar 2026
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <array>
#include <cmath>

namespace EQGraph
{
    inline void drawSpectrum(juce::Graphics& g, const juce::Rectangle<int>& spectrumRect)
    {
        g.setColour(juce::Colour(0xff000000));
        g.fillRect(spectrumRect);
        g.setColour(juce::Colour(0xff8d6e63));
        g.drawRect(spectrumRect, 1);

        g.setColour(juce::Colour(0xff303844));
        for (int i = 1; i < 10; ++i)
            g.drawVerticalLine(spectrumRect.getX() + i * spectrumRect.getWidth() / 10,
                               (float) spectrumRect.getY(),
                               (float) spectrumRect.getBottom());
        for (int i = 1; i < 4; ++i)
            g.drawHorizontalLine(spectrumRect.getY() + i * spectrumRect.getHeight() / 4,
                                 (float) spectrumRect.getX(),
                                 (float) spectrumRect.getRight());

        g.setColour(juce::Colours::white.withAlpha(0.9f));
        g.drawHorizontalLine(spectrumRect.getY() + spectrumRect.getHeight() / 2,
                             (float) spectrumRect.getX(),
                             (float) spectrumRect.getRight());

        g.setColour(juce::Colour(0xff9ba6b2));
        g.setFont(juce::FontOptions(10.0f));

        const juce::StringArray f { "20Hz", "50Hz", "100Hz", "200Hz", "500Hz", "1kHz", "2kHz", "5kHz", "10kHz", "20kHz" };
        for (int i = 0; i < f.size(); ++i)
        {
            const int x = spectrumRect.getX() + (i * spectrumRect.getWidth()) / (f.size() - 1);
            g.drawText(f[i], x - 20, spectrumRect.getBottom() + 2, 40, 12, juce::Justification::centred);
        }

        g.setFont(juce::FontOptions(9.0f));
        g.setColour(juce::Colour(0xff9ba6b2));
        g.drawText("+24", spectrumRect.getRight() + 2, spectrumRect.getY() - 6, 24, 12, juce::Justification::centredLeft);
        g.drawText("+12", spectrumRect.getRight() + 2, spectrumRect.getY() + spectrumRect.getHeight() / 4 - 6, 24, 12, juce::Justification::centredLeft);
        g.setColour(juce::Colour(0xff3aa76d));
        g.drawText("0", spectrumRect.getRight() + 2, spectrumRect.getY() + spectrumRect.getHeight() / 2 - 6, 24, 12, juce::Justification::centredLeft);
        g.setColour(juce::Colour(0xff9ba6b2));
        g.drawText("-12", spectrumRect.getRight() + 2, spectrumRect.getY() + (3 * spectrumRect.getHeight()) / 4 - 6, 24, 12, juce::Justification::centredLeft);
        g.drawText("-24", spectrumRect.getRight() + 2, spectrumRect.getBottom() - 6, 24, 12, juce::Justification::centredLeft);
    }

    inline void drawResponseCurve(juce::Graphics& g,
                                  const juce::Rectangle<int>& spectrumRect,
                                  const std::array<float, 7>& cutoffs,
                                  const std::array<float, 7>& gains,
                                  float qFactor,
                                  float preGainDb = 0.0f)
    {
        juce::Graphics::ScopedSaveState saveState(g);
        g.reduceClipRegion(spectrumRect);

        const float minFreq = 20.0f;
        const float maxFreq = 20000.0f;
        const float minDb = -24.0f;
        const float maxDb = 24.0f;
        const float dbRange = maxDb - minDb;
        const float q = juce::jlimit(0.1f, 10.0f, qFactor);

        auto xFromFreq = [=](float f)
        {
            const auto a = std::log10(minFreq);
            const auto b = std::log10(maxFreq);
            const auto v = (std::log10(juce::jlimit(minFreq, maxFreq, f)) - a) / (b - a);
            return (float) spectrumRect.getX() + v * (float) spectrumRect.getWidth();
        };

        auto yFromDb = [=](float db)
        {
            const auto n = (juce::jlimit(minDb, maxDb, db) - minDb) / dbRange;
            return (float) spectrumRect.getBottom() - n * (float) spectrumRect.getHeight();
        };

        juce::Path curve;
        const int points = juce::jmax(64, spectrumRect.getWidth());

        for (int i = 0; i < points; ++i)
        {
            const float t = (float) i / (float) (points - 1);
            const float freq = std::pow(10.0f, std::log10(minFreq) + t * (std::log10(maxFreq) - std::log10(minFreq)));
            const float logF = std::log10(freq);

            float totalDb = preGainDb;
            for (int b = 0; b < 7; ++b)
            {
                const float fc = juce::jmax(1.0f, cutoffs[b]);
                const float logC = std::log10(fc);
                const float distance = std::abs(logF - logC);
                const float width = 0.22f / q; // higher Q = narrower band
                const float influence = std::exp(-(distance * distance) / (2.0f * width * width));
                totalDb += gains[b] * influence;
            }

            const float x = xFromFreq(freq);
            const float y = yFromDb(totalDb);

            if (i == 0) curve.startNewSubPath(x, y);
            else        curve.lineTo(x, y);
        }

        g.setColour(juce::Colours::white.withAlpha(0.9f));
        g.strokePath(curve, juce::PathStrokeType(2.0f));
    }
}
