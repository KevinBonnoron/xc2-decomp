#include "dr/dr_res_mdo_seam_coli.h"
#include "dr/dr_res_bit_tbl.h"

namespace ml {

DrResMdoSeamColi::DrResMdoSeamColi(int index) : unknown08(nullptr), m_cache(nullptr), unknown28(nullptr), unknown38(0), unknown3c(index), unknown3e(0), unknown40(0), unknown42(0) {
  unknown10 = nullptr;
}

DrResMdoSeamColi::~DrResMdoSeamColi() {}

void DrResMdoSeamColi::createColi(const void *data, const MdsSeamColiData *coliData) {
  m_mdsSeamColiData = coliData;
  unknown28 = data;
  unknown3e = 0;
  unknown42 = 3;
  unknown38 = coliData->unknown38;
  if ((coliData->unknown54 & 0x40000000) != 0) {
    unknown42 = 0x403;
  } else if ((coliData->unknown54 & 0x80000000) != 0) {
    unknown42 = 0x803;
  }
}

bool DrResMdoSeamColi::update(const mm::Vec3 &position, const u32 *gblIdx, int seamIdx, const MdsSeamColiData *other) {
  if (unknown28 != nullptr) {
    if ((unknown42 & 0x10) != 0) {
      return true;
    }
    const MdsSeamColiData *data = m_mdsSeamColiData;
    bool isOut = false;
    if (data->unknown00[0] + 500.0f < position.x || data->unknown0c[0] - 500.0f > position.x || data->unknown00[2] + 500.0f < position.z || data->unknown0c[2] - 500.0f > position.z) {
      isOut = true;
    }
    if (data->unknown24 != 0 && ML_BIT_TEST(gblIdx, data->unknown24) != 0) {
      unknown3e = 60;
      isOut = true;
    }
    if (data->unknown26 != seamIdx) {
      unknown3e = 60;
      isOut = true;
    }
    if ((data->unknown54 & 0x40000000) != 0 && !isOut && other != nullptr &&
        (data->unknown00[0] < position.x || data->unknown0c[0] > position.x || data->unknown00[2] < position.z || data->unknown0c[2] > position.z) &&
        other->unknown002(position, data->unknown001(position))) {
      unknown3e = 60;
      isOut = true;
    }
    if (!isOut) {
      unknown3e = 0;
      if ((unknown42 & 2) == 0) {
        if ((unknown42 & 0x20) == 0) {
          unknown42 |= 2;
        }
        return false;
      }
      if ((unknown42 & 8) == 0) {
        return false;
      }
      unknown42 = (unknown42 & ~0x2a) | 0x20;
      return true;
    }
    unknown3e++;
    if ((unknown42 & 2) != 0) {
      if ((unknown42 & 8) == 0) {
        if (unknown3e >= 60) {
          unknown3e = 60;
        }
        return false;
      }
      unknown42 = (unknown42 & ~0x2a) | 0x20;
    }
    if (unknown3e >= 60) {
      unknown3e = 60;
      if ((unknown42 & 0x20) != 0) {
        unknown42 |= 4;
        return false;
      }
      unknown42 |= 0x10;
      return true;
    }
    return false;
  }
  unknown3e = 0;
  return false;
}

void DrResMdoSeamColi::release() {
  unknown28 = nullptr;
  unknown3e = 0;
  unknown42 = 0;
  m_cache = nullptr;
}

void DrResMdoSeamColi::setCache(DrResMdoSeamMemObj *cache) { m_cache = cache; }

} // namespace ml
