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
        float process(float frequency, float shape, float pulseWidth);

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
    void applyGlide();
    float nextLfoValue();
    float nextNoise();

    std::array<double, static_cast<size_t>(kNumParameters)> parameterValues_ {kDefaultNormalizedValues};

    double sampleRate_ {44100.0};
    double currentFrequencyHz_ {440.0};
    double targetFrequencyHz_ {440.0};
    int16 currentNote_ {-1};
    float noteVelocity_ {0.0f};
    bool gateOpen_ {false};
    float lfoPhase_ {0.0f};
    uint32_t noiseState_ {0x12345678u};

    Oscillator oscA_;
    Oscillator oscB_;
    Oscillator subOsc_;
    AdsrEnvelope ampEnvelope_;
    AdsrEnvelope filterEnvelope_;
    StateVariableFilter filter_;
    std::vector<int16> heldNotes_;
};

} // namespace Steinberg::Vst::ProOne
