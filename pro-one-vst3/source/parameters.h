#pragma once

#include <algorithm>
#include <array>
#include <cmath>

#include "pluginterfaces/vst/vsttypes.h"

namespace Steinberg::Vst::ProOne {

enum ParameterID : ParamID {
    kParamVolume = 0,
    kParamGlide,
    kParamOscAShape,
    kParamOscAPulseWidth,
    kParamOscASemitone,
    kParamOscBShape,
    kParamOscBPulseWidth,
    kParamOscBSemitone,
    kParamOscBFine,
    kParamOscMix,
    kParamSubLevel,
    kParamNoiseLevel,
    kParamFilterCutoff,
    kParamFilterResonance,
    kParamFilterEnvAmount,
    kParamFilterKeyTrack,
    kParamFilterAttack,
    kParamFilterDecay,
    kParamFilterSustain,
    kParamFilterRelease,
    kParamAmpAttack,
    kParamAmpDecay,
    kParamAmpSustain,
    kParamAmpRelease,
    kParamLfoRate,
    kParamLfoPitchAmount,
    kParamLfoFilterAmount,
    kParamModWheel,
    kParamModWheelPitchDepth,
    kParamModWheelFilterDepth,
    kParamOscSync,
    kParamOscAFmFromB,
    kParamArpMode,
    kParamArpRate,
    kParamArpGate,
    kNumParameters
};

inline constexpr std::array<double, static_cast<size_t>(kNumParameters)> kDefaultNormalizedValues = {
    0.80,  // Volume
    0.00,  // Glide
    0.00,  // Osc A Shape
    0.50,  // Osc A Pulse Width
    0.50,  // Osc A Tune (0 semitones)
    0.00,  // Osc B Shape
    0.50,  // Osc B Pulse Width
    0.75,  // Osc B Tune (+12 semitones)
    0.50,  // Osc B Fine (0 cents)
    0.50,  // Osc Mix
    0.20,  // Sub Level
    0.02,  // Noise Level
    0.65,  // Filter Cutoff
    0.15,  // Filter Resonance
    0.675, // Filter Env Amount (+0.35 plain)
    0.45,  // Filter Key Track
    0.08,  // Filter Attack
    0.35,  // Filter Decay
    0.00,  // Filter Sustain
    0.20,  // Filter Release
    0.00,  // Amp Attack
    0.25,  // Amp Decay
    0.80,  // Amp Sustain
    0.20,  // Amp Release
    0.35,  // LFO Rate
    0.00,  // LFO Pitch Amount
    0.15,  // LFO Filter Amount
    0.00,  // Mod Wheel
    0.25,  // Mod Wheel Pitch Depth
    0.35,  // Mod Wheel Filter Depth
    0.00,  // Oscillator Sync
    0.00,  // Osc B -> Osc A FM Amount
    0.00,  // Arp Mode (Off)
    0.35,  // Arp Rate
    0.70   // Arp Gate
};

inline double clamp01(double value) {
    return std::clamp(value, 0.0, 1.0);
}

inline double normToLinear(double normalized, double minValue, double maxValue) {
    return minValue + clamp01(normalized) * (maxValue - minValue);
}

inline double normToExp(double normalized, double minValue, double maxValue) {
    const double safeMin = std::max(minValue, 1e-6);
    const double t = clamp01(normalized);
    return safeMin * std::pow(maxValue / safeMin, t);
}

inline double normToBipolar(double normalized) {
    return clamp01(normalized) * 2.0 - 1.0;
}

inline double semitoneFromNormalized(double normalized) {
    return std::round(normToLinear(normalized, -24.0, 24.0));
}

inline double centsFromNormalized(double normalized) {
    return normToLinear(normalized, -50.0, 50.0);
}

inline double pulseWidthFromNormalized(double normalized) {
    return normToLinear(normalized, 0.05, 0.95);
}

inline double secondsFromNormalized(double normalized) {
    return normToExp(normalized, 0.001, 8.0);
}

inline int discreteFromNormalized(double normalized, int maxIndex) {
    if (maxIndex <= 0) {
        return 0;
    }
    return static_cast<int>(std::round(clamp01(normalized) * static_cast<double>(maxIndex)));
}

} // namespace Steinberg::Vst::ProOne
