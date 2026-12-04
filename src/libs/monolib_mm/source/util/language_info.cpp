#include "ml/language_info.h"

#include <string.h>

#include "ml/ml_mem.h"
#include "mtl/mem_manager.h"

namespace ml {

LanguageInfo::LanguageInfo() {
  unknown28 = nullptr;
  unknown30 = 0;
  m_ALLOC_HANDLE = mtl::ALLOC_HANDLE();
  m_languageInfoParam = nullptr;
  unknown18 = 0;
  unknown1c = 0;
  unknown08 = 0;
  unknown0c = 0;
}

LanguageInfo::~LanguageInfo() {
  unknown18 = 0;
  if (m_ALLOC_HANDLE.isValid() && m_languageInfoParam != nullptr) {
    mtl::MemManager::deallocate(m_languageInfoParam, 0, false);
    m_languageInfoParam = nullptr;
  }
  m_languageInfoParam = nullptr;
  unknown1c = 0;
  m_ALLOC_HANDLE = mtl::ALLOC_HANDLE();
}

void LanguageInfo::initialize(mtl::ALLOC_HANDLE) {
  LanguageInfo *info = get();
  info->m_languageInfoParam = static_cast<LanguageInfoParam *>(mtl::MemManager::allocate(info->m_ALLOC_HANDLE = MlMem::getProductMem(), 0x1a00, 0x10, false, "no name", 0));
  info->unknown18 = 0;
  info->unknown1c = 0x40;
}

// The result is the handle that getText takes: generation in the high half, entry index in the low half (0x7100758b44: `lsl w0, w9, #16; bfxil x0, x8, #0, #16`).
// The handle is built as a 64-bit value: with a `u32` result, or a mask applied to the 32-bit sum before the widening, InstCombine narrows the `or` to an `i32`
// `or` and the game's `bfxil x0` becomes `bfi w0` (141 against 140 instructions).
MLLANG_STRUCT *LanguageInfo::entryText(const LanguageInfoParam &param) {
  LanguageInfo *info = get();
  if ((info->unknown08 & 0xffff) == 0) {
    info->unknown08++;
  }
  u32 index = info->unknown18++;
  // 0x7100758978: the game copies 100 bytes (12 pointers and the fallback index, `mov w2, #0x64`), not the 104 of the padded struct.
  memcpy(&info->m_languageInfoParam[index], &param, 100);
  LanguageInfoParam &entry = info->m_languageInfoParam[info->unknown18 - 1];
  for (int i = 0; i < 12; i++) {
    if (entry.unknown00[i] == nullptr) {
      entry.unknown00[i] = entry.unknown00[entry.unknown60];
    }
  }
  return reinterpret_cast<MLLANG_STRUCT *>((static_cast<size_t>(info->unknown18 - 1) & 0xffff) | (info->unknown08 << 16));
}

const char *LanguageInfo::getText(MLLANG_STRUCT *text) {
  LanguageInfo *info = get();
  const LanguageInfoParam &entry = info->m_languageInfoParam[reinterpret_cast<size_t>(text) & 0xffff];
  return entry.unknown00[info->unknown0c];
}

} // namespace ml
