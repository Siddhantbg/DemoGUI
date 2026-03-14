#include <JuceHeader.h>
#include "HomePage.h"
#include "../Graphs/CompressorGraph.h"
#include "../Controls/CompressorSliders.h"
#include "../Graphs/EQGraph.h"
#include "../Meters/VUMeter.h"
#include "../HighPass.h"
#include "../LowPass.h"
#include "../DelayModule.h"

void HomePageView::notifyStateChanged()
{
    if (!isApplyingLinkedState && onStateChanged)
        onStateChanged();
}

HomePageView::HomePageView()
{
    setupVerticalSlider(gainSlider, -20.0, 20.0, 0.0);
    setupVerticalSlider(delaySlider, 0.0, 500.0, 0.0);
    gainSlider.onValueChange = [this] { repaint(); notifyStateChanged(); };
    delaySlider.onValueChange = [this] { notifyStateChanged(); };
    addAndMakeVisible(gainSlider);
    addAndMakeVisible(delaySlider);

    delayLineBuffer.setSize(1, (int) (demoSampleRate * 2.0));
    delayLineBuffer.clear();

    const juce::StringArray compNamesText { "Threshold", "Ratio", "Knee", "Release", "Attack", "Makeup" };
    const double compDefaults[] = { 0.0, 2.0, 0.0, 0.1, 5.0, 0.0 };
    const double compMins[]     = { -60.0, 1.0, 0.0, 0.0, 0.0, -20.0 };
    const double compMaxs[]     = { 0.0, 20.0, 30.0, 2.0, 100.0, 20.0 };

    for (int i = 0; i < compNamesText.size(); ++i)
    {
        auto* s = compSliders.add(new juce::Slider());
        setupVerticalSlider(*s, compMins[i], compMaxs[i], compDefaults[i]);
        s->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 48, 18);
        s->onValueChange = [this] { repaint(); notifyStateChanged(); };
        addAndMakeVisible(s);

        auto* v = compValueLabels.add(new juce::Label());
        v->setText("BYP", juce::dontSendNotification);
        v->setJustificationType(juce::Justification::centred);
        v->setColour(juce::Label::textColourId, juce::Colours::white);
        v->setFont(juce::FontOptions(11.0f));
        addAndMakeVisible(v);

        auto* n = compNameLabels.add(new juce::Label());
        n->setText(compNamesText[i], juce::dontSendNotification);
        n->setJustificationType(juce::Justification::centred);
        n->setColour(juce::Label::textColourId, juce::Colours::white);
        n->setFont(juce::FontOptions(11.0f));
        addAndMakeVisible(n);
    }

    const juce::StringArray eqFreqText { "20", "100", "250", "1000", "6000", "10000", "14000" };

    for (int i = 0; i < numBands; ++i)
    {
        auto* fader = eqGainFaders.add(new juce::Slider());
        fader->setSliderStyle(juce::Slider::LinearVertical);
        fader->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        fader->setRange(-24.0, 24.0, 0.1);
        fader->setValue(0.0);
        fader->setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
        fader->setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
        fader->setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
        fader->onValueChange = [this, i]
        {
            eqGainValueLabels[i]->setText(juce::String(eqGainFaders[i]->getValue(), 1), juce::dontSendNotification);
            repaint();
            notifyStateChanged();
        };
        addAndMakeVisible(fader);

        auto* gv = eqGainValueLabels.add(new juce::Label());
        gv->setText("0.0", juce::dontSendNotification);
        gv->setJustificationType(juce::Justification::centred);
        gv->setColour(juce::Label::textColourId, juce::Colours::white);
        gv->setColour(juce::Label::backgroundColourId, juce::Colours::black);
        gv->setColour(juce::Label::outlineColourId, juce::Colour(0xff5d6670));
        gv->setFont(juce::FontOptions(11.0f));
        addAndMakeVisible(gv);

        auto* knob = eqFreqKnobs.add(new juce::Slider());
        setupRotaryKnob(*knob, 20.0, 20000.0, eqCutoffs[(size_t) i]);
        knob->setSkewFactorFromMidPoint(1000.0);
        knob->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        knob->onValueChange = [this, i]
        {
            eqCutoffs[(size_t) i] = (float) eqFreqKnobs[i]->getValue();
            repaint();
            notifyStateChanged();
        };
        addAndMakeVisible(knob);

        auto* fv = eqFreqValueLabels.add(new juce::Label());
        fv->setText(eqFreqText[i], juce::dontSendNotification);
        fv->setJustificationType(juce::Justification::centred);
        fv->setColour(juce::Label::textColourId, juce::Colours::white);
        fv->setColour(juce::Label::backgroundColourId, juce::Colours::black);
        fv->setColour(juce::Label::outlineColourId, juce::Colour(0xff5d6670));
        fv->setFont(juce::FontOptions(11.0f));
        addAndMakeVisible(fv);

        auto* byp = eqBypButtons.add(new juce::ToggleButton("BYP"));
        byp->setColour(juce::ToggleButton::textColourId, juce::Colours::white);
        byp->setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffff5f1f));
        byp->onClick = [this] { repaint(); notifyStateChanged(); };
        addAndMakeVisible(byp);
    }

    setupRotaryKnob(eqQKnob, 0.1, 10.0, 1.0);
    eqQKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    eqQKnob.onValueChange = [this]
    {
        eqQValueLabel.setText(juce::String(eqQKnob.getValue(), 4) + "...", juce::dontSendNotification);
        repaint();
        notifyStateChanged();
    };
    addAndMakeVisible(eqQKnob);

    eqQValueLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    eqQValueLabel.setColour(juce::Label::backgroundColourId, juce::Colours::black);
    eqQValueLabel.setColour(juce::Label::outlineColourId, juce::Colour(0xff5d6670));
    eqQValueLabel.setJustificationType(juce::Justification::centred);
    eqQValueLabel.setFont(juce::FontOptions(11.0f));
    addAndMakeVisible(eqQValueLabel);

    eqQBypButton.setColour(juce::ToggleButton::textColourId, juce::Colours::white);
    eqQBypButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffff5f1f));
    eqQBypButton.onClick = [this] { repaint(); notifyStateChanged(); };
    addAndMakeVisible(eqQBypButton);

    eqOnButton.setToggleState(true, juce::dontSendNotification);
    eqOnButton.setColour(juce::ToggleButton::textColourId, juce::Colours::white);
    eqOnButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffff5f1f));
    eqOnButton.onClick = [this] { repaint(); notifyStateChanged(); };
    addAndMakeVisible(eqOnButton);

    bypAllButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2d3740));
    bypAllButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    bypAllButton.onClick = [this]
    {
        eqAllBypassed = !eqAllBypassed;
        for (int i = 0; i < eqBypButtons.size(); ++i)
            eqBypButtons[i]->setToggleState(eqAllBypassed, juce::dontSendNotification);
        eqQBypButton.setToggleState(eqAllBypassed, juce::dontSendNotification);
        repaint();
        notifyStateChanged();
    };
    addAndMakeVisible(bypAllButton);

    Filters::HighPass::initialise(hpfLabel, hpfSlopeBox, hpfFreqSlider);
    Filters::LowPass::initialise(lpfLabel, lpfSlopeSlider, lpfFreqSlider);
    Filters::DelayModule::initialise(outDelayLabel, outDelaySlider);
    outDelaySlider.onValueChange = [this] { notifyStateChanged(); };

    addAndMakeVisible(hpfLabel);
    addAndMakeVisible(hpfSlopeBox);
    addAndMakeVisible(hpfFreqSlider);
    addAndMakeVisible(lpfLabel);
    addAndMakeVisible(lpfSlopeSlider);
    addAndMakeVisible(lpfFreqSlider);
    addAndMakeVisible(outDelayLabel);
    addAndMakeVisible(outDelaySlider);

    setOutputMode(false);
    startTimerHz(30);
}

void HomePageView::timerCallback()
{
    constexpr int blockSize = 256;

    auto* d = delayLineBuffer.getWritePointer(0);
    const int bufferSize = delayLineBuffer.getNumSamples();
    if (bufferSize <= 0)
        return;

    const float gainLinear = (float) juce::Decibels::decibelsToGain(gainSlider.getValue());
    const float delayMs = (float) (outputMode ? outDelaySlider.getValue() : delaySlider.getValue());
    const int delaySamples = juce::jlimit(0, bufferSize - 1, (int) juce::roundToInt(delayMs * (float) demoSampleRate / 1000.0f));

    float sumSq = 0.0f;
    for (int i = 0; i < blockSize; ++i)
    {
        const float in = 0.25f * std::sin((float) signalPhase) + 0.08f * std::sin((float) (signalPhase * 0.31));
        signalPhase += juce::MathConstants<double>::twoPi * 220.0 / demoSampleRate;
        if (signalPhase > juce::MathConstants<double>::twoPi)
            signalPhase -= juce::MathConstants<double>::twoPi;

        const float dry = in * gainLinear;
        const int readPos = (delayWritePos - delaySamples + bufferSize) % bufferSize;
        const float delayed = d[readPos];
        d[delayWritePos] = dry;
        delayWritePos = (delayWritePos + 1) % bufferSize;

        const float out = 0.55f * dry + 0.45f * delayed;
        sumSq += out * out;
    }

    const float rms = std::sqrt(sumSq / (float) blockSize);
    const float norm = juce::jlimit(0.0f, 1.0f, rms * 6.0f);

    for (int i = 0; i < (int) meterLevels.size(); ++i)
    {
        const float target = juce::jlimit(0.0f, 1.0f, norm * (0.92f + 0.02f * (float) i));
        meterLevels[(size_t) i] = 0.85f * meterLevels[(size_t) i] + 0.15f * target;
    }

    repaint();
}

void HomePageView::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff06090e));

    const int W = getWidth();
    const int H = getHeight();
    const int leftW = juce::jmax(140, W * 12 / 100);
    const int graphH = juce::jmax(200, H * 48 / 100);

    for (int m = 0; m < meterRects.size(); ++m)
        VUMeter::drawMeter(g, *meterRects[m], 8 + (m % 4));

    auto spectrumRect = juce::Rectangle<int>(leftW + 12, 10, W - leftW - 50, graphH - 20);
    EQGraph::drawSpectrum(g, spectrumRect);

    std::array<float, 7> gains {};
    const bool eqEnabled = eqOnButton.getToggleState() && !eqAllBypassed;
    for (int i = 0; i < numBands; ++i)
        gains[(size_t) i] = (eqEnabled && !eqBypButtons[i]->getToggleState()) ? (float) eqGainFaders[i]->getValue() : 0.0f;

    const float qVal = (eqEnabled && !eqQBypButton.getToggleState()) ? (float) eqQKnob.getValue() : 1.0f;
    const float preGainDb = (float) gainSlider.getValue();
    EQGraph::drawResponseCurve(g, spectrumRect, eqCutoffs, gains, qVal, preGainDb);

    const int bottomY = graphH;
    const int compGS = juce::jmin(140, (H - graphH) * 45 / 100);
    const int compStartX = outputMode ? (gainSlider.getRight() + 10)
                                      : (delaySlider.getRight() + 10);
    auto compGraphRect = juce::Rectangle<int>(compStartX, bottomY + 4, compGS, compGS);
    CompressorTransferParams params;
    params.thresholdDb = compSliders[0]->getValue();
    params.ratio = compSliders[1]->getValue();
    params.kneeDb = compSliders[2]->getValue();
    CompressorGraph::draw(g, compGraphRect, params);

    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(24.0f));
    g.drawText(channelName, getLocalBounds().removeFromBottom(36).removeFromRight(100),
               juce::Justification::centred);

    g.setFont(juce::FontOptions(12.0f));
    g.drawText("Gain", gainSlider.getBounds().withY(gainSlider.getBottom() + 2).withHeight(16),
               juce::Justification::centred);
    if (!outputMode)
        g.drawText("Delay", delaySlider.getBounds().withY(delaySlider.getBottom() + 2).withHeight(16),
                   juce::Justification::centred);
}

void HomePageView::resized()
{
    const int W = getWidth();
    const int H = getHeight();
    const int leftW = juce::jmax(140, W * 12 / 100);
    const int graphH = juce::jmax(200, H * 48 / 100);
    const int bottomH = H - graphH;

    auto leftPanel = juce::Rectangle<int>(0, 0, leftW, H);
    auto meterSection = leftPanel.removeFromTop(graphH).reduced(16, 12);
    meterRects.clear();
    const int mH = juce::jmax(28, (meterSection.getHeight() - 40) / 6);
    const int mGap = 6;
    for (int i = 0; i < 6; ++i)
    {
        meterRects.add(new juce::Rectangle<int>(
            meterSection.getX(), meterSection.getY() + i * (mH + mGap),
            meterSection.getWidth(), mH));
    }

    auto sliderSection = leftPanel.reduced(16, 8);
    const int sliderH = juce::jmin(sliderSection.getHeight() - 24, 200);
    if (outputMode)
    {
        gainSlider.setBounds(sliderSection.removeFromLeft(60).removeFromTop(sliderH));
        delaySlider.setBounds({});
    }
    else
    {
        gainSlider.setBounds(sliderSection.removeFromLeft(55).removeFromTop(sliderH));
        sliderSection.removeFromLeft(12);
        delaySlider.setBounds(sliderSection.removeFromLeft(55).removeFromTop(sliderH));
    }

    const int bottomY = graphH;
    const int rightW = W - leftW;

    const int compGS = juce::jmin(140, bottomH * 45 / 100);
    const int compStartX = outputMode ? (gainSlider.getRight() + 10)
                                      : (delaySlider.getRight() + 10);
    const int compBlockW = compGS + 4;
    const int compSliderY = bottomY + compGS + 8;
    const int compSliderH = juce::jmax(80, H - compSliderY - 36);
    const int compCount = compSliders.size();
    const int compTotalW = juce::jmin(compBlockW + 200, rightW * 38 / 100);
    const int compColW = compTotalW / juce::jmax(1, compCount);

    for (int i = 0; i < compCount; ++i)
    {
        auto col = juce::Rectangle<int>(compStartX + i * compColW, compSliderY,
                                        compColW, compSliderH).reduced(4, 0);
        compSliders[i]->setBounds(col.removeFromTop(col.getHeight() - 32));
        compValueLabels[i]->setBounds(col.removeFromTop(14));
        compNameLabels[i]->setBounds(col.removeFromTop(14));
    }

    const int eqX = compStartX + compTotalW + 8;
    const int eqW = W - eqX - 4;

    bypAllButton.setBounds(W - 84, bottomY + 4, 76, 24);
    eqOnButton.setBounds(W - 168, bottomY + 4, 80, 24);

    const int reservedFilterH = outputMode ? juce::jmax(140, juce::jmin(180, bottomH * 38 / 100)) : 0;
    const int eqGridY = bottomY + 30;
    const int eqGridH = outputMode ? juce::jmax(170, bottomH - reservedFilterH - 38)
                                   : bottomH - 34;
    const int cols = numBands + 1;
    const int colW = eqW / juce::jmax(1, cols);

    const int faderH = outputMode ? juce::jmax(44, eqGridH * 24 / 100)
                                  : juce::jmax(30, eqGridH * 28 / 100);
    const int knobH = outputMode ? juce::jmax(74, eqGridH * 32 / 100)
                                 : juce::jmax(30, eqGridH * 28 / 100);
    const int labelH = 16;
    const int bypH = 18;

    for (int i = 0; i < numBands; ++i)
    {
        const int cx = eqX + i * colW;
        int cy = eqGridY;

        eqGainFaders[i]->setBounds(juce::Rectangle<int>(cx, cy, colW, faderH).withSizeKeepingCentre(14, faderH - 4));
        cy += faderH;
        eqGainValueLabels[i]->setBounds(cx + 2, cy, colW - 4, labelH);
        cy += labelH + 2;
        eqFreqKnobs[i]->setBounds(cx + 2, cy, colW - 4, knobH);
        cy += knobH;
        eqFreqValueLabels[i]->setBounds(cx + 2, cy, colW - 4, labelH);
        cy += labelH + 2;
        eqBypButtons[i]->setBounds(cx, cy, colW, bypH);
    }

    {
        const int cx = eqX + numBands * colW;
        int cy = eqGridY + faderH + labelH + 2;
        eqQKnob.setBounds(cx + 2, cy, colW - 4, knobH);
        cy += knobH;
        eqQValueLabel.setBounds(cx + 2, cy, colW - 4, labelH);
        cy += labelH + 2;
        eqQBypButton.setBounds(cx, cy, colW, bypH);
    }

    if (outputMode)
    {
        auto filterArea = juce::Rectangle<int>(eqX, bottomY + bottomH - reservedFilterH,
                                               eqW, reservedFilterH - 8).reduced(8, 4);

        const int titleH = 26;
        const int dropH = 30;
        const int bottomPad = 6;
        const int knobAreaH = juce::jmax(96, filterArea.getHeight() - titleH - dropH - bottomPad);
        auto knobArea = filterArea.removeFromTop(knobAreaH);
        filterArea.removeFromTop(4);
        auto dropArea = filterArea.removeFromTop(dropH);

        const int columnGap = 20;
        const int columnW = (knobArea.getWidth() - 2 * columnGap) / 3;

        auto hpfCol = juce::Rectangle<int>(knobArea.getX(), knobArea.getY(), columnW, knobArea.getHeight());
        auto lpfCol = juce::Rectangle<int>(hpfCol.getRight() + columnGap, knobArea.getY(), columnW, knobArea.getHeight());
        auto delayCol = juce::Rectangle<int>(lpfCol.getRight() + columnGap, knobArea.getY(), columnW, knobArea.getHeight());

        hpfLabel.setBounds(hpfCol.removeFromTop(titleH));
        lpfLabel.setBounds(lpfCol.removeFromTop(titleH));
        outDelayLabel.setBounds(delayCol.removeFromTop(titleH));

        lpfSlopeSlider.setBounds(hpfCol.reduced(18, 0));
        lpfFreqSlider.setBounds(lpfCol.reduced(18, 0));
        outDelaySlider.setBounds(delayCol.reduced(18, 0));

        const int dropWidth = juce::jmin(180, columnW - 12);
        hpfSlopeBox.setBounds(hpfLabel.getX() + (columnW - dropWidth) / 2,
                              dropArea.getY(),
                              dropWidth,
                              dropH);

        hpfFreqSlider.setBounds({});
    }
}

void HomePageView::setChannelName(const juce::String& name)
{
    channelName = name;
    repaint();
}

void HomePageView::setOutputMode(bool isOutput)
{
    outputMode = isOutput;
    delaySlider.setVisible(!outputMode);

    hpfLabel.setVisible(outputMode);
    hpfSlopeBox.setVisible(outputMode);
    hpfFreqSlider.setVisible(false);
    lpfLabel.setVisible(outputMode);
    lpfSlopeSlider.setVisible(outputMode);
    lpfFreqSlider.setVisible(outputMode);
    outDelayLabel.setVisible(outputMode);
    outDelaySlider.setVisible(outputMode);

    resized();
    repaint();
}

void HomePageView::setupVerticalSlider(juce::Slider& s, double min, double max, double val)
{
    s.setSliderStyle(juce::Slider::LinearVertical);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 46, 18);
    s.setRange(min, max, 0.1);
    s.setValue(val);
    s.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
    s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
    s.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff111827));
    s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
}

void HomePageView::setupRotaryKnob(juce::Slider& s, double min, double max, double val)
{
    s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 56, 20);
    s.setRange(min, max, 0.01);
    s.setValue(val);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5f1f));
    s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff5f1f));
    s.setColour(juce::Slider::trackColourId, juce::Colour(0xff293241));
    s.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f1720));
    s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::black);
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff5d6670));
}

HomePageView::LinkState HomePageView::getLinkState() const
{
    LinkState s;

    s.gainValue = (float) gainSlider.getValue();
    s.inputDelayValue = (float) delaySlider.getValue();
    s.outputDelayValue = (float) outDelaySlider.getValue();

    for (int i = 0; i < juce::jmin(6, compSliders.size()); ++i)
        s.compValues[(size_t) i] = (float) compSliders[i]->getValue();

    for (int i = 0; i < numBands; ++i)
    {
        s.eqGains[(size_t) i] = (float) eqGainFaders[i]->getValue();
        s.eqFreqs[(size_t) i] = (float) eqFreqKnobs[i]->getValue();
        s.eqBypassed[(size_t) i] = eqBypButtons[i]->getToggleState();
    }

    s.qValue = (float) eqQKnob.getValue();
    s.qBypassed = eqQBypButton.getToggleState();
    s.eqOn = eqOnButton.getToggleState();
    s.eqAllBypassed = eqAllBypassed;
    return s;
}

void HomePageView::applyLinkState(const LinkState& s)
{
    isApplyingLinkedState = true;

    gainSlider.setValue(s.gainValue, juce::dontSendNotification);
    delaySlider.setValue(s.inputDelayValue, juce::dontSendNotification);
    outDelaySlider.setValue(s.outputDelayValue, juce::dontSendNotification);

    for (int i = 0; i < juce::jmin(6, compSliders.size()); ++i)
        compSliders[i]->setValue(s.compValues[(size_t) i], juce::dontSendNotification);

    for (int i = 0; i < numBands; ++i)
    {
        eqGainFaders[i]->setValue(s.eqGains[(size_t) i], juce::dontSendNotification);
        eqFreqKnobs[i]->setValue(s.eqFreqs[(size_t) i], juce::dontSendNotification);
        eqCutoffs[(size_t) i] = s.eqFreqs[(size_t) i];
        eqBypButtons[i]->setToggleState(s.eqBypassed[(size_t) i], juce::dontSendNotification);
        eqGainValueLabels[i]->setText(juce::String(s.eqGains[(size_t) i], 1), juce::dontSendNotification);
        eqFreqValueLabels[i]->setText(juce::String((int) s.eqFreqs[(size_t) i]), juce::dontSendNotification);
    }

    eqQKnob.setValue(s.qValue, juce::dontSendNotification);
    eqQValueLabel.setText(juce::String(s.qValue, 4) + "...", juce::dontSendNotification);
    eqQBypButton.setToggleState(s.qBypassed, juce::dontSendNotification);
    eqOnButton.setToggleState(s.eqOn, juce::dontSendNotification);
    eqAllBypassed = s.eqAllBypassed;

    isApplyingLinkedState = false;
    repaint();
}

