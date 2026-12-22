#pragma once
#include "bdat.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list.h"
#include "mm_math/mm_mat44.h"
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
