/*
  ==============================================================================

    This file contains the basic startup code for a JUCE application.

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MainComponent.h"

//==============================================================================
class DemoGUIApplication  : public juce::JUCEApplication
{
public:
    //==============================================================================
    DemoGUIApplication() {}

    const juce::String getApplicationName() override       { return ProjectInfo::projectName; }
    const juce::String getApplicationVersion() override    { return ProjectInfo::versionString; }
    bool moreThanOneInstanceAllowed() override             { return true; }

    //==============================================================================
    void initialise (const juce::String& commandLine) override
    {
        juce::ignoreUnused(commandLine);

        const auto splashImage = loadStartupSplashImage();
        if (!splashImage.isValid())
        {
            mainWindow.reset (new MainWindow (getApplicationName()));
            return;
        }

        startupSplash = std::make_unique<StartupSplashComponent>(splashImage);

        auto displayArea = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
        const float maxW = displayArea.getWidth()  * 0.55f;
        const float maxH = displayArea.getHeight() * 0.55f;

        const float imageAspect = (float) splashImage.getWidth() / (float) splashImage.getHeight();
        int splashW = (int) maxW;
        int splashH = (int) juce::roundToInt(maxW / imageAspect);

        if ((float) splashH > maxH)
        {
            splashH = (int) maxH;
            splashW = (int) juce::roundToInt(maxH * imageAspect);
        }

        splashW = juce::jmax(320, splashW);
        splashH = juce::jmax(180, splashH);

        const int x = displayArea.getCentreX() - splashW / 2;
        const int y = displayArea.getCentreY() - splashH / 2;

        startupSplash->setBounds(x, y, splashW, splashH);
        startupSplash->addToDesktop(juce::ComponentPeer::windowIsTemporary
                                  | juce::ComponentPeer::windowIgnoresMouseClicks);
        startupSplash->setAlwaysOnTop(true);
        startupSplash->setVisible(true);

        juce::Timer::callAfterDelay(2200, [this]
        {
            startupSplash = nullptr;
            mainWindow.reset (new MainWindow (getApplicationName()));
        });
    }

    void shutdown() override
    {
        startupSplash = nullptr;
        mainWindow = nullptr; // (deletes our window)
    }

    //==============================================================================
    void systemRequestedQuit() override
    {
        // This is called when the app is being asked to quit: you can ignore this
        // request and let the app carry on running, or call quit() to allow the app to close.
        quit();
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        // When another instance of the app is launched while this one is running,
        // this method is invoked, and the commandLine parameter tells you what
        // the other instance's command-line arguments were.
    }

    //==============================================================================
    /*
        This class implements the desktop window that contains an instance of
        our MainComponent class.
    */
    class MainWindow    : public juce::DocumentWindow
    {
    public:
        MainWindow (juce::String name)
            : DocumentWindow (name,
                              juce::Desktop::getInstance().getDefaultLookAndFeel()
                                                          .findColour (juce::ResizableWindow::backgroundColourId),
                              DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new MainComponent(), true);

           #if JUCE_IOS || JUCE_ANDROID
            setFullScreen (true);
           #else
            setResizable (true, true);
            centreWithSize (getWidth(), getHeight());
           #endif

            setVisible (true);
        }

        void closeButtonPressed() override
        {
            // This is called when the user tries to close this window. Here, we'll just
            // ask the app to quit when this happens, but you can change this to do
            // whatever you need.
            JUCEApplication::getInstance()->systemRequestedQuit();
        }

        /* Note: Be careful if you override any DocumentWindow methods - the base
           class uses a lot of them, so by overriding you might break its functionality.
           It's best to do all your work in your content component instead, but if
           you really have to override any DocumentWindow methods, make sure your
           subclass also calls the superclass's method.
        */

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

    class StartupSplashComponent : public juce::Component
    {
    public:
        explicit StartupSplashComponent(juce::Image imageToDraw)
            : image(std::move(imageToDraw))
        {
            setOpaque(true);
        }

        void paint(juce::Graphics& g) override
        {
            g.fillAll(juce::Colour(0xff06090e));

            const auto area = getLocalBounds();
            g.drawImageWithin(image,
                              area.getX(), area.getY(), area.getWidth(), area.getHeight(),
                              juce::RectanglePlacement::centred,
                              false);
        }

    private:
        juce::Image image;
    };

    static juce::Image loadStartupSplashImage()
    {
        juce::Array<juce::File> searchPaths;
        searchPaths.add(juce::File("D:\\Atomik Audio\\Softwares\\juce stuff\\Wowgui\\newjucer\\NewGUI\\DemoGUI\\splash_screen.jpg"));
        searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile)
                            .getParentDirectory().getChildFile("splash_screen.jpg"));
        searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile)
                            .getParentDirectory().getChildFile("splash.png"));

        for (const auto& path : searchPaths)
        {
            if (!path.existsAsFile())
                continue;

            auto loaded = juce::ImageFileFormat::loadFrom(path);
            if (loaded.isValid())
                return loaded;
        }

        return {};
    }

private:
    std::unique_ptr<juce::Component> startupSplash;
    std::unique_ptr<MainWindow> mainWindow;
};

//==============================================================================
// This macro generates the main() routine that launches the app.
START_JUCE_APPLICATION (DemoGUIApplication)
