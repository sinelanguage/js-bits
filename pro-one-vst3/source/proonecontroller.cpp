#include "proonecontroller.h"

#include "parameters.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ustring.h"
#include "public.sdk/source/vst/utility/parameter.h"

namespace Steinberg::Vst::ProOne {

tresult PLUGIN_API ProOneController::initialize(FUnknown* context) {
    const tresult result = EditControllerEx1::initialize(context);
    if (result != kResultOk) {
        return result;
    }

    parameters.addParameter(new RangeParameter(USTRING("Volume"), kParamVolume, USTRING(""), 0.0, 1.0, 0.80));
    parameters.addParameter(new RangeParameter(USTRING("Glide"), kParamGlide, USTRING(""), 0.0, 1.0, 0.00));

    parameters.addParameter(new RangeParameter(USTRING("Osc A Shape"), kParamOscAShape, USTRING(""), 0.0, 1.0, 0.00));
    parameters.addParameter(new RangeParameter(USTRING("Osc A Pulse Width"), kParamOscAPulseWidth, USTRING("%"), 5.0, 95.0, 50.0));
    parameters.addParameter(new RangeParameter(USTRING("Osc A Tune"), kParamOscASemitone, USTRING("st"), -24.0, 24.0, 0.0, 48));

    parameters.addParameter(new RangeParameter(USTRING("Osc B Shape"), kParamOscBShape, USTRING(""), 0.0, 1.0, 0.00));
    parameters.addParameter(new RangeParameter(USTRING("Osc B Pulse Width"), kParamOscBPulseWidth, USTRING("%"), 5.0, 95.0, 50.0));
    parameters.addParameter(new RangeParameter(USTRING("Osc B Tune"), kParamOscBSemitone, USTRING("st"), -24.0, 24.0, 12.0, 48));
    parameters.addParameter(new RangeParameter(USTRING("Osc B Fine"), kParamOscBFine, USTRING("ct"), -50.0, 50.0, 0.0));

    parameters.addParameter(new RangeParameter(USTRING("Osc Mix"), kParamOscMix, USTRING(""), 0.0, 1.0, 0.50));
    parameters.addParameter(new RangeParameter(USTRING("Sub Level"), kParamSubLevel, USTRING(""), 0.0, 1.0, 0.20));
    parameters.addParameter(new RangeParameter(USTRING("Noise Level"), kParamNoiseLevel, USTRING(""), 0.0, 1.0, 0.02));

    parameters.addParameter(new RangeParameter(USTRING("Filter Cutoff"), kParamFilterCutoff, USTRING(""), 0.0, 1.0, 0.65));
    parameters.addParameter(new RangeParameter(USTRING("Filter Resonance"), kParamFilterResonance, USTRING(""), 0.0, 1.0, 0.15));
    parameters.addParameter(new RangeParameter(USTRING("Filter Env Amt"), kParamFilterEnvAmount, USTRING(""), -1.0, 1.0, 0.35));
    parameters.addParameter(new RangeParameter(USTRING("Filter Key Track"), kParamFilterKeyTrack, USTRING(""), 0.0, 1.0, 0.45));

    parameters.addParameter(new RangeParameter(USTRING("Filter Attack"), kParamFilterAttack, USTRING(""), 0.0, 1.0, 0.08));
    parameters.addParameter(new RangeParameter(USTRING("Filter Decay"), kParamFilterDecay, USTRING(""), 0.0, 1.0, 0.35));
    parameters.addParameter(new RangeParameter(USTRING("Filter Sustain"), kParamFilterSustain, USTRING(""), 0.0, 1.0, 0.00));
    parameters.addParameter(new RangeParameter(USTRING("Filter Release"), kParamFilterRelease, USTRING(""), 0.0, 1.0, 0.20));

    parameters.addParameter(new RangeParameter(USTRING("Amp Attack"), kParamAmpAttack, USTRING(""), 0.0, 1.0, 0.00));
    parameters.addParameter(new RangeParameter(USTRING("Amp Decay"), kParamAmpDecay, USTRING(""), 0.0, 1.0, 0.25));
    parameters.addParameter(new RangeParameter(USTRING("Amp Sustain"), kParamAmpSustain, USTRING(""), 0.0, 1.0, 0.80));
    parameters.addParameter(new RangeParameter(USTRING("Amp Release"), kParamAmpRelease, USTRING(""), 0.0, 1.0, 0.20));

    parameters.addParameter(new RangeParameter(USTRING("LFO Rate"), kParamLfoRate, USTRING(""), 0.0, 1.0, 0.35));
    parameters.addParameter(new RangeParameter(USTRING("LFO Pitch Amt"), kParamLfoPitchAmount, USTRING(""), 0.0, 1.0, 0.00));
    parameters.addParameter(new RangeParameter(USTRING("LFO Filter Amt"), kParamLfoFilterAmount, USTRING(""), 0.0, 1.0, 0.15));

    return kResultOk;
}

tresult PLUGIN_API ProOneController::setComponentState(IBStream* state) {
    return readState(state);
}

tresult PLUGIN_API ProOneController::setState(IBStream* state) {
    return readState(state);
}

tresult PLUGIN_API ProOneController::getState(IBStream* state) {
    if (state == nullptr) {
        return kResultFalse;
    }

    IBStreamer streamer(state, kLittleEndian);
    for (uint32 index = 0; index < static_cast<uint32>(kNumParameters); ++index) {
        if (!streamer.writeDouble(getParamNormalized(index))) {
            return kResultFalse;
        }
    }
    return kResultOk;
}

tresult ProOneController::readState(IBStream* state) {
    if (state == nullptr) {
        return kResultFalse;
    }

    IBStreamer streamer(state, kLittleEndian);
    for (uint32 index = 0; index < static_cast<uint32>(kNumParameters); ++index) {
        double value = 0.0;
        if (!streamer.readDouble(value)) {
            return kResultFalse;
        }
        setParamNormalized(index, value);
    }
    return kResultOk;
}

} // namespace Steinberg::Vst::ProOne
