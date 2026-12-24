#pragma once
#include <math.h>

#include <string.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_obb.h"
#include "mm_math/mm_prim_base.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

class Sphere : public PrimBase {
public:
  Sphere(const Mat44 &matrix) : PrimBase(PRIM_SPHERE) {
    pos = Vec3(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]);
    unknown004(rot, matrix);
    scale = Vec3(1.0f, 1.0f, 1.0f);
  }
  Sphere(const Vec3 &position, f32 radius) : PrimBase(PRIM_SPHERE) {
    pos = position;
    scale = Vec3(radius, radius, radius);
    rot = Quat::identity;
  }
  // The virtual members are defined in the class: they and the vtable are weak in Torna (_ZNK2mm6Sphere6getOBBERNS_3ObbE, getAABB, isCollide, _ZTVN2mm6SphereE), while those of mm::Cube are global.
  void getOBB(Obb &obb) const override {
    // Decision 62: the game multiplies the rotation by a matrix that nothing wrote (fmov s0, wzr and fmul s0, s0, s0 at 0x710073b0d4 and 0x710073b0e4). With the matrix set to
    // the identity first: 153 instructions against 73; set to zero: 73 instructions with 13 not aligned.
    Mat44 matrix;
    Mat44 rotation;
    mm::unknown001(rotation, rot);
    matrix.unknown009(matrix, rotation);
    Vec3 position;
    memcpy(&position, &pos, sizeof(f32) * 3);
    matrix.setTrans(position);
    obb.setMat(matrix, scale);
  }
  void getAABB(Aabb &aabb) const override {
    const Vec3 &position = getPos();
    f32 radius = scale.x;
    Vec3 max;
    max.x = radius + position.x;
    max.y = radius + position.y;
    max.z = radius + position.z;
    const Vec3 &center = getPos();
    radius = scale.x;
    Vec3 min;
    min.x = center.x - radius;
    min.y = center.y - radius;
    min.z = center.z - radius;
    aabb.set(max, min);
  }
  // The two line tests are defined here: they are weak in the sibling build (dynamic symbols of its main.bin), and the callers depend on it (a line passed to a
  // weak function is loaded again after every sqrtf).
  bool isCross(const Line2 &line) const {
    Vec3 toStart = getPos() - line.start;
    f32 normalX = toStart.y * line.direction.z - toStart.z * line.direction.y;
    f32 normalY = toStart.z * line.direction.x - toStart.x * line.direction.z;
    f32 normalZ = toStart.x * line.direction.y - toStart.y * line.direction.x;
    if (sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ) > scale.x + 0.000001f) {
      return false;
    }
    Vec3 toEnd = getPos() - line.end;
    // getPos() is virtual and the game calls it twice for the end delta (blr at 0x71009b589c, the deltas kept in registers, then at 0x71009b58c8 for
    // the dot product); with one shared delta vector the same lines of getCross give 224 instructions against the game's 239.
    Vec3 toEnd2 = getPos() - line.end;
    f32 along = toEnd2.x * line.direction.x + toEnd2.y * line.direction.y + toEnd2.z * line.direction.z;
    f32 distance = sqrtf(toEnd.x * toEnd.x + toEnd.y * toEnd.y + toEnd.z * toEnd.z);
    if (distance - along < 0.000001f) {
      return false;
    }
    f32 height = sqrtf(distance * distance - along * along);
    if (scale.x - height < 0.000001f) {
      return false;
    }
    f32 half = sqrtf(scale.x * scale.x - height * height);
    Vec3 point = line.direction * (along - half) + line.end;
    Vec3 startOffset = line.start - getPos();
    f32 startDistance = startOffset.x * startOffset.x + startOffset.y * startOffset.y + startOffset.z * startOffset.z;
    bool startInner = startDistance < scale.x * scale.x;
    Vec3 endOffset = line.end - getPos();
    f32 endDistance = endOffset.x * endOffset.x + endOffset.y * endOffset.y + endOffset.z * endOffset.z;
    bool endInner = endDistance < scale.x * scale.x;
    if (startInner && endInner) {
      return false;
    }
    if (startInner != endInner) {
      return true;
    }
    Vec3 pointStart = line.start - point;
    Vec3 pointEnd = line.end - point;
    return pointEnd.x * pointStart.x + pointEnd.y * pointStart.y + pointEnd.z * pointStart.z <= 0.0f;
  }
  u32 getCross(Vec3 &first, Vec3 &second, const Line2 &line) const {
    Vec3 toStart = getPos() - line.start;
    f32 normalX = toStart.y * line.direction.z - toStart.z * line.direction.y;
    f32 normalY = toStart.z * line.direction.x - toStart.x * line.direction.z;
    f32 normalZ = toStart.x * line.direction.y - toStart.y * line.direction.x;
    if (sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ) > scale.x + 0.000001f) {
      return 0;
    }
    Vec3 toEnd = getPos() - line.end;
    // Second getPos() call of the game (0x71009b7f08), see isCross.
    Vec3 toEnd2 = getPos() - line.end;
    f32 along = toEnd2.x * line.direction.x + toEnd2.y * line.direction.y + toEnd2.z * line.direction.z;
    f32 distance = sqrtf(toEnd.x * toEnd.x + toEnd.y * toEnd.y + toEnd.z * toEnd.z);
    if (distance - along < 0.000001f) {
      return 0;
    }
    f32 height = sqrtf(distance * distance - along * along);
    if (scale.x - height < 0.000001f) {
      return 0;
    }
    f32 half = sqrtf(scale.x * scale.x - height * height);
    f32 nearStep = along - half;
    first.x = line.direction.x * nearStep;
    first.y = line.direction.y * nearStep;
    first.z = line.direction.z * nearStep;
    first += line.end;
    f32 farStep = along + half;
    second.x = line.direction.x * farStep;
    second.y = line.direction.y * farStep;
    second.z = line.direction.z * farStep;
    second += line.end;
    Vec3 startOffset = line.start - getPos();
    f32 startDistance = startOffset.x * startOffset.x + startOffset.y * startOffset.y + startOffset.z * startOffset.z;
    bool startInner = startDistance < scale.x * scale.x;
    Vec3 endOffset = line.end - getPos();
    f32 endDistance = endOffset.x * endOffset.x + endOffset.y * endOffset.y + endOffset.z * endOffset.z;
    bool endInner = endDistance < scale.x * scale.x;
    if (startInner && endInner) {
      return 0;
    }
    if (startInner && !endInner) {
      return 1;
    }
    if (!startInner && endInner) {
      first = second;
      return 1;
    }
    Vec3 firstStart = line.start - first;
    Vec3 firstEnd = line.end - first;
    return firstStart.x * firstEnd.x + firstStart.y * firstEnd.y + firstStart.z * firstEnd.z > 0.0f ? 0 : 2;
  }
  bool isCollide(const PrimBase &prim) const override {
    switch (prim.getType()) {
    case PRIM_CUBE:
      return prim.isCollide(*this);
    case PRIM_CYLINDER:
      return prim.isCollide(*this);
    case PRIM_SPHERE:
      return isCollideSphere(*this);
    }
    return false;
  }

  // __LINE__ must be 321 as in the original header: it is the line argument of the assert.
#line 319
  bool isCollideSphere(const PrimBase &prim) const {
    MM_ASSERT(prim.getType() == PRIM_SPHERE);
    const Vec3 &position = getPos();
    const Vec3 &otherPosition = prim.getPos();
    f32 dx = position.x - otherPosition.x;
    f32 dy = position.y - otherPosition.y;
    f32 dz = position.z - otherPosition.z;
    f32 distanceSq = dx * dx + dy * dy + dz * dz;
    f32 radius = scale.x + prim.scale.x;
    return distanceSq < radius * radius;
  }
#line 30
};

} // namespace mm
