#pragma once

#include <array>
#include <vector>

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/vst/ivstevents.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "public.sdk/source/vst/vstaudioeffect.h"

#include "parameters.h"
#include "synthengine.h"

namespace Steinberg::Vst::ProOne {

class ProOneProcessor final : public AudioEffect {
public:
    ProOneProcessor();
    ~ProOneProcessor() SMTG_OVERRIDE = default;

    static FUnknown* createInstance(void*) {
        return static_cast<IAudioProcessor*>(new ProOneProcessor());
    }

    tresult PLUGIN_API initialize(FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API terminate() SMTG_OVERRIDE;
    tresult PLUGIN_API setState(IBStream* state) SMTG_OVERRIDE;
    tresult PLUGIN_API getState(IBStream* state) SMTG_OVERRIDE;

    tresult PLUGIN_API setBusArrangements(SpeakerArrangement* inputs, int32 numIns, SpeakerArrangement* outputs, int32 numOuts) SMTG_OVERRIDE;
    tresult PLUGIN_API canProcessSampleSize(int32 symbolicSampleSize) SMTG_OVERRIDE;
    tresult PLUGIN_API setupProcessing(ProcessSetup& setup) SMTG_OVERRIDE;
    tresult PLUGIN_API setActive(TBool state) SMTG_OVERRIDE;
    tresult PLUGIN_API process(ProcessData& data) SMTG_OVERRIDE;

private:
    void applyParameterChanges(IParameterChanges* inputParameterChanges);
    void collectEvents(IEventList* eventList, int32 blockSize);

    std::array<double, static_cast<size_t>(kNumParameters)> parameterValues_ {kDefaultNormalizedValues};
    ProOneSynthEngine synthEngine_;
    std::vector<ScheduledEvent> scheduledEvents_;
};

} // namespace Steinberg::Vst::ProOne
