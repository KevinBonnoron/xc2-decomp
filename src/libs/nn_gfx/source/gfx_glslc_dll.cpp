#include "nn/gfx.h"

// The original file name is unknown.

namespace nn {
namespace gfx {
namespace detail {

bool GlslcDll::Initialize() {
  unknown00 = GetGlslcCompilePreSpecializedFunction();
  unknown08 = GetGlslcCompileSpecializedFunction();
  unknown10 = GetGlslcInitializeFunction();
  unknown18 = GetGlslcFinalizeFunction();
  unknown20 = GetGlslcCompileFunction();
  unknown28 = GetGlslcGetVersionFunction();
  unknown30 = GetGlslcSetAllocatorFunction();
  unknown38 = GetGlslcGetDefaultOptionsFunction();
  return unknown00 != nullptr && unknown08 != nullptr && unknown10 != nullptr && unknown18 != nullptr && unknown20 != nullptr && unknown28 != nullptr && unknown30 != nullptr && unknown38 != nullptr;
}

void GlslcDll::Finalize() {}

bool GlslcDll::IsInitialized() const { return unknown00 != nullptr; }

} // namespace detail
} // namespace gfx
} // namespace nn
