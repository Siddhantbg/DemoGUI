#pragma once

#include <JuceHeader.h>
#include <array>

class HomePageView : public juce::Component,
                     private juce::Timer
{
public:
    struct LinkState
    {
        float gainValue { 0.0f };
        float inputDelayValue { 0.0f };
        float outputDelayValue { 0.0f };
        std::array<float, 6> compValues {};
        std::array<float, 7> eqGains {};
        std::array<float, 7> eqFreqs {};
        std::array<bool, 7> eqBypassed {};
        float qValue { 1.0f };
        bool qBypassed { false };
        bool eqOn { true };
        bool eqAllBypassed { false };
    };

    HomePageView();
    void paint(juce::Graphics&) override;
    void resized() override;
    void setChannelName(const juce::String& name);
    void setOutputMode(bool isOutput);

    LinkState getLinkState() const;
    void applyLinkState(const LinkState& state);

    std::function<void()> onStateChanged;

private:
    static constexpr int numBands = 7;
    juce::String channelName { "In 1" };
    bool outputMode { false };
    bool isApplyingLinkedState { false };

    juce::Slider gainSlider;
    juce::Slider delaySlider;
    juce::OwnedArray<juce::Rectangle<int>> meterRects;

    std::array<float, 6> meterLevels { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    juce::AudioBuffer<float> delayLineBuffer;
    int delayWritePos { 0 };
    double signalPhase { 0.0 };
    double demoSampleRate { 48000.0 };

    juce::OwnedArray<juce::Slider> compSliders;
    juce::OwnedArray<juce::Label> compValueLabels;
    juce::OwnedArray<juce::Label> compNameLabels;

    juce::OwnedArray<juce::Slider> eqGainFaders;
    juce::OwnedArray<juce::Label> eqGainValueLabels;
    juce::OwnedArray<juce::Slider> eqFreqKnobs;
    juce::OwnedArray<juce::Label> eqFreqValueLabels;
    juce::OwnedArray<juce::ToggleButton> eqBypButtons;

    juce::Slider eqQKnob;
    juce::Label eqQValueLabel { {}, "1.0000..." };
    juce::ToggleButton eqQBypButton { "BYP Q" };

    juce::ToggleButton eqOnButton { "EQ ON" };
    juce::TextButton bypAllButton { "BYP All" };
    bool eqAllBypassed { false };

    std::array<float, numBands> eqCutoffs { 20.0f, 100.0f, 250.0f, 1000.0f, 6000.0f, 10000.0f, 14000.0f };

    juce::Label hpfLabel { {}, "HPF" };
    juce::ComboBox hpfSlopeBox;
    juce::Slider hpfFreqSlider;

    juce::Label lpfLabel { {}, "LPF" };
    juce::Slider lpfSlopeSlider;
    juce::Slider lpfFreqSlider;

    juce::Label outDelayLabel { {}, "Delay" };
    juce::Slider outDelaySlider;

    void setupVerticalSlider(juce::Slider& s, double min, double max, double val);
    void setupRotaryKnob(juce::Slider& s, double min, double max, double val);
    void notifyStateChanged();

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HomePageView)
};
