#include "dr/dr_light_man.h"

#include <math.h>
#include <string.h>

#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_draw_work_info.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_shd_lgt_clustered.h"
#include "dr/dr_shd_lgt_hybrid.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "ml/critical_section.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {

namespace {

// Inferred role: appends every light of a request list to a light list and empties the request list; original name unknown.
void unknown022(DrResChankList<DrLightObj> &list, DrResChankList<DrLightObj> &request) {
  DrLightObj *light = request.unknown00;
  while (light != nullptr) {
    DrLightObj *next = light->unknown10;
    list.unknown004(light);
    light = next;
  }
  request = DrResChankList<DrLightObj>();
}

} // namespace

DrLightMan::DrLightMan(DrMan *drMan)
    : unknown000(), unknown010(), unknown020(), unknown030(), m_drMan(drMan), m_drLightObjAmb(nullptr), m_drLightObjDir(nullptr), unknown100(0), unknown104(0), unknown108(0), unknown10c(0),
      unknown1b8(false) {
  memset(unknown040, 0, sizeof(unknown040));
  memset(unknown060, 0, sizeof(unknown060));
  memset(unknown080, 0, sizeof(unknown080));
  memset(unknown0a0, 0, sizeof(unknown0a0));
  memset(&unknown0c0, 0, sizeof(unknown0c0));
  memset(&unknown0d0, 0, sizeof(unknown0d0));
  m_drShdLgtMan = drMan->m_drShdMan->m_drShdLgtMan;
  m_drLightObjAmb = createAmbLight();
  m_drLightObjAmb->unknown30 = mm::Col3(1.0f, 1.0f, 1.0f);
  m_drLightObjDir = createDirLight();
  m_drLightObjDir->unknown80 = mm::Col3(M_PI, M_PI, M_PI);
  mm::Vec3 direction(1.0f, -1.0f, -1.0f);
  direction.unknown001();
  m_drLightObjDir->setDir(direction);
  unknown120 = mm::Col3(0.6f, 0.3f, 0.3f);
  unknown12c = mm::Col3(0.2f, 0.2f, 0.2f);
  unknown110.x = 1.0f;
  unknown110.y = -1.0f;
  unknown110.z = -1.0f;
  unknown110.unknown001();
  unknown164 = 1.0f;
  unknown140 = unknown110;
  unknown160 = 1.0f;
  unknown1b0[0] = 1.0f;
  unknown1b0[1] = 1.0f;
}

void DrLightMan::render() {}

void DrLightMan::renderDir() {}

void DrLightMan::renderPnt() {}

void DrLightMan::renderSpt() {}

void DrLightMan::renderDebugDir() {}

void DrLightMan::stockDirList(DrLightObjDir *light) {
  if (unknown168 < 2) {
    f32 strength = light->unknown90 * m_drMan->unknown120[m_drMan->unknown1c98]->m_shadowStr;
    if (!unknown1b8) {
      unknown110 = light->unknown70;
      unknown120 = light->unknown80;
      unknown164 = light->unknown8c;
      unknown160 = strength;
      unknown1b8 = true;
    }
    if (!unknown1b9 && (light->unknown1c & DrLightObj::FLAG_UNKNOWN_0) != 0 && strength > 0.0f) {
      unknown1b9 = true;
      for (s32 i = unknown168; i > 0; i--) {
        unknown16c[i] = unknown16c[i - 1];
        unknown190[i] = unknown190[i - 1];
        unknown1b0[i] = unknown1b0[i - 1];
      }
      unknown110 = light->unknown70;
      unknown120 = light->unknown80;
      unknown164 = light->unknown8c;
      unknown16c[0] = unknown120;
      unknown190[0] = unknown110;
      unknown1b0[0] = unknown164;
      unknown160 = strength;
    } else {
      unknown16c[unknown168] = light->unknown80;
      unknown190[unknown168] = light->unknown70;
      unknown1b0[unknown168] = light->unknown8c;
    }
    unknown168++;
    IDrDrawWorkInfo &info = m_drMan->m_iDrDrawWorkInfo[m_drMan->unknown1c98];
    info.unknown244 = unknown12c;
    info.unknown250 = unknown120;
    info.unknown260 = unknown110;
    info.unknown270 = unknown140;
  }
}

void DrLightMan::stockBegin() {
  unknown1b8 = false;
  unknown1b9 = false;
  unknown168 = 0;
  m_drMan->m_drShdMan->m_drShdLgtMan->stockBegin();
}

void DrLightMan::stockEnd() {
  updateAfterPnt();
  updateAfterSpt();
  m_drMan->m_drShdMan->m_drShdLgtMan->stockEnd();
}

void DrLightMan::updateAfterPnt() {
  // Ruling 8: the request loop written out is unknown022 (unknown020, unknown0c0) inlined. The call form gives the same 132 instructions but the game forms the
  // address of the list after the loop (`mov x23, x19` at 0x71007e882c, where the call form loads the first light of the list, measured 2026-12-04).
  DrLightObj *request = unknown0c0.unknown00;
  while (request != nullptr) {
    DrLightObj *next = request->unknown10;
    unknown020.unknown004(request);
    request = next;
  }
  unknown0c0 = DrResChankList<DrLightObj>();
  DrMan *drMan = m_drMan;
  DrShdLgtHybrid *hybridLight = drMan->m_drShdMan->m_drShdLgtMan->m_hybridLight;
  DrCalcViewWork *viewWork = drMan->m_drCalcMan->m_drCalcViewWork;
  DrLightObj *light = unknown020.unknown00;
  if (light != nullptr) {
    s32 index = DrMan::s_nDblIdx;
    do {
      if ((light->unknown1c & (DrLightObj::FLAG_UNKNOWN_16 << index)) != 0) {
        DrLightObj *next = light->unknown10;
        unknown020.unknown001(light);
        delete light;
        light = next;
      } else {
        light->update(this);
        DrLightObjPnt *pnt = static_cast<DrLightObjPnt *>(light);
        pnt->setCullON(false);
        if (!pnt->isSubtract()) {
          if (pnt->unknown90.r <= 0.0f && pnt->unknown90.g <= 0.0f && pnt->unknown90.b <= 0.0f) {
            pnt->setCullON(true);
          }
        } else if (pnt->unknown90.r >= 1.0f && pnt->unknown90.g >= 1.0f && pnt->unknown90.b >= 1.0f) {
          pnt->setCullON(true);
        }
        if (!pnt->isCullON()) {
          if (viewWork->m_drCalcClipWorkViewPlane.clipTest(pnt->m_pos, pnt->m_size)) {
            pnt->setCullON(false);
            if (!pnt->isSubtract()) {
              if (!pnt->isShadowLight()) {
                hybridLight->stockPntList(pnt);
              }
            } else {
              m_drMan->m_drShdMan->m_drShdLgtMan->m_drShdLgtClustered->stockPntList(pnt);
            }
          } else {
            pnt->setCullON(true);
          }
        }
        light = light->unknown10;
      }
    } while (light != nullptr);
  }
}

void DrLightMan::updateAfterSpt() {
  // As updateAfterPnt (ruling 8): the request loop written out is unknown022 (unknown030, unknown0d0) inlined; the call form gives the same 132 instructions
  // but the game forms the list address after the loop (`mov x23, x19` at 0x71007e8a3c, first difference).
  DrLightObj *request = unknown0d0.unknown00;
  while (request != nullptr) {
    DrLightObj *next = request->unknown10;
    unknown030.unknown004(request);
    request = next;
  }
  unknown0d0 = DrResChankList<DrLightObj>();
  DrMan *drMan = m_drMan;
  DrShdLgtHybrid *hybridLight = drMan->m_drShdMan->m_drShdLgtMan->m_hybridLight;
  DrCalcViewWork *viewWork = drMan->m_drCalcMan->m_drCalcViewWork;
  DrLightObj *light = unknown030.unknown00;
  if (light != nullptr) {
    s32 index = DrMan::s_nDblIdx;
    do {
      if ((light->unknown1c & (DrLightObj::FLAG_UNKNOWN_16 << index)) != 0) {
        DrLightObj *next = light->unknown10;
        unknown030.unknown001(light);
        delete light;
        light = next;
      } else {
        light->update(this);
        DrLightObjSpt *spt = static_cast<DrLightObjSpt *>(light);
        spt->setCullON(false);
        if (!spt->isSubtract()) {
          if (spt->unknownb0.r <= 0.0f && spt->unknownb0.g <= 0.0f && spt->unknownb0.b <= 0.0f) {
            spt->setCullON(true);
          }
        } else if (spt->unknownb0.r >= 1.0f && spt->unknownb0.g >= 1.0f && spt->unknownb0.b >= 1.0f) {
          spt->setCullON(true);
        }
        if (!spt->isCullON()) {
          if (viewWork->m_drCalcClipWorkViewPlane.clipTest(spt->m_pos, spt->m_size)) {
            spt->setCullON(false);
            if (!spt->isSubtract()) {
              if (!spt->isShadowLight()) {
                hybridLight->stockSptList(spt);
              }
            } else {
              m_drMan->m_drShdMan->m_drShdLgtMan->m_drShdLgtClustered->stockSptList(spt);
            }
          } else {
            spt->setCullON(true);
          }
        }
        light = light->unknown10;
      }
    } while (light != nullptr);
  }
}

DrLightMan::~DrLightMan() { releaseAll(); }

void DrLightMan::releaseAll() {
  unknown000.unknown005();
  unknown010.unknown005();
  unknown020.unknown005();
  unknown030.unknown005();
  unknown040[0].unknown005();
  unknown040[1].unknown005();
  unknown060[0].unknown005();
  unknown060[1].unknown005();
  unknown080[0].unknown005();
  unknown080[1].unknown005();
  unknown0c0.unknown005();
  unknown0a0[0].unknown005();
  unknown0a0[1].unknown005();
  unknown0d0.unknown005();
  unknown100 = 0;
  unknown104 = 0;
  unknown108 = 0;
  unknown10c = 0;
  m_drLightObjAmb = nullptr;
  m_drLightObjDir = nullptr;
}

void DrLightMan::releaseAllAmbLight() {
  unknown000.unknown005();
  unknown040[0].unknown005();
  unknown040[1].unknown005();
  unknown100 = 0;
  m_drLightObjAmb = nullptr;
}

void DrLightMan::releaseAllDirLight() {
  unknown010.unknown005();
  unknown060[0].unknown005();
  unknown060[1].unknown005();
  unknown104 = 0;
  m_drLightObjDir = nullptr;
}

void DrLightMan::releaseAllPntLight() {
  unknown020.unknown005();
  unknown080[0].unknown005();
  unknown080[1].unknown005();
  unknown0c0.unknown005();
  unknown108 = 0;
}

void DrLightMan::releaseAllSptLight() {
  unknown030.unknown005();
  unknown0a0[0].unknown005();
  unknown0a0[1].unknown005();
  unknown0d0.unknown005();
  unknown10c = 0;
}

void DrLightMan::renderDebugPnt() {
  DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
  DrAPGxType::setupCullingFront();
  DrAPGxType::setupDepthContl(1, 0, 3);
  for (DrLightObj *light = unknown020.unknown00; light != nullptr; light = light->unknown10) {
    if (!light->isCullON()) {
      shdLgtMan->renderDebugPnt(static_cast<DrLightObjPnt *>(light));
    }
  }
}

void DrLightMan::renderDebugSpt() {
  DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
  for (DrLightObj *light = unknown030.unknown00; light != nullptr; light = light->unknown10) {
    if (!light->isCullON()) {
      shdLgtMan->renderDebugSpt(static_cast<DrLightObjSpt *>(light));
    }
  }
}

void DrLightMan::debugRender() {
  renderDebugPnt();
  renderDebugSpt();
}

DrLightObjAmb *DrLightMan::createAmbLight() {
  CS lock(DrMan::getCriticalSection());
  DrLightObjAmb *light = new (m_drMan->unknown10) DrLightObjAmb(m_drMan->m_drPixlMan);
  unknown040[DrMan::s_nDblStockIdx].unknown004(light);
  unknown100++;
  return light;
}

DrLightObjDir *DrLightMan::createDirLight() {
  CS lock(DrMan::getCriticalSection());
  DrLightObjDir *light = new (m_drMan->unknown10) DrLightObjDir(m_drMan->m_drPixlMan);
  unknown060[DrMan::s_nDblStockIdx].unknown004(light);
  unknown104++;
  return light;
}

DrLightObjPnt *DrLightMan::createPntLight() {
  CS lock(DrMan::getCriticalSection());
  DrLightObjPnt *light = new (m_drMan->unknown10) DrLightObjPnt(m_drMan->m_drPixlMan);
  unknown080[DrMan::s_nDblStockIdx].unknown004(light);
  unknown108++;
  return light;
}

DrLightObjSpt *DrLightMan::createSptLight() {
  CS lock(DrMan::getCriticalSection());
  DrLightObjSpt *light = new (m_drMan->unknown10) DrLightObjSpt(m_drMan->m_drPixlMan);
  unknown0a0[DrMan::s_nDblStockIdx].unknown004(light);
  unknown10c++;
  return light;
}

DrLightObjPnt *DrLightMan::createInstantPntLight() {
  DrLightObjPnt *light = new (m_drMan->unknown10) DrLightObjPnt(m_drMan->m_drPixlMan);
  unknown0c0.unknown004(light);
  unknown108++;
  return light;
}

DrLightObjSpt *DrLightMan::createInstantSptLight() {
  DrLightObjSpt *light = new (m_drMan->unknown10) DrLightObjSpt(m_drMan->m_drPixlMan);
  unknown0d0.unknown004(light);
  unknown10c++;
  return light;
}

void DrLightMan::releaseAmbLight(DrLightObjAmb *light) {
  CS lock(DrMan::getCriticalSection());
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblStockIdx;
  unknown100--;
  if (unknown100 < 0) {
    unknown100 = 0;
  }
}

void DrLightMan::releaseDirLight(DrLightObjDir *light) {
  CS lock(DrMan::getCriticalSection());
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblStockIdx;
  unknown104--;
  if (unknown104 < 0) {
    unknown104 = 0;
  }
}

void DrLightMan::releasePntLight(DrLightObjPnt *light) {
  CS lock(DrMan::getCriticalSection());
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblStockIdx;
  unknown108--;
  if (unknown108 < 0) {
    unknown108 = 0;
  }
}

void DrLightMan::releaseSptLight(DrLightObjSpt *light) {
  CS lock(DrMan::getCriticalSection());
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblStockIdx;
  unknown10c--;
  if (unknown10c < 0) {
    unknown10c = 0;
  }
}

void DrLightMan::releaseFastLight() {
  if (m_drLightObjAmb != nullptr) {
    releaseAmbLight(m_drLightObjAmb);
    m_drLightObjAmb = nullptr;
  }
  if (m_drLightObjDir != nullptr) {
    releaseDirLight(m_drLightObjDir);
    m_drLightObjDir = nullptr;
  }
}

f32 DrLightMan::getSkyLuminance() const {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 second = parm->unknown46c;
  f32 first = parm->unknown468;
  f32 r = second * unknown12c.r + first * unknown120.r;
  f32 g = second * unknown12c.g + first * unknown120.g;
  f32 b = second * unknown12c.b + first * unknown120.b;
  return r * 0.299f + g * 0.587f + b * 0.114f;
}

void DrLightMan::releaseInstantPntLight(DrLightObjPnt *light) {
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblIdx;
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblStockIdx;
  unknown108--;
  if (unknown108 < 0) {
    unknown108 = 0;
  }
}

void DrLightMan::releaseInstantSptLight(DrLightObjSpt *light) {
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblIdx;
  light->unknown1c |= DrLightObj::FLAG_UNKNOWN_16 << DrMan::s_nDblStockIdx;
  unknown10c--;
  if (unknown10c < 0) {
    unknown10c = 0;
  }
}

void DrLightMan::update() {
  updateAmb();
  updateDir();
  updatePnt();
  updateSpt();
}

void DrLightMan::updateAmb() {
  int index = DrMan::s_nDblIdx;
  unknown022(unknown000, unknown040[index]);
  unknown12c = mm::Col3(0.2f, 0.2f, 0.2f);
  bool isFirst = true;
  DrLightObj *light = unknown000.unknown00;
  while (light != nullptr) {
    if (light->unknown1c & (DrLightObj::FLAG_UNKNOWN_16 << index)) {
      DrLightObj *next = light->unknown10;
      if (light == m_drLightObjAmb) {
        m_drLightObjAmb = nullptr;
      }
      unknown000.unknown001(light);
      delete light;
      light = next;
    } else {
      if (isFirst) {
        unknown12c = static_cast<DrLightObjAmb *>(light)->unknown30;
      }
      isFirst = false;
      light = light->unknown10;
    }
  }
}

void DrLightMan::updateDir() {
  int index = DrMan::s_nDblIdx;
  // Ruling 8: unknown022 written out; calling it gives the same 376 instructions with 11 differing blocks (the list address stays in the entry block).
  DrLightObj *request = unknown060[index].unknown00;
  while (request != nullptr) {
    DrLightObj *next = request->unknown10;
    unknown010.unknown004(request);
    request = next;
  }
  unknown060[index] = DrResChankList<DrLightObj>();
  unknown120 = mm::Col3(0.0f, 0.0f, 0.0f);
  unknown110 = mm::Vec3(1.0f, -1.0f, -1.0f);
  unknown110.unknown001();
  unknown160 = 1.0f;
  unknown164 = 1.0f;
  DrLightObj *light = unknown010.unknown00;
  while (light != nullptr) {
    if (light->unknown1c & (DrLightObj::FLAG_UNKNOWN_16 << index)) {
      DrLightObj *next = light->unknown10;
      if (light == m_drLightObjDir) {
        m_drLightObjDir = nullptr;
      }
      unknown010.unknown001(light);
      delete light;
      light = next;
    } else {
      light->update(this);
      stockDirList(static_cast<DrLightObjDir *>(light));
      light = light->unknown10;
    }
  }
  unknown140 = mm::unknown019(m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40, mm::Vec3(-unknown110.x, -unknown110.y, -unknown110.z));
  unknown140.unknown001();
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  mm::Vec3 sun(unknown110.x, -unknown110.y, unknown110.z);
  if (postParm->unknown2dc == 1) {
    mm::Vec3 direction = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown410;
    if (mm::fabs(direction.y) < 0.99999f) {
      mm::Vec3 side(-direction.x, 0.0f, -direction.z);
      side.unknown002();
      f32 slope = -direction.y;
      f32 horizontal = sqrtf(sun.x * sun.x + sun.z * sun.z);
      side *= horizontal;
      f32 sunAngle = mm::asin(-unknown110.y);
      direction.x = side.x;
      direction.y = sun.y;
      direction.z = side.z;
      f32 viewAngle = mm::asin(slope);
      if (sunAngle > 0.0f && viewAngle < 0.0f) {
        f32 speed = postParm->unknown2ec * 10.0f;
        f32 rate = viewAngle / 1.5707964f * speed + 1.0f;
        rate = rate < 0.0f ? 0.0f : mm::min(1.0f, rate);
        direction.y *= rate;
        direction.unknown001();
      }
    }
    unknown150 = direction;
  } else {
    unknown150 = mm::Vec3(-sun.x, sun.y, -sun.z);
  }
  // Ruling 8: the block of stockDirList written out; a shared helper gives 373 instructions against 376.
  IDrDrawWorkInfo &info = m_drMan->m_iDrDrawWorkInfo[m_drMan->unknown1c98];
  info.unknown244 = unknown12c;
  info.unknown250 = unknown120;
  info.unknown260 = unknown110;
  info.unknown270 = unknown140;
}

void DrLightMan::updatePnt() { unknown022(unknown020, unknown080[DrMan::s_nDblIdx]); }

void DrLightMan::updateSpt() { unknown022(unknown030, unknown0a0[DrMan::s_nDblIdx]); }

} // namespace ml
