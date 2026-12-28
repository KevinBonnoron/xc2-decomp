// No game string names this file: named after its header csvb/csvb_utility.h, like csvb/csvb_data.cpp.
#include "csvb/csvb_utility.h"

#include "ml/dev_file_th.h"
#include "ml/ml_mem.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace csvb {

void CCsvbUtility::EndianSwap4(void *value) {
  u8 *bytes = static_cast<u8 *>(value);
  u8 first = bytes[0];
  u8 second = bytes[1];
  u8 third = bytes[2];
  u8 fourth = bytes[3];
  bytes[0] = fourth;
  bytes[1] = third;
  bytes[2] = second;
  bytes[3] = first;
}

void CCsvbUtility::EndianSwap2(void *value) {
  u8 *bytes = static_cast<u8 *>(value);
  u8 first = bytes[0];
  bytes[0] = bytes[1];
  bytes[1] = first;
}

bool CCsvbUtility::LoadFile(const char *path, void **data, u32 *size) {
  mm::mtl::FixStr<256> fileName;
  ml::DevFileTh::normalizeDvdFileName(fileName, path);
  int fileSize = 0;
  ml::DevFileParamTh param;
  param._08 = ml::MlMem::getProductMem();
  param.unknown00 = fileName.c_str();
  param._58 = 0;
  *data = ml::DevFileTh::readFileBlock(param, &fileSize, nullptr);
  *size = fileSize;
  return true;
}

void CCsvbUtility::SaveFile(const char *path, const void *data, u32 size) { ml::DevFileTh::writeFileBlock(path, data, size, 0); }

int CCsvbUtility::GetCsvbFormat(const void *data) {
  // The game loads the magic as one word and extracts the four bytes first (0x710098beb4 to 0x710098bec4); the same tests through a `const u8 *` are 29 instructions, written on the word 13. The first
  // chain tests the bytes in memory order (the other 23 orders change the compare sequence).
  u32 magic = *static_cast<const u32 *>(data);
  u8 b0 = magic;
  u8 b1 = magic >> 8;
  u8 b2 = magic >> 16;
  u8 b3 = magic >> 24;
  if (b0 == 'C' && b1 == 'S' && b2 == 'V' && b3 == 'B') {
    return 0;
  }
  if (b0 == 'B' && b1 == 'V' && b2 == 'S' && b3 == 'C') {
    return 1;
  }
  return 2;
}

bool CCsvbUtility::GetCsvbInfo(stCsvbInfo &info, const void *data, u32 size, bool endianSwap) {
  const stCsvbInfo::unknown001 *header = static_cast<const stCsvbInfo::unknown001 *>(data);
  info.unknown00 = *header;
  if (endianSwap) {
    EndianSwap2(&info.unknown00.unknown04);
    EndianSwap2(&info.unknown00.unknown06);
    EndianSwap4(&info.unknown00.unknown08);
    EndianSwap4(&info.unknown00.unknown0c);
  }
  info.m_stCsvbRowInfo = reinterpret_cast<const stCsvbRowInfo *>(header + 1);
  info.m_stCsvbDataInfo = reinterpret_cast<const stCsvbDataInfo *>(reinterpret_cast<const u8 *>(info.m_stCsvbRowInfo) + info.unknown00.unknown04 * sizeof(stCsvbRowInfo));
  info.unknown20 = reinterpret_cast<const u8 *>(info.m_stCsvbDataInfo + info.unknown00.unknown06);
  info.unknown28 = reinterpret_cast<const char *>(info.unknown20 + info.unknown00.unknown08);
  return static_cast<size_t>(reinterpret_cast<const u8 *>(info.unknown28) + info.unknown00.unknown0c - static_cast<const u8 *>(data)) <= size;
}

CCsvbData::unknown001 *CCsvbUtility::CreateCsvbRows(mtl::ALLOC_HANDLE handle, const stCsvbRowInfo *rows, u16 count, bool endianSwap) {
  if (count == 0) {
    return nullptr;
  }
  CCsvbData::unknown001 *result = static_cast<CCsvbData::unknown001 *>(mtl::MemManager::allocate(handle, count * sizeof(CCsvbData::unknown001), 4, false, "no name", 0));
  u16 offset = 0;
  for (int i = 0; i < count; i++) {
    result[i].m_columCount = rows[i].unknown00;
    result[i].unknown02 = offset;
    if (endianSwap) {
      EndianSwap2(&result[i].m_columCount);
    }
    offset += result[i].m_columCount;
  }
  return result;
}

CCsvbData::unknown001 *CCsvbUtility::CreateCsvbRows(mm::mtl::IAllocator *allocator, const stCsvbRowInfo *rows, u16 count, bool endianSwap) {
  if (count == 0) {
    return nullptr;
  }
  CCsvbData::unknown001 *result = static_cast<CCsvbData::unknown001 *>(allocator->allocate(count * sizeof(CCsvbData::unknown001), 8));
  u16 offset = 0;
  for (int i = 0; i < count; i++) {
    result[i].m_columCount = rows[i].unknown00;
    result[i].unknown02 = offset;
    if (endianSwap) {
      EndianSwap2(&result[i].m_columCount);
    }
    offset += result[i].m_columCount;
  }
  return result;
}

} // namespace csvb
