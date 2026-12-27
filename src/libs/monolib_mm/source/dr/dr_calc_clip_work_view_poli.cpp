#include "dr/dr_calc_clip_work_view_poli.h"

#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_mat44_dbl.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3_dbl.h"
#include "mm_mtl/fixed_array.h"

namespace ml {

DrCalcClipWorkViewPoli::DrCalcClipWorkViewPoli() { unknown08 = 3; }

DrCalcClipWorkViewPoli::~DrCalcClipWorkViewPoli() {}

void DrCalcClipWorkViewPoli::setMatrix(const mm::Mat44 &matrix, f32 fov, f32 aspect, const mm::Vec3 &position) {
  DrMan *man = DrMan::getIns();
  if (!man->unknown120[man->unknown1c98]->unknown1026) {
    mm::Mat44 projection;
    projection.unknown022(fov, aspect, 0.1f, 1000.0f);
    mm::Mat44 viewProjection = matrix * projection;
    mm::Mat44d inverse;
    // Not a Mat44d member: the loop would be unrolled before inlining (712 instructions against 753).
    const f32 *source = &viewProjection.rows[0][0];
    for (int i = 0; i < 16; i++) {
      inverse.values[i] = source[i];
    }
    inverse.unknown012();
    static const mm::Vec3d corners[4] = {mm::Vec3d(-1.0, -1.0, 1.0), mm::Vec3d(1.0, -1.0, 1.0), mm::Vec3d(1.0, 1.0, 1.0), mm::Vec3d(-1.0, 1.0, 1.0)};
    for (int i = 0; i < 4; i++) {
      mm::Vec3d point;
      inverse.unknown017(point, corners[i]);
      unknown20[i] = mm::Vec3(point.x, point.y, point.z);
    }
    unknown10 = position;
    mm::Vec3 centers[4];
    for (int i = 0; i < 4; i++) {
      int next = (i + 1) % 4;
      mm::Vec3 edge = unknown20[i] - unknown10;
      mm::Vec3 nextEdge = unknown20[next] - unknown10;
      f32 x = unknown10.x + unknown20[i].x + unknown20[next].x;
      f32 y = unknown10.y + unknown20[i].y + unknown20[next].y;
      f32 z = unknown10.z + unknown20[i].z + unknown20[next].z;
      centers[i].x = x * (1.0f / 3.0f);
      centers[i].y = y * (1.0f / 3.0f);
      centers[i].z = z * (1.0f / 3.0f);
      unknown60[i].unknown004(edge, nextEdge);
      unknown60[i].unknown001();
      unknownA0[i] = edge;
    }
    for (int i = 0; i < 4; i++) {
      createLineNormal(unknownE0[i], unknown10, unknownA0[i], centers[i]);
      createLineNormal(unknown120[i], unknown10, unknownA0[(i + 1) % 4], centers[i]);
    }
    for (int i = 0; i < 4; i++) {
      unknown160[i] = unknown10.unknown005(unknown60[i]);
    }
  }
}

void DrCalcClipWorkViewPoli::createLineNormal(mm::Vec3 &normal, const mm::Vec3 &linePoint, const mm::Vec3 &lineDirection, const mm::Vec3 &point) const {
  f32 lengthSquared = lineDirection.unknown005(lineDirection);
  mm::Vec3 delta = point - linePoint;
  f32 t = lineDirection.unknown005(delta) / lengthSquared;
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
    f32 denominator = unknown60[i].unknown005(direction);
    if (denominator == 0.0f) {
      continue;
    }
    f32 t = (distance - unknown60[i].unknown005(start)) / denominator;
    f32 offsetX = direction.x * t;
    f32 hitX = start.x + offsetX;
    f32 hitY = start.y + direction.y * t;
    f32 hitZ = start.z + direction.z * t;
    mm::Vec3 point(hitX - unknown10.x, hitY - unknown10.y, hitZ - unknown10.z);
    if (unknownE0[i].unknown005(point) <= -0.00001f) {
      continue;
    }
    if (unknown120[i].unknown005(point) <= -0.00001f) {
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
    if (difference.unknown005(difference) <= radius * radius) {
      return true;
    }
  }
  return false;
}

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: point + offset into result. Its user is DrCalcClipWorkViewPoli::checkLineNeraPointGet (0x71008a99d4, 247 instructions). Forms tried without it (214 to 306 instructions):
// `result = point + offset`, a copy of the point followed by `+=`, a Vec3 built from the six components, a helper of point, direction and parameter which uses `operator+`.
inline void setSum(mm::Vec3 &result, const mm::Vec3 &point, const mm::Vec3 &offset) {
  result.x = point.x + offset.x;
  result.y = point.y + offset.y;
  result.z = point.z + offset.z;
}

} // namespace

void DrCalcClipWorkViewPoli::checkLineNeraPointGet(mm::Vec3 &closest1, mm::Vec3 &closest2, const mm::Vec3 &line1Point, const mm::Vec3 &line1Direction, const mm::Vec3 &line2Point,
                                                   const mm::Vec3 &line2Direction) {
  f32 length1 = line1Direction.unknown005(line1Direction);
  f32 length2 = line2Direction.unknown005(line2Direction);
  mm::Vec3 delta = line2Point - line1Point;
  mm::Vec3 back(-line2Direction.x, -line2Direction.y, -line2Direction.z);
  f32 cross = line1Direction.unknown005(back);
  f32 det = length1 * length2 - cross * cross;
  f32 along = line1Direction.unknown005(delta);
  f32 t2 = (length1 * delta.unknown005(back) - cross * along) / det;
  f32 t1 = (along - cross * t2) / length1;
  bool isOutside2 = t2 < 0.0f || 1.0f < t2;
  bool isOutside1 = t1 < 0.0f || 1.0f < t1;
  if (isOutside1) {
    t1 = mm::unknown033(t1);
    setSum(closest1, line1Point, line1Direction * t1);
    t2 = (closest1 - line2Point).unknown005(line2Direction) / length2;
    if (isOutside2) {
      if (t2 < 0.0f || 1.0f < t2) {
        t2 = mm::unknown033(t2);
        setSum(closest2, line2Point, line2Direction * t2);
        t1 = mm::unknown033((closest2 - line1Point).unknown005(line1Direction) / length1);
        setSum(closest1, line1Point, line1Direction * t1);
        t2 = mm::unknown033((closest1 - line2Point).unknown005(line2Direction) / length2);
        setSum(closest2, line2Point, line2Direction * t2);
      } else {
        setSum(closest2, line2Point, line2Direction * t2);
      }
    } else {
      t2 = mm::unknown033(t2);
      setSum(closest2, line2Point, line2Direction * t2);
    }
  }
  // A separate test, not an else: the game's operand order in the first point of both cases needs this join (0x71008a9c48, 0x71008a9d18). The same form is in IDColiUtilMath::getNearLineToLine.
  if (!isOutside1) {
    if (isOutside2) {
      t2 = mm::unknown033(t2);
      setSum(closest2, line2Point, line2Direction * t2);
      t1 = mm::unknown033((closest2 - line1Point).unknown005(line1Direction) / length1);
      setSum(closest1, line1Point, line1Direction * t1);
    } else {
      setSum(closest1, line1Point, line1Direction * t1);
      setSum(closest2, line2Point, line2Direction * t2);
    }
  }
}

} // namespace ml
