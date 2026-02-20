#include "pluginids.h"
#include "proonecontroller.h"
#include "prooneprocessor.h"

#include "public.sdk/source/main/pluginfactory.h"

using namespace Steinberg;
using namespace Steinberg::Vst;
using namespace Steinberg::Vst::ProOne;

BEGIN_FACTORY_DEF(kVendorName, "https://github.com", "mailto:noreply@example.com")

DEF_CLASS2(INLINE_UID_FROM_FUID(kProOneProcessorUID),
           PClassInfo::kManyInstances,
           kVstAudioEffectClass,
           kPluginName,
           Vst::kDistributable,
           PlugType::kInstrumentSynth,
           kPluginVersion,
           kVstVersionString,
           ProOneProcessor::createInstance)

DEF_CLASS2(INLINE_UID_FROM_FUID(kProOneControllerUID),
           PClassInfo::kManyInstances,
           kVstComponentControllerClass,
           "Pro One Clone Controller",
           0,
           "",
           kPluginVersion,
           kVstVersionString,
           ProOneController::createInstance)

END_FACTORY
