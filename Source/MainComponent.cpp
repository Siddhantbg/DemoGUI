#include "MainComponent.h"
#include "Pages/HomePage.h"

#if JUCE_WINDOWS
 #include <windows.h>
 #include <setupapi.h>
 #include <devguid.h>
 #include <regstr.h>
 #pragma comment(lib, "Setupapi.lib")
#endif

#include <set>

//==============================================================================
MainComponent::MainComponent()
{
    setSize(1280, 720);

    in1Page = std::make_unique<HomePageView>();
    in1Page->setChannelName("In 1");
    in1Page->setOutputMode(false);
    in1Page->onStateChanged = [this] { handleInputLinkChange(in1Page.get()); };
    addAndMakeVisible(*in1Page);

    in2Page = std::make_unique<HomePageView>();
    in2Page->setChannelName("In 2");
    in2Page->setOutputMode(false);
    in2Page->onStateChanged = [this] { handleInputLinkChange(in2Page.get()); };
    addAndMakeVisible(*in2Page);

    out1Page = std::make_unique<HomePageView>();
    out1Page->setChannelName("Out 1");
    out1Page->setOutputMode(true);
    out1Page->onStateChanged = [this] { handleOutputLinkChange(out1Page.get()); };
    addAndMakeVisible(*out1Page);

    out2Page = std::make_unique<HomePageView>();
    out2Page->setChannelName("Out 2");
    out2Page->setOutputMode(true);
    out2Page->onStateChanged = [this] { handleOutputLinkChange(out2Page.get()); };
    addAndMakeVisible(*out2Page);

    out3Page = std::make_unique<HomePageView>();
    out3Page->setChannelName("Out 3");
    out3Page->setOutputMode(true);
    out3Page->onStateChanged = [this] { handleOutputLinkChange(out3Page.get()); };
    addAndMakeVisible(*out3Page);

    out4Page = std::make_unique<HomePageView>();
    out4Page->setChannelName("Out 4");
    out4Page->setOutputMode(true);
    out4Page->onStateChanged = [this] { handleOutputLinkChange(out4Page.get()); };
    addAndMakeVisible(*out4Page);

    topMenu = std::make_unique<juce::ComboBox>();
    topMenu->addItem("Preset A", 1);
    topMenu->addItem("Preset B", 2);
    topMenu->setSelectedId(1);
    topMenu->setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff26323d));
    topMenu->setColour(juce::ComboBox::textColourId, juce::Colours::white);
    topMenu->setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff5d6670));
    addAndMakeVisible(*topMenu);

    comPortMenu = std::make_unique<juce::ComboBox>();
    comPortMenu->setTextWhenNothingSelected("COM / USB Devices");
    comPortMenu->setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff26323d));
    comPortMenu->setColour(juce::ComboBox::textColourId, juce::Colours::white);
    comPortMenu->setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff5d6670));
    addAndMakeVisible(*comPortMenu);

    linkLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.75f));
    linkLabel.setJustificationType(juce::Justification::centredLeft);
    linkLabel.setFont(juce::FontOptions(12.0f));
    addAndMakeVisible(linkLabel);

    auto setupLinkButton = [this](juce::ToggleButton& b)
    {
        b.setColour(juce::ToggleButton::textColourId, juce::Colours::white);
        b.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffff5f1f));
        addAndMakeVisible(b);
    };

    setupLinkButton(linkIn1Button);
    setupLinkButton(linkIn2Button);
    setupLinkButton(linkOut1Button);
    setupLinkButton(linkOut2Button);
    setupLinkButton(linkOut3Button);
    setupLinkButton(linkOut4Button);

    auto syncInputsNow = [this]
    {
        if (isSyncingLinks)
            return;

        std::vector<HomePageView*> selected;
        if (linkIn1Button.getToggleState() && in1Page) selected.push_back(in1Page.get());
        if (linkIn2Button.getToggleState() && in2Page) selected.push_back(in2Page.get());

        if (selected.size() < 2)
            return;

        HomePageView* source = selected.front();
        if (selectedTab == Tab::in1 && linkIn1Button.getToggleState()) source = in1Page.get();
        if (selectedTab == Tab::in2 && linkIn2Button.getToggleState()) source = in2Page.get();

        const auto state = source->getLinkState();
        isSyncingLinks = true;
        for (auto* page : selected)
            if (page != source) page->applyLinkState(state);
        isSyncingLinks = false;
    };

    auto syncOutputsNow = [this]
    {
        std::vector<HomePageView*> selected;
        if (linkOut1Button.getToggleState() && out1Page) selected.push_back(out1Page.get());
        if (linkOut2Button.getToggleState() && out2Page) selected.push_back(out2Page.get());
        if (linkOut3Button.getToggleState() && out3Page) selected.push_back(out3Page.get());
        if (linkOut4Button.getToggleState() && out4Page) selected.push_back(out4Page.get());

        if (selected.size() < 2)
            return;

        HomePageView* source = selected.front();
        if (selectedTab == Tab::out1 && linkOut1Button.getToggleState()) source = out1Page.get();
        if (selectedTab == Tab::out2 && linkOut2Button.getToggleState()) source = out2Page.get();
        if (selectedTab == Tab::out3 && linkOut3Button.getToggleState()) source = out3Page.get();
        if (selectedTab == Tab::out4 && linkOut4Button.getToggleState()) source = out4Page.get();

        const auto state = source->getLinkState();
        for (auto* page : selected)
            if (page != source) page->applyLinkState(state);
    };

    linkIn1Button.onClick = [syncInputsNow] { syncInputsNow(); };
    linkIn2Button.onClick = [syncInputsNow] { syncInputsNow(); };
    linkOut1Button.onClick = [syncOutputsNow] { syncOutputsNow(); };
    linkOut2Button.onClick = [syncOutputsNow] { syncOutputsNow(); };
    linkOut3Button.onClick = [syncOutputsNow] { syncOutputsNow(); };
    linkOut4Button.onClick = [syncOutputsNow] { syncOutputsNow(); };

    linkIn1Button.setToggleState(true, juce::dontSendNotification);
    linkIn2Button.setToggleState(true, juce::dontSendNotification);

    placeholderLabel.setJustificationType(juce::Justification::centred);
    placeholderLabel.setFont(juce::FontOptions(22.0f));
    placeholderLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.7f));
    addAndMakeVisible(placeholderLabel);

    createTabs();
    selectTab(Tab::in1);

    juce::String initError = audioDeviceManager.initialiseWithDefaultDevices(1, 2);
    if (initError.isNotEmpty())
        initError = audioDeviceManager.initialise(1, 2, nullptr, true);
    juce::ignoreUnused(initError);
    audioDeviceManager.addAudioCallback(this);

    in1Page->attachExternalMeterSource(&meterSource);
    in2Page->attachExternalMeterSource(&meterSource);
    out1Page->attachExternalMeterSource(&meterSource);
    out2Page->attachExternalMeterSource(&meterSource);
    out3Page->attachExternalMeterSource(&meterSource);
    out4Page->attachExternalMeterSource(&meterSource);

    for (auto& m : meterSource)
        m.store(0.0f);

    // Ensure a deterministic initial view is visible after startup.
    selectedTab = Tab::in1;
    in1Page->setVisible(true);
    in2Page->setVisible(false);
    out1Page->setVisible(false);
    out2Page->setVisible(false);
    out3Page->setVisible(false);
    out4Page->setVisible(false);

    refreshComPortList();
    startTimer(1500);

    resized();
    in1Page->toFront(false);
    repaint();

}

MainComponent::~MainComponent()
{
    audioDeviceManager.removeAudioCallback(this);
    audioDeviceManager.closeAudioDevice();
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff04070c));

    auto topBar = getLocalBounds().removeFromTop(32);
    g.setColour(juce::Colour(0xff1f2a33));
    g.fillRect(topBar);

    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(16.0f));
    g.drawText("AtomiKontrol", 10, 0, 140, 32, juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff2a3945));
    g.drawLine(0.0f, 32.0f, (float)getWidth(), 32.0f, 1.0f);
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds();

    auto topBar = bounds.removeFromTop(32);

    auto leftForTabs = topBar.removeFromLeft(560);
    leftForTabs.removeFromLeft(4);

    const int tabWidth = 68;
    for (int i = 0; i < tabs.size(); ++i)
    {
        if (tabs[i] != nullptr)
            tabs[i]->setBounds(leftForTabs.removeFromLeft(tabWidth).reduced(1, 0));
    }

    auto presetArea = topBar.removeFromRight(96);
    if (topMenu != nullptr)
        topMenu->setBounds(presetArea.reduced(2));

    auto comArea = topBar.removeFromRight(210);
    if (comPortMenu != nullptr)
        comPortMenu->setBounds(comArea.reduced(2));

    auto linkArea = topBar.reduced(2, 3);
    linkLabel.setBounds(linkArea.removeFromLeft(28));
    linkIn1Button.setBounds(linkArea.removeFromLeft(44));
    linkIn2Button.setBounds(linkArea.removeFromLeft(44));
    linkOut1Button.setBounds(linkArea.removeFromLeft(52));
    linkOut2Button.setBounds(linkArea.removeFromLeft(52));
    linkOut3Button.setBounds(linkArea.removeFromLeft(52));
    linkOut4Button.setBounds(linkArea.removeFromLeft(52));

    if (in1Page != nullptr)  in1Page->setBounds(bounds);
    if (in2Page != nullptr)  in2Page->setBounds(bounds);
    if (out1Page != nullptr) out1Page->setBounds(bounds);
    if (out2Page != nullptr) out2Page->setBounds(bounds);
    if (out3Page != nullptr) out3Page->setBounds(bounds);
    if (out4Page != nullptr) out4Page->setBounds(bounds);

    placeholderLabel.setBounds(bounds);
}

void MainComponent::createTabs()
{
    struct TabInfo { juce::String name; Tab tab; };
    const std::array<TabInfo, 7> defs
    {{
        { "Overview", Tab::overview },
        { "In 1", Tab::in1 },
        { "In 2", Tab::in2 },
        { "Out 1", Tab::out1 },
        { "Out 2", Tab::out2 },
        { "Out 3", Tab::out3 },
        { "Out 4", Tab::out4 }
    }};

    for (const auto& d : defs)
    {
        auto* b = tabs.add (new ButtonComponent());
        b->setText (d.name);
        b->onClick = [this, tab = d.tab]
        {
            selectTab (tab);
        };
        addAndMakeVisible (b);
    }
}

void MainComponent::selectTab(Tab tab)
{
    selectedTab = tab;

    const bool showIn1 = (tab == Tab::in1);
    const bool showIn2 = (tab == Tab::in2);
    const bool showOut1 = (tab == Tab::out1);
    const bool showOut2 = (tab == Tab::out2);
    const bool showOut3 = (tab == Tab::out3);
    const bool showOut4 = (tab == Tab::out4);

    in1Page->setVisible(showIn1);
    in2Page->setVisible(showIn2);
    out1Page->setVisible(showOut1);
    out2Page->setVisible(showOut2);
    out3Page->setVisible(showOut3);
    out4Page->setVisible(showOut4);

    if (tab == Tab::overview)
        placeholderLabel.setText("Wooooo", juce::dontSendNotification);
    else
        placeholderLabel.setText({}, juce::dontSendNotification);

    placeholderLabel.setVisible(!(showIn1 || showIn2 || showOut1 || showOut2 || showOut3 || showOut4));

    updateTabStates();
}

void MainComponent::updateTabStates()
{
    for (int i = 0; i < tabs.size(); ++i)
    {
        const auto tab = static_cast<Tab> (i);
        tabs[i]->setActive (tab == selectedTab);
    }
}

void MainComponent::handleInputLinkChange(HomePageView* source)
{
    if (isSyncingLinks)
        return;

    std::vector<HomePageView*> selected;
    if (linkIn1Button.getToggleState() && in1Page) selected.push_back(in1Page.get());
    if (linkIn2Button.getToggleState() && in2Page) selected.push_back(in2Page.get());

    if (selected.size() < 2)
        return;

    // Choose source: prefer the changed source if it's part of the selected group,
    // otherwise prefer the page matching the currently selected tab if applicable,
    // otherwise fall back to the first selected page.
    HomePageView* chosenSource = nullptr;
    for (auto* p : selected)
        if (p == source) { chosenSource = source; break; }

    if (chosenSource == nullptr)
    {
        if (selectedTab == Tab::in1 && linkIn1Button.getToggleState()) chosenSource = in1Page.get();
        else if (selectedTab == Tab::in2 && linkIn2Button.getToggleState()) chosenSource = in2Page.get();
    }

    if (chosenSource == nullptr)
        chosenSource = selected.front();

    const auto state = chosenSource->getLinkState();

    isSyncingLinks = true;
    for (auto* page : selected)
        if (page != chosenSource)
            page->applyLinkState(state);
    isSyncingLinks = false;
}

void MainComponent::handleOutputLinkChange(HomePageView* source)
{
    if (isSyncingLinks)
        return;

    const bool sourceEnabled = (source == out1Page.get() && linkOut1Button.getToggleState())
                            || (source == out2Page.get() && linkOut2Button.getToggleState())
                            || (source == out3Page.get() && linkOut3Button.getToggleState())
                            || (source == out4Page.get() && linkOut4Button.getToggleState());

    if (!sourceEnabled)
        return;

    std::vector<HomePageView*> selected;
    if (linkOut1Button.getToggleState() && out1Page) selected.push_back(out1Page.get());
    if (linkOut2Button.getToggleState() && out2Page) selected.push_back(out2Page.get());
    if (linkOut3Button.getToggleState() && out3Page) selected.push_back(out3Page.get());
    if (linkOut4Button.getToggleState() && out4Page) selected.push_back(out4Page.get());

    if (selected.size() < 2)
        return;

    const auto state = source->getLinkState();
    isSyncingLinks = true;
    for (auto* page : selected)
    {
        if (page != source)
            page->applyLinkState(state);
    }
    isSyncingLinks = false;
}

void MainComponent::audioDeviceAboutToStart (juce::AudioIODevice* device)
{
    juce::ignoreUnused (device);
}

void MainComponent::audioDeviceStopped()
{
}

void MainComponent::audioDeviceIOCallbackWithContext (const float* const* inputChannelData, int numInputChannels,
                                                       float* const* outputChannelData, int numOutputChannels, int numSamples,
                                                       const juce::AudioIODeviceCallbackContext& context)
{
    juce::ignoreUnused (context);
    juce::ignoreUnused (outputChannelData, numOutputChannels);

    for (int ch = 0; ch < (int) meterSource.size(); ++ch)
    {
        float rms = 0.0f;

        if (numInputChannels > 0 && inputChannelData != nullptr)
        {
            const int sourceChannel = ch % numInputChannels;
            if (inputChannelData[sourceChannel] != nullptr)
            {
                const float* data = inputChannelData[sourceChannel];
                double sum = 0.0;
                for (int i = 0; i < numSamples; ++i)
                    sum += data[i] * data[i];
                rms = (float) std::sqrt(sum / (double) numSamples);
            }
        }

        const float prev = meterSource[ch].load();
        const float next = juce::jmax(prev * 0.85f, rms);
        meterSource[ch].store(next);
    }

    if (outputChannelData != nullptr)
    {
        for (int ch = 0; ch < numOutputChannels; ++ch)
            if (outputChannelData[ch] != nullptr)
                juce::FloatVectorOperations::clear (outputChannelData[ch], numSamples);
    }
}

void MainComponent::timerCallback()
{
    refreshComPortList();
}

void MainComponent::refreshComPortList()
{
    if (comPortMenu == nullptr)
        return;

    const auto connectedPorts = getConnectedComPorts();
    const auto connectedUsbDevices = getConnectedUsbDevices();
    const auto previouslySelected = comPortMenu->getText();

    comPortMenu->clear(juce::dontSendNotification);

    int itemId = 1;
    int firstSelectableId = 0;

    if (!connectedPorts.isEmpty())
        comPortMenu->addSectionHeading("COM Ports");

    for (const auto& port : connectedPorts)
    {
        comPortMenu->addItem(port, itemId);
        if (firstSelectableId == 0)
            firstSelectableId = itemId;
        ++itemId;
    }

    if (!connectedUsbDevices.isEmpty())
        comPortMenu->addSectionHeading("USB Devices");

    for (const auto& usb : connectedUsbDevices)
    {
        comPortMenu->addItem(usb, itemId);
        if (firstSelectableId == 0)
            firstSelectableId = itemId;
        ++itemId;
    }

    if (connectedPorts.isEmpty() && connectedUsbDevices.isEmpty())
    {
        comPortMenu->addItem("No COM/USB device detected (Empty)", itemId);
        firstSelectableId = itemId;
        ++itemId;
    }

    comPortMenu->setSelectedId(0, juce::dontSendNotification);

    if (previouslySelected.isNotEmpty())
    {
        for (int i = 0; i < comPortMenu->getNumItems(); ++i)
        {
            if (comPortMenu->getItemText(i) == previouslySelected)
            {
                comPortMenu->setSelectedItemIndex(i, juce::dontSendNotification);
                return;
            }
        }
    }

    if (comPortMenu->getNumItems() > 0)
        comPortMenu->setSelectedItemIndex(0, juce::dontSendNotification);

    if (firstSelectableId > 0)
        comPortMenu->setSelectedId(firstSelectableId, juce::dontSendNotification);
}

juce::StringArray MainComponent::getConnectedComPorts() const
{
    juce::StringArray result;

   #if JUCE_WINDOWS
    HDEVINFO deviceInfoSet = SetupDiGetClassDevsW(&GUID_DEVCLASS_PORTS, nullptr, nullptr, DIGCF_PRESENT);
    if (deviceInfoSet != INVALID_HANDLE_VALUE)
    {
        SP_DEVINFO_DATA deviceInfoData;
        deviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);

        for (DWORD index = 0; SetupDiEnumDeviceInfo(deviceInfoSet, index, &deviceInfoData); ++index)
        {
            WCHAR friendlyName[512] = {};
            DWORD requiredSize = 0;
            DWORD regType = 0;

            bool hasFriendlyName = SetupDiGetDeviceRegistryPropertyW(deviceInfoSet,
                                                                     &deviceInfoData,
                                                                     SPDRP_FRIENDLYNAME,
                                                                     &regType,
                                                                     reinterpret_cast<PBYTE>(friendlyName),
                                                                     sizeof(friendlyName),
                                                                     &requiredSize) != FALSE;

            if (!hasFriendlyName)
            {
                SetupDiGetDeviceRegistryPropertyW(deviceInfoSet,
                                                  &deviceInfoData,
                                                  SPDRP_DEVICEDESC,
                                                  &regType,
                                                  reinterpret_cast<PBYTE>(friendlyName),
                                                  sizeof(friendlyName),
                                                  &requiredSize);
            }

            juce::String label(friendlyName);
            if (label.isNotEmpty() && !label.containsIgnoreCase("LPT"))
                result.addIfNotAlreadyThere("[COM] " + label);
        }

        SetupDiDestroyDeviceInfoList(deviceInfoSet);
    }

    result.sort(true);
   #endif

    return result;
}

juce::StringArray MainComponent::getConnectedUsbDevices() const
{
    juce::StringArray result;

   #if JUCE_WINDOWS
    HDEVINFO deviceInfoSet = SetupDiGetClassDevsW(nullptr, L"USB", nullptr, DIGCF_PRESENT | DIGCF_ALLCLASSES);
    if (deviceInfoSet != INVALID_HANDLE_VALUE)
    {
        SP_DEVINFO_DATA deviceInfoData;
        deviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);

        for (DWORD index = 0; SetupDiEnumDeviceInfo(deviceInfoSet, index, &deviceInfoData); ++index)
        {
            DWORD requiredSize = 0;
            DWORD regType = 0;

            WCHAR friendlyName[512] = {};
            WCHAR description[512] = {};
            WCHAR className[256] = {};

            const bool hasFriendlyName = SetupDiGetDeviceRegistryPropertyW(deviceInfoSet,
                                                                            &deviceInfoData,
                                                                            SPDRP_FRIENDLYNAME,
                                                                            &regType,
                                                                            reinterpret_cast<PBYTE>(friendlyName),
                                                                            sizeof(friendlyName),
                                                                            &requiredSize) != FALSE;

            SetupDiGetDeviceRegistryPropertyW(deviceInfoSet,
                                              &deviceInfoData,
                                              SPDRP_DEVICEDESC,
                                              &regType,
                                              reinterpret_cast<PBYTE>(description),
                                              sizeof(description),
                                              &requiredSize);

            SetupDiGetDeviceRegistryPropertyW(deviceInfoSet,
                                              &deviceInfoData,
                                              SPDRP_CLASS,
                                              &regType,
                                              reinterpret_cast<PBYTE>(className),
                                              sizeof(className),
                                              &requiredSize);

            const juce::String deviceClass(className);
            if (deviceClass.equalsIgnoreCase("Camera")
                || deviceClass.equalsIgnoreCase("Image")
                || deviceClass.equalsIgnoreCase("Bluetooth"))
                continue;

            juce::String label = hasFriendlyName ? juce::String(friendlyName) : juce::String(description);
            if (label.isEmpty())
                continue;

            if (label.containsIgnoreCase("Root Hub")
                || label.containsIgnoreCase("Host Controller")
                || label.containsIgnoreCase("Composite Device")
                || label.containsIgnoreCase("Camera")
                || label.containsIgnoreCase("WebCam")
                || label.containsIgnoreCase("UVC")
                || label.containsIgnoreCase("IR")
                || label.containsIgnoreCase("Bluetooth"))
                continue;

            result.addIfNotAlreadyThere("[USB] " + label);
        }

        SetupDiDestroyDeviceInfoList(deviceInfoSet);
    }

    result.sort(true);
   #endif

    return result;
}
