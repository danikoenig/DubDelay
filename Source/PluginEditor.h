#pragma once

#include "PluginProcessor.h"
#include "Look.h"
#include <juce_audio_utils/juce_audio_utils.h>

class DubEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit DubEditor (DubProcessor&);
    ~DubEditor() override;

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void resized() override;

private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;

    void timerCallback() override;
    juce::Rectangle<int> R (float x, float y, float w, float h) const;
    void setupKnob (juce::Slider&, const char* paramId, const char* label, const juce::String& tip, bool small);
    void setParam (const char* id, float plainValue);
    void cycleChoice (const char* id, int count);
    void toggleBool (const char* id);
    void tap();
    void updateTimeAttachments (bool ms);
    void applyTheme (int index);
    void showThemeMenu();

    static constexpr float designW = 440.0f, designH = 596.0f;
    float frameWidth() const noexcept { return 4.0f * scale; }

    DubProcessor& processor;
    DubLookAndFeel lnf;

    juce::Slider timeKnob, timeRKnob, feedbackKnob, driveKnob, filterKnob, lfoAmtKnob, lfoRateKnob,
                 modRateKnob, modDepthKnob, delFreqKnob, delWidthKnob, mixKnob, outKnob, bpmKnob, satOutKnob;
    juce::TextButton syncBtn, ppBtn, dualBtn, travelBtn, satBtn, tapBtn { "TAP" };
    std::vector<juce::Slider*> knobs;

    std::unique_ptr<SA> timeAtt, timeRAtt, feedbackAtt, driveAtt, filterAtt, lfoAmtAtt, lfoRateAtt,
                        modRateAtt, modDepthAtt, delFreqAtt, delWidthAtt, mixAtt, outAtt, bpmAtt, satOutAtt;
    bool timeIsMs = false;
    juce::Array<juce::int64> taps;

    int themeIndex = 0;
    const DubColours::Theme* th = &DubColours::themeFor (0);
    juce::Colour tint = DubColours::themeFor (0).blue;
    float slowDb = -200.0f, glow = 0.2f, scale = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DubEditor)
};
