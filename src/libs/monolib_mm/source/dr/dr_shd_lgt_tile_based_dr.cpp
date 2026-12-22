#include "dr/dr_shd_lgt_tile_based_dr.h"

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mtl/mem_manager.h"

namespace ml {

DrShdLgtTileBasedDr::DrShdLgtTileBasedDr(DrMan *drMan) : m_drMan(drMan), unknown378(nullptr), unknown380(0), unknown384(0), unknown388(nullptr), unknown390(nullptr) { createWork(); }

DrShdLgtTileBasedDr::~DrShdLgtTileBasedDr() {
  if (unknown378 != nullptr) {
    mtl::MemManager::deallocate(unknown378, 0, false);
    unknown378 = nullptr;
  }
}

void DrShdLgtTileBasedDr::createWork() {
  for (int i = 0; i < 4; i++) {
    int num = i == 0 ? 0x100 : 0x10;
    int pntSize = num * 0x30;
    int sptSize = num * 0x40;
    unknown001 &view = unknown18[i];
    view.unknown00.setup(pntSize);
    view.unknown38.setup(sptSize);
    view.unknown70.setup(0x280);
    view.unknowna8.setupArray(0x1b);
    u32 size = 0x10;
    view.unknowna8.unknown0c = 0;
    for (int j = 0; j < 0x1b; j++) {
      view.unknowna8.unknown0c += (size + (-size & 0xff)) * 2;
    }
    view.unknowna8.unknown002();
    for (int j = 0; j < 0x1b; j++) {
      view.unknowna8.unknown0c += view.unknowna8[j].setupArray(size, view.unknowna8.unknown18, view.unknowna8.unknown0c);
    }
  }
  addViewInfo(0);
}

void DrShdLgtTileBasedDr::stockPntList(DrLightObjPnt *light) {
  unknown001 &view = unknown18[unknown08];
  int num = unknown08 == 0 ? 0x100 : 0x10;
  if (num == view.unknownd0) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown380 -= sizeof(unknown002);
  unknown002 *entry = static_cast<unknown002 *>(unknown388);
  unknown388 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  entry->unknown10 = viewPosition.x;
  entry->unknown14 = viewPosition.y;
  entry->unknown18 = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknown90.r;
  entry->unknown04 = light->unknown90.g;
  entry->unknown08 = light->unknown90.b;
  entry->unknown0c = light->unknownb4[0];
  entry->unknown20 = 1.0f / light->m_size;
  entry->unknown24 = 0.0f;
  // The game scales by 255.0f (0x7100f65754), converts with fcvtzs and inserts the flag with bfi into bit 31 (0x710089eb88-0x710089eb94);
  // the flag first and the mask spelling are the only form that matched.
  entry->unknown28 = (static_cast<u32>(light->unknowna0) << 31) | (static_cast<u32>(static_cast<int>(light->unknownb4[1] * 255.0f)) & 0x7fffffff);
  entry->unknown2c = light->unknowna4;
  view.unknownd0++;
}

void DrShdLgtTileBasedDr::stockBegin() {
  unknown001 &view = unknown18[unknown08];
  view.unknownd0 = 0;
  view.unknownd4 = 0;
  unknown380 = view.unknown00.m_size;
  unknown384 = view.unknown38.m_size;
  unknown388 = view.unknown00.getBuff();
  unknown390 = view.unknown38.getBuff();
}

void DrShdLgtTileBasedDr::update() {}

void DrShdLgtTileBasedDr::addViewInfo(int cate) {}

void DrShdLgtTileBasedDr::delViewInfo(int cate) {}

void DrShdLgtTileBasedDr::debugRender() {}

void DrShdLgtTileBasedDr::stockEnd() {}

} // namespace ml
