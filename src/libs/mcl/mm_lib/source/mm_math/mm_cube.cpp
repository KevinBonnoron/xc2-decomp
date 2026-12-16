#include "mm_math/mm_cube.h"

#include "mm_math/mm_aabb.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_obb.h"
#include "mm_math/mm_plane.h"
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
