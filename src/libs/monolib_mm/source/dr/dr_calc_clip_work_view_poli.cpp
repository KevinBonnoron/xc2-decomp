#include "dr/dr_calc_clip_work_view_poli.h"

namespace ml {

DrCalcClipWorkViewPoli::DrCalcClipWorkViewPoli() { unknown08 = 3; }

DrCalcClipWorkViewPoli::~DrCalcClipWorkViewPoli() {}

void DrCalcClipWorkViewPoli::createLineNormal(mm::Vec3 &normal, const mm::Vec3 &linePoint, const mm::Vec3 &lineDirection, const mm::Vec3 &point) const {
  f32 lengthSquared = lineDirection.x * lineDirection.x + lineDirection.y * lineDirection.y + lineDirection.z * lineDirection.z;
  mm::Vec3 delta = point - linePoint;
  f32 t = (lineDirection.x * delta.x + lineDirection.y * delta.y + lineDirection.z * delta.z) / lengthSquared;
  mm::Vec3 nearest = linePoint + lineDirection * t;
  normal.x = point.x - nearest.x;
  normal.y = point.y - nearest.y;
  normal.z = point.z - nearest.z;
  normal.unknown001();
}

// 0x71008a9db0. Intersects the line start + direction * t with the four side planes and tests the hit against the two edge normals of the plane; when no
// plane is hit, the line (scaled by 2000) is compared with the four corner directions through checkLineNeraPointGet.
// `offsetX` is the debug-value case of decision 57: with and without it the IR after the first Early CSE and every machine pass up to the
// "A57 FP Anti-dependency breaker" are identical (-mllvm -print-after-all on this function, DBG_VALUE and debug locations ignored, 149 passes); the
// breaker only differs because the named product leaves a DBG_VALUE between its fmul and its uses, and it gives the game's s17/s18 choice (175
// instructions; without it 21 rows). Naming the three products (4 rows), the hit, or the Vec3 forms (operator chain, offset, hit; 4 to 24 rows) do not.
bool DrCalcClipWorkViewPoli::clipLineTest(const mm::Vec3 &start, const mm::Vec3 &direction, f32 radius) const {
  for (int i = 0; i < 4; i++) {
    f32 distance = unknown160[i];
    f32 denominator = unknown60[i].x * direction.x + unknown60[i].y * direction.y + unknown60[i].z * direction.z;
    if (denominator == 0.0f) {
      continue;
    }
    f32 t = (distance - (unknown60[i].x * start.x + unknown60[i].y * start.y + unknown60[i].z * start.z)) / denominator;
    f32 offsetX = direction.x * t;
    f32 hitX = start.x + offsetX;
    f32 hitY = start.y + direction.y * t;
    f32 hitZ = start.z + direction.z * t;
    mm::Vec3 point(hitX - unknown10.x, hitY - unknown10.y, hitZ - unknown10.z);
    if (unknownE0[i].x * point.x + unknownE0[i].y * point.y + unknownE0[i].z * point.z <= -0.00001f) {
      continue;
    }
    if (unknown120[i].x * point.x + unknown120[i].y * point.y + unknown120[i].z * point.z <= -0.00001f) {
      continue;
    }
    return true;
  }
  mm::Vec3 scaled(direction.x * 2000.0f, direction.y * 2000.0f, direction.z * 2000.0f);
  for (int i = 0; i < 4; i++) {
    mm::Vec3 closest1;
    mm::Vec3 closest2;
    checkLineNeraPointGet(closest1, closest2, unknown10, unknownA0[i], start, scaled);
    mm::Vec3 difference = closest1 - closest2;
    if (difference.x * difference.x + difference.y * difference.y + difference.z * difference.z <= radius * radius) {
      return true;
    }
  }
  return false;
}

} // namespace ml
