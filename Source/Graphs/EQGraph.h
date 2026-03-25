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

    inline float evaluateFilterDb(float frequency,
                                  float hpfCutoff,
                                  int hpfOrder,
                                  float lpfCutoff,
                                  int lpfOrder)
    {
        const float f = juce::jlimit(minFrequency, maxFrequency, frequency);
        float totalDb = 0.0f;

        if (hpfOrder > 0 && hpfCutoff > minFrequency)
        {
            const float fc = juce::jmax(minFrequency, hpfCutoff);
            const float ratio = fc / juce::jmax(1.0f, f);
            const float mag = 1.0f / std::sqrt(1.0f + std::pow(ratio, 2.0f * (float) hpfOrder));
            totalDb += juce::Decibels::gainToDecibels(juce::jmax(1.0e-6f, mag));
        }

        if (lpfOrder > 0 && lpfCutoff < maxFrequency)
        {
            const float fc = juce::jlimit(minFrequency, maxFrequency, lpfCutoff);
            const float ratio = f / juce::jmax(1.0f, fc);
            const float mag = 1.0f / std::sqrt(1.0f + std::pow(ratio, 2.0f * (float) lpfOrder));
            totalDb += juce::Decibels::gainToDecibels(juce::jmax(1.0e-6f, mag));
        }

        return totalDb;
    }

    inline float evaluateResponseDb(const std::array<float, 7>& cutoffs,
                                    const std::array<float, 7>& gains,
                                    float qFactor,
                                    float frequency,
                                    float preGainDb = 0.0f,
                                    float hpfCutoff = 0.0f,
                                    int hpfOrder = 0,
                                    float lpfCutoff = maxFrequency,
                                    int lpfOrder = 0)
    {
        float totalDb = preGainDb;
        for (int i = 0; i < 7; ++i)
            totalDb += gains[(size_t) i] * getBandInfluence(frequency, cutoffs[(size_t) i], qFactor);

        totalDb += evaluateFilterDb(frequency, hpfCutoff, hpfOrder, lpfCutoff, lpfOrder);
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

    // Helper function to load and draw background image
    inline juce::Image getBackgroundImage()
    {
        static juce::Image cachedImage;
        static bool hasLoaded = false;
        
        if (!hasLoaded)
        {
            hasLoaded = true;
            // Try multiple possible paths
            juce::Array<juce::File> searchPaths;
            
            // Try project root
            searchPaths.add(juce::File("D:\\Atomik Audio\\Softwares\\juce stuff\\Wowgui\\newjucer\\NewGUI\\DemoGUI\\background.png"));
            
            // Try relative to executable
            searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile)
                .getParentDirectory().getChildFile("background.png"));
            
            // Try Documents
            searchPaths.add(juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("background.png"));
            
            // Try current working directory
            searchPaths.add(juce::File::getCurrentWorkingDirectory().getChildFile("background.png"));
            
            for (const auto& path : searchPaths)
            {
                if (path.existsAsFile())
                {
                    cachedImage = juce::ImageFileFormat::loadFrom(path);
                    if (cachedImage.isValid())
                        break;
                }
            }
        }
        
        return cachedImage;
    }

    inline void drawSpectrum(juce::Graphics& g, const juce::Rectangle<int>& spectrumRect)
    {
        // Dark background with subtle gradient
        juce::ColourGradient bgGrad(juce::Colour(0xff0a0f1a), 
                                    spectrumRect.getCentreX(), spectrumRect.getY(),
                                    juce::Colour(0xff151d2a), 
                                    spectrumRect.getCentreX(), spectrumRect.getBottom(), 
                                    false);
        g.setGradientFill(bgGrad);
        g.fillRect(spectrumRect);
        
        // Draw background image (Iron Man art) in center
        {
            auto bgImage = getBackgroundImage();
            if (bgImage.isValid())
            {
                juce::Graphics::ScopedSaveState saveState(g);
                
                // Calculate centered position - increased size (85% width × 110% height)
                const float imgScale = juce::jmin(
                    (float)spectrumRect.getWidth() * 0.85f / (float)bgImage.getWidth(),
                    (float)spectrumRect.getHeight() * 1.1f / (float)bgImage.getHeight()
                );
                
                const float scaledWidth = bgImage.getWidth() * imgScale;
                const float scaledHeight = bgImage.getHeight() * imgScale;
                const float posX = spectrumRect.getCentreX() - scaledWidth * 0.5f;
                const float posY = spectrumRect.getCentreY() - scaledHeight * 0.5f;
                
                // Draw with reduced opacity so grid is visible
                g.setOpacity(0.25f);
                g.drawImageTransformed(bgImage,
                    juce::AffineTransform::scale(imgScale)
                        .translated(posX, posY));
                g.setOpacity(1.0f);
            }
        }
        
        // Glowing border with cyan accent
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.6f));
        g.drawRect(spectrumRect, 2);
        
        // Glow effect on border
        for (float i = 1.5f; i > 0.2f; i -= 0.5f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.08f / i));
            g.drawRect(juce::Rectangle<int>(spectrumRect.getX() - (int)i, spectrumRect.getY() - (int)i,
                                           spectrumRect.getWidth() + (int)(i*2), 
                                           spectrumRect.getHeight() + (int)(i*2)), 1);
        }

        // Subtle vertical grid lines (frequency markers)
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.15f));
        for (int i = 1; i < 10; ++i)
            g.drawVerticalLine(spectrumRect.getX() + i * spectrumRect.getWidth() / 10,
                               (float) spectrumRect.getY(),
                               (float) spectrumRect.getBottom());
        
        // Horizontal grid lines with gradient glow
        for (int i = 1; i < 4; ++i)
        {
            const float yPos = spectrumRect.getY() + i * spectrumRect.getHeight() / 4.0f;
            g.setColour(juce::Colour(0xff1a9aaa).withAlpha(0.2f));
            g.drawHorizontalLine((int)yPos,
                                (float) spectrumRect.getX(),
                                (float) spectrumRect.getRight());
        }

        // Center line (0dB) with prominent cyan glow
        {
            const float centerY = spectrumRect.getY() + spectrumRect.getHeight() / 2.0f;
            
            // Glow effect
            for (float i = 3.0f; i > 0.5f; i -= 0.8f)
            {
                g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.1f / i));
                g.drawHorizontalLine((int)centerY,
                                    (float) spectrumRect.getX(),
                                    (float) spectrumRect.getRight());
            }
            
            // Main center line (bright)
            g.setColour(juce::Colour(0xff00d9ff));
            g.drawHorizontalLine((int)centerY,
                                (float) spectrumRect.getX(),
                                (float) spectrumRect.getRight());
        }

        // Frequency labels with neon styling
        g.setFont(juce::FontOptions(9.0f));
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.95f));

        const juce::StringArray f { "20Hz", "50Hz", "100Hz", "200Hz", "500Hz", "1kHz", "2kHz", "5kHz", "10kHz", "20kHz" };
        for (int i = 0; i < f.size(); ++i)
        {
            const int x = spectrumRect.getX() + (i * spectrumRect.getWidth()) / (f.size() - 1);
            g.drawText(f[i], x - 20, spectrumRect.getBottom() + 2, 40, 12, juce::Justification::centred);
        }

        // dB labels with color coding
        g.setFont(juce::FontOptions(9.0f));
        
        // Positive dB (boost) - cyan
        g.setColour(juce::Colour(0xff00d9ff));
        g.drawText("+24", spectrumRect.getRight() + 2, spectrumRect.getY() - 6, 24, 12, juce::Justification::centredLeft);
        g.drawText("+12", spectrumRect.getRight() + 2, spectrumRect.getY() + spectrumRect.getHeight() / 4 - 6, 24, 12, juce::Justification::centredLeft);
        
        // Center (0dB) - bright green
        g.setColour(juce::Colour(0xff3aa76d));
        g.drawText("0", spectrumRect.getRight() + 2, spectrumRect.getY() + spectrumRect.getHeight() / 2 - 6, 24, 12, juce::Justification::centredLeft);
        
        // Negative dB (cut) - cyan (uniform with boost)
        g.setColour(juce::Colour(0xff00d9ff));
        g.drawText("-12", spectrumRect.getRight() + 2, spectrumRect.getY() + (3 * spectrumRect.getHeight()) / 4 - 6, 24, 12, juce::Justification::centredLeft);
        g.drawText("-24", spectrumRect.getRight() + 2, spectrumRect.getBottom() - 6, 24, 12, juce::Justification::centredLeft);
    }

    inline void drawResponseCurve(juce::Graphics& g,
                                  const juce::Rectangle<int>& spectrumRect,
                                  const std::array<float, 7>& cutoffs,
                                  const std::array<float, 7>& gains,
                                  float qFactor,
                                  float preGainDb = 0.0f,
                                  float hpfCutoff = 0.0f,
                                  int hpfOrder = 0,
                                  float lpfCutoff = maxFrequency,
                                  int lpfOrder = 0)
    {
        juce::Graphics::ScopedSaveState saveState(g);
        g.reduceClipRegion(spectrumRect);

        juce::Path curve;
        const int points = juce::jmax(128, spectrumRect.getWidth() * 2);

        for (int i = 0; i < points; ++i)
        {
            const float t = (float) i / (float) (points - 1);
            const float freq = std::pow(10.0f, std::log10(minFrequency) + t * (std::log10(maxFrequency) - std::log10(minFrequency)));
            const float totalDb = evaluateResponseDb(cutoffs, gains, qFactor, freq, preGainDb,
                                                     hpfCutoff, hpfOrder, lpfCutoff, lpfOrder);
            const float x = xFromFrequency(spectrumRect, freq);
            const float y = yFromDecibels(spectrumRect, totalDb);

            if (i == 0) curve.startNewSubPath(x, y);
            else        curve.lineTo(x, y);
        }

        // Draw thick glowing effect (multiple strokes for glow)
        for (float i = 8.0f; i > 0.5f; i -= 1.2f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.12f / i));
            g.strokePath(curve, juce::PathStrokeType(2.5f + i));
        }
        
        // Draw main bright curve (cyan)
        g.setColour(juce::Colour(0xff00d9ff));
        g.strokePath(curve, juce::PathStrokeType(2.0f));
        
        // Optional: Add a subtle shadow/reflection below
        juce::Path shadowCurve = curve;
        juce::AffineTransform shadow = juce::AffineTransform::translation(0.0f, 2.0f);
        shadowCurve.applyTransform(shadow);
        
        g.setColour(juce::Colour(0xff3aa76d).withAlpha(0.1f));
        g.strokePath(shadowCurve, juce::PathStrokeType(1.5f));
    }
}
