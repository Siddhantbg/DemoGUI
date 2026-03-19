#pragma once

#include <JuceHeader.h>

class SplashScreen : public juce::Component, private juce::Timer
{
public:
    SplashScreen()
    {
        setOpaque(true);
        setInterceptsMouseClicks(true, false);
        loadSplashImage();
        
        // Delay startup to ensure window is fully rendered
        startTimer(100);
        
        DBG("SplashScreen created");
    }

    ~SplashScreen() override
    {
        stopTimer();
    }

    void resized() override
    {
        // Ensure splash screen always fills its parent bounds
    }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        
        // Fill background
        g.fillAll(juce::Colour(0xff06090e));

        if (splashImage.isValid())
        {
            // Scale image to fit window while maintaining aspect ratio
            // Add padding so image doesn't touch edges
            const float padding = 40.0f;
            const auto availableBounds = bounds.reduced(padding);
            
            const float imageAspect = (float)splashImage.getWidth() / (float)splashImage.getHeight();
            const float availableAspect = availableBounds.getWidth() / availableBounds.getHeight();

            juce::Rectangle<float> drawArea;
            
            if (imageAspect > availableAspect)
            {
                // Image is wider - fit to available width
                const float scaledHeight = availableBounds.getWidth() / imageAspect;
                drawArea = juce::Rectangle<float>(
                    availableBounds.getX(),
                    availableBounds.getCentreY() - (scaledHeight / 2.0f),
                    availableBounds.getWidth(),
                    scaledHeight
                );
            }
            else
            {
                // Image is taller - fit to available height
                const float scaledWidth = availableBounds.getHeight() * imageAspect;
                drawArea = juce::Rectangle<float>(
                    availableBounds.getCentreX() - (scaledWidth / 2.0f),
                    availableBounds.getY(),
                    scaledWidth,
                    availableBounds.getHeight()
                );
            }

            // Apply fade out animation
            g.setOpacity(alpha);
            g.drawImageWithin(splashImage, 
                              (int)drawArea.getX(), (int)drawArea.getY(),
                              (int)drawArea.getWidth(), (int)drawArea.getHeight(),
                              juce::RectanglePlacement::centred, 
                              false);
        }
        else
        {
            // Debug display if image not loaded - make it very visible
            g.setColour(juce::Colours::red);
            g.fillRect(bounds);
            g.setColour(juce::Colours::white);
            g.setFont(juce::FontOptions(32.0f));
            
            auto textBounds1 = juce::Rectangle<float>(bounds.getX(), bounds.getY() + 100, bounds.getWidth(), 60);
            g.drawText("Splash Image Not Found!", textBounds1.toNearestInt(), juce::Justification::centred, true);
            
            g.setFont(juce::FontOptions(16.0f));
            auto textBounds2 = juce::Rectangle<float>(bounds.getX() + 40, bounds.getY() + 180, bounds.getWidth() - 80, 60);
            g.drawText("Expected at:", textBounds2.toNearestInt(), juce::Justification::topLeft, true);
            
            g.setFont(juce::FontOptions(14.0f));
            auto textBounds3 = juce::Rectangle<float>(bounds.getX() + 40, bounds.getY() + 250, bounds.getWidth() - 80, 100);
            g.drawText("D:\\Atomik Audio\\Softwares\\juce stuff\\Wowgui\\newjucer\\NewGUI\\DemoGUI\\splash_screen.jpg", 
                       textBounds3.toNearestInt(), juce::Justification::topLeft, true);
        }
    }

    void timerCallback() override
    {
        // First timer call - start the actual animation after window is ready
        if (!animationStarted)
        {
            animationStarted = true;
            stopTimer();
            startTimerHz(60);
            DBG("Splash screen animation started");
            return;
        }
        
        elapsedMs += (1000 / 60); // Approximately 16.7ms per frame at 60Hz

        // Show splash for 2 seconds, then fade out over 0.5 seconds
        if (elapsedMs < 2000)
        {
            alpha = 1.0f;
        }
        else if (elapsedMs < 2500)
        {
            alpha = 1.0f - ((elapsedMs - 2000) / 500.0f);
        }
        else
        {
            alpha = 0.0f;
            stopTimer();
            setVisible(false);
            DBG("Splash screen animation complete");
            if (onSplashScreenComplete)
                onSplashScreenComplete();
        }

        repaint();
    }

    std::function<void()> onSplashScreenComplete;

private:
    juce::Image splashImage;
    float alpha { 1.0f };
    int elapsedMs { 0 };
    bool animationStarted { false };

    void loadSplashImage()
    {
        // Try to load from multiple possible locations
        juce::Array<juce::File> searchPaths;

        // 1. Check the specific project path first
        searchPaths.add(juce::File("D:\\Atomik Audio\\Softwares\\juce stuff\\Wowgui\\newjucer\\NewGUI\\DemoGUI\\splash_screen.jpg"));

        // 2. Check in the executable directory
        searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory().getChildFile("splash_screen.jpg"));
        searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory().getChildFile("splash.png"));

        // 3. Check in a "Resources" folder next to executable
        searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory()
                        .getChildFile("Resources").getChildFile("splash_screen.jpg"));
        searchPaths.add(juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory()
                        .getChildFile("Resources").getChildFile("splash.png"));

        // 4. Check in the user's Documents folder
        searchPaths.add(juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("splash_screen.jpg"));
        searchPaths.add(juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("splash.png"));

        // 5. Check in a "DemoGUI" subfolder of Documents
        searchPaths.add(juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                        .getChildFile("DemoGUI").getChildFile("splash_screen.jpg"));
        searchPaths.add(juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                        .getChildFile("DemoGUI").getChildFile("splash.png"));

        DBG("Searching for splash screen image...");
        for (const auto& path : searchPaths)
        {
            DBG("  Checking: " << path.getFullPathName());
            if (path.existsAsFile())
            {
                splashImage = juce::ImageFileFormat::loadFrom(path);
                if (splashImage.isValid())
                {
                    DBG("✓ Splash screen loaded successfully from: " << path.getFullPathName());
                    DBG("  Image size: " << splashImage.getWidth() << "x" << splashImage.getHeight());
                    return;
                }
            }
        }

        DBG("✗ Splash screen image not found. Checked " << searchPaths.size() << " locations.");
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SplashScreen)
};
