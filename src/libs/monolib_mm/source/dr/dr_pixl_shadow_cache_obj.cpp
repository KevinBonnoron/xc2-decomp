#include "dr/dr_pixl_shadow_cache_obj.h"

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "grlib/cglib_gpu_cache.h"
#include "ml/cache_draw.h"
#include "ml/scn_util.h"
#include "mm_math/mm_col3.h"
#include "mm_mtl/fixed_array.h"

namespace ml {

void DrPixlShadowCacheObj::createShadow(int size, u32 resArea) {
  unknown80c = size;
  release();
  setClear();
  setTextureInfo(unknown80c, unknown80c, DrPixlFormat::s_ShadowFormat, true, resArea);
}

void DrPixlShadowCacheObj::release() { CGLibDepthTarget::release(); }

void DrPixlShadowCacheObj::begin() {
  setRenderTarget();
  DrMan::get()->m_drCalcMan->m_drCalcViewWork->shadowBegin(unknown810);
}

void DrPixlShadowCacheObj::debugRender(int x, int y, int size) { DrMan::get()->m_drPixlMan->debugRender(*unknown128, x, y, size, size, false, false, 1.0f, true); }

DrPixlShadowCacheObj::DrPixlShadowCacheObj() : unknown800(0), unknown808(0), unknown80c(0), unknown8d0(0.0f, 0.0f, 0.0f), unknown8e0(0), unknown8e4(0), unknown8e8(1), unknown8f0(0), unknown8f2(0) {}

DrPixlShadowCacheObj::~DrPixlShadowCacheObj() { release(); }

bool DrPixlShadowCacheObj::clipTest(const mm::Vec3 &position, f32 radius) { return m_drCalcClipWorkPlane.clipTest(position, radius); }

void DrPixlShadowCacheObj::end() { grlib::CGLibGPUCache::depthInvalidate(*unknown120); }

void DrPixlShadowCacheObj::depthClear() {
  if (!(unknown808 & 2)) {
    clearDepth(false);
    unknown808 |= 2;
  }
}

void DrPixlShadowCacheObj::setClear() { unknown808 &= ~2; }

void DrPixlShadowCacheObj::setNewGrid() { unknown808 &= ~6; }

void DrPixlShadowCacheObj::update(const mm::Mat44 &view, const mm::Mat44 &projection, const mm::Vec3 &center, int gridX, int gridY) {
  unknown810 = view;
  unknown890 = projection;
  unknown850 = view;
  unknown850.unknown002(unknown850, projection);
  unknown8e0 = gridX;
  unknown8e4 = gridY;
  unknown808 |= 4;
  unknown8d0 = center;
  m_drCalcClipWorkPlane.setMatrix(unknown850);
}

bool DrPixlShadowCacheObj::checkGrid(int gridX, int gridY) const {
  if (unknown8e0 <= gridX + 2 && unknown8e0 >= gridX && unknown8e4 <= gridY + 2 && unknown8e4 >= gridY) {
    return false;
  }
  return true;
}

void DrPixlShadowCacheObj::setBigMode(bool isBig) {
  if (isBig) {
    unknown808 |= 8;
  } else {
    unknown808 &= ~8;
  }
}

void DrPixlShadowCacheObj::setID(int id) {
  unknown8e8 = 1ull << id;
  unknown8f2 = id;
}

void DrPixlShadowCacheObj::debugInfoRender() {
  DebDraw *debDraw = DebDraw::get(-1);
  ScnUtil::setPerspective(DrMan::get()->unknown68, debDraw, nullptr);
  debDraw->setCol(mm::Col3(1.0f, 0.0f, 0.0f), 1.0f);
  mm::Mat44 inverse = unknown810;
  inverse.unknown012();
  f32 half = 2.0f / unknown890.rows[0][0] * 0.5f;
  f32 depth = 2.0f / unknown890.rows[2][2];
  f32 depths[2] = {0.0f, depth};
  mm::Vec3 point;
  DrMan *man = DrMan::get();
  bool isZ = man->unknown120[man->unknown1c98]->unknown1027;
  if (isZ) {
    debDraw->setZComp(true);
    debDraw->setZWrite(true);
  } else {
    debDraw->setZComp(false);
    debDraw->setZWrite(false);
  }
  for (int i = 0; i < 2; i++) {
    if (isZ) {
      debDraw->begin(7, 4);
      inverse.unknown031(point, mm::Vec3(-half, -half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(-half, half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(half, half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(half, -half, depths[i]));
      debDraw->add(point);
    } else {
      debDraw->begin(3, 5);
      inverse.unknown031(point, mm::Vec3(-half, -half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(-half, half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(half, half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(half, -half, depths[i]));
      debDraw->add(point);
      inverse.unknown031(point, mm::Vec3(-half, -half, depths[i]));
      debDraw->add(point);
    }
    debDraw->end();
  }
  if (isZ) {
    debDraw->begin(6, 10);
    inverse.unknown031(point, mm::Vec3(-half, -half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, -half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, -half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, -half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, -half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, -half, depths[1]));
    debDraw->add(point);
  } else {
    debDraw->begin(3, 8);
    inverse.unknown031(point, mm::Vec3(-half, -half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, -half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, -half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, -half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(half, half, depths[1]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, half, depths[0]));
    debDraw->add(point);
    inverse.unknown031(point, mm::Vec3(-half, half, depths[1]));
    debDraw->add(point);
  }
  debDraw->end();
}

} // namespace ml
