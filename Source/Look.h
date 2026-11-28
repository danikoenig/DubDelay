#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Colours.h"

// Schrift: Init wie bei den anderen Plugins die Standardschrift von JUCE (kein Schriftname gesetzt)
inline juce::FontOptions dubFont (const DubColours::Theme& t, float size, bool bold = false)
{
    juce::FontOptions f (size, bold ? juce::Font::bold : juce::Font::plain);
    if (t.fontName[0] != 0) f = f.withName (t.fontName);
    return f;
}

// Look & Feel im Dani-Koenig-Design (wie Gain, Knack, One Shooter ...), Hochformat
class DubLookAndFeel : public juce::LookAndFeel_V4
{
public:
    DubLookAndFeel();
    void setTheme (const DubColours::Theme* t);
    const DubColours::Theme& getTheme() const { return *theme; }
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool, bool) override;
    juce::Label* createSliderTextBox (juce::Slider&) override;

private:
    const DubColours::Theme* theme = &DubColours::themeFor (0);
};
