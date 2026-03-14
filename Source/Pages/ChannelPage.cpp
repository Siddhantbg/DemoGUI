/*
  ==============================================================================

    ChannelPage.cpp
    Created: 9 Mar 2026 3:43:07pm
    Author:  Siddhant Bhagat

  ==============================================================================
*/

#include <JuceHeader.h>
#include "ChannelPage.h"
#include "../Graphs/CompressorGraph.h"
#include "../Controls/CompressorSliders.h"
#include "../Graphs/EQGraph.h"
#include "../Meters/VUMeter.h"
#include "../Filters/HighPass.h"
#include "../Filters/LowPass.h"
#include "../Filters/DelayModule.h"

//==============================================================================
ChannelPage::ChannelPage()
{
    setupVerticalSlider(gainSlider, -20.0, 20.0, 0.0);
    setupVerticalSlider(delaySlider, 0.0, 100.0, 0.0);
    addAndMakeVisible(gainSlider);
    addAndMakeVisible(delaySlider);

    const juce::StringArray compNamesText { "Threshold", "Ratio", "Knee", "Release", "Attack", "Makeup" };
    const juce::StringArray eqFreqText { "20", "100", "250", "1000", "6000", "10000", "14000" };

    for (int i = 0; i < compNamesText.size(); ++i)
    {
        auto* s = compSliders.add(new juce::Slider());
        setupVerticalSlider(*s, -20.0, 20.0, 0.0);
        s->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 48, 18);
        addAndMakeVisible(s);

        auto* n = compNames.add(new juce::Label());
        n->setText(compNamesText[i], juce::dontSendNotification);
        n->setJustificationType(juce::Justification::centred);
        n->setColour(juce::Label::textColourId, juce::Colours::white);
        n->setFont(juce::FontOptions(12.0f));
        addAndMakeVisible(n);

        auto* v = compValues.add(new juce::Label());
        v->setText("BYP", juce::dontSendNotification);
        v->setJustificationType(juce::Justification::centred);
        v->setColour(juce::Label::textColourId, juce::Colours::white);
        v->setFont(juce::FontOptions(12.0f));
        addAndMakeVisible(v);
    }

    for (int i = 0; i < eqFreqText.size(); ++i)
    {
        auto* s = eqGainSliders.add(new juce::Slider());
        s->setSliderStyle(juce::Slider::RotaryVerticalDrag);
        s->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 56, 20);
        s->setRange(-24.0, 24.0, 0.1);
        s->setValue(0.0);
        s->setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5f1f));
        s->setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
        s->setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
        s->setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
        s->setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
        s->setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
        s->setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
        addAndMakeVisible(s);

        auto* f = eqFreqLabels.add(new juce::Label());
        f->setText(eqFreqText[i], juce::dontSendNotification);
        f->setJustificationType(juce::Justification::centred);
        f->setColour(juce::Label::textColourId, juce::Colours::white);
        f->setFont(juce::FontOptions(12.0f));
        addAndMakeVisible(f);

        auto* v = eqValueLabels.add(new juce::Label());
        v->setText("BYP", juce::dontSendNotification);
        v->setJustificationType(juce::Justification::centred);
        v->setColour(juce::Label::textColourId, juce::Colours::white);
        v->setFont(juce::FontOptions(12.0f));
        addAndMakeVisible(v);

        auto* b = eqBypButtons.add(new juce::ToggleButton(""));
        b->setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffff5f1f));
        addAndMakeVisible(b);
    }

    CompressorSliders::configureThresholdRatioKnee(compSliders, [this] { repaint(); });

    eqOnButton.setToggleState(true, juce::dontSendNotification);
    eqOnButton.setColour(juce::ToggleButton::textColourId, juce::Colours::white);
    eqOnButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffff5f1f));
    addAndMakeVisible(eqOnButton);

    bypAllButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2d3740));
    bypAllButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    addAndMakeVisible(bypAllButton);

    Filters::HighPass::initialise(hpfLabel, hpfSlopeBox, hpfFreqSlider);
    Filters::LowPass::initialise(lpfLabel, lpfSlopeSlider, lpfFreqSlider);
    Filters::DelayModule::initialise(outDelayLabel, outDelaySlider);

    addAndMakeVisible(hpfLabel);
    addAndMakeVisible(hpfSlopeBox);
    addAndMakeVisible(hpfFreqSlider);

    addAndMakeVisible(lpfLabel);
    addAndMakeVisible(lpfSlopeSlider);
    addAndMakeVisible(lpfFreqSlider);

    addAndMakeVisible(outDelayLabel);
    addAndMakeVisible(outDelaySlider);

    setOutputMode(false);
}

void ChannelPage::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff06090e));

    auto area = getLocalBounds().reduced(8);
    area.removeFromLeft(220);
    auto rightArea = area;

    for (int m = 0; m < meterRects.size(); ++m)
    {
        const auto meter = *meterRects[m];
        const int active = 8 + (m % 4);
        VUMeter::drawMeter(g, meter, active);
    }

    auto spectrumRect = rightArea.removeFromTop(340).reduced(20, 18);
    EQGraph::drawSpectrum(g, spectrumRect);

    auto lower = rightArea.reduced(12, 0);
    auto bottomSection = lower.removeFromBottom(185);
    auto curveRect = bottomSection.removeFromLeft(165).reduced(12, 14);

    CompressorTransferParams params;
    params.thresholdDb = compSliders[0]->getValue();
    params.ratio = compSliders[1]->getValue();
    params.kneeDb = compSliders[2]->getValue();
    CompressorGraph::draw(g, curveRect, params);

    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(28.0f));
    g.drawText(channelName, getLocalBounds().removeFromBottom(56).removeFromRight(120), juce::Justification::centred);

    g.setFont(juce::FontOptions(13.0f));
    g.drawText("Gain",  gainSlider.getBounds().withY(gainSlider.getBottom()  + 2).withHeight(16), juce::Justification::centred);
    g.drawText("Delay", delaySlider.getBounds().withY(delaySlider.getBottom() + 2).withHeight(16), juce::Justification::centred);
}

void ChannelPage::resized()
{
    auto area = getLocalBounds().reduced(8);
    auto leftArea = area.removeFromLeft(220);
    auto rightArea = area;

    meterRects.clear();

    // 6 meters — full original size
    auto meterStack = leftArea.removeFromTop(360).reduced(16, 16);
    const int meterCount = 6;
    const int meterHeight = 42;
    const int meterGap = 10;

    for (int i = 0; i < meterCount; ++i)
    {
        auto* r = meterRects.add(new juce::Rectangle<int>(
            meterStack.getX(),
            meterStack.getY() + i * (meterHeight + meterGap),
            meterStack.getWidth(),
            meterHeight));
        juce::ignoreUnused(r);
    }

    // Gain + Delay sliders below meters
    auto bottomLeft = leftArea.reduced(16, 10);
    gainSlider.setBounds(bottomLeft.removeFromLeft(80).removeFromTop(190));
    bottomLeft.removeFromLeft(20);
    delaySlider.setBounds(bottomLeft.removeFromLeft(80).removeFromTop(190));

    // Consume spectrum area (paint draws it at 340px)
    rightArea.removeFromTop(340);

    auto lower = rightArea.reduced(12, 0);

    // Reserve bottom 185px for comp curve + comp sliders (+ output controls)
    auto bottomSection = lower.removeFromBottom(185);
    auto eqArea = lower; // what remains above is the EQ section

    // ── EQ section ──────────────────────────────────────────────────────────
    auto eqTop = eqArea.removeFromTop(30);
    bypAllButton.setBounds(eqTop.removeFromRight(88).reduced(2));
    eqOnButton.setBounds(eqTop.removeFromRight(90).reduced(2));

    auto eqKnobArea = eqArea.removeFromRight(eqArea.getWidth() - 280).reduced(0, 6);
    const int eqCount = eqGainSliders.size();
    const int eqSlot = eqKnobArea.getWidth() / juce::jmax(1, eqCount);

    for (int i = 0; i < eqCount; ++i)
    {
        auto slot = juce::Rectangle<int>(eqKnobArea.getX() + i * eqSlot, eqKnobArea.getY(), eqSlot, eqKnobArea.getHeight()).reduced(4);
        eqGainSliders[i]->setBounds(slot.removeFromTop(95));
        eqFreqLabels[i]->setBounds(slot.removeFromTop(16));
        eqBypButtons[i]->setBounds(slot.removeFromTop(16).removeFromLeft(22));
        eqValueLabels[i]->setBounds(slot.removeFromTop(16));
    }

    // ── Bottom section: curve box + comp sliders (+ HPF/LPF/Delay) ──────────
    // Curve box occupies leftmost 165px (paint draws it there)
    bottomSection.removeFromLeft(165);

    if (outputMode)
    {
        auto outArea = bottomSection.removeFromRight(380).reduced(4, 6);
        const int secW = outArea.getWidth() / 3;

        auto hpfSection = outArea.removeFromLeft(secW).reduced(4);
        Filters::HighPass::layout(hpfSection, hpfLabel, hpfSlopeBox, hpfFreqSlider);

        auto lpfSection = outArea.removeFromLeft(secW).reduced(4);
        Filters::LowPass::layout(lpfSection, lpfLabel, lpfSlopeSlider, lpfFreqSlider);

        auto dSection = outArea.reduced(4);
        Filters::DelayModule::layout(dSection, outDelayLabel, outDelaySlider);
    }

    // Comp sliders fill whatever width remains in bottomSection
    auto compArea = bottomSection.withTrimmedTop(28);
    const int compCount = compSliders.size();
    const int compSlot = compArea.getWidth() / juce::jmax(1, compCount);

    for (int i = 0; i < compCount; ++i)
    {
        auto slot = juce::Rectangle<int>(compArea.getX() + i * compSlot, compArea.getY(), compSlot, compArea.getHeight()).reduced(8, 2);
        compSliders[i]->setBounds(slot.removeFromTop(120));
        compValues[i]->setBounds(slot.removeFromTop(16));
        compNames[i]->setBounds(slot.removeFromTop(18));
    }
}

void ChannelPage::setChannelName(const juce::String& name)
{
    channelName = name;
    repaint();
}

void ChannelPage::setOutputMode(bool isOutput)
{
    outputMode = isOutput;

    hpfLabel.setVisible(outputMode);
    hpfSlopeBox.setVisible(outputMode);
    hpfFreqSlider.setVisible(outputMode);

    lpfLabel.setVisible(outputMode);
    lpfSlopeSlider.setVisible(outputMode);
    lpfFreqSlider.setVisible(outputMode);

    outDelayLabel.setVisible(outputMode);
    outDelaySlider.setVisible(outputMode);

    repaint();
}

void ChannelPage::setupVerticalSlider(juce::Slider& slider, double min, double max, double value)
{
    slider.setSliderStyle(juce::Slider::LinearVertical);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 46, 18);
    slider.setRange(min, max, 0.1);
    slider.setValue(value);
    slider.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
    slider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff111827));
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
}

void ChannelPage::setupOutputKnob(juce::Slider& slider, double min, double max, double value)
{
    slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 56, 20);
    slider.setRange(min, max, 0.1);
    slider.setValue(value);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5f1f));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
    slider.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
    slider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
}
