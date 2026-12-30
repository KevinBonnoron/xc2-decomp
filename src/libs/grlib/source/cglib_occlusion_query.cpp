#include "grlib/cglib_occlusion_query.h"

#include "grlib/cglib_buff_occlusion.h"
#include "grlib/cglib_mem_pool.h"
#include "grlib/cglib_pipeline.h"
#include "grlib/cglib_system_context.h"
#include "nvn/nvn.h"

namespace grlib {

CGLibOcclusionQuery::CGLibOcclusionQuery() : unknown00(nullptr), unknown08(0), unknown10(0), unknown12(0), unknown13(1) {}

void CGLibOcclusionQuery::release() {
  if (unknown00 != nullptr) {
    context::CGLibSystemContext::get()->unknowne38.freeID(unknown08);
    unknown00 = nullptr;
    unknown08 = 0;
  }
}

void CGLibOcclusionQuery::beginQuery() { nvnCommandBufferResetCounter(context::CGLibSystemContext::get()->unknown1070.unknown00, NVN_COUNTER_TYPE_SAMPLES_PASSED); }

void CGLibOcclusionQuery::endQuery() {
  context::CGLibSystemContext *context = context::CGLibSystemContext::get();
  u8 &writeIndex = unknown12;
  if (unknown00 == nullptr) {
    unknown08 = context->unknowne38.allocID();
    unknown00 = context->unknowne38.m_buffer + context->unknowne38.unknown10 * unknown08;
    unknown0c = static_cast<u32>(reinterpret_cast<u64>(unknown00)) - static_cast<u32>(reinterpret_cast<u64>(context->unknown2458.unknown18));
    unknown10 = 0;
    writeIndex = 0;
    unknown13 = 0;
  }
  u32 offset = unknown0c + writeIndex * context::CGLibSystemContext::s_nvReportCounterSize;
  nvnCommandBufferReportCounter(context->unknown1070.unknown00, NVN_COUNTER_TYPE_SAMPLES_PASSED, nvnMemoryPoolGetBufferAddress(context->unknown2458.m_memoryPool) + offset);
  unknown10 |= 1 << writeIndex;
  writeIndex = !writeIndex;
  unknown13 = writeIndex;
}

u32 CGLibOcclusionQuery::getQueryPixel() {
  if (unknown10 & (1 << unknown13)) {
    return *reinterpret_cast<u32 *>(unknown00 + static_cast<u32>(context::CGLibSystemContext::s_nvReportCounterSize * unknown12));
  }
  return 0;
}

} // namespace grlib
