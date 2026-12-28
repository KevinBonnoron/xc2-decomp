#include "mm_math/mm_obb.h"

#include <math.h>
#include <string.h>

#include "mm_math/mm_aabb.h"
#include "mm_math/mm_line.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_sphere.h"

namespace mm {

Obb::Obb() : matrix(Mat44::identity), size(1.0f, 1.0f, 1.0f) {}

Obb::Obb(const Mat44 &matrix, const Vec3 &size) { setMat(matrix, size); }

Obb::Obb(const Vec3 &position, const Vec3 &axisX, const Vec3 &axisY, const Vec3 &axisZ, const Vec3 &size) {
  Vec3 trans = position;
  matrix.setTrans(trans);
  matrix.rows[0][0] = axisX.x;
  matrix.rows[0][1] = axisX.y;
  matrix.rows[0][2] = axisX.z;
  matrix.rows[1][0] = axisY.x;
  matrix.rows[1][1] = axisY.y;
  matrix.rows[1][2] = axisY.z;
  matrix.rows[2][0] = axisZ.x;
  matrix.rows[2][1] = axisZ.y;
  matrix.rows[2][2] = axisZ.z;
  this->size = size;
}

Obb::Obb(const Vec3 *vertices, u32 count) { setVertices(vertices, count); }

Obb::Obb(const Obb &obb) { *this = obb; }

Obb &Obb::operator=(const Obb &obb) {
  matrix = obb.matrix;
  size = obb.size;
  return *this;
}

void Obb::setMat(const Mat44 &matrix, const Vec3 &size) {
  this->matrix = matrix;
  this->size = size;
}

// 1.0.0: 0x71009b64dc. Vertices 0, 2, 4 and 6 are corners of the box; the odd ones lose or gain axisZ only once and lie in the middle of an edge, as in the game.
// The four far vertices are copied before the step is added to them, and `minus` is declared after the first two: other statement orders change the
// instruction order here and in the three inlined copies (getAABB, isCross and isCrossInner).
void Obb::getVertices(Vec3 *vertices) const {
  Vec3 axisX = Vec3(matrix.rows[0][0], matrix.rows[0][1], matrix.rows[0][2]) * size.x;
  Vec3 axisY = Vec3(matrix.rows[1][0], matrix.rows[1][1], matrix.rows[1][2]) * size.y;
  Vec3 axisZ = Vec3(matrix.rows[2][0], matrix.rows[2][1], matrix.rows[2][2]) * size.z;
  Vec3 center = matrix.unknown004();
  Vec3 plus = axisX + center;
  Vec3 step = axisY + axisZ;
  vertices[0] = plus;
  vertices[0] -= step;
  step -= axisZ;
  vertices[1] = plus;
  vertices[1] -= step;
  Vec3 minus = center - axisX;
  step -= axisZ;
  vertices[2] = minus;
  vertices[2] -= step;
  step = axisZ + step;
  vertices[3] = minus;
  vertices[3] -= step;
  vertices[4] = plus;
  vertices[5] = plus;
  vertices[6] = minus;
  vertices[7] = minus;
  step = axisZ + step;
  vertices[4] += step;
  step -= axisZ;
  vertices[5] += step;
  step -= axisZ;
  vertices[6] += step;
  step = axisZ + step;
  vertices[7] += step;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: a row of the matrix as a Vec3, the row known at compile time, copied like Mat44::unknown004. Its user is mm::Obb::getPlane (0x71009b6644). Forms tried without the template
// (the row as a parameter, a pointer to the row, the three elements passed to the constructor, with and without the helper), 6, all 352 instructions against 358.
template <s32 ROW> static inline Vec3 getAxis(const Mat44 &matrix) {
  Vec3 position;
  memcpy(&position, matrix.rows[ROW], sizeof(f32) * 3);
  return Vec3(position);
}

// 1.0.0: 0x71009b6644. The planes come in pairs, one per axis: through the far corner with the axis as normal, then through the near corner with its negation.
void Obb::getPlane(Plane *planes) const {
  Vec3 minSize = -1.0f * size;
  Vec3 farCorner = matrix.unknown023(size);
  Vec3 nearCorner = matrix.unknown023(minSize);
  planes[0].set(farCorner, getAxis<0>(matrix));
  planes[1].set(nearCorner, -getAxis<0>(matrix));
  planes[2].set(farCorner, getAxis<1>(matrix));
  planes[3].set(nearCorner, -getAxis<1>(matrix));
  planes[4].set(farCorner, getAxis<2>(matrix));
  planes[5].set(nearCorner, -getAxis<2>(matrix));
}

void Obb::getAABB(Aabb &aabb) const {
  Vec3 vertices[8];
  getVertices(vertices);
  aabb.min = Vec3(1000000000000.0f, 1000000000000.0f, 1000000000000.0f);
  aabb.max = Vec3(-1000000000000.0f, -1000000000000.0f, -1000000000000.0f);
  for (u32 i = 0; i < 8; i++) {
    aabb.apply(vertices[i]);
  }
}

// 1.0.0: 0x71009b6f28. The six intersections of the line with the planes of the box are kept as points; the first two that lie inside the other five planes are the result.
// The point is built as `delta * ratio` stored per component and then `+= line.unknown10`: with `d * ratio + p` in one expression the `+ p.x` operand sits on the
// wrong side of the add (the load of p.x is shared with the dot product above it, the loads of y and z come after the first store).
bool Obb::getCross(Vec3 &first, Vec3 &second, const Line &line) const {
  Plane planes[6];
  getPlane(planes);
  Vec3 points[6];
  bool isHit[6];
  for (u32 i = 0; i < 6; i++) {
    f32 denominator = planes[i].normal.x * line.unknown00.x + planes[i].normal.y * line.unknown00.y + planes[i].normal.z * line.unknown00.z;
    if (fabsf(denominator) < 0.000001f) {
      isHit[i] = false;
    } else {
      f32 ratio = -((planes[i].normal.x * line.unknown10.x + planes[i].normal.y * line.unknown10.y + planes[i].normal.z * line.unknown10.z) + planes[i].distance) / denominator;
      points[i].x = line.unknown00.x * ratio;
      points[i].y = line.unknown00.y * ratio;
      points[i].z = line.unknown00.z * ratio;
      points[i] += line.unknown10;
      isHit[i] = true;
    }
  }
  u32 count = 0;
  for (u32 i = 0; i < 6; i++) {
    if (!isHit[i]) {
      continue;
    }
    bool isInner = true;
    for (u32 j = 0; j < 6; j++) {
      if (j == i) {
        continue;
      }
      if (points[i].unknown005(planes[j].normal) + planes[j].distance > 0.000001f) {
        isInner = false;
        break;
      }
    }
    if (isInner) {
      count++;
      if (count == 1) {
        first = points[i];
      } else if (count == 2) {
        second = points[i];
        return true;
      }
    }
  }
  return false;
}

u32 Obb::getCross(Vec3 &first, Vec3 &second, const Line2 &line) const {
  Line infinite;
  infinite.unknown00 = line.direction;
  infinite.unknown00.unknown001();
  infinite.unknown10 = line.end;
  if (!getCross(first, second, infinite)) {
    return 0;
  }
  Vec3 firstStart = line.start - first;
  Vec3 firstEnd = line.end - first;
  bool firstInner = firstStart.unknown005(firstEnd) < 0.0f;
  Vec3 secondStart = line.start - second;
  Vec3 secondEnd = line.end - second;
  bool secondInner = secondStart.unknown005(secondEnd) < 0.0f;
  if (!firstInner && secondInner) {
    first = second;
    return 1;
  }
  if (firstInner && !secondInner) {
    return 1;
  }
  return firstInner && secondInner ? 2 : 0;
}

bool Obb::isInner(const Vec3 &point) const {
  Plane planes[6];
  getPlane(planes);
  for (u32 i = 0; i < 6; i++) {
    if (point.unknown005(planes[i].normal) + planes[i].distance > 0.000001f) {
      return false;
    }
  }
  return true;
}

// 1.0.0: 0x71009b6e2c. The radius is the distance from the center to the first vertex of getVertices; the game adds z * z in front of the sum of the other two squares.
void Obb::getSphere(Sphere &sphere) const {
  Vec3 axisX = Vec3(matrix.rows[0][0], matrix.rows[0][1], matrix.rows[0][2]) * size.x;
  Vec3 axisY = Vec3(matrix.rows[1][0], matrix.rows[1][1], matrix.rows[1][2]) * size.y;
  Vec3 axisZ = Vec3(matrix.rows[2][0], matrix.rows[2][1], matrix.rows[2][2]) * size.z;
  Vec3 center(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]);
  Vec3 vertex = (axisX + center) - (axisY + axisZ);
  Vec3 delta = vertex - center;
  f32 sum = delta.x * delta.x + delta.y * delta.y;
  f32 radius = sqrtf(delta.z * delta.z + sum);
  sphere.pos = center;
  sphere.rot = Quat::identity;
  sphere.scale = Vec3(radius, radius, radius);
}

bool Obb::isInner(const Sphere &sphere) const {
  Plane planes[6];
  getPlane(planes);
  for (u32 i = 0; i < 6; i++) {
    const Vec3 &position = sphere.getPos();
    if (position.unknown005(planes[i].normal) + planes[i].distance > -sphere.scale.x) {
      return false;
    }
  }
  return true;
}

// 1.0.0: 0x71009b7640. True when the surface of the sphere meets the box: not when the sphere is inside every face, else when the center is inside, when
// the foot point on a face plane is in the box and near enough, or when an edge between the vertices crosses the sphere.
bool Obb::isCross(const Sphere &sphere) const {
  Plane planes[6];
  getPlane(planes);
  Vec3 points[6];
  f32 distances[6];
  u32 within = 0;
  for (u32 i = 0; i < 6; i++) {
    const Vec3 &position = sphere.getPos();
    distances[i] = position.unknown005(planes[i].normal) + planes[i].distance;
    if (distances[i] <= -sphere.scale.x) {
      within++;
    }
  }
  if (within == 6) {
    return false;
  }
  u32 inside = 0;
  for (u32 i = 0; i < 6; i++) {
    if (distances[i] < 0.000001f) {
      inside++;
    }
  }
  if (inside == 6) {
    return true;
  }
  for (u32 i = 0; i < 6; i++) {
    if (distances[i] > sphere.scale.x) {
      return false;
    }
    const Vec3 &position = sphere.getPos();
    const Vec3 &normal = planes[i].normal;
    f32 lengthSq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (!(fabsf(lengthSq) < 0.000001f)) {
      f32 t = -(normal.unknown005(position) + planes[i].distance) / lengthSq;
      points[i].x = normal.x * t;
      points[i].y = normal.y * t;
      points[i].z = normal.z * t;
      points[i] += position;
    }
  }
  for (u32 i = 0; i < 6; i++) {
    u32 count = 0;
    for (u32 j = 0; j < 6; j++) {
      if (points[i].unknown005(planes[j].normal) + planes[j].distance < 0.000001f) {
        count++;
      }
    }
    if (count == 6 && distances[i] <= sphere.scale.x + 0.000001f) {
      return true;
    }
  }
  Vec3 vertices[8];
  getVertices(vertices);
  u32 i = 0;
  Line2 line;
  Vec3 first;
  Vec3 second;
  do {
    if (i >= 4) {
      return false;
    }
    u32 next = (i + 1) & 3;
    line.set(vertices[i], vertices[next]);
    if (sphere.getCross(first, second, line) != 0) {
      return true;
    }
    line.set(vertices[i + 4], vertices[next + 4]);
    if (sphere.getCross(first, second, line) != 0) {
      return true;
    }
    line.set(vertices[i], vertices[i + 4]);
    i++;
  } while (!(sphere.getCross(first, second, line) != 0));
  return true;
}

// 1.0.0: 0x71009b81c4. Like isCross, but true at once when the center is inside and without the rejection of a sphere that holds the whole box; the edges are
// tested with Sphere::isCross.
bool Obb::isCrossInner(const Sphere &sphere) const {
  Plane planes[6];
  getPlane(planes);
  Vec3 points[6];
  f32 distances[6];
  u32 inside = 0;
  for (u32 i = 0; i < 6; i++) {
    const Vec3 &position = sphere.getPos();
    distances[i] = position.unknown005(planes[i].normal) + planes[i].distance;
    if (distances[i] < 0.000001f) {
      inside++;
    }
  }
  if (inside == 6) {
    return true;
  }
  for (u32 i = 0; i < 6; i++) {
    if (distances[i] > sphere.scale.x) {
      return false;
    }
    const Vec3 &position = sphere.getPos();
    const Vec3 &normal = planes[i].normal;
    f32 lengthSq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (!(fabsf(lengthSq) < 0.000001f)) {
      f32 t = -((normal.x * position.x + normal.y * position.y + normal.z * position.z) + planes[i].distance) / lengthSq;
      points[i].x = normal.x * t;
      points[i].y = normal.y * t;
      points[i].z = normal.z * t;
      points[i] += position;
    }
  }
  for (u32 i = 0; i < 6; i++) {
    u32 count = 0;
    for (u32 j = 0; j < 6; j++) {
      if (points[i].unknown005(planes[j].normal) + planes[j].distance < 0.000001f) {
        count++;
      }
    }
    if (count == 6 && distances[i] <= sphere.scale.x + 0.000001f) {
      return true;
    }
  }
  Vec3 vertices[8];
  getVertices(vertices);
  u32 i = 0;
  Line2 line;
  do {
    if (i >= 4) {
      return false;
    }
    u32 next = (i + 1) & 3;
    line.set(vertices[i], vertices[next]);
    if (sphere.isCross(line)) {
      return true;
    }
    line.set(vertices[i + 4], vertices[next + 4]);
    if (sphere.isCross(line)) {
      return true;
    }
    line.set(vertices[i], vertices[i + 4]);
    i++;
  } while (!sphere.isCross(line));
  return true;
}

} // namespace mm
