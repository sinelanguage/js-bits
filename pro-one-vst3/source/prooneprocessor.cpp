#include "prooneprocessor.h"

#include <algorithm>

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ustring.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"

#include "pluginids.h"

namespace Steinberg::Vst::ProOne {

ProOneProcessor::ProOneProcessor() {
    setControllerClass(kProOneControllerUID);
    scheduledEvents_.reserve(128);
    for (uint32 index = 0; index < static_cast<uint32>(kNumParameters); ++index) {
        synthEngine_.setParameterNormalized(static_cast<ParameterID>(index), parameterValues_[index]);
    }
}

tresult PLUGIN_API ProOneProcessor::initialize(FUnknown* context) {
    const tresult result = AudioEffect::initialize(context);
    if (result != kResultOk) {
        return result;
    }

    addEventInput(STR16("MIDI In"), 1);
    addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);
    return kResultOk;
}

tresult PLUGIN_API ProOneProcessor::terminate() {
    return AudioEffect::terminate();
}

tresult PLUGIN_API ProOneProcessor::setState(IBStream* state) {
    if (state == nullptr) {
        return kResultFalse;
    }

    IBStreamer streamer(state, kLittleEndian);
    for (uint32 index = 0; index < static_cast<uint32>(kNumParameters); ++index) {
        double value = 0.0;
        if (!streamer.readDouble(value)) {
            return kResultFalse;
        }
        value = clamp01(value);
        parameterValues_[index] = value;
        synthEngine_.setParameterNormalized(static_cast<ParameterID>(index), value);
    }

    return kResultOk;
}

tresult PLUGIN_API ProOneProcessor::getState(IBStream* state) {
    if (state == nullptr) {
        return kResultFalse;
    }

    IBStreamer streamer(state, kLittleEndian);
    for (uint32 index = 0; index < static_cast<uint32>(kNumParameters); ++index) {
        if (!streamer.writeDouble(parameterValues_[index])) {
            return kResultFalse;
        }
    }

    return kResultOk;
}

tresult PLUGIN_API ProOneProcessor::setBusArrangements(SpeakerArrangement* inputs, int32 numIns, SpeakerArrangement* outputs, int32 numOuts) {
    if (numIns != 0 || numOuts != 1 || outputs == nullptr || outputs[0] != SpeakerArr::kStereo) {
        return kResultFalse;
    }

    return AudioEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
}

tresult PLUGIN_API ProOneProcessor::canProcessSampleSize(int32 symbolicSampleSize) {
    return symbolicSampleSize == kSample32 ? kResultOk : kResultFalse;
}

tresult PLUGIN_API ProOneProcessor::setupProcessing(ProcessSetup& setup) {
    const tresult result = AudioEffect::setupProcessing(setup);
    if (result != kResultOk) {
        return result;
    }

    synthEngine_.setSampleRate(setup.sampleRate);
    return kResultOk;
}

tresult PLUGIN_API ProOneProcessor::setActive(TBool state) {
    if (state) {
        synthEngine_.reset();
        for (uint32 index = 0; index < static_cast<uint32>(kNumParameters); ++index) {
            synthEngine_.setParameterNormalized(static_cast<ParameterID>(index), parameterValues_[index]);
        }
    }
    return AudioEffect::setActive(state);
}

tresult PLUGIN_API ProOneProcessor::process(ProcessData& data) {
    applyParameterChanges(data.inputParameterChanges);
    collectEvents(data.inputEvents, data.numSamples);

    if (data.numOutputs <= 0 || data.outputs == nullptr || data.numSamples <= 0) {
        return kResultOk;
    }

    if (data.symbolicSampleSize != kSample32) {
        return kResultFalse;
    }

    AudioBusBuffers& outputBus = data.outputs[0];
    if (outputBus.channelBuffers32 == nullptr || outputBus.numChannels <= 0) {
        return kResultOk;
    }

    synthEngine_.render(outputBus.channelBuffers32, outputBus.numChannels, data.numSamples, scheduledEvents_);
    outputBus.silenceFlags = 0;
    return kResultOk;
}

void ProOneProcessor::applyParameterChanges(IParameterChanges* inputParameterChanges) {
    if (inputParameterChanges == nullptr) {
        return;
    }

    const int32 parameterCount = inputParameterChanges->getParameterCount();
    for (int32 parameterIndex = 0; parameterIndex < parameterCount; ++parameterIndex) {
        IParamValueQueue* queue = inputParameterChanges->getParameterData(parameterIndex);
        if (queue == nullptr) {
            continue;
        }

        const ParamID parameterID = queue->getParameterId();
        if (parameterID >= static_cast<ParamID>(kNumParameters)) {
            continue;
        }

        const int32 pointCount = queue->getPointCount();
        if (pointCount <= 0) {
            continue;
        }

        int32 sampleOffset = 0;
        ParamValue value = 0.0;
        for (int32 pointIndex = 0; pointIndex < pointCount; ++pointIndex) {
            if (queue->getPoint(pointIndex, sampleOffset, value) != kResultTrue) {
                continue;
            }

            const double normalized = clamp01(value);
            parameterValues_[parameterID] = normalized;
            synthEngine_.setParameterNormalized(static_cast<ParameterID>(parameterID), normalized);
        }
    }
}

void ProOneProcessor::collectEvents(IEventList* eventList, int32 blockSize) {
    scheduledEvents_.clear();

    if (eventList == nullptr || blockSize <= 0) {
        return;
    }

    const int32 eventCount = eventList->getEventCount();
    const int32 maxOffset = std::max<int32>(0, blockSize - 1);
    for (int32 eventIndex = 0; eventIndex < eventCount; ++eventIndex) {
        Event event {};
        if (eventList->getEvent(eventIndex, event) != kResultOk) {
            continue;
        }

        const int32 sampleOffset = std::clamp(event.sampleOffset, static_cast<int32>(0), maxOffset);
        switch (event.type) {
            case Event::kNoteOnEvent:
                scheduledEvents_.push_back({sampleOffset, true, event.noteOn.pitch, event.noteOn.velocity});
                break;
            case Event::kNoteOffEvent:
                scheduledEvents_.push_back({sampleOffset, false, event.noteOff.pitch, 0.0f});
                break;
            default:
                break;
        }
    }

    std::stable_sort(scheduledEvents_.begin(), scheduledEvents_.end(), [](const ScheduledEvent& lhs, const ScheduledEvent& rhs) {
        return lhs.sampleOffset < rhs.sampleOffset;
    });
}

} // namespace Steinberg::Vst::ProOne
