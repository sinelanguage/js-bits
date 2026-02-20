#pragma once

#include "pluginterfaces/base/funknown.h"

namespace Steinberg::Vst::ProOne {

static const FUID kProOneProcessorUID(0x6D616DA5, 0x67E34BBB, 0x9A968194, 0x799D4C15);
static const FUID kProOneControllerUID(0x5FA44AC5, 0xE9CF4298, 0xB7D6E640, 0xE86828D2);

inline constexpr const char* kPluginName = "Pro One Clone";
inline constexpr const char* kVendorName = "Cursor Audio";
inline constexpr const char* kPluginVersion = "1.0.0";

} // namespace Steinberg::Vst::ProOne
