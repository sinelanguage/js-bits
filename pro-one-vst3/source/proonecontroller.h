#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/base/ibstream.h"
#include "public.sdk/source/vst/vsteditcontroller.h"

namespace Steinberg::Vst::ProOne {

class ProOneController final : public EditControllerEx1 {
public:
    ProOneController() = default;
    ~ProOneController() SMTG_OVERRIDE = default;

    static FUnknown* createInstance(void*) {
        return static_cast<IEditController*>(new ProOneController());
    }

    tresult PLUGIN_API initialize(FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API setComponentState(IBStream* state) SMTG_OVERRIDE;
    tresult PLUGIN_API setState(IBStream* state) SMTG_OVERRIDE;
    tresult PLUGIN_API getState(IBStream* state) SMTG_OVERRIDE;

private:
    tresult readState(IBStream* state);
};

} // namespace Steinberg::Vst::ProOne
