#pragma once
#include <math.h>
#include <string.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

struct alignas(16) Quat {
  static const Quat zero;     // Name from the game symbol _ZN2mm4Quat4zeroE; also in torna and xc1de.
  static const Quat identity; // Name from the game symbol _ZN2mm4Quat8identityE; also in torna and xc1de.
  // User-provided copy: the game returns a Quat through memory (x8 in fw::SlopeGroundSolver::calcRotate, 0x7100184f94), where a trivially copyable struct of four floats comes back in s0 to s3, and it
  // copies the Quat of ml::AttrTransform apart from the members after it. A copy component by component fails 102 functions.
  // Empty default constructor: Vector<mm::Quat>::resize (0x710095a380) leaves the new elements unset, where `= default` zeroes them.
  Quat() {}
  Quat(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
  Quat(const Quat &q) { memcpy(this, &q, sizeof(Quat)); }

  // Name from the sibling mm::Vec3::isError, which the assertion text "!outPos.isError()" gives.
  bool isError() const;
  bool isZero() const;
  bool isNormalized() const;
  // Inferred role: true when every component is within 1e-6 of the identity's; original name unknown.
  // Evidence: gf::GfComPropertyPc::procMsgObjectFlushProperty (1.0.0: 0x710057005c).
  bool unknown003() const;
  // Inferred helper: unknown006() returned by value; original name unknown.
  Vec3 rotate(const Vec3 &vector) const;
  // Inferred role: the vector rotated by this quaternion, the returned vector constructed from the four products. Evidence: inlined 8 times in ml::DebDraw::renderRealSphereFill
  // (1.0.0: 0x7100709510), where rotate() differs in 142 rows; making rotate() construct its result breaks 8 other functions.
  Vec3 operator*(const Vec3 &vector) const;
  // Inferred helper: the vector rotated by this quaternion into result, each component stored before the next one is computed; original name unknown. result may be the
  // vector itself: the game then reloads the quaternion after each store where the two can alias (gf::ChainAttackCamera::updateParam, 1.0.0: 0x71001d3ce8).
  void unknown006(const Vec3 &vector, Vec3 &result) const;
  static Quat mul(const Quat &qa, const Quat &qb);
  static void inverse(Quat &qa);
  // Inferred role: returns the inverse (the conjugate over the squared length, asserting that the quaternion is not zero); original name unknown. Evidence: inlined in
  // gf::GfGameSearchObj::getForwardAng (1.0.0: 0x710033ce08, assert line 86 as in the in-place inverse), where the result is built apart from the argument (190 instructions;
  // copying the argument and inverting it in place gives 179). The in-place inverse uses the same body.
  static Quat unknown002(const Quat &qa);
  // Inferred role: writes the inverse directly to the destination, which can be the source; original name unknown.
  // Evidence: TwoJointIkSolver::calcIK (0x7100189a00) stores y before multiplying z. Assigning the returned quaternion swaps s8 and s9.
  static void unknown002(Quat &result, const Quat &qa);
  // Inferred role: sets the rotation about the y axis of half the angle; original name unknown. Evidence: the same four stores in the order y, w, x, z are in
  // gf::GfComBehaviorMob::moveToGoal (0x710052cc40), gf::AIAgentField::procMsgPcFieldHighJump, procMsgPcFieldNotifyWaterWarp and procMsgPcFieldNotifyWaterWarpBuddy,
  // gf_pc_state_field_big_jump.cpp (unknown50 and target) and gf_field_exec_cmd_turn.cpp (rotation and half).
  void unknown001(f32 half) {
    y = sinf(half);
    w = cosf(half);
    x = 0.0f;
    z = 0.0f;
  }

  // Inferred helper: multiplies the quaternion by the rotation about the y axis of the half angle, in place; original name unknown. The new x and y read the z and w that the
  // next two statements overwrite. Evidence: the same statements are in gf::GfComBehaviorEnemy::rotProc(f32) (0x7100517958), gf::GfBehaviorEnemyField::applyLinearVelocityAndRotY and
  // gf::TFieldExecCmdTurn::applyDeltaRotY.
  void unknown012(f32 half) {
    f32 sine = sinf(half);
    f32 cosine = cosf(half);
    f32 newX = sine * z + cosine * x;
    f32 newY = sine * w + cosine * y;
    z = -sine * x + cosine * z;
    w = cosine * w - sine * y;
    x = newX;
    y = newY;
  }

  // Inferred role: scales the quaternion to unit length; original name unknown. Evidence: the same inlined code in fw::SlopeGroundSolver::calcRotate, gf::pc::StateFieldBigJump::enter,
  // skd::Dynamics::notifyMovement and gf::GfComBehaviorEnemy::update (0x7100514f70).
  void unknown013() {
    f32 inverseLength = 1.0f / sqrtf(x * x + y * y + z * z + w * w);
    x *= inverseLength;
    y *= inverseLength;
    z *= inverseLength;
    w *= inverseLength;
  }

  void unknown007(const Quat &qb);
  void unknown008(const Quat &qa, const Quat &qb);

  // Inferred role: sets the rotation of the angle about the axis, which it normalizes, zero when shorter than 1e-6; original name unknown. Evidence: inlined in
  // anm::TransformUtil::calcShortestRotation (0x71001661d0), anm::SpineIKSolver::solve (0x710094ee78) and anm::LookAtIKSolver::solve (0x710094d71c).
  void unknown014(const Vec3 &axis, f32 angle);

  f32 x;
  f32 y;
  f32 z;
  f32 w;
};

// Inferred helper: quaternion of the rotation about the axis, which is normalized first (zero when shorter than 1e-6); original name unknown.
// Users: EffectObject::Update and btl::BattleCharacter::ActionDown.
// Internal linkage: like slerp.
static inline Quat unknown025(const Vec3 &axis, f32 angle) {
  f32 length = axis.unknown007();
  Vec3 unit;
  if (length <= 0.000001f) {
    unit = Vec3::zero;
  } else {
    unit.x = axis.x * (1.0f / length);
    unit.y = axis.y * (1.0f / length);
    unit.z = axis.z * (1.0f / length);
  }
  f32 sine = sinf(angle * 0.5f);
  Quat result;
  result.w = cosf(angle * 0.5f);
  result.x = unit.x * sine;
  result.y = unit.y * sine;
  result.z = unit.z * sine;
  return result;
}

inline bool Quat::isError() const { return !isValidFloat(x) || !isValidFloat(y) || !isValidFloat(z) || !isValidFloat(w); }

inline bool Quat::isZero() const { return fabsf(zero.x - x) <= 0.000001f && fabsf(zero.y - y) <= 0.000001f && fabsf(zero.z - z) <= 0.000001f && fabsf(zero.w - w) <= 0.000001f; }

inline bool Quat::isNormalized() const { return fabsf(x * x + y * y + z * z + w * w - 1.0f) < 0.000001f; }

inline bool Quat::unknown003() const { return fabsf(identity.x - x) <= 0.000001f && fabsf(identity.y - y) <= 0.000001f && fabsf(identity.z - z) <= 0.000001f && fabsf(identity.w - w) <= 0.000001f; }

inline void Quat::unknown006(const Vec3 &vector, Vec3 &result) const {
  f32 tx = y * vector.z - z * vector.y + w * vector.x;
  f32 ty = z * vector.x - vector.z * x + vector.y * w;
  f32 tz = vector.y * x - y * vector.x + vector.z * w;
  f32 tw = -vector.x * x - y * vector.y - vector.z * z;
  result.x = -(z * ty) + y * tz - x * tw + w * tx;
  result.y = -(x * tz) + z * tx - y * tw + w * ty;
  result.z = -(y * tx) + x * ty - z * tw + w * tz;
}

inline void Quat::unknown014(const Vec3 &axis, f32 angle) {
  Vec3 normal;
  f32 length = axis.unknown007();
  if (length <= 0.000001f) {
    normal = Vec3::zero;
  } else {
    f32 inverse = 1.0f / length;
    normal.x = axis.x * inverse;
    normal.y = axis.y * inverse;
    normal.z = axis.z * inverse;
  }
  f32 half = angle * 0.5f;
  f32 sine = sinf(half);
  w = cosf(half);
  x = normal.x * sine;
  y = normal.y * sine;
  z = normal.z * sine;
}

inline Vec3 Quat::operator*(const Vec3 &vector) const {
  f32 tx = y * vector.z - z * vector.y + w * vector.x;
  f32 ty = z * vector.x - vector.z * x + vector.y * w;
  f32 tz = vector.y * x - y * vector.x + vector.z * w;
  f32 tw = -vector.x * x - y * vector.y - vector.z * z;
  return Vec3(-(z * ty) + y * tz - x * tw + w * tx, -(x * tz) + z * tx - y * tw + w * ty, -(y * tx) + x * ty - z * tw + w * tz);
}

inline Vec3 Quat::rotate(const Vec3 &vector) const {
  Vec3 result;
  unknown006(vector, result);
  return result;
}

__attribute__((always_inline)) inline Quat Quat::mul(const Quat &qa, const Quat &qb) {
  if (qa.isError()) {
    MMStdBase::mmPrint("qa[%f %f %f %f]\n", qa.x, qa.y, qa.z, qa.w);
  }

  if (qb.isError()) {
    MMStdBase::mmPrint("qb[%f %f %f %f]\n", qb.x, qb.y, qb.z, qb.w);
  }

  return Quat(qb.y * qa.z - qb.z * qa.y + qa.x * qb.w + qb.x * qa.w,
              qb.z * qa.x - qb.x * qa.z + qa.y * qb.w + qb.y * qa.w,
              qb.x * qa.y - qb.y * qa.x + qa.z * qb.w + qb.z * qa.w,
              qb.w * qa.w - qb.x * qa.x - qb.y * qa.y - qb.z * qa.z);
}

// Inferred role: quaternion product in place, with the checks of mul; original name unknown. The new w reads the x, y and z that the next three statements
// overwrite. Evidence: inlined in gf::GfComBehaviorEnemy::rotProc(const mm::Quat &) (1.0.0: 0x7100517a5c), which stores w before z; `q = mul(q, other)` differs in 6 rows.
__attribute__((always_inline)) inline void Quat::unknown007(const Quat &qb) {
  if (isError()) {
    MMStdBase::mmPrint("qa[%f %f %f %f]\n", x, y, z, w);
  }

  if (qb.isError()) {
    MMStdBase::mmPrint("qb[%f %f %f %f]\n", qb.x, qb.y, qb.z, qb.w);
  }

  f32 newX = qb.y * z - qb.z * y + x * qb.w + qb.x * w;
  f32 newY = qb.z * x - qb.x * z + y * qb.w + qb.y * w;
  f32 newZ = qb.x * y - qb.y * x + z * qb.w + qb.z * w;
  w = qb.w * w - qb.x * x - qb.y * y - qb.z * z;
  x = newX;
  y = newY;
  z = newZ;
}

// Inferred role: the product of two quaternions written into this one, w first, with the checks of mul; original name unknown. It is unknown007 with both operands given.
// Evidence: inlined in ml::ScnDebugManipuRot::checkMouseButtonDown (1.0.0: 0x7100745be0): assigning mul(), which stores x, y, z, w, leaves the operands of the last add of
// the following unknown013() the other way round (1 row), as copying the result w first after it also leaves an add swapped.
__attribute__((always_inline)) inline void Quat::unknown008(const Quat &qa, const Quat &qb) {
  if (qa.isError()) {
    MMStdBase::mmPrint("qa[%f %f %f %f]\n", qa.x, qa.y, qa.z, qa.w);
  }

  if (qb.isError()) {
    MMStdBase::mmPrint("qb[%f %f %f %f]\n", qb.x, qb.y, qb.z, qb.w);
  }

  f32 newX = qb.y * qa.z - qb.z * qa.y + qa.x * qb.w + qb.x * qa.w;
  f32 newY = qb.z * qa.x - qb.x * qa.z + qa.y * qb.w + qb.y * qa.w;
  f32 newZ = qb.x * qa.y - qb.y * qa.x + qa.z * qb.w + qb.z * qa.w;
  w = qb.w * qa.w - qb.x * qa.x - qb.y * qa.y - qb.z * qa.z;
  x = newX;
  y = newY;
  z = newZ;
}

// Defined in mm_math.h, which includes this header.
inline f32 acos(f32 r);

// Internal linkage: the game inlines it into the single caller of each unit only (an external linkage function with
// this body is over the -O3 inline threshold: always_inline would be needed).
// Name from the shape (interpolation of two normalized quaternions along the shortest arc); original name unknown.
static inline Quat slerp(const Quat &qs, const Quat &qe, f32 t) {
  // __LINE__ must be 0x57f and 0x580 as in the original header: they are the line arguments of the asserts.
#line 1407
  MM_ASSERT(qs.isNormalized());
  MM_ASSERT(qe.isNormalized());
  Quat end = qe;
  f32 cosine = qs.x * end.x + qs.y * end.y + qs.z * end.z + qs.w * end.w;
  if (cosine < 0.0f) {
    end.x = -end.x;
    end.y = -end.y;
    end.z = -end.z;
    end.w = -end.w;
    cosine = -cosine;
  }
  if (cosine > 1.0f) {
    cosine = 1.0f;
  }
  f32 angle = mm::acos(cosine);
  if (fabsf(angle) < 0.000001f) {
    return end;
  }
  f32 inverseSine = 1.0f / sinf(angle);
  f32 startWeight = sinf((1.0f - t) * angle) * inverseSine;
  f32 endWeight = inverseSine * sinf(t * angle);
  end.x = qs.x * startWeight + end.x * endWeight;
  end.y = qs.y * startWeight + end.y * endWeight;
  end.z = qs.z * startWeight + end.z * endWeight;
  end.w = qs.w * startWeight + end.w * endWeight;
  return end;
}

// Inferred helper: axis and angle of a normalized quaternion; original name unknown. Evidence: inlined twice in gf::TFieldExecCmdTurn<...>::update
// (0x7100516060, 0x7100522538), whose assert "qa.isNormalized()" names this file.
// Internal linkage: like slerp.
static inline void unknown024(const Quat &qa, Vec3 &axis, f32 &angle) {
  // __LINE__ must be 0x5d0 as in the original header: it is the line argument of the assert.
#line 1488
  MM_ASSERT(qa.isNormalized());
  axis = Vec3(qa.x, qa.y, qa.z);
  f32 half = mm::acos(qa.w);
  angle = half + half;
  f32 sine = sinf(half);
  if (fabsf(sine) < 0.000001f) {
    axis = Vec3::zero;
  } else {
    axis *= 1.0f / sine;
  }
}

// Inferred helper: interpolation of two normalized quaternions without the shortest-arc flip, the result not normalized; original name unknown. Evidence: inlined in
// fw::SlopeGroundSolver::calcRotate (0x7100184f94), which normalizes the result itself.
// Internal linkage: like slerp.
static inline void unknown021(Quat &result, const Quat &qs, const Quat &qe, f32 t) {
  // __LINE__ must be 0x558 and 0x559 as in the original header: they are the line arguments of the asserts.
#line 1368
  MM_ASSERT(qs.isNormalized());
  MM_ASSERT(qe.isNormalized());
  f32 cosine = qe.x * qs.x + qe.y * qs.y + qe.z * qs.z + qe.w * qs.w;
  if (cosine >= 1.0f) {
    cosine = 1.0f;
  } else if (cosine <= -1.0f) {
    cosine = -1.0f;
  }
  f32 angle = mm::acos(cosine);
  if (fabsf(angle) < 0.000001f) {
    result = qe;
  } else {
    f32 inverseSine = 1.0f / sinf(angle);
    f32 startWeight = sinf((1.0f - t) * angle) * inverseSine;
    f32 endWeight = inverseSine * sinf(t * angle);
    result.x = startWeight * qs.x + endWeight * qe.x;
    result.y = startWeight * qs.y + endWeight * qe.y;
    result.z = startWeight * qs.z + endWeight * qe.z;
    result.w = startWeight * qs.w + endWeight * qe.w;
  }
}

// Inferred helper: quaternion of Euler angles, the products of the sines and cosines of the half angles (the three half angles are computed before
// the first sinf call); original name unknown. Evidence: the same statements are inlined in event::CharaEvaPlayer::update (0x71000c98c4),
// fw::FootPlacementIKSolver::setGroundAngle, gf::npc::StateWalk::seqWaitMoveEnd and, stored into a quaternion of the caller,
// gf::GfRelSmnEnemy::validatePopPos (0x710038ae80). Not the helper of gf_camera_utilities.h (w with the sines first) nor unknown009 below
// (the sign of the second product differs).
// Internal linkage: as a member function (external linkage) or with always_inline, CharaEvaPlayer::update loads its 0.5 constant into another register.
static inline void unknown005(Quat &quat, const Vec3 &rotation) {
  f32 halfX = rotation.x * 0.5f;
  f32 halfY = rotation.y * 0.5f;
  f32 halfZ = rotation.z * 0.5f;
  f32 sinX = sinf(halfX);
  f32 cosX = cosf(halfX);
  f32 sinY = sinf(halfY);
  f32 cosY = cosf(halfY);
  f32 sinZ = sinf(halfZ);
  f32 cosZ = cosf(halfZ);
  quat.x = sinX * cosY * cosZ - cosX * sinY * sinZ;
  quat.y = cosX * sinY * cosZ + sinX * cosY * sinZ;
  quat.z = cosX * cosY * sinZ - sinX * sinY * cosZ;
  quat.w = cosX * cosY * cosZ + sinX * sinY * sinZ;
}

static inline Quat unknown005(const Vec3 &rotation) {
  Quat quat;
  unknown005(quat, rotation);
  return quat;
}

// Inferred helper: quaternion of Euler angles, each half angle multiplied inside its sinf and cosf call (x and w sums, y and z differences); original
// name unknown. Evidence: the same statements are inlined in event::CharaSetRot::update (1.0.0: 0x71000cbb54), gf::GfGameUtil::setTransformPreEnemy (0x710034f47c)
// and both SCOM_OBJ_WARP_POS::create overloads that take a rotation (0x71005c2308, 0x71005c253c); the three of them match through it. Not mm::unknown005
// (the sign of the second product differs) nor the helper of gf_camera_utilities.h.
// The rotation is a copy and the result goes through a reference: with a const reference setTransformPreEnemy reloads the components after each sinf call (94
// instructions against the game's 93), and with a returned Quat it schedules the w product after the stores of x and y.
static inline void unknown009(Quat &quat, Vec3 rotation) {
  f32 sinX = sinf(rotation.x * 0.5f);
  f32 cosX = cosf(rotation.x * 0.5f);
  f32 sinY = sinf(rotation.y * 0.5f);
  f32 cosY = cosf(rotation.y * 0.5f);
  f32 sinZ = sinf(rotation.z * 0.5f);
  f32 cosZ = cosf(rotation.z * 0.5f);
  quat.x = sinX * cosY * cosZ + cosX * sinY * sinZ;
  quat.y = cosX * sinY * cosZ - sinX * cosY * sinZ;
  quat.z = cosX * cosY * sinZ - sinX * sinY * cosZ;
  quat.w = cosX * cosY * cosZ + sinX * sinY * sinZ;
}

} // namespace mm
