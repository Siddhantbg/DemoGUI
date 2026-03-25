#pragma once

#include <JuceHeader.h>

class CustomSliderLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomSliderLookAndFeel() = default;

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                         float sliderPos, float minSliderPos, float maxSliderPos,
                         const juce::Slider::SliderStyle style, juce::Slider& slider) override
    {
        if (style == juce::Slider::LinearVertical)
        {
            drawVerticalSlider(g, x, y, width, height, sliderPos, minSliderPos, maxSliderPos, slider);
        }
        else if (style == juce::Slider::LinearHorizontal)
        {
            drawHorizontalSlider(g, x, y, width, height, sliderPos, minSliderPos, maxSliderPos, slider);
        }
    }

private:
    void drawVerticalSlider(juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float minSliderPos, float maxSliderPos,
                           juce::Slider& slider)
    {
        const float trackWidth = 4.0f;
        const float trackX = x + width * 0.5f - trackWidth * 0.5f;
        
        // Draw background track (dark)
        g.setColour(juce::Colour(0xff1a2f4a).withAlpha(0.7f));
        g.fillRect(trackX, (float)y, trackWidth, (float)height);
        
        // Draw filled portion (cyan glow)
        const float filledHeight = height - (sliderPos - y);
        if (filledHeight > 0)
        {
            // Glow effect for filled portion
            for (float i = 3.0f; i > 0.5f; i -= 0.8f)
            {
                g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.1f / i));
                g.fillRect(trackX - i, y + (sliderPos - y), trackWidth + i * 2.0f, filledHeight);
            }
            
            // Main filled track (bright cyan)
            g.setColour(juce::Colour(0xff00d9ff));
            g.fillRect(trackX, y + (sliderPos - y), trackWidth, filledHeight);
        }
        
        // Draw thumb (cyan circle with glow)
        const float thumbRadius = 7.0f;
        const float thumbX = x + width * 0.5f;
        const float thumbY = sliderPos;
        
        // Thumb glow effect
        for (float i = 4.0f; i > 0.5f; i -= 1.0f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.12f / i));
            g.fillEllipse(thumbX - thumbRadius - i, thumbY - thumbRadius - i,
                         (thumbRadius + i) * 2.0f, (thumbRadius + i) * 2.0f);
        }
        
        // Main thumb
        g.setColour(juce::Colour(0xff00d9ff));
        g.fillEllipse(thumbX - thumbRadius, thumbY - thumbRadius,
                     thumbRadius * 2.0f, thumbRadius * 2.0f);
        
        // Thumb outline
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.8f));
        g.drawEllipse(thumbX - thumbRadius, thumbY - thumbRadius,
                     thumbRadius * 2.0f, thumbRadius * 2.0f, 1.5f);
    }

    void drawHorizontalSlider(juce::Graphics& g, int x, int y, int width, int height,
                             float sliderPos, float minSliderPos, float maxSliderPos,
                             juce::Slider& slider)
    {
        const float trackHeight = 6.0f;
        const float trackY = y + height * 0.5f - trackHeight * 0.5f;
        
        // Draw background track
        g.setColour(juce::Colour(0xff1a2f4a).withAlpha(0.7f));
        g.fillRect((float)x, trackY, (float)width, trackHeight);
        
        // Draw filled portion from left to current position
        const float filledWidth = sliderPos - x;
        if (filledWidth > 0)
        {
            // Glow effect
            for (float i = 3.0f; i > 0.5f; i -= 0.8f)
            {
                g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.1f / i));
                g.fillRect((float)x, trackY - i, filledWidth, trackHeight + i * 2.0f);
            }
            
            // Main fill
            g.setColour(juce::Colour(0xff00d9ff));
            g.fillRect((float)x, trackY, filledWidth, trackHeight);
        }
        
        // Draw thumb
        const float thumbRadius = 8.0f;
        const float thumbX = sliderPos;
        const float thumbY = y + height * 0.5f;
        
        // Thumb glow
        for (float i = 4.0f; i > 0.5f; i -= 1.0f)
        {
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.12f / i));
            g.fillEllipse(thumbX - thumbRadius - i, thumbY - thumbRadius - i,
                         (thumbRadius + i) * 2.0f, (thumbRadius + i) * 2.0f);
        }
        
        // Main thumb
        g.setColour(juce::Colour(0xff00d9ff));
        g.fillEllipse(thumbX - thumbRadius, thumbY - thumbRadius,
                     thumbRadius * 2.0f, thumbRadius * 2.0f);
        
        // Thumb outline
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.8f));
        g.drawEllipse(thumbX - thumbRadius, thumbY - thumbRadius,
                     thumbRadius * 2.0f, thumbRadius * 2.0f, 1.5f);
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CustomSliderLookAndFeel)
};
