#include "nn/gfx.h"

// The original file name is unknown.

namespace nn {
namespace gfx {
namespace detail {

bool IsThinBinaryAvailable() { return true; }

decltype(&glslcCompilePreSpecialized) GetGlslcCompilePreSpecializedFunction() { return glslcCompilePreSpecialized; }

decltype(&glslcCompileSpecialized) GetGlslcCompileSpecializedFunction() { return glslcCompileSpecialized; }

decltype(&glslcInitialize) GetGlslcInitializeFunction() { return glslcInitialize; }

decltype(&glslcFinalize) GetGlslcFinalizeFunction() { return glslcFinalize; }

decltype(&glslcCompile) GetGlslcCompileFunction() { return glslcCompile; }

decltype(&glslcGetVersion) GetGlslcGetVersionFunction() { return glslcGetVersion; }

decltype(&glslcSetAllocator) GetGlslcSetAllocatorFunction() { return glslcSetAllocator; }

decltype(&glslcGetDefaultOptions) GetGlslcGetDefaultOptionsFunction() { return glslcGetDefaultOptions; }

} // namespace detail
} // namespace gfx
} // namespace nn
