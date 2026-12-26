#include "battle/data_manager_battle.h"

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
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/menu/object/gf_menu_obj_party_status.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace btl {

constexpr int ENEMY_GROUP_NUM = 35;
constexpr int ENEMY_GROUP_INDEX_OFFSET = 3;
constexpr u16 GROUP_FLAGS_PERMIT = 0x2006;
constexpr int PARTY_COUNT = 3;
constexpr int POUCH_COUNT = 3;
constexpr int KAKUSEI_BDAT_ID_UNKNOWN_3EB = 0x3eb;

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

  int gauge = gf::GfGameParty::getPartyGauge();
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

  int current = gf::GfGameParty::getPartyGauge();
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

} // namespace btl
