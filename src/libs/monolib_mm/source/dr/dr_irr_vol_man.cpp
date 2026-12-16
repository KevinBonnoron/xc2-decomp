#include "dr/dr_irr_vol_man.h"

#include "bin/bin_binary_resolver.h"
#include "dr/dr_irr_vol_cascade.h"
#include "dr/dr_irr_vol_sector.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/cache_draw.h"
#include "ml/ml_mem.h"
#include "ml/scn.h"
#include "ml/scn_util.h"
#include "mm_math/mm_aabb.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrIrrVolMan::DrIrrVolMan(DrMan *drMan)
    : m_drMan(drMan), unknown08(nullptr), unknown98(nullptr), m_memHandlebaseAllocator(MlMem::getProductMem()), unknown0b0(0.0f), unknown0b4(0), unknown1c8(true), unknown1c9(false) {
  mm::Vec3 pos = mm::Vec3::zero;
  unknown190 = pos;
  unknown1b0 = 1.0f;
  unknown1b8 = 0.0f;
  unknown1c0 = 2;
  m_irrVolCenterPos = unknown190;
  unknown1b4 = unknown1b0;
  unknown1bc = unknown1b8;
  unknown1c4 = unknown1c0;
}

DrIrrVolMan::~DrIrrVolMan() { release(); }

void DrIrrVolMan::release() {
  if (unknown08 == nullptr) {
    return;
  }
  for (u32 i = 0; i < unknown08->unknown20; i++) {
    if (unknown98[i] != nullptr) {
      delete unknown98[i];
      unknown98[i] = nullptr;
    }
  }
  if (unknown98 != nullptr) {
    delete[] unknown98;
    unknown98 = nullptr;
  }
  unknown08 = nullptr;
}

void DrIrrVolMan::create(void *data, const char *name) {
  unknown08 = static_cast<irrvol::SGlobalInfo *>(bin::BinaryResolver::resolve(data));
  unknown10 = name;
}

bool DrIrrVolMan::isValid() const {
  if (unknown08 == nullptr) {
    return false;
  }
  return unknown98 != nullptr;
}

void DrIrrVolMan::getVolumeArea(u32 cascade, mm::Aabb &area) const {
  irrvol::DrIrrVolCascade *irrVolCascade = unknown98[cascade];
  area = irrVolCascade->unknown560[irrVolCascade->unknown5e0];
}

int DrIrrVolMan::getSectorMax(u32 index) const {
  const irrvol::SCascadeInfo &area = unknown08->m_sCascadeInfo[index];
  mm::Vec3 size = area.unknown00.max - area.unknown00.min;
  return static_cast<u32>(size.x / area.unknown24 + 0.5f) * static_cast<u32>(size.z / area.unknown24 + 0.5f);
}

void DrIrrVolMan::update() {
  if (unknown08 != nullptr && unknown98 == nullptr) {
    createResources();
  }
  updateIrrVol(false);
}

void DrIrrVolMan::updateIrrVol(bool force) {
  if (unknown08 == nullptr || unknown98 == nullptr) {
    return;
  }
  DrMan *drMan = m_drMan;
  DrLightMan *lightMan = drMan->unknown588;
  if (lightMan == nullptr) {
    return;
  }
  if (unknown0b4 == 0) {
    irrvol::DrIrrVolCascade *cascade = unknown98[unknown08->unknown20 - 1];
    f32 step = unknown08->m_sCascadeInfo[0].unknown20;
    unknown0b0 = step + unknown0b0;
    mm::Vec3 snapped;
    cascade->calcSnappedWorldPos(snapped, m_irrVolCenterPos);
    mm::Vec3 half = cascade->unknown5a0 * 0.5f;
    mm::Vec3 upper = snapped + half;
    if (unknown0b0 > upper.z) {
      mm::Vec3 lower = snapped - half;
      unknown0b0 = step * 0.5f + lower.z;
    }
    updateTimeAndWether(drMan->m_timerVal, drMan->unknown120[drMan->unknown1c98]->m_weather, 1.0f);
  }
  u32 count = unknown1c4 < unknown08->unknown20 ? unknown1c4 : unknown08->unknown20;
  for (u32 i = 0; i < count; i++) {
    unknown98[i]->update(unknown0b0, unknown0b8, unknown124, lightMan->unknown12c, m_irrVolCenterPos, force, unknown0b4);
  }
  if (unknown1c9) {
    DebDraw *debDraw = DebDraw::get(-1);
    ScnUtil::setPerspective(Scn::get(), debDraw, nullptr);
    for (u32 i = 0; i < unknown08->unknown20; i++) {
      if (i == 0) {
        unknown98[0]->drawDebugInfo(debDraw);
      }
    }
  }
}

void DrIrrVolMan::tail() {
  m_irrVolCenterPos = unknown190;
  unknown1b4 = unknown1b0;
  unknown1bc = unknown1b8;
  unknown1c4 = unknown1c0;
  unknown0b4 ^= 1;
}

void DrIrrVolMan::debugRender() {}

grlib::CGLibTextureBuffer *DrIrrVolMan::getIrrVolTex(u32 cascade, u32 index) const {
  irrvol::DrIrrVolCascade *irrVolCascade = unknown98[cascade];
  return &irrVolCascade->unknown5e8[irrVolCascade->unknown5e0][index];
}

const mm::Vec3 &DrIrrVolMan::getIrrVolUVScale(u32 cascade) const { return unknown98[cascade]->m_irrVolUVScale; }

const mm::Vec3 &DrIrrVolMan::getUVPerPixl(u32 cascade) const { return unknown98[cascade]->m_uVPerPixl; }

const mm::Vec3 &DrIrrVolMan::getIrrVolEyeOffset(u32 cascade) const { return unknown98[cascade]->m_irrVolEyeOffset; }

const mm::Vec3 &DrIrrVolMan::getIrrVolUVOffset(u32 cascade) const { return unknown98[cascade]->m_irrVolUVOffset; }

} // namespace ml
