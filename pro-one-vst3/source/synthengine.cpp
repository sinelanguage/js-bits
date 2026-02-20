#include "synthengine.h"

#include <algorithm>
#include <cmath>

namespace Steinberg::Vst::ProOne {

namespace {

constexpr double kPi = 3.14159265358979323846;

double midiNoteToFrequency(int16 midiNote) {
    return 440.0 * std::pow(2.0, (static_cast<double>(midiNote) - 69.0) / 12.0);
}

float clampFloat(float value, float minValue, float maxValue) {
    return std::clamp(value, minValue, maxValue);
}

} // namespace

ProOneSynthEngine::ProOneSynthEngine() {
    reset();
}

void ProOneSynthEngine::setSampleRate(double sampleRate) {
    sampleRate_ = std::max(sampleRate, 1.0);
    oscA_.setSampleRate(sampleRate_);
    oscB_.setSampleRate(sampleRate_);
    subOsc_.setSampleRate(sampleRate_);
    ampEnvelope_.setSampleRate(sampleRate_);
    filterEnvelope_.setSampleRate(sampleRate_);
    filter_.setSampleRate(sampleRate_);
    updateEnvelopeSettings();
}

void ProOneSynthEngine::reset() {
    setSampleRate(sampleRate_);
    oscA_.reset();
    oscB_.reset();
    subOsc_.reset();
    ampEnvelope_.reset();
    filterEnvelope_.reset();
    filter_.reset();
    heldNotes_.clear();
    currentFrequencyHz_ = 440.0;
    targetFrequencyHz_ = 440.0;
    currentNote_ = -1;
    noteVelocity_ = 0.0f;
    gateOpen_ = false;
    lfoPhase_ = 0.0f;
    modWheelSmoother_ = 0.0f;
    noiseState_ = 0x12345678u;
    arpCurrentNote_ = -1;
    arpIndex_ = 0;
    arpDirection_ = 1;
    arpSampleInStep_ = 0;
    arpGateActive_ = false;
    arpNotes_.clear();
    arpNotesDirty_ = true;
}

void ProOneSynthEngine::setParameterNormalized(ParameterID parameterID, double normalizedValue) {
    if (parameterID >= kNumParameters) {
        return;
    }

    const bool wasArpEnabled = isArpEnabled();
    parameterValues_[static_cast<size_t>(parameterID)] = clamp01(normalizedValue);
    updateEnvelopeSettings();

    const bool nowArpEnabled = isArpEnabled();
    if (wasArpEnabled != nowArpEnabled) {
        arpCurrentNote_ = -1;
        arpSampleInStep_ = 0;
        arpGateActive_ = false;
        arpIndex_ = 0;
        arpDirection_ = 1;
        if (!nowArpEnabled && !heldNotes_.empty()) {
            currentNote_ = heldNotes_.back();
            targetFrequencyHz_ = midiNoteToFrequency(currentNote_);
            currentFrequencyHz_ = targetFrequencyHz_;
            gateOpen_ = true;
            ampEnvelope_.noteOn();
            filterEnvelope_.noteOn();
        }
    }
}

double ProOneSynthEngine::getParameterNormalized(ParameterID parameterID) const {
    if (parameterID >= kNumParameters) {
        return 0.0;
    }
    return parameterValues_[static_cast<size_t>(parameterID)];
}

void ProOneSynthEngine::noteOn(int16 pitch, float velocity) {
    heldNotes_.erase(std::remove(heldNotes_.begin(), heldNotes_.end(), pitch), heldNotes_.end());
    heldNotes_.push_back(pitch);
    arpNotesDirty_ = true;

    const bool wasGateOpen = gateOpen_;

    noteVelocity_ = clampFloat(velocity, 0.0f, 1.0f);

    if (isArpEnabled()) {
        gateOpen_ = true;
        if (heldNotes_.size() == 1) {
            arpSampleInStep_ = 0;
            arpCurrentNote_ = -1;
            arpGateActive_ = false;
        }
        return;
    }

    currentNote_ = pitch;
    targetFrequencyHz_ = midiNoteToFrequency(pitch);
    gateOpen_ = true;

    if (!wasGateOpen || getParameterNormalized(kParamGlide) < 1e-4) {
        currentFrequencyHz_ = targetFrequencyHz_;
    }

    ampEnvelope_.noteOn();
    filterEnvelope_.noteOn();
}

void ProOneSynthEngine::noteOff(int16 pitch) {
    heldNotes_.erase(std::remove(heldNotes_.begin(), heldNotes_.end(), pitch), heldNotes_.end());
    arpNotesDirty_ = true;

    if (isArpEnabled()) {
        if (heldNotes_.empty()) {
            gateOpen_ = false;
            currentNote_ = -1;
            arpCurrentNote_ = -1;
            arpGateActive_ = false;
            ampEnvelope_.noteOff();
            filterEnvelope_.noteOff();
        }
        return;
    }

    if (heldNotes_.empty()) {
        gateOpen_ = false;
        currentNote_ = -1;
        ampEnvelope_.noteOff();
        filterEnvelope_.noteOff();
        return;
    }

    currentNote_ = heldNotes_.back();
    targetFrequencyHz_ = midiNoteToFrequency(currentNote_);

    if (getParameterNormalized(kParamGlide) < 1e-4) {
        currentFrequencyHz_ = targetFrequencyHz_;
    }
}

void ProOneSynthEngine::render(float** outputs, int32 numOutputs, int32 numSamples, const std::vector<ScheduledEvent>& events) {
    if (outputs == nullptr || numOutputs <= 0 || numSamples <= 0) {
        return;
    }

    size_t eventIndex = 0;
    for (int32 sampleIndex = 0; sampleIndex < numSamples; ++sampleIndex) {
        while (eventIndex < events.size() && events[eventIndex].sampleOffset <= sampleIndex) {
            const auto& event = events[eventIndex];
            if (event.isNoteOn && event.velocity > 0.0f) {
                noteOn(event.pitch, event.velocity);
            } else {
                noteOff(event.pitch);
            }
            ++eventIndex;
        }

        const float sample = renderSample();
        for (int32 channel = 0; channel < numOutputs; ++channel) {
            if (outputs[channel] != nullptr) {
                outputs[channel][sampleIndex] = sample;
            }
        }
    }
}

float ProOneSynthEngine::renderSample() {
    if (isArpEnabled()) {
        updateArpeggiator();
    }

    applyGlide();

    const float lfoValue = nextLfoValue();
    const float modWheelTarget = static_cast<float>(getParameterNormalized(kParamModWheel));
    const float modWheelSmoothing = 1.0f - std::exp(-1.0f / static_cast<float>(sampleRate_ * 0.01));
    modWheelSmoother_ += (modWheelTarget - modWheelSmoother_) * modWheelSmoothing;

    const float oscAShape = static_cast<float>(getParameterNormalized(kParamOscAShape));
    const float oscAPulseWidth = static_cast<float>(pulseWidthFromNormalized(getParameterNormalized(kParamOscAPulseWidth)));
    const float oscATune = static_cast<float>(semitoneFromNormalized(getParameterNormalized(kParamOscASemitone)));

    const float oscBShape = static_cast<float>(getParameterNormalized(kParamOscBShape));
    const float oscBPulseWidth = static_cast<float>(pulseWidthFromNormalized(getParameterNormalized(kParamOscBPulseWidth)));
    const float oscBTune = static_cast<float>(semitoneFromNormalized(getParameterNormalized(kParamOscBSemitone)));
    const float oscBFine = static_cast<float>(centsFromNormalized(getParameterNormalized(kParamOscBFine)) / 100.0);

    const float lfoPitchBaseSemitones = static_cast<float>(normToLinear(getParameterNormalized(kParamLfoPitchAmount), 0.0, 1.5));
    const float modWheelPitchDepth = static_cast<float>(normToLinear(getParameterNormalized(kParamModWheelPitchDepth), 0.0, 6.0));
    const float lfoPitchSemitones = (lfoPitchBaseSemitones + modWheelPitchDepth * modWheelSmoother_) * lfoValue;

    const float oscABaseFrequency = static_cast<float>(currentFrequencyHz_ * std::pow(2.0, (oscATune + lfoPitchSemitones) / 12.0));
    const float oscBFrequency = static_cast<float>(currentFrequencyHz_ * std::pow(2.0, (oscBTune + oscBFine + lfoPitchSemitones) / 12.0));
    const float subFrequency = std::max(8.0f, oscABaseFrequency * 0.5f);

    bool oscBWrapped = false;
    const float oscBMono = oscB_.process(oscBFrequency, oscBShape, oscBPulseWidth, false, &oscBWrapped);
    const bool oscSyncEnabled = getParameterNormalized(kParamOscSync) >= 0.5;
    const float oscAFmAmount = static_cast<float>(normToLinear(getParameterNormalized(kParamOscAFmFromB), 0.0, 24.0));
    const float oscAFmSemitones = oscAFmAmount * oscBMono;
    const float oscAFrequency = oscABaseFrequency * static_cast<float>(std::pow(2.0, oscAFmSemitones / 12.0));
    const float oscAMono = oscA_.process(oscAFrequency, oscAShape, oscAPulseWidth, oscSyncEnabled && oscBWrapped, nullptr);
    const float subMono = subOsc_.process(subFrequency, 1.0f, 0.5f);
    const float noise = nextNoise();

    const float oscMix = static_cast<float>(getParameterNormalized(kParamOscMix));
    const float subLevel = static_cast<float>(getParameterNormalized(kParamSubLevel));
    const float noiseLevel = static_cast<float>(getParameterNormalized(kParamNoiseLevel));

    float mixed = oscAMono * (1.0f - oscMix) + oscBMono * oscMix;
    mixed += subMono * subLevel + noise * noiseLevel;
    mixed = std::tanh(mixed * 1.25f);

    const float filterEnv = filterEnvelope_.process();
    const float ampEnv = ampEnvelope_.process();

    const float filterCutoffBase = static_cast<float>(normToExp(getParameterNormalized(kParamFilterCutoff), 20.0, 18000.0));
    const float filterEnvAmount = static_cast<float>(normToBipolar(getParameterNormalized(kParamFilterEnvAmount)));
    const float filterKeyTrack = static_cast<float>(getParameterNormalized(kParamFilterKeyTrack));
    const float lfoFilterBaseSemitones = static_cast<float>(normToLinear(getParameterNormalized(kParamLfoFilterAmount), 0.0, 36.0));
    const float modWheelFilterDepth = static_cast<float>(normToLinear(getParameterNormalized(kParamModWheelFilterDepth), 0.0, 48.0));
    const float lfoFilterSemitones = (lfoFilterBaseSemitones + modWheelFilterDepth * modWheelSmoother_) * lfoValue;

    const float keyTrackingSemitones = filterKeyTrack * static_cast<float>((currentNote_ < 0 ? 60 : currentNote_) - 60);
    const float envSemitones = filterEnvAmount * filterEnv * 48.0f;
    const float cutoff = clampFloat(
        filterCutoffBase * static_cast<float>(std::pow(2.0, (envSemitones + keyTrackingSemitones + lfoFilterSemitones) / 12.0)),
        20.0f,
        static_cast<float>(sampleRate_ * 0.45));

    const float resonance = static_cast<float>(getParameterNormalized(kParamFilterResonance));
    float filtered = filter_.process(mixed, cutoff, resonance);
    filtered = std::tanh(filtered * 1.2f);

    const float volume = static_cast<float>(getParameterNormalized(kParamVolume));
    const float velocityScale = 0.25f + 0.75f * noteVelocity_;
    const float output = filtered * ampEnv * volume * velocityScale;

    if (!gateOpen_ && ampEnvelope_.isIdle()) {
        return 0.0f;
    }
    return output;
}

void ProOneSynthEngine::updateEnvelopeSettings() {
    const float filterAttack = static_cast<float>(secondsFromNormalized(getParameterNormalized(kParamFilterAttack)));
    const float filterDecay = static_cast<float>(secondsFromNormalized(getParameterNormalized(kParamFilterDecay)));
    const float filterSustain = static_cast<float>(getParameterNormalized(kParamFilterSustain));
    const float filterRelease = static_cast<float>(secondsFromNormalized(getParameterNormalized(kParamFilterRelease)));

    const float ampAttack = static_cast<float>(secondsFromNormalized(getParameterNormalized(kParamAmpAttack)));
    const float ampDecay = static_cast<float>(secondsFromNormalized(getParameterNormalized(kParamAmpDecay)));
    const float ampSustain = static_cast<float>(getParameterNormalized(kParamAmpSustain));
    const float ampRelease = static_cast<float>(secondsFromNormalized(getParameterNormalized(kParamAmpRelease)));

    filterEnvelope_.setTimes(filterAttack, filterDecay, filterSustain, filterRelease);
    ampEnvelope_.setTimes(ampAttack, ampDecay, ampSustain, ampRelease);
}

void ProOneSynthEngine::applyGlide() {
    const double glideSeconds = normToLinear(getParameterNormalized(kParamGlide), 0.0, 0.35);
    if (glideSeconds <= 1e-5) {
        currentFrequencyHz_ = targetFrequencyHz_;
        return;
    }

    const double coefficient = std::exp(-1.0 / (glideSeconds * sampleRate_));
    currentFrequencyHz_ = targetFrequencyHz_ + (currentFrequencyHz_ - targetFrequencyHz_) * coefficient;
}

void ProOneSynthEngine::updateArpeggiator() {
    rebuildArpNotes();
    if (arpNotes_.empty()) {
        if (arpGateActive_ || gateOpen_) {
            arpGateActive_ = false;
            gateOpen_ = false;
            currentNote_ = -1;
            arpCurrentNote_ = -1;
            ampEnvelope_.noteOff();
            filterEnvelope_.noteOff();
        }
        return;
    }

    const float rateHz = static_cast<float>(normToExp(getParameterNormalized(kParamArpRate), 0.5, 24.0));
    const int32 stepSamples = std::max<int32>(1, static_cast<int32>(std::round(sampleRate_ / std::max(0.1f, rateHz))));
    const float gateFraction = static_cast<float>(normToLinear(getParameterNormalized(kParamArpGate), 0.1, 0.98));
    const int32 gateSamples = std::clamp(static_cast<int32>(std::round(static_cast<float>(stepSamples) * gateFraction)), 1, stepSamples);

    if (arpSampleInStep_ <= 0 || arpSampleInStep_ >= stepSamples) {
        arpSampleInStep_ = 0;

        if (arpCurrentNote_ < 0) {
            if (getArpMode() == 2) {
                arpIndex_ = static_cast<int>(arpNotes_.size()) - 1;
                arpDirection_ = -1;
            } else {
                arpIndex_ = 0;
                arpDirection_ = 1;
            }
        }

        arpCurrentNote_ = selectNextArpNote();
        currentNote_ = arpCurrentNote_;
        if (currentNote_ >= 0) {
            targetFrequencyHz_ = midiNoteToFrequency(currentNote_);
            if (!arpGateActive_ || getParameterNormalized(kParamGlide) < 1e-4) {
                currentFrequencyHz_ = targetFrequencyHz_;
            }
            gateOpen_ = true;
            arpGateActive_ = true;
            ampEnvelope_.noteOn();
            filterEnvelope_.noteOn();
        }
    }

    if (arpGateActive_ && arpSampleInStep_ >= gateSamples) {
        gateOpen_ = false;
        arpGateActive_ = false;
        ampEnvelope_.noteOff();
        filterEnvelope_.noteOff();
    }

    ++arpSampleInStep_;
}

void ProOneSynthEngine::rebuildArpNotes() {
    if (!arpNotesDirty_) {
        return;
    }

    arpNotes_ = heldNotes_;
    std::sort(arpNotes_.begin(), arpNotes_.end());
    arpNotes_.erase(std::unique(arpNotes_.begin(), arpNotes_.end()), arpNotes_.end());
    arpNotesDirty_ = false;

    if (arpNotes_.empty()) {
        arpIndex_ = 0;
        arpDirection_ = 1;
        return;
    }

    if (arpIndex_ >= static_cast<int>(arpNotes_.size())) {
        arpIndex_ = 0;
    }
}

int16 ProOneSynthEngine::selectNextArpNote() {
    if (arpNotes_.empty()) {
        return -1;
    }

    const int mode = getArpMode();
    const int noteCount = static_cast<int>(arpNotes_.size());

    switch (mode) {
        case 2: { // Down
            if (arpIndex_ < 0 || arpIndex_ >= noteCount) {
                arpIndex_ = noteCount - 1;
            }
            const int16 note = arpNotes_[arpIndex_];
            --arpIndex_;
            if (arpIndex_ < 0) {
                arpIndex_ = noteCount - 1;
            }
            return note;
        }

        case 3: { // Up/Down
            if (noteCount == 1) {
                return arpNotes_.front();
            }

            if (arpIndex_ < 0 || arpIndex_ >= noteCount) {
                arpIndex_ = 0;
                arpDirection_ = 1;
            }

            const int16 note = arpNotes_[arpIndex_];
            arpIndex_ += arpDirection_;
            if (arpIndex_ >= noteCount) {
                arpIndex_ = noteCount - 2;
                arpDirection_ = -1;
            } else if (arpIndex_ < 0) {
                arpIndex_ = 1;
                arpDirection_ = 1;
            }
            return note;
        }

        case 4: { // Random
            const float random = 0.5f * (nextNoise() + 1.0f);
            const int randomIndex = std::clamp(static_cast<int>(random * static_cast<float>(noteCount)), 0, noteCount - 1);
            return arpNotes_[randomIndex];
        }

        case 1: // Up
        default: {
            if (arpIndex_ < 0 || arpIndex_ >= noteCount) {
                arpIndex_ = 0;
            }
            const int16 note = arpNotes_[arpIndex_];
            arpIndex_ = (arpIndex_ + 1) % noteCount;
            return note;
        }
    }
}

float ProOneSynthEngine::nextLfoValue() {
    const float rateHz = static_cast<float>(normToExp(getParameterNormalized(kParamLfoRate), 0.1, 25.0));
    const float phaseIncrement = rateHz / static_cast<float>(sampleRate_);
    lfoPhase_ += phaseIncrement;
    if (lfoPhase_ >= 1.0f) {
        lfoPhase_ -= 1.0f;
    }
    return std::sin(static_cast<float>(2.0 * kPi) * lfoPhase_);
}

float ProOneSynthEngine::nextNoise() {
    noiseState_ ^= (noiseState_ << 13);
    noiseState_ ^= (noiseState_ >> 17);
    noiseState_ ^= (noiseState_ << 5);

    constexpr float invMax = 1.0f / 2147483648.0f;
    return static_cast<float>(static_cast<int32_t>(noiseState_ & 0x7fffffff)) * invMax * 2.0f - 1.0f;
}

bool ProOneSynthEngine::isArpEnabled() const {
    return getArpMode() != 0;
}

int ProOneSynthEngine::getArpMode() const {
    return discreteFromNormalized(getParameterNormalized(kParamArpMode), 4);
}

void ProOneSynthEngine::Oscillator::setSampleRate(double sampleRate) {
    sampleRate_ = std::max(sampleRate, 1.0);
}

void ProOneSynthEngine::Oscillator::reset() {
    phase_ = 0.0f;
}

float ProOneSynthEngine::Oscillator::process(float frequency, float shape, float pulseWidth, bool hardSyncReset, bool* wrapped) {
    if (wrapped != nullptr) {
        *wrapped = false;
    }

    const float nyquistSafe = static_cast<float>(sampleRate_ * 0.45);
    frequency = clampFloat(frequency, 0.0f, nyquistSafe);

    if (hardSyncReset) {
        phase_ = 0.0f;
    }

    const float delta = frequency / static_cast<float>(sampleRate_);
    phase_ += delta;
    bool localWrapped = false;
    if (phase_ >= 1.0f) {
        phase_ -= 1.0f;
        localWrapped = true;
    }
    if (wrapped != nullptr) {
        *wrapped = localWrapped;
    }

    const float phase = phase_;
    const float saw = (2.0f * phase - 1.0f) - polyBlep(phase, delta);

    pulseWidth = clampFloat(pulseWidth, 0.05f, 0.95f);
    float pulse = (phase < pulseWidth) ? 1.0f : -1.0f;
    pulse += polyBlep(phase, delta);

    float pulseEdgePhase = phase - pulseWidth;
    if (pulseEdgePhase < 0.0f) {
        pulseEdgePhase += 1.0f;
    }
    pulse -= polyBlep(pulseEdgePhase, delta);

    shape = clampFloat(shape, 0.0f, 1.0f);
    return saw + (pulse - saw) * shape;
}

float ProOneSynthEngine::Oscillator::polyBlep(float phase, float delta) {
    if (delta <= 0.0f || delta >= 1.0f) {
        return 0.0f;
    }

    if (phase < delta) {
        const float t = phase / delta;
        return t + t - t * t - 1.0f;
    }

    if (phase > 1.0f - delta) {
        const float t = (phase - 1.0f) / delta;
        return t * t + t + t + 1.0f;
    }

    return 0.0f;
}

void ProOneSynthEngine::AdsrEnvelope::setSampleRate(double sampleRate) {
    sampleRate_ = std::max(sampleRate, 1.0);
}

void ProOneSynthEngine::AdsrEnvelope::reset() {
    stage_ = Stage::kIdle;
    value_ = 0.0f;
    releaseDecrement_ = 0.0f;
}

void ProOneSynthEngine::AdsrEnvelope::setTimes(float attackSeconds, float decaySeconds, float sustainLevel, float releaseSeconds) {
    attackSeconds_ = std::max(attackSeconds, 0.0001f);
    decaySeconds_ = std::max(decaySeconds, 0.0001f);
    sustainLevel_ = clampFloat(sustainLevel, 0.0f, 1.0f);
    releaseSeconds_ = std::max(releaseSeconds, 0.0001f);
}

void ProOneSynthEngine::AdsrEnvelope::noteOn() {
    stage_ = Stage::kAttack;
    if (value_ < 0.0f) {
        value_ = 0.0f;
    }
}

void ProOneSynthEngine::AdsrEnvelope::noteOff() {
    stage_ = Stage::kRelease;
    releaseDecrement_ = value_ / std::max(1.0f, releaseSeconds_ * static_cast<float>(sampleRate_));
}

float ProOneSynthEngine::AdsrEnvelope::process() {
    switch (stage_) {
        case Stage::kIdle:
            value_ = 0.0f;
            break;

        case Stage::kAttack: {
            const float attackIncrement = 1.0f / std::max(1.0f, attackSeconds_ * static_cast<float>(sampleRate_));
            value_ += attackIncrement;
            if (value_ >= 1.0f) {
                value_ = 1.0f;
                stage_ = Stage::kDecay;
            }
            break;
        }

        case Stage::kDecay: {
            const float decayDecrement = (1.0f - sustainLevel_) / std::max(1.0f, decaySeconds_ * static_cast<float>(sampleRate_));
            value_ -= decayDecrement;
            if (value_ <= sustainLevel_) {
                value_ = sustainLevel_;
                stage_ = Stage::kSustain;
            }
            break;
        }

        case Stage::kSustain:
            value_ = sustainLevel_;
            break;

        case Stage::kRelease:
            value_ -= releaseDecrement_;
            if (value_ <= 0.0f) {
                value_ = 0.0f;
                stage_ = Stage::kIdle;
            }
            break;
    }

    return clampFloat(value_, 0.0f, 1.0f);
}

bool ProOneSynthEngine::AdsrEnvelope::isIdle() const {
    return stage_ == Stage::kIdle;
}

void ProOneSynthEngine::StateVariableFilter::setSampleRate(double sampleRate) {
    sampleRate_ = std::max(sampleRate, 1.0);
}

void ProOneSynthEngine::StateVariableFilter::reset() {
    ic1eq_ = 0.0f;
    ic2eq_ = 0.0f;
}

float ProOneSynthEngine::StateVariableFilter::process(float input, float cutoffHz, float resonanceNormalized) {
    cutoffHz = clampFloat(cutoffHz, 20.0f, static_cast<float>(sampleRate_ * 0.45));
    resonanceNormalized = clampFloat(resonanceNormalized, 0.0f, 1.0f);

    const float q = 0.5f + resonanceNormalized * 19.5f;
    const float k = 1.0f / q;
    const float g = std::tan(static_cast<float>(kPi) * cutoffHz / static_cast<float>(sampleRate_));
    const float denominator = 1.0f + g * (g + k);

    const float v1 = (ic1eq_ + g * (input - ic2eq_)) / denominator;
    const float v2 = ic2eq_ + g * v1;

    ic1eq_ = 2.0f * v1 - ic1eq_;
    ic2eq_ = 2.0f * v2 - ic2eq_;

    return v2;
}

} // namespace Steinberg::Vst::ProOne
