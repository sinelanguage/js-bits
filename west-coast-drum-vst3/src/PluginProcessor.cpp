#include "PluginProcessor.h"
#include "PluginEditor.h"

#include <algorithm>
#include <cmath>
#include <vector>

WestCoastDrumMachineAudioProcessor::WestCoastDrumMachineAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

const juce::String WestCoastDrumMachineAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool WestCoastDrumMachineAudioProcessor::acceptsMidi() const
{
    return true;
}

bool WestCoastDrumMachineAudioProcessor::producesMidi() const
{
    return false;
}

bool WestCoastDrumMachineAudioProcessor::isMidiEffect() const
{
    return false;
}

double WestCoastDrumMachineAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int WestCoastDrumMachineAudioProcessor::getNumPrograms()
{
    return 1;
}

int WestCoastDrumMachineAudioProcessor::getCurrentProgram()
{
    return 0;
}

void WestCoastDrumMachineAudioProcessor::setCurrentProgram (int)
{
}

const juce::String WestCoastDrumMachineAudioProcessor::getProgramName (int)
{
    return {};
}

void WestCoastDrumMachineAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void WestCoastDrumMachineAudioProcessor::prepareToPlay (double sampleRate, int)
{
    for (auto& voice : voices)
        voice.prepare (sampleRate);
}

void WestCoastDrumMachineAudioProcessor::releaseResources()
{
}

#if ! JucePlugin_IsMidiEffect
bool WestCoastDrumMachineAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& mainOutput = layouts.getMainOutputChannelSet();

    if (mainOutput != juce::AudioChannelSet::mono() && mainOutput != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::disabled();
}
#endif

void WestCoastDrumMachineAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    for (auto channel = getTotalNumInputChannels(); channel < getTotalNumOutputChannels(); ++channel)
        buffer.clear (channel, 0, buffer.getNumSamples());

    buffer.clear();

    const auto params = getRenderParams();
    renderVoices (buffer, midiMessages, params);

    midiMessages.clear();
}

juce::AudioProcessorEditor* WestCoastDrumMachineAudioProcessor::createEditor()
{
    return new WestCoastDrumMachineAudioProcessorEditor (*this);
}

void WestCoastDrumMachineAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void WestCoastDrumMachineAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (const auto xmlState = getXmlFromBinary (data, sizeInBytes); xmlState != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorValueTreeState::ParameterLayout WestCoastDrumMachineAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> parameters;
    parameters.reserve (11);

    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("decay", "Decay",
                                                                       juce::NormalisableRange<float> (0.03f, 2.0f, 0.001f, 0.35f),
                                                                       0.42f,
                                                                       "s"));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("punch", "Punch",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.62f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("click", "Click",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.34f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("noise", "Noise",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.30f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("fold", "Fold",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.48f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("timbre", "Timbre",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.52f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("lpgTone", "LPG Tone",
                                                                       juce::NormalisableRange<float> (200.0f, 9000.0f, 1.0f, 0.4f),
                                                                       1850.0f,
                                                                       "Hz"));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("body", "Body Mix",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.72f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("drive", "Drive",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.28f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("stereo", "Stereo",
                                                                       juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
                                                                       0.35f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> ("tune", "Tune",
                                                                       juce::NormalisableRange<float> (-24.0f, 24.0f, 1.0f),
                                                                       0.0f,
                                                                       "st"));

    return { parameters.begin(), parameters.end() };
}

void WestCoastDrumMachineAudioProcessor::Voice::prepare (double newSampleRate)
{
    sampleRate = static_cast<float> (juce::jmax (newSampleRate, 1.0));
    random.setSeedRandomly();
    reset();
}

float WestCoastDrumMachineAudioProcessor::Voice::noteToFrequency (int midiNote) const
{
    const auto n = juce::jlimit (24, 96, midiNote);

    if (n <= 40)
        return 38.0f + static_cast<float> (n - 24) * 2.6f;

    if (n <= 55)
        return 85.0f + static_cast<float> (n - 40) * 9.5f;

    return 235.0f + static_cast<float> (n - 55) * 28.0f;
}

void WestCoastDrumMachineAudioProcessor::Voice::start (int midiNote, float velocity, const RenderParams& params)
{
    noteNumber = midiNote;
    velocityLevel = juce::jlimit (0.0f, 1.0f, velocity);

    const auto tuneRatio = std::pow (2.0f, params.tune / 12.0f);
    baseFrequency = juce::jmax (18.0f, noteToFrequency (noteNumber) * tuneRatio);

    phase = random.nextFloat();
    modPhase = random.nextFloat();
    envelope = 1.0f;

    const auto decaySeconds = juce::jmax (0.01f, params.decay);
    envelopeDecay = std::exp (std::log (0.0001f) / (decaySeconds * sampleRate));

    pitchEnvelope = 1.0f;
    const auto pitchDecaySeconds = juce::jmax (0.005f, decaySeconds * 0.25f);
    pitchDecay = std::exp (std::log (0.0001f) / (pitchDecaySeconds * sampleRate));

    clickEnvelope = 1.0f;
    clickDecay = std::exp (std::log (0.0001f) / (0.006f * sampleRate));

    filterState = 0.0f;

    pan = (random.nextFloat() * 2.0f - 1.0f) * params.stereo;
    panLeftGain = std::sqrt (0.5f * (1.0f - pan));
    panRightGain = std::sqrt (0.5f * (1.0f + pan));

    active = true;
}

WestCoastDrumMachineAudioProcessor::StereoSample WestCoastDrumMachineAudioProcessor::Voice::render (const RenderParams& params)
{
    if (! active)
        return {};

    pitchEnvelope *= pitchDecay;
    const auto frequency = juce::jmax (18.0f, baseFrequency * (1.0f + params.punch * 3.5f * pitchEnvelope * pitchEnvelope));

    const auto phaseIncrement = frequency / sampleRate;
    phase += phaseIncrement;
    modPhase += phaseIncrement * (1.0f + params.timbre * 3.0f);

    phase -= std::floor (phase);
    modPhase -= std::floor (modPhase);

    const auto modSignal = std::sin (juce::MathConstants<float>::twoPi * modPhase);
    const auto carrier = std::sin (juce::MathConstants<float>::twoPi * (phase + params.timbre * 0.22f * modSignal));

    auto folded = carrier;
    const auto foldDepth = 1.0f + params.fold * 8.0f;
    folded = std::tanh (folded * foldDepth);
    folded = std::tanh ((folded + 0.25f * modSignal) * (1.0f + params.fold * 4.0f));

    const auto subSignal = std::sin (juce::MathConstants<float>::twoPi * phase * 0.5f);
    const auto bodySignal = juce::jmap (params.body, subSignal, folded);

    const auto noise = (random.nextFloat() * 2.0f - 1.0f) * params.noise * (0.35f + envelope * 0.65f);
    const auto click = (random.nextFloat() * 2.0f - 1.0f) * params.click * clickEnvelope;
    const auto excitation = bodySignal + noise + click;

    const auto dynamicCutoff = juce::jlimit (80.0f, 16000.0f, params.lpgTone * (0.2f + 2.8f * envelope));
    const auto alpha = std::exp (-2.0f * juce::MathConstants<float>::pi * dynamicCutoff / sampleRate);
    filterState = alpha * filterState + (1.0f - alpha) * excitation;

    const auto sample = filterState * envelope * velocityLevel;

    envelope *= envelopeDecay;
    clickEnvelope *= clickDecay;

    if (envelope < 0.00025f)
    {
        reset();
        return {};
    }

    return { sample * panLeftGain, sample * panRightGain };
}

void WestCoastDrumMachineAudioProcessor::Voice::reset() noexcept
{
    active = false;
    envelope = 0.0f;
    pitchEnvelope = 0.0f;
    clickEnvelope = 0.0f;
    filterState = 0.0f;
}

WestCoastDrumMachineAudioProcessor::Voice& WestCoastDrumMachineAudioProcessor::findVoiceToUse()
{
    if (const auto it = std::find_if (voices.begin(), voices.end(),
                                      [] (const auto& voice) { return ! voice.isActive(); });
        it != voices.end())
    {
        return *it;
    }

    const auto it = std::min_element (voices.begin(), voices.end(),
                                      [] (const auto& left, const auto& right)
                                      {
                                          return left.getCurrentEnvelope() < right.getCurrentEnvelope();
                                      });
    return *it;
}

void WestCoastDrumMachineAudioProcessor::handleMidiEvent (const juce::MidiMessage& message, const RenderParams& params)
{
    if (message.isNoteOn())
    {
        auto& voice = findVoiceToUse();
        voice.start (message.getNoteNumber(), message.getFloatVelocity(), params);
        return;
    }

    if (message.isAllNotesOff() || message.isAllSoundOff())
    {
        for (auto& voice : voices)
            voice.reset();
    }
}

WestCoastDrumMachineAudioProcessor::RenderParams WestCoastDrumMachineAudioProcessor::getRenderParams() const
{
    RenderParams params;
    params.decay = apvts.getRawParameterValue ("decay")->load();
    params.punch = apvts.getRawParameterValue ("punch")->load();
    params.click = apvts.getRawParameterValue ("click")->load();
    params.noise = apvts.getRawParameterValue ("noise")->load();
    params.fold = apvts.getRawParameterValue ("fold")->load();
    params.timbre = apvts.getRawParameterValue ("timbre")->load();
    params.lpgTone = apvts.getRawParameterValue ("lpgTone")->load();
    params.body = apvts.getRawParameterValue ("body")->load();
    params.drive = apvts.getRawParameterValue ("drive")->load();
    params.stereo = apvts.getRawParameterValue ("stereo")->load();
    params.tune = apvts.getRawParameterValue ("tune")->load();
    return params;
}

void WestCoastDrumMachineAudioProcessor::renderVoices (juce::AudioBuffer<float>& buffer,
                                                       const juce::MidiBuffer& midiMessages,
                                                       const RenderParams& params)
{
    struct ScheduledEvent
    {
        int samplePosition = 0;
        juce::MidiMessage message;
    };

    std::vector<ScheduledEvent> events;
    events.reserve (static_cast<std::size_t> (midiMessages.getNumEvents()));

    for (const auto metadata : midiMessages)
        events.push_back ({ metadata.samplePosition, metadata.getMessage() });

    std::sort (events.begin(), events.end(),
               [] (const auto& left, const auto& right) { return left.samplePosition < right.samplePosition; });

    const auto numChannels = buffer.getNumChannels();
    const auto numSamples = buffer.getNumSamples();
    const auto driveGain = juce::jmap (params.drive, 1.0f, 8.0f);

    std::size_t nextEvent = 0;
    for (int sampleIndex = 0; sampleIndex < numSamples; ++sampleIndex)
    {
        while (nextEvent < events.size() && events[nextEvent].samplePosition <= sampleIndex)
        {
            handleMidiEvent (events[nextEvent].message, params);
            ++nextEvent;
        }

        auto left = 0.0f;
        auto right = 0.0f;

        for (auto& voice : voices)
        {
            if (! voice.isActive())
                continue;

            const auto samplePair = voice.render (params);
            left += samplePair.left;
            right += samplePair.right;
        }

        left = std::tanh (left * driveGain);
        right = std::tanh (right * driveGain);

        if (numChannels == 1)
        {
            buffer.setSample (0, sampleIndex, 0.5f * (left + right));
            continue;
        }

        buffer.setSample (0, sampleIndex, left);
        if (numChannels > 1)
            buffer.setSample (1, sampleIndex, right);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WestCoastDrumMachineAudioProcessor();
}
