/*
  ==============================================================================

    ChannelPage.h - Single channel UI page (input/output)
    Created: 10 Mar 2026
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class ChannelPage : public juce::Component
{
public:
    ChannelPage();

    void paint(juce::Graphics&) override;
    void resized() override;

    void setChannelName(const juce::String& name);
    void setOutputMode(bool isOutput);

private:
    juce::String channelName { "In 1" };
    bool outputMode { false };

    juce::Slider gainSlider;
    juce::Slider delaySlider;

    juce::OwnedArray<juce::Slider> compSliders;
    juce::OwnedArray<juce::Label> compNames;
    juce::OwnedArray<juce::Label> compValues;

    juce::OwnedArray<juce::Slider> eqGainSliders;
    juce::OwnedArray<juce::Label> eqFreqLabels;
    juce::OwnedArray<juce::Label> eqValueLabels;
    juce::OwnedArray<juce::ToggleButton> eqBypButtons;

    juce::ToggleButton eqOnButton { "EQ ON" };
    juce::TextButton bypAllButton { "BYP All" };

    juce::OwnedArray<juce::Rectangle<int>> meterRects;

    juce::Label hpfLabel { {}, "HPF" };
    juce::ComboBox hpfSlopeBox;
    juce::Slider hpfFreqSlider;

    juce::Label lpfLabel { {}, "LPF" };
    juce::Slider lpfSlopeSlider;
    juce::Slider lpfFreqSlider;

    juce::Label outDelayLabel { {}, "Delay" };
    juce::Slider outDelaySlider;

    void setupVerticalSlider(juce::Slider& slider, double min, double max, double value);
    void setupOutputKnob(juce::Slider& slider, double min, double max, double value);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChannelPage)
};
