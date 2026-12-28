#pragma once
#include <math.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md).
const f32 DEG_TO_RAD = 0.017453292f;
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md).
const f32 RAD_TO_DEG = 180.0f / 3.1415927f;

// value is a reference: ml::DrPixlMan::debugRenderLoupe (1.0.0: 0x710084957c) gives 479 instructions against 481 with it by value.
template <typename T> T clamp(const T &value, T mi, T ma) {
  // __LINE__ must be 819 as in the original header: it is the line argument of the assert.
  // clang-format off
#line 819
  MM_ASSERT(mi<=ma); // The game's assert string has no spaces.
  // clang-format on
  if (value < mi) {
    return mi;
  }

  return value > ma ? ma : value;
}

inline f32 clamp(const f32 &value, const f32 &mi, const f32 &ma) {
  // __LINE__ must be 819 as in the original header: it is the line argument of the assert.
  // clang-format off
#line 819
  MM_ASSERT(mi<=ma); // The game's assert string has no spaces.
  // clang-format on
  if (value < mi) {
    return mi;
  }

  return value > ma ? ma : value;
}

// Name from the assert string `mm::abs(det) > MM_FLOAT_EPSILON` of mm_mat44.h; the signature and the body are inferred. No game symbol (inlined). Used by
// ui::UIObjectOffsetPlugin::execute (0x71006e7b3c) on two s16 offsets: abs() of the C library and `value < 0 ? -value : value` give other code there.
template <typename T> T abs(T value) { return value >= 0 ? value : -value; }

template <typename T> const T &min(const T &a, const T &b) { return a < b ? a : b; }

template <typename T> const T &max(const T &a, const T &b) { return a < b ? b : a; }

template <typename T> void clampRef(T &value, const T &mi, const T &ma) {
  // __LINE__ must be 801 as in the original header: it is the line argument of the assert.
  // clang-format off
#line 801
  MM_ASSERT(mi<=ma); // The game's assert string has no spaces.
  // clang-format on
  if (value < mi) {
    value = mi;
  } else if (value > ma) {
    value = ma;
  }
}

// Inferred helper: a rate limited to the range 0 to 1; original name unknown. Users: the positions along a segment or a capsule axis in idcoli. It
// tests the upper limit after the lower one, without the else of clampRef; mm::clamp and mm::clampRef give other code there.
inline f32 unknown033(f32 rate) {
  if (rate < 0.0f) {
    rate = 0.0f;
  }
  if (rate > 1.0f) {
    rate = 1.0f;
  }
  return rate;
}

inline f32 fabs(f32 value) { return fabsf(value); }

inline f32 acos(f32 r) {
  // __LINE__ must be 546 as in the original header: it is the line argument of the assert.
#line 546
  MM_ASSERT(mm::fabs(r) < 1.001f);
  if (mm::fabs(r) >= 1.0f) {
    return r > 0.0f ? 0.0f : 3.1415927f;
  }
  return acosf(r);
}

inline f32 asin(f32 r) {
  // __LINE__ must be 581 as in the original header: it is the line argument of the assert.
#line 581
  MM_ASSERT(mm::fabs(r) < 1.001f);
  if (mm::fabs(r) >= 1.0f) {
    return r > 0.0f ? 1.5707964f : -1.5707964f;
  }
  return asinf(r);
}

// Inferred role: the angle between two unit vectors, in radians; original name unknown.
inline f32 unknown034(const Vec3 &a, const Vec3 &b) {
  f32 cosine = a.unknown005(b);
  clampRef(cosine, -1.0f, 1.0f);
  return acos(cosine);
}

__attribute__((always_inline)) inline void matrixToEuler(const Mat44 &matrix, Vec3 &euler) {
  // asin is the helper above (its assert is the __LINE__ 581 of the game).
  euler.x = mm::asin(-matrix.rows[2][1]);
  if (euler.x < 1.5707964f) {
    if (euler.x > -1.5707964f) {
      euler.z = atan2f(matrix.rows[0][1], matrix.rows[1][1]);
      euler.y = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
    } else {
      euler.z = -atan2f(matrix.rows[0][2], matrix.rows[0][0]);
      euler.y = 0.0f;
    }
  } else {
    euler.z = atan2f(matrix.rows[0][2], matrix.rows[0][0]);
    euler.y = 0.0f;
  }
}

__attribute__((always_inline)) inline Vec3 matrixToEuler(const Mat44 &matrix) {
  Vec3 euler;
  matrixToEuler(matrix, euler);
  return euler;
}

// Inferred helper: Euler angles of the rotation of a matrix, with the sign convention opposite to Mat44::setRotXYZ
// (the caller negates them); original name unknown. Evidence: inlined in gf::GfObjSetup::setInitialTransform and
// in the XFRM chunk of gmk::TGmkList::createGmk.
__attribute__((always_inline)) inline void unknown002(const Mat44 &matrix, Vec3 &euler) {
  euler.y = mm::asin(matrix.rows[0][2]);
  if (euler.y < 1.5707964f) {
    if (euler.y > -1.5707964f) {
      euler.z = atan2f(-matrix.rows[0][1], matrix.rows[0][0]);
      euler.x = atan2f(-matrix.rows[1][2], matrix.rows[2][2]);
    } else {
      euler.z = -atan2f(-matrix.rows[1][0], matrix.rows[2][0]);
      euler.x = 0.0f;
    }
  } else {
    euler.z = atan2f(matrix.rows[1][0], -matrix.rows[2][0]);
    euler.x = 0.0f;
  }
}

__attribute__((always_inline)) inline void quatToMatrix(Mat44 &matrix, const Quat &quat) {
  f32 x2 = quat.x + quat.x;
  f32 y2 = quat.y + quat.y;
  f32 z2 = quat.z + quat.z;
  f32 xx = quat.x * x2;
  f32 xy = quat.x * y2;
  f32 xz = quat.x * z2;
  f32 yy = quat.y * y2;
  f32 yz = quat.y * z2;
  f32 zz = quat.z * z2;
  f32 wx = x2 * quat.w;
  f32 wy = y2 * quat.w;
  f32 wz = quat.w * z2;
  matrix.rows[0][0] = 1.0f - (yy + zz);
  matrix.rows[0][1] = xy + wz;
  matrix.rows[0][2] = xz - wy;
  matrix.rows[1][0] = xy - wz;
  matrix.rows[1][1] = 1.0f - (xx + zz);
  matrix.rows[1][2] = yz + wx;
  matrix.rows[2][0] = xz + wy;
  matrix.rows[2][1] = yz - wx;
  matrix.rows[2][2] = 1.0f - (xx + yy);
}

// Inferred helper: Euler angles of a quaternion, computed directly; original name unknown. Evidence: the body of
// gf::util::getEulerRotateModel, inlined in gf::GfMenuModelView::addDriverObject, addBladeObject and addEnemyObject.
__attribute__((always_inline)) inline void unknown018(const Quat &quat, Vec3 &euler) {
  f32 x2 = quat.x + quat.x;
  f32 y2 = quat.y + quat.y;
  f32 z2 = quat.z + quat.z;
  f32 r = -(quat.x * z2 - y2 * quat.w);
  if (r >= 1.0f) {
    r = 1.0f;
  } else if (r <= -1.0f) {
    r = -1.0f;
  }
  euler.y = mm::asin(r);
  f32 xx = x2 * quat.x;
  f32 xy = y2 * quat.x;
  f32 zz = z2 * quat.z;
  f32 wz = z2 * quat.w;
  if (euler.y < 1.5707964f) {
    if (euler.y > -1.5707964f) {
      f32 yz = z2 * quat.y;
      f32 wx = x2 * quat.w;
      f32 yy = y2 * quat.y;
      euler.x = atan2f(wx + yz, 1.0f - (xx + yy));
      euler.z = atan2f(xy + wz, 1.0f - (zz + yy));
    } else {
      euler.x = -atan2f(xy - wz, 1.0f - (xx + zz));
      euler.z = 0.0f;
    }
  } else {
    euler.x = atan2f(xy - wz, 1.0f - (xx + zz));
    euler.z = 0.0f;
  }
}

// Inferred helper: the matrix of a quaternion as an affine matrix without translation; original name unknown.
// Evidence: anm::TransformUtil::calcMatrix (1.0.0: 0x710096310c).
inline void unknown001(Mat44 &matrix, const Quat &quat) {
  quatToMatrix(matrix, quat);
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][3] = 0.0f;
  matrix.rows[3][0] = 0.0f;
  matrix.rows[3][1] = 0.0f;
  matrix.rows[3][2] = 0.0f;
  matrix.rows[3][3] = 1.0f;
}

// Inferred helper: quaternion of the rotation of a matrix; original name unknown. Evidence: inlined in fw::PrimCapsule::setup
// (1.0.0: 0x7100197934), whose stack holds the four values and the pointers to the four components below the quaternion of
// the caller, in gf::GfFieldLodColiAnim::PosInfo::syncGfTransform (0x71002e2728), and in each of mm::Cube, mm::Cylinder and
// mm::Sphere (const Mat44 &) (0x710070b918, 0x710070bc28, 0x710070be8c), three callers in one unit: clang 3.9 leaves it out of line there.
// Internal linkage: the game inlines it into every caller.
__attribute__((always_inline)) static inline void unknown004(Quat &rotation, const Mat44 &matrix) {
  f32 values[4];
  values[0] = ((matrix.rows[0][0] - matrix.rows[1][1]) - matrix.rows[2][2]) + 1.0f;
  values[1] = ((matrix.rows[1][1] - matrix.rows[0][0]) - matrix.rows[2][2]) + 1.0f;
  values[2] = (-matrix.rows[0][0] - matrix.rows[1][1]) + matrix.rows[2][2] + 1.0f;
  values[3] = matrix.rows[0][0] + matrix.rows[1][1] + matrix.rows[2][2] + 1.0f;
  u32 largest = 0;
  if (values[1] > values[0]) {
    largest = 1;
  }
  if (values[2] > values[largest]) {
    largest = 2;
  }
  if (values[3] > values[largest]) {
    largest = 3;
  }
  if (values[largest] < 0.0f) {
    rotation = mm::Quat::identity;
  } else {
    f32 *components[4] = {&rotation.x, &rotation.y, &rotation.z, &rotation.w};
    f32 root = sqrtf(values[largest]);
    *components[largest] = root * 0.5f;
    f32 scale = 0.25f / (root * 0.5f);
    switch (largest) {
    case 0:
      rotation.y = scale * (matrix.rows[0][1] + matrix.rows[1][0]);
      rotation.z = scale * (matrix.rows[2][0] + matrix.rows[0][2]);
      rotation.w = scale * (matrix.rows[1][2] - matrix.rows[2][1]);
      break;
    case 1:
      rotation.x = scale * (matrix.rows[0][1] + matrix.rows[1][0]);
      rotation.z = scale * (matrix.rows[1][2] + matrix.rows[2][1]);
      rotation.w = scale * (matrix.rows[2][0] - matrix.rows[0][2]);
      break;
    case 2:
      rotation.x = scale * (matrix.rows[2][0] + matrix.rows[0][2]);
      rotation.y = scale * (matrix.rows[1][2] + matrix.rows[2][1]);
      rotation.w = scale * (matrix.rows[0][1] - matrix.rows[1][0]);
      break;
    case 3:
      rotation.x = scale * (matrix.rows[1][2] - matrix.rows[2][1]);
      rotation.y = scale * (matrix.rows[2][0] - matrix.rows[0][2]);
      rotation.z = scale * (matrix.rows[0][1] - matrix.rows[1][0]);
      break;
    }
  }
}

// Inferred helper: the value form of unknown004, as the two forms of quatToEuler; original name unknown. Evidence: fw::CameraLayer::update (1.0.0: 0x7100155d5c, 1245 instructions; with
// `return rotation;` it has 1216), the skd importer and ml::ScnDebugManipuRot::checkMouseButtonDown, which all copy the quaternion once more.
__attribute__((always_inline)) static inline Quat unknown004(const Mat44 &matrix) {
  Quat rotation;
  unknown004(rotation, matrix);
  return Quat(rotation);
}

__attribute__((always_inline)) inline void quatToEuler(const Quat &quat, Vec3 &euler) {
  Mat44 matrix;
  quatToMatrix(matrix, quat);
  matrixToEuler(matrix, euler);
}

__attribute__((always_inline)) inline Vec3 quatToEuler(const Quat &quat) {
  Vec3 euler;
  quatToEuler(quat, euler);
  return euler;
}

inline bool isFinite(f32 r) { return isValidFloat(r); }

// Inferred helper: wraps an angle in radians into [-pi, pi]; original name unknown.
// Evidence: inlined in gf::GfFieldLookIk::isCondMatched, with the assertion "mm::isFinite(r)" of mm_math.h line 1014.
inline f32 unknown003(f32 r) {
  // __LINE__ must be 1014 as in the original header: it is the line argument of the assert.
#line 1014
  MM_ASSERT(mm::isFinite(r));
  if (fabsf(r) > 6.2831855f) {
    r = r - static_cast<int>(r / 6.2831855f) * 6.2831855f;
  }
  if (r > 3.1415927f) {
    r = r - 6.2831855f;
  } else if (r < -3.1415927f) {
    r = r + 6.2831855f;
  }
  return r;
}

// Inferred helper: brings an angle within half a turn of base by whole turns; original name unknown. Users: CharaSetTar, CharaTarUtil::calcTarget
// and calcWeight and CharaEvaPlayer::update. The base is a reference: by value CharaEvaPlayer::update loads it before the constant.
inline void unknown028(f32 &angle, const f32 &base = 0.0f) {
  while (angle < base - 3.1415927f) {
    angle += 6.2831855f;
  }
  while (base + 3.1415927f < angle) {
    angle -= 6.2831855f;
  }
}

// Inferred helper: unknown028 by value, for CharaWalkPos::update (0x71000cd2bc); original name unknown.
inline f32 unknown032(f32 angle, f32 base) {
  unknown028(angle, base);
  return angle;
}

// Inferred helper: vector rotated by the upper 3x3 of a matrix (each component sums vector.x * row 0, vector.y * row 1, vector.z * row 2
// of its column), without the translation row; original name unknown. Users: DebDraw::renderRealSphere (1.0.0: 0x710070a108, 101
// instructions, no call: the game inlines it), both loops of DebDraw::renderCapsule (0x710070b27c and 0x710070b388, no call either), the
// arrow end of the Mat44 overloads of DebDraw::renderArrowAxis, renderArrowAxisX, Y and Z (0x710071cb14, 0x710071d67c: inlined into each
// isCube arm; written out the transform is hoisted above the branch, 278 against 298 instructions in renderArrowAxisX) and the sphere and
// capsule arms of gmk::AGmkBase::getPositionInShape (0x71005e2058; written out in the sphere arm, 11 of 264 rows differ).
// Forms tried without the helper in renderRealSphere: the rotated point in a local `mm::Vec3 point` before `add(...)` gives 101
// instructions too, but the game's load of the virtual `add` (ldr x24, [x8, #0x70]) before the sinf/cosf calls becomes a load after them
// (blr x8 against blr x24) and the registers differ; the three sums written inside the arguments of `add`, each repeating
// sinf(angle) * radius, give 114 instructions. renderCapsule matches (196 instructions) with the helper and with the sums written out in
// both loops, so the helper is the form (decision 2026-11-14 #31, P4). DebDraw::renderCircle(const Mat44 &) (0x7100706f44) rotates a
// circle point the same way and adds the translation row: it is Mat44::unknown023, not this helper plus a
// separate `+ Vec3(row 3)` (that form gives the same 89 instructions with the translation adds in the other operand order).
inline Vec3 unknown019(const Mat44 &rotation, const Vec3 &vector) { return rotation.unknown026(vector); }

// Inferred role: unknown019 into result, which the game stores z first as in Mat44::unknown031 (ml::DrCalcViewWork, ml::ScnCamUtil, ml::DrLightObjDir::setMat); original name unknown.
inline void unknown029(Vec3 &result, const Mat44 &rotation, const Vec3 &vector) {
  Vec3 value = rotation.unknown026(vector);
  result.z = value.z;
  result.x = value.x;
  result.y = value.y;
}

// Inferred helper: shortest rotation from the unit vector from to the unit vector to (a half turn about Y when they are
// opposite); original name unknown. Evidence: the same inlined body in fw::PrimCapsule::getRot (0x7100197c14, from unitY),
// btl::BattleCharacter::SetWarpPostureByDir (0x7100025f20, from unitZ) and the shake camera CalcShift (0x7100085940, block at
// 0x7100085bd4-0x7100085c5c, from unitZ). It is not anm::TransformUtil::calcShortestRotation, a different acos-based function.
inline void unknown005(Quat &rotation, const Vec3 &from, const Vec3 &to) {
  f32 dot = from.unknown005(to);
  if (!(dot < -0.9999f)) {
    Vec3 axis;
    axis.unknown004(from, to);
    f32 value = dot + 1.0f;
    value = value + value;
    f32 length = sqrtf(value);
    f32 scale = 1.0f / length;
    rotation.x = axis.x * scale;
    rotation.y = axis.y * scale;
    rotation.z = axis.z * scale;
    rotation.w = length * 0.5f;
  } else {
    rotation.x = 0.0f;
    rotation.y = 1.0f;
    rotation.z = 0.0f;
    rotation.w = 0.0f;
  }
}

} // namespace mm
