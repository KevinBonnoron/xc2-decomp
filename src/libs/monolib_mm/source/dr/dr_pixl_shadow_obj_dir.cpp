#include "dr/dr_pixl_shadow_obj_dir.h"

#include "dr/dr_calc_clip_work_view_poli.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "grlib/cglib_dbl_uniform_block.h"

namespace ml {

// Decision 2026-11-14 #4: unknown338/unknown33c are two floats set in the init list; the game stores 5.0f and 30.0f with one merged
// 64-bit store (`str x9, [x20, #0x338]` at 0x7100863534), 38 instructions.
DrPixlShadowObjDir::DrPixlShadowObjDir(DrMan *man) : DrPixlShadowObj(man, 0, 0), unknown2b0(1.0f), unknown300(0.0f, 0.0f, 0.0f), unknown338(5.0f), unknown33c(30.0f), unknown340(1.0f) {}

DrPixlShadowObjDir::~DrPixlShadowObjDir() {
  m_cGLibDblUniformBlock.release();
  delete m_drPixlShadowObj;
}

bool DrPixlShadowObjDir::dispChk() { return (unknown50 & FLAG_UNKNOWN_1) != 0; }

int DrPixlShadowObjDir::clipTypeChk(const mm::Vec3 &position, f32 value) {
  if ((unknown50 & FLAG_UNKNOWN_3) == 0 || value >= unknown338) {
    return 0;
  }
  return m_drCalcClipWorkPlane.clipTypeTest(position, value);
}

bool DrPixlShadowObjDir::clipChk(const mm::Vec3 &position, f32 value, bool flag) {
  if ((unknown50 & FLAG_UNKNOWN_3) == 0 || value >= unknown338) {
    return false;
  }
  bool isClip = m_drCalcClipWorkPlane.clipTest(position, value);
  if (!flag && isClip) {
    return m_drMan->m_drCalcMan->m_drCalcViewWork->m_drCalcClipWorkViewPoli.clipLineTest(position, unknown300, value);
  }
  return isClip;
}

// 0x7100862590: `!(value >= unknown338)` gives the game's b.ls; `value < unknown338` gives b.le (measured, 39 instructions both ways).
bool DrPixlShadowObjDir::clipAddTypeChk(const mm::Vec3 &position, f32 value) {
  if ((unknown50 & FLAG_UNKNOWN_3) != 0 && !(value >= unknown338) && m_drCalcClipWorkPlane.clipTypeTest(position, value) != 0) {
    f32 distance = (position.x * unknown270[0] + position.y * unknown270[1] + position.z * unknown270[2]) + unknown280;
    if (distance < -value) {
      return true;
    }
  }
  return false;
}

bool DrPixlShadowObjDir::setAddObjPos(const mm::Vec3 &position, f32 value) {
  if (value >= unknown338) {
    return false;
  }
  if (m_drCalcClipWorkPlane.clipTypeTest(position, value) == 0) {
    return false;
  }
  f32 distance = (position.x * unknown290[0] + position.y * unknown290[1] + position.z * unknown290[2]) + unknown2a0;
  f32 high = distance + value;
  f32 lowest = distance - value;
  f32 low = !(lowest < 0.1f) ? lowest : 0.1f;
  if (unknown330 > low) {
    if (unknown344 != 0) {
      unknown344 <<= static_cast<s32>(unknown330) - static_cast<s32>(low);
    }
    unknown330 = low;
  }
  if (unknown334 < high) {
    unknown334 = high;
  }
  f32 base = static_cast<f32>(static_cast<s32>(unknown330));
  s32 first = static_cast<s32>(low - base);
  s32 last = static_cast<s32>(high - base);
  if (last > 31) {
    last = 31;
  }
  for (s32 i = first; i <= last; i++) {
    unknown344 |= 1 << i;
  }
  f32 maxX = position.x + value;
  if (unknown310.x < maxX) {
    unknown310.x = maxX;
  }
  f32 minX = position.x - value;
  if (unknown320.x > minX) {
    unknown320.x = minX;
  }
  f32 maxY = position.y + value;
  if (unknown310.y < maxY) {
    unknown310.y = maxY;
  }
  f32 minY = position.y - value;
  if (unknown320.y > minY) {
    unknown320.y = minY;
  }
  f32 maxZ = position.z + value;
  if (unknown310.z < maxZ) {
    unknown310.z = maxZ;
  }
  f32 minZ = position.z - value;
  if (unknown320.z > minZ) {
    unknown320.z = minZ;
  }
  unknown50 |= FLAG_UNKNOWN_3;
  return true;
}

} // namespace ml
