#include "dr/dr_res_clip.h"

#include <math.h>

#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_view_work.h"
#include "mm_math/mm_vec3.h"

namespace ml {

DrResClip::DrResClip() : unknown08(0x60), unknown0c(0), unknown10(0) {}

DrResClip::~DrResClip() { releaseQuery(); }

bool DrResClip::clipChk(DrCalcViewWork *viewWork, const mm::Vec3 &position, const mm::Vec3 &extent, f32, bool isOcc) {
  u32 flags = unknown08;
  unknown08 &= ~0x81u;
  mm::Vec3 diff = viewWork->unknown400 - position;
  f32 margin = viewWork->unknown4c8 + 0.2f;
  if (extent.x + margin >= fabsf(diff.x) && extent.y + margin >= fabsf(diff.y) && extent.z + margin >= fabsf(diff.z)) {
    unknown10 = 800000;
    unknown08 = (flags & 0xfffffe00) | 0x11e;
    unknown0c = 4;
    return false;
  }
  if (!viewWork->m_drCalcClipWorkViewPlane.clipTest(&position.x, &extent.x)) {
    unknown10 = 0;
    unknown08 = (unknown08 & 0xfffffe01) | 0x8e;
    return true;
  }
  flags = unknown08;
  unknown08 |= 1;
  if (isOcc) {
    if ((flags & 0x100) != 0) {
      unknown10 = 800000;
    }
    unknown08 = (unknown08 & 0xffffff81) | 0x1e;
    unknown0c = 3;
    return false;
  }
  if ((flags & 0xe) != 0) {
    if ((flags & 0x100) != 0) {
      unknown10 = 800000;
    }
    if ((flags & 2) != 0) {
      unknown08 &= ~2u;
    } else if ((flags & 4) != 0) {
      unknown08 &= ~4u;
    } else if ((flags & 8) != 0) {
      unknown08 &= ~0x108u;
    }
    return false;
  }
  if ((flags & 0x60) != 0) {
    unknown08 &= (flags & 0x20) != 0 ? ~0x20u : ~0x40u;
    unknown08 &= ~0x110u;
    unknown10 = 0;
    return false;
  }
  unknown10 = getOccPixel();
  if (unknown10 == 0) {
    if ((unknown08 & 0x10) != 0) {
      if (unknown0c-- >= 0) {
        return false;
      }
      unknown08 &= ~0x10u;
      unknown0c = 0;
    }
    return true;
  }
  unknown08 |= 0x10;
  unknown0c = 5;
  return false;
}

bool DrResClip::clipChkOccOff(DrCalcViewWork *viewWork, const mm::Vec3 &position, f32 radius) {
  u32 flags = unknown08;
  unknown08 = flags & 0xffffff1e;
  unknown10 = 0;
  const mm::Vec3 &viewPos = viewWork->unknown400;
  f32 dx = viewPos.x - position.x;
  f32 dy = viewPos.y - position.y;
  f32 dz = viewPos.z - position.z;
  if (dx * dx + dy * dy + dz * dz <= radius * radius) {
    unknown08 = (flags & 0xffffff00) | 0xe;
    return false;
  }
  if (!viewWork->m_drCalcClipWorkViewPlane.clipTest(position, radius)) {
    unknown08 = 0;
    return true;
  }
  return false;
}

} // namespace ml

// The game builds DrResQueryAcc in the same unit as DrResClip: its constructor (0x71008693b8), releaseQuery (0x71008693d4) and getOccPixel (0x7100869608) sit
// between the functions of DrResClip (0x71008693a8 to 0x71008696e4; the game interleaves them, this file puts the included functions last). The destructor of
// DrResClip (0x71008693c0) holds the body of releaseQuery inline, 5 instructions: without this include it is a single branch to releaseQuery, 1 instruction, since
// clang only inlines a function whose definition it has seen in the unit. The constructor of DrResClip (0x71008693a8) fails the same way: 11 instructions, with a
// call to the base constructor, against the game's 4.
#include "dr_res_query_acc.cpp"
