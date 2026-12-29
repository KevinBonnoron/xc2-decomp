#include "battle/data_manager_battle.h"

#include <string.h>

#include "battle/battle_global.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/elemental_combo_manager.h"
#include "battle/misc_battle.h"
#include "battle/talk_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/menu/object/gf_menu_obj_party_status.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"

namespace btl {

constexpr int ENEMY_GROUP_NUM = 35;
constexpr int ENEMY_GROUP_INDEX_OFFSET = 3;
constexpr u16 GROUP_FLAGS_PERMIT = 0x2006;
constexpr int PARTY_COUNT = 3;
constexpr int POUCH_COUNT = 3;
constexpr int KAKUSEI_BDAT_ID_UNKNOWN_3EB = 0x3eb;

DataManager::DataManager() : unknown131d0(), unknown13284(0.0f), unknown13288(0.0f), unknown1328c(0.0f), unknown13290(nullptr) {
  unknown13298 = gf::unknown020;
  unknown132a0 = -1;
  memset(unknown7358, 0, sizeof(unknown7358));
  unknown132a1 = 0;
  unknown132a2 = 0;
  unknown132a3 = 0;
  unknown132a4 = 0;
  for (int i = 0; i < 3; i++) {
    unknown132a5[i] = false;
  }
  unknown132a8 = false;
  unknown132a9 = false;
  for (int i = 0; i < 38; i++) {
    unknown10758[i].unknownfe = i;
  }
}

DataManager::~DataManager() {}

template <size_t N> static void unknown002(const mm::mtl::FixedVector<u8, N> &ids, ARTS_DATA *cache, const ARTS_DATA *used, u8 age) { // Inferred role: ageCache; original name unknown.
  for (const u8 *it = ids.begin(); it != ids.end(); ++it) {
    ARTS_DATA &data = cache[*it];
    if (&data == used) {
      data.unknown28 = 0;
    } else if (data.unknown28 < age) {
      data.unknown28++;
    }
  }
}

void DataManager::Destroy() {
  DataManager *manager = get();
  manager->Finalize();
  if (manager != nullptr) {
    delete manager;
  }
}

void DataManager::Finalize() {
  if (unknown13290 != nullptr) {
    unknown13290->release();
    unknown13290 = nullptr;
  }
}

void DataManager::InitializeComboRequestUI() {
  if (unknown13290 == nullptr) {
    unknown13290 = gf::GfMenuCallContext::create();
    if (unknown13290 != nullptr) {
      gf::GfMenuObjPartyStatus::attachComboRequest(unknown13290);
    }
  }
}

int DataManager::RegisterCharacterParameter(gf::GF_OBJ_HANDLE *handle) {
  if (Misc::GetPartyID(handle) != -1) {
    CharacterParameter *parameter = const_cast<CharacterParameter *>(SearchCharacterParameterConst(handle, false));
    if (parameter != nullptr) {
      int id = parameter->unknown59c;
      parameter->Initialize(handle);
      parameter->unknown59c = id;
      return id;
    }
    for (int i = 0; i < PLAYER_PARAMETER_COUNT; i++) {
      if (unknown08[i].unknown08 == gf::unknown020) {
        unknown08[i].Initialize(handle);
        unknown08[i].unknown59c = i;
        return i;
      }
    }
  } else {
    for (int i = 0; i < CHARACTER_COUNT - CHARACTER_PLAYER_COUNT; i++) {
      if (unknown7358[i] == nullptr) {
        // __LINE__ must be 239 as in the original file: it is an argument of operator new.
#line 239
        EnemyParameter *parameter = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) EnemyParameter();
        unknown7358[i] = parameter;
        parameter->Initialize(handle);
        parameter->unknown59c = i + 1000;
        return i + 1000;
      }
    }
  }
  return -1;
}

void DataManager::UnregisterCharacterParameter(int id) {
  if (!(id >= 1000)) {
    bool reset = Utility::IsThirdCharacter(unknown08[id].unknown08) || (unknown08[id].m_invalidTarget && gf::GfDataBlade::isDummyBlade(unknown08[id].unknown24));
    CharacterParameter *parameter = const_cast<CharacterParameter *>(GetCharacterParameterConst(id));
    if (reset) {
      parameter->Reset();
    } else {
      parameter->unknown5df_0 = false;
    }
  } else {
    int index = id - 1000;
    if (static_cast<u32>(index) < CHARACTER_COUNT - CHARACTER_PLAYER_COUNT) {
      if (unknown7358[index] != nullptr) {
        delete unknown7358[index];
        unknown7358[index] = nullptr;
      }
    }
  }
}

void DataManager::UpdateCacheID(const ARTS_DATA *cache) const {
  if (cache == nullptr) {
    return;
  }

  u8 age = cache->unknown28;
  switch (cache->unknown02_6) {
  case ARTS_DATA::DATA_TYPE_DRIVER:
  default:
    unknown002(unknown7588, unknown75d8, cache, age);
    break;
  case ARTS_DATA::DATA_TYPE_BLADE:
    unknown002(unknownb0c0, unknownb0f0, cache, age);
    break;
  case ARTS_DATA::DATA_TYPE_ENEMY:
    unknown002(unknownd0a8, unknownd0d0, cache, age);
    break;
  case ARTS_DATA::DATA_TYPE_BLADE_SPECIAL:
    unknown002(unknownec00, unknownec28, cache, age);
    break;
  }
}

void DataManager::FluctuatePartyGauge(int value, int partyId) {
  f32 gauge;
  bool isRevise = false;
  if (value < 10000) {
    gauge = static_cast<s16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_PARTY_GAUGE), "Param", value, 5));
    if (value == 5) {
      f32 bonus = gf::GfGameManager::getOwnerBonus()->unknown00[12] * 0.01f;
      mm::clampRef(bonus, 0.0f, 1.0f);
      gauge *= 1.0f / (bonus + 1.0f);
    } else {
      isRevise = true;
    }
  } else {
    const f32 gauges[] = {-100.0f, -300.0f, 300.0f, 300.0f};
    int index = value - 10000;
    gauge = index >= 0 && index < 4 ? gauges[index] : -300.0f;
  }
  AddPartyGauge(gauge, partyId, isRevise);
}

void DataManager::AddPartyGauge(f32 value, int partyId, bool isNotify) {
  if (value > 0.0f && partyId >= 0 && partyId < PARTY_COUNT) {
    value += GetPouchBuffParam(5, partyId) * 0.01f * value;
  }

  int gauge = GetPartyGauge();
  if (isNotify) {
    int level = gauge / 100;
    const BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
    f32 rate = balance->unknown86[mm::min(2, level)] * 0.01f;
    value *= rate;
  }

  f32 total = value + unknown1328c;
  int add = total;
  unknown1328c = total - add;
  if (add != 0) {
    SetPartyGauge(gauge + add, isNotify);
  }
}

void DataManager::SetPartyGauge(int partyGauge, bool isNotify) {
  if (ChainAttackManager::get()->IsProc(false) && !ChainAttackManager::get()->IsResult()) {
    return;
  }
  if (BattleGlobal::get()->IsGameOver()) {
    return;
  }

  int current = GetPartyGauge();
  if (partyGauge <= 0) {
    partyGauge = 0;
    if (unknown1328c < 0.0f) {
      unknown1328c = 0.0f;
    }
  } else if (partyGauge >= 300) {
    if (unknown1328c > 0.0f) {
      unknown1328c = 0.0f;
    }
    partyGauge = 300;
  }

  gf::GfGameParty::setPartyGauge(partyGauge);
  if (isNotify && partyGauge > current && !ChainAttackManager::get()->IsProc(false)) {
    int stage;
    for (stage = 3; stage > 0; stage--) {
      if (partyGauge >= stage * 100 && current < stage * 100) {
        break;
      }
    }
    if (stage > 0) {
      gf::GF_OBJ_HANDLE *leaderHandle = Utility::GetLeader();
      BattleCharacter *leader = CharacterManager::get()->GetCharacterConst(leaderHandle);
      if (leader != nullptr && leader->IsBattle() && !leader->IsDead(0)) {
        TalkManager::get()->NotifyTrigger(leader->unknownf7d, TalkManager::TRIGGER_UNKNOWN_10, stage, 0);
      }
    }
    if (partyGauge >= 300 && Utility::IsSatisfyCondition(2)) {
      TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_4, 4, 0);
    }
  }
}

void DataManager::SetElementalEffect(int effect, int id) {
  if (effect != 0) {
    CharacterManager *manager = CharacterManager::get();
    BattleCharacter *character = manager->GetCharacterConst(id);
    if (character == nullptr || !character->IsEnemy()) {
      return;
    }
    f32 rate = character->GetFriendEnhanceRate(160, false);
    if (!(rate > 0.0f && ml::mtRandf1() <= rate)) {
      unknown132a3 = effect;
      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_EFFECT);
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, 11);
      if (list.empty()) {
        return;
      }
      bool isFound = false;
      for (u8 targetId : list) {
        BattleCharacter *target = manager->GetCharacterConst(targetId);
        if (target != nullptr) {
          target->CreateElementalEffect(effect);
          u8 name = Bdat::getValCheck(bdat, "Name", effect, 1);
          isFound = true;
          if (name) {
            u32 textId = name;
            gf::GfMenuObjDamageBuff::OpenParam param;
            param.unknown00 = 1;
            param.unknown04 = 0;
            param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTALEFFECT_MS);
            param.unknown18 = textId;
            param.unknown20 = target->unknown10;
            param.unknown20.y += target->GetCharacterParameterConst(true)->unknown38;
            gf::GfMenuObjDamageBuff::open(param);
          }
        }
      }
      if (isFound) {
        u8 se = Bdat::getValCheck(bdat, "SE", effect, 1);
        character->PlaySE(BTL_SE_HIT, se, nullptr, true);
      }
      return;
    }
  }
  unknown132a3 = 0;
}

f32 DataManager::GetPouchBuffParam(int type, int pouch) const {
  if (pouch > 2) {
    return 0.0f;
  }

  return unknown131d0[pouch].unknown00[type];
}

int DataManager::GetPartyGauge() const { return gf::GfGameParty::getPartyGauge(); }

bool DataManager::IsPouchBuffTiming(int pouch) const {
  if (pouch > 2) {
    return false;
  }

  return unknown131d0[pouch].unknown3b;
}

int DataManager::RegisterEnemyGroup(gf::GF_OBJ_HANDLE *leader, gf::GF_OBJ_HANDLE *member) {
  if (leader == gf::unknown020 || member == gf::unknown020) {
    return -1;
  }

  for (int i = 0; i < ENEMY_GROUP_NUM; i++) {
    if (unknown12e88[i].unknown00 == gf::unknown020) {
      unknown12e88[i].unknown00 = leader;
      unknown12e88[i].unknown08 = member;
      return i + ENEMY_GROUP_INDEX_OFFSET;
    }
  }

  return -1;
}

int DataManager::GetEnemyGroupIndex(gf::GF_OBJ_HANDLE *handle) {
  if (handle == gf::unknown020) {
    return -1;
  }

  int index = -1;
  for (int i = 0; i < ENEMY_GROUP_NUM; i++) {
    if (unknown12e88[i].unknown00 == handle || unknown12e88[i].unknown08 == handle) {
      index = i + ENEMY_GROUP_INDEX_OFFSET;
      break;
    }
  }

  return index;
}

void DataManager::ReleaseEnemyGroup(gf::GF_OBJ_HANDLE *handle) {
  int index = GetEnemyGroupIndex(handle);
  if (index < 0) {
    return;
  }
  ENEMY_GROUP_DATA &groupData = unknown12e88[index - ENEMY_GROUP_INDEX_OFFSET];
  if (groupData.unknown00 == handle) {
    groupData.unknown10 = true;
  } else if (groupData.unknown08 == handle) {
    groupData.unknown11 = true;
  }
  if (!groupData.unknown10 || !groupData.unknown11) {
    return;
  }
  groupData.unknown08 = gf::unknown020;
  groupData.unknown00 = gf::unknown020;
  groupData.unknown10 = false;
  groupData.unknown11 = false;
  unknown10758[index].unknown105_5 = false;
}

void DataManager::DeleteElementalEffect() { unknown132a3 = 0; }

void DataManager::PreUpdate(const fw::UpdateInfo &updateInfo) {
  if (get() != nullptr) {
    get()->PreUpdateProc(updateInfo);
  }
}

void DataManager::PreUpdateProc(const fw::UpdateInfo &updateInfo) {
  for (int i = 0; i < PLAYER_PARAMETER_COUNT; i++) {
    if (unknown08[i].unknown08 != gf::unknown020) {
      unknown08[i].PreUpdate(updateInfo);
    }
  }
  for (EnemyParameter *parameter : unknown7358) {
    if (parameter != nullptr && parameter->unknown08 != gf::unknown020) {
      parameter->PreUpdate(updateInfo);
    }
  }
}

void DataManager::Update(const fw::UpdateInfo &updateInfo) {
  if (get() != nullptr) {
    get()->UpdateProc(updateInfo);
  }
}

void DataManager::UpdateElementalEffect(f32) {
  if (!BattleGlobal::get()->unknown65de_0) {
    unknown132a3 = 0;
  }
}

void DataManager::SetSpecialEffects(int effect, bool isEnable) { unknown132a5[effect] = isEnable; }

void DataManager::ResetRequestPermit() {
  unknown13298 = reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1);
  unknown132a0 = -1;
  unknown132a1 = 0;
  unknown132a2 = 0;
  unknown132a8 = false;
}

void DataManager::PostUpdate(const fw::UpdateInfo &updateInfo) { get()->PostUpdateProc(updateInfo); }

void DataManager::PostUpdateProc(const fw::UpdateInfo &updateInfo) {
  for (int i = 0; i < PLAYER_PARAMETER_COUNT; i++) {
    if (unknown08[i].unknown08 != gf::unknown020) {
      unknown08[i].PostUpdate(updateInfo);
    }
  }
  for (EnemyParameter *parameter : unknown7358) {
    if (parameter != nullptr && parameter->unknown08 != gf::unknown020) {
      parameter->PostUpdate(updateInfo);
    }
  }
}

bool DataManager::IsSpecialEffects(int effect) const { return unknown132a5[effect]; }

bool DataManager::IsValidDeadEnhance(int enhance) {
  switch (enhance) {
  case 0xa8:
  case 0xc1:
  case 0xc4:
  case 0xf5:
  case 0x14f:
  case 0x173:
    return true;
  default:
    return false;
  }
}

const CharacterParameter *DataManager::GetCharacterParameterConst(int id) const {
  // Keep the negated comparison: other forms change the branch layout and do not match.
  if (!(id >= 1000)) {
    return &unknown08[id];
  }
  return unknown7358[id - 1000];
}

const CharacterParameter *DataManager::SearchCharacterParameterConst(gf::GF_OBJ_HANDLE *handle, bool) const {
  if (handle == gf::unknown020) {
    return nullptr;
  }
  for (const PlayerParameter &parameter : unknown08) {
    if (parameter.unknown08 == handle) {
      return &parameter;
    }
  }
  for (int i = 0; i < CHARACTER_COUNT - CHARACTER_PLAYER_COUNT; i++) {
    if (unknown7358[i] != nullptr && unknown7358[i]->unknown08 == handle) {
      return unknown7358[i];
    }
  }
  return nullptr;
}

bool DataManager::IsExistRequestPermit() const {
  if (unknown132a0 >= 0) {
    return true;
  }
  for (int i = 0; i < PARTY_COUNT; i++) {
    if ((unknown10758[i].unknown104 & GROUP_FLAGS_PERMIT) == GROUP_FLAGS_PERMIT) {
      return true;
    }
  }
  return false;
}

void DataManager::UpdatePouchBuff(f32 time) {
  if (!BattleGlobal::get()->unknown65de_0) {
    for (int i = 0; i < POUCH_COUNT; i++) {
      unknown131d0[i].unknown00[POUCH_BUFF_TYPE_UNKNOWN_12] = 0.0f;
      unknown131d0[i].unknown3b = false;
    }
    return;
  }
  for (int i = 0; i < POUCH_COUNT; i++) {
    POUCH_BUFF_DATA &pouch = unknown131d0[i];
    if (pouch.unknown00[POUCH_BUFF_TYPE_UNKNOWN_4] <= 0.0f && pouch.unknown00[POUCH_BUFF_TYPE_UNKNOWN_9] <= 0.0f) {
      pouch.unknown00[POUCH_BUFF_TYPE_UNKNOWN_12] = 0.0f;
      pouch.unknown3b = false;
    } else {
      f32 counter = pouch.unknown00[POUCH_BUFF_TYPE_UNKNOWN_12] + time;
      if (counter < 30.0f) {
        pouch.unknown3b = false;
      } else {
        counter -= 30.0f;
        pouch.unknown3b = true;
      }
      pouch.unknown00[POUCH_BUFF_TYPE_UNKNOWN_12] = counter;
    }
  }
}

// Inferred role: takes a slot of a cache for an arts, the one of the oldest arts when the cache is full, and sorts its index in; original name unknown.
// TYPE is unused in the body. It is there because the game has one body per arts type in GetCacheWriteData: without it the two caches of 30 share one
// instantiation, which its two calls keep out of line. A cache class per type is ruled out by DataManager::DataManager (1.0.0: 0x7100071160), which only
// comes out with the id lists and the arrays as separate members; the macro forms tried (8) merge the bodies of the two caches of 30.
template <ARTS_DATA::DATA_TYPE TYPE, size_t N> static ARTS_DATA *unknown013(mm::mtl::FixedVector<u8, N> &ids, ARTS_DATA *cache, int id) {
  ARTS_DATA *data = nullptr;
  int index = -1;
  if (ids.size() == N) {
    for (int i = 0; i < static_cast<int>(N); i++) {
      data = &cache[i];
      if (data->unknown28 == N - 1) {
        index = i;
        break;
      }
    }
    u8 *it = ids.begin();
    for (; it != ids.end(); ++it) {
      if (*it == index) {
        break;
      }
    }
    ids.erase(it);
  } else {
    for (int i = 0; i < static_cast<int>(N); i++) {
      if (cache[i].unknown00_0 == 0) {
        data = &cache[i];
        index = i;
        break;
      }
    }
  }
  for (u8 *it = ids.begin();; ++it) {
    if (it == ids.end()) {
      ids.push_back(index);
      return data;
    }
    if (cache[*it].unknown00_0 > id) {
      ids.insert(it, index);
      return data;
    }
  }
}

ARTS_DATA *DataManager::GetCacheWriteData(ARTS_DATA::DATA_TYPE type, int id) const {
  switch (type) {
  case ARTS_DATA::DATA_TYPE_DRIVER:
    return unknown013<ARTS_DATA::DATA_TYPE_DRIVER>(unknown7588, unknown75d8, id);
  case ARTS_DATA::DATA_TYPE_BLADE:
    return unknown013<ARTS_DATA::DATA_TYPE_BLADE>(unknownb0c0, unknownb0f0, id);
  case ARTS_DATA::DATA_TYPE_ENEMY:
    return unknown013<ARTS_DATA::DATA_TYPE_ENEMY>(unknownd0a8, unknownd0d0, id);
  case ARTS_DATA::DATA_TYPE_BLADE_SPECIAL:
    return unknown013<ARTS_DATA::DATA_TYPE_BLADE_SPECIAL>(unknownec00, unknownec28, id);
  }
  return nullptr;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helpers whose existence only the match proves; rename if a
// sibling build gives a symbol. The damage rate of a hit from its column (empty is 1, 255 is none), used by btl::DataManager::CacheArtsData (1.0.0:
// 0x71000744e0) alone. The same choice written in the reader puts the column in w8 instead of w9 before the select (3 ternaries tried).
static int GetHitDamageRate(u8 rate) { return !rate ? 1 : rate == 0xff ? 0 : rate; }

ARTS_DATA *DataManager::CacheArtsData(ARTS_DATA::DATA_TYPE type, int id, ARTS_DATA *cache) const {
  ARTS_DATA *data = cache;
  if (data == nullptr) {
    data = GetCacheWriteData(type, id);
    if (data == nullptr) {
      return nullptr;
    }
  }

  bool isCondition = false;
  bool isSatisfy = false;
  mm::mtl::FixStr<32> name;
  if (type == ARTS_DATA::DATA_TYPE_DRIVER && BattleGlobal::get()->unknown65b0[0] == id) {
    isSatisfy = Utility::IsSatisfyCondition(0);
    isCondition = true;
  }

  data->unknown00_0 = 0;
  data->unknown2d_7 = isCondition;
  data->unknown2e_0 = isSatisfy;

  u8 *bdat = type != ARTS_DATA::DATA_TYPE_DRIVER ? gf::GfDataBdat::getFP(type == ARTS_DATA::DATA_TYPE_BLADE   ? gf::BDAT_BTL_ARTS_BL
                                                                         : type == ARTS_DATA::DATA_TYPE_ENEMY ? gf::BDAT_BTL_ARTS_EN
                                                                                                              : gf::BDAT_BTL_ARTS_BL_SP)
                                                 : gf::GfDataBdat::getFP(gf::BDAT_BTL_ARTS_DR);
  data->unknown00_0 = id;
  data->unknown01_3 = Bdat::getValCheck(bdat, "Name", id, 2);
  data->unknown02_6 = type;
  data->unknown03_0 = Bdat::getValCheck(bdat, "ArtsType", id, 1);
  data->unknown03_5 = Bdat::getValCheck(bdat, "Target", id, 1);
  data->unknown0a_0 = Bdat::getValCheck(bdat, "RangeType", id, 1);
  data->unknown24 = Bdat::getValCheck(bdat, "Radius", id, 2);
  data->unknown26 = Bdat::getValCheck(bdat, "Length", id, 2);
  data->unknown0a_7 = Bdat::getValCheck(bdat, "AtrNum", id, 1);
  data->unknown0d_4 = Bdat::getValCheck(bdat, "ArtsBuff", id, 1);
  data->unknown10_0 = Bdat::getValCheck(bdat, "BulletID", id, 2);
  data->unknown11_4 = Bdat::getValCheck(bdat, "BulletEffID", id, 2);
  data->unknown12_7 = Bdat::getValCheck(bdat, "BulletNum", id, 1);
  data->unknown13_4 = Bdat::getValCheck(bdat, "EfpType", id, 1);
  data->SetMulti(Bdat::getValCheck(bdat, "Multi", id, 1));
  data->unknown2a = Bdat::getValCheck(bdat, "Hate", id, 4);
  data->unknown2b = Bdat::getValCheck(bdat, "HitRevise", id, 4);
  data->unknown2c = Bdat::getValCheck(bdat, "CriRevise", id, 4);
  data->SetHitEffect(Bdat::getValCheck(bdat, "HitEff", id, 2));
  data->SetDistance(Bdat::getValCheck(bdat, "Distance", id, 2));
  data->SetBulletAngle(Bdat::getValCheck(bdat, "BulletAngle", id, 1));
  data->unknown29 = Bdat::getValCheck(bdat, "MoveRev", id, 1);
  data->unknown2d_1 = Bdat::getFlagVal(bdat, "Flag", id, "Pierce") != 0;
  data->unknown2d_6 = Bdat::getFlagVal(bdat, "Flag", id, "NoMove") != 0;
  data->unknown2e_6 = Bdat::getFlagVal(bdat, "Flag", id, "NoColli") != 0;
  if (cache == nullptr) {
    data->unknown28 = 0xff;
  }

  if (type == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL) {
    data->unknown08_0 = 0;
    data->unknown08_5 = 0;
    data->unknown0b_4 = 0;
    data->unknown0e_2 = Bdat::getValCheck(bdat, "VoiceSet", id, 2);
    data->unknown1a_5 = 0;
    data->unknown1e_2 = 0;
  } else {
    data->unknown08_0 = Bdat::getValCheck(bdat, "ActNo", id, 1);
    data->unknown08_5 = Bdat::getValCheck(bdat, "WpnType", id, 1);
    data->unknown0b_4 = Bdat::getValCheck(bdat, "LoopNum", id, 1);
    data->SetVoice(Bdat::getValCheck(bdat, "VoiceNum", id, 1));
    data->SetVoiceDelay(Bdat::getValCheck(bdat, "VoiceDelay", id, 2));
    data->unknown1e_2 = Bdat::getValCheck(bdat, "UI", id, 2);
    if (type == ARTS_DATA::DATA_TYPE_DRIVER && data->unknown0e_2 == 0) {
      data->unknown0e_2 = Bdat::getValCheck(bdat, "VoiceNum2", id, 2);
      if (data->unknown0e_2 != 0) {
        data->unknown0e_2 += 1000;
      }
    }
  }

  if (type != ARTS_DATA::DATA_TYPE_DRIVER) {
    data->unknown15_0 = 0;
    data->unknown15_4 = 0;
    data->unknown16_4 = 0;
    data->unknown17_0 = 0;
    data->SetSoundNum(Bdat::getValCheck(bdat, "SeNum", id, 1));
    data->unknown2f_0 = false;
    data->unknown2d_4 = Bdat::getFlagVal(bdat, "Flag", id, "Shoot") != 0;
  } else {
    data->unknown15_0 = Bdat::getValCheck(bdat, "IKStNo", id, 1);
    data->SetIkStartFrame(Bdat::getValCheck(bdat, "IKStf", id, 1));
    data->unknown16_4 = Bdat::getValCheck(bdat, "IKEndNo", id, 1);
    u8 ikEndFrame = Bdat::getValCheck(bdat, "IKEndf", id, 1);
    data->SetIkEndFrame(ikEndFrame);
    data->unknown1d_4 = 0;
    data->unknown2f_0 = data->unknown15_0 != 0 || data->unknown15_4 != 0 || data->unknown16_4 != 0 || ikEndFrame;
    data->unknown2d_4 = false;
  }

  if (type != ARTS_DATA::DATA_TYPE_ENEMY) {
    data->SetCaption(Bdat::getValCheck(bdat, "Caption", id, 2), isSatisfy);
    data->unknown07_1 = 0;

    data->unknown2d_5 = false;
    data->unknown2e_1 = false;
    data->unknown2e_2 = true;
    data->unknown2e_3 = false;
    data->unknown2e_4 = false;
    data->unknown2e_5 = false;
    data->unknown20_0.unknown00_0 = Bdat::getValCheck(bdat, "GravOffNum", id, 1);
    data->unknown20_0.unknown00_3 = Bdat::getValCheck(bdat, "GravOffF", id, 2);
    data->unknown20_0.unknown02_0 = Bdat::getValCheck(bdat, "GravOnNum", id, 1);
    data->unknown20_0.unknown02_3 = Bdat::getValCheck(bdat, "GravOnF", id, 2);
  }
  if (type == ARTS_DATA::DATA_TYPE_ENEMY) {
    s8 startRecast = Bdat::getValCheck(bdat, "StartRecast", id, 4);
    data->unknown07_1 = startRecast < 0 ? 0 : startRecast > 100 ? 100 : startRecast;
    data->unknown04_0 = 0;
    data->unknown2d_5 = Bdat::getFlagVal(bdat, "Flag", id, "NoTarget") != 0;
    data->unknown2e_1 = Bdat::getFlagVal(bdat, "Flag", id, "DoLast") != 0;
    data->unknown2e_2 = Bdat::getFlagVal(bdat, "Flag", id, "AtrSe") != 0;
    data->unknown2e_3 = Bdat::getFlagVal(bdat, "Flag", id, "BackAtk") != 0;
    data->unknown2e_4 = Bdat::getFlagVal(bdat, "Flag", id, "MyBom") != 0;
    data->unknown2e_5 = Bdat::getFlagVal(bdat, "Flag", id, "CallEnemy") != 0;
    data->unknown20 = 0;
  }

  if (type == ARTS_DATA::DATA_TYPE_DRIVER || type == ARTS_DATA::DATA_TYPE_ENEMY) {
    if (Bdat::getFlagVal(bdat, "Flag", id, "SArmor2") != 0) {
      data->unknown18_0 = 2;
    } else if (Bdat::getFlagVal(bdat, "Flag", id, "SArmor1") != 0) {
      data->unknown18_0 = 1;
    } else {
      data->unknown18_0 = 0;
    }
    data->unknown2d_0 = Bdat::getFlagVal(bdat, "Flag", id, "Normal") == 0;
    data->unknown2d_3 = Bdat::getFlagVal(bdat, "Flag", id, "NoRepelled") != 0;
  } else {
    data->unknown18_0 = 0;
    data->unknown2d_3 = true;
    data->unknown2d_0 = true;
  }

  if (type == ARTS_DATA::DATA_TYPE_BLADE || type == ARTS_DATA::DATA_TYPE_ENEMY) {
    data->unknown0c_6 = Bdat::getValCheck(bdat, "ArtsDeBuff", id, 1);
    data->SetCircleId(Bdat::getValCheck(bdat, "CircleID", id, 1));
  } else {
    data->unknown0c_6 = 0;
    data->unknown19_0 = 0;
  }

  if (type == ARTS_DATA::DATA_TYPE_BLADE || type == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL) {
    data->unknown2e_7 = Bdat::getFlagVal(bdat, "Flag", id, "NoWpn") != 0;
  } else {
    data->unknown2e_7 = false;
  }

  if (type == ARTS_DATA::DATA_TYPE_ENEMY || type == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL) {
    data->unknown2d_2 = Bdat::getFlagVal(bdat, "Flag", id, "Fcombo") != 0;
  } else {
    data->unknown2d_2 = false;
  }

  if (type != ARTS_DATA::DATA_TYPE_DRIVER) {
    data->unknown0a_3 = Bdat::getValCheck(bdat, "Atr", id, 1);
  } else {
    data->unknown0a_3 = 0;
  }

  int totalDamageRate = 0;
  int hitCount = 0;
  int comboId = 0;
  int lastDamageHit = 0;
  int damageHitCount = 0;
  int reactionKind = 0;
  ARTS_DATA::HIT_DATA *hit = data->unknown30;
  for (int i = 1; i <= 16; i++, hit++) {
    u8 frame = Bdat::getValCheck(bdat, name.format("HitFrm%d", i).c_str(), id, 1);
    if (i != 1 && !frame) {
      hit->unknown00 = 0xff;
      if (type != ARTS_DATA::DATA_TYPE_BLADE_SPECIAL) {
        break;
      }
    } else {
      hit->unknown00 = frame;
      hit->unknown02 = Bdat::getValCheck(bdat, name.format("ReAct%d", i).c_str(), id, 1);
      hit->unknown03 = Bdat::getValCheck(bdat, name.format("Efp%d", i).c_str(), id, 1);
      hit->unknown04 = Bdat::getValCheck(bdat, name.format("HitDirID%d", i).c_str(), id, 1);
      hit->unknown05 = damageHitCount;
      int damageRate = GetHitDamageRate(Bdat::getValCheck(bdat, name.format("DmgRt%d", i).c_str(), id, 1));
      hit->unknown01 = damageRate;
      if (damageRate != 0) {
        damageHitCount++;
        lastDamageHit = i - 1;
      }
      if (comboId == 0) {
        u32 index = hit->unknown02 - 1;
        const int combo = static_cast<u8>(index) + 1;
        comboId = index < 4 ? combo : 0;
        if (isCondition && !isSatisfy && comboId > 0) {
          comboId = 0;
          hit->unknown02 = 0;
        }
      }
      totalDamageRate += damageRate;
      if (reactionKind == 0) {
        u8 reaction = hit->unknown02;
        u32 index = reaction - 1;
        if (!(index < 4)) {
          if (reaction >= 5 && reaction <= 9) {
            reactionKind = 1;
          } else {
            reactionKind = reaction >= 10 && reaction <= 14 ? 2 : 0;
          }
        } else {
          reactionKind = static_cast<u8>(index) + 3;
        }
      }
      hitCount++;
    }
  }
  data->unknown09_3 = hitCount;
  data->unknown05_3 = totalDamageRate;
  data->unknown0c_0 = comboId;
  data->unknown0c_3 = reactionKind;
  data->unknown18_3 = lastDamageHit;

  ARTS_DATA::LEVEL_DATA *levels = data->unknown90;
  if (type == ARTS_DATA::DATA_TYPE_DRIVER || type == ARTS_DATA::DATA_TYPE_BLADE) {
    mm::mtl::FixStr<32> damageName("DmgMgn*");
    mm::mtl::FixStr<32> recastName("Recast*");
    mm::mtl::FixStr<32> enhanceName("Enhance*");
    ARTS_DATA::LEVEL_DATA *level = levels;
    for (int i = 0; i < ARTS_LEVEL_COUNT; i++, level++) {
      damageName[6] = '1' + i;
      level->unknown00 = Bdat::getValCheck(bdat, damageName.c_str(), id, 2);
      if (type == ARTS_DATA::DATA_TYPE_DRIVER) {
        recastName[6] = '1' + i;
        level->unknown02 = Bdat::getValCheck(bdat, recastName.c_str(), id, 2);
      } else {
        level->unknown02 = 0;
      }
      enhanceName[7] = '1' + i;
      level->unknown04 = Bdat::getValCheck(bdat, enhanceName.c_str(), id, 2);
    }
  } else {
    levels[0].unknown00 = Bdat::getValCheck(bdat, "DmgMgn", id, 2);
    levels[0].unknown02 = Bdat::getValCheck(bdat, "Recast", id, 2);
    levels[0].unknown04 = Bdat::getValCheck(bdat, "Enhance", id, 2);
    for (int i = 1; i < ARTS_LEVEL_COUNT; i++) {
      levels[i] = levels[0];
    }
  }

  if (type != ARTS_DATA::DATA_TYPE_DRIVER) {
    if (type == ARTS_DATA::DATA_TYPE_BLADE) {
      mm::mtl::FixStr<32> cameraName("AtrEff*Ca");
      mm::mtl::FixStr<32> startName("AtrEff*S");
      mm::mtl::FixStr<32> endName("AtrEff*E");
      for (int i = 0; i < 2; i++) {
        cameraName[6] = '1' + i;
        const char *camera = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, cameraName.c_str(), id, 7));
        data->unknownb8_1.unknown00[i] = *camera != '\0' ? camera : nullptr;
        startName[6] = '1' + i;
        data->unknownb8_1.unknown10[i].unknown00 = Bdat::getValCheck(bdat, startName.c_str(), id, 1);
        endName[6] = '1' + i;
        data->unknownb8_1.unknown10[i].unknown01 = Bdat::getValCheck(bdat, endName.c_str(), id, 1);
      }
      data->unknownb8_1.unknown14 = !static_cast<u8>(Bdat::getValCheck(bdat, "BtnType", id, 1)) ? 222 : 223;
      data->unknownb8_1.unknown16 = Bdat::getValCheck(bdat, "BtnChal1", id, 2);
      u16 slowRate = Bdat::getValCheck(bdat, "DynSlowRev", id, 2);
      if (slowRate) {
        data->unknownb8_1.unknown18 = slowRate;
      } else {
        data->unknownb8_1.unknown18 = 100;
      }
      u8 effectCamera = Bdat::getValCheck(bdat, "AtrEffArtsCa", id, 1);
      if (effectCamera) {
        data->unknownb8_1.unknown1a = effectCamera;
      } else {
        data->unknownb8_1.unknown1a = 1;
      }
      data->unknownb8_1.unknown1b = Bdat::getFlagVal(bdat, "Flag", id, "common") != 0;
      data->unknownb8_1.unknown1c = Bdat::getFlagVal(bdat, "Flag", id, "Return") != 0;
    } else if (type == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL) {
      mm::mtl::FixStr<32> cameraName("Camera*");
      for (int i = 0; i < 3; i++) {
        cameraName[6] = '1' + i;
        const char *camera = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, cameraName.c_str(), id, 7));
        data->unknownb8_3.unknown00[i] = *camera != '\0' ? camera : nullptr;
      }
      data->unknownb8_3.unknown18_0 = Bdat::getValCheck(bdat, "CameraCT1", id, 2);
      data->unknownb8_3.unknown19_4 = Bdat::getValCheck(bdat, "CameraCT2", id, 2);
      data->unknownb8_3.SetCameraEndFrame(Bdat::getValCheck(bdat, "CameraEndf", id, 1));
      data->unknownb8_3.unknown1c_0 = !static_cast<u8>(Bdat::getValCheck(bdat, "BtnType", id, 1)) ? 222 : 223;
      data->unknownb8_3.unknown1d_2 = Bdat::getValCheck(bdat, "BtnChal1", id, 2);
      data->unknownb8_3.unknown1e_5 = Bdat::getValCheck(bdat, "BtnChal2", id, 2);
      data->unknownb8_3.unknown20_0 = Bdat::getValCheck(bdat, "BtnChal3", id, 2);
      data->unknownb8_3.unknown21_3 = Bdat::getValCheck(bdat, "BtnChal6", id, 2);
      data->unknownb8_3.unknown22_6 = Bdat::getValCheck(bdat, "SlowDirection", id, 2);
      data->unknownb8_3.SetPc01(Bdat::getValCheck(bdat, "PC01", id, 2));
      data->unknownb8_3.unknown26_3 = Bdat::getValCheck(bdat, "PC02", id, 2);
      data->unknownb8_3.SetPc03(Bdat::getValCheck(bdat, "PC03", id, 2));
      data->unknownb8_3.SetPc06(Bdat::getValCheck(bdat, "PC06", id, 2));
      u8 driverAction = Bdat::getValCheck(bdat, "ActNoDr", id, 1);
      data->unknownb8_3.unknown24_0 = driverAction - (driverAction != 0);
      u8 bladeAction = Bdat::getValCheck(bdat, "ActNoBl", id, 1);
      data->unknownb8_3.unknown24_2 = bladeAction - (bladeAction != 0);
      u8 bladeAction2 = Bdat::getValCheck(bdat, "ActNoBl2", id, 1);
      data->unknownb8_3.unknown24_4 = bladeAction2 - (bladeAction2 != 0);
      data->unknownb8_3.unknown2b_5 = Bdat::getFlagVal(bdat, "Flag", id, "TransWpn") != 0;
      data->unknownb8_3.unknown2b_6 = Bdat::getFlagVal(bdat, "Flag", id, "Return") != 0;
      data->unknownb8_3.unknown2b_7 = Bdat::getFlagVal(bdat, "Flag", id, "NoPraise") != 0;
      u8 actionType = Bdat::getValCheck(bdat, "ActType", id, 1);
      data->unknownb8_3.unknown2b_3 = actionType != 1;
      data->unknownb8_3.unknown2b_4 = actionType == 2;
    } else if (type == ARTS_DATA::DATA_TYPE_ENEMY) {
      data->unknownb8_2.unknown00 = Bdat::getValCheck(bdat, "Summon", id, 2);
      data->unknownb8_2.unknown02 = Bdat::getValCheck(bdat, "SeSlot", id, 2);
      data->unknownb8_2.unknown04 = Bdat::getValCheck(bdat, "RotAssist", id, 1);
    }
  } else {
    u8 speed = Bdat::getValCheck(bdat, "ActSpeed", id, 1);
    data->unknownb8_0.unknown00 = !speed ? 1.0f : static_cast<f32>(speed) * 0.01f;
    data->unknownb8_0.unknown04 = Bdat::getValCheck(bdat, "Driver", id, 1);
    data->unknownb8_0.unknown05 = Bdat::getValCheck(bdat, "MoveCancelFrm", id, 1);
  }

  return data;
}

// Inferred macro name; macros leave no trace in the binary. Binary search of one arts cache for the id. Written as a function or a template the four
// copies are alike, while the game reverses the operands in the last one (0x7100076428); 8 helper signatures and 10 loop forms tried.
#define SEARCH_ARTS_CACHE(ids, cache)                                                                                                                                                                  \
  {                                                                                                                                                                                                    \
    int left = 0;                                                                                                                                                                                      \
    int right = static_cast<int>((ids).size()) - 1;                                                                                                                                                    \
    while (left <= right) {                                                                                                                                                                            \
      int center = (left + right) >> 1;                                                                                                                                                                \
      u8 index = (ids)[center];                                                                                                                                                                        \
      ARTS_DATA &data = (cache)[index];                                                                                                                                                                \
      int key = data.unknown00_0;                                                                                                                                                                      \
      if (key == id) {                                                                                                                                                                                 \
        return &data;                                                                                                                                                                                  \
      }                                                                                                                                                                                                \
      if (key > id) {                                                                                                                                                                                  \
        right = center - 1;                                                                                                                                                                            \
      } else {                                                                                                                                                                                         \
        left = center + 1;                                                                                                                                                                             \
      }                                                                                                                                                                                                \
    }                                                                                                                                                                                                  \
  }

ARTS_DATA *DataManager::GetCacheArtsDataConst(ARTS_DATA::DATA_TYPE type, int id) const {
  switch (type) {
  case ARTS_DATA::DATA_TYPE_DRIVER:
    SEARCH_ARTS_CACHE(unknown7588, unknown75d8);
    break;
  case ARTS_DATA::DATA_TYPE_BLADE:
    SEARCH_ARTS_CACHE(unknownb0c0, unknownb0f0);
    break;
  case ARTS_DATA::DATA_TYPE_ENEMY:
    SEARCH_ARTS_CACHE(unknownd0a8, unknownd0d0);
    break;
  case ARTS_DATA::DATA_TYPE_BLADE_SPECIAL:
    SEARCH_ARTS_CACHE(unknownec00, unknownec28);
    break;
  }
  return nullptr;
}

#undef SEARCH_ARTS_CACHE

void DataManager::GetArtsData(ARTS_DATA::DATA_TYPE type, int id, ARTS_DATA &data) const {
  if (id == 0) {
    return;
  }
  ARTS_DATA *cache = GetCacheArtsDataConst(type, id);
  if (cache == nullptr) {
    cache = CacheArtsData(type, id, nullptr);
    UpdateCacheID(cache);
    if (cache == nullptr) {
      data.unknown00_0 = 0;
      return;
    }
  } else {
    if (cache->unknown2d_7 && Utility::IsSatisfyCondition(0) != cache->unknown2e_0) {
      CacheArtsData(type, id, cache);
    }
    UpdateCacheID(cache);
  }
  data = *cache;
}

void DataManager::RequestPermit(int party, gf::GF_OBJ_HANDLE *target) {
  if (unknown10758[party].unknown104_0) {
    gf::GF_OBJ_HANDLE *blade = gf::GfGameParty::getHandleBlade(party, -1);
    BattleCharacter *bladeCharacter = CharacterManager::get()->GetCharacterConst(blade);
    bool isKakusei;
    if (bladeCharacter == nullptr) {
      unknown132a0 = party;
      isKakusei = false;
    } else {
      if (bladeCharacter->CheckInvalidSpAttack()) {
        return;
      }
      unknown132a0 = party;
      isKakusei = bladeCharacter->unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_3EB;
    }
    gf::DataParamAcc acc(gf::GfGameParty::getHandleDriver(party));
    int attribute = acc.getAttribute(-1, false);
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(target);
    int combo = character->unknown180.GetNextElementalComboID(attribute, false, isKakusei);
    unknown132a1 = combo;
    unknown132a2 = BattleGlobal::get()->GetElementalComboStage(combo);
    unknown13298 = target;
    unknown132a8 = false;
  }
}

void DataManager::Initialize() {
  unknown7588.clear();
  unknownb0c0.clear();
  unknownd0a8.clear();
  unknownec00.clear();
  for (int i = 0; i < 65; i++) {
    unknown75d8[i].unknown00_0 = 0;
  }
  for (int i = 0; i < 35; i++) {
    unknownb0f0[i].unknown00_0 = 0;
  }
  for (int i = 0; i < 30; i++) {
    unknownd0d0[i].unknown00_0 = 0;
  }
  for (int i = 0; i < 30; i++) {
    unknownec28[i].unknown00_0 = 0;
  }
}

void DataManager::Create() {
  // __LINE__ must be 104 as in the original file: it is an argument of operator new.
#line 104
  DataManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) DataManager();
  manager->Initialize();
}

static f32 unknown009(int rank) { // Inferred role: pouch buff rate of a rank; original name unknown.
  switch (rank) {
  case 1:
    return BtlSystemBalanceAccess::get()->unknowneb * 0.01f;
  case 2:
    return BtlSystemBalanceAccess::get()->unknownec * 0.01f;
  }
  return 1.0f;
}

void DataManager::SetupItemPouchEffect() {
  for (int i = 0; i < 3; i++) {
    POUCH_BUFF_DATA &buff = unknown131d0[i];
    gf::GF_OBJ_HANDLE *bladeHandle = gf::GfGameParty::getHandleBlade(i, -1);
    u32 bladeId = 0;
    if (bladeHandle != gf::unknown020) {
      gf::GfObjAcc acc(bladeHandle);
      bladeId = acc.getBdatId();
    }
    if (bladeId == 0) {
      memset(buff.unknown00, 0, POUCH_BUFF_TYPE_UNKNOWN_12 * sizeof(f32));
      buff.unknown3a = 0;
      memset(buff.unknown34, 0, sizeof(buff.unknown34));
      continue;
    }

    mm::mtl::FixedVector<gf::EnhanceFavorite, 64> favorites;
    gf::GfDataBlade::getPouchEnhanceFavorite(favorites, bladeId);
    if (static_cast<int>(favorites.size()) == buff.unknown3a) {
      int index = 0;
      bool isSame = true;
      for (const gf::EnhanceFavorite &favorite : favorites) {
        const unknown006 &source = buff.unknown34[index];
        if (favorite.unknown04 != source.unknown00_0 || favorite.unknown06 != source.unknown01_4 || favorite.unknown08 != source.unknown01_6) {
          isSame = false;
          break;
        }
        index++;
      }
      if (isSame) {
        continue;
      }
    }

    memset(buff.unknown00, 0, POUCH_BUFF_TYPE_UNKNOWN_12 * sizeof(f32));
    buff.unknown3a = 0;
    memset(buff.unknown34, 0, sizeof(buff.unknown34));
    int num = favorites.size();
    if (num <= 0) {
      continue;
    }
    buff.unknown3a = num;
    u8 *bdatSet = gf::GfDataBdat::getFP(gf::BDAT_BTL_POUCH_BUFF_SET);
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_POUCH_BUFF);
    mm::mtl::FixStr<32> column;
    int index = 0;
    for (const gf::EnhanceFavorite &favorite : favorites) {
      int id = favorite.unknown04;
      f32 rate = unknown009(favorite.unknown06);
      f32 rankRate = unknown009(favorite.unknown08);
      for (int j = 1; j <= 3; j++) {
        int type = static_cast<u8>(Bdat::getValCheck(bdatSet, column.format("PBuff%d", j).c_str(), id, 1));
        if (type == 0) {
          break;
        }
        f32 param = Bdat::unknown008(bdatSet, column.format("PBuffParam%d", j).c_str(), id);
        f32 &value = buff.unknown00[type - 1];
        f32 total = (value + param) * rate * rankRate;
        f32 max = static_cast<u16>(Bdat::getValCheck(bdat, "Max", type, 2));
        value = total < max ? total : max;
      }
      unknown006 &source = buff.unknown34[index++];
      source.unknown00_0 = id;
      source.unknown01_4 = favorite.unknown06;
      source.unknown01_6 = favorite.unknown08;
    }
  }
}

// Inferred role: how an enhance effect takes its values from the two BDAT rows; original type name unknown.
struct unknown011 {
  u16 unknown00;       // Inferred role: base id; original member name unknown.
  u16 unknown02_0 : 3; // Inferred role: how the id is computed; original member name unknown.
  u16 unknown02_3 : 4; // Inferred role: parameter column of the value; original member name unknown.
  u16 unknown02_7 : 4; // Inferred role: parameter column of the second value; original member name unknown.
  u16 unknown03_3 : 3; // Inferred role: kind; original member name unknown.
  u16 unknown03_6 : 1; // Role and original member name unknown.
  u16 unknown03_7 : 1; // Inferred role: only when asked for; original member name unknown.
};

// Inferred role: the table of the enhance effects, one entry per effect id; original name unknown.
static const unknown011 unknown012[] = {
    {0, 0, 1, 0, 0, 0, 1},   {1, 0, 1, 0, 0, 0, 1},   {2, 0, 1, 0, 0, 0, 1},   {3, 0, 1, 0, 0, 0, 1},   {4, 0, 1, 0, 0, 0, 1},   {5, 0, 1, 0, 0, 0, 1},   {6, 0, 1, 0, 0, 0, 1},
    {7, 0, 1, 0, 0, 0, 1},   {8, 0, 1, 0, 0, 0, 1},   {9, 0, 1, 0, 0, 0, 1},   {10, 0, 1, 0, 1, 0, 1},  {11, 0, 1, 0, 1, 0, 1},  {12, 0, 1, 0, 1, 0, 1},  {13, 0, 1, 0, 1, 0, 1},
    {14, 0, 1, 0, 1, 0, 1},  {15, 0, 1, 0, 1, 0, 1},  {16, 0, 1, 0, 1, 0, 1},  {17, 0, 1, 0, 1, 0, 1},  {18, 0, 1, 0, 1, 0, 1},  {19, 0, 1, 0, 1, 0, 1},  {20, 1, 2, 0, 0, 0, 0},
    {29, 1, 2, 0, 0, 0, 0},  {38, 0, 1, 0, 0, 0, 0},  {39, 0, 1, 0, 1, 0, 0},  {40, 0, 1, 0, 0, 0, 0},  {41, 0, 1, 0, 0, 0, 0},  {42, 0, 1, 0, 0, 0, 0},  {43, 0, 1, 0, 0, 0, 0},
    {44, 0, 1, 0, 0, 0, 0},  {45, 0, 1, 0, 0, 0, 0},  {46, 0, 1, 0, 0, 0, 0},  {47, 0, 1, 0, 0, 0, 0},  {48, 0, 1, 0, 0, 0, 0},  {49, 0, 1, 0, 0, 0, 0},  {50, 0, 1, 0, 0, 0, 0},
    {51, 0, 1, 0, 0, 0, 0},  {52, 0, 1, 0, 0, 0, 0},  {53, 0, 1, 0, 0, 0, 0},  {54, 0, 1, 0, 1, 0, 0},  {55, 0, 1, 0, 0, 0, 0},  {56, 0, 1, 0, 0, 0, 0},  {57, 0, 1, 0, 0, 0, 0},
    {58, 0, 1, 0, 0, 0, 0},  {59, 3, 2, 0, 0, 0, 0},  {69, 0, 1, 0, 0, 0, 0},  {70, 0, 1, 0, 0, 0, 0},  {71, 0, 1, 0, 0, 0, 0},  {72, 0, 1, 0, 0, 0, 0},  {73, 0, 1, 0, 0, 0, 0},
    {74, 0, 1, 0, 0, 0, 0},  {75, 0, 1, 0, 0, 0, 0},  {76, 0, 1, 0, 0, 0, 0},  {77, 0, 1, 0, 0, 0, 0},  {78, 0, 1, 0, 0, 0, 0},  {79, 0, 1, 0, 0, 0, 0},  {80, 0, 1, 0, 0, 0, 0},
    {81, 0, 1, 0, 0, 0, 0},  {82, 1, 2, 0, 0, 0, 0},  {91, 0, 1, 0, 0, 0, 0},  {92, 1, 0, 0, 2, 0, 0},  {101, 1, 0, 0, 2, 0, 0}, {110, 3, 2, 0, 0, 0, 0}, {120, 0, 1, 0, 0, 0, 0},
    {121, 3, 2, 0, 0, 0, 0}, {131, 0, 1, 0, 0, 0, 0}, {132, 3, 2, 0, 0, 0, 0}, {142, 4, 2, 0, 0, 0, 0}, {152, 0, 1, 0, 0, 0, 0}, {153, 0, 1, 0, 0, 0, 0}, {154, 0, 1, 0, 0, 0, 0},
    {155, 0, 1, 0, 0, 0, 0}, {156, 0, 1, 0, 0, 0, 0}, {157, 0, 1, 0, 0, 0, 0}, {158, 0, 1, 0, 0, 0, 0}, {159, 0, 1, 0, 0, 0, 0}, {160, 0, 1, 0, 0, 0, 0}, {161, 0, 1, 0, 0, 0, 0},
    {162, 0, 1, 0, 0, 0, 0}, {163, 0, 1, 0, 0, 0, 0}, {164, 0, 1, 0, 0, 0, 0}, {165, 0, 1, 0, 0, 0, 0}, {166, 0, 1, 0, 1, 0, 0}, {167, 0, 1, 0, 1, 0, 0}, {168, 0, 1, 0, 0, 0, 0},
    {169, 0, 1, 0, 0, 0, 0}, {170, 0, 1, 0, 0, 0, 0}, {171, 0, 1, 0, 0, 0, 0}, {172, 0, 1, 0, 0, 0, 0}, {173, 0, 1, 0, 0, 0, 0}, {174, 0, 1, 0, 0, 0, 0}, {175, 0, 1, 0, 0, 0, 0},
    {176, 0, 1, 0, 0, 0, 0}, {177, 0, 1, 0, 0, 0, 0}, {178, 0, 1, 0, 0, 0, 0}, {179, 0, 1, 0, 0, 0, 0}, {180, 0, 1, 0, 0, 0, 0}, {181, 0, 1, 0, 0, 0, 0}, {182, 0, 1, 0, 0, 0, 0},
    {183, 0, 1, 0, 0, 0, 0}, {184, 0, 1, 0, 0, 0, 0}, {185, 0, 1, 0, 1, 0, 0}, {186, 0, 1, 0, 1, 0, 0}, {187, 0, 1, 0, 1, 0, 0}, {188, 0, 1, 0, 0, 0, 0}, {189, 0, 1, 0, 0, 0, 0},
    {190, 0, 1, 0, 1, 0, 0}, {191, 0, 1, 0, 0, 0, 0}, {192, 0, 1, 0, 0, 0, 0}, {193, 0, 0, 0, 2, 0, 0}, {194, 0, 1, 0, 1, 0, 0}, {195, 0, 1, 0, 1, 0, 0}, {196, 0, 1, 0, 0, 0, 0},
    {197, 1, 0, 0, 2, 0, 0}, {213, 0, 1, 0, 0, 0, 0}, {214, 0, 1, 0, 0, 0, 0}, {215, 0, 0, 0, 2, 0, 0}, {216, 0, 1, 0, 0, 0, 0}, {217, 0, 1, 0, 0, 0, 0}, {218, 1, 2, 0, 0, 0, 0},
    {218, 0, 1, 0, 0, 0, 0}, {245, 0, 0, 0, 2, 0, 0}, {246, 0, 1, 0, 0, 0, 0}, {247, 0, 1, 0, 1, 0, 0}, {248, 0, 1, 0, 1, 0, 0}, {249, 0, 1, 0, 0, 0, 0}, {250, 0, 1, 0, 0, 0, 0},
    {251, 0, 1, 0, 0, 0, 0}, {252, 0, 1, 0, 0, 0, 0}, {253, 0, 1, 0, 0, 0, 0}, {254, 0, 1, 0, 1, 0, 0}, {255, 0, 1, 0, 1, 0, 0}, {256, 0, 1, 0, 0, 0, 0}, {257, 0, 1, 0, 0, 0, 0},
    {258, 0, 1, 0, 1, 0, 0}, {258, 1, 2, 0, 0, 0, 0}, {263, 0, 1, 0, 0, 0, 0}, {264, 0, 1, 0, 0, 0, 0}, {265, 3, 2, 1, 0, 0, 0}, {275, 0, 1, 0, 0, 0, 0}, {276, 0, 1, 0, 0, 0, 0},
    {277, 0, 1, 0, 0, 0, 0}, {278, 0, 1, 0, 0, 0, 0}, {279, 0, 1, 0, 0, 0, 0}, {280, 0, 1, 0, 0, 0, 0}, {281, 0, 1, 0, 0, 0, 0}, {282, 0, 1, 0, 0, 0, 0}, {283, 0, 1, 0, 0, 0, 0},
    {284, 0, 1, 0, 0, 0, 0}, {285, 0, 1, 0, 1, 0, 0}, {286, 0, 1, 0, 0, 0, 0}, {287, 0, 1, 0, 0, 0, 0}, {288, 0, 1, 0, 0, 0, 0}, {289, 0, 1, 0, 0, 0, 0}, {290, 0, 1, 0, 0, 0, 0},
    {291, 0, 1, 0, 0, 0, 0}, {292, 0, 2, 1, 0, 1, 0}, {293, 0, 1, 2, 0, 0, 0}, {294, 0, 1, 2, 0, 1, 0}, {295, 0, 1, 0, 1, 0, 0}, {296, 0, 1, 0, 0, 0, 0}, {297, 0, 1, 0, 0, 0, 0},
    {298, 0, 1, 2, 1, 0, 0}, {299, 0, 1, 0, 0, 0, 0}, {300, 0, 1, 0, 0, 0, 0}, {301, 0, 1, 0, 0, 0, 0}, {302, 0, 1, 0, 0, 0, 0}, {303, 0, 1, 0, 0, 0, 0}, {304, 0, 1, 2, 0, 1, 0},
    {305, 0, 1, 0, 0, 0, 0}, {306, 0, 1, 0, 0, 0, 0}, {307, 0, 1, 0, 0, 0, 0}, {308, 0, 1, 2, 0, 0, 0}, {309, 0, 1, 0, 0, 0, 0}, {310, 0, 1, 0, 0, 0, 0}, {311, 0, 1, 2, 0, 0, 0},
    {312, 0, 1, 0, 0, 0, 0}, {313, 0, 1, 0, 0, 0, 0}, {314, 0, 1, 0, 0, 0, 0}, {315, 0, 1, 0, 1, 0, 0}, {316, 0, 1, 0, 0, 0, 0}, {317, 0, 1, 0, 0, 0, 0}, {318, 0, 1, 0, 0, 0, 0},
    {319, 0, 1, 2, 0, 0, 0}, {320, 0, 1, 0, 0, 0, 0}, {321, 0, 1, 0, 1, 0, 0}, {322, 0, 1, 0, 0, 0, 0}, {323, 0, 1, 2, 0, 0, 0}, {324, 0, 1, 0, 0, 0, 0}, {325, 0, 1, 0, 1, 0, 0},
    {326, 0, 0, 0, 2, 0, 0}, {327, 0, 1, 0, 0, 0, 0}, {328, 0, 1, 0, 0, 0, 0}, {329, 0, 1, 0, 0, 0, 0}, {330, 0, 1, 0, 0, 0, 0}, {331, 0, 1, 2, 0, 0, 0}, {332, 0, 1, 0, 2, 0, 0},
    {333, 0, 1, 0, 0, 0, 0}, {334, 0, 1, 0, 0, 0, 0}, {335, 0, 1, 0, 0, 0, 0}, {336, 0, 1, 0, 0, 0, 0}, {337, 0, 1, 0, 0, 0, 0}, {338, 0, 1, 0, 0, 0, 0}, {339, 0, 1, 0, 0, 0, 0},
    {340, 0, 1, 0, 0, 0, 0}, {341, 0, 1, 0, 0, 0, 0}, {342, 0, 1, 0, 0, 0, 0}, {343, 0, 1, 0, 1, 0, 0}, {344, 0, 0, 0, 2, 0, 0}, {345, 0, 1, 0, 0, 0, 0}, {346, 0, 2, 1, 1, 0, 0},
    {347, 0, 1, 0, 0, 0, 0}, {348, 0, 1, 0, 0, 0, 0}, {349, 0, 1, 0, 1, 0, 0}, {350, 0, 1, 0, 0, 0, 0}, {351, 0, 1, 0, 1, 0, 0}, {352, 0, 0, 0, 2, 0, 0}, {353, 0, 1, 0, 0, 0, 0},
    {354, 0, 1, 0, 0, 0, 0}, {355, 0, 1, 0, 0, 0, 0}, {356, 0, 1, 0, 0, 0, 0}, {357, 0, 1, 0, 0, 0, 0}, {358, 0, 0, 0, 2, 0, 0}, {359, 0, 1, 0, 0, 0, 0}, {360, 0, 1, 0, 0, 0, 0},
    {361, 0, 1, 0, 0, 0, 0}, {362, 0, 0, 0, 2, 0, 0}, {363, 0, 1, 0, 0, 0, 0}, {364, 0, 0, 0, 2, 0, 0}, {365, 0, 1, 0, 0, 0, 0}, {366, 0, 0, 0, 2, 0, 0}, {367, 0, 1, 0, 0, 0, 0},
    {368, 0, 1, 0, 0, 0, 0}, {369, 0, 0, 0, 2, 0, 0}, {370, 0, 1, 0, 0, 0, 0}, {371, 0, 1, 0, 0, 0, 0},
};

bool DataManager::GetEnhanceData(int id, ENHANCE_EFFECT_DATA &data, bool isAll) {
  if (id < 228) {
    return false;
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ENHANCE);
  u16 effectId = Bdat::getValCheck(bdat, "EnhanceEffect", id, 2);
  u16 index = effectId;
  --index;
  if (index < static_cast<int>(sizeof(unknown012) / sizeof(unknown012[0]))) {
    const unknown011 &entry = unknown012[effectId - 1];
    if (entry.unknown03_7 && !isAll) {
      return false;
    }

    int value = entry.unknown00;
    switch (entry.unknown02_0) {
    case 1:
      value += static_cast<int>(Bdat::unknown008(bdat, "Param1", id));
      break;
    case 2:
      value += static_cast<int>(Bdat::unknown008(bdat, "Param2", id));
      break;
    case 3:
      value += 10 - (static_cast<int>(Bdat::unknown008(bdat, "Param1", id)) + 9) / 10;
      break;
    case 4:
      value += 10 - static_cast<int>(Bdat::unknown008(bdat, "Param1", id)) / 10;
      break;
    }
    data.unknown00 = value;

    u16 valueColumn = entry.unknown02_3;
    if (valueColumn != 0) {
      mm::mtl::FixStr<32> column;
      column.format("Param%d", valueColumn);
      data.unknown08 = Bdat::unknown008(bdat, column.c_str(), id);
    } else {
      data.unknown08 = 999999.0f;
    }

    u8 *effectBdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ENHANCE_EFF);
    data.unknown05 = Bdat::getValCheck(effectBdat, "Name", effectId, 2);
    u8 direct = Bdat::getValCheck(effectBdat, "Direct", effectId, 1);
    data.unknown06_0 = !direct;
    data.unknown06_1 = Bdat::getFlagVal(effectBdat, "Flag", effectId, "UI") != 0;
    data.unknown06_2 = Bdat::getFlagVal(effectBdat, "Flag", effectId, "PG") != 0;

    int param;
    u16 paramColumn = entry.unknown02_7;
    if (paramColumn != 0) {
      mm::mtl::FixStr<32> column;
      column.format("Param%d", paramColumn);
      param = static_cast<int>(Bdat::unknown008(bdat, column.c_str(), id));
    } else {
      param = Bdat::getValCheck(effectBdat, "Param", effectId, 2);
    }
    data.unknown04 = entry.unknown03_3;
    data.unknown02 = param;
    data.unknown06_3 = entry.unknown03_6;
    return true;
  }
  return false;
}

void DataManager::UpdatePartyGauge(f32 time) {
  ChainAttackManager *chain = ChainAttackManager::get();
  if (chain->IsProc(false) && !chain->IsResult()) {
    gf::GfGameParty::setPartyGauge(ChainAttackManager::get()->unknown19c8);
    unknown132a9 = true;
    return;
  }

  if (unknown132a9) {
    gf::GfGameParty::setPartyGauge(0);
    unknown1328c = 0.0f;
    unknown132a9 = false;
  }

  if (!BattleGlobal::get()->unknown65de_0 && gf::GfGameParty::getPartyGauge() != 0) {
    if (!gf::GfGameManager::isPlayEvent() && !BattleGlobal::get()->unknown65e2_0) {
      f32 timer = unknown13288 + time;
      if (timer >= 30.0f) {
        timer -= 30.0f;
        FluctuatePartyGauge(5, -1);
      }
      unknown13288 = timer;
    }
  } else {
    unknown13288 = 0.0f;
  }
}

} // namespace btl
