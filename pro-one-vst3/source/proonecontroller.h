#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/vst/ivstmidicontrollers.h"
#include "public.sdk/source/vst/vsteditcontroller.h"

namespace Steinberg::Vst::ProOne {

class ProOneController final : public EditControllerEx1, public IMidiMapping {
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
    IPlugView* PLUGIN_API createView(FIDString name) SMTG_OVERRIDE;

    tresult PLUGIN_API getMidiControllerAssignment(int32 busIndex, int16 channel, CtrlNumber midiControllerNumber, ParamID& id) SMTG_OVERRIDE;

    DELEGATE_REFCOUNT(EditController)
    tresult PLUGIN_API queryInterface(const char* iid, void** obj) SMTG_OVERRIDE;

private:
    tresult readState(IBStream* state);
};

} // namespace Steinberg::Vst::ProOne
