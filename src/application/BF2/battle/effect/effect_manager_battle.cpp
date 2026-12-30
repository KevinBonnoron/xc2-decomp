#include "battle/effect/effect_manager_battle.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/btl_system_balance_access.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/effect/effect_move_component.h"
#include "battle/misc_battle.h"
#include "bdat.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_mount.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_util.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep

namespace btl {

EffectManager::EffectManager() : unknown11024(1) {}

void EffectManager::Create() {
  // __LINE__ must be 57 as in the original file: it is an argument of operator new.
#line 57
  EffectManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) EffectManager();
  manager->Initialize();
}

void EffectManager::Initialize() {}

void EffectManager::Destroy() {
  EffectManager *manager = get();
  manager->Finalize();
  if (manager != nullptr) {
    delete manager;
  }
}

void EffectManager::Finalize() { DeleteAllEffect(); }

void EffectManager::NotifyMapChange() { DeleteAllEffect(); }

void EffectManager::DeleteAllEffect() {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end();) {
    EFFECT_DATA &data = unknown10[(*it).unknown04];
    data.unknown261 = false;
    data.unknown00.Initialize(0);
    it = unknownf3d0.erase(it);
  }
}

void EffectManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end();) {
    EFFECT_DATA &data = unknown10[(*it).unknown04];
    data.unknown00.Update(updateInfo);
    if (data.unknown00.IsEnd()) {
      data.unknown261 = false;
      data.unknown00.Initialize(0);
      it = unknownf3d0.erase(it);
    } else {
      ++it;
    }
  }

  for (auto it = unknown10f80.begin(); it != unknown10f80.end();) {
    REGISTER_DATA &data = unknownf900[(*it).unknown00];
    data.unknowna4 -= updateInfo.unknown04;
    while (data.unknownaf < data.unknownae && data.unknowna4 <= 0.0f) {
      for (int i = 0; i < data.unknownb0; i++) {
        u32 id = CreateEffect(EXCLUSION_TYPE_UNKNOWN_0);
        if (id == 0) {
          break;
        }
        EffectObject *effect = GetEffect(id);
        if (effect == nullptr) {
          break;
        }
        effect->SetObject(data.unknown00, data.unknown58.c_str(), data.unknown80, nullptr, &data.unknown90);
        effect->unknown48 = data.unknown48;
        effect->SetArtsData(data.unknownac, data.unknownad, data.unknownb1, data.unknowna8);
        effect->unknown50 = data.unknown50;
        effect->SetOneShotHitData(0.0f, true);
      }
      data.unknowna4 += data.unknowna0;
      data.unknownaf++;
    }
    if (data.unknownaf >= data.unknownae) {
      data.unknownb2 = false;
      it = unknown10f80.erase(it);
    } else {
      ++it;
    }
  }
}

u32 EffectManager::CreateEffect(EXCLUSION_TYPE type) {
  if (type != EXCLUSION_TYPE_UNKNOWN_0) {
    for (auto it = unknownf3d0.begin(); it != unknownf3d0.end();) {
      EFFECT_DATA &data = unknown10[(*it).unknown04];
      if (data.unknown260 == type) {
        data.unknown261 = false;
        data.unknown00.Initialize(0);
        it = unknownf3d0.erase(it);
      } else {
        ++it;
      }
    }
  }

  if (unknownf3d0.size() >= EFFECT_DATA_COUNT) {
    return 0;
  }

  int index = GetFreeDataIndex();
  u32 id = 0;
  if (index >= 0) {
    id = unknown11024;
    EFFECT_DATA &data = unknown10[index];
    data.unknown00.Initialize(id);
    data.unknown261 = true;
    data.unknown260 = type;
    PROC_DATA procData = {id, index};
    unknownf3d0.push_back(procData);
    if (id != static_cast<u32>(-1)) {
      unknown11024++;
    } else {
      unknown11024 = 1;
    }
  }

  return id;
}

// Inferred role: effect name suffixes of the attributes; original name unknown.
static const char *const unknown001[] = {"", "fire", "water", "wind", "earth", "volt", "ice", "light", "dark"};

// Inferred role: number of targets of a bullet; original name unknown.
constexpr int BULLET_TARGET_UNKNOWN_70 = 70;

// Inferred role: effect name with the suffix of the attribute; original name unknown.
static void unknown002(mm::mtl::FixStr<32> &str, const char *name, const char *suffix) {
  if (suffix != nullptr) {
    str.format("%s_%s", name, suffix);
  } else {
    str = name;
  }
}

// Inferred role: scale column of a bullet effect in hundredths, 1.0 when unset; original name unknown.
static f32 unknown003(u8 *bdat, const char *name, int id) {
  u32 value = static_cast<u16>(Bdat::getValCheck(bdat, name, id, 2));
  return value != 0 ? value * 0.01f : 1.0f;
}

void EffectManager::CreateBullet(int artsSlot, const ARTS_DATA &arts, int hit, u32 attackId, int attribute, gf::GF_OBJ_HANDLE *attacker, gf::GF_OBJ_HANDLE *target, const mm::Vec3 &position,
                                 const mm::Vec3 &direction, bool isFinish) {
  int bulletId = arts.unknown10_0;
  if (bulletId == 0) {
    return;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(attacker);
  if (character == nullptr) {
    return;
  }

  u8 *bulletBdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET);
  u8 *effectBdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET_EFFECT);
  int isBall = Bdat::getFlagVal(bulletBdat, "Flag", bulletId, "Ball");
  gf::GF_OBJ_HANDLE *ball;
  int count;
  if (isBall) {
    ball = gf::GfMountManager::getOptionRight(attacker, gf::GFATTACH_UNKNOWN_0);
    if (ball == gf::unknown020) {
      ball = gf::GfMountManager::getOptionLeft(attacker, gf::GFATTACH_UNKNOWN_0);
    }
    count = 1;
  } else {
    count = arts.unknown12_7;
    if (count == 0) {
      return;
    }
    ball = gf::unknown020;
  }

  int effectId = arts.unknown11_4;
  mm::mtl::FixedVector<fw::EffectPack *, 8> packs;
  bool isPackRequired = true;
  if (effectId != 0) {
    gf::GfComEffectCaster *caster = character->GetEffectCaster();
    if (caster == nullptr) {
      return;
    }
    switch (static_cast<u8>(Bdat::getValCheck(effectBdat, "EffPack", effectId, 1))) {
    case 0:
      if (caster->unknown38 != nullptr) {
        packs.push_back(caster->unknown38);
      }
      break;
    case 1:
      caster->getWeaponEffectPack(packs, static_cast<u8>(Bdat::getValCheck(effectBdat, "WpnType", effectId, 1)), attribute);
      break;
    case 2:
      isPackRequired = false;
      break;
    }
  }
  if (isPackRequired && packs.empty() && !isBall) {
    return;
  }

  const char *suffix = effectId != 0 && Bdat::getFlagVal(effectBdat, "Flag", effectId, "Atr") != 0 ? unknown001[attribute] : nullptr;
  u8 moveType = Bdat::getValCheck(bulletBdat, "MoveType", bulletId, 1);
  EffectMoveComponent::MOVE_TYPE type;
  switch (moveType) {
  case 0:
    type = EffectMoveComponent::MOVE_TYPE_NORMAL;
    break;
  case 1:
    type = EffectMoveComponent::MOVE_TYPE_PARABOLA;
    break;
  case 2:
    type = EffectMoveComponent::MOVE_TYPE_HOMING;
    break;
  default:
    type = EffectMoveComponent::MOVE_TYPE_NONE;
    break;
  }
  mm::mtl::FixStr<32> bulletName;
  mm::mtl::FixStr<32> muzzleName;
  mm::mtl::FixStr<32> impactName;
  if (effectId != 0) {
    if (!isBall) {
      const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(effectBdat, "Bullet", effectId, 7));
      if (name[0] == '\0') {
        return;
      }
      unknown002(bulletName, name, suffix);
    }
    const char *muzzle = reinterpret_cast<const char *>(Bdat::getValCheck(effectBdat, "Muzzle", effectId, 7));
    if (muzzle[0] != '\0') {
      unknown002(muzzleName, muzzle, suffix);
    }
    const char *impact = reinterpret_cast<const char *>(Bdat::getValCheck(effectBdat, "Impact", effectId, 7));
    if (impact[0] != '\0') {
      unknown002(impactName, impact, suffix);
    }
  }

  mm::Vec3 origin = position;
  if (isBall) {
    gf::GfObj *object = gf::GfObjUtil::getObj(ball);
    if (object != nullptr) {
      gf::GfComTransform *transform = object->getComponent<gf::GfComTransform>();
      if (transform != nullptr) {
        origin = transform->getPosition();
      }
    }
  }

  f32 bulletScale = effectId != 0 ? unknown003(effectBdat, "BulletScale", effectId) : 1.0f;
  mm::Vec3 scale(bulletScale, bulletScale, bulletScale);

  gf::GF_OBJ_HANDLE *targets[BULLET_TARGET_UNKNOWN_70];
  bool isMulti = arts.unknown13_7;
  int targetCount;
  if (!isMulti) {
    targets[0] = target;
    targetCount = 1;
  } else {
    targetCount = character->CheckHitTarget(target, arts, attackId, targets, nullptr, nullptr, true);
  }

  mm::Vec3 way;
  mm::Vec3 targetPosition;
  EffectMoveComponent::MOVE_PARAM param;
  gf::GF_OBJ_HANDLE *previous = gf::unknown020;
  for (int i = 0; i < count; i++) {
    gf::GF_OBJ_HANDLE *handle = target;
    if (isMulti) {
      bool isFinishTarget = i == 0 && isFinish;
      if (targetCount > 0 && !isFinishTarget) {
        handle = targetCount <= 1 ? targets[0] : targets[(ml::mtRand() >> 3) % targetCount];
      }
    }
    const BattleCharacter *targetCharacter = CharacterManager::get()->GetCharacterConst(handle);
    if (targetCharacter == nullptr) {
      continue;
    }

    if (handle != previous || arts.unknown14_0 != 0) {
      if (type == EffectMoveComponent::MOVE_TYPE_NORMAL || type == EffectMoveComponent::MOVE_TYPE_PARABOLA || type == EffectMoveComponent::MOVE_TYPE_HOMING) {
        if (!Misc::GetNodePosition(handle, targetCharacter->unknownc30.c_str(), targetPosition)) {
          targetPosition = targetCharacter->unknown10;
          targetPosition.y += targetCharacter->GetCharacterParameterConst(true)->unknown38;
        }
      }

      if (arts.unknown14_0 != 0) {
        way = direction;
        f32 angle = static_cast<u32>(arts.unknown14_0) * mm::DEG_TO_RAD;
        angle *= ml::mtRandf1();
        mm::Vec3 random;
        Misc::RandomVector(random);
        Misc::TurnDirectionAngle(way, random, angle, true);
      } else if (type == EffectMoveComponent::MOVE_TYPE_NORMAL || type == EffectMoveComponent::MOVE_TYPE_PARABOLA) {
        mm::Vec3 toTarget;
        toTarget.x = targetPosition.x - origin.x;
        toTarget.y = targetPosition.y - origin.y;
        toTarget.z = targetPosition.z - origin.z;
        Misc::Normalize(toTarget);
        int maxAngle = static_cast<u8>(Bdat::getValCheck(bulletBdat, "BltMaxAng", bulletId, 1));
        if (maxAngle == 0) {
          maxAngle = BtlSystemBalanceAccess::get()->unknowne6;
        }
        f32 angle = maxAngle * mm::DEG_TO_RAD;
        way = direction;
        Misc::TurnDirectionAngle(way, toTarget, angle, false);
        if (type != EffectMoveComponent::MOVE_TYPE_NORMAL) {
          f32 angle = Misc::CalcAngle(way, mm::Vec3::unitY, false) * (35.0f / 90.0f);
          Misc::TurnDirectionAngle(way, mm::Vec3::unitY, angle, true);
        }
      } else {
        way = direction;
      }
      param.unknown39 = type;

      if (param.unknown39 != EffectMoveComponent::MOVE_TYPE_NONE) {
        param.unknown00 = way;
        param.unknown10 = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bulletBdat, "SpdFirst", bulletId, 2))) * 0.01f;
        f32 speedLast = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bulletBdat, "SpdLast", bulletId, 2))) * 0.01f;
        param.unknown14 = speedLast;
        f32 accelStart = static_cast<u16>(Bdat::getValCheck(bulletBdat, "AclStart", bulletId, 2));
        f32 accelTime = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bulletBdat, "AclEnd", bulletId, 2))) - accelStart;
        param.unknown18 = accelTime <= 0.0f ? 0.0f : (speedLast - param.unknown10) / accelTime;
        param.unknown1c = accelStart;

        int targetId = targetCharacter->unknownf7d;
        switch (type) {
        case EffectMoveComponent::MOVE_TYPE_NORMAL:
          param.unknown002((origin - targetPosition).unknown007());
          param.unknown001(targetId);
          param.unknown004(6.0f);
          break;
        case EffectMoveComponent::MOVE_TYPE_HOMING: {
          f32 time = Misc::CalcLength(origin, targetPosition) / speedLast + 120.0f;
          param.unknown40_0.unknown40 = handle;
          param.unknown40_0.unknown54 = time;
          param.unknown40_0.unknown58 = 0.0f;
          param.unknown40_0.unknown5c = 15.0f * mm::DEG_TO_RAD;
          param.unknown40_0.unknown60 = 0.5f * mm::DEG_TO_RAD;
          param.unknown001(targetId);
          param.unknown004(time * (1.0f / FRAME_RATE) + 1.0f);
          param.unknown005(0.5f);
          break;
        }
        case EffectMoveComponent::MOVE_TYPE_PARABOLA: {
          param.unknown40_3.unknown40 = origin;
          param.unknown40_3.unknown4c = targetPosition;
          param.unknown003(Misc::CalcLengthXZ(origin, targetPosition));
          param.unknown001(targetId);
          param.unknown004(4.0f);
          f32 speed = param.unknown10 > speedLast ? param.unknown10 : speedLast;
          if (speed <= 0.0f) {
            speed = 0.2f;
          }
          param.unknown10 = speed;
          break;
        }
        default:
          break;
        }
      }
    }

    u32 id = CreateEffect(EXCLUSION_TYPE_UNKNOWN_0);
    if (id == 0) {
      return;
    }
    EffectObject *effect = GetEffect(id);
    if (effect == nullptr) {
      return;
    }
    if (isBall) {
      effect->SetObject(ball, packs);
      if (character->unknownf92_2) {
        gf::GfMountManager::execMount(attacker, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_0);
      }
    } else {
      effect->SetObject(packs, bulletName.c_str(), origin, &way, &scale);
    }
    effect->unknown48 = attacker;
    effect->SetArtsData(artsSlot, hit, arts.unknown2d_0, attackId);
    effect->SetBulletData(bulletId, effectId);
    effect->unknown50 = handle;
    if (param.unknown39 != EffectMoveComponent::MOVE_TYPE_NONE) {
      effect->SetMoveParam(param);
    }
    if (impactName.length() > 0) {
      effect->SetEndEffect(impactName.c_str());
    }
    previous = handle;
  }

  if (muzzleName.length() > 0) {
    u32 id = CreateEffect(EXCLUSION_TYPE_UNKNOWN_0);
    if (id == 0) {
      return;
    }
    EffectObject *effect = GetEffect(id);
    if (effect == nullptr) {
      return;
    }
    f32 muzzleScale = effectId != 0 ? unknown003(effectBdat, "MuzzleScale", effectId) : 1.0f;
    mm::Vec3 scaleVector(muzzleScale, muzzleScale, muzzleScale);
    effect->SetObject(packs, muzzleName.c_str(), origin, &direction, &scaleVector);
    effect->unknown48 = attacker;
    effect->unknown258 = EffectObject::HIT_TYPE_NONE;
  }
}

void EffectManager::RegisterCreateEffect(mm::mtl::FixedVector<fw::EffectPack *, 8> &packs, const char *name, const mm::Vec3 &position, const mm::Vec3 &scale, f32 interval, int count, int num,
                                         gf::GF_OBJ_HANDLE *target, int artsSlot, int hit, bool isArts, u32 attackId) {
  if (name == nullptr || name[0] == '\0') {
    return;
  }
  if (unknown10f80.size() >= REGISTER_DATA_COUNT) {
    return;
  }

  int index = -1;
  for (int i = 0; i < REGISTER_DATA_COUNT; i++) {
    bool isUsed = unknownf900[i].unknownb2;
    if (!isUsed) {
      index = i;
      break;
    }
  }
  if (index < 0) {
    return;
  }

  REGISTER_DATA &data = unknownf900[index];
  if (interval < 1.0f) {
    interval = 1.0f;
  }
  data.unknown80 = position;
  data.unknown90 = scale;
  data.unknown00 = packs;
  data.unknown50 = target;
  data.unknown58 = name;
  data.unknowna0 = interval;
  data.unknowna4 = 0.0f;
  data.unknowna8 = attackId;
  data.unknownac = artsSlot;
  data.unknownad = hit;
  data.unknownae = count;
  data.unknownaf = 0;
  data.unknownb0 = num;
  data.unknownb1 = isArts;
  data.unknownb2 = true;

  REGISTER_PROC_DATA procData = {static_cast<u8>(index)};
  unknown10f80.push_back(procData);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: "Point" column of a circle; user EffectManager::CreateCircleEffect (0x710007bac8). Without it: a cast at the test and a u8 local before or inside the block (3 forms, 214 of 216
// aligned).
static inline u8 getCirclePoint(u8 *bdat, int circleId) { return Bdat::getValCheck(bdat, "Point", circleId, 1); }

// Inferred role: "Target" column of a circle; original names unknown.
enum class CIRCLE_TARGET : u16 {
  UNKNOWN_0,
  UNKNOWN_1,
  UNKNOWN_2,
  UNKNOWN_3,
  UNKNOWN_4,
  UNKNOWN_5,
};

void EffectManager::CreateCircleEffect(int circleId, gf::GF_OBJ_HANDLE *attacker, gf::GF_OBJ_HANDLE *) {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_CIRCLE);
  const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "Effect", circleId, 7));
  if (name == nullptr) {
    return;
  }
  const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(attacker);
  if (character == nullptr) {
    return;
  }

  mm::Vec3 position;
  bool isPointSet = false;
  if (getCirclePoint(bdat, circleId) == 1) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr && Misc::GetObjectTransform(parameter->unknown10, position, Misc::TRANS_TYPE_POSITION)) {
      f32 height = character->GetPosLandHeight(position, 1.0f, -1.0f);
      if (height > position.y - 2999.0f) {
        position.y = height;
        isPointSet = true;
      }
    }
  }
  if (!isPointSet) {
    position = character->unknown10;
    f32 height = character->GetPosLandHeight(position, 1.0f, -1.0f);
    if (height > position.y - 2999.0f) {
      position.y = height;
    }
  }

  u32 id = CreateEffect(static_cast<EXCLUSION_TYPE>(circleId < 3 ? circleId : 3));
  if (id == 0) {
    return;
  }
  EffectObject *effect = GetEffect(id);
  if (effect == nullptr) {
    return;
  }
  mm::mtl::FixedVector<fw::EffectPack *, 8> packs;
  effect->SetObject(packs, name, position, nullptr, nullptr);
  effect->unknown48 = attacker;

  f32 radius = static_cast<u8>(Bdat::getValCheck(bdat, "Radius", circleId, 1));
  f32 damage = static_cast<u16>(Bdat::getValCheck(bdat, "Damage", circleId, 2));
  f32 interval = static_cast<u8>(Bdat::getValCheck(bdat, "Interval", circleId, 1));
  f32 lifespan = static_cast<u16>(Bdat::getValCheck(bdat, "Lifespan", circleId, 2));
  CIRCLE_TARGET targetType = static_cast<CIRCLE_TARGET>(Bdat::getValCheck(bdat, "Target", circleId, 2));

  bool isSpecialTarget = false;
  switch (targetType) {
  case CIRCLE_TARGET::UNKNOWN_3:
  case CIRCLE_TARGET::UNKNOWN_4:
  case CIRCLE_TARGET::UNKNOWN_5:
    isSpecialTarget = true;
    break;
  default:
    break;
  }
  bool isAllyTarget = false;
  switch (targetType) {
  case CIRCLE_TARGET::UNKNOWN_0:
  case CIRCLE_TARGET::UNKNOWN_2:
  case CIRCLE_TARGET::UNKNOWN_3:
  case CIRCLE_TARGET::UNKNOWN_5:
    isAllyTarget = true;
    break;
  default:
    break;
  }
  bool isOpponentTarget = false;
  switch (targetType) {
  case CIRCLE_TARGET::UNKNOWN_1:
  case CIRCLE_TARGET::UNKNOWN_2:
  case CIRCLE_TARGET::UNKNOWN_4:
  case CIRCLE_TARGET::UNKNOWN_5:
    isOpponentTarget = true;
    break;
  default:
    break;
  }
  bool isTargetFriend = isAllyTarget;
  bool isTargetEnemy = isOpponentTarget;
  if (!character->IsPlayer()) {
    isTargetFriend = isOpponentTarget;
    isTargetEnemy = isAllyTarget;
  }
  effect->SetIntervalHitData(radius, damage, false, interval, lifespan, isSpecialTarget, isTargetFriend, isTargetEnemy);
}

EffectObject *EffectManager::GetEffect(u32 id) {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end(); ++it) {
    if ((*it).unknown00 == id) {
      EFFECT_DATA &data = unknown10[(*it).unknown04];
      if (data.unknown00.unknown240 == id) {
        return &data.unknown00;
      }
    }
  }
  return nullptr;
}

bool EffectManager::IsExistChrHitEffect(gf::GF_OBJ_HANDLE *handle) const {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end(); ++it) {
    const EFFECT_DATA &data = unknown10[(*it).unknown04];
    if (data.unknown261 && data.unknown00.unknown48 == handle && data.unknown00.unknown258 != 0) {
      return true;
    }
  }
  for (auto it = unknown10f80.begin(); it != unknown10f80.end(); ++it) {
    const REGISTER_DATA &data = unknownf900[(*it).unknown00];
    if (data.unknownb2 && data.unknown48 == handle) {
      return true;
    }
  }
  return false;
}

void EffectManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void EffectManager::PreUpdateProc(const fw::UpdateInfo &) {}

int EffectManager::GetFreeDataIndex() const {
  for (int i = 0; i < EFFECT_DATA_COUNT; i++) {
    bool isUsed = unknown10[i].unknown261;
    if (!isUsed) {
      return i;
    }
  }
  return -1;
}

void EffectManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

} // namespace btl

template mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::iterator
    mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::erase(mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::iterator);
template mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::~FixedList();

template mm::mtl::PtrSingleton<btl::EffectManager>::~PtrSingleton();
