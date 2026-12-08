#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <map>

// App-wide look and feel. Colours come from Theme.h.
//
// Custom fonts:
//   1. Drop .ttf / .otf files into Resources/Fonts/ and re-run CMake.
//      They get embedded into the exe, so teammates don't need them installed.
//   2. Pick a font per component by its family name:
//        SoundAdviceLookAndFeel::useFont (myButton, "Bungee");
//        SoundAdviceLookAndFeel::useFont (myLabel,  "Bungee", 28.0f);
//
// Names that aren't embedded fall back to fonts installed on the system,
// and then to JUCE's default font.
//
// Button looks are picked with component properties (appearance only):
//   "buttonStyle" : "nav" (big home buttons), "link" (plain text), "round" (circle icon button),
//                   "primary" (solid cyan, the main action in a dialog)
//   "navIcon"     : "playlists", "songs" or "transitions" drawn left of the text
//   "iconShape"   : "play", "pause", or "playPauseText" (play or pause picked from the button text)
//   "segmentColour" : fill colour (argb int) when a toggle button is on, for segmented controls
class SoundAdviceLookAndFeel : public juce::LookAndFeel_V4 {
public:
    SoundAdviceLookAndFeel();

    // Tag a component with a font. height <= 0 means "pick a size automatically".
    static void useFont(juce::Component&, const juce::String& family, float height = 0.0f);

    // Build a font by name, e.g. "Bungee" or "Bungee Bold".
    juce::Font getFont(const juce::String& family, float height) const;

    // Names of every embedded font. Handy for checking what loaded.
    juce::StringArray getEmbeddedFontNames() const;

    juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override;
    juce::Font getLabelFont(juce::Label&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                              bool isMouseOver, bool isButtonDown) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&,
                        bool isMouseOver, bool isButtonDown) override;

    int  getSliderThumbRadius(juce::Slider&) override;
    void drawLinearSlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          juce::Slider::SliderStyle, juce::Slider&) override;
    juce::Label* createSliderTextBox(juce::Slider&) override;

    int  getDefaultScrollbarWidth() override;
    void drawScrollbar(juce::Graphics&, juce::ScrollBar&, int x, int y, int width, int height,
                       bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                       bool isMouseOver, bool isMouseDown) override;

private:
    std::map<juce::String, juce::Typeface::Ptr> typefaces;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SoundAdviceLookAndFeel)
};
