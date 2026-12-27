#pragma once
#include <stddef.h>

#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace ml {

struct MLLANG_STRUCT;

struct LanguageInfoParam {
  const char *unknown00[12]; // Inferred role: text per language; original member name unknown.
  u32 unknown60;             // Inferred role: fallback language; original member name unknown.
};

static_assert(offsetof(LanguageInfoParam, unknown60) == 0x60, "");

class LanguageInfo : public mm::mtl::PtrSingleton<LanguageInfo> {
public:
  LanguageInfo();
  ~LanguageInfo();
  static void initialize(mtl::ALLOC_HANDLE handle);
  // Name from the game symbol ml::LanguageInfo::entryText. Inferred role: copies the entry and returns its handle (generation in the high half, index in the low half),
  // the value getText takes as its MLLANG_STRUCT * (which reads only the low half of the pointer); the game has no caller of either function, and the original return
  // type is unknown: MLLANG_STRUCT * is the type of the paired getText parameter, a `size_t` result generates the same code.
  static MLLANG_STRUCT *entryText(const LanguageInfoParam &param);
  static const char *getText(MLLANG_STRUCT *text);

  u32 unknown08;                          // Inferred role: entry generation; original member name unknown.
  u32 unknown0c;                          // Inferred role: language index; original member name unknown.
  LanguageInfoParam *m_languageInfoParam; // Inferred role: entries; original member name unknown.
  u32 unknown18;                          // Inferred role: entry count; original member name unknown.
  u32 unknown1c;                          // Inferred role: entry max; original member name unknown.
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE;       // Inferred role: memory; original member name unknown.
  void *unknown28;                        // Inferred role: unused buffer; original member name unknown.
  u32 unknown30;                          // Inferred role: unused value; original member name unknown.
};

static_assert(offsetof(LanguageInfo, unknown08) == 0x08, "");
static_assert(offsetof(LanguageInfo, m_languageInfoParam) == 0x10, "");
static_assert(offsetof(LanguageInfo, m_ALLOC_HANDLE) == 0x20, "");
static_assert(offsetof(LanguageInfo, unknown28) == 0x28, "");
static_assert(offsetof(LanguageInfo, unknown30) == 0x30, "");

} // namespace ml
