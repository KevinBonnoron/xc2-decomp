#include "dr/dr_calc_cp_plane_obj.h"

#include <math.h>

#include "dr/dr_man.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

DrCalcCpPlaneObj::DrCalcCpPlaneObj(const void *data) : DrCalcClipMan::unknown009<DrCalcCpPlaneObj>(), unknown30(nullptr), unknown38(0), unknown40(0) {
  const unknown005 *header = static_cast<const unknown005 *>(data);
  unknown3c = header->unknown08;
  unknown10 = reinterpret_cast<const unknown006 *>(static_cast<const u8 *>(data) + header->unknown00);
  unknown18 = reinterpret_cast<const unknown007 *>(static_cast<const u8 *>(data) + header->unknown04);
  unknown30 = static_cast<unknown008 *>(mtl::MemManager::allocate(DrMan::get()->unknown14, unknown3c * sizeof(unknown008), 0x10, false, "no name", 0));
}

DrCalcCpPlaneObj::~DrCalcCpPlaneObj() {
  if (unknown30 != nullptr) {
    mtl::MemManager::deallocate(unknown30, 0, false);
    unknown30 = nullptr;
  }
}

void DrCalcCpPlaneObj::release() {
  int index = DrMan::s_nDblStockIdx;
  unknown3c = 0;
  unknown40 |= 1 << index;
}

bool DrCalcCpPlaneObj::testClip(const mm::Vec3 &position, f32 radius) {
  if (unknown38 != 0) {
    mm::Vec3 delta = position - unknown20;
    f32 viewDistance = sqrtf(delta.unknown005(delta));
    for (s32 i = 0; i < unknown38; i++) {
      const unknown008 *work = unknown30 + i;
      const unknown006 *plane = unknown10 + work->unknown14;
      f32 side = position.x * plane->unknown10[0] + position.y * plane->unknown10[1] + position.z * plane->unknown10[2] + plane->unknown1c;
      if (!(side < 0.0f)) {
        if (work->unknown16 == 1) {
          continue;
        }
      } else if (work->unknown16 == 0) {
        continue;
      }
      f32 denominator = delta.x * plane->unknown10[0] + delta.y * plane->unknown10[1] + delta.z * plane->unknown10[2];
      if (fabsf(denominator) < 1e-6f) {
        continue;
      }
      f32 ratio = work->unknown10 / denominator;
      if (ratio < 0.0f || ratio > 1.0f) {
        continue;
      }
      mm::Vec3 hit = delta * ratio + work->unknown00;
      f32 extent1 = plane->unknown2c;
      f32 u = hit.x * plane->unknown20[0] + hit.y * plane->unknown20[1] + hit.z * plane->unknown20[2];
      if (!(extent1 >= u && u >= -extent1)) {
        continue;
      }
      f32 extent2 = plane->unknown3c;
      f32 v = hit.x * plane->unknown30[0] + hit.y * plane->unknown30[1] + hit.z * plane->unknown30[2];
      if (!(extent2 >= v && v >= -extent2 && !(fabsf(side) <= radius))) {
        continue;
      }
      mm::Vec3 offset = mm::Vec3(hit.x + plane->unknown00[0], hit.y + plane->unknown00[1], hit.z + plane->unknown00[2]) - unknown20;
      f32 distance = sqrtf(offset.unknown005(offset));
      f32 scale = 1.0f;
      if (distance >= 200.0f) {
        scale = (distance - 200.0f) * 0.01f + 1.0f;
      }
      if (scale > 1.2f) {
        scale = 1.2f;
      }
      f32 margin = (distance / viewDistance) * scale;
      if (margin > 1.0f) {
        margin = 1.0f;
      }
      if (margin <= 0.001f) {
        margin = 0.001f;
      }
      margin = margin * radius;
      if (!(margin > extent1) && !(margin > extent2)) {
        f32 inner1 = extent1 - margin;
        f32 inner2 = extent2 - margin;
        if (inner1 >= u && u >= -inner1 && inner2 >= v && v >= -inner2) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace ml
