#include "ms/ms_wrapper.h"

#include <string.h>

#include "ms/lms.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ms {

namespace {

// Inferred role: block of the LMS project data; original type name unknown. Layout from MsWrapper::getColorName (1.0.0: 0x710069c874).
struct unknown001 {
  const u8 *unknown00; // Inferred role: block data; original member name unknown.
  u8 _08[0x18 - 0x08];
};

// Inferred role: LMS project; original type name unknown, only the members MsWrapper::getColorName reads.
struct unknown002 {
  u8 _00[0x18];
  const unknown001 *unknown18; // Inferred role: blocks; original member name unknown.
  s32 unknown20;               // Inferred role: index of the color name block; original member name unknown.
  s32 unknown24;               // Inferred role: index of the color block; original member name unknown.
};

} // namespace

void *MsWrapper::m_pProj;
mtl::ALLOC_HANDLE MsWrapper::m_allocHandle;

void MsWrapper::init(mtl::ALLOC_HANDLE handle) {
  m_pProj = nullptr;
  m_allocHandle = handle;
  LMS_SetMemFuncs(myAlloc, myFree);
}

void *MsWrapper::myAlloc(size_t size) { return mtl::MemManager::allocate(m_allocHandle, size, 4, false, "no name", 0); }

void MsWrapper::myFree(void *pointer) { mtl::MemManager::deallocate(pointer, 0, false); }

void MsWrapper::regist(const char *path) { m_pProj = LMS_InitProject(path); }

void MsWrapper::unregist() {
  LMS_CloseProject(m_pProj);
  m_pProj = nullptr;
}

u32 MsWrapper::getColorNum() { return LMS_GetColorNum(m_pProj); }

bool MsWrapper::getColor(const char *name, LMSColor *color) { return LMS_GetColorByName(m_pProj, name, color) == 0; }

bool MsWrapper::getColor(u32 index, LMSColor *color) { return LMS_GetColor(m_pProj, index, color) == 0; }

bool MsWrapper::getColorName(u32 index, char *name, u32 size) {
  const unknown002 *project = static_cast<const unknown002 *>(m_pProj);
  if (project->unknown24 == -1) {
    return true;
  }
  if (*reinterpret_cast<const s32 *>(project->unknown18[project->unknown24].unknown00) <= static_cast<s32>(index)) {
    return false;
  }
  if (project->unknown20 == -1) {
    return false;
  }
  const u8 *table = project->unknown18[project->unknown20].unknown00;
  u32 count = *reinterpret_cast<const u32 *>(table);
  // Blob reader of the LMS color name block (0x710069c874): word 0 is the entry count, entry k is at offset word[2 + 2 * k] as a length-prefixed name followed by its color index.
  // The int word index `static_cast<int>(2 + 2 * i)` keeps the game's 32 bit sxtw index (a separately incremented `word` or a u32 index becomes a pointer walk), and
  // `&table[start + length]` adds start and length before the base (measured: 52/52 only with both).
  for (u32 i = 0; i < count; i++) {
    size_t offset = reinterpret_cast<const u32 *>(table)[static_cast<int>(2 + 2 * i)];
    size_t start = offset + 1;
    size_t length = table[offset];
    u32 value;
    memcpy(&value, &table[start + length], sizeof(value));
    if (value == index) {
      if (static_cast<s32>(length + 1) < static_cast<s32>(size)) {
        memcpy(name, table + start, length);
        name[length] = 0;
      }
      return true;
    }
  }
  return false;
}

s32 MsWrapper::getTagGroupNum() { return LMS_GetTagGroupNum(m_pProj); }

s32 MsWrapper::getTagNum(s32 group) { return LMS_GetTagNum(m_pProj, group); }

s32 MsWrapper::getTagParamNum(s32 group, s32 tag) { return LMS_GetTagParamNum(m_pProj, group, tag); }

s32 MsWrapper::getTagParamListItemNum(s32 group, s32 tag, s32 param) { return LMS_GetTagListItemNum(m_pProj, group, tag, param); }

const char *MsWrapper::getTagGroupName(s32 group) { return LMS_GetTagGroupName(m_pProj, group); }

const char *MsWrapper::getTagName(s32 group, s32 tag) { return LMS_GetTagName(m_pProj, group, tag); }

const char *MsWrapper::getTagParamName(s32 group, s32 tag, s32 param) { return LMS_GetTagParamName(m_pProj, group, tag, param); }

const char *MsWrapper::getTagParamListItemName(s32 group, s32 tag, s32 param, s32 item) { return LMS_GetTagListItemName(m_pProj, group, tag, param, item); }

s32 MsWrapper::getTagParamType(s32 group, s32 tag, s32 param) { return LMS_GetTagParamType(m_pProj, group, tag, param); }

} // namespace ms
