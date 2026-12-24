#include "dr/dr_res_mdo_lod_grp.h"

#include "dr/dr_res_mdo_lod_parts.h"

namespace ml {

DrResMdoLodGrp::DrResMdoLodGrp() : m_drResMdoLodParts(nullptr), unknown08(0), unknown0c(0), unknown10(0) {}

void DrResMdoLodGrp::setup(DrResMdoLodParts *parts, int partsNum, bool isFixed, bool isChange) {
  m_drResMdoLodParts = parts;
  unknown08 = partsNum;
  unknown10 = 0;
  if (isFixed) {
    unknown10 |= 1;
    if (isChange) {
      unknown10 |= 0x10;
    }
  } else {
    switch (parts->m_mdsMdlLodData->unknown16) {
    case 1:
      unknown10 |= 4;
      break;
    case 0:
      unknown10 |= 8;
      break;
    }
  }
}

bool DrResMdoLodGrp::update(DrResMdlLodArg &arg, u32 &flags) {
  if (unknown10 & 1) {
    if (unknown10 & 0x10) {
      unknown10 |= 0x20;
    }
    unknown0c = 0;
    return false;
  }
  bool isDisp = false;
  if (!arg.unknown10 && unknown10_1) {
    isDisp = true;
  }
  if (unknown10 & 4) {
    for (int i = 0; i < unknown08; i++) {
      m_drResMdoLodParts[i].calcPixel(arg, isDisp);
    }
  } else if (unknown10 & 8) {
    for (int i = 0; i < unknown08; i++) {
      m_drResMdoLodParts[i].calcPos(arg, isDisp);
    }
  } else {
    for (int i = 0; i < unknown08; i++) {
      m_drResMdoLodParts[i].calcAutoPixel(arg, isDisp);
    }
  }
  if (!isDisp) {
    m_drResMdoLodParts[unknown08 - 1].unknown14 |= 0x20;
  }
  int count = 0;
  bool isUpdate = false;
  for (int i = 0; i < unknown08; i++) {
    isUpdate |= m_drResMdoLodParts[i].update(count, arg);
  }
  if (count != 0) {
    unknown10 |= 2;
    if (count > 1) {
      for (int i = 0; i < unknown08; i++) {
        if (m_drResMdoLodParts[i].unknown14 & 8) {
          m_drResMdoLodParts[i].unknown14 |= 0x10;
          break;
        }
      }
    }
  } else {
    unknown10 &= ~2;
  }
  bool isFirst = true;
  for (int i = 0; i < unknown08; i++) {
    if (m_drResMdoLodParts[i].unknown10 > 0.0f) {
      flags |= 1 << i;
      if (isFirst) {
        unknown0c = i;
      }
      isFirst = false;
    }
  }
  if (m_drResMdoLodParts[0].unknown10 >= 0.001f) {
    unknown10 |= 0x20;
  } else {
    unknown10 &= ~0x20;
  }
  return isUpdate;
}

} // namespace ml
