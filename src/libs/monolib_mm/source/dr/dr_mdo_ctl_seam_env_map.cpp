#include "dr/dr_mdo_ctl_seam_env_map.h"

#include <string.h>

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_mdo_ctl_seam.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_seam_mem_man.h"
#include "dr/dr_res_mdo_seam_parm_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_env.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrMdoCtlSeamEnvMap::DrMdoCtlSeamEnvMap(int viewNum) : DrMdoCtlSeamMpfMap(viewNum) {}

void DrMdoCtlSeamEnvMap::releaseEnvMap() {
  DrResMdoSeamWrkEnv *env = unknown370.unknown10.unknown00;
  while (env != nullptr) {
    DrResMdoSeamWrkEnv *next = env->unknown08;
    releaseFreeSeamEnvMap(env);
    env = next;
  }
  unknownc50 = 0;
}

// Inferred layout of an entry of the second table of the model data (MdoWrkMatRes::unknown178, stride 0x10); original type name unknown.
struct unknown739 {
  u32 unknown00;        // Inferred role: unused here; original member name unknown.
  mm::Vec3NA unknown04; // Inferred role: position; original member name unknown.
};

void DrMdoCtlSeamEnvMap::initEnvMapParts(DrResMdoSeamWrkEnv *env) {
  const u8 *data = env->m_drResMdoSeamMemObj->m_buffer;
  const MdsSeamEnvMapHead *head = reinterpret_cast<const MdsSeamEnvMapHead *>(data);
  MdoWrkMatRes *matRes = nullptr;
  initBaseMapMaterial(matRes, data + head->unknown04, data + head->unknown00, data + head->unknown0c, data + head->unknown18, data + head->unknown10, 0);
  unknown30 = matRes;
  if (head->unknown08 != 0) {
    setupFixAnim(data + head->unknown08);
  }
  const MdsSeamEnvMapData *table = reinterpret_cast<const MdsSeamEnvMapData *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown34);
  const MdsSeamEnvMapData *entry = &table[static_cast<s32>(env->unknown50)];
  unknownc50 += entry->unknown38;
  unknownba0.unknown002(env->unknown50);
  unknownc08++;
  env->setupWork(matRes, unknownb28, m_drMan->unknown14, head, entry);
  unknownc80 = 0;
  u32 flags = 0;
  mm::Vec3 position;
  mm::Vec3 scale;
  const MdsMdlTopHeader *top = matRes->m_mdsMdlTopHeader;
  for (int i = 0; i < matRes->unknown170; i++, top++) {
    const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(matRes->unknown18 + top->unknown00);
    int count = top->unknown04;
    for (int j = 0; j < count; j++, info++) {
      unknownc80 |= info->unknown04;
      ML_BIT_SET(env->unknown30, info->unknown0e);
      bool isBlend;
      if (info->unknown04 & 1) {
        isBlend = (info->unknown04 & 0x2002) == 0x2002;
        flags |= (info->unknown04 & 0x2002) != 0x2002 ? 1 : 0x11;
      } else if (info->unknown04 & 2) {
        flags |= 0x10;
        isBlend = true;
      } else if (info->unknown04 & 0x40) {
        unknownf8 |= 0x20;
        isBlend = true;
      } else {
        isBlend = false;
      }
      if (info->unknown04 & 0x20) {
        flags |= 8;
      }
      if (info->unknown04 & 8) {
        flags |= 2;
      }
      if (info->unknown04 & 4) {
        flags |= 4;
      }
      if (info->unknown00 & 8) {
        if (isBlend) {
          flags |= 0x10000;
        } else {
          flags |= 0x8000;
        }
      }
      if (info->unknown00 & 0x20) {
        flags |= 0x20000;
        position = mm::Vec3((reinterpret_cast<const unknown739 *>(unknown30->unknown178) + info->unknown1a)->unknown04);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_25) {
        flags |= 0x40000;
      }
      if ((unknown30->unknown28 + info->unknown0e)->unknown04 & MdsMatInfoHeader::unknown015_23) {
        if (info->unknown04 & 0x40) {
          unknownf8 |= 0x200;
        } else {
          unknownf8 |= 0x100;
        }
      }
    }
  }
  env->setInfo(position, scale, false, flags);
}

void DrMdoCtlSeamEnvMap::changeMemEnvMapParts(DrResMdoSeamWrkEnv *env) {
  MdoWrkMatRes *matRes = env->m_mdoWrkMatRes;
  const u8 *data = env->m_drResMdoSeamMemObj->m_buffer;
  const MdsSeamEnvMapHead *head = reinterpret_cast<const MdsSeamEnvMapHead *>(data);
  resetBaseMapMaterial(matRes, data + head->unknown04, data + head->unknown00, data + head->unknown0c, data + head->unknown18, data + head->unknown10, 0);
  if (head->unknown08 != 0) {
    changeMemFixAnim(matRes, data + head->unknown08);
  }
  env->changeMemCall(head);
}

DrResMdoSeamWrkEnv *DrMdoCtlSeamEnvMap::createFreeSeamEnvMap() { return unknown370.unknown001(); }

void DrMdoCtlSeamEnvMap::releaseFreeSeamEnvMap(DrResMdoSeamWrkEnv *env) {
  DrResMdoSeamMemObj *mem = env->m_drResMdoSeamMemObj;
  if (env->m_mdoWrkMatRes != nullptr) {
    unknownba0.unknown003(env->unknown50);
    unknownc50 += env->unknown70;
    releaseBaseMapSeamMat(env->m_mdoWrkMatRes);
    env->release();
    unknownc08--;
  }
  unknown370.unknown002(env);
  if (mem != nullptr) {
    env->m_drResMdoSeamMemObj = nullptr;
    m_drResMdoSeamMemMan.releaseFreeObj(mem);
  }
}

void DrMdoCtlSeamEnvMap::readEnvMapCheck() {
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  bool isOpen = ((unknownc7c >> 12) & 1) != 0 || unknowncc8;
  DrResMdoSeamWrkEnv *env = unknown370.unknown10.unknown00;
  while (env != nullptr) {
    if (env->update(view->unknown400, isOpen)) {
      DrResMdoSeamWrkEnv *next = env->unknown08;
      releaseFreeSeamEnvMap(env);
      env = next;
    } else {
      if (env->unknown6c & 0x10) {
        changeMemEnvMapParts(env);
      }
      env = env->unknown08;
    }
  }
  if ((unknownc7c & 0x81200) == 0 && unknownc08 < 1) {
    for (int i = 0; i < unknown1a8->unknown30; i++) {
      if (unknownba0.unknown001(i) == 0) {
        m_drResMdoSeamParmRead.setStockEnvMdl(i + 1);
        return;
      }
    }
  }
}

void DrMdoCtlSeamEnvMap::createEnvDisplayList(DrResMdoSeamWrkEnv *wrk) { wrk->setDispState(); }

void DrMdoCtlSeamEnvMap::updateEnvMap() {
  readEnvMapCheck();
  if (((unknownc7c >> 12) & 1) == 0) {
    updateEnvMapRenderList();
  }
}

void DrMdoCtlSeamEnvMap::updateEnvMapRenderList() {
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  for (DrResMdoSeamWrkEnv *env = unknown370.unknown10.unknown00; env != nullptr; env = env->unknown08) {
    unknown30 = env->m_mdoWrkMatRes;
    if (unknown30 == nullptr) {
      continue;
    }
    unknownf8 |= env->unknown68;
    if (env->unknown68 & 0x20000) {
      m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->setVolumePos(mm::Vec3(env->unknown80.x + view->unknown400.x, env->unknown80.y + view->unknown400.y, env->unknown80.z + view->unknown400.z));
    }
    updateAnimFast(m_frameSpd * m_drMan->unknown1c8c, nullptr);
    updateTimerCalc();
    // The game loads the bit table pointer before the size (0x7100822304: ldr x21,[x20,#0x30]) and keeps it for the loop; the later calls reload it.
    // The size is unsigned: the game passes `add w2,w8,#4` to memset with no sxtw (0x710082231c).
    u32 *renderBits = env->unknown30;
    u32 size = unknown30->unknown30 / 32 * 4 + 4;
    memset(renderBits, 0, size);
    bool isChange = false;
    DrResMdoMat *mat = unknown30->m_materialRes;
    for (s32 i = 0; i < unknown30->unknown30; i++, mat++) {
      if (mat->unknown08.a <= 0.0f) {
        if (mat->unknown1c & 1) {
          mat->unknown1c &= ~1;
          isChange = true;
        }
      } else {
        ML_BIT_SET(renderBits, i);
        if (!(mat->unknown1c & 1)) {
          mat->unknown1c |= 1;
          isChange = true;
        }
      }
    }
    updateAnimEnd(m_frameSpd * m_drMan->unknown1c8c, env->unknown30, nullptr);
    updateMatFstCallBack();
    updateMatCallBack(env->unknown30);
    updateUniformBlock(env->unknown30);
    bool isDispChange = updateDispEnvCall(unknown30);
    if (isChange || isDispChange) {
      env->unknown6c &= ~3;
    } else if (env->chkDispState() != 0) {
      continue;
    }
    env->setDispState();
  }
}

void DrMdoCtlSeamEnvMap::callRenderSeamEnvMap() { unknown002(1, 0, 1); }

void DrMdoCtlSeamEnvMap::callGBuffRenderSeamEnvMap() { unknown002(2, 1, 8); }

void DrMdoCtlSeamEnvMap::callLightPrePassRenderSeamEnvMap() { unknown002(8, 3, 0x20); }

void DrMdoCtlSeamEnvMap::callAlphaRenderSeamEnvMap() { unknown002(0x10, 4, 2); }

void DrMdoCtlSeamEnvMap::callSpAlphaRenderSeamEnvMap() { unknown002(0x20, 5, 0x40); }

void DrMdoCtlSeamEnvMap::callRefractionRenderSeamEnvMap() { unknown002(4, 2, 4); }

} // namespace ml
