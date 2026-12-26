#include "battle/effect/effect_move_component.h"

#include <math.h>
#include <string.h>

#include "battle/battle_global.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/misc_battle.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/rand.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixstr.h"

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
  mm::Vec3 direction = unknown50;
  f32 result = time;
  if (result < 0.0f) {
    result = Misc::CalcLengthXZ(position, target) / (sqrtf(1.0f - direction.y * direction.y) * unknown6c);
  }
  if (result > 0.0f) {
    f32 t = result * (1.0f / 30.0f);
    return (target.y - position.y - result * (unknown6c * direction.y)) * -2.0f / (t * t);
  }
  return 9.80665f;
}

void EffectMoveComponent::SetGravity(f32 gravity) { this->unknown84 = gravity * 0.5f; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: EffectMoveComponent::UpdateHoming (0x710007d414), for the target and the way position. Forms tried without it: a plain assignment of the Vec3NA and a static_cast to const mm::Vec3 & (230 of
// 226 instructions each).
static inline mm::Vec3 toVec3(mm::Vec3NA vector) { return mm::Vec3(vector.x, vector.y, vector.z); }

void EffectMoveComponent::Initialize(const MOVE_PARAM &param) {
  mm::Vec3 offset;
  unknown40 = mm::Vec3::zero;
  unknown50 = param.unknown00;
  unknown60 = 0.0f;
  unknown64 = 0.0f;
  unknown68 = 0.0f;
  unknown6c = param.unknown10;
  unknown70 = param.unknown14;
  unknown74 = 1.0f;
  unknown78 = param.unknown18;
  unknown7c = param.unknown1c;
  unknown80 = 0.0f;
  unknowna5 = param.unknown39;
  memcpy(unknown8c, param.unknown20, sizeof(unknown8c));
  unknowna4 = param.unknown38;

  f32 gravity;
  switch (unknowna5) {
  case MOVE_TYPE_PARABOLA: {
    unknown78 = 0.0f;
    mm::Vec3 start = toVec3(param.unknown40_3.unknown40);
    mm::Vec3 target = toVec3(param.unknown40_3.unknown4c);
    gravity = CalcFakeGravity(start, target, -1.0f);
    break;
  }
  case MOVE_TYPE_BOUNCE:
    gravity = 9.80665f;
    break;
  case MOVE_TYPE_LINK_OBJ: {
    offset = toVec3(param.unknown40_1.unknown50);
    mm::Vec3NA linkPosition = mm::Mat44::identity.unknown004();
    {
      gf::GfObjAcc acc(param.unknown40_1.unknown40);
      int bone = acc.getBoneIdx(param.unknown40_1.unknown48);
      if (bone >= 0) {
        fw::Transform transform;
        acc.getBoneTransform(transform, bone);
        linkPosition = transform.unknown00;
      }
    }
    mm::Vec3 position = toVec3(linkPosition);
    mm::Vec3 direction;
    direction.x = position.x - offset.x;
    direction.y = position.y - offset.y;
    direction.z = position.z - offset.z;
    Misc::Normalize(direction);
    f32 angle = Misc::CalcAngle(direction, mm::Vec3::unitY, false) * (5.0f / 9.0f);
    Misc::TurnDirectionAngle(direction, mm::Vec3::unitY, angle, true);
    unknown50 = direction;
    position.y = offset.y;
    gravity = CalcFakeGravity(offset, position, param.unknown40_1.unknown5c);
    break;
  }
  default:
    gravity = 0.0f;
    break;
  }
  unknown88 = 0.0f;
  SetGravity(gravity);

  switch (unknowna5) {
  case MOVE_TYPE_HOMING:
    unknown00_0.unknown00 = param.unknown40_0.unknown40;
    if (unknown00_0.unknown00 == gf::unknown020) {
      memcpy(&unknown00_0.unknown08, param.unknown40_0.unknown48, sizeof(unknown00_0.unknown08));
    }
    unknown00_0.unknown20 = param.unknown40_0.unknown54;
    unknown00_0.unknown24 = 0.0f;
    unknown00_0.unknown28 = 0.0f;
    unknown00_0.unknown2c = 0.0f;
    unknown00_0.unknown3c = false;
    unknown00_0.unknown30 = param.unknown40_0.unknown58;
    unknown00_0.unknown34 = param.unknown40_0.unknown5c;
    unknown00_0.unknown38 = param.unknown40_0.unknown60;
    break;
  case MOVE_TYPE_LINK_OBJ:
    unknown00_1.unknown00 = param.unknown40_1.unknown40;
    unknown00_1.unknown08 = param.unknown40_1.unknown48;
    unknown00_1.unknown10 = param.unknown40_1.unknown5c;
    break;
  case MOVE_TYPE_UP:
    unknown00_2.unknown00 = param.unknown40_2;
    break;
  }
}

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

void EffectMoveComponent::UpdateHoming(f32 time, f32 frame, const mm::Vec3 &position) {
  mm::Vec3 target;
  f32 elapsed = unknown00_0.unknown24;
  if (elapsed < unknown00_0.unknown20 || unknown00_0.unknown20 < 0.0f) {
    unknown00_0.unknown24 = elapsed + frame;
    if (unknown00_0.unknown28 > 0.0f) {
      unknown00_0.unknown28 -= time;
      if (unknown00_0.unknown28 < 0.0f) {
        unknown00_0.unknown28 = 0.0f;
      }
    } else {
      if (unknown00_0.unknown00 != gf::unknown020) {
        const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown00_0.unknown00);
        if (character == nullptr) {
          UpdateNormal(time, frame, position);
          return;
        }
        const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
        if (!Misc::GetNodePosition(unknown00_0.unknown00, character->unknownc30.c_str(), target)) {
          target = character->unknown10;
          if (parameter != nullptr) {
            target.y += parameter->unknown38;
          } else {
            target.y += 1.0f;
          }
        }
      } else {
        target = toVec3(unknown00_0.unknown08);
      }

      f32 distance = Misc::CalcLength(position, target);
      if (elapsed == 0.0f) {
        unknown00_0.unknown3c = distance >= 35.0f;
      }
      if (unknown00_0.unknown3c) {
        if (distance >= 15.0f) {
          if (unknown00_0.unknown2c > 0.0f) {
            unknown00_0.unknown2c -= time;
            target = toVec3(unknown00_0.unknown14);
          } else {
            mm::Vec3 direction;
            Misc::CalcDirection(position, target, direction);
            mm::Vec3 random;
            Misc::RandomVector(random);
            Misc::TurnDirectionAngle(direction, random, ml::mtRandf1() * (10.0f * mm::DEG_TO_RAD) + 5.0f * mm::DEG_TO_RAD, true);
            target = direction * 7.0f;
            target += position;
            unknown00_0.unknown14 = target;
            unknown00_0.unknown2c = ml::mtRandf1() * 0.2f + 0.4f;
            unknown00_0.unknown30 = 0.0f;
          }
        } else {
          if (unknown00_0.unknown2c > 0.0f) {
            unknown00_0.unknown2c = 0.0f;
            unknown00_0.unknown30 = 0.0f;
          }
          unknown00_0.unknown3c = false;
        }
      }

      mm::Vec3 direction = unknown50;
      f32 turnSpeed = unknown00_0.unknown30;
      if (turnSpeed != 0.0f) {
        mm::Vec3 way;
        way.x = target.x - position.x;
        way.y = target.y - position.y;
        way.z = target.z - position.z;
        Misc::Normalize(way);
        f32 angle = Misc::TurnDirectionAngle(direction, way, turnSpeed * frame, false);
        if (!unknown00_0.unknown3c) {
          if (angle >= fabsf(unknown00_0.unknown34) * 0.85f) {
            f32 rate = frame * 0.95f * unknown74;
            unknown74 = fmaxf(rate, 0.3f);
          } else {
            f32 rate = unknown74;
            unknown74 = fminf(frame * 1.1f * rate > rate + frame * 0.05f ? frame * 1.1f * rate : rate + frame * 0.05f, 1.0f);
          }
        }
      }
      unknown50 = direction;

      f32 nextTurnSpeed = unknown00_0.unknown38 * frame + turnSpeed;
      bool isAccel = unknown00_0.unknown38 > 0.0f ? nextTurnSpeed < unknown00_0.unknown34 : nextTurnSpeed > unknown00_0.unknown34;
      unknown00_0.unknown30 = isAccel ? nextTurnSpeed : unknown00_0.unknown34;
    }
  }
  UpdateNormal(time, frame, position);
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
