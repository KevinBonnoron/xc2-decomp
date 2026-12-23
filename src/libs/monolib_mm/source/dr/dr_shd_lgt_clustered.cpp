#include "dr/dr_shd_lgt_clustered.h"

#include <math.h>
#include <string.h>

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

const DrShdLgtClustered::unknown001 DrShdLgtClustered::c_ClusterSettings[4] = {
    {20, 12, 16, 20, 256},
    {5, 3, 4, 5, 16},
    {5, 3, 4, 20, 128},
    {5, 3, 4, 5, 16},
};

DrShdLgtClustered::DrShdLgtClustered(DrMan *drMan, bool isLowResolution)
    : m_drMan(drMan), unknown18(isLowResolution), unknown660(nullptr), unknown668(0), unknown66c(0), unknown670(nullptr), unknown678(nullptr), unknown680(nullptr), unknown688(nullptr), unknown690(0),
      unknown694(0), unknown698(nullptr) {
  createWork();
}

DrShdLgtClustered::~DrShdLgtClustered() {
  if (unknown660 != nullptr) {
    mtl::MemManager::deallocate(unknown660, 0, false);
    unknown660 = nullptr;
  }
}

void DrShdLgtClustered::createWork() {
  const unknown001 *setting0 = getClusterSetting(0);
  u32 size = 0;
  for (int i = 0; i < 4; i++) {
    size += getClusterSetting(i)->unknown08 * 4 + 4;
  }
  int paramSize = unknown18 ? 0x40 : 0x1d0;
  u32 nodeNum = setting0->unknown0c * setting0->unknown00 * setting0->unknown04 * setting0->unknown08;
  u32 listBytes = setting0->unknown04 * setting0->unknown00 * setting0->unknown08 * 8;
  size += nodeNum * 16;
  size += listBytes;
  size += listBytes;
  unknown694 = nodeNum;
  unknown660 = mtl::MemManager::allocate(m_drMan->unknown14, size, 0x20, false, "no name", 0);
  u32 offset = 0;
  for (int i = 0; i < 4; i++) {
    const unknown001 *setting = getClusterSetting(i);
    unknown002 &view = unknown20[i];
    u32 pointSize = setting->unknown10 * 0x30;
    u32 spotSize = setting->unknown10 * 0x40;
    u32 pointerListSize = setting->unknown00 * setting->unknown04 * setting->unknown08 * 8;
    view.unknown00.setup(pointSize);
    view.unknown38.setup(spotSize);
    view.unknown70.setup(pointerListSize);
    view.unknowne0.setup(paramSize);
    view.unknown118.setup(0x30);
    view.unknown168 = reinterpret_cast<f32 *>(static_cast<u8 *>(unknown660) + offset);
    offset += setting->unknown08 * 4 + 4;
    int listSize = setting->unknown00 * setting->unknown04 * setting->unknown08 * setting->unknown0c;
    view.unknowna8.setup(listSize);
  }
  u8 *work = static_cast<u8 *>(unknown660);
  unknown680 = reinterpret_cast<void **>(work + offset);
  u32 pointSpotOffset = offset + listBytes;
  unknown688 = reinterpret_cast<void **>(work + pointSpotOffset);
  pointSpotOffset += listBytes;
  unknown698 = work + pointSpotOffset;
  addViewInfo(0);
  m_drResFetch.setLgtVertexParam();
}

const DrShdLgtClustered::unknown001 *DrShdLgtClustered::getClusterSetting(u32 cate) const { return &c_ClusterSettings[(unknown18 << 1) | (cate != 0)]; }

void DrShdLgtClustered::stockPntList(DrLightObjPnt *light) {
  unknown002 &view = unknown20[unknown08];
  const unknown001 *setting = getClusterSetting(unknown08);
  if (setting->unknown10 == view.unknown150) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown668 -= sizeof(unknown003);
  unknown003 *entry = static_cast<unknown003 *>(unknown670);
  unknown670 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  entry->unknown10 = viewPosition.x;
  entry->unknown14 = viewPosition.y;
  entry->unknown18 = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknown90.r;
  entry->unknown04 = light->unknown90.g;
  entry->unknown08 = light->unknown90.b;
  entry->unknown0c = light->unknownb4[0];
  f32 intensity = selectIntensity(light->unknowna0, light->unknowna4);
  entry->unknown20 = 1.0f / light->m_size;
  entry->unknown24 = 0.0f;
  entry->unknown28 = light->unknownb4[1];
  entry->unknown2c = intensity;
  view.unknown150++;
}

void DrShdLgtClustered::stockSptList(DrLightObjSpt *light) {
  unknown002 &view = unknown20[unknown08];
  const unknown001 *setting = getClusterSetting(unknown08);
  if (setting->unknown10 == view.unknown154) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown66c -= sizeof(unknown005);
  unknown005 *entry = static_cast<unknown005 *>(unknown678);
  unknown678 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  mm::Vec3 direction = mm::unknown019(matrix, -light->unknown90);
  direction.unknown001();
  f32 halfAngle = light->unknownbc * 0.5f;
  f32 innerAngle = halfAngle * (1.0f - light->unknowne0);
  f32 range = fabsf(halfAngle - innerAngle);
  entry->unknown10 = viewPosition.x;
  entry->unknown14 = viewPosition.y;
  entry->unknown18 = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknownb0.r;
  entry->unknown04 = light->unknownb0.g;
  entry->unknown08 = light->unknownb0.b;
  entry->unknown0c = light->unknowndc;
  f32 intensity = selectIntensity(light->unknownc4, light->unknownc8);
  entry->unknown20 = cosf(halfAngle);
  if (range > 0.0001f) {
    entry->unknown24 = 1.0f / (cosf(innerAngle) - cosf(halfAngle));
  } else {
    entry->unknown24 = 999999995904.0f;
  }
  entry->unknown28 = light->unknowne4;
  entry->unknown2c = intensity;
  entry->unknown30 = direction.x;
  entry->unknown34 = direction.y;
  entry->unknown38 = direction.z;
  entry->unknown3c = 1.0f / light->m_size;
  view.unknown154++;
}

void DrShdLgtClustered::stockBegin() {
  unknown002 &view = unknown20[unknown08];
  const unknown001 *setting = getClusterSetting(unknown08);
  view.unknown150 = 0;
  view.unknown154 = 0;
  view.unknown158 = 0;
  unknown668 = view.unknown00.m_size;
  unknown66c = view.unknown38.m_size;
  unknown670 = view.unknown00.getBuff();
  unknown678 = view.unknown38.getBuff();
  u32 clusterNum = setting->unknown00 * setting->unknown04 * setting->unknown08;
  memset(unknown680, 0, clusterNum * sizeof(void *));
  memset(unknown688, 0, clusterNum * sizeof(void *));
  unknown690 = 0;
}

void DrShdLgtClustered::stockEnd() {
  unknown002 &view = unknown20[unknown08];
  if (view.unknown150 == 0 && view.unknown154 == 0) {
    memset(view.unknown70.getBuff(), 0, static_cast<int>(view.unknown70.m_size));
  } else {
    updateCluster();
    if (view.unknown158 == 0) {
      return;
    }
    ssboBiteSwap();
  }
  const unknown001 *setting = getClusterSetting(unknown08);
  const DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  if (view.unknown150 != 0) {
    view.unknown00.updateData();
  }
  if (view.unknown154 != 0) {
    view.unknown38.updateData();
  }
  view.unknown70.updateData();
  unknown004 *param = static_cast<unknown004 *>(view.unknown118.getBuff());
  tanf(viewWork->unknown4c4 * 0.5f);
  param->unknown00 = m_drMan->unknown5b8->unknown18 / setting->unknown00;
  param->unknown04 = m_drMan->unknown5b8->unknown1c / setting->unknown04;
  param->unknown08 = m_drMan->unknown5b8->unknown18;
  param->unknown0c = m_drMan->unknown5b8->unknown1c;
  param->unknown10 = setting->unknown00;
  param->unknown14 = setting->unknown04;
  param->unknown18 = setting->unknown08;
  param->unknown1c = 0;
  param->unknown20 = mm::Vec4(-logf(view.unknown15c), 1.0f / logf(view.unknown160), static_cast<f32>(setting->unknown08) - 1.0f, static_cast<f32>(view.unknown158));
  view.unknown118.updateData();
}

// The game computes the three components before the first store (the result may alias an operand) and stores z, y, x (0x7100892610:
// stp for y and z first, 0x710089262c: x after the square root), which mm::Vec3::unknown004 does.
void DrShdLgtClustered::createPlaneEquation(mm::Vec3 &result, const mm::Vec3 &first, const mm::Vec3 &second) {
  result.unknown004(first, second);
  result.unknown001();
}

bool DrShdLgtClustered::planeVsCone(const mm::Vec3 &first, const mm::Vec3 &normal, const mm::Vec3 &second, const mm::Vec3 &direction, f32 range, f32 angle) const {
  // The two vector locals place the loads as the game does (0x71008923d8-0x71008923e0: the normal is loaded whole before the direction); the 99
  // instructions are the same with the plain member expressions but scheduled differently.
  mm::Vec3 offset = second - first;
  f32 distance = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
  if (distance > range) {
    return false;
  }
  if (distance <= 0.001f) {
    return true;
  }
  f32 planeAngle = mm::acos(distance / range);
  mm::Vec3 axis = normal;
  f32 directionAngle = mm::acos(-(axis.y * direction.y) - axis.x * direction.x - axis.z * direction.z);
  return planeAngle + angle >= directionAngle - 0.052;
}

void DrShdLgtClustered::addViewInfo(int cate) {
  unknown002 &view = unknown20[cate];
  // The game reads the cluster setting before the two float stores (0x7100891920-0x7100891940: the setting address is computed first); with the call
  // after them clang merges the stores into one 64-bit store.
  const unknown001 *setting = getClusterSetting(cate);
  view.unknown160 = 1.36f;
  view.unknown15c = 5.0f;
  view.unknown168[0] = 0.0f;
  for (int i = 0; i <= setting->unknown08; i++) {
    f32 depth;
    if (i == 0) {
      depth = -5.0f;
    } else {
      depth = view.unknown168[i - 1] * view.unknown160;
    }
    view.unknown168[i] = depth;
  }
}

void DrShdLgtClustered::convertToViewProj(mm::Vec3 &result, const mm::Vec2 &position) {
  DrMan *man = m_drMan;
  const mm::Mat44 &matrix = man->unknowna0[unknown08]->m_drCalcViewWork->unknown1c0;
  f32 vec[4] = {position.x, position.y, 1.0f, 1.0f};
  f32 out[4];
  for (int i = 0; i < 4; i++) {
    out[i] = vec[0] * matrix.rows[0][i] + vec[1] * matrix.rows[1][i] + vec[2] * matrix.rows[2][i] + vec[3] * matrix.rows[3][i];
  }
  result.x = out[0] / out[3];
  result.y = out[1] / out[3];
  result.z = out[2] / out[3];
}
void DrShdLgtClustered::ssboBiteSwap() {
  unknown002 &view = unknown20[unknown08];
  for (int i = 0; i < view.unknown150; i++) {
    view.unknown00.getBuff();
  }
  for (int i = 0; i < view.unknown154; i++) {
    view.unknown38.getBuff();
  }
}

void DrShdLgtClustered::update() {}

void DrShdLgtClustered::delViewInfo(int cate) {}

void DrShdLgtClustered::setPntLightUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown00.setUniformBlock(index); }

void DrShdLgtClustered::setSptLightUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown38.setUniformBlock(index); }

void DrShdLgtClustered::setPointerListUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown70.setUniformBlock(index); }

void DrShdLgtClustered::setLightListUniformBlock(u32 cate, u32 index) {}

void DrShdLgtClustered::setParamUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown118.setUniformBlock(index); }

void DrShdLgtClustered::setPntLightStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown00.setStorageBuffer(index); }

void DrShdLgtClustered::setSptLightStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown38.setStorageBuffer(index); }

void DrShdLgtClustered::setPointerListStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown70.setStorageBuffer(index); }

void DrShdLgtClustered::setLightListStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknowna8.setStorageBuffer(index); }

void DrShdLgtClustered::setParamStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown118.setStorageBuffer(index); }

grlib::CGLibTexture *DrShdLgtClustered::getLightListTexture(u32 cate) const { return nullptr; }

void DrShdLgtClustered::beginLightList() { unknown20[unknown08].m_lightListData = static_cast<u8 *>(unknown20[unknown08].unknowna8.getBuff()); }

void DrShdLgtClustered::setLightListData(u32 index, int data) { unknown20[unknown08].m_lightListData[index] = data; }

u8 DrShdLgtClustered::getLightListData(u32 index) { return unknown20[unknown08].m_lightListData[index]; }

void DrShdLgtClustered::endLightList() { unknown20[unknown08].unknowna8.updateData(); }

void DrShdLgtClustered::debugRender() {}

void DrShdLgtClustered::calcBoundingOnGrid(int &xMin, int &xMax, int &yMin, int &yMax, int &zMin, int &zMax, const mm::Vec3 &position, float range) {
  const DrCalcViewWork *viewWork = m_drMan->unknowna0[unknown08]->m_drCalcViewWork;
  const unknown001 *setting = getClusterSetting(unknown08);
  const unknown002 &view = unknown20[unknown08];
  f32 nearDepth = -position.z - range;
  f32 farDepth = range - position.z;
  f32 firstLog = logf(view.unknown15c);
  f32 ratioLogInv = 1.0f / logf(view.unknown160);
  zMin = mm::clamp(static_cast<int>(floor(ratioLogInv * (logf(nearDepth) - firstLog) + 1.0)), 0, setting->unknown08 - 1);
  zMax = mm::clamp(static_cast<int>(ceil(ratioLogInv * (logf(farDepth) - firstLog) + 1.0)), 0, setting->unknown08 - 1);
  f32 nearClip = -viewWork->unknown4c8;
  const mm::Mat44 &proj = viewWork->unknown180;
  f32 minX = 2.0f;
  f32 maxX = -2.0f;
  f32 maxY = -2.0f;
  f32 minY = 2.0f;
  static const f32 signs[2] = {1.0f, -1.0f};
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      for (int k = 0; k < 2; k++) {
        const mm::Vec3 p(position.x + signs[i] * range, position.y + signs[j] * range, mm::min(position.z + signs[k] * range, nearClip));
        f32 w = p.x * proj.rows[0][3] + p.y * proj.rows[1][3] + p.z * proj.rows[2][3] + proj.rows[3][3];
        f32 projectedX = p.x * proj.rows[0][0] + p.y * proj.rows[1][0] + p.z * proj.rows[2][0] + proj.rows[3][0];
        f32 projectedY = p.x * proj.rows[0][1] + p.y * proj.rows[1][1] + p.z * proj.rows[2][1] + proj.rows[3][1];
        if (!(fabsf(w) <= 0.000001f)) {
          f32 inverse = 1.0f / w;
          projectedX *= inverse;
          projectedY *= inverse;
        }
        minX = minX < projectedX ? minX : projectedX;
        maxX = maxX > projectedX ? maxX : projectedX;
        minY = minY < projectedY ? minY : projectedY;
        maxY = maxY > projectedY ? maxY : projectedY;
      }
    }
  }
  f32 stepX = 1.0f / setting->unknown00;
  f32 stepY = 1.0f / setting->unknown04;
  mm::Vec2 lower(minX * 0.5f + 0.5f, minY * 0.5f + 0.5f);
  mm::Vec2 upper(maxX * 0.5f + 0.5f, maxY * 0.5f + 0.5f);
  f32 left = floorf(lower.x / stepX);
  f32 right = ceilf(upper.x / stepX);
  f32 bottom = floorf(lower.y / stepY);
  f32 top = ceilf(upper.y / stepY);
  xMin = mm::clamp(static_cast<int>(left), 0, setting->unknown00 - 1);
  xMax = mm::clamp(static_cast<int>(right), 0, setting->unknown00 - 1);
  yMin = mm::clamp(static_cast<int>(bottom), 0, setting->unknown04 - 1);
  yMax = mm::clamp(static_cast<int>(top), 0, setting->unknown04 - 1);
}

} // namespace ml
