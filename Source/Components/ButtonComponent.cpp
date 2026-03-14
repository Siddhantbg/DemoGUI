/*
  ==============================================================================

    ButtonComponent.cpp
    Created: 9 Mar 2026 3:42:52pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include <JuceHeader.h>
#include "ButtonComponent.h"

//==============================================================================
ButtonComponent::ButtonComponent()
{
    addAndMakeVisible(button);

    button.setClickingTogglesState(false);
    button.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2d3740));
    button.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff3f4a54));
    button.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    button.setColour(juce::TextButton::textColourOnId, juce::Colours::white);

    button.onClick = [this]
    {
        if (onClick)
            onClick();
    };
}

void ButtonComponent::resized()
{
    button.setBounds(getLocalBounds());
}

void ButtonComponent::setText(const juce::String& text)
{
    button.setButtonText(text);
}

void ButtonComponent::setActive(bool isActive)
{
    button.setToggleState(isActive, juce::dontSendNotification);
    button.setColour(juce::TextButton::buttonColourId,
                     isActive ? juce::Colour(0xff3f4a54) : juce::Colour(0xff2d3740));
}
