#pragma once
// IWYU pragma: private, include "gmk/gmk_list.h"
#include "bdat.h"
#include "framework/memory/framework_memory.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace gmk {

template <typename T, typename BDAT_INFO, u32 MAGIC, u32 VERSION, typename GOB>
bool TGmkList<T, BDAT_INFO, MAGIC, VERSION, GOB>::initGmkBdatInfo(BDAT_INFO &bdatInfo, int &index, const AGmkBase &gmk) {
  if (createInfo.unknown114.empty()) {
    return false;
  }
  const char *name = gmk.m_createBaseInfo.unknown10->unknown00;
  if (name == nullptr || name[0] == '\0') {
    return false;
  }
  u8 *bdat = getBindedBdatFp();
  int top = Bdat::getIdTop(bdat);
  int end = top + Bdat::getIdCount(bdat);
  int found = -1;
  for (int id = top; id < end; id++) {
    const char *rowName = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "name", id, BDAT_TYPE_UNKNOWN_7));
    if (rowName == nullptr) {
      continue;
    }
    if (__builtin_strcmp(rowName, name) == 0) {
      found = id;
      break;
    }
  }
  if (found >= 0) {
    index = found;
    bdatInfo.create(getBindedBdatFp(), found, gmk);
    return true;
  }
  return false;
}

template <typename T, typename BDAT_INFO, u32 MAGIC, u32 VERSION, typename GOB> void TGmkList<T, BDAT_INFO, MAGIC, VERSION, GOB>::createGmk(void *data) {
  if (data == nullptr) {
    return;
  }
  disposeGmk();
  unknown090 *header = static_cast<unknown090 *>(data);
  if (header->unknown00 != LVB_UNKNOWN_1112299084 || header->unknown08 != LVB_UNKNOWN_3) {
    dispose();
    return;
  }
  unknown072 *gobInfosLocal = nullptr;
  u8 *chunkBytes = static_cast<u8 *>(data) + sizeof(unknown090);
  for (; chunkBytes < static_cast<u8 *>(data) + header->unknown04; chunkBytes += reinterpret_cast<const unknown089 *>(chunkBytes)->unknown04) {
    bool isValidData = true;
    const unknown089 *chunk = reinterpret_cast<const unknown089 *>(chunkBytes);
    switch (chunk->unknown00) {
    case LVB_UNKNOWN_1297237592: {
      xformChunk = chunk;
      if (chunk->unknown08 != LVB_UNKNOWN_2) {
        isValidData = false;
        break;
      }
      Xform *xformTop = reinterpret_cast<Xform *>(chunkBytes + sizeof(unknown089));
      xforms = xformTop;
      if (createInfo.unknown002()) {
        mm::Mat44 listMatrix;
        createInfo.unknown003(listMatrix);
        u32 xformNum = xformChunk->unknown0c;
        for (u32 i = 0; i < xformNum; i++) {
          Xform &xform = xformTop[i];
          mm::Mat44 matrix;
          xform.toMatrix(matrix, true);
          matrix.unknown002(matrix, listMatrix);
          xform.unknown00.x = matrix.rows[3][0];
          xform.unknown00.y = matrix.rows[3][1];
          xform.unknown00.z = matrix.rows[3][2];
          mm::unknown002(matrix, xform.unknown10);
          xform.unknown10.x = -xform.unknown10.x;
          xform.unknown10.y = -xform.unknown10.y;
          xform.unknown10.z = -xform.unknown10.z;
        }
      }
      break;
    }
    case LVB_UNKNOWN_1330007625:
      gobInfoChunk = chunk;
      if (chunk->unknown08 != LVB_UNKNOWN_4) {
        isValidData = false;
        break;
      }
      gobInfosLocal = reinterpret_cast<unknown072 *>(chunkBytes + sizeof(unknown089));
      gobInfos = gobInfosLocal;
      break;
    case MAGIC:
      gmkChunk = chunk;
      if (chunk->unknown08 != VERSION) {
        isValidData = false;
        break;
      }
      gmkData = chunkBytes + sizeof(unknown089);
      break;
    case LVB_UNKNOWN_1196577875:
      strings = reinterpret_cast<const char *>(chunkBytes + sizeof(unknown089));
      break;
    }
    // Tested once after the switch: `dispose(); return;` in each case gives 772 instructions against 770 for GmkSalvageLocator (0x71006366a4).
    if (!isValidData) {
      dispose();
      return;
    }
  }
  if (gmkChunk == nullptr) {
    dispose();
    return;
  }
  if (strings != nullptr && (header->unknown10 & 1) == 0) {
    header->unknown10 |= 1;
    if (gobInfosLocal != nullptr) {
      u32 gobInfoNum = gobInfoChunk->unknown0c;
      for (u32 i = 0; i < gobInfoNum; i++) {
        gobInfosLocal[i].unknown00 += reinterpret_cast<u64>(strings);
      }
    }
    u32 gmkNum = gmkChunk->unknown0c;
    for (u32 i = 0; i < gmkNum; i++) {
      unknown022<GOB>(gmkData + gmkChunk->unknown10 * i, strings);
    }
  }
  this->data = data;
  u32 num = gmkChunk->unknown0c;
  if (!createInfo.unknown114.empty()) {
    bdatInfos.setAllocator(fw::FrameworkMemory::getAllocator(5));
    bdatInfos.reserve(num);
    bdatInfos.resize(num);
  }
  gmkInsts.setAllocator(fw::FrameworkMemory::getAllocator(5));
  gmkInsts.reserve(num, alignof(T));
  gmkInsts.resize(num);
  for (u32 i = 0; i < num; i++) {
    AGmkBase &gmk = gmkInsts[i];
    BDAT_INFO *bdatInfo = nullptr;
    int index;
    if (gmkChunk->unknown18 & 1) {
      AGmkBase::CreateBaseInfo baseInfo = AGmkBase::CreateBaseInfo();
      baseInfo.m_ownerGmkEnemyList = this;
      gmk.m_createBaseInfo = baseInfo;
      index = -1;
    } else {
      const unknown072 *gobInfo = &gobInfos[gmkChunk->unknown14 + i];
      AGmkBase::CreateBaseInfo baseInfo;
      baseInfo.m_ownerGmkEnemyList = this;
      baseInfo.m_xform = gobInfo != nullptr ? &xforms[gobInfo->unknown08] : nullptr;
      baseInfo.unknown10 = gobInfo;
      gmk.m_createBaseInfo = baseInfo;
      index = -1;
      if (!createInfo.unknown114.empty() && initGmkBdatInfo(bdatInfos[i], index, gmk)) {
        bdatInfo = &bdatInfos[i];
      }
    }
    AGmkBase::CreateInfo gmkCreateInfo;
    gmkCreateInfo.unknown00 = gmkChunk->unknown08;
    gmkCreateInfo.unknown08 = gmkData + gmkChunk->unknown10 * i;
    gmkCreateInfo.unknown10 = reinterpret_cast<const unknown071 *>(bdatInfo);
    gmkCreateInfo.unknown18 = index;
    gmk.create(gmkCreateInfo);
  }
}

// Inferred role: moves the points of a route point list by the matrix of the list; original name unknown.
template <typename T> static void unknown004(const IGmkList &list, mm::mtl::Vector<T> &gmkInsts) {
  if (!list.getCreateInfo().unknown002()) {
    return;
  }
  mm::Mat44 matrix;
  list.getCreateInfo().unknown003(matrix);
  u32 num = list.getInstNum();
  for (u32 i = 0; i < num; i++) {
    typename T::Data *gmkData = gmkInsts[i].getData();
    mm::Mat44 world;
    world.unknown007(gmkData->unknown00);
    world.unknown002(world, matrix);
    gmkData->unknown00 = world.unknown004();
  }
}

} // namespace gmk
