#include "dr/dr_pixl_shadow_man.h"

#include <string.h>

#include "dr/dr_calc_clip_work_view_poli.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_pixl_shadow_obj_dir.h"
#include "dr/dr_pixl_shadow_obj_pnt.h"
#include "dr/dr_pixl_shadow_obj_spt.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {

// Inferred role: shadow texture sizes by quality level; original name unknown.
static const f32 unknown002[6] = {128.0f, 256.0f, 512.0f, 1024.0f, 1536.0f, 2048.0f};

f32 DrPixlShadowMan::getShadowTexSize(int index) {
  if (index >= 1 && index <= 6) {
    return unknown002[index - 1];
  }
  return 64.0f;
}

void DrPixlShadowMan::beforUpdate() {
  m_addShadowObj = nullptr;
  for (int i = 0; i < unknown8900; i++) {
    unknown0000[i]->update();
  }
}

void DrPixlShadowMan::afterUpdate() {
  if (m_addShadowObj != nullptr) {
    m_addShadowObj->calcLgtMat();
  }
  for (int i = 0; i < unknown8900; i++) {
    unknown0000[i]->afterUpdate();
  }
}

void DrPixlShadowMan::shadowRender() {
  int size = m_drMan->unknown5b8->unknown28 / 5;
  int y = 0;
  int x = 0;
  int column = 0;
  for (int i = 0; i < unknown8900; i++) {
    if (unknown0000[i]->dispChk()) {
      m_drPixlMan->debugRender(*unknown0000[i]->m_mdoShdPxlWrkTex->unknown128, x, y, size, size, false, false, 1.0f, true);
      x += size;
      column++;
      if (column > 3) {
        column = 0;
        x = 0;
        y += size;
      }
      for (DrPixlShadowObj *shadow = unknown0000[i]->m_drPixlShadowObj; shadow != nullptr; shadow = shadow->m_drPixlShadowObj) {
        m_drPixlMan->debugRender(*shadow->m_mdoShdPxlWrkTex->unknown128, x, y, size, size, false, false, 1.0f, true);
        x += size;
        column++;
        if (column > 3) {
          column = 0;
          x = 0;
          y += size;
        }
      }
    }
  }
}

bool DrPixlShadowMan::renderShadowObj() {
  bool result = false;
  DrMdlMan *mdlMan = m_drMan->m_drMdlMan;
  for (int i = 0; i < unknown8900; i++) {
    if (unknown0000[i]->dispChk() && unknown0000[i]->unknown4c != 0) {
      if (mdlMan->shadowRender(unknown0000[i])) {
        unknown0000[i]->renderLight();
        result = true;
      } else {
        unknown0000[i]->stockTile();
      }
    }
  }
  return result;
}

bool DrPixlShadowMan::renderDirShadowObj() {
  bool result = false;
  DrMdlMan *mdlMan = m_drMan->m_drMdlMan;
  for (int i = 0; i < unknown8900; i++) {
    if (unknown0000[i]->dispChk() && unknown0000[i]->unknown4c == 0) {
      result |= mdlMan->shadowRender(unknown0000[i]);
    }
  }
  return result;
}

bool DrPixlShadowMan::clipDirShadowChk(const mm::Vec3 &position, f32 radius, bool isCache) {
  if (m_addShadowObj == nullptr) {
    return false;
  }
  if (!isCache && !m_drMan->m_drCalcMan->m_drCalcViewWork->m_drCalcClipWorkViewPoli.clipLineTest(position, m_addShadowObj->unknown300, radius)) {
    return false;
  }
  return m_addShadowObj->clipAddTypeChk(position, radius);
}

bool DrPixlShadowMan::setAddObjPos(const mm::Vec3 &position, f32 value) {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->m_charDirShadow && m_addShadowObj != nullptr) {
    return m_addShadowObj->setAddObjPos(position, value);
  }
  return false;
}

bool DrPixlShadowMan::setSptCalcPos(const mm::Vec3 &position, f32 value) {
  bool result = false;
  for (int i = 0; i < unknown8900; i++) {
    if (unknown0000[i]->unknown4c != 0) {
      result |= unknown0000[i]->setSptCalcPos(position, value);
    }
  }
  return result;
}

MdoShdPxlWrkTex *DrPixlShadowMan::createShdTexWrk(int index, int type) {
  f32 size = getShadowTexSize(index);
  MdoShdPxlWrkTex *freeWork = nullptr;
  for (int i = 0; i < 16; i++) {
    MdoShdPxlWrkTex *work = &m_mdoShdPxlWrkTex[i];
    if (work->unknown804 == 0) {
      if (freeWork == nullptr) {
        freeWork = work;
      }
    } else if (work->unknown808 == type && work->unknown800 == size) {
      work->unknown804++;
      return work;
    }
  }

  if (freeWork != nullptr) {
    if (type == 1) {
      DrMan::getIns();
    }
    freeWork->setTextureInfo(size, size, DrPixlFormat::s_ShadowFormat, false, 0);
    freeWork->unknown800 = size;
    freeWork->unknown808 = type;
    freeWork->unknown80a = index;
    freeWork->unknown804 = 1;
  }
  return freeWork;
}

void DrPixlShadowMan::releaseTexWorkOne(MdoShdPxlWrkTex *work) {
  if (work->unknown804 != 0) {
    work->unknown804--;
    if (work->unknown804 == 0) {
      work->release();
      work->unknown808 = 0;
      work->unknown80a = 0;
      work->unknown800 = 0.0f;
      work->unknown804 = 0;
    }
  }
}

void DrPixlShadowMan::releaseTexWork() {
  for (int i = 0; i < 16; i++) {
    if (m_mdoShdPxlWrkTex[i].unknown804 != 0) {
      m_mdoShdPxlWrkTex[i].release();
    }
  }
}

void DrPixlShadowMan::releaseShadow(DrPixlShadowObj *shadow) {
  for (int i = 0; i < unknown8900; i++) {
    if (unknown0000[i] == shadow) {
      releaseTexWorkOne(shadow->m_mdoShdPxlWrkTex);
      delete shadow;
      for (int j = i + 1; j < unknown8900; j++) {
        unknown0000[j - 1] = unknown0000[j];
      }
      unknown8900--;
      return;
    }
  }
}

void DrPixlShadowMan::setAddShadowObj(DrPixlShadowObjDir *shadow) { m_addShadowObj = shadow; }

DrPixlShadowMan::DrPixlShadowMan(DrMan *man, DrPixlMan *pixlMan) : unknown8900(0), m_drMan(man), m_drPixlMan(pixlMan), m_addShadowObj(nullptr) {
  memset(unknown0000, 0, sizeof(unknown0000));
  for (int i = 0; i < 16; i++) {
    m_mdoShdPxlWrkTex[i].unknown808 = 0;
    m_mdoShdPxlWrkTex[i].unknown80a = 0;
    m_mdoShdPxlWrkTex[i].unknown800 = 0.0f;
    m_mdoShdPxlWrkTex[i].unknown804 = 0;
  }
}

DrPixlShadowMan::~DrPixlShadowMan() { releaseTexWork(); }

// Decision 2026-11-14 #4: both create functions inline the DrPixlShadowObjDir constructor (the merged 5.0f/30.0f store at 0x338, 0x71008618f4)
// and createShdTexWrk; createDirShadow uses type 0 (0x71008617dc), createDirCacheShadow type 1 (0x7100861b38).
DrPixlShadowObj *DrPixlShadowMan::createDirShadow(DrLightObj *light, int index) {
  MdoShdPxlWrkTex *work = createShdTexWrk(index, 0);
  if (work == nullptr) {
    return nullptr;
  }
  DrPixlShadowObjDir *shadow = new (m_drMan->unknown10) DrPixlShadowObjDir(m_drMan);
  shadow->createWork(light, 0, work);
  unknown0000[unknown8900++] = shadow;
  return shadow;
}

DrPixlShadowObj *DrPixlShadowMan::createDirCacheShadow(DrLightObj *light, int index) {
  MdoShdPxlWrkTex *work = createShdTexWrk(index, 1);
  if (work == nullptr) {
    return nullptr;
  }
  DrPixlShadowObjDir *shadow = new (m_drMan->unknown10) DrPixlShadowObjDir(m_drMan);
  shadow->createWork(light, 0, work);
  unknown0000[unknown8900++] = shadow;
  return shadow;
}

DrPixlShadowObj *DrPixlShadowMan::createPntShadow(DrLightObj *light, int index) {
  DrPixlShadowObjPnt *shadow = new (m_drMan->unknown10) DrPixlShadowObjPnt(m_drMan, 0);
  shadow->m_drPixlShadowObj = new (m_drMan->unknown10) DrPixlShadowObjPnt(m_drMan, 1);
  unknown0000[unknown8900++] = shadow;
  return shadow;
}

DrPixlShadowObj *DrPixlShadowMan::createSptShadow(DrLightObj *light, int index) {
  MdoShdPxlWrkTex *work = createShdTexWrk(index, 2);
  if (work == nullptr) {
    return nullptr;
  }
  DrPixlShadowObjSpt *shadow = new (m_drMan->unknown10) DrPixlShadowObjSpt(m_drMan);
  shadow->createWork(light, 0, work);
  unknown0000[unknown8900++] = shadow;
  return shadow;
}

void DrPixlShadowMan::shadowDebugInfRender() {
  for (int i = 0; i < unknown8900; i++) {
    unknown0000[i]->debugInfo();
    for (DrPixlShadowObj *shadow = unknown0000[i]->m_drPixlShadowObj; shadow != nullptr; shadow = shadow->m_drPixlShadowObj) {
      if (shadow->dispChk() && (shadow->unknown50 & DrPixlShadowObj::FLAG_UNKNOWN_0) != 0) {
        shadow->debugInfo();
      }
    }
  }
}
} // namespace ml
