#include "dr/dr_pixl_shadow_cache_man.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_clip_work_view_poli.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "mm_mtl/fixed_array.h"

namespace ml {

// Inferred role: whether the light ray through a shadow cache object crosses the view, as wide as half the diagonal of its area; original name unknown.
static inline bool unknown930(const DrCalcViewWork *viewWork, const DrPixlShadowCacheObj &obj, const mm::Vec3 &direction) {
  f32 half = 2.0f / obj.unknown890.rows[0][0] * 0.5f;
  return viewWork->m_drCalcClipWorkViewPoli.clipLineTest(obj.unknown8d0, direction, sqrtf(half * half + half * half + half * half));
}

// Inferred role: renders the casters of a shadow cache object; original name unknown.
static inline void unknown931(DrMdlMan *mdlMan, DrPixlShadowCacheObj &obj) {
  obj.begin();
  mdlMan->shadowCacheRender(obj);
  obj.end();
}

DrPixlShadowCacheMan::DrPixlShadowCacheMan(DrPixlMan *pixlMan)
    : unknown00(0), m_drPixlMan(pixlMan), unknown18780(10000.0f, 10000.0f, 10000.0f), unknown18790(1.0f, -2.0f, 1.0f), unknown187a0(3), unknown187a8(0), unknown187ac(0), unknown187b0(0),
      unknown187b8(0), unknown187c0(0) {
  unknown187a4 = 9;
  const f32 ranges[4] = {20.0f, 120.0f, 1000.0f, 256.0f};
  for (s32 i = 0; i < 4; i++) {
    m_SHCACHE_WORK_TBL[i].unknown5850 = ranges[i];
    m_SHCACHE_WORK_TBL[i].unknown5854 = 1024;
    m_SHCACHE_WORK_TBL[i].unknown5858 = 0.001f;
    m_SHCACHE_WORK_TBL[i].unknown585c = 100.0f;
    m_SHCACHE_WORK_TBL[i].unknown5860 = 0.0f;
  }
  // The loop sets the four ranges; the last table then replaces its other settings.
  m_SHCACHE_WORK_TBL[3].unknown5854 = 256;
  m_SHCACHE_WORK_TBL[3].unknown5860 = -761.0f;
  m_SHCACHE_WORK_TBL[3].unknown5858 = 0.0001f;
  m_SHCACHE_WORK_TBL[3].unknown585c = 1141.0f;
  buffUpdate();
  unknown18790.unknown001();
}

DrPixlShadowCacheMan::~DrPixlShadowCacheMan() {
  m_shadowDirUniform.unknown001();
  if (unknown00 & 2) {
    for (int i = 0; i < 4; i++) {
      m_SHCACHE_WORK_TBL[i].m_cGLibDepthTarget.release();
    }
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < unknown187a4; j++) {
      m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j].release();
    }
  }
}

void DrPixlShadowCacheMan::createCacheBuff() {
  m_shadowDirUniform.unknown001();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < unknown187a4; j++) {
      m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j].release();
      m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j].unknown8f0 = i;
    }
  }
  DrPixlMemMan *memMan = DrPixlMemMan::get();
  u32 resArea = memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1e8;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < unknown187a4; j++) {
      m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j].createShadow(m_SHCACHE_WORK_TBL[i].unknown5854, resArea);
      m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j].setID(j + i * unknown187a4);
      resArea += memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1f0;
    }
  }
  resArea = memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1f4;
  for (int j = 0; j < unknown187a4; j++) {
    m_SHCACHE_WORK_TBL[3].m_drPixlShadowCacheObj[j].createShadow(m_SHCACHE_WORK_TBL[3].unknown5854, resArea);
    m_SHCACHE_WORK_TBL[3].m_drPixlShadowCacheObj[j].setID(j + 3 * unknown187a4);
    m_SHCACHE_WORK_TBL[3].m_drPixlShadowCacheObj[j].unknown808 |= 0x10;
    resArea += memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1fc;
  }
  m_shadowDirUniform.setupArray(4);
  m_shadowDirUniform.unknown0c = 0x800;
  m_shadowDirUniform.unknown002();
  for (int i = 0; i < 4; i++) {
    m_shadowDirUniform.unknown0c += m_shadowDirUniform[i].setupArray(0x40, m_shadowDirUniform.unknown18, m_shadowDirUniform.unknown0c);
  }
  unknown00 |= 1;
}

void DrPixlShadowCacheMan::createShadowTemp() {
  DrMan::get();
  if (unknown00 & 2) {
    for (int i = 0; i < 4; i++) {
      m_SHCACHE_WORK_TBL[i].m_cGLibDepthTarget.release();
    }
    unknown00 &= ~2;
  }
  unknown00 |= 2;
  resetColorBuff();
}

void DrPixlShadowCacheMan::resetColorBuff() {
  DrPixlMemMan *memMan = DrPixlMemMan::get();
  u32 resArea = memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1ec;
  m_SHCACHE_WORK_TBL[0].m_cGLibDepthTarget.setTextureInfo(m_SHCACHE_WORK_TBL[0].unknown5854, m_SHCACHE_WORK_TBL[0].unknown5854, DrPixlFormat::s_ShadowFormat, true, resArea);
  resArea += memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1f0;
  m_SHCACHE_WORK_TBL[1].m_cGLibDepthTarget.setTextureInfo(m_SHCACHE_WORK_TBL[1].unknown5854, m_SHCACHE_WORK_TBL[1].unknown5854, DrPixlFormat::s_ShadowFormat, true, resArea);
  resArea += memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1f0;
  m_SHCACHE_WORK_TBL[2].m_cGLibDepthTarget.setTextureInfo(m_SHCACHE_WORK_TBL[2].unknown5854, m_SHCACHE_WORK_TBL[2].unknown5854, DrPixlFormat::s_ShadowFormat, true, resArea);
  DrMan::getIns();
  resArea = memMan->unknown010[DrMan::getIns()->unknown1c98].unknown1f8;
  m_SHCACHE_WORK_TBL[3].m_cGLibDepthTarget.setTextureInfo(m_SHCACHE_WORK_TBL[3].unknown5854, m_SHCACHE_WORK_TBL[3].unknown5854, DrPixlFormat::s_ShadowFormat, true, resArea);
  DrMan::getIns();
}

void DrPixlShadowCacheMan::buffUpdate() {
  createCacheBuff();
  createShadowTemp();
}

bool DrPixlShadowCacheMan::isShadowMap() const { return unknown00 & 8; }

void DrPixlShadowCacheMan::callShadowCacheUpdate(bool isAll) { unknown00 = unknown00 | (isAll ? 0x180 : 0x80); }

void DrPixlShadowCacheMan::callShadowCacheVariance() { unknown00 |= 0x400; }

void DrPixlShadowCacheMan::callFgShadowCacheUpdate() {}

void DrPixlShadowCacheMan::shadowCacheRender() {
  if (DrMan::get()->unknown1d7a) {
    return;
  }
  DrCalcViewWork *viewWork = DrMan::get()->m_drCalcMan->m_drCalcViewWork;
  mm::Vec3 move;
  move.x = unknown18780.x - viewWork->unknown400.x;
  move.y = unknown18780.y - viewWork->unknown400.y;
  move.z = unknown18780.z - viewWork->unknown400.z;
  unknown187c0--;
  if (unknown187c0 < 0) {
    unknown187c0 = 0;
  }
  DrMan *man = DrMan::get();
  bool isAll = man->unknown120[man->unknown1c98]->unknown104c;
  bool isForce = false;
  if (unknown00 & 0x200) {
    unknown00 &= ~0x200;
    isForce = true;
  }
  f32 distance = move.unknown005(move);
  int limit = 4;
  if (distance >= 3600.0f) {
    unknown187c0 = 4;
    isForce = true;
  } else if (distance >= 9.0f) {
    unknown187c0 = 4;
  } else if (unknown187c0 == 0 && !(unknown00 & 0x10)) {
    limit = 1;
  }
  unknown18780 = viewWork->unknown400;
  unknown00 &= ~0x10;
  DrMdlMan *mdlMan = DrMan::get()->m_drMdlMan;
  DrAPCache *apCache = DrMan::get()->m_drAPCache;
  DrMan::get();
  apCache->shadowBegin();
  DrAPGxType::beginShadow();
  m_drPixlMan->unknown858 = 0;
  int budget = 0;
  u64 done = 0;
  int drawn = 0;
  if (!isAll) {
    if (isForce) {
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < unknown187a4; j++) {
          if (!(unknown187b0 & (1ull << (j + i * unknown187a4)))) {
            DrPixlShadowCacheObj &obj = m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j];
            if (unknown930(viewWork, obj, unknown18790)) {
              obj.depthClear();
              drawn++;
              obj.setBigMode(true);
              unknown931(mdlMan, obj);
            }
          }
        }
      }
    } else {
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < unknown187a4 && budget < limit; j++) {
          if (!(unknown187b0 & (1ull << (j + i * unknown187a4)))) {
            DrPixlShadowCacheObj &obj = m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j];
            if (unknown930(viewWork, obj, unknown18790)) {
              done |= 1ull << (j + i * unknown187a4);
              drawn++;
              budget++;
              obj.depthClear();
              obj.setBigMode(false);
              unknown931(mdlMan, obj);
              unknown187b0 |= 1ull << (j + i * unknown187a4);
            }
          }
        }
      }
      if (budget < limit) {
        for (int i = 0; i < 4; i++) {
          for (int j = 0; j < unknown187a4 && budget < limit; j++) {
            if (!((1ull << (j + i * unknown187a4)) & (unknown187b0 | done))) {
              drawn++;
              budget++;
              DrPixlShadowCacheObj &obj = m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j];
              obj.depthClear();
              obj.setBigMode(false);
              unknown931(mdlMan, obj);
              unknown187b0 |= 1ull << (j + i * unknown187a4);
            }
          }
        }
      }
    }
  } else {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < unknown187a4; j++) {
        if (!(unknown187b0 & (1ull << (j + i * unknown187a4)))) {
          DrPixlShadowCacheObj &obj = m_SHCACHE_WORK_TBL[i].m_drPixlShadowCacheObj[j];
          obj.depthClear();
          unknown931(mdlMan, obj);
          unknown187b0 |= 1ull << (j + i * unknown187a4);
          drawn++;
        }
      }
    }
  }
  if (drawn > 4) {
    unknown00 |= 0x10;
    unknown187c0 = 4;
  }
  DrAPGxType::endShadow();
  DrMan::get()->m_drCalcMan->shadowEnd();
}

void DrPixlShadowCacheMan::fastRender() {
  if (unknown00 & 0x28) {
    if (!isShadowMap() || unknown187ac == 0 || DrMan::get()->unknown1d7a) {
      clearShadowMap();
    } else {
      shadowmapRender(0);
      shadowmapRender(1);
      shadowmapRender(2);
    }
    shadowmapRender(3);
    unknown00 &= ~0x20;
  }
}

void DrPixlShadowCacheMan::debugShadowCacheRender() {
  DrMan *man = DrMan::get();
  int index = static_cast<int>(man->unknown120[man->unknown1c98]->unknown102c - 1.0f);
  if (index < 0) {
    index = 0;
  }
  if (index > 3) {
    index = 3;
  }
  int size = DrMan::get()->unknown5b8->unknown18 / 8;
  int x = 0;
  int y = 0;
  int column = 0;
  for (int i = 0; i < unknown187a4; i++) {
    DrMan::get()->m_drPixlMan->debugRender(*m_SHCACHE_WORK_TBL[index].m_drPixlShadowCacheObj[i].unknown128, x, y, size, size, false, false, 1.0f, true);
    column++;
    if (column >= unknown187a0) {
      x = 0;
      y += size;
      column = 0;
    } else {
      x += size;
    }
  }
  m_drPixlMan->debugRender(*m_SHCACHE_WORK_TBL[index].m_cGLibDepthTarget.unknown128, x, y, size, size, false, false, 1.0f, true);
}

void DrPixlShadowCacheMan::endMode() { unknown00 |= 0x40; }

void DrPixlShadowCacheMan::debugInfoRender() {}

void DrPixlShadowCacheMan::setShadowDirRenderTarget(int index) { m_SHCACHE_WORK_TBL[index].m_cGLibDepthTarget.setRenderTarget(); }

void DrPixlShadowCacheMan::setupDirRenderTarget(int index) { m_SHCACHE_WORK_TBL[index].m_cGLibDepthTarget.setRenderTarget(); }

void *DrPixlShadowCacheMan::getShadowDirUniform(int index) { return &m_shadowDirUniform[index]; }

void DrPixlShadowCacheMan::clearShadowMap() {
  m_SHCACHE_WORK_TBL[0].m_cGLibDepthTarget.clearDepth(false);
  m_SHCACHE_WORK_TBL[1].m_cGLibDepthTarget.clearDepth(false);
  m_SHCACHE_WORK_TBL[2].m_cGLibDepthTarget.clearDepth(false);
  m_SHCACHE_WORK_TBL[3].m_cGLibDepthTarget.clearDepth(false);
}

void DrPixlShadowCacheMan::clearZeroShadowMap() {
  m_SHCACHE_WORK_TBL[0].m_cGLibDepthTarget.clearValDepth(0.0f, false);
  m_SHCACHE_WORK_TBL[1].m_cGLibDepthTarget.clearValDepth(0.0f, false);
  m_SHCACHE_WORK_TBL[2].m_cGLibDepthTarget.clearValDepth(0.0f, false);
  m_SHCACHE_WORK_TBL[3].m_cGLibDepthTarget.clearValDepth(0.0f, false);
}

void DrPixlShadowCacheMan::addShadowCacheUpdate(bool) {
  unknown187ac++;
  unknown00 |= 0x80;
}

void DrPixlShadowCacheMan::delShadowCacheUpdate() {
  unknown187ac--;
  if (unknown187ac < 0) {
    unknown187ac = 0;
  }
  unknown00 |= 0x180;
}

void DrPixlShadowCacheMan::callSelectShadowCacheUpdate(u64 mask) { unknown187b0 &= ~mask; }

bool DrPixlShadowCacheMan::isShadowCache() const { return unknown187ac != 0 && isShadowMap(); }

u32 DrPixlShadowCacheMan::clipDirShadowChk(const mm::Vec3 &position, f32 radius, bool isFirst) {
  if (!isShadowMap()) {
    return 0;
  }
  if (!isFirst) {
    DrCalcViewWork *viewWork = DrMan::get()->m_drCalcMan->m_drCalcViewWork;
    const mm::Vec3 &direction = unknown18790;
    if (!viewWork->m_drCalcClipWorkViewPoli.clipLineTest(position, direction, radius)) {
      return 0;
    }
  }
  u32 result = 0;
  for (int i = 0; i < 3; i++) {
    int type = m_drCalcClipWorkShadowPlane[i].clipTypeTest(position, radius);
    if (type != 0) {
      result |= 0x800 << i;
      if (type != 2) {
        break;
      }
    }
  }
  return result;
}

void DrPixlShadowCacheMan::shadowmapRender(int index) {
  unknown187a8 = index;
  DrMdlMan *mdlMan = DrMan::get()->m_drMdlMan;
  DrAPCache *apCache = DrMan::get()->m_drAPCache;
  DrAPGxType::shadowCacheSetup();
  m_drPixlMan->unknown858 = 0;
  SHCACHE_WORK_TBL &table = m_SHCACHE_WORK_TBL[index];
  table.m_cGLibDepthTarget.setRenderTarget();
  DrMan::get();
  f32 range = table.unknown5850;
  f32 x = unknown18790.x;
  f32 y = unknown18790.y;
  f32 z = unknown18790.z;
  if (index == 3) {
    x = 0.0f;
    z = 0.0f;
  }
  f32 centerX = table.unknown5938 * 2.0f;
  f32 centerY = table.unknown593c * 2.0f;
  f32 length = sqrtf(x * x + z * z);
  if (index == 3) {
    y = -1.0f;
  }
  f32 depth = table.unknown585c;
  f32 slope = -range * (length / y) / depth * 2.0f;
  DrShdDataList *shdList = DrMan::get()->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getShadowShdObj(0);
  shdList->unknown002(shader);
  {
    f32 vec[4];
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    int location = (shader->unknown38 + shader->unknown58)->getTextureLocation("deptTex");
    bool isSet = false;
    for (int i = 0; i < unknown187a4; i++) {
      DrPixlShadowCacheObj &obj = table.m_drPixlShadowCacheObj[i];
      s32 gridX = obj.unknown8e0 - table.unknown5930;
      s32 gridY = obj.unknown8e4 - table.unknown5934;
      f32 offsetX = centerX + 2.0f * gridX - 3.0f;
      vec[2] = offsetX;
      f32 offsetY = centerY + 2.0f * (gridY - 1) - 1.0f;
      vec[3] = offsetY;
      if (offsetX > -2.0f && offsetX < 2.0f && offsetY > -2.0f && offsetY < 2.0f) {
        if (isSet) {
          uniform.unknown20.Rebuilding();
          static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
        }
        f32 *buff = reinterpret_cast<f32 *>(uniform.getBuff());
        vec[0] = 1.0f;
        vec[1] = 1.0f;
        grlib::ShdF32SetVec4(buff, vec);
        vec[2] = 0.0f;
        vec[0] = slope * vec[3] * -0.5f;
        vec[1] = 0.0f;
        vec[3] = 0.0f;
        grlib::ShdF32SetVec4(buff + 4, vec);
        uniform.updateData();
        uniform.setUniformBlock();
        apCache->beginTexSampling(2, 1);
        isSet = true;
        apCache->setTexture(*obj.unknown128, location);
        shdList->renderQuads();
      }
    }
  }
  DrAPGxType::setupDepthContl(1, 1, 1);
  if (index != 3) {
    mdlMan->shadowCacheAddRender(index);
  }
  DrAPGxType::endShadow();
}

} // namespace ml
