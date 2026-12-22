#include "dr/dr_mdo_ctl_seam_low_map.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_ctl_seam.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_mdo_setup.h"
#include "dr/dr_res_mdo_seam_mem_man.h"
#include "dr/dr_res_mdo_seam_parm_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_base.h"
#include "dr/dr_res_mdo_seam_wrk_low.h"
#include "dr/dr_res_mdo_vertex.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace ml {
class DrResMdoAlpTbl;
class DrCalcClipMan;

DrMdoCtlSeamLowMap::DrMdoCtlSeamLowMap(int viewNum) : DrMdoCtlSeamBaseMap(viewNum) {}

void DrMdoCtlSeamLowMap::initLowMapParts(DrResMdoSeamWrkLow *low) {
  const u8 *data = low->m_drResMdoSeamMemObj->m_buffer;
  const MdsSeamLowMapHead *head = reinterpret_cast<const MdsSeamLowMapHead *>(data);
  MdoWrkMatRes *matRes = nullptr;
  initBaseMapMaterial(matRes, data + head->unknown0c, data + head->unknown08, data + head->unknown18, data + head->unknown20, data + head->unknown1c, 0);
  unknown30 = matRes;
  if (head->unknown10 != 0) {
    setupFixAnim(data + head->unknown10);
  }
  const MdsSeamLowData *table = reinterpret_cast<const MdsSeamLowData *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknownbc);
  // The game sign-extends the index of the entry (ldrsw, 0x71008249ec) and shifts the same member unsigned for the bit table below.
  const MdsSeamLowData *entry = &table[static_cast<s32>(low->unknowna0)];
  unknownc44 += entry->unknown2c;
  low->setupWork(matRes, unknownb28, m_drMan->unknown14, head, entry, 500);
  unknownb70[low->unknowna0 >> 5] |= 1 << (low->unknowna0 & 0x1f);
  unknownc02++;
}

void DrMdoCtlSeamLowMap::changeMemLowMapParts(DrResMdoSeamWrkLow *low) {
  MdoWrkMatRes *matRes = low->m_mdoWrkMatRes;
  const u8 *data = low->m_drResMdoSeamMemObj->m_buffer;
  const MdsSeamLowMapHead *head = reinterpret_cast<const MdsSeamLowMapHead *>(data);
  resetBaseMapMaterial(matRes, data + head->unknown0c, data + head->unknown08, data + head->unknown18, data + head->unknown20, data + head->unknown1c, 0);
  if (head->unknown10 != 0) {
    changeMemFixAnim(matRes, data + head->unknown10);
  }
}

void DrMdoCtlSeamLowMap::releaseLowMap() {
  DrResMdoSeamWrkLow *low = unknown2c8.unknown10.unknown00;
  while (low != nullptr) {
    DrResMdoSeamWrkLow *next = low->unknown08;
    releaseFreeSeamLow(low);
    low = next;
  }
  unknownc44 = 0;
}

void DrMdoCtlSeamLowMap::readLowMapCheck() {
  if ((unknownc7c & 0x80) == 0) {
    if (m_drResMdoSeamParmRead.unknown40 == 0 && (unknownc7c & 0x40) == 0) {
      DrResMdoSeamWrkLow::SEAM_LOWEMAP_READ_CHECK = m_drMan->unknown1d0c + 100.0f;
    } else {
      DrResMdoSeamWrkLow::SEAM_LOWEMAP_READ_CHECK = m_drMan->unknown1d0c + 0.5f;
    }
  } else if (m_drResMdoSeamParmRead.unknown40 == 0 && (unknownc7c & 0x40) == 0) {
    DrResMdoSeamWrkLow::SEAM_LOWEMAP_READ_CHECK = 250.0f;
  } else {
    DrResMdoSeamWrkLow::SEAM_LOWEMAP_READ_CHECK = 200.5f;
  }
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  bool isOpen = ((unknownc7c >> 12) & 1) != 0 || unknowncc8;
  DrResMdoSeamWrkLow *low = unknown2c8.unknown10.unknown00;
  while (low != nullptr) {
    bool isRelease = low->update(view, view->unknown400, m_drMan->m_gblIdx, isOpen);
    if (low->unknown9c & 0x10) {
      changeMemLowMapParts(low);
    }
    DrResMdoSeamWrkLow *next = low->unknown08;
    if (isRelease) {
      releaseFreeSeamLow(low);
    }
    low = next;
  }
  if ((unknownc7c & 0x81200) == 0 && unknownc02 < 8) {
    f32 margin = (unknownc7c & 0x80) == 0 ? m_drMan->unknown1d0c : 200.0f;
    const MdsSeamLowData *entry = reinterpret_cast<const MdsSeamLowData *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknownbc);
    s32 max = unknown1a8->unknownb8;
    // Same forms as readMpfModelCheck (decision 2026-11-14, rulings 7 and 8). unknownb70 is tested with `static_cast<u32>(i) >> 5` (lsr from the signed
    // counter): the shared word helper unknown723 loads the table before the index and swaps x8/x9 (0x7100824e64). The bit test of DrMan::isGblIdx is
    // written out: the game loads m_gblIdx once before the loop (x24 at 0x7100824e4c), while `m_drMan->isGblIdx(entry->unknown30)` reloads it in the
    // loop (173 instructions against the game's 172, first difference at 0x7100824e14).
    const u32 *gblIdx = m_drMan->m_gblIdx;
    for (s32 i = 0; i < max; i++, entry++) {
      if ((unknownb70[static_cast<u32>(i) >> 5] & (1 << (i & 0x1f))) != 0) {
        continue;
      }
      if (entry->unknown30 != 0 && (gblIdx[entry->unknown30 >> 5] & (1 << (entry->unknown30 & 0x1f))) != 0) {
        continue;
      }
      if (entry->unknown00[0] + margin < view->unknown400.x || entry->unknown0c[0] - margin > view->unknown400.x || entry->unknown00[1] + margin < view->unknown400.y ||
          entry->unknown0c[1] - margin > view->unknown400.y || entry->unknown00[2] + margin < view->unknown400.z || entry->unknown0c[2] - margin > view->unknown400.z) {
        continue;
      }
      m_drResMdoSeamParmRead.setStockLowMdl(i);
    }
  }
}

DrResMdoSeamWrkLow *DrMdoCtlSeamLowMap::createFreeSeamLow() { return unknown2c8.unknown001(); }

void DrMdoCtlSeamLowMap::releaseFreeSeamLow(DrResMdoSeamWrkLow *low) {
  DrResMdoSeamMemObj *mem = low->m_drResMdoSeamMemObj;
  if (low->m_mdoWrkMatRes != nullptr) {
    unknownb70[low->unknowna0 >> 5] &= ~(1 << (low->unknowna0 & 0x1f));
    unknownc44 -= low->unknownb0;
    releaseBaseMapSeamMat(low->m_mdoWrkMatRes);
    low->release();
    unknownc02--;
  }
  unknown2c8.unknown002(low);
  if (mem != nullptr) {
    low->m_drResMdoSeamMemObj = nullptr;
    m_drResMdoSeamMemMan.releaseFreeObj(mem);
  }
}

void DrMdoCtlSeamLowMap::createLowZPrePassDisplayList() {
  unknownf8 &= ~0x40000000;
  for (DrResMdoSeamWrkLow *low = unknown2c8.unknown10.unknown00; low != nullptr; low = low->unknown08) {
    unknown30 = low->m_mdoWrkMatRes;
    if (unknown30 == nullptr || !(low->unknown9c & 4)) {
      continue;
    }
    s32 count = low->unknown78[0];
    if (count == 0) {
      continue;
    }
    changeSeamBaseMapMdlInfo();
    DrResMdoAlpTbl *alpTbl = low->m_drResMdoAlpTbl;
    for (s32 i = 0; i < count; i++) {
      for (unknown504 *entry = low->unknown58[i]; entry != nullptr; entry = &low->unknown38[entry->unknown04 - 1]) {
        const MdsMdlInfoHeader *header = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + entry->unknown00);
        if (entry->unknown0a & 2) {
          unknownf8 |= 0x20000000;
        } else {
          unknownf8 &= ~0x20000000;
        }
        partsZPrePassRender(header, 0, 0, alpTbl, entry->unknown08);
        if (entry->unknown04 == 0) {
          break;
        }
      }
    }
  }
}

void DrMdoCtlSeamLowMap::callRenderSeamLowMap() { renderSeamLowMap(0); }

void DrMdoCtlSeamLowMap::callGBuffRenderSeamLowMap() { renderSeamLowMap(1); }

void DrMdoCtlSeamLowMap::callLightPrePassRenderSeamLowMap() { renderSeamLowMap(3); }

void DrMdoCtlSeamLowMap::callRefractionRenderSeamLowMap() { renderSeamLowMap(2); }

void DrMdoCtlSeamLowMap::callAlphaRenderSeamLowMap() { renderSeamLowMap(4); }

void DrMdoCtlSeamLowMap::callSpAlphaRenderSeamLowMap() { renderSeamLowMap(5); }

void DrMdoCtlSeamLowMap::createLowDisplayList() {}

// The walk of the entry chain is written out in both loops (ruling 8): with a shared static helper the function has 173 instructions against 179 in the game.
void DrMdoCtlSeamLowMap::renderSeamLowMap(int renderType) {
  if (m_drMan->unknown1d6d) {
    return;
  }
  for (DrResMdoSeamWrkLow *low = unknown2c8.unknown10.unknown00; low != nullptr; low = low->unknown08) {
    unknown30 = low->m_mdoWrkMatRes;
    if (unknown30 == nullptr || !(low->unknown9c & 4)) {
      continue;
    }
    changeSeamMatInfo();
    unknown30->m_drResMdoVertex->beginVertexSetup();
    int offset = unknown30->unknown30 * renderType;
    int count = low->unknown68[renderType];
    for (int i = 0; i < count; i++) {
      unknown504 *entry = low->unknown48[i + offset];
      const MdsMdlInfoHeader *header = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + entry->unknown00);
      partsMaterialSetup(header);
      while (entry != nullptr) {
        unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
        unknown30->m_drResMdoVertex->render(header->unknown0a);
        if (entry->unknown04 == 0) {
          break;
        }
        entry = &low->unknown38[entry->unknown04 - 1];
        header = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + entry->unknown00);
      }
    }
    int alphaCount = low->unknown78[renderType];
    for (int i = 0; i < alphaCount; i++) {
      unknown504 *entry = low->unknown58[i + offset];
      const MdsMdlInfoHeader *header = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + entry->unknown00);
      partsMaterialSetup(header);
      if (renderType == 0) {
        MdoWrkMatSetupArg arg;
        getSetupMaterial(arg, unknown30->unknown28 + header->unknown0e, 1);
        DrAPCache *apCache = m_drMan->m_drAPCache;
        apCache->depthBegin();
        apCache->setupDepthStencil(arg.unknown14, arg.unknown10, 0, 3);
      }
      while (entry != nullptr) {
        unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
        unknown30->m_drResMdoVertex->render(header->unknown0a);
        if (entry->unknown04 == 0) {
          break;
        }
        entry = &low->unknown38[entry->unknown04 - 1];
        header = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + entry->unknown00);
      }
    }
  }
}

// The game inlines DrMdoMat::updateMatFstCallBack and DrMdoSetup::updateUniformBlock here (as in DrMdoCtlSeamBaseMap::updateBaseMapRenderList). `baseIndex` is the game's load of the
// base map index in the preheader of the search loop (`ldr x9, [x20, #0x20]; ldrh w9, [x9, #0x32]` at 0x7100824fa4, before the first test of a base map): written in the
// comparison the loads stay in the loop (8 differing lines). The tail clears the shifted bit with `index` read first and `(flags | bit) != 0`
// (0x7100825160: `orr w10, w8, w9; cbz`): `flags != 0 || bit != 0` gives `cmp; ccmp` and the inline expression `orr w10, w9, w8`.
void DrMdoCtlSeamLowMap::updateLowMapRenderList() {
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrCalcClipMan *clip = m_drMan->m_drCalcMan->m_drCalcClipMan;
  for (DrResMdoSeamWrkLow *low = unknown2c8.unknown10.unknown00; low != nullptr; low = low->unknown08) {
    unknown30 = low->m_mdoWrkMatRes;
    if (unknown30 == nullptr) {
      continue;
    }
    u16 baseIndex = low->unknown20->unknown32;
    const u32 *baseBits = nullptr;
    const DrResMdoAlpTbl *alpha = nullptr;
    for (DrResMdoSeamWrkBase *base = unknown290.unknown10.unknown00; base != nullptr; base = base->unknown08) {
      if (base->m_mdoWrkMatRes != nullptr && base->unknown84 == baseIndex) {
        baseBits = base->unknowne8;
        alpha = base->m_drResMdoAlpTbl;
        break;
      }
    }
    if (low->updateRenderList(view, clip, m_drResBitTbl, baseBits, alpha)) {
      unknownf8 |= low->unknownac;
      updateMatFstCallBack();
      updateMatCallBack(low->unknown90);
      updateAnim(m_frameSpd * m_drMan->unknown1c8c, low->unknown90, nullptr);
      updateTimerCalc(low->unknown90);
      updateUniformBlock(low->unknown90);
      s32 index = DrMan::s_nDblNowIdx;
      if ((low->unknown9c | (0x20 << index)) != 0) {
        low->unknown9c &= ~(0x20 << index);
      }
      unknownc7c |= 1;
    }
  }
}

void DrMdoCtlSeamLowMap::updateLowMap() {
  readLowMapCheck();
  if (((unknownc7c >> 12) & 1) == 0) {
    updateLowMapRenderList();
  }
}

} // namespace ml
