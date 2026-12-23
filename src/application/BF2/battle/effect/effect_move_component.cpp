#include "battle/effect/effect_move_component.h"

#include <math.h>

#include "battle/battle_global.h"
#include "battle/misc_battle.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/object/gf_obj_acc.h"
#include "mm_math/mm_mat44.h"

namespace btl {

void (EffectMoveComponent::*const EffectMoveComponent::m_apUpdateFuncList[])(f32, f32, const mm::Vec3 &) = {
    &EffectMoveComponent::UpdateNormal,
    &EffectMoveComponent::UpdateNormal,
    &EffectMoveComponent::UpdateHoming,
    &EffectMoveComponent::UpdateBounce,
    &EffectMoveComponent::UpdateLinkObj,
    &EffectMoveComponent::UpdateUp,
};

EffectMoveComponent::EffectMoveComponent() { Initialize(); }

void EffectMoveComponent::Initialize() {
  unknown40 = mm::Vec3::zero;
  unknown50 = mm::Vec3::zero;
  unknown60 = 0.0f;
  unknowna5 = MOVE_TYPE_NONE;
}

f32 EffectMoveComponent::CalcFakeGravity(const mm::Vec3 &position, const mm::Vec3 &target, f32 time) const {
  union {
    u32 bits;
    f32 value;
  } y;
  y.bits = reinterpret_cast<const u32 &>(unknown50.y);
  f32 result = time;
  if (result < 0.0f) {
    result = Misc::CalcLengthXZ(position, target) / (sqrtf(1.0f - y.value * y.value) * unknown6c);
  }
  if (result > 0.0f) {
    f32 t = result * (1.0f / 30.0f);
    return (target.y - position.y - result * (unknown6c * y.value)) * -2.0f / (t * t);
  }
  return 9.80665f;
}

void EffectMoveComponent::SetGravity(f32 gravity) { this->unknown84 = gravity * 0.5f; }

void EffectMoveComponent::UpdateNormal(f32 time, f32 frame, const mm::Vec3 &) {
  f32 moveSpeed = unknown6c * unknown74 * frame;
  mm::Vec3 velocity;
  velocity.x = unknown50.x * moveSpeed;
  velocity.y = moveSpeed * unknown50.y;
  velocity.z = moveSpeed * unknown50.z;
  unknown64 += moveSpeed;
  unknown68 += Misc::CalcLengthXZ(velocity);
  if (unknown84 != 0.0f) {
    f32 previous = unknown88;
    unknown88 += time;
    velocity.y -= unknown84 * (unknown88 * unknown88 - previous * previous);
  }
  unknown40 = velocity;

  if (unknown78 != 0.0f) {
    if (unknown80 < unknown7c) {
      unknown80 += frame;
    } else {
      f32 nextSpeed = unknown78 * frame + unknown6c;
      bool isAccel = unknown78 > 0.0f ? nextSpeed < unknown70 : nextSpeed > unknown70;
      unknown6c = isAccel ? nextSpeed : unknown70;
    }
  }
}

void EffectMoveComponent::UpdateLinkObj(f32 time, f32 frame, const mm::Vec3 &position) {
  mm::Vec3 linkPosition = mm::Mat44::identity.unknown004();
  gf::GfObjAcc acc(unknown00_1.unknown00);
  int bone = acc.getBoneIdx(unknown00_1.unknown08);
  if (bone >= 0) {
    fw::Transform transform;
    acc.getBoneTransform(transform, bone);
    linkPosition = transform.unknown00;
  }
  f32 remaining;
  f32 ratio;
  if (unknown00_1.unknown10 <= frame) {
    remaining = 0.0f;
    ratio = 1.0f;
  } else {
    remaining = unknown00_1.unknown10 - frame;
    ratio = frame / unknown00_1.unknown10;
  }
  unknown00_1.unknown10 = remaining;
  f32 blend = 1.0f - ratio;
  mm::Vec3 blended = position * blend + linkPosition * ratio;
  unknown40.x = blended.x - position.x;
  unknown40.y = blended.y - position.y;
  unknown40.z = blended.z - position.z;
  if (ratio < 1.0f && unknown84 != 0.0f) {
    f32 velocity = unknown6c * frame;
    velocity = unknown50.y * velocity;
    f32 previous = unknown88;
    unknown88 = previous + time;
    f32 gravity = velocity;
    gravity -= unknown84 * (unknown88 * unknown88 - previous * previous);
    unknown40.y += __builtin_fmaxf(gravity, 0.0f);
  }
}

void EffectMoveComponent::UpdateBounce(f32, f32, const mm::Vec3 &) {}

void EffectMoveComponent::UpdateUp(f32, f32 frame, const mm::Vec3 &) {
  f32 rate;
  if (unknown00_2.unknown00 <= frame) {
    rate = unknown00_2.unknown00 / frame;
    unknown00_2.unknown00 = 0.0f;
  } else {
    rate = frame;
    unknown00_2.unknown00 -= frame;
  }
  unknown40.x = 0.0f;
  unknown40.z = 0.0f;
  unknown40.y += rate * unknown6c;
}

void EffectMoveComponent::Update(const fw::UpdateInfo &updateInfo, const mm::Vec3 &position) {
  if (unknowna5 != MOVE_TYPE_NONE) {
    f32 deltaTime = updateInfo.unknown04;
    f32 frame = deltaTime * FRAME_RATE;
    unknown60 += deltaTime;
    (this->*m_apUpdateFuncList[unknowna5 - 1])(deltaTime, frame, position);
  }
}

} // namespace btl
