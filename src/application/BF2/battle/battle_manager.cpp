#include "battle/battle_manager.h"

#include "battle/ai/ai_manager.h"
#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/blade_change_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/effect/effect_manager_battle.h"
#include "battle/hate_ring_manager.h"
#include "battle/sp_attack_manager.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/framework.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_chrenparam.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_target.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_ptr.h"

namespace btl {

constexpr int ENEMY_GROUP_ENEMY_COUNT = 8;

BattleManager::BattleManager(const gf::GfSetupParam &param) : unknown10(0.0f), unknown14(false), unknown15(true), unknown16(false), unknown17(false) { Initialize(param); }

void BattleManager::build(const gf::GfSetupParam &param) {
  // __LINE__ must be 106 as in the original file: it is an argument of operator new.
#line 106
  new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BattleManager(param);
}

BattleManager::~BattleManager() { ; }

void BattleManager::Initialize(const gf::GfSetupParam &) {
  gf::GfEvent::addEventCallback(this);
  BattleGlobal::Create();
  BtlSystemBalanceAccess::Create();
  CharacterManager::Create();
  DataManager::Create();
  BladeArtsManager::Create();
  BladeChangeManager::Create();
  SpAttackManager::Create();
  ChainAttackManager::Create();
  HateRingManager::Create();
  EffectManager::Create();
  TalkManager::Create();
  UIManager::Create();
  ai::AiManager::get().init();
  unknown14 = true;
  unknown15 = true;
}

void BattleManager::update(const fw::UpdateInfo &updateInfo) {
  fw::UpdateInfo info = updateInfo;
  if (!BattleGlobal::get()->unknown65e2_0) {
    f32 speed = fw::Framework::getLayerUpdateSpeed(4);
    info.unknown04 *= speed;
    info.unknown08 = speed * info.unknown08;
  } else {
    info.unknown04 = 0.0f;
    info.unknown08 = 0.0f;
  }

  BattleManager::get()->Update(info);
  DataManager::PreUpdate(info);
  UIManager::PreUpdate(info);
  BattleGlobal::PreUpdate(info);
  CharacterManager::PreUpdate(info);
  BladeArtsManager::PreUpdate(info);
  BladeChangeManager::PreUpdate(info);
  SpAttackManager::PreUpdate(info);
  ChainAttackManager::PreUpdate(info);
  HateRingManager::PreUpdate(info);
  EffectManager::PreUpdate(info);
  TalkManager::PreUpdate(info);
  DataManager::Update(info);
  UIManager::Update(info);
  BattleGlobal::Update(info);
  CharacterManager::Update(info);
  BladeArtsManager::Update(info);
  BladeChangeManager::Update(info);
  SpAttackManager::Update(info);
  ChainAttackManager::Update(info);
  HateRingManager::Update(info);
  EffectManager::Update(info);
  TalkManager::Update(info);
  ai::AiManager::get().update(info);
}

void BattleManager::Finalize() {
  ai::AiManager::get().destroy();
  UIManager::Destroy();
  TalkManager::Destroy();
  EffectManager::Destroy();
  HateRingManager::Destroy();
  ChainAttackManager::Destroy();
  SpAttackManager::Destroy();
  BladeChangeManager::Destroy();
  BladeArtsManager::Destroy();
  DataManager::Destroy();
  CharacterManager::Destroy();
  BtlSystemBalanceAccess::Destroy();
  BattleGlobal::Destroy();
  gf::GfEvent::removeEventCallback(this);
  unknown14 = false;
}

void BattleManager::destroy() {
  BattleManager *manager = get();
  manager->Finalize();
  delete manager;
}

bool BattleManager::isInitialized() {
  if (get() == nullptr) {
    return false;
  }

  return get()->unknown14;
}

void BattleManager::postUpdate(const fw::UpdateInfo &updateInfo) {
  if (!unknown14) {
    return;
  }

  DataManager::PostUpdate(updateInfo);
  BattleGlobal::PostUpdate(updateInfo);
  CharacterManager::PostUpdate(updateInfo);
}

void BattleManager::Update(const fw::UpdateInfo &updateInfo) {
  if (!unknown15) {
    return;
  }

  bool isGameOver = CheckGameOver(updateInfo);
  if (!isGameOver) {
    unknown16 = false;
    unknown17 = false;
  } else {
    if (!unknown17) {
      CharacterManager::get()->PlayEnemyWinVoice();
      unknown17 = true;
    }
    unknown16 = true;
    if (Utility::IsEnableDeadSequence()) {
      gf::GfPlayFactory::createPlayerDead(gf::PLAYER_DEAD_UNKNOWN_1);
      unknown16 = false;
    }
  }

  BattleGlobal *global = BattleGlobal::get();
  f32 time = unknown10 * (1.0f / 15.0f);
  global->unknown65e0_0 = isGameOver;
  global->unknown86c = time;
  CheckBattle();
  CheckTargetMode();
  CheckInBattle();
}

void BattleManager::QuestTaskProc(u32 task) {
  if (!BattleGlobal::get()->unknown65de_0) {
    return;
  }

  CharacterManager *manager = CharacterManager::get();
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_FLD_QUEST_BATTLE);
  u32 enemyLimit = Bdat::getValCheck(bdat, "ReduceEnemyHP", task, 2) & 0xffff;
  if (enemyLimit != 0) {
    u32 enemy = Bdat::getValCheck(bdat, "EnemyID", task, 2) & 0xffff;
    u32 group = Bdat::getValCheck(bdat, "EnemyGroupID", task, 2) & 0xffff;
    if (enemy == 0) {
      for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
        BattleCharacter *character = manager->GetCharacterConst(id);
        if (character != nullptr) {
          int enemyId = character->unknowncc8;
          gf::GfBdatChrEnParam *parameter = gf::GfBdatChrEnParam::get();
          for (int index = 0; index < ENEMY_GROUP_ENEMY_COUNT; index++) {
            if (enemyId == parameter->getEnemyGroupEnemyID(group, index)) {
              character->SetLimitHP(enemyLimit);
              break;
            }
          }
        }
      }
    } else {
      for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
        BattleCharacter *character = manager->GetCharacterConst(id);
        if (character != nullptr && character->unknowncc8 == enemy) {
          character->SetLimitHP(enemyLimit);
          break;
        }
      }
    }
  }

  u32 playerLimit = Bdat::getValCheck(bdat, "ReducePCHP", task, 2);
  if ((playerLimit & 0xffff) != 0) {
    for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
      BattleCharacter *character = manager->GetCharacterConst(id);
      if (character != nullptr) {
        if (character->IsControlCharacter()) {
          character->SetLimitHP(playerLimit & 0xffff);
        } else {
          character->SetLimitHP(0);
        }
      }
    }
  }
}

void BattleManager::NotifyQuestTask(u32 task) {
  BattleManager *manager = get();
  if (manager != nullptr) {
    manager->QuestTaskProc(task);
  }
}

void BattleManager::gevBattleStart() {}

void BattleManager::CheckTargetMode() {
  bool enable = false;
  if (gf::GfGameManager::isEnableFieldBattleTarget()) {
    if (BattleGlobal::get()->unknown65de_0) {
      enable = true;
    } else {
      gf::GF_OBJ_HANDLE *leaderHandle = Utility::GetLeader();
      BattleCharacter *leader = CharacterManager::get()->GetCharacterConst(leaderHandle);
      if (leader != nullptr) {
        const CharacterParameter *parameter = leader->GetCharacterParameterConst(true);
        if (parameter != nullptr) {
          enable = parameter->unknown5df_1;
        }
      }
    }
  }

  if (gf::GfGameTarget::get() != nullptr) {
    gf::GfGameTarget::get()->changeBattleTarget(enable);
  }
}

void BattleManager::gevBattleEnd() {}

void BattleManager::gevMapjump(gf::GEV gev, const gf::MapjumpCallbackInfo &) {
  if (gev == gf::GEV_UNKNOWN_2) {
    if (BattleGlobal::get() != nullptr) {
      BattleGlobal::get()->NotifyMapChange();
    }
    if (BladeArtsManager::get() != nullptr) {
      BladeArtsManager::get()->NotifyMapChange();
    }
    if (BladeChangeManager::get() != nullptr) {
      BladeChangeManager::get()->NotifyMapChange();
    }
    if (SpAttackManager::get() != nullptr) {
      SpAttackManager::get()->NotifyMapChange();
    }
    if (EffectManager::get() != nullptr) {
      EffectManager::get()->NotifyMapChange();
    }
    if (TalkManager::get() != nullptr) {
      TalkManager::get()->NotifyMapChange();
    }
    if (UIManager::get() != nullptr) {
      UIManager::get()->NotifyMapChange();
    }
  }
  unknown15 = gev == gf::GEV_UNKNOWN_7;
}

void BattleManager::CheckInBattle() {
  gf::GF_OBJ_HANDLE *leaderHandle = Utility::GetLeader();
  if (leaderHandle == gf::unknown020) {
    return;
  }

  bool isBattle = false;
  BattleGlobal *global = BattleGlobal::get();
  if (global != nullptr && global->IsEnableBattle() && !global->IsGameOver()) {
    BattleCharacter *leader = CharacterManager::get()->GetCharacterConst(leaderHandle);
    if (leader != nullptr && leader->IsBattle() && !leader->unknownf8d_3) {
      isBattle = !(leader->IsDead(0) && !leader->unknownf93_7 && leader->IsBattle()) && leader->unknown107c != 3;
    }
  }

  for (int i = 0; i < 3; i++) {
    gf::GF_OBJ_HANDLE *driverHandle = gf::GfGameParty::getHandleDriver(i);
    BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
    if (driver == nullptr) {
      continue;
    }
    if (driverHandle != leaderHandle) {
      const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
      if (isBattle || parameter->IsBuff(11)) {
        CheckInBattleCharacter(driverHandle);
      }
    }
    if (!driver->IsBattle()) {
      continue;
    }
    if (!driver->IsDead(0)) {
      if (driver->unknownf8d_3) {
        continue;
      }
      if (driver->unknown107c == 3 || driver->unknownf8e_4) {
        continue;
      }
    }
    for (int j = 0; j < 5; j++) {
      gf::GF_OBJ_HANDLE *bladeHandle = gf::GfGameParty::getHandleBlade(i, j);
      if (bladeHandle != leaderHandle) {
        CheckInBattleCharacter(bladeHandle);
      }
    }
  }
}

void BattleManager::CheckInBattleCharacter(gf::GF_OBJ_HANDLE *handle) {
  if (handle == gf::unknown020) {
    return;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr || character->IsBattle()) {
    return;
  }

  gf::GfObj *object = character->GetObject();
  if (object == nullptr) {
    return;
  }

  gf::GfObjProperty *property = gf::GfObjUtil::getProperty(handle);
  if (property != nullptr && property->unknown18->unknown00 == 0 && property->unknown18->unknown7d && !ChainAttackManager::get()->IsProc(false)) {
    gf::MsgPcBattleStart message(0);
    object->sendMessage(object, message);
  }
}

// Inferred role: ends the battle when nothing keeps it running, or starts it; returns whether it started. The leader is surprised when it was not fighting and no enemy was angry yet.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Its user is btl::BattleManager::CheckBattle (0x710000b4b8): the body written in it gives 215 and 196 of 193 instructions (6 forms), the flag written once after its single return block.
static bool updateBattleState() {
  if (!gf::GfGameManager::isBattle()) {
    if (!BattleGlobal::get()->IsEnableBattle()) {
      return false;
    }
    bool isAngry;
    if (!CharacterManager::get()->IsExistBattleEnemy(&isAngry, gf::unknown020, true)) {
      return false;
    }
    gf::GfGameManager::enterBattle(true);
    BattleGlobal::get()->BattleStartInitialize();
    TalkManager::get()->StartBattleCallback();
    bool isSurprise = false;
    if (!BattleGlobal::get()->unknown65e0_2) {
      gf::GF_OBJ_HANDLE *handle = Utility::GetLeader();
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
      if (character != nullptr) {
        isSurprise = !character->IsBattle() && !isAngry;
        if (isSurprise) {
          int level = character->GetCharacterParameterConst(true)->GetLevel();
          int difference = CharacterManager::get()->GetBattleEnemyMaxLevel(true) - level;
          TalkManager::get()->NotifyTrigger(character->unknownf7d, static_cast<TalkManager::TRIGGER>(1), difference, 0);
        }
      }
    }
    BattleGlobal::get()->unknown65e1_1 = isSurprise;
    return true;
  }

  bool isExist = CharacterManager::get()->IsExistBattleEnemy(nullptr, gf::unknown020, false);
  if (isExist && BattleGlobal::get()->IsEnableBattle()) {
    return false;
  }
  gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
  BattleGlobal *global = BattleGlobal::get();
  if (global->unknown5b38.get() != nullptr || global->unknown65df_0 || global->unknown5af0.unknown5b00.get() != nullptr || SpAttackManager::get()->unknown08.get() != nullptr ||
      ChainAttackManager::get()->IsProc(false)) {
    return false;
  }
  bool isGameOver = BattleGlobal::get()->IsGameOver();
  if (!isExist && !isGameOver) {
    if (!BattleGlobal::get()->unknown65de_3) {
      BattleGlobal::get()->ResetBGM();
    }
  } else if (isGameOver) {
    return false;
  }
  if (BladeChangeManager::get()->IsRegister(leader) || BladeArtsManager::get()->IsRegister(leader) || SpAttackManager::get()->IsRegister(leader)) {
    return false;
  }
  if (!BattleGlobal::get()->unknown65de_10) {
    if (CharacterManager::get()->IsExistHomuri() || BladeChangeManager::get()->IsProcHomuriEnd()) {
      return false;
    }
  }
  gf::GfGameManager::enterBattle(false);
  BattleGlobal::get()->BattleEndInitialize();
  CharacterManager::get()->BattleEndInitialize();
  return false;
}

void BattleManager::CheckBattle() { BattleGlobal::get()->unknown65de_1 = updateBattleState(); }

bool BattleManager::CheckGameOver(const fw::UpdateInfo &updateInfo) {
  if (!gf::GfGameManager::isPlayEvent()) {
    if (unknown16) {
      return true;
    }
    gf::GF_OBJ_HANDLE *leaderHandle = Utility::GetLeader();
    BattleCharacter *leader = CharacterManager::get()->GetCharacterConst(leaderHandle);
    if (leader != nullptr) {
      if (BattleGlobal::get()->unknown65df_7 || !CharacterManager::get()->IsExistAlivePlayer()) {
        return true;
      }
      if ((BattleGlobal::get()->unknown65de_0 || (leader->IsBattle() && !leader->unknownf8d_3)) && leader->IsDead(0)) {
        if (DataManager::get()->GetPartyGauge() < 100) {
          return true;
        }
        if (!leader->unknownf93_7 && leader->IsBattle()) {
          return true;
        }
        unknown10 += updateInfo.unknown04;
        if (unknown10 >= 15.0f) {
          mm::mtl::FixedVector<u8, 90> list;
          Utility::GetCharacterList(list, leaderHandle, Utility::CHECK_CHR_NUM_MODE_FRIEND, 26);
          CharacterManager *manager = CharacterManager::get();
          bool isRescue = false;
          for (u8 id : list) {
            if (manager->GetCharacterConst(id)->IsRescue()) {
              isRescue = true;
              break;
            }
          }
          if (!isRescue) {
            return true;
          }
        }
      } else {
        unknown10 = 0.0f;
        return false;
      }
    } else {
      unknown10 = 0.0f;
      return false;
    }
    return false;
  }
  return false;
}

} // namespace btl
