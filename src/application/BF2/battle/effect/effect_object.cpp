#include "battle/effect/effect_object.h"

#include <math.h>

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/effect/effect_manager_battle.h"
#include "battle/misc_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/effect/effect_manager.h"
#include "framework/effect/effect_pack.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_mount.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_append.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_util.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/bitflag.h"

namespace btl {

constexpr int ARTS_SLOT_NONE = 16;
constexpr int DEFAULT_FADE_FRAME = 4;
constexpr int INTERVAL_HIT_FADE_FRAME = 5;
constexpr int WEAPON_TYPE_UNKNOWN_12 = 12; // Inferred role: weapon type whose arts do not set unknown1107_3; original name unknown.

EffectObject::EffectObject() : unknownc0_0(nullptr), unknown240(0), unknown257(OBJECT_TYPE_NONE) { Initialize(0); }

void EffectObject::Initialize(u32 id) {
  if (unknown257 == OBJECT_TYPE_EFFECT) {
    fw::EffectManager *effectManager = fw::EffectManager::get();
    if (effectManager != nullptr) {
      if (unknown256 == 0) {
        effectManager->dead(unknownc0_1);
      } else {
        effectManager->fadeOutDead(unknownc0_1, unknown256);
      }
    }
  }

  unknown00.clear();
  unknown58 = "";
  unknown90 = mm::Vec3::unitZ;
  unknowna0 = mm::Vec3::zero;
  unknownb0 = mm::Vec3::unit;
  unknown48 = reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1);
  unknown50 = reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1);
  unknownc0_0 = nullptr;
  this->unknown240 = id;
  unknown244 = 0;
  unknown248 = 0.0f;
  unknown24c = 0.0f;
  unknown250 = 0;
  unknown252 = 0;
  unknown254 = ARTS_SLOT_NONE;
  unknown255 = 0;
  unknown256 = DEFAULT_FADE_FRAME;
  unknown257 = OBJECT_TYPE_NONE;
  unknown259 = 0;
  unknown25a_0 = true;
  unknown25a_1 = false;
  unknown25a_2 = false;
  unknown25a_3 = true;
  unknown190.Initialize();
  SetOneShotHitData(-1.0f, true);
}

void EffectObject::SetObject(gf::GF_OBJ_HANDLE *handle, mm::mtl::FixedVector<fw::EffectPack *, 8> &packs) {
  gf::GfObj *object = gf::GfObjUtil::getObj(handle);
  if (object != nullptr) {
    gf::GfComTransform *transform = object->getComponent<gf::GfComTransform>();
    if (transform != nullptr) {
      unknown257 = OBJECT_TYPE_OBJECT;
      unknownc0_0 = handle;
      unknown00 = packs;
      unknown80 = transform->getPosition();
      unknown25a_0 = false;
    }
  }
}

void EffectObject::SetObject(mm::mtl::FixedVector<fw::EffectPack *, 8> &packs, const char *name, const mm::Vec3 &position, const mm::Vec3 *direction, const mm::Vec3 *scale) {
  unknown00 = packs;
  unknown257 = OBJECT_TYPE_EFFECT;

  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (effectManager != nullptr) {
    u32 effect = 0;
    if (packs.empty()) {
      effect = effectManager->create(name, nullptr, true);
    } else {
      for (auto it = packs.begin(), end = packs.end(); it != end; ++it) {
        if ((*it)->searchEfb(name) != nullptr) {
          effect = effectManager->create(name, *it, true);
          break;
        }
      }
    }
    unknownc0_1 = effect;

    mm::Vec3 effectScale;
    if (scale != nullptr) {
      effectScale = *scale;
    } else {
      effectScale = mm::Vec3::unit;
    }
    if (direction != nullptr) {
      mm::Quat rotation;
      mm::unknown005(rotation, mm::Vec3::unitZ, *direction);
      mm::Vec3 euler;
      mm::unknown018(rotation, euler);
      unknowna0 = euler;
      if (effect != 0) {
        effectManager->setParam(effect, position, euler, effectScale);
      }
      unknown90 = *direction;
      unknown25a_1 = true;
    } else if (effect != 0) {
      effectManager->setParam(effect, position, effectScale);
    }

    unknown80 = position;
    unknownb0 = effectScale;
    unknown25a_0 = false;
  } else {
    unknownc0_1 = 0;
  }
}

void EffectObject::SetOneShotHitData(f32 time, bool isHitOnEnd) {
  unknownc8_0.unknown00 = time;
  unknownc8_0.unknown04 = true;
  unknownc8_0.unknown05 = isHitOnEnd;
  unknownc8_0.unknown06 = true;
  unknownc8_0.unknown07 = unknown259 == 0;
  unknown258 = HIT_TYPE_ONE_SHOT;
}

void EffectObject::SetArtsData(int artsSlot, int hit, bool isArts, u32 attackId) {
  this->unknown244 = attackId;
  this->unknown254 = artsSlot;
  this->unknown255 = hit;
  this->unknown25a_2 = isArts;
}

void EffectObject::SetBulletData(int bulletId, int bulletEffectId) {
  this->unknown250 = bulletId;
  this->unknown252 = bulletEffectId;
  unknown259 = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET), "AddAtkNum", bulletId, 1);
  if (unknown258 == HIT_TYPE_ONE_SHOT) {
    unknownc8_0.unknown07 = !unknown259;
  }
}

void EffectObject::SetIntervalHitData(f32 radius, f32 damage, bool isDamageRate, f32 interval, f32 lifespan, bool isSpecialTarget, bool isTargetFriend, bool isTargetEnemy) {
  unknownc8_1.unknown00 = damage;
  unknownc8_1.unknown04 = radius * 100.0f;
  unknownc8_1.unknown06 = lifespan;
  unknownc8_1.unknown08 = interval;
  unknownc8_1.unknown09_0 = isDamageRate;
  unknownc8_1.unknown09_1 = isSpecialTarget;
  unknownc8_1.unknown09_2 = isTargetFriend;
  unknownc8_1.unknown09_3 = isTargetEnemy;
  __builtin_memset(unknownc8_1.unknowna, 0, sizeof(unknownc8_1.unknowna));
  unknown258 = HIT_TYPE_INTERVAL;
  unknown256 = INTERVAL_HIT_FADE_FRAME;
}

void EffectObject::SetMoveParam(const EffectMoveComponent::MOVE_PARAM &param) { unknown190.Initialize(param); }

void EffectObject::SetEndEffect(const char *name) { unknown58 = name; }

bool EffectObject::CheckEnd() {
  u8 hitType = unknown258;
  if (unknown48 != gf::unknown020) {
    if (gf::GfObjUtil::getObj(unknown48) == nullptr) {
      return true;
    }
    const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown48);
    if (character == nullptr || !character->IsBattle()) {
      switch (hitType) {
      case HIT_TYPE_ONE_SHOT:
        unknownc8_0.unknown04 = false;
        unknownc8_0.unknown05 = false;
        unknownc8_0.unknown06 = false;
        unknownc8_0.unknown07 = false;
        break;
      case HIT_TYPE_INTERVAL:
        unknownc8_1.unknown06 = 0;
        unknownc8_1.unknown08 = 0xff;
        break;
      }
      return true;
    }
  }

  switch (hitType) {
  case HIT_TYPE_ONE_SHOT:
    if (unknownc8_0.unknown00 >= 0.0f) {
      return false;
    }
    break;
  case HIT_TYPE_INTERVAL:
    if (unknownc8_1.unknown06 >= 0) {
      f32 lifespan = unknownc8_1.unknown06;
      if (unknown248 >= lifespan) {
        return true;
      }
    }
    break;
  }

  switch (unknown257) {
  case OBJECT_TYPE_OBJECT: {
    if (unknownc0_0 == gf::unknown020) {
      return true;
    }
    if (gf::GfObjUtil::getObj(unknownc0_0) == nullptr) {
      return true;
    }
    const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown48);
    if (character != nullptr && character->unknownf92_2) {
      if (gf::GfObjUtil::getParentHandle(unknownc0_0) != gf::unknown020) {
        return true;
      }
    }
    break;
  }
  case OBJECT_TYPE_EFFECT: {
    if (unknownc0_1 == 0) {
      return true;
    }
    fw::EffectManager *effectManager = fw::EffectManager::get();
    if (effectManager == nullptr) {
      return true;
    }
    if (!effectManager->isExist(unknownc0_1)) {
      return true;
    }
    break;
  }
  default:
    return true;
  }

  return false;
}

bool EffectObject::IsEnd() const {
  if (!unknown25a_0) {
    return false;
  }
  return unknown24c <= 0.0f;
}

static mm::Quat unknown001(const mm::Vec3 &axis, f32 angle) {
  f32 length = axis.unknown007();
  mm::Vec3 unit;
  if (length <= 0.000001f) {
    unit = mm::Vec3::zero;
  } else {
    unit.x = axis.x * (1.0f / length);
    unit.y = axis.y * (1.0f / length);
    unit.z = axis.z * (1.0f / length);
  }
  f32 sine = sinf(angle * 0.5f);
  f32 cosine = cosf(angle * 0.5f);
  return mm::Quat(unit.x * sine, unit.y * sine, unit.z * sine, cosine);
}

void EffectObject::Update(const fw::UpdateInfo &updateInfo) {
  if (IsEnd()) {
    return;
  }
  if (unknown25a_0) {
    unknown24c -= updateInfo.unknown04;
  }
  if (CheckEnd()) {
    EndProc();
    return;
  }
  unknown248 += updateInfo.unknown04 * FRAME_RATE;
  UpdateHit(updateInfo.unknown04, updateInfo.unknown04);
  if (unknown190.unknown006() == EffectMoveComponent::MOVE_TYPE_NONE) {
    return;
  }
  mm::Vec3 previous = unknown80;
  unknown190.Update(updateInfo, previous);
  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (effectManager != nullptr) {
    mm::Vec3 position;
    position.x = previous.x + unknown190.unknown40.x;
    position.y = previous.y + unknown190.unknown40.y;
    position.z = previous.z + unknown190.unknown40.z;
    unknown80 = position;
    switch (unknown257) {
    case OBJECT_TYPE_OBJECT: {
      const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown48);
      if (character != nullptr && character->unknownf92_2) {
        gf::GfObj *object = gf::GfObjUtil::getObj(unknownc0_0);
        if (object == nullptr) {
          return;
        }
        gf::GfComTransform *transform = object->getComponent<gf::GfComTransform>();
        if (transform != nullptr) {
          transform->setPosition(position);
          f32 angle = unknown190.unknown006() == EffectMoveComponent::MOVE_TYPE_LINK_OBJ ? 25.0f * mm::DEG_TO_RAD : 70.0f * mm::DEG_TO_RAD;
          mm::Quat rotation = transform->getRotation();
          rotation.unknown007(unknown001(mm::Vec3::unitX, angle * (updateInfo.unknown04 * FRAME_RATE)));
          transform->setRotation(rotation);
        }
      }
      break;
    }
    case OBJECT_TYPE_EFFECT: {
      u32 handle = unknownc0_1;
      if (unknown25a_1) {
        mm::Vec3 direction = unknown190.unknown40;
        if (!direction.unknown003()) {
          Misc::Normalize(direction);
          mm::Quat rotation;
          mm::unknown005(rotation, mm::Vec3::unitZ, direction);
          mm::Vec3 euler;
          mm::unknown018(rotation, euler);
          if (handle != 0) {
            effectManager->setParam(handle, position, euler, unknownb0);
          }
          unknown90 = direction;
        } else if (handle != 0) {
          effectManager->setParam(handle, position, unknowna0, unknownb0);
        }
      } else if (handle != 0) {
        effectManager->setParam(handle, position, unknownb0);
      }
      break;
    }
    }
  }
  if (unknown190.unknown006() == EffectMoveComponent::MOVE_TYPE_UP && unknown190.unknown00_2.unknown00 <= 0.0f) {
    ReturnLinkObj();
  }
  if (unknown190.IsEnd(previous, unknown80, updateInfo.unknown04)) {
    EndProc();
  }
}

void EffectObject::ReturnLinkObj() {
  EffectMoveComponent::MOVE_PARAM param;
  param.unknown39 = EffectMoveComponent::MOVE_TYPE_LINK_OBJ;
  param.unknown10 = unknown190.unknown6c * 0.6f;
  param.unknown00 = mm::Vec3::unitY;
  param.unknown40_1.unknown40 = unknown48;
  gf::GfAppend *append = gf::GfObjUtil::getAppend(unknownc0_0, gf::GFATTACH_UNKNOWN_0);
  const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown48);
  param.unknown40_1.unknown48 = append->getBone(character->IsBlade() ? gf::OPTMNT_UNKNOWN_3 : gf::OPTMNT_UNKNOWN_1);
  param.unknown40_1.unknown50 = unknown80;
  s32 frame = character->GetAnimSpecialProcData(BattleCharacter::ANIM_SPDATA_TYPE_UNKNOWN_0);
  f32 time = __builtin_fmaxf(frame - unknown248, 0.0f);
  param.unknown40_1.unknown5c = time;
  f32 lifeTime = time * (1.0f / FRAME_RATE);
  param.unknown004(lifeTime);
  unknown190.Initialize(param);
  unknown24c = lifeTime;
}

void EffectObject::ReboundUp() {
  s32 frame = CharacterManager::get()->GetCharacterConst(unknown48)->GetAnimSpecialProcData(BattleCharacter::ANIM_SPDATA_TYPE_UNKNOWN_0);
  f32 distance = __builtin_fmaxf(frame - unknown248, 0.0f);
  EffectMoveComponent::MOVE_PARAM param;
  f32 time = distance * (1.0f / 3.0f);
  param.unknown39 = EffectMoveComponent::MOVE_TYPE_UP;
  param.unknown40_2 = time;
  u8 upDist = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET), "UpDist", unknown250, 1);
  f32 speed = upDist;
  if (time <= 0.0f) {
    param.unknown10 = speed;
  } else {
    param.unknown10 = speed / time;
  }
  param.unknown00 = mm::Vec3::unitY;
  f32 lifeTime = distance * (1.0f / FRAME_RATE);
  param.unknown004(lifeTime);
  unknown190.Initialize(param);
  unknown24c = lifeTime;
}

void EffectObject::HitOneShotProc() {
  if (unknown258 != HIT_TYPE_ONE_SHOT || !unknownc8_0.unknown04) {
    return;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown48);
  if (character == nullptr || unknown254 >= ARTS_SLOT_NONE) {
    return;
  }

  const ARTS_SLOT_DATA &slot = character->GetArtsSlotData(unknown254, !unknown25a_2, -1);
  ARTS_DATA arts;
  slot.GetArtsData(arts);
  CharacterParameter *parameter = character->GetCharacterParameter(true);
  if (parameter != nullptr) {
    int enhance;
    if (!character->IsBlade() && arts.unknown02_6 == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL && !arts.unknownb8_3.unknown2b_3) {
      ARTS_DATA buddyArts;
      gf::GF_OBJ_HANDLE *buddyHandle = character->GetCharacterParameterConst(true)->unknown10;
      const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(buddyHandle);
      if (buddy != nullptr) {
        const CharacterParameter *buddyParameter = buddy->GetCharacterParameterConst(true);
        if (buddyParameter != nullptr) {
          int slotIndex = slot.unknown01_6;
          buddyParameter->GetArtsPaletteDataConst(-1)->GetSlotDataConst(slotIndex, false)->GetArtsData(buddyArts);
        }
      }
      if (buddyArts.unknown00_0 != 0) {
        enhance = Utility::GetArtsEnhance(buddyArts, slot.unknown02_5);
      } else {
        enhance = Utility::GetArtsEnhance(arts, slot.unknown02_5);
      }
    } else {
      enhance = Utility::GetArtsEnhance(arts, slot.unknown02_5);
    }
    parameter->SetAdditionalEnhance(CharacterParameter::ADD_ENHANCE_TYPE_STRENGTH_RATE, enhance);
    parameter->unknown5e0_0 = true;
  }

  bool isEnable = unknown25a_3;
  if (isEnable) {
    isEnable = arts.unknown2d_0 || character->GetWeaponType(false) != WEAPON_TYPE_UNKNOWN_12;
  }
  character->unknown1107_3 = isEnable;
  character->unknown1107_2 = true;
  character->AttackProc(slot, arts, unknown255, unknown50, &unknown80, &unknown90, unknown244, unknownc8_0.unknown07);
  character->unknown1107_2 = false;
  character->unknown1107_3 = true;

  if (parameter != nullptr) {
    parameter->SetAdditionalEnhance(CharacterParameter::ADD_ENHANCE_TYPE_STRENGTH_RATE, 0);
    parameter->unknown5e0_0 = false;
  }
}

void EffectObject::EndProc() {
  if (unknown25a_0) {
    return;
  }
  unknown25a_0 = true;
  if (unknown258 != HIT_TYPE_ONE_SHOT) {
    return;
  }

  if (unknownc8_0.unknown06) {
    if (unknown58.length() <= 0) {
      if (unknownc8_0.unknown05) {
        HitOneShotProc();
        unknownc8_0.unknown00 = -1.0f;
      }
    } else {
      f32 scale = 1.0f;
      if (unknown252 != 0) {
        u32 impactScale = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET_EFFECT), "ImpactScale", unknown252, 2));
        scale = impactScale != 0 ? impactScale * 0.01f : 1.0f;
      }
      mm::Vec3 effectScale(scale, scale, scale);

      if (unknown250 != 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET);
        u16 bulletId = unknown250;
        if (mm::max(static_cast<u8>(Bdat::getValCheck(bdat, "ExpNum", bulletId, 1)), static_cast<u8>(1)) >= 2) {
          f32 delay = static_cast<u8>(Bdat::getValCheck(bdat, "ExpDelay", bulletId, 1));
          int num = static_cast<u8>(Bdat::getValCheck(bdat, "ExpNum", bulletId, 1));
          EffectManager::get()->RegisterCreateEffect(unknown00, unknown58.c_str(), unknown80, effectScale, delay, num, 1, unknown50, unknown254, unknown255, unknown25a_2, unknown244);
          return;
        }
      }

      u32 id = EffectManager::get()->CreateEffect(EffectManager::EXCLUSION_TYPE_UNKNOWN_0);
      if (id == 0) {
        return;
      }
      EffectObject *effect = EffectManager::get()->GetEffect(id);
      if (effect == nullptr) {
        return;
      }
      mm::Vec3 direction;
      direction.x = -unknown90.x;
      direction.y = -unknown90.y;
      direction.z = -unknown90.z;
      effect->SetObject(unknown00, unknown58.c_str(), unknown80, &direction, &effectScale);
      effect->unknown48 = unknown48;
      effect->SetArtsData(unknown254, unknown255, unknown25a_2, unknown244);
      effect->unknown50 = unknown50;
      effect->SetOneShotHitData(0.0f, false);
      effect->unknown25a_3 = false;
      unknown58 = "";
    }
  }

  if (unknown257 != OBJECT_TYPE_OBJECT) {
    return;
  }
  if (unknown190.unknown006() == EffectMoveComponent::MOVE_TYPE_PARABOLA && !unknownc8_0.unknown06) {
    StartNextAttack();
    return;
  }
  if (unknown259 != 0) {
    StartAdditionalAttack();
    unknown259--;
    return;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown48);
  if (character != nullptr) {
    switch (static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET), "ReboundDir", unknown250, 1))) {
    case 0:
      ReturnLinkObj();
      break;
    case 1:
      ReboundUp();
      break;
    case 2:
      if (character->unknownf92_2) {
        character->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(14), 0.0f, 0.1f, false);
      }
      break;
    }
  }

  if (unknown258 == HIT_TYPE_ONE_SHOT) {
    unknownc8_0.unknown04 = false;
  }
}

void EffectObject::UpdateHit(f32 frame, f32) {
  if (frame <= 0.0f) {
    return;
  }
  switch (unknown258) {
  case HIT_TYPE_ONE_SHOT:
    if (unknownc8_0.unknown00 >= 0.0f && unknown248 >= unknownc8_0.unknown00) {
      unknownc8_0.unknown00 = -1.0f;
      HitOneShotProc();
    }
    break;
  case HIT_TYPE_INTERVAL: {
    CharacterManager *manager = CharacterManager::get();
    BattleCharacter *attacker = manager->GetCharacterConst(unknown48);
    if (attacker == nullptr) {
      return;
    }
    mm::mtl::unknown027<EFFECT_HIT_CHARACTER_COUNT> isInRange;
    u32 step = mm::max(static_cast<u32>(frame * 4096.0f), 1u);
    for (int pass = 0; pass < 2; pass++) {
      mm::mtl::FixedVector<u8, 90> list;
      if (pass != 0) {
        if (unknownc8_1.unknown09_3) {
          u32 flags = attacker->IsPlayer() ? 11 : 10;
          Utility::GetCharacterList(list, attacker->unknown118, Utility::CHECK_CHR_NUM_MODE_ENEMY, flags);
        }
      } else if (unknownc8_1.unknown09_2) {
        u32 flags = attacker->IsEnemy() ? 11 : 10;
        Utility::GetCharacterList(list, attacker->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, flags);
      }

      u32 interval = static_cast<u32>(unknownc8_1.unknown08 * (1.0f / 30.0f) * 4096.0f);
      f32 radius = unknownc8_1.unknown04 * 0.01f;
      for (u8 id : list) {
        BattleCharacter *target = manager->GetCharacterConst(id);
        const CharacterParameter *parameter = target->GetCharacterParameterConst(true);
        if (parameter == nullptr || !Misc::CheckInRange(unknown80, target->unknown10, parameter->unknown2c + radius, true)) {
          continue;
        }
        u32 time = unknownc8_1.unknowna[id] + step;
        if (time >= interval) {
          BattleCharacter::DIRECT_DAMAGE_DATA data;
          data.unknown00 = nullptr;
          data.unknown10 = 0;
          data.unknown11 = 0;
          data.unknown12 = 0;
          data.unknown0c = unknownc8_1.unknown09_0 ? __builtin_fmaxf(parameter->GetMaxHP() * unknownc8_1.unknown00, 1.0f) : unknownc8_1.unknown00;
          if (data.unknown0c != 0) {
            data.unknown08 = 14;
            data.unknown00 = attacker;
            data.unknown10 = unknownc8_1.unknown09_1;
            target->NotifyDirectDamage(data);
          }
          time -= interval;
        }
        unknownc8_1.unknowna[id] = time;
        isInRange.unknown011(id);
      }
    }

    int i = 0;
    for (auto it = isInRange.begin(); i < EFFECT_HIT_CHARACTER_COUNT; ++it, ++i) {
      if (!*it) {
        unknownc8_1.unknowna[i] = 0;
      }
    }
    break;
  }
  }
}

void EffectObject::StartNextAttack() {
  const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown50);
  mm::Vec3 target;
  if (!Misc::GetNodePosition(unknown50, character->unknownc30.c_str(), target)) {
    if (character != nullptr) {
      target = character->unknown10;
      target.y += character->GetCharacterParameterConst(true)->unknown38;
    } else {
      target = unknown190.unknown50 * -3.5f;
      target += unknown80;
    }
  }
  mm::Vec3 way;
  way.x = target.x - unknown80.x;
  way.y = target.y - unknown80.y;
  way.z = target.z - unknown80.z;
  Misc::Normalize(way);

  EffectMoveComponent::MOVE_PARAM param;
  param.unknown39 = EffectMoveComponent::MOVE_TYPE_NORMAL;
  param.unknown00 = way;
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET);
  u16 bulletId = unknown250;
  f32 speedFirst = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "SpdFirst", bulletId, 2))) * 0.01f;
  param.unknown10 = speedFirst;
  f32 speedLast = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "SpdLast", bulletId, 2))) * 0.01f;
  param.unknown14 = speedLast;
  f32 accelStart = static_cast<u16>(Bdat::getValCheck(bdat, "AclStart", bulletId, 2));
  f32 accelTime = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "AclEnd", bulletId, 2))) - accelStart;
  param.unknown18 = accelTime <= 0.0f ? 0.0f : (speedLast - speedFirst) / accelTime;
  param.unknown1c = accelStart;
  param.unknown002((unknown80 - target).unknown007());
  if (character != nullptr) {
    param.unknown001(character->unknownf7d);
  }
  unknown190.Initialize(param);
  unknown25a_0 = false;
  if (unknown258 == HIT_TYPE_ONE_SHOT) {
    unknownc8_0.unknown04 = true;
    unknownc8_0.unknown05 = true;
    unknownc8_0.unknown06 = true;
    unknownc8_0.unknown07 = unknown259 == 0;
  }
}

void EffectObject::StartAdditionalAttack() {
  mm::Vec3 target;
  mm::Vec3 way;
  // The blocks are in the game's frame: direction and param share sp+0 (0x710007fbd8 / 0x710007fcfc), and cross and target
  // share x29-0x40 (0x710007fc3c / 0x710007fca4). Both blocks together give the 0xd0 frame.
  {
    mm::Vec3 direction = unknown190.unknown50;
    direction.x = -direction.x;
    direction.z = -direction.z;
    if (!Misc::NormalizeXZ(direction)) {
      direction = mm::Vec3::unitZ;
    }
    {
      mm::Vec3 cross;
      Misc::GetCrossDirection(direction, cross, ml::mtRandf1() < 0.5f ? Misc::CROSS_MODE_RIGHT : Misc::CROSS_MODE_LEFT);
      Misc::TurnDirectionAngle(direction, cross, ml::mtRandf1() * (50.0f * mm::DEG_TO_RAD), true);
    }
    direction.y = tanf(ml::mtRandf1(40.0f * mm::DEG_TO_RAD, 60.0f * mm::DEG_TO_RAD));
    Misc::Normalize(direction);
    target = direction * 3.5f;
    target += unknown80;
    way = direction;
    Misc::NormalizeXZ(way);
    way.y = tanf(78.0f * mm::DEG_TO_RAD);
    Misc::Normalize(way);
  }

  EffectMoveComponent::MOVE_PARAM param;
  param.unknown39 = EffectMoveComponent::MOVE_TYPE_PARABOLA;
  param.unknown00 = way;
  f32 time = __builtin_fmaxf(static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET), "AddAtkDelay", unknown250, 1)), 1.0f);
  f32 cosine = sqrtf(1.0f - way.y * way.y);
  f32 speed = Misc::CalcLengthXZ(unknown80, target) / time / cosine;
  param.unknown10 = speed;
  param.unknown14 = speed;
  param.unknown18 = 0.0f;
  // The game stores this zero explicitly (str xzr, [sp, #0x18] at 0x710007fd74 covers unknown18 and unknown1c), although the
  // constructor already zeroes it.
  param.unknown1c = 0.0f;
  param.unknown40_3.unknown40 = unknown80;
  param.unknown40_3.unknown4c = target;
  param.unknown003(Misc::CalcLengthXZ(unknown80, target));
  unknown190.Initialize(param);
  unknown25a_0 = false;
  if (unknown258 == HIT_TYPE_ONE_SHOT) {
    unknownc8_0.unknown04 = false;
    unknownc8_0.unknown05 = false;
    unknownc8_0.unknown06 = false;
    unknownc8_0.unknown07 = false;
  }
}

} // namespace btl
