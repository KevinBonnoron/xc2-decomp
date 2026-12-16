#include "dr/dr_pixl_post_obj_ssr.h"

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "grlib/cglib_render_target.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {

// Inferred role: deletes an object and clears the pointer; original name unknown.
template <typename T> inline void unknown001(T *&object) {
  T *deleted = object;
  if (deleted != nullptr) {
    delete deleted;
    object = nullptr;
  }
}

DrPixlPostObjSSR::DrPixlPostObjSSR(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan) {
  unknown18 = 0;
  unknown20 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  for (s32 i = 0; i < 2; i++) {
    m_reflectionTexture[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  unknown38 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown18 |= 3;
  resetColorBuff();
}

DrPixlPostObjSSR::~DrPixlPostObjSSR() {
  unknown001(m_reflectionTexture[0]);
  unknown001(m_reflectionTexture[1]);
  unknown001(unknown20);
  unknown001(unknown38);
}

void DrPixlPostObjSSR::resetColorBuff() {
  f32 width = static_cast<f32>(m_drMan->unknown5b8->unknown18);
  f32 height = static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    for (s32 i = 0; i < 2; i++) {
      m_reflectionTexture[i]->setTextureInfo(width * 0.5f, height * 0.5f, DrPixlFormat::s_SsrFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[i]);
    }
  } else {
    u32 index = DrMan::s_nDblIdx;
    m_reflectionTexture[index]->setTextureInfo(width * 0.5f, height * 0.5f, DrPixlFormat::s_SsrFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[index]);
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  unknown20->setTextureInfo(width * 0.25f, height * 0.25f, DrPixlFormat::s_SsrFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[2]);
  unknown38->setTextureInfo(width * 0.25f, height * 0.25f, DrPixlFormat::s_DepthBufferFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[3]);
}

void DrPixlPostObjSSR::releaseColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    m_reflectionTexture[0]->releaseTexture();
    m_reflectionTexture[1]->releaseTexture();
  } else {
    m_reflectionTexture[DrMan::s_nDblIdx]->releaseTexture();
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  unknown20->releaseTexture();
  unknown38->releaseTexture();
}

void DrPixlPostObjSSR::render() {
  if (!m_drMan->unknown120[m_drMan->unknown1c98]->getSSROn()) {
    unknown18 |= 2;
    return;
  }
  if ((unknown18 & 2) != 0) {
    unknown18 &= ~2;
    m_reflectionTexture[0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
    m_reflectionTexture[1]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
  if ((unknown18 & 1) != 0) {
    m_reflectionTexture[DrMan::s_nDblIdx]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
    unknown18 &= ~1;
    return;
  }
  raymarch2();
  temporalSuperSampling2();
}

void DrPixlPostObjSSR::debugRender() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknown489) {
    DrPixlRenderTarget *target = m_reflectionTexture[DrMan::s_nDblIdx];
    s32 width = target->unknownbc >> postParm->unknownf78;
    s32 height = target->unknownc0 >> postParm->unknownf78;
    target->debugRender(0, 0, width, height, false, true, 1.0f, true);
    unknown20->debugRender(width + 1, 0, width, height, false, true, 1.0f, true);
    unknown38->debugRender(0, height + 1, width, height, false, true, 1.0f, true);
  }
}

void DrPixlPostObjSSR::update() {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (!m_drMan->m_drCalcMan->m_drCalcViewWork->unknown9aa) {
    if (m_drMan->m_autoResetScene) {
      // Measured: reading unknownf88 before the duration matches (36=36); the plain expression leaves 21 rows differing (the registers of unknownf88 and unknownf8c).
      f32 f88 = parm->unknownf88;
      f32 duration = parm->unknownf8c > 0.0f ? parm->unknownf8c * 30.0f : 1.0f;
      f32 value = f88 + m_drMan->m_glbSpd / duration;
      f32 upper = value > 1.0f ? 1.0f : value;
      parm->unknownf88 = value < 0.0f ? 0.0f : upper;
      return;
    }
  } else if (m_drMan->m_autoResetScene && parm->unknownf8c > 0.0f) {
    parm->unknownf88 = 0.0f;
    return;
  }
  parm->unknownf88 = 1.0f;
}

void DrPixlPostObjSSR::setClear() { unknown18 |= 1; }

DrPixlRenderTarget *DrPixlPostObjSSR::getReflectionTexture() const { return m_reflectionTexture[DrMan::s_nDblIdx]; }

} // namespace ml
