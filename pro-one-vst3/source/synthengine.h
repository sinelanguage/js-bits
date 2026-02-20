#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "parameters.h"

namespace Steinberg::Vst::ProOne {

struct ScheduledEvent {
    int32 sampleOffset {0};
    bool isNoteOn {false};
    int16 pitch {0};
    float velocity {0.0f};
};

class ProOneSynthEngine {
public:
    ProOneSynthEngine();

    void setSampleRate(double sampleRate);
    void reset();

    void setParameterNormalized(ParameterID parameterID, double normalizedValue);
    double getParameterNormalized(ParameterID parameterID) const;

    void noteOn(int16 pitch, float velocity);
    void noteOff(int16 pitch);

    void render(float** outputs, int32 numOutputs, int32 numSamples, const std::vector<ScheduledEvent>& events);

private:
    class Oscillator {
    public:
        void setSampleRate(double sampleRate);
        void reset();
        float process(float frequency, float shape, float pulseWidth, bool hardSyncReset = false, bool* wrapped = nullptr);

    private:
        static float polyBlep(float phase, float delta);

        float phase_ {0.0f};
        double sampleRate_ {44100.0};
    };

    class AdsrEnvelope {
    public:
        void setSampleRate(double sampleRate);
        void reset();
        void setTimes(float attackSeconds, float decaySeconds, float sustainLevel, float releaseSeconds);
        void noteOn();
        void noteOff();
        float process();
        bool isIdle() const;

    private:
        enum class Stage {
            kIdle,
            kAttack,
            kDecay,
            kSustain,
            kRelease
        };

        Stage stage_ {Stage::kIdle};
        double sampleRate_ {44100.0};
        float attackSeconds_ {0.001f};
        float decaySeconds_ {0.1f};
        float sustainLevel_ {1.0f};
        float releaseSeconds_ {0.1f};
        float value_ {0.0f};
        float releaseDecrement_ {0.0f};
    };

    class StateVariableFilter {
    public:
        void setSampleRate(double sampleRate);
        void reset();
        float process(float input, float cutoffHz, float resonanceNormalized);

    private:
        double sampleRate_ {44100.0};
        float ic1eq_ {0.0f};
        float ic2eq_ {0.0f};
    };

    float renderSample();
    void updateEnvelopeSettings();
    void updateArpeggiator();
    void rebuildArpNotes();
    int16 selectNextArpNote();
    void applyGlide();
    float nextLfoValue();
    float nextNoise();
    bool isArpEnabled() const;
    int getArpMode() const;

    std::array<double, static_cast<size_t>(kNumParameters)> parameterValues_ {kDefaultNormalizedValues};

    double sampleRate_ {44100.0};
    double currentFrequencyHz_ {440.0};
    double targetFrequencyHz_ {440.0};
    int16 currentNote_ {-1};
    float noteVelocity_ {0.0f};
    bool gateOpen_ {false};
    float lfoPhase_ {0.0f};
    float modWheelSmoother_ {0.0f};
    uint32_t noiseState_ {0x12345678u};
    int16 arpCurrentNote_ {-1};
    int arpIndex_ {0};
    int arpDirection_ {1};
    int32 arpSampleInStep_ {0};
    bool arpGateActive_ {false};

    Oscillator oscA_;
    Oscillator oscB_;
    Oscillator subOsc_;
    AdsrEnvelope ampEnvelope_;
    AdsrEnvelope filterEnvelope_;
    StateVariableFilter filter_;
    std::vector<int16> heldNotes_;
    std::vector<int16> arpNotes_;
    bool arpNotesDirty_ {true};
};

} // namespace Steinberg::Vst::ProOne
