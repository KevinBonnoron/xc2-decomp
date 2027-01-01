#pragma once
#include "mm/mm_std_base.h"
#include <math.h>
#include <string.h>

#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

#define MM_MAT_ALIGN 16

namespace mm {

struct alignas(16) Mat44 {
  static const Mat44 identity; // Name from the game symbol _ZN2mm5Mat448identityE; also in torna and xc1de.

  Mat44() {}

  Mat44(f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23, f32 m30, f32 m31, f32 m32, f32 m33) {
    rows[0][0] = m00;
    rows[0][1] = m01;
    rows[0][2] = m02;
    rows[0][3] = m03;
    rows[1][0] = m10;
    rows[1][1] = m11;
    rows[1][2] = m12;
    rows[1][3] = m13;
    rows[2][0] = m20;
    rows[2][1] = m21;
    rows[2][2] = m22;
    rows[2][3] = m23;
    rows[3][0] = m30;
    rows[3][1] = m31;
    rows[3][2] = m32;
    rows[3][3] = m33;
  }

  // Inferred operators (with the constructor above): the element-wise arithmetic of DrPixlPostObjCubeMapMultiIBL::generateSH2 (1.0.0: 0x71008b9c58).
  Mat44 operator*(f32 scale) const {
    return Mat44(rows[0][0] * scale,
                 rows[0][1] * scale,
                 rows[0][2] * scale,
                 rows[0][3] * scale,
                 rows[1][0] * scale,
                 rows[1][1] * scale,
                 rows[1][2] * scale,
                 rows[1][3] * scale,
                 rows[2][0] * scale,
                 rows[2][1] * scale,
                 rows[2][2] * scale,
                 rows[2][3] * scale,
                 rows[3][0] * scale,
                 rows[3][1] * scale,
                 rows[3][2] * scale,
                 rows[3][3] * scale);
  }
  Mat44 operator+(const Mat44 &matrix) const {
    Mat44 result;
    for (int i = 0; i < 16; i++) {
      result.unknown00[i] = unknown00[i] + matrix.unknown00[i];
    }
    return result;
  }
  Mat44 &operator+=(const Mat44 &matrix) {
    for (int i = 0; i < 16; i++) {
      unknown00[i] = unknown00[i] + matrix.unknown00[i];
    }
    return *this;
  }

  // Inferred role: any element is not a valid float, as Vec3::isError; name from the assertion text "!outMtx.isError()".
  __attribute__((always_inline)) bool isError() const {
    return !isValidFloat(unknown00[0]) || !isValidFloat(unknown00[1]) || !isValidFloat(unknown00[2]) || !isValidFloat(unknown00[3]) || !isValidFloat(unknown00[4]) || !isValidFloat(unknown00[5]) ||
           !isValidFloat(unknown00[6]) || !isValidFloat(unknown00[7]) || !isValidFloat(unknown00[8]) || !isValidFloat(unknown00[9]) || !isValidFloat(unknown00[10]) || !isValidFloat(unknown00[11]) ||
           !isValidFloat(unknown00[12]) || !isValidFloat(unknown00[13]) || !isValidFloat(unknown00[14]) || !isValidFloat(unknown00[15]);
  }

  void setRotXYZ(const Vec3 &rot) {
    f32 sinX = sinf(rot.x);
    f32 cosX = cosf(rot.x);
    f32 sinY = sinf(rot.y);
    f32 cosY = cosf(rot.y);
    f32 sinZ = sinf(rot.z);
    f32 cosZ = cosf(rot.z);
    rows[0][0] = cosY * cosZ;
    rows[0][1] = cosY * sinZ;
    rows[0][2] = -sinY;
    rows[0][3] = 0.0f;
    rows[1][0] = sinX * sinY * cosZ - cosX * sinZ;
    rows[1][1] = sinX * sinY * sinZ + cosX * cosZ;
    rows[1][2] = sinX * cosY;
    rows[1][3] = 0.0f;
    rows[2][0] = cosX * sinY * cosZ + sinX * sinZ;
    rows[2][1] = cosX * sinY * sinZ - sinX * cosZ;
    rows[2][2] = cosX * cosY;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: setRotXYZ with the fourth column written last; original name unknown. Evidence: the store grouping of ml::DrLightObjDir::setDir inlined with a constant
  // direction in ml::DrLightMan::DrLightMan (1.0.0: 0x71007e76c4).
  void unknown024(const Vec3 &rot) {
    f32 sinX = sinf(rot.x);
    f32 cosX = cosf(rot.x);
    f32 sinY = sinf(rot.y);
    f32 cosY = cosf(rot.y);
    f32 sinZ = sinf(rot.z);
    f32 cosZ = cosf(rot.z);
    rows[0][0] = cosY * cosZ;
    rows[0][1] = cosY * sinZ;
    rows[0][2] = -sinY;
    rows[1][0] = sinX * sinY * cosZ - cosX * sinZ;
    rows[1][1] = sinX * sinY * sinZ + cosX * cosZ;
    rows[1][2] = sinX * cosY;
    rows[2][0] = cosX * sinY * cosZ + sinX * sinZ;
    rows[2][1] = cosX * sinY * sinZ - sinX * cosZ;
    rows[2][2] = cosX * cosY;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][3] = 0.0f;
    rows[3][3] = 1.0f;
  }

  void setRotY(f32 rotY) {
    f32 sinY = sinf(rotY);
    f32 cosY = cosf(rotY);
    f32 negSin = -sinY;
    rows[0][0] = cosY;
    rows[0][1] = 0.0f;
    rows[0][2] = negSin;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = 1.0f;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = sinY;
    rows[2][1] = 0.0f;
    rows[2][2] = cosY;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: rotation about X, the counterpart of setRotY (sin at [1][2], -sin at [2][1]); original name unknown.
  // Evidence: the pitch matrix of ml::DrCalcViewWork::begin (1.0.0: 0x71008aa6a4).
  void unknown016(f32 rotX) {
    f32 sinX = sinf(rotX);
    f32 cosX = cosf(rotX);
    f32 negSin = -sinX;
    rows[0][0] = 1.0f;
    rows[0][1] = 0.0f;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = cosX;
    rows[1][2] = sinX;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = negSin;
    rows[2][2] = cosX;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: rotation about Z, the counterpart of setRotY (sin at [0][1], -sin at [1][0]); original name unknown.
  // Evidence: the yaw matrix of ml::DrCalcViewWork::begin (1.0.0: 0x71008aa6a4).
  void unknown017(f32 rotZ) {
    f32 sinZ = sinf(rotZ);
    f32 cosZ = cosf(rotZ);
    f32 negSin = -sinZ;
    rows[0][0] = cosZ;
    rows[0][1] = sinZ;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = negSin;
    rows[1][1] = cosZ;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = 0.0f;
    rows[2][2] = 1.0f;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helpers: rotation matrix of Euler angles as the product of the single-axis rotations in the order named (Y, Z, X; X, Z, Y; Y, X, Z; Z, Y, X), the first product formed before the
  // third rotation is built; original names unknown. Evidence: the four product cases of event::CamEvaPlayer::getCamLook_roll (1.0.0: 0x71000ae044), whose rotation is read as a whole before
  // the first sinf.
  __attribute__((always_inline)) void unknown018(Vec3 rotation) {
    Mat44 rotY;
    rotY.setRotY(rotation.y);
    Mat44 rotZ;
    rotZ.unknown017(rotation.z);
    *this = rotY * rotZ;
    Mat44 rotX;
    rotX.unknown016(rotation.x);
    *this = *this * rotX;
  }

  __attribute__((always_inline)) void unknown019(Vec3 rotation) {
    Mat44 rotX;
    rotX.unknown016(rotation.x);
    Mat44 rotZ;
    rotZ.unknown017(rotation.z);
    *this = rotX * rotZ;
    Mat44 rotY;
    rotY.setRotY(rotation.y);
    *this = *this * rotY;
  }

  __attribute__((always_inline)) void unknown020(Vec3 rotation) {
    Mat44 rotY;
    rotY.setRotY(rotation.y);
    Mat44 rotX;
    rotX.unknown016(rotation.x);
    *this = rotY * rotX;
    Mat44 rotZ;
    rotZ.unknown017(rotation.z);
    *this = *this * rotZ;
  }

  __attribute__((always_inline)) void unknown021(const Vec3 &rotation) {
    Mat44 rotZ;
    rotZ.unknown017(rotation.z);
    Mat44 rotY;
    rotY.setRotY(rotation.y);
    *this = rotZ * rotY;
    Mat44 rotX;
    rotX.unknown016(rotation.x);
    *this = *this * rotX;
  }

  // Inferred helper: perspective projection of a vertical fov (radians), aspect, near and far clip; original name unknown. Evidence: the projection of ml::DrCalcViewWork::begin (1.0.0:
  // 0x71008aa6a4), where the game computes the address of unknown180 (`add x21, x19, #384`) before the second tanf, as the argument of an inlined call, and loads fov, aspect, near and far as
  // its arguments; ml::ScnCamUtil::getPerspective (0x7100743494) is the same formula with the values read from the camera. The body written out in begin gives 3260 instructions against 3248
  // (first difference at 0x71008aaa4c); a function local to dr_calc_view_work.cpp with the same body matches too.
  void unknown022(f32 fov, f32 aspect, f32 nearClip, f32 farClip) {
    f32 inverseTan = 1.0f / tanf(fov * 0.5f);
    f32 scaleX = inverseTan / aspect;
    f32 depthScale = -(nearClip + farClip) / (farClip - nearClip);
    f32 depthOffset = (nearClip * -2.0f * farClip) / (farClip - nearClip);
    rows[0][0] = scaleX;
    rows[0][1] = 0.0f;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = inverseTan;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = 0.0f;
    rows[2][2] = depthScale;
    rows[2][3] = -1.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = depthOffset;
    rows[3][3] = 0.0f;
  }

  void setTrans(const Vec3 &pos) {
    rows[3][0] = pos.x;
    rows[3][1] = pos.y;
    rows[3][2] = pos.z;
  }

  // Inferred helper: adds a vector to the translation row; original name unknown. Evidence: event::FormManager::replace(u32, const mm::Vec3 &, f32) (1.0.0: 0x71000e0f30) adds the position
  // to the zero translation of the rotation; the vector is taken by value (by reference the standalone function has 45 instructions against 43).
  void unknown025(Vec3 translation) {
    rows[3][0] += translation.x;
    rows[3][1] += translation.y;
    rows[3][2] += translation.z;
  }

  // Inferred helper: view matrix looking from position to target, rolled about the view direction; original name unknown.
  // fw::Camera::updateViewMatrix (0x71001554ac) and fw::Camera::setLookAt call it; a plain member stays out of line (6 instructions against 177).
  __attribute__((always_inline)) void unknown030(const Vec3 &position, const Vec3 &target, f32 roll) {
    Vec3 direction = position - target;
    if (direction.unknown010()) {
      rows[0][0] = 1.0f;
      rows[1][0] = 0.0f;
      rows[2][0] = 0.0f;
      rows[3][0] = -position.x;
      rows[0][1] = 0.0f;
      rows[1][1] = 0.0f;
      rows[0][2] = 0.0f;
      rows[2][2] = 0.0f;
      if (direction.y <= 0.0f) {
        rows[2][1] = 1.0f;
        rows[3][1] = -position.z;
        rows[1][2] = -1.0f;
        rows[3][2] = position.y;
      } else {
        rows[2][1] = -1.0f;
        rows[3][1] = position.z;
        rows[1][2] = 1.0f;
        rows[3][2] = -position.y;
      }
    } else {
      Vec3 front = direction;
      front.unknown001();
      Vec3 right(direction.z, 0.0f, -direction.x);
      right.unknown001();
      Vec3 up;
      up.unknown004(front, right);
      f32 sin = sinf(roll);
      f32 cos = cosf(roll);
      const Vec3 side(up.x * sin + right.x * cos, up.y * sin, up.z * sin + right.z * cos);
      up = Vec3(up.x * cos - right.x * sin, up.y * cos, cos * up.z - sin * right.z);
      rows[0][0] = side.x;
      rows[1][0] = side.y;
      rows[2][0] = side.z;
      rows[3][0] = -(rows[0][0] * position.x + rows[1][0] * position.y + rows[2][0] * position.z);
      rows[0][1] = up.x;
      rows[1][1] = up.y;
      rows[2][1] = up.z;
      rows[3][1] = -(rows[0][1] * position.x + rows[1][1] * position.y + rows[2][1] * position.z);
      rows[0][2] = front.x;
      rows[1][2] = front.y;
      rows[2][2] = front.z;
      rows[3][2] = -(rows[0][2] * position.x + rows[1][2] * position.y + rows[2][2] * position.z);
    }
    rows[0][3] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][3] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: view matrix of three orthonormal axes (the columns) seen from position; original name unknown. Users: ml::DrPixlPostObj::getLightMatrix and
  // ml::DrPixlShadowObj::getLightMatrix.
  void unknown027(const Vec3 &axisX, const Vec3 &axisY, const Vec3 &axisZ, const Vec3 &position) {
    rows[0][0] = axisX.x;
    rows[0][1] = axisY.x;
    rows[0][2] = axisZ.x;
    rows[0][3] = 0.0f;
    rows[1][0] = axisX.y;
    rows[1][1] = axisY.y;
    rows[1][2] = axisZ.y;
    rows[1][3] = 0.0f;
    rows[2][0] = axisX.z;
    rows[2][1] = axisY.z;
    rows[2][2] = axisZ.z;
    rows[2][3] = 0.0f;
    rows[3][0] = -axisX.unknown005(position);
    rows[3][1] = -axisY.unknown005(position);
    rows[3][2] = -axisZ.unknown005(position);
    rows[3][3] = 1.0f;
  }

  // Inferred helper: identity rotation with the given translation; original name unknown.
  void unknown007(Vec3 pos) {
    rows[0][0] = 1.0f;
    rows[0][1] = 0.0f;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = 1.0f;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = 0.0f;
    rows[2][2] = 1.0f;
    rows[2][3] = 0.0f;
    rows[3][0] = pos.x;
    rows[3][1] = pos.y;
    rows[3][2] = pos.z;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: the translation matrix of a point, returned by value; original name unknown.
  static Mat44 unknown036(const Vec3 &position) {
    Mat44 matrix;
    matrix.unknown007(position);
    return matrix;
  }

  // Inferred helper: scale matrix (the three scales on the diagonal, no translation); original name unknown.
  // Evidence: the first stores of anm::TransformUtil::calcMatrix (1.0.0: 0x710096310c) and of mm::PrimBase::getMat (0x710073b690), where the vector is taken by value.
  void unknown010(f32 scaleX, f32 scaleY, f32 scaleZ) { unknown010(Vec3(scaleX, scaleY, scaleZ)); }
  void unknown010(Vec3 scale) {
    rows[0][0] = scale.x;
    rows[0][1] = 0.0f;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = scale.y;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = 0.0f;
    rows[2][2] = scale.z;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: rotation matrix of Euler angles, the 3x3 part written before the cleared last column and
  // row; original name unknown. Evidence: event::EffectCtrl::update and gmk::GmkDmgEffect::applyEffectParam.
  void unknown011(Vec3 rotation) {
    f32 sinX = sinf(rotation.x);
    f32 cosX = cosf(rotation.x);
    f32 sinY = sinf(rotation.y);
    f32 cosY = cosf(rotation.y);
    f32 sinZ = sinf(rotation.z);
    f32 cosZ = cosf(rotation.z);
    rows[0][0] = cosY * cosZ;
    rows[0][1] = cosY * sinZ;
    rows[0][2] = -sinY;
    rows[1][0] = sinX * sinY * cosZ - cosX * sinZ;
    rows[1][1] = sinX * sinY * sinZ + cosX * cosZ;
    rows[1][2] = sinX * cosY;
    rows[2][0] = cosX * sinY * cosZ + sinX * sinZ;
    rows[2][1] = cosX * sinY * sinZ - sinX * cosZ;
    rows[2][2] = cosX * cosY;
    rows[0][3] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred helper: rotation matrix of Euler angles written column by column (the three axes of the 3x3 part, then the
  // cleared last column and row); original name unknown. Evidence: event::CamFree::getViewInvertMatrix (1.0.0: 0x71000b09d0)
  // and event::ObjectEffect::OnBouRender/OnManiRender (0x71001178a0, 0x7100118988). Written row by row the
  // instructions are scheduled differently (measured in getViewInvertMatrix). The terms of rows[1][2] in this order give the schedule of the three callers in event::CamFree.
  void unknown015(Vec3 rotation) {
    f32 sinX = sinf(rotation.x);
    f32 cosX = cosf(rotation.x);
    f32 sinY = sinf(rotation.y);
    f32 cosY = cosf(rotation.y);
    f32 sinZ = sinf(rotation.z);
    f32 cosZ = cosf(rotation.z);
    rows[0][0] = sinX * sinY * sinZ + cosY * cosZ;
    rows[1][0] = sinX * sinY * cosZ - cosY * sinZ;
    rows[2][0] = cosX * sinY;
    rows[0][1] = cosX * sinZ;
    rows[1][1] = cosX * cosZ;
    rows[2][1] = -sinX;
    rows[0][2] = sinX * cosY * sinZ - sinY * cosZ;
    rows[1][2] = sinX * cosY * cosZ + sinY * sinZ;
    rows[2][2] = cosX * cosY;
    rows[0][3] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][3] = 0.0f;
    rows[3][0] = 0.0f;
    rows[3][1] = 0.0f;
    rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
  }

  // Inferred role: the sixteen sums of the product a * b into this; original name unknown. A macro, not a call: the aliasing product has the sums in its own arm, and one more level of inlining there
  // leaves three debug values which stop MergedLoadStoreMotion before the second load (ml::DrCalcClipWorkViewPoli::setMatrix, 1.0.0: 0x71008a8cec, 756 instructions against 753).
#define MM_MAT44_MUL(a, b)                                                                                                                                                                             \
  rows[0][0] = a.rows[0][0] * b.rows[0][0] + a.rows[0][1] * b.rows[1][0] + a.rows[0][2] * b.rows[2][0] + a.rows[0][3] * b.rows[3][0];                                                                  \
  rows[0][1] = a.rows[0][0] * b.rows[0][1] + a.rows[0][1] * b.rows[1][1] + a.rows[0][2] * b.rows[2][1] + a.rows[0][3] * b.rows[3][1];                                                                  \
  rows[0][2] = a.rows[0][0] * b.rows[0][2] + a.rows[0][1] * b.rows[1][2] + a.rows[0][2] * b.rows[2][2] + a.rows[0][3] * b.rows[3][2];                                                                  \
  rows[0][3] = a.rows[0][0] * b.rows[0][3] + a.rows[0][1] * b.rows[1][3] + a.rows[0][2] * b.rows[2][3] + a.rows[0][3] * b.rows[3][3];                                                                  \
  rows[1][0] = b.rows[0][0] * a.rows[1][0] + b.rows[1][0] * a.rows[1][1] + b.rows[2][0] * a.rows[1][2] + b.rows[3][0] * a.rows[1][3];                                                                  \
  rows[1][1] = b.rows[0][1] * a.rows[1][0] + b.rows[1][1] * a.rows[1][1] + b.rows[2][1] * a.rows[1][2] + b.rows[3][1] * a.rows[1][3];                                                                  \
  rows[1][2] = b.rows[0][2] * a.rows[1][0] + b.rows[1][2] * a.rows[1][1] + b.rows[2][2] * a.rows[1][2] + b.rows[3][2] * a.rows[1][3];                                                                  \
  rows[1][3] = b.rows[0][3] * a.rows[1][0] + b.rows[1][3] * a.rows[1][1] + b.rows[2][3] * a.rows[1][2] + b.rows[3][3] * a.rows[1][3];                                                                  \
  rows[2][0] = b.rows[0][0] * a.rows[2][0] + a.rows[2][1] * b.rows[1][0] + a.rows[2][2] * b.rows[2][0] + a.rows[2][3] * b.rows[3][0];                                                                  \
  rows[2][1] = b.rows[0][1] * a.rows[2][0] + b.rows[1][1] * a.rows[2][1] + b.rows[2][1] * a.rows[2][2] + b.rows[3][1] * a.rows[2][3];                                                                  \
  rows[2][2] = b.rows[0][2] * a.rows[2][0] + b.rows[1][2] * a.rows[2][1] + b.rows[2][2] * a.rows[2][2] + b.rows[3][2] * a.rows[2][3];                                                                  \
  rows[2][3] = b.rows[0][3] * a.rows[2][0] + b.rows[1][3] * a.rows[2][1] + b.rows[2][3] * a.rows[2][2] + b.rows[3][3] * a.rows[2][3];                                                                  \
  rows[3][0] = a.rows[3][0] * b.rows[0][0] + b.rows[1][0] * a.rows[3][1] + b.rows[2][0] * a.rows[3][2] + b.rows[3][0] * a.rows[3][3];                                                                  \
  rows[3][1] = b.rows[0][1] * a.rows[3][0] + b.rows[1][1] * a.rows[3][1] + b.rows[2][1] * a.rows[3][2] + b.rows[3][1] * a.rows[3][3];                                                                  \
  rows[3][2] = b.rows[0][2] * a.rows[3][0] + b.rows[1][2] * a.rows[3][1] + b.rows[2][2] * a.rows[3][2] + b.rows[3][2] * a.rows[3][3];                                                                  \
  rows[3][3] = b.rows[0][3] * a.rows[3][0] + b.rows[1][3] * a.rows[3][1] + b.rows[2][3] * a.rows[3][2] + b.rows[3][3] * a.rows[3][3]

  // Inferred from AttachActorBase::get{Mtp,Efp,Bone}MatGlobal
  // (1.0.0: 0x710009e7b8, 0x710009ed2c, 0x710009f2a0).
  // Product order: local * attachment transform; original helper names unknown.
  // Inferred helper: matrix product with a destination distinct from both inputs.
  // Keep the scalar operand order: it affects Clang's generated instructions.
  __attribute__((always_inline)) void unknown001(const Mat44 &__restrict a, const Mat44 &b) { MM_MAT44_MUL(a, b); }

  // Inferred helper: matrix product allowing an aliased destination; original name unknown.
  __attribute__((always_inline)) Mat44 &unknown002(const Mat44 &a, const Mat44 &b) {
    if (this == &a || this == &b) {
      Mat44 result;
      result.unknown001(a, b);
      *this = result;
    } else {
      MM_MAT44_MUL(a, b);
    }
    return *this;
  }

#undef MM_MAT44_MUL

  __attribute__((always_inline)) Mat44 operator*(const Mat44 &matrix) const {
    Mat44 result;
    return result.unknown002(*this, matrix);
  }

  // Inferred helper: product a * b with the left operand first in every term; original name unknown.
  // Evidence: the parent matrix product of LayerObj::applyBegin (1.0.0: 0x71008fd360, 498 matching instructions).
  __attribute__((always_inline)) void unknown008(const Mat44 &a, const Mat44 &b) {
    rows[0][0] = a.rows[0][0] * b.rows[0][0] + a.rows[0][1] * b.rows[1][0] + a.rows[0][2] * b.rows[2][0] + a.rows[0][3] * b.rows[3][0];
    rows[0][1] = a.rows[0][0] * b.rows[0][1] + a.rows[0][1] * b.rows[1][1] + a.rows[0][2] * b.rows[2][1] + a.rows[0][3] * b.rows[3][1];
    rows[0][2] = a.rows[0][0] * b.rows[0][2] + a.rows[0][1] * b.rows[1][2] + a.rows[0][2] * b.rows[2][2] + a.rows[0][3] * b.rows[3][2];
    rows[0][3] = a.rows[0][0] * b.rows[0][3] + a.rows[0][1] * b.rows[1][3] + a.rows[0][2] * b.rows[2][3] + a.rows[0][3] * b.rows[3][3];
    rows[1][0] = a.rows[1][0] * b.rows[0][0] + a.rows[1][1] * b.rows[1][0] + a.rows[1][2] * b.rows[2][0] + a.rows[1][3] * b.rows[3][0];
    rows[1][1] = a.rows[1][0] * b.rows[0][1] + a.rows[1][1] * b.rows[1][1] + a.rows[1][2] * b.rows[2][1] + a.rows[1][3] * b.rows[3][1];
    rows[1][2] = a.rows[1][0] * b.rows[0][2] + a.rows[1][1] * b.rows[1][2] + a.rows[1][2] * b.rows[2][2] + a.rows[1][3] * b.rows[3][2];
    rows[1][3] = a.rows[1][0] * b.rows[0][3] + a.rows[1][1] * b.rows[1][3] + a.rows[1][2] * b.rows[2][3] + a.rows[1][3] * b.rows[3][3];
    rows[2][0] = a.rows[2][0] * b.rows[0][0] + a.rows[2][1] * b.rows[1][0] + a.rows[2][2] * b.rows[2][0] + a.rows[2][3] * b.rows[3][0];
    rows[2][1] = a.rows[2][0] * b.rows[0][1] + a.rows[2][1] * b.rows[1][1] + a.rows[2][2] * b.rows[2][1] + a.rows[2][3] * b.rows[3][1];
    rows[2][2] = a.rows[2][0] * b.rows[0][2] + a.rows[2][1] * b.rows[1][2] + a.rows[2][2] * b.rows[2][2] + a.rows[2][3] * b.rows[3][2];
    rows[2][3] = a.rows[2][0] * b.rows[0][3] + a.rows[2][1] * b.rows[1][3] + a.rows[2][2] * b.rows[2][3] + a.rows[2][3] * b.rows[3][3];
    rows[3][0] = a.rows[3][0] * b.rows[0][0] + a.rows[3][1] * b.rows[1][0] + a.rows[3][2] * b.rows[2][0] + a.rows[3][3] * b.rows[3][0];
    rows[3][1] = a.rows[3][0] * b.rows[0][1] + a.rows[3][1] * b.rows[1][1] + a.rows[3][2] * b.rows[2][1] + a.rows[3][3] * b.rows[3][1];
    rows[3][2] = a.rows[3][0] * b.rows[0][2] + a.rows[3][1] * b.rows[1][2] + a.rows[3][2] * b.rows[2][2] + a.rows[3][3] * b.rows[3][2];
    rows[3][3] = a.rows[3][0] * b.rows[0][3] + a.rows[3][1] * b.rows[1][3] + a.rows[3][2] * b.rows[2][3] + a.rows[3][3] * b.rows[3][3];
  }

  // Inferred helper: product a * b allowing an aliased destination, compared with the operand on the left; original name unknown.
  __attribute__((always_inline)) Mat44 &unknown009(const Mat44 &a, const Mat44 &b) {
    if (&a == this || &b == this) {
      Mat44 result;
      result.unknown008(a, b);
      *this = result;
    } else {
      unknown008(a, b);
    }
    return *this;
  }

  // Inferred adjugate/determinant inverse; original helper name unknown.
  // Matches AttachActorCS/Gf::getEfpMat (646 instructions) and getBoneMat
  // (688 instructions) in 1.0.0. Build the signed first column before the
  // determinant check, then normalize only after computing all cofactors.
  __attribute__((always_inline)) Mat44 unknown003() const {
    const auto &m = rows;
    Mat44 result;
    result.rows[0][0] = unknown005(m[1][1], m[2][1], m[3][1], m[1][2], m[2][2], m[3][2], m[1][3], m[2][3], m[3][3]);
    result.rows[1][0] = -unknown005(m[1][0], m[2][0], m[3][0], m[1][2], m[2][2], m[3][2], m[1][3], m[2][3], m[3][3]);
    result.rows[2][0] = unknown005(m[1][0], m[2][0], m[3][0], m[1][1], m[2][1], m[3][1], m[1][3], m[2][3], m[3][3]);
    result.rows[3][0] = -unknown005(m[1][0], m[2][0], m[3][0], m[1][1], m[2][1], m[3][1], m[1][2], m[2][2], m[3][2]);
    f32 det = m[0][0] * result.rows[0][0] + m[0][1] * result.rows[1][0] + m[0][2] * result.rows[2][0] + m[0][3] * result.rows[3][0];
    if (!(fabsf(det) > 1.0e-6f)) {
      MMStdBase::mmAssert("mm::abs(det) > MM_FLOAT_EPSILON", __FILE__, 2993);
    }
    result.rows[0][1] = -unknown005(m[0][1], m[2][1], m[3][1], m[0][2], m[2][2], m[3][2], m[0][3], m[2][3], m[3][3]);
    result.rows[0][2] = unknown005(m[0][1], m[1][1], m[3][1], m[0][2], m[1][2], m[3][2], m[0][3], m[1][3], m[3][3]);
    result.rows[0][3] = -unknown005(m[0][1], m[1][1], m[2][1], m[0][2], m[1][2], m[2][2], m[0][3], m[1][3], m[2][3]);
    result.rows[1][1] = unknown005(m[0][0], m[2][0], m[3][0], m[0][2], m[2][2], m[3][2], m[0][3], m[2][3], m[3][3]);
    result.rows[1][2] = -unknown005(m[0][0], m[1][0], m[3][0], m[0][2], m[1][2], m[3][2], m[0][3], m[1][3], m[3][3]);
    result.rows[1][3] = unknown005(m[0][0], m[1][0], m[2][0], m[0][2], m[1][2], m[2][2], m[0][3], m[1][3], m[2][3]);
    result.rows[2][1] = -unknown005(m[0][0], m[2][0], m[3][0], m[0][1], m[2][1], m[3][1], m[0][3], m[2][3], m[3][3]);
    result.rows[2][2] = unknown005(m[0][0], m[1][0], m[3][0], m[0][1], m[1][1], m[3][1], m[0][3], m[1][3], m[3][3]);
    result.rows[2][3] = -unknown005(m[0][0], m[1][0], m[2][0], m[0][1], m[1][1], m[2][1], m[0][3], m[1][3], m[2][3]);
    result.rows[3][1] = unknown005(m[0][0], m[2][0], m[3][0], m[0][1], m[2][1], m[3][1], m[0][2], m[2][2], m[3][2]);
    result.rows[3][2] = -unknown005(m[0][0], m[1][0], m[3][0], m[0][1], m[1][1], m[3][1], m[0][2], m[1][2], m[3][2]);
    result.rows[3][3] = unknown005(m[0][0], m[1][0], m[2][0], m[0][1], m[1][1], m[2][1], m[0][2], m[1][2], m[2][2]);
    f32 invDet = 1.0f / det;
    for (u32 r = 0; r < 4; ++r) {
      for (u32 c = 0; c < 4; ++c) {
        result.rows[r][c] *= invDet;
      }
    }
    return result;
  }

  // Inferred 3x3 determinant expansion; original helper name unknown.
  // Arguments are passed by column. Preserve this order: it affects Clang
  // 3.9.1's operand order in the four matching attachment getters above.
  static f32 unknown005(f32 a00, f32 a10, f32 a20, f32 a01, f32 a11, f32 a21, f32 a02, f32 a12, f32 a22) {
    return a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a20 * a11);
  }

  // Inferred 2x2 minor of rows p and q, columns a and b; original name unknown.
  static f32 unknown013(const f32 (&m)[16], u32 p, u32 q, u32 a, u32 b) { return m[p * 4 + a] * m[q * 4 + b] - m[q * 4 + a] * m[p * 4 + b]; }

  // Inferred adjugate/determinant inverse of `source` stored into this; original helper name unknown.
  // Matches fw::CameraLayer::getMtx (1.0.0: 0x71001577d0, 244 instructions) and
  // event::PosAxis/TarAxis::calcOrigMatInv (0x7100094298 / 0x71000961c4, 279 each) through unknown012,
  // and idcoli::IDColiGrdMoveObj::update (0x71008e60f4, 408 instructions) with a separate source, and ml::ScnObjCam::setViewMatrix (0x7100753094, 250).
  // The game builds the signed first column from 2x2 minors, checks the
  // determinant, computes the other twelve cofactors, then normalizes every
  // element of a temporary matrix explicitly and assigns it back. Forms that did
  // not match CameraLayer::getMtx: sixteen scalar cofactors written straight to
  // the matrix (243 instructions), unknown003's column-argument 3x3 expansion
  // (262), the same with a normalization loop (267).
  // IDColiGrdMoveObj::update reads the source where it is: the game loads it again after the assert call,
  // while a local copy of it (every value held in a register across the call) gives 400 instructions and
  // a stack frame of 192 bytes against the game's 128.
  // It reads the elements through the flat view: through rows[r][c] the source gets one more address before its first load, so the store of its last element is no longer forwarded to the
  // load, and one fmul of event::ManiManager::addManipulate (1.0.0: 0x710010a6dc) has its operands swapped.
  __attribute__((always_inline)) void unknown014(const Mat44 &source) {
    const auto &m = source.unknown00;
    Mat44 result;
    result.rows[0][0] = m[5] * unknown013(m, 2, 3, 2, 3) - m[6] * unknown013(m, 2, 3, 1, 3) + m[7] * unknown013(m, 2, 3, 1, 2);
    result.rows[1][0] = -(m[4] * unknown013(m, 2, 3, 2, 3) - m[6] * unknown013(m, 2, 3, 0, 3) + m[7] * unknown013(m, 2, 3, 0, 2));
    result.rows[2][0] = m[4] * unknown013(m, 2, 3, 1, 3) - m[5] * unknown013(m, 2, 3, 0, 3) + m[7] * unknown013(m, 2, 3, 0, 1);
    result.rows[3][0] = -(m[4] * unknown013(m, 2, 3, 1, 2) - m[5] * unknown013(m, 2, 3, 0, 2) + m[6] * unknown013(m, 2, 3, 0, 1));
    f32 det = m[0] * result.rows[0][0] + m[1] * result.rows[1][0] + m[2] * result.rows[2][0] + m[3] * result.rows[3][0];
    if (!(fabsf(det) > 1.0e-6f)) {
      MMStdBase::mmAssert("mm::abs(det) > MM_FLOAT_EPSILON", __FILE__, 2993);
    }
    result.rows[0][1] = -(m[1] * unknown013(m, 2, 3, 2, 3) - m[2] * unknown013(m, 2, 3, 1, 3) + m[3] * unknown013(m, 2, 3, 1, 2));
    result.rows[0][2] = m[1] * unknown013(m, 1, 3, 2, 3) - m[2] * unknown013(m, 1, 3, 1, 3) + m[3] * unknown013(m, 1, 3, 1, 2);
    result.rows[0][3] = -(m[1] * unknown013(m, 1, 2, 2, 3) - m[2] * unknown013(m, 1, 2, 1, 3) + m[3] * unknown013(m, 1, 2, 1, 2));
    result.rows[1][1] = m[0] * unknown013(m, 2, 3, 2, 3) - m[2] * unknown013(m, 2, 3, 0, 3) + m[3] * unknown013(m, 2, 3, 0, 2);
    result.rows[1][2] = -(m[0] * unknown013(m, 1, 3, 2, 3) - m[2] * unknown013(m, 1, 3, 0, 3) + m[3] * unknown013(m, 1, 3, 0, 2));
    result.rows[1][3] = m[0] * unknown013(m, 1, 2, 2, 3) - m[2] * unknown013(m, 1, 2, 0, 3) + m[3] * unknown013(m, 1, 2, 0, 2);
    result.rows[2][1] = -(m[0] * unknown013(m, 2, 3, 1, 3) - m[1] * unknown013(m, 2, 3, 0, 3) + m[3] * unknown013(m, 2, 3, 0, 1));
    result.rows[2][2] = m[0] * unknown013(m, 1, 3, 1, 3) - m[1] * unknown013(m, 1, 3, 0, 3) + m[3] * unknown013(m, 1, 3, 0, 1);
    result.rows[2][3] = -(m[0] * unknown013(m, 1, 2, 1, 3) - m[1] * unknown013(m, 1, 2, 0, 3) + m[3] * unknown013(m, 1, 2, 0, 1));
    result.rows[3][1] = m[0] * unknown013(m, 2, 3, 1, 2) - m[1] * unknown013(m, 2, 3, 0, 2) + m[2] * unknown013(m, 2, 3, 0, 1);
    result.rows[3][2] = -(m[0] * unknown013(m, 1, 3, 1, 2) - m[1] * unknown013(m, 1, 3, 0, 2) + m[2] * unknown013(m, 1, 3, 0, 1));
    result.rows[3][3] = m[0] * unknown013(m, 1, 2, 1, 2) - m[1] * unknown013(m, 1, 2, 0, 2) + m[2] * unknown013(m, 1, 2, 0, 1);
    f32 invDet = 1.0f / det;
    result.rows[0][0] *= invDet;
    result.rows[0][1] *= invDet;
    result.rows[0][2] *= invDet;
    result.rows[0][3] *= invDet;
    result.rows[1][0] *= invDet;
    result.rows[1][1] *= invDet;
    result.rows[1][2] *= invDet;
    result.rows[1][3] *= invDet;
    result.rows[2][0] *= invDet;
    result.rows[2][1] *= invDet;
    result.rows[2][2] *= invDet;
    result.rows[2][3] *= invDet;
    result.rows[3][0] *= invDet;
    result.rows[3][1] *= invDet;
    result.rows[3][2] *= invDet;
    result.rows[3][3] *= invDet;
    *this = result;
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: unknown014 with the alignment check of the copy constructor, made on the destination. Its user is gmk::AGmkBase::isInsideShape (1.0.0: 0x71005e2548, 516 instructions).
  // The check leaves no code for a local matrix, but it keeps the destination in memory until Reassociate has run. Forms tried without it: unknown014, getInverse and a copy of the matrix
  // (517 instructions), a check of the source (517), the inverse copied into a second matrix (516 with the operands of eleven products exchanged).
  __attribute__((always_inline)) void setInverse(const Mat44 &source) {
    MM_ASSERT((reinterpret_cast<size_t>(this) & size_t(MM_MAT_ALIGN - 1)) == 0);
    unknown014(source);
  }

  // Inferred in-place adjugate/determinant inverse; original helper name unknown. See unknown014.
  __attribute__((always_inline)) void unknown012() { unknown014(*this); }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: the inverse as a new matrix. Its user is mm::Cylinder::isCollideSphere (1.0.0: 0x71009b4aec, 824 instructions). The inverse is optimised with all sixteen cofactors alive (they
  // are stored to the returned matrix) before it is inlined, which fixes the operand order of the products of the third column of the cofactors; the four cofactor columns that the caller
  // does not use die only after Reassociate has run in the caller. Written as `Mat44 inverse; inverse.unknown014(matrix);` (the other inverses of the tree) the product of row 0 column 1
  // with the minor of (m10, m12, m30, m32) is a tie of Reassociate ranks in the caller and is left with the matrix element on the left (0x71009b4fc8: the game has `fmul s17, s12, s17`,
  // that form `fmul s17, s17, s12`; 824 instructions, one operand swap). `Mat44 inverse = matrix; inverse.unknown012();` is 819 instructions with 274 differing lines.
  __attribute__((always_inline)) Mat44 getInverse() const {
    Mat44 result;
    result.unknown014(*this);
    return result;
  }

  // Inferred translation extraction in AttachActorBase::render (1.0.0:
  // 0x710009e4bc, 179 matching instructions); original helper name unknown.
  // Copy only the three components, then use Vec3's component-wise copy.
  __attribute__((always_inline)) Vec3 unknown004() const {
    Vec3 position;
    memcpy(&position, rows[3], sizeof(f32) * 3);
    return Vec3(position);
  }

  // Inferred role: point transformed by this matrix (row vector times the 3x3 part, plus the translation) into result, which may be the point itself; original name unknown.
  // Evidence: inlined in mm::Aabb::transform (1.0.0: 0x71006fc384) and ml::DebDraw::renderSphere (0x7100708cec); the game stores z first.
  void unknown031(Vec3 &result, const Vec3 &point) const {
    Vec3 value = unknown023(point);
    result.z = value.z;
    result.x = value.x;
    result.y = value.y;
  }

  // Inferred role: unknown031 into a 12 byte vector; original name unknown.
  // Evidence: inlined in ml::DrMdoCtlMpfAuto::caclTreePoliColi (1.0.0: 0x71007fcdd0), which transforms the current point in place.
  void unknown031(Vec3NA &result, const Vec3 &point) const {
    Vec3 value = unknown023(point);
    result.z = value.z;
    result.x = value.x;
    result.y = value.y;
  }

  // Inferred role: unknown031 returned by value; original name unknown.
  // Evidence: inlined in mm::Cylinder::chkCircleLine (1.0.0: 0x71009b29e4) and the other collision tests of mm::Cylinder.
  Vec3 unknown023(const Vec3 &point) const {
    return Vec3((point.x * rows[0][0] + point.y * rows[1][0] + point.z * rows[2][0]) + rows[3][0],
                (point.x * rows[0][1] + point.y * rows[1][1] + point.z * rows[2][1]) + rows[3][1],
                (point.x * rows[0][2] + point.y * rows[1][2] + point.z * rows[2][2]) + rows[3][2]);
  }

  // Inferred role: point transformed by the whole matrix (row vector, point with w = 1); original name unknown.
  // Evidence: ml::DrPixlPostObjMotionBlur2::calcBlurWork, ml::DrPixlPostObjVolume::calculateVolume and ml::DrShdLgtClustered::calcBoundingOnGrid; the game loads the w column first.
  Vec4 unknown035(const Vec3 &point) const {
    f32 w = (point.x * rows[0][3] + point.y * rows[1][3] + point.z * rows[2][3]) + rows[3][3];
    return Vec4((point.x * rows[0][0] + point.y * rows[1][0] + point.z * rows[2][0]) + rows[3][0],
                (point.x * rows[0][1] + point.y * rows[1][1] + point.z * rows[2][1]) + rows[3][1],
                (point.x * rows[0][2] + point.y * rows[1][2] + point.z * rows[2][2]) + rows[3][2],
                w);
  }

  // Inferred role: a direction rotated by the upper 3x3 (mm::unknown019 is its free form); original name unknown.
  // Evidence: the angle arm of event::ObjectCamera::updateSyncFreeCam (1.0.0: 0x710011410c): the inverse it reads keeps a stack slot of its own, so it is the object of the call; passed to
  // mm::unknown019 the temporary ends with the expression and its slot is shared.
  Vec3 unknown026(const Vec3 &vector) const {
    return Vec3(vector.x * rows[0][0] + vector.y * rows[1][0] + vector.z * rows[2][0],
                vector.x * rows[0][1] + vector.y * rows[1][1] + vector.z * rows[2][1],
                vector.x * rows[0][2] + vector.y * rows[1][2] + vector.z * rows[2][2]);
  }

  // Copy with an alignment check of the source (1.0.0: assert at line 195 of the original header).
#line 194
  Mat44(const Mat44 &ma) {
    MM_ASSERT((reinterpret_cast<size_t>(&ma) & size_t(MM_MAT_ALIGN - 1)) == 0);
    memcpy(this, &ma, sizeof(Mat44));
  }

  // The flat view must stay the first member: clang 3.9 types the union after it, and with rows first InstCombine turns every flat access back into rows[r][c].
  union {
    f32 unknown00[16]; // Inferred role: the sixteen elements, row by row; original member name unknown.
    f32 rows[4][4];
  };
};

static_assert(sizeof(Mat44) == 0x40, "");

// Inferred operator: the row vector transformed by the matrix; ml::irrvol::calcIrradiance, ml::DrLightObjGlobalIBL and ml::DrPixlShadowRaytrace use the same four sums.
inline Vec4 operator*(const Vec4 &vector, const Mat44 &matrix) {
  Vec4 result;
  result.x = vector.x * matrix.rows[0][0] + vector.y * matrix.rows[1][0] + vector.z * matrix.rows[2][0] + vector.w * matrix.rows[3][0];
  result.y = vector.x * matrix.rows[0][1] + vector.y * matrix.rows[1][1] + vector.z * matrix.rows[2][1] + vector.w * matrix.rows[3][1];
  result.z = vector.x * matrix.rows[0][2] + vector.y * matrix.rows[1][2] + vector.z * matrix.rows[2][2] + vector.w * matrix.rows[3][2];
  result.w = vector.x * matrix.rows[0][3] + vector.y * matrix.rows[1][3] + vector.z * matrix.rows[2][3] + vector.w * matrix.rows[3][3];
  return result;
}

} // namespace mm
