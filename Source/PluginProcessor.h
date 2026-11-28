#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "Engine.h"

namespace ParamID
{
    inline constexpr const char* timeMode = "timemode";
    inline constexpr const char* bpm      = "bpm";
    inline constexpr const char* divL     = "divl";
    inline constexpr const char* divR     = "divr";
    inline constexpr const char* msL      = "msl";
    inline constexpr const char* msR      = "msr";
    inline constexpr const char* dual     = "dual";
    inline constexpr const char* pingPong = "pingpong";
    inline constexpr const char* travel   = "travel";
    inline constexpr const char* feedback = "feedback";
    inline constexpr const char* delFreq  = "delfreq";
    inline constexpr const char* delWidth = "delwidth";
    inline constexpr const char* modRate  = "modrate";
    inline constexpr const char* modDepth = "moddepth";
    inline constexpr const char* satType  = "sattype";
    inline constexpr const char* drive    = "drive";
    inline constexpr const char* satOut   = "satout";
    inline constexpr const char* filter   = "filter";
    inline constexpr const char* lfoAmt   = "lfoamt";
    inline constexpr const char* lfoRate  = "lforate";
    inline constexpr const char* mix      = "mix";
    inline constexpr const char* output   = "output";
    inline constexpr const char* theme    = "theme";
}

class DubProcessor : public juce::AudioProcessor
{
public:
    DubProcessor();
    ~DubProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Dub Delay"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    DubEngine& getEngine() { return engine; }
    float getHostBpm() const { return hostBpm.load(); }
    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    float val (const char* id) const { return apvts.getRawParameterValue (id)->load(); }

    DubEngine engine;
    std::atomic<float> hostBpm { 120.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DubProcessor)
};
