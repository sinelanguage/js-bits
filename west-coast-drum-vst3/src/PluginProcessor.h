#pragma once

#include <JuceHeader.h>
#include <array>

class WestCoastDrumMachineAudioProcessor final : public juce::AudioProcessor
{
public:
    WestCoastDrumMachineAudioProcessor();
    ~WestCoastDrumMachineAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
#if ! JucePlugin_IsMidiEffect
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
#endif
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    struct StereoSample
    {
        float left = 0.0f;
        float right = 0.0f;
    };

    struct RenderParams
    {
        float decay = 0.4f;
        float punch = 0.6f;
        float click = 0.3f;
        float noise = 0.25f;
        float fold = 0.45f;
        float timbre = 0.5f;
        float lpgTone = 1800.0f;
        float body = 0.7f;
        float drive = 0.3f;
        float stereo = 0.35f;
        float tune = 0.0f;
    };

    struct Voice
    {
        void prepare (double newSampleRate);
        void start (int midiNote, float velocity, const RenderParams& params);
        StereoSample render (const RenderParams& params);
        bool isActive() const noexcept { return active; }
        float getCurrentEnvelope() const noexcept { return envelope; }
        void reset() noexcept;

    private:
        float noteToFrequency (int midiNote) const;

        bool active = false;
        int noteNumber = 60;
        float velocityLevel = 1.0f;
        float sampleRate = 44100.0f;
        float baseFrequency = 110.0f;
        float phase = 0.0f;
        float modPhase = 0.0f;
        float envelope = 0.0f;
        float envelopeDecay = 0.9995f;
        float pitchEnvelope = 0.0f;
        float pitchDecay = 0.995f;
        float clickEnvelope = 0.0f;
        float clickDecay = 0.90f;
        float filterState = 0.0f;
        float pan = 0.0f;
        float panLeftGain = 0.7071f;
        float panRightGain = 0.7071f;
        juce::Random random;
    };

    Voice& findVoiceToUse();
    void handleMidiEvent (const juce::MidiMessage& message, const RenderParams& params);
    RenderParams getRenderParams() const;
    void renderVoices (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midiMessages, const RenderParams& params);

    std::array<Voice, 16> voices {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WestCoastDrumMachineAudioProcessor)
};
