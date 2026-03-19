#pragma once

#include <JuceHeader.h>

class CustomKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomKnobLookAndFeel() = default;

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
                         float rotaryStartAngle, float rotaryEndAngle, juce::Slider& slider) override
    {
        const float radius = juce::jmin(width, height) / 2.0f - 4.0f;
        const float centerX = x + width * 0.5f;
        const float centerY = y + height * 0.5f;

        // Draw outer glow (dark ring)
        g.setColour(juce::Colour(0xff0a1520).withAlpha(0.8f));
        g.fillEllipse(centerX - radius - 6.0f, centerY - radius - 6.0f, 
                      (radius + 6.0f) * 2.0f, (radius + 6.0f) * 2.0f);

        // Calculate angles
        const float fullAngle = rotaryEndAngle - rotaryStartAngle;
        const float currentAngle = rotaryStartAngle + (fullAngle * sliderPos);

        // Draw glow effect using paths (multiple strokes for glow)
        for (float i = 3.0f; i > 0.5f; i -= 0.8f)
        {
            juce::Path arcPath;
            const float glowRadius = radius + 2.0f + i;
            arcPath.addCentredArc(centerX, centerY, glowRadius, glowRadius, 0.0f, 
                                  rotaryStartAngle, currentAngle, true);
            
            g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.15f / i));
            g.strokePath(arcPath, juce::PathStrokeType(4.5f + i));
        }

        // Draw main arc (bright cyan)
        {
            juce::Path arcPath;
            const float arcRadius = radius + 2.0f;
            arcPath.addCentredArc(centerX, centerY, arcRadius, arcRadius, 0.0f,
                                  rotaryStartAngle, currentAngle, true);
            
            g.setColour(juce::Colour(0xff00d9ff));
            g.strokePath(arcPath, juce::PathStrokeType(4.5f));
        }

        // Draw background arc (dim arc showing full range)
        {
            juce::Path bgArcPath;
            const float arcRadius = radius + 2.0f;
            bgArcPath.addCentredArc(centerX, centerY, arcRadius, arcRadius, 0.0f,
                                    rotaryStartAngle, rotaryEndAngle, true);
            
            g.setColour(juce::Colour(0xff1a2f4a).withAlpha(0.5f));
            g.strokePath(bgArcPath, juce::PathStrokeType(2.0f));
        }

        // Draw main knob circle with gradient
        {
            juce::ColourGradient grad(juce::Colour(0xff1f3a52), centerX, centerY - radius * 0.7f,
                                     juce::Colour(0xff0f1a28), centerX, centerY + radius * 0.7f, false);
            g.setGradientFill(grad);
            g.fillEllipse(centerX - radius, centerY - radius, radius * 2.0f, radius * 2.0f);
        }

        // Draw inner ring (silver/white)
        g.setColour(juce::Colour(0xff8a9aaa));
        g.drawEllipse(centerX - radius, centerY - radius, radius * 2.0f, radius * 2.0f, 2.0f);

        // Draw pointer triangle at top (cyan)
        const float pointerLength = radius * 0.45f;
        const float pointerWidth = 6.0f;
        
        juce::Path pointer;
        pointer.startNewSubPath(centerX, centerY - radius + 8.0f);
        pointer.lineTo(centerX - pointerWidth / 2.0f, centerY - radius + pointerLength);
        pointer.lineTo(centerX + pointerWidth / 2.0f, centerY - radius + pointerLength);
        pointer.closeSubPath();

        g.setColour(juce::Colour(0xff00d9ff));
        g.fillPath(pointer);
        g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.6f));
        g.strokePath(pointer, juce::PathStrokeType(1.0f));

        // Draw center circle (darker)
        const float centerRadius = radius * 0.5f;
        g.setColour(juce::Colour(0xff0a1520));
        g.fillEllipse(centerX - centerRadius, centerY - centerRadius, 
                      centerRadius * 2.0f, centerRadius * 2.0f);

        g.setColour(juce::Colour(0xff1a3a52));
        g.drawEllipse(centerX - centerRadius, centerY - centerRadius, 
                      centerRadius * 2.0f, centerRadius * 2.0f, 1.5f);
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CustomKnobLookAndFeel)
};
