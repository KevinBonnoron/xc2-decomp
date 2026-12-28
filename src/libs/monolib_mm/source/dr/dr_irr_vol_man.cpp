#include "dr/dr_irr_vol_man.h"
#include "mtl/mem_release.h"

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
#include "mm_math/mm_math.h"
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
    MTL_SAFE_DELETE(unknown98[i]);
  }
  MTL_SAFE_DELETE_ARRAY(unknown98);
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

void DrIrrVolMan::createResources() {
  unknown98 = new (MlMem::getProductMem()) irrvol::DrIrrVolCascade *[unknown08->unknown20];
  for (u32 i = 0; i < unknown08->unknown20; i++) {
    unknown98[i] = new (MlMem::getProductMem()) irrvol::DrIrrVolCascade(unknown08, i, unknown10.c_str());
  }
  for (u32 i = 0; i < unknown08->unknown20; i++) {
    unknown98[i]->createResources();
  }
  const mm::Vec3 &corner = unknown08->m_sCascadeInfo[unknown08->unknown20 - 1].unknown00.max;
  irrvol::DrIrrVolCascade *first = unknown98[0];
  mm::Vec3 snapped;
  first->calcSnappedWorldPos(snapped, corner);
  unknown0b0 = snapped.z;
  updateTimeAndWether(0.41666666f, 0, 1.0f);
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
  u32 count = mm::min(unknown1c4, unknown08->unknown20);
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

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the keys of the daily cycle before and after the key found for the time, wrapping around at both ends; index == count and index == 0 both give the last and the first key. Its only user
// is DrIrrVolMan::updateTimeAndWether (0x71007ed870, 297 instructions). Forms tried written out in that function: `next = index` cleared at both ends with `prev = (index == 0 ? count : index) - 1`
// (296, with or without static_cast<u32>), `next = 0` set inside the range first (296), the decrement and the clearing in one if chain (298), and two if chains over the index (297, 10 lines
// differ: the game compares with count before 0). The unsigned cast in the helper is needed (12 lines differ without it): it keeps `prev < next` from being folded into `prev + 1 <= next`.
static inline void getNeighbourKeys(int index, int count, int &prev, int &next) {
  next = index;
  if (index == count || index == 0) {
    next = 0;
  }
  prev = static_cast<u32>(index == 0 ? count : index) - 1;
}

void DrIrrVolMan::updateTimeAndWether(f32 timerVal, s32 weather, f32 ratio) {
  const irrvol::SGlobalInfo *info = unknown08;
  int count = info->unknown40;
  const f32 *keys = info->unknown48;
  int index;
  for (index = 0; index < count; index++) {
    if (timerVal < keys[index]) {
      break;
    }
  }
  int prev;
  int next;
  getNeighbourKeys(index, count, prev, next);
  f32 from = keys[prev];
  f32 to = keys[next];
  f32 timeRatio;
  if (prev < next) {
    timeRatio = (timerVal - from) / (to - from);
  } else if (from <= timerVal) {
    timeRatio = (timerVal - from) / (1.0f - from + to);
  } else {
    timeRatio = (timerVal + 1.0f - from) / (1.0f - from + to);
  }
  u32 fromIndex = info->unknown40 * weather + prev;
  u32 toIndex = info->unknown40 * weather + next;
  const irrvol::unknown900 *entries = info->unknown50;
  const irrvol::unknown900 *entries2 = info->unknown58;
  irrvol::SHTerms terms;
  irrvol::SHTerms scaled;
  for (int i = 0; i < 3; i++) {
    irrvol::lerpSH(entries2[fromIndex].unknown08.unknown00[i], entries2[toIndex].unknown08.unknown00[i], timeRatio, terms.unknown00[i]);
    irrvol::lerpSH(entries[fromIndex].unknown08.unknown00[i], entries[toIndex].unknown08.unknown00[i], timeRatio, scaled.unknown00[i]);
    for (int j = 0; j < 9; j++) {
      scaled.unknown00[i][j] = scaled.unknown00[i][j] * unknown1b4 + unknown1bc;
    }
  }
  for (int i = 0; i < 3; i++) {
    irrvol::lerpSH(unknown0b8.unknown00[i], terms.unknown00[i], ratio, unknown0b8.unknown00[i]);
    irrvol::lerpSH(unknown124.unknown00[i], scaled.unknown00[i], ratio, unknown124.unknown00[i]);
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
