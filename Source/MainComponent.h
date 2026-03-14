#pragma once

#include <JuceHeader.h>
#include "Components/ButtonComponent.h"
#include "Pages/HomePage.h"

class MainComponent  : public juce::Component
{
public:
    MainComponent();
    ~MainComponent() override = default;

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

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
