#include "mm_math/mm_aabb.h"

#include "mm_math/mm_mat33.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/fixed_array.h"
#include "types.h"

namespace mm {

Aabb::Aabb(const Vec3 &a, const Vec3 &b) { set(a, b); }

void Aabb::set(const Vec3 &a, const Vec3 &b) {
  min.x = a.x < b.x ? a.x : b.x;
  min.y = a.y < b.y ? a.y : b.y;
  min.z = a.z < b.z ? a.z : b.z;
  max.x = a.x > b.x ? a.x : b.x;
  max.y = a.y > b.y ? a.y : b.y;
  max.z = a.z > b.z ? a.z : b.z;
}

void Aabb::setExtend(const Vec3 &center, const Vec3 &corner) {
  Vec3 opposite(center.x + center.x - corner.x, center.y + center.y - corner.y, center.z + center.z - corner.z);
  set(opposite, corner);
}

void Aabb::setVertices(const Vec3 *vertices, u32 count) {
  Vec3 highest(-1e12f, -1e12f, -1e12f);
  Vec3 lowest(1e12f, 1e12f, 1e12f);
  for (u32 i = 0; i < count; i++) {
    highest.x = highest.x > vertices[i].x ? highest.x : vertices[i].x;
    highest.y = highest.y > vertices[i].y ? highest.y : vertices[i].y;
    highest.z = highest.z > vertices[i].z ? highest.z : vertices[i].z;
    lowest.x = lowest.x < vertices[i].x ? lowest.x : vertices[i].x;
    lowest.y = lowest.y < vertices[i].y ? lowest.y : vertices[i].y;
    lowest.z = lowest.z < vertices[i].z ? lowest.z : vertices[i].z;
  }

  // Both Y and Z pairs are selected before either pair is stored (0x71006fc224-0x71006fc250).
  // set(highest, lowest) stores min.z before max.y; writing each component directly also moves the comparisons.
  min.x = highest.x < lowest.x ? highest.x : lowest.x;
  const f32 lowerY = highest.y < lowest.y ? highest.y : lowest.y;
  max.x = highest.x > lowest.x ? highest.x : lowest.x;
  const f32 upperY = highest.y > lowest.y ? highest.y : lowest.y;
  const f32 lowerZ = highest.z < lowest.z ? highest.z : lowest.z;
  const f32 upperZ = highest.z > lowest.z ? highest.z : lowest.z;

  min.y = lowerY;
  max.y = upperY;
  min.z = lowerZ;
  max.z = upperZ;
}

void Aabb::apply(const Vec3 &point) {
  min.x = min.x < point.x ? min.x : point.x;
  min.y = min.y < point.y ? min.y : point.y;
  min.z = min.z < point.z ? min.z : point.z;
  max.x = max.x > point.x ? max.x : point.x;
  max.y = max.y > point.y ? max.y : point.y;
  max.z = max.z > point.z ? max.z : point.z;
}

void Aabb::add(const Vec3 &offset) {
  min += offset;
  max += offset;
}

void Aabb::sub(const Vec3 &offset) {
  min -= offset;
  max -= offset;
}

// Inferred helper: transforms the eight vertices of the box with a per-vertex function and grows the box around them; original name unknown. Used by the three transforms (Mat44
// 0x71006fc384, Mat33 0x71006fc59c, Quat 0x71006fc700, 95, 89 and 112 instructions). Only the loop is shared: the `getVertices` call and the reset of `min` and `max` stay in each
// function (a helper that also holds them, taking the transform as a lambda, gives 97, 96 and 116 instructions, measured).
template <typename F> static void unknown001(Aabb &box, mtl::FixedArray<Vec3, 8> &vertices, F transformVertex) {
  for (u32 i = 0; i < 8; i++) {
    Vec3 &vertex = vertices[i];
    transformVertex(vertex);
    box.apply(vertex);
  }
}

void Aabb::transform(const Mat44 &matrix) {
  mtl::FixedArray<Vec3, 8> vertices;
  getVertices(vertices);
  min = Vec3(1e12f, 1e12f, 1e12f);
  max = Vec3(-1e12f, -1e12f, -1e12f);
  unknown001(*this, vertices, [&matrix](Vec3 &vertex) { matrix.unknown031(vertex, vertex); });
}

void Aabb::getVertices(mtl::FixedArray<Vec3, 8> &vertices) const {
  vertices[0] = Vec3(min.x, min.y, min.z);
  vertices[1] = Vec3(max.x, min.y, min.z);
  vertices[2] = Vec3(min.x, max.y, min.z);
  vertices[3] = Vec3(max.x, max.y, min.z);
  vertices[4] = Vec3(min.x, min.y, max.z);
  vertices[5] = Vec3(max.x, min.y, max.z);
  vertices[6] = Vec3(min.x, max.y, max.z);
  vertices[7] = Vec3(max.x, max.y, max.z);
}

void Aabb::transform(const Mat33 &matrix) {
  mtl::FixedArray<Vec3, 8> vertices;
  getVertices(vertices);
  min = Vec3(1e12f, 1e12f, 1e12f);
  max = Vec3(-1e12f, -1e12f, -1e12f);
  unknown001(*this, vertices, [&matrix](Vec3 &vertex) {
    f32 tx = vertex.x * matrix.rows[0][0] + vertex.y * matrix.rows[1][0] + vertex.z * matrix.rows[2][0];
    f32 ty = vertex.x * matrix.rows[0][1] + vertex.y * matrix.rows[1][1] + vertex.z * matrix.rows[2][1];
    f32 tz = vertex.x * matrix.rows[0][2] + vertex.y * matrix.rows[1][2] + vertex.z * matrix.rows[2][2];
    vertex.z = tz;
    vertex.y = ty;
    vertex.x = tx;
  });
}

void Aabb::transform(const Quat &rotation) {
  mtl::FixedArray<Vec3, 8> vertices;
  getVertices(vertices);
  min = Vec3(1e12f, 1e12f, 1e12f);
  max = Vec3(-1e12f, -1e12f, -1e12f);
  unknown001(*this, vertices, [&rotation](Vec3 &vertex) { rotation.unknown006(vertex, vertex); });
}

Aabb &Aabb::operator+=(const Vec3 &offset) {
  add(offset);
  return *this;
}

Aabb &Aabb::operator-=(const Vec3 &offset) {
  sub(offset);
  return *this;
}

void Aabb::getCenter(Vec3 &center) const {
  center.x = min.x + max.x;
  center.y = min.y + max.y;
  center.z = min.z + max.z;
  center *= 0.5f;
}

} // namespace mm
