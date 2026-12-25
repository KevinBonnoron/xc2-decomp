#include "mm_math/mm_cube.h"

#include <math.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_obb.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_sphere.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"

namespace mm {

f32 Cube::m_fHalfLength = 0.5f;

// Inferred role: vertices of the unit cube; original name unknown.
static const Vec3 unknown006[8] = {
    Vec3(0.5f, 0.5f, 0.5f),
    Vec3(-0.5f, 0.5f, 0.5f),
    Vec3(-0.5f, 0.5f, -0.5f),
    Vec3(0.5f, 0.5f, -0.5f),
    Vec3(0.5f, -0.5f, 0.5f),
    Vec3(-0.5f, -0.5f, 0.5f),
    Vec3(-0.5f, -0.5f, -0.5f),
    Vec3(0.5f, -0.5f, -0.5f),
};

// Inferred role: planes of the unit cube; original name unknown.
static const Plane unknown007[6] = {
    Plane(Vec3(0.0f, 1.0f, 0.0f), 0.5f),
    Plane(Vec3(0.0f, -1.0f, 0.0f), 0.5f),
    Plane(Vec3(1.0f, 0.0f, 0.0f), 0.5f),
    Plane(Vec3(-1.0f, 0.0f, 0.0f), 0.5f),
    Plane(Vec3(0.0f, 0.0f, -1.0f), 0.5f),
    Plane(Vec3(0.0f, 0.0f, 1.0f), 0.5f),
};

// Inferred role: edges of the unit cube; original name unknown.
static const Line2 unknown008[12] = {
    {Vec3(1.0f, 0.0f, 0.0f), Vec3(0.5f, 0.5f, 0.5f), Vec3(-0.5f, 0.5f, 0.5f)},
    {Vec3(0.0f, 0.0f, 1.0f), Vec3(-0.5f, 0.5f, 0.5f), Vec3(-0.5f, 0.5f, -0.5f)},
    {Vec3(-1.0f, 0.0f, 0.0f), Vec3(-0.5f, 0.5f, -0.5f), Vec3(0.5f, 0.5f, -0.5f)},
    {Vec3(0.0f, 0.0f, -1.0f), Vec3(0.5f, 0.5f, -0.5f), Vec3(0.5f, 0.5f, 0.5f)},
    {Vec3(1.0f, 0.0f, 0.0f), Vec3(0.5f, -0.5f, 0.5f), Vec3(-0.5f, -0.5f, 0.5f)},
    {Vec3(0.0f, 0.0f, 1.0f), Vec3(-0.5f, -0.5f, 0.5f), Vec3(-0.5f, -0.5f, -0.5f)},
    {Vec3(-1.0f, 0.0f, 0.0f), Vec3(-0.5f, -0.5f, -0.5f), Vec3(0.5f, -0.5f, -0.5f)},
    {Vec3(0.0f, 0.0f, -1.0f), Vec3(0.5f, -0.5f, -0.5f), Vec3(0.5f, -0.5f, 0.5f)},
    {Vec3(0.0f, 1.0f, 0.0f), Vec3(0.5f, 0.5f, 0.5f), Vec3(0.5f, -0.5f, 0.5f)},
    {Vec3(0.0f, 1.0f, 0.0f), Vec3(-0.5f, 0.5f, 0.5f), Vec3(-0.5f, -0.5f, 0.5f)},
    {Vec3(0.0f, 1.0f, 0.0f), Vec3(-0.5f, 0.5f, -0.5f), Vec3(-0.5f, -0.5f, -0.5f)},
    {Vec3(0.0f, 1.0f, 0.0f), Vec3(0.5f, 0.5f, -0.5f), Vec3(0.5f, -0.5f, -0.5f)},
};

f32 Cube::getHalfLength() { return m_fHalfLength; }

const Vec3 *Cube::getBaseVertices() { return unknown006; }

const Plane *Cube::getBasePlanes() { return unknown007; }

const Line2 *Cube::getBaseLines() { return unknown008; }

void Cube::getOBB(Obb &obb) const {
  Mat44 matrix;
  unknown001(matrix);
  f32 halfLength = m_fHalfLength;
  Vec3 size;
  size.x = halfLength * scale.x;
  size.y = halfLength * scale.y;
  size.z = halfLength * scale.z;
  obb.setMat(matrix, size);
}

// Inferred role: the eight vertices of the unit cube transformed by the matrix, returned by value; original name unknown. Users: mm::Cube::getAABB (1.0.0: 0x71009ada90, 56
// instructions) and mm::Cube::getPlanes (0x71009adc38, 442): both inline the same loop, which is not the one of getVertices (0x71009adb70): its products have the matrix element on
// the left and its stores go z, x, y, where getVertices stores z, y, x. Forms tried without the helper (measured): in getPlanes the `getVertices(vertices)` call inlined, 442
// instructions with 18 rows differing, and the same loop written in getPlanes, 9 rows (the induction pointer sits on the y element, not on z); in getAABB the loop in a helper that
// fills an array parameter, 6 rows (oc-dec-sweepgf2). A callee that returns the array by value (`sret` is noalias) has the loads of the matrix hoisted by LICM before its caller
// sees them, which puts the matrix elements on the left of every product and the pointer on z; with stores in any order but z, x, y, getPlanes keeps 6 to 36 rows (y, x, z: 6).
static mtl::FixedArray<Vec3, 8> unknown009(const Mat44 &matrix) {
  mtl::FixedArray<Vec3, 8> result;
  for (u32 i = 0; i < 8; i++) {
    const Vec3 &base = unknown006[i];
    f32 x = matrix.rows[0][0] * base.x + matrix.rows[1][0] * base.y + matrix.rows[2][0] * base.z + matrix.rows[3][0];
    f32 y = matrix.rows[0][1] * base.x + matrix.rows[1][1] * base.y + matrix.rows[2][1] * base.z + matrix.rows[3][1];
    f32 z = matrix.rows[0][2] * base.x + matrix.rows[1][2] * base.y + matrix.rows[2][2] * base.z + matrix.rows[3][2];
    result[i].z = z;
    result[i].x = x;
    result[i].y = y;
  }
  return result;
}

void Cube::getAABB(Aabb &aabb) const {
  Mat44 matrix;
  getMat(matrix);
  mtl::FixedArray<Vec3, 8> vertices = unknown009(matrix);
  aabb.setVertices(vertices.begin(), 8);
}

void Cube::getVertices(mtl::FixedArray<Vec3, 8> &vertices) const {
  Mat44 matrix;
  getMat(matrix);
  for (u32 i = 0; i < 8; i++) {
    const Vec3 &base = unknown006[i];
    // The three sums are computed in the order x, y, z (0x71009adbc4..0x71009adc18) and stored as z, y, x (stp y, z at 0x71009adc1c, then x at 0x71009adc20): the first store, z, puts the
    // induction pointer on the z element (add x9, x19, #8 at 0x71009adba8); stored in the order x, y, z (or built as a Vec3) it sits on x or y and the pair is x, y.
    f32 x = base.x * matrix.rows[0][0] + base.y * matrix.rows[1][0] + base.z * matrix.rows[2][0] + matrix.rows[3][0];
    f32 y = base.x * matrix.rows[0][1] + base.y * matrix.rows[1][1] + base.z * matrix.rows[2][1] + matrix.rows[3][1];
    f32 z = base.x * matrix.rows[0][2] + base.y * matrix.rows[1][2] + base.z * matrix.rows[2][2] + matrix.rows[3][2];
    vertices[i].z = z;
    vertices[i].y = y;
    vertices[i].x = x;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: the plane through vertices[position] whose normal is the cross product of the edges to vertices[first] and vertices[second], normalized. User: mm::Cube::getPlanes
// (1.0.0: 0x71009adc38). The game writes the cross product straight into the plane (stp y, z then str x at 0x71009add5c/0x71009add70) and adds z * z in front of x * x + y * y
// (0x71009add78). Forms tried without the helper, each 442 instructions with the vertices from unknown009 (measured): the six blocks written out in getPlanes,
// 6 rows differ (the order of that last add, once per plane); `cross.unknown004(first, second); planes[n].set(vertices[p], cross)`, 14 rows differ.
static void setPlane(Plane &plane, const mtl::FixedArray<Vec3, 8> &vertices, u32 position, u32 first, u32 second) {
  Vec3 firstEdge = vertices[first] - vertices[position];
  Vec3 secondEdge = vertices[second] - vertices[position];
  plane.normal.unknown004(firstEdge, secondEdge);
  plane.unknown001();
  plane.distance = -(plane.normal.x * vertices[position].x + plane.normal.y * vertices[position].y + plane.normal.z * vertices[position].z);
}

// The six planes stay written out (ruling 8): a loop over a table of the corner indices is not unrolled and gives 142 instructions where the game has 442 (measured).
void Cube::getPlanes(mtl::FixedArray<Plane, 6> &planes) const {
  Mat44 matrix;
  getMat(matrix);
  mtl::FixedArray<Vec3, 8> vertices = unknown009(matrix);
  setPlane(planes[0], vertices, 0, 1, 2);
  setPlane(planes[1], vertices, 1, 2, 4);
  setPlane(planes[2], vertices, 2, 7, 5);
  setPlane(planes[3], vertices, 3, 2, 6);
  setPlane(planes[4], vertices, 0, 3, 7);
  setPlane(planes[5], vertices, 6, 5, 4);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the edges of the unit cube scaled by the cube. User: mm::Cube::isCollideSphere (1.0.0: 0x71009afcd4). Form tried without it: the loop written in the caller, 967 instructions, one block out of
// place.
static void setScaledLines(Line2 (&lines)[12], const Vec3 &scale) {
  for (u32 i = 0; i < 12; i++) {
    const Line2 &base = unknown008[i];
    lines[i].set(Vec3(scale.x * base.start.x, scale.y * base.start.y, scale.z * base.start.z), Vec3(scale.x * base.end.x, scale.y * base.end.y, scale.z * base.end.z));
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: true when the line passes through the sphere between its end points. User: mm::Cube::isCollideSphere (1.0.0: 0x71009afcd4). Form tried without it: the body written in the
// loop of the caller, 967 instructions, one block out of place.
static bool isSphereOnLine(const Line2 &line, const PrimBase &sphere) {
  Vec3 toPoint = sphere.getPos() - line.start;
  Vec3 cross;
  cross.unknown004(line.direction, toPoint);
  if (sqrtf(cross.unknown005(cross)) < sphere.scale.x) {
    f32 along = toPoint.unknown005(line.direction);
    Vec3 foot = line.start + line.direction * along;
    Vec3 toStart = line.start - foot;
    Vec3 toEnd = line.end - foot;
    f32 dot = toStart.x * toEnd.x + toStart.y * toEnd.y;
    if (toStart.z * toEnd.z + dot < 0.0f) {
      return true;
    }
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the inverse of a matrix written to another one. User: mm::Cube::isCollideSphere (1.0.0: 0x71009afcd4). The extra level of inlining runs Reassociate once more on the inverse, which
// orders two of its products as in the game (0x71009aff5c, 0x71009aff78). Forms tried without it: `inverse.unknown014(matrix)` on a local or a temporary, unknown003() (967 instructions, two
// operand swaps); `inverse = matrix; inverse.unknown012();`, getInverse() (965).
static void invert(Mat44 &inverse, const Mat44 &matrix) { inverse.unknown014(matrix); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: rotation and translation matrix of a shape. User: mm::Cube::isCollideSphere (1.0.0: 0x71009afcd4). Forms tried without it: the two statements in the caller (967 instructions,
// 13 blocks differ), the same with getRot() and getPos() (980), PrimBase::unknown001 (984).
static Mat44 getRotationTransMatrix(const PrimBase &prim) {
  Mat44 matrix;
  mm::unknown001(matrix, prim.rot);
  matrix.setTrans(prim.pos);
  return matrix;
}

// Inferred role: moves position along the normal of the plane onto the plane, false when the normal is too short; original name unknown.
static bool unknown010(Vec3 &point, const Plane &plane, const Vec3 &position) {
  f32 length = plane.normal.unknown005(plane.normal);
  if (fabsf(length) < 0.000001f) {
    return false;
  }
  f32 t = -(plane.normal.unknown005(position) + plane.distance) / length;
  point = position + plane.normal * t;
  return true;
}

bool Cube::isCollideSphere(const PrimBase &prim) const {
  if (prim.getType() != PRIM_SPHERE) {
    MMStdBase::mmAssert("prim.getType()==PRIM_SPHERE", __FILE__, 242);
  }
  f32 half = m_fHalfLength;
  f32 negativeHalf = -half;
  Mat44 matrix = getRotationTransMatrix(*this);
  Mat44 inverse;
  invert(inverse, matrix);
  Sphere sphere(inverse.unknown023(prim.getPos()), prim.scale.x);
  const PrimBase &shape = sphere;
  // The game makes these six tests twice.
  if (shape.getPos().x + shape.scale.x <= scale.x * negativeHalf || shape.getPos().y + shape.scale.x <= scale.y * negativeHalf || shape.getPos().z + shape.scale.x <= scale.z * negativeHalf ||
      shape.getPos().x - shape.scale.x >= half * scale.x || shape.getPos().y - shape.scale.x >= half * scale.y || shape.getPos().z - shape.scale.x >= half * scale.z ||
      shape.getPos().x + shape.scale.x <= scale.x * negativeHalf || shape.getPos().y + shape.scale.x <= scale.y * negativeHalf || shape.getPos().z + shape.scale.x <= scale.z * negativeHalf ||
      shape.getPos().x - shape.scale.x >= half * scale.x || shape.getPos().y - shape.scale.x >= half * scale.y || shape.getPos().z - shape.scale.x >= half * scale.z) {
    return false;
  }
  f32 radius = shape.scale.x;
  for (u32 i = 0; i < 8; i++) {
    Vec3 difference = shape.getPos() - unknown006[i];
    Vec3 scaled(difference.x * scale.x, difference.y * scale.y, difference.z * scale.z);
    if (scaled.unknown005(scaled) < radius * radius) {
      return true;
    }
  }
  Line2 lines[12];
  setScaledLines(lines, scale);
  u32 i = 0;
  bool isHit;
  do {
    if (i >= 12) {
      isHit = false;
      break;
    }
    isHit = isSphereOnLine(lines[i++], shape);
  } while (!isHit);
  if (isHit) {
    return true;
  }
  Vec3 corner = scale * m_fHalfLength;
  Plane top;
  top.set(corner, Vec3::unitY);
  Plane bottom;
  bottom.set(Vec3(m_fHalfLength * scale.x, -m_fHalfLength * scale.y, m_fHalfLength * scale.z), Vec3(0.0f, -1.0f, 0.0f));
  Plane right;
  right.set(Vec3(m_fHalfLength * scale.x, m_fHalfLength * scale.y, m_fHalfLength * scale.z), Vec3::unitX);
  Plane left;
  left.set(Vec3(-m_fHalfLength * scale.x, m_fHalfLength * scale.y, m_fHalfLength * scale.z), Vec3(-1.0f, 0.0f, 0.0f));
  Plane front;
  front.set(Vec3(m_fHalfLength * scale.x, m_fHalfLength * scale.y, m_fHalfLength * scale.z), Vec3::unitZ);
  Plane back;
  back.set(Vec3(m_fHalfLength * scale.x, m_fHalfLength * scale.y, -m_fHalfLength * scale.z), Vec3(0.0f, 0.0f, -1.0f));
  Vec3 point;
  if (unknown010(point, top, shape.getPos()) && fabsf(point.x) <= m_fHalfLength * scale.x && fabsf(point.z) <= m_fHalfLength * scale.z) {
    return true;
  }
  if (unknown010(point, bottom, shape.getPos()) && fabsf(point.x) <= m_fHalfLength * scale.x && fabsf(point.z) <= m_fHalfLength * scale.z) {
    return true;
  }
  if (unknown010(point, right, shape.getPos()) && fabsf(point.y) <= m_fHalfLength * scale.y && fabsf(point.z) <= m_fHalfLength * scale.z) {
    return true;
  }
  if (unknown010(point, left, shape.getPos()) && fabsf(point.y) <= m_fHalfLength * scale.y && fabsf(point.z) <= m_fHalfLength * scale.z) {
    return true;
  }
  if (unknown010(point, front, shape.getPos()) && fabsf(point.y) <= m_fHalfLength * scale.y && fabsf(point.x) <= m_fHalfLength * scale.x) {
    return true;
  }
  if (unknown010(point, back, shape.getPos()) && fabsf(point.y) <= m_fHalfLength * scale.y && fabsf(point.x) <= m_fHalfLength * scale.x) {
    return true;
  }
  return false;
}

bool Cube::isCollide(const PrimBase &prim) const {
  switch (prim.type) {
  case PRIM_CUBE:
    return isCollideCube(prim);
  case PRIM_SPHERE:
    return isCollideSphere(prim);
  case PRIM_CYLINDER:
    return prim.isCollide(*this);
  }
  return false;
}

} // namespace mm
