#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace juce;

namespace
{
    const StringArray divisionNames { "1/16", "1/8", "1/8 D", "1/4", "5/16", "1/4 D", "1/2", "1/1" };
}

AudioProcessorValueTreeState::ParameterLayout DubProcessor::createLayout()
{
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    auto id = [] (const char* s) { return ParameterID { s, 1 }; };
    auto fmt = [] (const char* unit, int dec)
    {
        return AudioParameterFloatAttributes()
            .withStringFromValueFunction ([=] (float v, int) { return String (v, dec) + unit; })
            .withValueFromStringFunction ([] (const String& t) { return t.getFloatValue(); });
    };
    auto hz = [] (float v, int) { return v >= 1000.0f ? String (v / 1000.0f, 2) + " kHz" : String (v, v < 100.0f ? 2 : 0) + " Hz"; };

    // Delay-Zeit
    p.push_back (std::make_unique<AudioParameterChoice> (id (ParamID::timeMode), "Sync", StringArray { "Host", "BPM", "MS" }, 0));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::bpm), "BPM", NormalisableRange<float> (40.0f, 240.0f, 0.1f), 120.0f, fmt (" BPM", 1)));
    p.push_back (std::make_unique<AudioParameterChoice> (id (ParamID::divL), "Time (Sync) L", divisionNames, 2));
    p.push_back (std::make_unique<AudioParameterChoice> (id (ParamID::divR), "Time (Sync) R", divisionNames, 2));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::msL), "Time (ms) L", NormalisableRange<float> (1.0f, 3500.0f, 0.1f, 0.4f), 375.0f, fmt (" ms", 0)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::msR), "Time (ms) R", NormalisableRange<float> (1.0f, 3500.0f, 0.1f, 0.4f), 375.0f, fmt (" ms", 0)));
    p.push_back (std::make_unique<AudioParameterBool> (id (ParamID::dual), "Dual", false));
    p.push_back (std::make_unique<AudioParameterBool> (id (ParamID::pingPong), "Ping Pong", true));
    p.push_back (std::make_unique<AudioParameterChoice> (id (ParamID::travel), "Time Change", StringArray { "Repitch", "Fade", "Jump" }, 0));

    // Macros (Init = DKO Dub Delay II)
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::feedback), "Feedback", NormalisableRange<float> (0.0f, 200.0f, 0.1f), 80.0f, fmt (" %", 0)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::filter), "Filter Freq", NormalisableRange<float> (50.0f, 12000.0f, 1.0f, 0.3f), 863.0f,
                    AudioParameterFloatAttributes().withStringFromValueFunction (hz)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::lfoAmt), "LFO Amount", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 16.5f, fmt ("", 1)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::lfoRate), "LFO Freq", NormalisableRange<float> (0.01f, 10.0f, 0.01f, 0.4f), 0.06f, fmt (" Hz", 2)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::drive), "Drive", NormalisableRange<float> (0.0f, 36.0f, 0.1f), 15.0f, fmt (" dB", 1)));

    // Delay-Filter und Modulation
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::delFreq), "Delay Filter Freq", NormalisableRange<float> (50.0f, 12000.0f, 1.0f, 0.3f), 1420.0f,
                    AudioParameterFloatAttributes().withStringFromValueFunction (hz)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::delWidth), "Delay Filter Width", NormalisableRange<float> (0.5f, 9.0f, 0.01f), 5.65f, fmt (" oct", 2)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::modRate), "Mod Rate", NormalisableRange<float> (0.1f, 20.0f, 0.01f, 0.4f), 0.5f, fmt (" Hz", 2)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::modDepth), "Mod Depth", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 0.0f, fmt (" %", 0)));

    // Saturator
    p.push_back (std::make_unique<AudioParameterChoice> (id (ParamID::satType), "Saturation", StringArray { "Analog Clip", "Soft", "Tape", "Tube", "Fold" }, 0));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::satOut), "Sat Output", NormalisableRange<float> (-24.0f, 6.0f, 0.1f), -10.0f, fmt (" dB", 1)));

    // Ausgang
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::mix), "Mix", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 100.0f, fmt (" %", 0)));
    p.push_back (std::make_unique<AudioParameterFloat> (id (ParamID::output), "Output", NormalisableRange<float> (-18.0f, 12.0f, 0.1f), 0.0f, fmt (" dB", 1)));

    // Aussehen: 0 Init (Original), 1 Light Gray, 2 Dark, 3 Colorblind
    p.push_back (std::make_unique<AudioParameterChoice> (id (ParamID::theme), "Theme", StringArray { "Init", "Light Gray", "Dark", "Colorblind" }, 0));

    return { p.begin(), p.end() };
}

DubProcessor::DubProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "DUBDELAY", createLayout())
{
}

bool DubProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    return l.getMainOutputChannelSet() == AudioChannelSet::stereo()
        && l.getMainInputChannelSet() == AudioChannelSet::stereo();
}

void DubProcessor::prepareToPlay (double sampleRate, int)
{
    engine.prepare (sampleRate);
    setLatencySamples (engine.getLatencySamples());
}

void DubProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer&)
{
    ScopedNoDenormals noDenormals;
    if (buffer.getNumChannels() < 2) return;

    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            if (auto b = pos->getBpm())
                if (*b > 20.0) hostBpm = (float) *b;

    DubParams p;
    p.timeMode = (int) val (ParamID::timeMode);
    p.hostBpm = hostBpm.load();
    p.bpm = val (ParamID::bpm);
    p.divL = (int) val (ParamID::divL);
    p.divR = (int) val (ParamID::divR);
    p.msL = val (ParamID::msL);
    p.msR = val (ParamID::msR);
    p.dual = val (ParamID::dual) > 0.5f;
    p.pingPong = val (ParamID::pingPong) > 0.5f;
    p.travel = (int) val (ParamID::travel);
    p.feedback = val (ParamID::feedback);
    p.delFilterFreq = val (ParamID::delFreq);
    p.delFilterWidth = val (ParamID::delWidth);
    p.modRate = val (ParamID::modRate);
    p.modDepth = val (ParamID::modDepth);
    p.satType = (int) val (ParamID::satType);
    p.driveDb = val (ParamID::drive);
    p.satOutDb = val (ParamID::satOut);
    p.afFreq = val (ParamID::filter);
    p.lfoAmount = val (ParamID::lfoAmt);
    p.lfoRate = val (ParamID::lfoRate);
    p.mix = val (ParamID::mix);
    p.outputDb = val (ParamID::output);

    engine.process (buffer.getWritePointer (0), buffer.getWritePointer (1), buffer.getNumSamples(), p);
}

AudioProcessorEditor* DubProcessor::createEditor() { return new DubEditor (*this); }

void DubProcessor::getStateInformation (MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void DubProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (ValueTree::fromXml (*xml));
}

AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DubProcessor(); }
