/*
  ==============================================================================

    EQGraph.cpp - EQ spectrum graph rendering
    Created: 10 Mar 2026
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include "EQGraph.h"

void EQGraph::drawSpectrum(juce::Graphics& g, const juce::Rectangle<int>& spectrumRect)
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
        g.drawText(f[i], x - 20, spectrumRect.getY() - 14, 40, 12, juce::Justification::centred);
    }
}
