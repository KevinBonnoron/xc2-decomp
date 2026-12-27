#pragma once
#include "ml/dev_file_accessor.h"
#include "mm_mtl/singleton.h"

namespace ml {

// _ZZN2mm3mtl12PtrSingletonIN2ml12DevFileErrorEE3sysEvE10s_instance (0x71014b9df0) names the class. The DevFileAccessor base is inferred from
// the three registrations in DevFileTh::DevFileTh (0x71007352dc); the base order follows DevFileNxTh and DevFileArchiveNx.
class DevFileError : public DevFileAccessor, public mm::mtl::PtrSingleton<DevFileError> {};

} // namespace ml
