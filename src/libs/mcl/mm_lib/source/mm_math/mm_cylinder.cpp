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

// Inferred statics of the unit; original names unknown. The unit's initializer (1.0.0: 0x71009b5af4, 24 instructions) copies Vec3::zero to 0x7101bdad80 and
// Vec3::unitY to 0x7101bdad90 (through the GOT slots of the two globals) and builds (0, -1, 0) at 0x7101bdada0. isCollideSphere reads the last two
// (0x71009b4c9c, 0x71009b4cb8); the first one has no user in a matched function yet but its initializer is part of the unit's.
Vec3 unknown103 = Vec3::zero;
Vec3 unknown104 = Vec3::unitY;
Vec3 unknown105(0.0f, -1.0f, 0.0f);

} // namespace

// Inferred role: true when the two points are on different sides of the plane; original name unknown.
static bool unknown108(const Plane &plane, const Vec3 &first, const Vec3 &second) {
  return (plane.normal.unknown005(first) + plane.distance >= 0.0f) != (plane.normal.unknown005(second) + plane.distance >= 0.0f);
}

// Inferred role: true when the line segment crosses the circle of prim in the plane; original name unknown.
static bool unknown109(const Plane &plane, const Vec3 &center, const Line2 &line, const PrimBase &prim) {
  f32 dot = plane.normal.unknown005(line.direction);
  if (fabsf(dot) < 0.000001f) {
    return false;
  }
  f32 along = -(plane.normal.unknown005(line.end) + plane.distance) / dot;
  Vec3 point = line.end + line.direction * along;
  if ((point - line.start).unknown005(point - line.end) <= 0.0f && (point - center).unknown007() < prim.scale.x) {
    return true;
  }
  return false;
}

// 1.0.0: 0x71009b0bfc. The four plane tests after the parallel case and the four at the end are written out (ruling 8): as helpers taking (destination,
// source, points) the function has 1749 instructions, the game 1732.
bool Cylinder::isCollideCylinder(const PrimBase &prim) const {
  if (prim.getType() != PRIM_CYLINDER) {
    MMStdBase::mmAssert("prim.getType()==PRIM_CYLINDER", __FILE__, 38);
  }
  Mat44 matrix;
  getMat(matrix);
  // Only the assert of the inverse survives in the game.
  Mat44 inverse = matrix.getInverse();
  Vec3 primTop;
  Vec3 primBottom;
  {
    Mat44 primMatrix;
    prim.getMat(primMatrix);
    primMatrix.unknown031(primTop, unknown104);
    prim.getMat(primMatrix);
    primMatrix.unknown031(primBottom, unknown105);
  }
  Line2 primLine;
  Vec3 primAxis = primTop - primBottom;
  primAxis.unknown001();
  primLine.unknown004(primTop, primBottom, primAxis, prim.scale.x);
  Vec3 top;
  matrix.unknown031(top, unknown104);
  Vec3 bottom;
  matrix.unknown031(bottom, unknown105);
  Vec3 axis = top - bottom;
  axis.unknown001();
  Line2 line;
  line.unknown004(top, bottom, axis, scale.x);
  f32 length;
  f32 radius = scale.x + prim.scale.x;
  if (Line2::getNearest(primLine, line, length, nullptr, nullptr) == 0 && length > radius) {
    return false;
  }
  Line2 primAxisLine;
  primAxisLine.set(primTop, primBottom);
  Line2 axisLine;
  axisLine.set(top, bottom);
  u32 result = Line2::getNearest(primAxisLine, axisLine, length, nullptr, nullptr);
  if (result == 0 && length <= radius) {
    return true;
  }
  if ((result & 2) && length <= radius) {
    Plane plane;
    primTop = primBottom;
    primTop.unknown001();
    plane.set(primTop, primTop);
    if (unknown108(plane, top, bottom)) {
      return true;
    }
    primBottom = primTop;
    primBottom.unknown001();
    plane.set(primBottom, primBottom);
    if (unknown108(plane, top, bottom)) {
      return true;
    }
    top = bottom;
    top.unknown001();
    plane.set(top, top);
    if (unknown108(plane, primTop, primBottom)) {
      return true;
    }
    bottom = top;
    bottom.unknown001();
    plane.set(bottom, bottom);
    if (unknown108(plane, primTop, primBottom)) {
      return true;
    }
  }
  if (primLine.unknown003(top, radius) && chkCircleLine(primAxisLine, prim.scale.x, *this, true)) {
    return true;
  }
  if (primLine.unknown003(bottom, radius) && chkCircleLine(primAxisLine, prim.scale.x, *this, false)) {
    return true;
  }
  const Cylinder &cylinder = static_cast<const Cylinder &>(prim);
  if (line.unknown003(primTop, radius) && chkCircleLine(axisLine, scale.x, cylinder, true)) {
    return true;
  }
  if (line.unknown003(primBottom, radius) && chkCircleLine(axisLine, scale.x, cylinder, false)) {
    return true;
  }
  Plane plane;
  primTop = primBottom;
  primTop.unknown001();
  plane.set(primTop, primTop);
  if (unknown109(plane, primTop, axisLine, prim)) {
    return true;
  }
  primBottom = primTop;
  primBottom.unknown001();
  plane.set(primBottom, primBottom);
  if (unknown109(plane, primBottom, axisLine, prim)) {
    return true;
  }
  top = bottom;
  top.unknown001();
  plane.set(top, top);
  if (unknown109(plane, top, primAxisLine, *this)) {
    return true;
  }
  bottom = top;
  bottom.unknown001();
  plane.set(bottom, bottom);
  if (unknown109(plane, bottom, primAxisLine, *this)) {
    return true;
  }
  return false;
}

// The 32 points of the circle are (sin, +-1, cos) of the multiples of 2 * pi / 32, tested after the transform by the matrix of the cylinder.
bool Cylinder::chkCircleLine(const Line2 &line, f32 radius, const Cylinder &cylinder, bool top) {
  Mat44 matrix;
  cylinder.getMat(matrix);
  f32 height = top ? 1.0f : -1.0f;
  for (u32 i = 0; i < 32; i++) {
    f32 angle = i * 0.19634955f;
    f32 x = sinf(angle);
    f32 z = cosf(angle);
    if (line.unknown003(matrix.unknown023(Vec3(x, height, z)), radius)) {
      return true;
    }
  }
  return false;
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
  f32 distance = cross.unknown007();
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
