#include "dr/dr_res_mdo_seam_wrk_low.h"
#include "mtl/mem_release.h"

#include <string.h>

#include "dr/dr_calc_clip_man.h"
#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_mdo_alp_tbl.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_base.h"
#include "grlib/cglib_vtx_instans.h"
#include "ml/align.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

f32 DrResMdoSeamWrkLow::SEAM_LOWEMAP_READ_CHECK = 4000.0f;

DrResMdoSeamWrkLow::DrResMdoSeamWrkLow()
    : m_mdoWrkMatRes(nullptr), m_drResMdoSeamMemObj(nullptr), m_drResMdoAlpTbl(nullptr), unknown88(nullptr), unknown9c(0), unknowna0(0), unknowna4(0), unknowna8(0), unknownac(0), unknownb0(0),
      unknownb4(0), unknownb6(0) {}

DrResMdoSeamWrkLow::~DrResMdoSeamWrkLow() { release(); }

void DrResMdoSeamWrkLow::release() {
  grlib::CGLibVtxInstans *instans = m_drResMdoAlpTbl;
  if (instans != nullptr) {
    instans->release();
    instans->~CGLibVtxInstans();
    m_drResMdoAlpTbl = nullptr;
  }
  MTL_SAFE_FREE(m_mdoWrkMatRes);
  MTL_SAFE_FREE(unknown88);
  unknown9c = 0;
  m_drResMdoSeamMemObj = nullptr;
}

void DrResMdoSeamWrkLow::setupWork(MdoWrkMatRes *matRes, grlib::CGLibTriUniformArray *uniforms, mtl::ALLOC_HANDLE handle, const MdsSeamLowMapHead *head, const MdsSeamLowData *data, u32 max) {
  unknown9c = 0;
  m_mdoWrkMatRes = matRes;
  unknown20 = data;
  m_mdsSeamLowMapHead = head;
  unknownb0 = data->unknown2c;
  matRes->unknowna0 = uniforms;
  u32 size = matRes->unknown20->unknown54 * sizeof(unknown504);
  if (head->unknown2c != 0) {
    size += DrResMdoAlpTbl::calcCntWorkSize(head->unknown2c);
  } else {
    size += DrResMdoAlpTbl::calcCntWorkSize(m_mdoWrkMatRes->unknown170);
  }
  size = unknown991<32>(size);
  unknown98 = (matRes->unknown30 / 32 + 1) * 4;
  unknown98 = (matRes->unknown30 << 8 | 0x80) + unknown98;
  unknown98 = unknown990<32>(unknown98);
  size += unknown98;
  unknown88 = mtl::MemManager::allocate(handle, size, 0x20, false, "no name", 0);
  unknown38 = static_cast<unknown504 *>(unknown88);
  u32 meshSize = matRes->unknown20->unknown54 * sizeof(unknown504);
  m_drResMdoAlpTbl = reinterpret_cast<DrResMdoAlpTbl *>(static_cast<u8 *>(unknown88) + meshSize);
  u32 offset;
  if (head->unknown2c != 0) {
    offset = meshSize + DrResMdoAlpTbl::createCnt(static_cast<u8 *>(unknown88) + meshSize, head->unknown2c);
  } else {
    offset = meshSize + DrResMdoAlpTbl::createCnt(static_cast<u8 *>(unknown88) + meshSize, m_mdoWrkMatRes->unknown170);
  }
  offset = unknown991<32>(offset);
  unknown90 = reinterpret_cast<u32 *>(static_cast<u8 *>(unknown88) + offset);
  offset += (matRes->unknown30 / 32 + 1) * 4;
  unknown48 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown50 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown58 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown60 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown68 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + offset);
  unknown70 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + (offset + 0x20));
  unknown78 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + (offset + 0x40));
  unknown80 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + (offset + 0x60));
  memset(unknown90, 0, unknown98);
  unknownb6 = 0;
}

void DrResMdoSeamWrkLow::changeMemCall() {
  m_mdsSeamLowMapHead = reinterpret_cast<const MdsSeamLowMapHead *>(m_drResMdoSeamMemObj->m_buffer);
  unknown9c |= 0x60;
}

bool DrResMdoSeamWrkLow::update(DrCalcViewWork *view, const mm::Vec3 &position, const u32 *hideBits, bool isOpen) {
  bool isRelease = false;
  unknown9c &= ~0x10;
  if (m_mdoWrkMatRes != nullptr) {
    if (m_drResMdoSeamMemObj->unknown24 & 2) {
      unknown9c |= 0x10;
      changeMemCall();
    }
    if (isOpen) {
      return true;
    }
    bool isHidden = false;
    for (int axis = 0; axis < 3; axis++) {
      if (unknown20->unknown00[axis] + SEAM_LOWEMAP_READ_CHECK < (&position.x)[axis] || unknown20->unknown0c[axis] - SEAM_LOWEMAP_READ_CHECK > (&position.x)[axis]) {
        isHidden = true;
        break;
      }
    }
    u16 id = unknown20->unknown30;
    if (id != 0 && ML_BIT_TEST(hideBits, id)) {
      if (unknownb4 < 10) {
        unknownb4 = 10;
      }
      isHidden = true;
    }
    if (isHidden) {
      unknownb4++;
      if (view->unknown9aa) {
        unknownb6 = 0;
      } else {
        unknownb6 -= 20;
        if (unknownb6 < 0) {
          unknownb6 = 0;
        }
      }
      if (unknownb4 > 13) {
        isRelease = true;
      }
    } else {
      unknownb4 = 0;
      if (view->unknown9aa) {
        unknownb6 = 255;
      } else {
        unknownb6 += 20;
        if (unknownb6 > 255) {
          unknownb6 = 255;
        }
      }
    }
  } else {
    unknownb4 = 0;
  }
  return isRelease;
}

bool DrResMdoSeamWrkLow::updateRenderList(DrCalcViewWork *view, DrCalcClipMan *clip, const DrResBitTbl &bits, const u32 *baseBits, const DrResMdoAlpTbl *alpha) {
  unknownac = 0;
  unknown9c &= ~4;
  if (unknownb4 >= 10) {
    return false;
  }
  if (clip->unknown7c & 6) {
    return false;
  }
  // Convert the unaligned center before reading the radius. Passing it directly to clipTest gives 263 instead of 264 instructions.
  const mm::Vec3 &center = unknown20->unknown18;
  if (!view->m_drCalcClipWorkViewPlane.clipTest(center, unknown20->unknown24)) {
    return false;
  }
  unknowna4 = 0;
  const u16 *index = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(m_mdsSeamLowMapHead) + m_mdsSeamLowMapHead->unknown24);
  auto submit = [this](const MdsMdlInfoHeader *info, u32 offset, const u16 *index, bool isFade) {
    ML_BIT_SET(unknown90, info->unknown0e);
    callRenderListLowMap(info, offset, *index, isFade);
    unknown9c |= 4;
  };
  // Sharing the entire inner loop also moves the model offset and count loads (262 instead of 264 instructions in updateRenderList).
  u16 base = unknown20->unknown32;
  if (!bits.unknown001(base)) {
    memset(unknown90, 0, unknown98);
    unknown9c &= ~8;
    bool isFade;
    f32 rate;
    if (unknownb6 == 0xff) {
      isFade = false;
      rate = 1.0f;
    } else {
      isFade = true;
      rate = unknownb6 / 255.0f;
    }
    const MdsMdlTopHeader *top = m_mdoWrkMatRes->m_mdsMdlTopHeader;
    for (s32 i = 0; i < m_mdoWrkMatRes->unknown170; i++, top++, index++) {
      m_drResMdoAlpTbl->unknown005(*index, rate);
      u32 offset = top->unknown00;
      s32 count = top->unknown04;
      const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(m_mdoWrkMatRes->unknown18 + offset);
      for (s32 j = 0; j < count; j++, info++, offset += sizeof(MdsMdlInfoHeader)) {
        submit(info, offset, index, isFade);
      }
    }
  } else if (baseBits != nullptr) {
    const MdsMdlTopHeader *top = m_mdoWrkMatRes->m_mdsMdlTopHeader;
    memset(unknown90, 0, unknown98);
    for (s32 i = 0; i < m_mdoWrkMatRes->unknown170; i++, top++, index++) {
      const size_t id = *index;
      u32 baseMask = ML_BIT_TEST(baseBits, id);
      // Both tests use the same fcmp (0x710088a428). Reusing isZero inside the partial test gives 262 instructions instead of 264;
      // caching the alpha reverses the fmul at 0x710088a470.
      bool isZero = alpha->unknown004(id) <= 0.0f;
      bool isPartial = alpha->unknown004(id) < 1.0f && !(alpha->unknown004(id) <= 0.0f);
      if (isZero || isPartial || baseMask == 0) {
        bool isFade;
        if (isPartial) {
          m_drResMdoAlpTbl->unknown005(id, unknownb6 / 255.0f * alpha->unknown004(id));
          unknown9c |= 8;
          isFade = true;
        } else {
          unknown9c &= ~8;
          if (unknownb6 != 0xff) {
            f32 rate = unknownb6 / 255.0f;
            m_drResMdoAlpTbl->unknown005(*index, rate);
            isFade = true;
          } else {
            m_drResMdoAlpTbl->unknown005(*index, 1.0f);
            isFade = false;
          }
        }
        u32 offset = top->unknown00;
        s32 count = top->unknown04;
        const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(m_mdoWrkMatRes->unknown18 + offset);
        for (s32 j = 0; j < count; j++, info++, offset += sizeof(MdsMdlInfoHeader)) {
          submit(info, offset, index, isFade);
        }
      }
    }
  }
  if (!(unknown9c & 4)) {
    return false;
  }
  m_drResMdoAlpTbl->updateInstace();
  return true;
}

void DrResMdoSeamWrkLow::callRenderListLowMap(const MdsMdlInfoHeader *info, u32 offset, int index, bool isFade) {
  int base = info->unknown0e * 8;
  if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_0) {
    unknownac |= 1;
    stockRenderListLowMap(base, 0, offset, index, isFade);
    if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) {
      unknownac |= 0x10;
      stockRenderListLowMap(base, 4, offset, index, false);
    }
  } else if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) {
    unknownac |= 0x10;
    stockRenderListLowMap(base, 4, offset, index, false);
  } else if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_6) {
    unknownac |= 0x20;
    stockRenderListLowMap(base, 5, offset, index, false);
  } else if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_3) {
    unknownac |= 2;
    stockRenderListLowMap(base, 1, offset, index, false);
  }
  if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_5) {
    unknownac |= 8;
    stockRenderListLowMap(base, 3, offset, index, false);
  }
  if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_2) {
    unknownac |= 4;
    stockRenderListLowMap(base, 2, offset, index, false);
  }
  if ((m_mdoWrkMatRes->unknown28 + info->unknown0e)->unknown04 & MdsMatInfoHeader::unknown015_23) {
    if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_6) {
      unknownac |= 0x200;
    } else {
      unknownac |= 0x100;
    }
  }
}

void DrResMdoSeamWrkLow::stockRenderListLowMap(int base, u32 kind, u32 offset, int index, bool isAlpha) {
  int slot = base + kind;
  unknown504 *entry = &unknown38[unknowna4];
  if (!isAlpha) {
    if (unknown50[slot] == nullptr) {
      unknown48[unknown68[kind] + m_mdoWrkMatRes->unknown30 * kind] = entry;
      unknown68[kind]++;
    } else {
      unknown50[slot]->unknown04 = unknowna4 + 1;
    }
    unknown50[slot] = entry;
    entry->unknown0a &= ~2;
  } else {
    if (unknown60[slot] == nullptr) {
      unknown58[unknown78[kind] + m_mdoWrkMatRes->unknown30 * kind] = entry;
      unknown78[kind]++;
    } else {
      unknown60[slot]->unknown04 = unknowna4 + 1;
    }
    unknown60[slot] = entry;
    if (unknown9c & 8) {
      entry->unknown0a |= 2;
    } else {
      entry->unknown0a &= ~2;
    }
  }
  entry->unknown08 = index;
  entry->unknown00 = offset;
  entry->unknown04 = 0;
  entry->unknown06 = 0;
  unknowna4++;
}

} // namespace ml
