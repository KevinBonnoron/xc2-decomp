#include "battle/hate_ring_manager.h"

#include <math.h>

#include "battle/battle_global.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/misc_battle.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"

namespace btl {

constexpr int HATE_ENEMY_NUM_SHIFT = 10;

void HateRingManager::RING_DATA::Reset(bool isDestroyEffect) {
  unknown10 = gf::unknown020;
  unknown18 = -1;
  unknown1c = 0.0f;
  if (isDestroyEffect) {
    if (unknown20 != 0) {
      fw::EffectManager::get()->destroyHateRingVec(unknown20);
    }
    if (unknown24 != 0) {
      fw::EffectManager::get()->destroyHateArrow(unknown24);
    }
  }
  unknown20 = 0;
  unknown24 = 0;
  unknown00 = mm::Vec3::zero;
}

HateRingManager::HateRingManager() {
  for (u32 &effect : unknown1120) {
    effect = 0;
  }
}

HateRingManager::~HateRingManager() {}

void HateRingManager::Create() {
  // __LINE__ must be 91 as in the original file: it is an argument of operator new.
#line 91
  HateRingManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) HateRingManager();
  manager->Initialize();
}

void HateRingManager::Initialize() {}

void HateRingManager::Destroy() {
  HateRingManager *manager = get();
  manager->Finalize();
  if (manager != nullptr) {
    delete manager;
  }
}

void HateRingManager::Finalize() {
  RING_DATA *ring = unknown10;
  for (int i = 0; i < CHARACTER_COUNT; i++, ring++) {
    ring->Reset(true);
  }
}

void HateRingManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void HateRingManager::PreUpdateProc(const fw::UpdateInfo &) {}

void HateRingManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void HateRingManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  for (bool &isUsed : unknown112c) {
    isUsed = false;
  }

  if (BattleGlobal::get()->IsEnableBattle()) {
    RING_DATA *ring = unknown10;
    for (int i = 0; i < CHARACTER_COUNT; i++, ring++) {
      if (ring->unknown10 == gf::unknown020) {
        continue;
      }
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(i);
      if (character == nullptr || character->IsDead(0)) {
        ring->Reset(true);
      } else {
        unknown112c[ring->unknown18] = true;
      }
    }
    for (int i = 0; i < HATE_TARGET_COUNT; i++) {
      if (!unknown112c[i] && unknown1120[i] != 0) {
        fw::EffectManager::get()->destroyHateRing(unknown1120[i]);
        unknown1120[i] = 0;
      }
    }
  }

  RING_DATA *ring = unknown10;
  for (int i = 0; i < CHARACTER_COUNT; i++, ring++) {
    UpdateArrow(i, *ring, updateInfo.unknown04);
  }
}

void HateRingManager::UpdateArrow(int id, RING_DATA &ring, f32 time) {
  if (ring.unknown24 == 0 || ring.unknown1c < 0.0f) {
    return;
  }

  f32 rate;
  if (ring.unknown1c < 15.0f) {
    rate = ring.unknown1c * (1.0f / 15.0f);
    time *= 30.0f;
    ring.unknown1c += time;
  } else {
    rate = 1.0f;
    ring.unknown1c = -1.0f;
  }

  mm::Vec3 position;
  Misc::GetObjectTransform(ring.unknown10, position, Misc::TRANS_TYPE_POSITION);
  const CharacterParameter *parameter = CharacterManager::get()->GetCharacterConst(id)->GetCharacterParameterConst(true);
  position.y += parameter->unknown30 + 0.2f;
  mm::Vec3 targetPosition;
  if (ring.unknown00.unknown003()) {
    targetPosition = unknown10f0[ring.unknown18];
    gf::GF_OBJ_HANDLE *driverHandle = gf::GfGameParty::getHandleDriver(ring.unknown18);
    const CharacterParameter *driverParameter = CharacterManager::get()->GetCharacterConst(driverHandle)->GetCharacterParameterConst(true);
    targetPosition.y += driverParameter->unknown30 * 0.82f;
    ring.unknown00 = targetPosition;
  } else {
    targetPosition = ring.unknown00;
  }

  mm::Vec3 difference = targetPosition;
  difference -= position;
  mm::Vec3 point = difference;
  point *= rate;
  point += position;
  f32 wave = sinf(rate * 3.1415927f);
  f32 rise = mm::clamp(Misc::CalcLengthXZ(difference) * 0.25f, 2.0f, 4.0f);
  point.y += wave * rise;
  fw::EffectManager::get()->updateHateArrow(ring.unknown24, point, 0.0f, 1.0f, mm::Col4::white);
}

void HateRingManager::UpdateRing(int target, mm::Vec3 position, mm::Vec3 direction) {
  unknown10f0[target] = position;
  fw::EffectManager *effectManager = fw::EffectManager::get();
  u32 effect = unknown1120[target];
  if (unknown112c[target]) {
    if (effect != 0 || (effect = effectManager->createHateRing()) != 0) {
      f32 rotation = Misc::CalcRotY(direction);
      effectManager->updateHateRing(unknown1120[target], position, rotation, unknown112c[target], 1.0f);
    }
  } else if (effect != 0) {
    effectManager->destroyHateRing(effect);
    effect = 0;
  }
  unknown1120[target] = effect;
}

void HateRingManager::SetData(int id, gf::GF_OBJ_HANDLE *handle, int target) {
  RING_DATA &ring = unknown10[id];
  if (target < 0) {
    if (ring.unknown10 != gf::unknown020) {
      ring.Reset(true);
    }
    return;
  }

  ring.unknown10 = handle;
  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (ring.unknown18 != target) {
    if (ring.unknown18 >= 0) {
      gf::GF_OBJ_HANDLE *driverHandle = gf::GfGameParty::getHandleDriver(ring.unknown18);
      BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
      if (driver != nullptr) {
        driver->NotifyLostHateTarget(id);
      }
      gf::GF_OBJ_HANDLE *bladeHandle = gf::GfGameParty::getHandleBlade(ring.unknown18, -1);
      BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
      if (blade != nullptr) {
        blade->NotifyLostHateTarget(id);
      }
    }
    if (target >= 0) {
      int previous = ring.unknown18;
      gf::GF_OBJ_HANDLE *driverHandle = gf::GfGameParty::getHandleDriver(target);
      BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
      if (driver != nullptr) {
        driver->NotifyGetHateTarget(id, previous < 0);
      }
      gf::GF_OBJ_HANDLE *bladeHandle = gf::GfGameParty::getHandleBlade(target, -1);
      BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
      if (blade != nullptr) {
        blade->NotifyGetHateTarget(id, previous < 0);
      }
    }
    ring.unknown18 = target;
    ring.unknown1c = 0.0f;
    if (ring.unknown24 != 0) {
      effectManager->destroyHateArrow(ring.unknown24);
      ring.unknown24 = 0;
    }
    ring.unknown00 = mm::Vec3::zero;
  }

  if (unknown1120[target] == 0) {
    if (ring.unknown20 != 0) {
      effectManager->destroyHateRingVec(ring.unknown20);
      ring.unknown20 = 0;
    }
    if (ring.unknown24 != 0) {
      effectManager->destroyHateArrow(ring.unknown24);
      ring.unknown24 = 0;
    }
    ring.unknown00 = mm::Vec3::zero;
    return;
  }

  if (ring.unknown20 == 0) {
    ring.unknown20 = effectManager->createHateRingVec();
  }
  if (ring.unknown20 != 0) {
    mm::Vec3 position;
    Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION);
    mm::Vec3 direction;
    Misc::CalcDirectionXZ(unknown10f0[target], position, direction);
    f32 rotation = Misc::CalcRotY(direction);
    effectManager->updateHateRingVec(ring.unknown20, unknown10f0[target], rotation, 1.0f, mm::Col4::white);
  }
  if (ring.unknown24 == 0) {
    ring.unknown24 = effectManager->createHateArrow();
    ring.unknown1c = 0.0f;
    ring.unknown00 = mm::Vec3::zero;
    UpdateArrow(id, ring, 0.0f);
  }
}

int HateRingManager::GetTarget(gf::GF_OBJ_HANDLE *handle) const {
  const RING_DATA *ring = unknown10;
  for (int i = 0; i < CHARACTER_COUNT; i++, ring++) {
    if (ring->unknown10 == handle) {
      return ring->unknown18;
    }
  }

  return -1;
}

int HateRingManager::GetTarget(int id) const { return unknown10[id].unknown18; }

gf::GF_OBJ_HANDLE *HateRingManager::GetTargetHandle(gf::GF_OBJ_HANDLE *handle) const { return gf::GfGameParty::getHandleDriver(GetTarget(handle)); }

gf::GF_OBJ_HANDLE *HateRingManager::GetTargetHandle(int id) const { return gf::GfGameParty::getHandleDriver(GetTarget(id)); }

int HateRingManager::GetHateEnemyNum(int target) const {
  int num = 0;
  const RING_DATA *ring = unknown10;
  for (int i = 0; i < CHARACTER_COUNT; i++, ring++) {
    if (ring->unknown10 != gf::unknown020 && ring->unknown18 == target) {
      num++;
    }
  }

  return num;
}

u32 HateRingManager::GetHateEnemyNumAll() const {
  u32 nums[HATE_TARGET_COUNT] = {};
  const RING_DATA *ring = unknown10;
  for (int i = 0; i < CHARACTER_COUNT; i++, ring++) {
    if (ring->unknown10 == gf::unknown020) {
      continue;
    }

    int target = ring->unknown18;
    if (target >= 0 && target < HATE_TARGET_COUNT) {
      nums[target]++;
    }
  }

  return nums[0] | nums[1] << HATE_ENEMY_NUM_SHIFT | nums[2] << (HATE_ENEMY_NUM_SHIFT * 2);
}

} // namespace btl
