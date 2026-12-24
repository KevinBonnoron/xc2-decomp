#pragma once
#include <math.h>
#include <stddef.h>

#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"

namespace anm {
class Pose;
} // namespace anm

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace fw {

class ReferenceFrame;
struct UpdateInfo;

class IkSolver : public mm::mtl::ReferenceObject {
public:
  static mm::mtl::RTTI m_rtti;

  IkSolver();
  void unbind();
  ~IkSolver() override;
  void bind(mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose);
  virtual const mm::mtl::RTTI *getRTTI() const;
  virtual void solve(const UpdateInfo &info) = 0;

  mm::mtl::IntrusivePtr<ReferenceFrame> unknown10; // Inferred role: reference frame; original member name unknown.
  anm::Pose *unknown18;                            // Inferred role: pose; original member name unknown.
};

// Inferred helper: a point relative to a frame and the inverse of the frame's rotation, which then turns the offset into the frame's space; original name unknown. The
// position is bound before the rotation is read (two asserts of the frame pointer), and the rotation runs in the caller: inside the helper it swaps two pairs of adds.
static inline mm::Vec3 unknown003(const mm::Vec3 &position, const mm::Quat &orientation, const mm::Vec3 &point, mm::Quat &inverse) {
  inverse = orientation;
  mm::Quat::inverse(inverse);
  return point - position;
}

// Inferred helper: normalizes the quaternion; original name unknown.
static inline void unknown004(mm::Quat &rotation) {
  f32 inverseLength = 1.0f / sqrtf(rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z + rotation.w * rotation.w);
  rotation.x *= inverseLength;
  rotation.y *= inverseLength;
  rotation.z *= inverseLength;
  rotation.w *= inverseLength;
}

// Inferred helper: blend of two quaternions along the shortest arc, normalized; original name unknown.
static inline void unknown005(mm::Quat &result, const mm::Quat &start, const mm::Quat &target, f32 t) {
  f32 dot = start.x * target.x + start.y * target.y + start.z * target.z + start.w * target.w;
  f32 sign = dot >= 0.0f ? 1.0f : -1.0f;
  mm::Quat end(target.x * sign, target.y * sign, target.z * sign, target.w * sign);
  mm::Quat first((1.0f - t) * start.x, (1.0f - t) * start.y, (1.0f - t) * start.z, (1.0f - t) * start.w);
  mm::Quat second(t * end.x, t * end.y, t * end.z, t * end.w);
  result.x = first.x + second.x;
  result.y = first.y + second.y;
  result.z = first.z + second.z;
  result.w = first.w + second.w;
  unknown004(result);
}

static_assert(offsetof(IkSolver, unknown10) == 0x10, "");
static_assert(offsetof(IkSolver, unknown18) == 0x18, "");

class IkFadeSolver : public IkSolver {
public:
  // Inferred role: fade state; original type name unknown.
  enum unknown002 {
    unknown002_0 = 0, // Inferred role: none; original name unknown.
    unknown002_1 = 1, // Inferred role: in; original name unknown.
    unknown002_2 = 2, // Inferred role: out; original name unknown.
  };

  static mm::mtl::RTTI m_rtti;

  IkFadeSolver();
  void solve(const UpdateInfo &info) override;
  f32 calcBezier(f32 t, f32 start, f32 end);
  void fadeIn(f32 time);
  void fadeOut(f32 time);
  const mm::mtl::RTTI *getRTTI() const override;
  virtual bool isEnable() const { return unknown20 > 0.0f; }
  virtual void onEnable() {}
  virtual void onDisable() {}
  virtual void calcIK(const UpdateInfo &info) = 0;

  f32 unknown20;        // Inferred role: weight; original member name unknown.
  unknown002 unknown24; // Inferred role: fade state; original member name unknown.
  f32 unknown28;        // Inferred role: fade time; original member name unknown.
  f32 unknown2c;        // Inferred role: fade elapsed; original member name unknown.
  f32 unknown30;        // Inferred role: fade start weight; original member name unknown.
};

static_assert(offsetof(IkFadeSolver, unknown20) == 0x20, "");
static_assert(offsetof(IkFadeSolver, unknown30) == 0x30, "");

} // namespace fw
