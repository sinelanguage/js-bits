#include "proonecontroller.h"

#include "parameters.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/funknownimpl.h"
#include "pluginterfaces/base/ustring.h"
#include "public.sdk/source/vst/vstparameters.h"
#include "vstgui/plugin-bindings/vst3editor.h"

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
    parameters.addParameter(new RangeParameter(USTRING("Mod Wheel"), kParamModWheel, USTRING(""), 0.0, 1.0, 0.00));
    parameters.addParameter(new RangeParameter(USTRING("MW Pitch Depth"), kParamModWheelPitchDepth, USTRING(""), 0.0, 1.0, 0.25));
    parameters.addParameter(new RangeParameter(USTRING("MW Filter Depth"), kParamModWheelFilterDepth, USTRING(""), 0.0, 1.0, 0.35));

    auto* oscSync = new StringListParameter(USTRING("Osc Sync"), kParamOscSync);
    oscSync->appendString(USTRING("Off"));
    oscSync->appendString(USTRING("On"));
    parameters.addParameter(oscSync);
    parameters.addParameter(new RangeParameter(USTRING("Osc A FM From B"), kParamOscAFmFromB, USTRING(""), 0.0, 1.0, 0.00));

    auto* arpMode = new StringListParameter(USTRING("Arp Mode"), kParamArpMode);
    arpMode->appendString(USTRING("Off"));
    arpMode->appendString(USTRING("Up"));
    arpMode->appendString(USTRING("Down"));
    arpMode->appendString(USTRING("Up/Down"));
    arpMode->appendString(USTRING("Random"));
    parameters.addParameter(arpMode);
    parameters.addParameter(new RangeParameter(USTRING("Arp Rate"), kParamArpRate, USTRING(""), 0.0, 1.0, 0.35));
    parameters.addParameter(new RangeParameter(USTRING("Arp Gate"), kParamArpGate, USTRING(""), 0.0, 1.0, 0.70));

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
            break;
        }
        setParamNormalized(index, value);
    }
    return kResultOk;
}

IPlugView* PLUGIN_API ProOneController::createView(FIDString name) {
    if (name && FIDStringsEqual(name, ViewType::kEditor)) {
        return new VSTGUI::VST3Editor(this, "editor", "proone.uidesc");
    }
    return nullptr;
}

tresult PLUGIN_API ProOneController::queryInterface(const char* iid, void** obj) {
    QUERY_INTERFACE(iid, obj, IMidiMapping::iid, IMidiMapping)
    return EditControllerEx1::queryInterface(iid, obj);
}

tresult PLUGIN_API ProOneController::getMidiControllerAssignment(int32 busIndex, int16 /*channel*/, CtrlNumber midiControllerNumber, ParamID& id) {
    if (busIndex == 0 && midiControllerNumber == kCtrlModWheel) {
        id = kParamModWheel;
        return kResultTrue;
    }
    return kResultFalse;
}

} // namespace Steinberg::Vst::ProOne
