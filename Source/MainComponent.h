#pragma once

#include <JuceHeader.h>
#include "Components/ButtonComponent.h"
#include "Pages/HomePage.h"
#include <array>
#include <atomic>

class MainComponent  : public juce::Component,
                       private juce::AudioIODeviceCallback,
                       private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    enum class Tab
    {
        overview,
        in1,
        in2,
        out1,
        out2,
        out3,
        out4
    };

    juce::OwnedArray<ButtonComponent> tabs;
    std::unique_ptr<juce::ComboBox> topMenu;
    std::unique_ptr<juce::ComboBox> comPortMenu;

    std::unique_ptr<HomePageView> in1Page;
    std::unique_ptr<HomePageView> in2Page;
    std::unique_ptr<HomePageView> out1Page;
    std::unique_ptr<HomePageView> out2Page;
    std::unique_ptr<HomePageView> out3Page;
    std::unique_ptr<HomePageView> out4Page;

    juce::Label placeholderLabel;

    juce::Label linkLabel { {}, "Link" };
    juce::ToggleButton linkIn1Button { "In1" };
    juce::ToggleButton linkIn2Button { "In2" };
    juce::ToggleButton linkOut1Button { "Out1" };
    juce::ToggleButton linkOut2Button { "Out2" };
    juce::ToggleButton linkOut3Button { "Out3" };
    juce::ToggleButton linkOut4Button { "Out4" };

    bool isSyncingLinks { false };

    Tab selectedTab { Tab::in1 };

    void createTabs();
    void selectTab(Tab tab);
    void updateTabStates();

    void handleInputLinkChange(HomePageView* source);
    void handleOutputLinkChange(HomePageView* source);

    juce::AudioDeviceManager audioDeviceManager;
    std::array<std::atomic<float>, 6> meterSource {};

    void audioDeviceIOCallbackWithContext (const float* const* inputChannelData, int numInputChannels,
                                           float* const* outputChannelData, int numOutputChannels, int numSamples,
                                           const juce::AudioIODeviceCallbackContext& context) override;
    void audioDeviceAboutToStart (juce::AudioIODevice* device) override;
    void audioDeviceStopped() override;

    void timerCallback() override;
    void refreshComPortList();
    juce::StringArray getConnectedComPorts() const;
    juce::StringArray getConnectedUsbDevices() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
