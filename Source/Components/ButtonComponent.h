/*
  ==============================================================================

    ButtonComponent.h
    Created: 9 Mar 2026 3:42:52pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class ButtonComponent  : public juce::Component
{
public:
    ButtonComponent();

    void resized() override;

    void setText(const juce::String& text);
    void setActive(bool isActive);

    std::function<void()> onClick;

private:
    juce::TextButton button;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonComponent)
};
