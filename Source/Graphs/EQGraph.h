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
    inline constexpr float minFrequency = 20.0f;
    inline constexpr float maxFrequency = 20000.0f;
    inline constexpr float minDecibels = -24.0f;
    inline constexpr float maxDecibels = 24.0f;

    inline float getBandInfluence(float frequency, float cutoff, float qFactor)
    {
        const float q = juce::jlimit(0.1f, 10.0f, qFactor);
        const float fc = juce::jmax(1.0f, cutoff);
        const float logF = std::log10(juce::jlimit(minFrequency, maxFrequency, frequency));
        const float logC = std::log10(fc);
        const float distance = std::abs(logF - logC);
        const float width = 0.22f / q;
        return std::exp(-(distance * distance) / (2.0f * width * width));
    }

    inline float evaluateResponseDb(const std::array<float, 7>& cutoffs,
                                    const std::array<float, 7>& gains,
                                    float qFactor,
                                    float frequency,
                                    float preGainDb = 0.0f)
    {
        float totalDb = preGainDb;
        for (int i = 0; i < 7; ++i)
            totalDb += gains[(size_t) i] * getBandInfluence(frequency, cutoffs[(size_t) i], qFactor);

        return juce::jlimit(minDecibels, maxDecibels, totalDb);
    }

    inline float xFromFrequency(const juce::Rectangle<int>& spectrumRect, float frequency)
    {
        const auto a = std::log10(minFrequency);
        const auto b = std::log10(maxFrequency);
        const auto v = (std::log10(juce::jlimit(minFrequency, maxFrequency, frequency)) - a) / (b - a);
        return (float) spectrumRect.getX() + 1.0f + v * ((float) spectrumRect.getWidth() - 2.0f);
    }

    inline float yFromDecibels(const juce::Rectangle<int>& spectrumRect, float decibels)
    {
        const auto n = (juce::jlimit(minDecibels, maxDecibels, decibels) - minDecibels) / (maxDecibels - minDecibels);
        return (float) spectrumRect.getBottom() - 1.0f - n * ((float) spectrumRect.getHeight() - 2.0f);
    }

    inline float frequencyFromX(const juce::Rectangle<int>& spectrumRect, float x)
    {
        const auto width = juce::jmax(1.0f, (float) spectrumRect.getWidth() - 2.0f);
        const auto t = juce::jlimit(0.0f, 1.0f, (x - ((float) spectrumRect.getX() + 1.0f)) / width);
        return std::pow(10.0f, std::log10(minFrequency) + t * (std::log10(maxFrequency) - std::log10(minFrequency)));
    }

    inline float decibelsFromY(const juce::Rectangle<int>& spectrumRect, float y)
    {
        const auto height = juce::jmax(1.0f, (float) spectrumRect.getHeight() - 2.0f);
        const auto t = juce::jlimit(0.0f, 1.0f, (((float) spectrumRect.getBottom() - 1.0f) - y) / height);
        return minDecibels + t * (maxDecibels - minDecibels);
    }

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

        juce::Path curve;
        const int points = juce::jmax(64, spectrumRect.getWidth());

        for (int i = 0; i < points; ++i)
        {
            const float t = (float) i / (float) (points - 1);
            const float freq = std::pow(10.0f, std::log10(minFrequency) + t * (std::log10(maxFrequency) - std::log10(minFrequency)));
            const float totalDb = evaluateResponseDb(cutoffs, gains, qFactor, freq, preGainDb);
            const float x = xFromFrequency(spectrumRect, freq);
            const float y = yFromDecibels(spectrumRect, totalDb);

            if (i == 0) curve.startNewSubPath(x, y);
            else        curve.lineTo(x, y);
        }

        g.setColour(juce::Colours::white.withAlpha(0.9f));
        g.strokePath(curve, juce::PathStrokeType(2.0f));
    }
}
