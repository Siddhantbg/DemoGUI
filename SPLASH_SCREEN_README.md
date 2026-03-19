# Splash Screen Setup Guide

## How to Add Your Logo as a Splash Screen

The application now includes a splash screen feature that displays your logo image when the app starts, while the main interface loads in the background.

### Image Requirements
- **Filename**: `splash.png`
- **Format**: PNG image (supports transparency)
- **Recommended size**: 800x600 pixels or larger
- **Aspect ratio**: Any aspect ratio works (will be fitted to screen)

### Where to Place Your Image

The application looks for `splash.png` in these locations (in order of priority):

#### Option 1: Next to the Executable (Recommended)
```
DemoGUI.exe
splash.png
```
Place your `splash.png` file in the same folder as the executable.

#### Option 2: Resources Subfolder
```
DemoGUI.exe
Resources/
  └── splash.png
```
Create a `Resources` folder next to the executable and place `splash.png` inside it.

#### Option 3: Documents Folder
```
C:\Users\YourUsername\Documents\splash.png
```
Place the file directly in your Documents folder.

#### Option 4: Documents/DemoGUI Subfolder
```
C:\Users\YourUsername\Documents\DemoGUI\splash.png
```
Create a `DemoGUI` folder in Documents and place `splash.png` inside it.

### Splash Screen Behavior
- **Display time**: 2 seconds (full opacity)
- **Fade out**: 0.5 seconds (smooth fade to transparent)
- **Total duration**: 2.5 seconds before main app appears
- **Positioning**: Image is centered on screen and fitted to maintain aspect ratio

### Testing
1. Prepare your `splash.png` image
2. Place it in one of the locations above
3. Run the application
4. Your logo will appear for 2.5 seconds, then fade out to reveal the main interface

### Debugging
If your splash screen doesn't appear:
1. Open Visual Studio's Output window
2. Look for messages like "Splash screen loaded from:" or "Splash screen image not found"
3. The debug output will list all the paths it checked
4. Verify your image is in one of those locations

### Advanced: Customizing the Display Time
To change how long the splash screen appears, edit `SplashScreen.h`:
- Line with `if (elapsedMs < 2000)` - Change 2000 to milliseconds to display
- Line with `else if (elapsedMs < 2500)` - Change 2500 to (display time + fade time)
