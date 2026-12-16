#include "mm_math/mm_cylinder.h"

#include <math.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_obb.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_sphere.h"
#include "mm_math/mm_vec3.h"

namespace mm {

void Cylinder::getOBB(Obb &obb) const {
  Mat44 matrix;
  unknown001(matrix);
  Vec3 size;
  size.x = scale.x;
  size.y = scale.y;
  size.z = size.x;
  obb.setMat(matrix, size);
}

void Cylinder::getAABB(Aabb &aabb) const {
  Obb obb;
  getOBB(obb);
  obb.getAABB(aabb);
}

bool Cylinder::isCollide(const PrimBase &prim) const {
  switch (prim.type) {
  case PRIM_CYLINDER:
    return isCollideCylinder(prim);
  case PRIM_CUBE:
    return isCollideCube(prim);
  case PRIM_SPHERE:
    return isCollideSphere(prim);
  }
  return false;
}

f32 Cylinder::getBaseRadius() { return 1.0f; }

namespace {

// Inferred role: distance along the direction of line from its start to the start of other; original name unknown.
// Internal linkage with reference parameters: the promotion of the arguments to scalars (before the function is inlined) makes the caller load
// the components of line.direction again at the call; the loads are then not merged with the loads of the entry (Reassociate puts the difference
// of the starts left of the direction in the products). A member of Vec3 or a function of external linkage merges them and swaps the operands.
// Forms tried for the same function: Vec3::unknown005 on a temporary difference (3 operand swaps), a helper returning the foot point, a helper
// taking the three vectors apart (different load order, register differences).
f32 unknown101(const Line2 &line, const Line2 &other) { return (other.start - line.start).unknown005(line.direction); }

// Inferred role: true when the point is within radius of the line and its foot lies between the end points; original name unknown.
// Evidence: inlined in mm::Cylinder::chkCircleLine (1.0.0: 0x71009b29e4). Internal linkage, like unknown101.
bool unknown102(const Line2 &line, const Vec3 &point, f32 radius) {
  Vec3 toPoint = point - line.start;
  Vec3 cross;
  cross.unknown004(line.direction, toPoint);
  if (sqrtf(cross.unknown005(cross)) <= radius) {
    f32 along = toPoint.unknown005(line.direction);
    Vec3 foot = line.direction * along + line.start;
    if ((line.start - foot).unknown005(line.end - foot) < 0.0f) {
      return true;
    }
  }
  return false;
}

// Inferred statics of the unit; original names unknown. The unit's initializer (1.0.0: 0x71009b5af4, 24 instructions) copies Vec3::zero to 0x7101bdad80 and
// Vec3::unitY to 0x7101bdad90 (through the GOT slots of the two globals) and builds (0, -1, 0) at 0x7101bdada0. isCollideSphere reads the last two
// (0x71009b4c9c, 0x71009b4cb8); the first one has no user in a matched function yet but its initializer is part of the unit's.
Vec3 unknown103 = Vec3::zero;
Vec3 unknown104 = Vec3::unitY;
Vec3 unknown105(0.0f, -1.0f, 0.0f);

} // namespace

u32 Line2::getNearest(const Line2 &line, const Line2 &other, f32 &length, Vec3 *position, Vec3 *otherPosition) {
  f32 dot = line.direction.unknown005(other.direction);
  if (fabsf(dot * dot - 1.0f) < 0.000001f) {
    f32 along = unknown101(line, other);
    Vec3 nearest = line.start + line.direction * along;
    if (position != nullptr) {
      position->x = nearest.x;
      position->y = nearest.y;
      position->z = nearest.z;
    }
    if (otherPosition != nullptr) {
      otherPosition->x = other.start.x;
      otherPosition->y = other.start.y;
      otherPosition->z = other.start.z;
    }
    Vec3 difference = other.start - nearest;
    length = sqrtf(difference.unknown005(difference));
    return 2;
  }
  f32 scale = 1.0f / (1.0f - dot * dot);
  f32 along = line.direction.unknown005(other.end - line.end);
  f32 otherAlong = other.direction.unknown005(line.end - other.end);
  f32 first = scale * (along + dot * otherAlong);
  f32 second = scale * (otherAlong + dot * along);
  Vec3 nearest = line.end + line.direction * first;
  Vec3 otherNearest = other.end + other.direction * second;
  Vec3 difference = nearest - otherNearest;
  length = sqrtf(difference.unknown005(difference));
  if (position != nullptr) {
    position->x = nearest.x;
    position->y = nearest.y;
    position->z = nearest.z;
  }
  if (otherPosition != nullptr) {
    otherPosition->x = otherNearest.x;
    otherPosition->y = otherNearest.y;
    otherPosition->z = otherNearest.z;
  }
  if ((nearest - line.start).unknown005(nearest - line.end) > 0.0f || (otherNearest - other.start).unknown005(otherNearest - other.end) > 0.0f) {
    return 1;
  }
  return 0;
}

// The 32 points of the circle are (sin, +-1, cos) of the multiples of 2 * pi / 32, tested after the transform by the matrix of the cylinder.
// The loop condition keeps the hit flag as its second operand: the IR then has the shared exit block (phi of the result) before the loop and the
// latch compares `icmp ugt i, 31` towards it, which gives the game's `cmp #31; b.ls`. With `return true` in the body the exit block follows the
// latch (IR-next), ISel inverts the branch and canonicalises it to `cmp #32; b.lo`; ~35 spellings of a `return` loop gave that.
bool Cylinder::chkCircleLine(const Line2 &line, f32 radius, const Cylinder &cylinder, bool top) {
  Mat44 matrix;
  cylinder.getMat(matrix);
  f32 height = top ? 1.0f : -1.0f;
  bool hit = false;
  for (u32 i = 0; i < 32 && !hit; i++) {
    f32 angle = i * 0.19634955f;
    f32 x = sinf(angle);
    f32 z = cosf(angle);
    if (unknown102(line, matrix.unknown023(Vec3(x, height, z)), radius)) {
      hit = true;
    }
  }
  return hit;
}

// 1.0.0: 0x71009b4aec, 824 instructions. The two cap tests are written out (ruling 8): one helper taking (position, other, inverse, prim) is optimised
// before it is inlined and gives 637 instructions. The plane of a cap (Plane::setPerpendicular) and the inverse (Mat44::getInverse) are helpers that the
// game optimises as functions of their own: written inline the operand order of four sums of squares and of one product of the inverse differ.
bool Cylinder::isCollideSphere(const PrimBase &prim) const {
  // Written out: MM_ASSERT (do-while) takes two of the front end's jump-destination indices, which makes the destination of the third ring loop 13; the
  // game's is 11 (`mov w21, #0xb` at 0x71009b56a0; 11 is not a logical immediate and is hoisted into the loop preheader, 12 and 13 differ).
  if (!(prim.getType() == PRIM_SPHERE)) {
    MMStdBase::mmAssert("prim.getType() == PRIM_SPHERE", __FILE__, __LINE__);
  }
  Mat44 matrix;
  getMat(matrix);
  Mat44 inverse = matrix.getInverse();
  Vec3 top = matrix.unknown023(unknown104);
  Vec3 bottom = matrix.unknown023(unknown105);
  Vec3 axis = top - bottom;
  axis.unknown001();
  const Vec3 &center = prim.getPos();
  Vec3 toCenter = center - top;
  Vec3 cross;
  cross.unknown004(axis, toCenter);
  f32 distance = sqrtf(cross.unknown005(cross));
  f32 along = axis.unknown005(toCenter);
  Vec3 foot = top + axis * along;
  if ((top - foot).unknown005(bottom - foot) < 0.0f) {
    return distance <= prim.scale.x + scale.x;
  }
  // The rest is the else of this early return and ends before the final `return false;`: the game's tail (0x71009b5790: `cmp w21, #0xb; csel w8, wzr, w21, eq;
  // cmp w8, #0; cset w0, ne`) is the cleanup-destination dispatch of a scope that contains the `return true` of both cap tests (they join the block at
  // 0x71009b565c with the ring tests) and ends after the third ring loop (index 11 of the front end's jump destinations: the destination of that loop).
  // The same statements in a bare block, or in `if (distance <= ..) { }` with the `return false` after it, give 12 to 52 differing lines.
  if (distance > prim.scale.x + scale.x) {
    return false;
  } else {
    const Sphere &sphere = static_cast<const Sphere &>(prim);
    Plane topPlane;
    topPlane.setPerpendicular(top, bottom);
    // Each cap test calls getPos() twice (0x71009b5134 and 0x71009b51d0; 0x71009b537c and 0x71009b5418).
    const Vec3 &topPosition = prim.getPos();
    f32 normalLength = topPlane.normal.unknown005(topPlane.normal);
    if (!(fabsf(normalLength) < 0.000001f)) {
      f32 step = -(topPlane.normal.unknown005(topPosition) + topPlane.distance) / normalLength;
      Vec3 projected = topPosition + topPlane.normal * step;
      const Vec3 &topPosition2 = prim.getPos();
      Vec3 delta = projected - topPosition2;
      if (delta.unknown005(delta) < prim.scale.x * prim.scale.x) {
        Vec3 local = inverse.unknown023(projected);
        if (local.x * local.x + local.z * local.z <= 1.0f) {
          return true;
        }
      }
    }
    Plane bottomPlane;
    bottomPlane.setPerpendicular(bottom, top);
    const Vec3 &bottomPosition = prim.getPos();
    f32 normalLength2 = bottomPlane.normal.unknown005(bottomPlane.normal);
    if (!(fabsf(normalLength2) < 0.000001f)) {
      f32 step = -(bottomPlane.normal.unknown005(bottomPosition) + bottomPlane.distance) / normalLength2;
      Vec3 projected = bottomPosition + bottomPlane.normal * step;
      const Vec3 &bottomPosition2 = prim.getPos();
      Vec3 delta = projected - bottomPosition2;
      if (delta.unknown005(delta) < prim.scale.x * prim.scale.x) {
        Vec3 local = inverse.unknown023(projected);
        if (local.x * local.x + local.z * local.z <= 1.0f) {
          return true;
        }
      }
    }
    // A plain array: mtl::FixedArray<Vec3, 32> keeps the vertices in registers across sqrtf (816 instructions); the game loads the six components of each
    // segment again after the call (0x71009b5628..0x71009b5650).
    Vec3 points[32];
    // The points are stored z, y, x (0x71009b5544: `stp s2, s0, [x21, #-4]`, then x at 0x71009b5548), as Cube::getVertices does: the first store puts the
    // induction pointer on the z element (`orr x21, x8, #0x8` at 0x71009b54b8); built as a Vec3 and assigned, the stores go x, y, z with the pointer on y.
    for (u32 i = 0; i < 32; i++) {
      f32 angle = i * 0.19634955f;
      f32 sine = sinf(angle);
      f32 cosine = cosf(angle);
      Vec3 point = matrix.unknown023(Vec3(sine, 1.0f, cosine));
      points[i].z = point.z;
      points[i].y = point.y;
      points[i].x = point.x;
    }
    for (u32 i = 0; i < 32; i++) {
      Line2 line;
      line.set(points[i], points[(i + 1) & 31]);
      if (sphere.isCross(line)) {
        return true;
      }
    }
    // The bottom ring: every point moved by bottom - top (the sums of the cap test's axis, kept in s11, s14, s15 since 0x71009b4e0c).
    // An index loop (0x71009b5664: `add x10, x9, x8` with `cmp x8, #0x200`); a range-for gives the pointer-compare form.
    Vec3 offset = bottom - top;
    for (u32 i = 0; i < 32; i++) {
      points[i] += offset;
    }
    for (u32 i = 0; i < 32; i++) {
      Line2 line;
      line.set(points[i], points[(i + 1) & 31]);
      if (sphere.isCross(line)) {
        return true;
      }
    }
  }
  return false;
}

} // namespace mm
