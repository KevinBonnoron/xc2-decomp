// No game string names this file: named after its header csvb/csvb_utility.h, like csvb/csvb_data.cpp.
#include "csvb/csvb_utility.h"

#include "ml/dev_file_th.h"
#include "ml/ml_mem.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

#include <string.h>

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

// Inferred role: read a four-byte cell from the unaligned value stream; original name unknown.
// The first three bytes are combined before reading the fourth at 0x710098c260 and 0x710098c3e8.
static inline u32 unknown001(const u8 *data, u32 pos, bool endianSwap) {
  u32 b0 = data[pos];
  u32 b1 = data[pos + 1];
  u32 b2 = data[pos + 2];
  u32 value = b0 | b1 << 8 | b2 << 16;
  u32 b3 = data[pos + 3];
  value |= b3 << 24;
  if (endianSwap) {
    u32 swapped = value;
    CCsvbUtility::EndianSwap4(&swapped);
    return swapped;
  }
  return value;
}

// Inferred role: expand the type table and packed values into cells for either allocator; original name unknown.
template <class Alloc> static inline CCsvbData::unknown002 *unknown002(Alloc alloc, const stCsvbDataInfo *info, u16 count, const u8 *data, const char *strings, bool endianSwap) {
  if (count == 0) {
    return nullptr;
  }
  CCsvbData::unknown002 *cells = static_cast<CCsvbData::unknown002 *>(alloc(count * sizeof(CCsvbData::unknown002)));
  u32 pos = 0;
  for (int i = 0; i < count; i++, ++info) {
    u16 raw = info->unknown00;
    u16 hi = raw >> 8;
    u16 first = endianSwap ? hi : raw;
    u16 second = endianSwap ? raw : hi;
    u32 type = (first & 0xff) | second << 8;
    switch (static_cast<u16>(type)) {
    case 0xfffc:
      cells[i].m_type = 0;
      cells[i].unknown08.unknown00 = static_cast<s8>(data[pos]);
      pos++;
      break;
    case 0xfffd: {
      cells[i].m_type = 0;
      s16 value = data[pos] | data[pos + 1] << 8;
      pos += 2;
      if (endianSwap) {
        CCsvbUtility::EndianSwap2(&value);
      }
      cells[i].unknown08.unknown00 = value;
      break;
    }
    case 0xfffe: {
      cells[i].m_type = 0;
      cells[i].unknown08.unknown00 = unknown001(data, pos, endianSwap);
      pos += 4;
      break;
    }
    case 0xffff: {
      cells[i].m_type = 1;
      u32 bits = unknown001(data, pos, endianSwap);
      f32 value;
      memcpy(&value, &bits, sizeof(value));
      cells[i].unknown08.unknown00_1 = value;
      pos += 4;
      break;
    }
    default:
      if ((type & 0xffff) == 0xfffb) {
        cells[i].m_type = 2;
        cells[i].unknown08.unknown00 = 0;
      } else {
        cells[i].m_type = 3;
        cells[i].unknown08.unknown00_2 = strings + (type & 0xffff);
      }
      break;
    }
  }
  return cells;
}

CCsvbData::unknown002 *CCsvbUtility::CreateCsvbData(mtl::ALLOC_HANDLE handle, const stCsvbDataInfo *info, u16 count, const u8 *data, const char *strings, bool endianSwap) {
  return unknown002([handle](size_t size) { return mtl::MemManager::allocate(handle, size, 4, false, "no name", 0); }, info, count, data, strings, endianSwap);
}

CCsvbData::unknown002 *CCsvbUtility::CreateCsvbData(mm::mtl::IAllocator *allocator, const stCsvbDataInfo *info, u16 count, const u8 *data, const char *strings, bool endianSwap) {
  return unknown002([allocator](size_t size) { return allocator->allocate(size, 8); }, info, count, data, strings, endianSwap);
}

} // namespace csvb
