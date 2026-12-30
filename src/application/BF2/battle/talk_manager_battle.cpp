#include "battle/talk_manager_battle.h"

#include <algorithm>
#include <stdlib.h>
#include <string.h>

#include "battle/battle_global.h"
#include "battle/blade_change_manager.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_voice.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/rand.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_ptr.h"

namespace btl {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match
// proves; rename if a sibling build gives a symbol.
// Inferred role: the member of this place of the victory talk is the one who speaks. User: btl::TalkManager::RegisterSpecialWin
// (0x710008c26c), in both party loops. Without it `cmn x28, #1` of the blade loop stays behind `cbz w19` (721 instructions, 1
// wrong target): tried `slot == 0` in place with 9 forms of the update (if, ternary, local bool, before or after isFound), 6 null
// test and loop forms and helpers in one loop only.
static bool isSpeakerSlot(int slot) { return slot == 0; }

static const int s_bdatDefs[TalkManager::VOICE_TYPE_COUNT] = {-1, gf::BDAT_VO_BATTLE_DRIVER, gf::BDAT_VO_BATTLE_BLADE, gf::BDAT_VO_BATTLE_ENEMY, gf::BDAT_VO_WIN_SP};

constexpr int VOICE_ID_UNKNOWN_M99 = -99;  // Inferred role: the voice is handled without being played; original name unknown.
constexpr int CONDITION_UNKNOWN_13 = 13;   // Inferred role: a driver may use his solo voices; original name unknown.
constexpr int VOICE_GROUP_UNKNOWN_75 = 75; // Inferred role: group of the victory voices of the enemies; original name unknown.

TalkManager::TalkManager() : unknown12d8(), unknown13a8(), unknown14dc(), unknown1576(false), unknown1577(false), unknown1578(false), unknown1579(false) {}

TalkManager::~TalkManager() {}

void TalkManager::Create() {
  // __LINE__ must be 92 as in the original file: it is an argument of operator new.
#line 92
  TalkManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) TalkManager();
  manager->Initialize();
}

void TalkManager::ResetVoiceGroupID() { __builtin_memset(unknown14dc, 0, sizeof(unknown14dc)); }

void TalkManager::InitializeGroupTopData() {
  ResetVoiceGroupID();
  for (int type = VOICE_TYPE_DRIVER; type <= VOICE_TYPE_ENEMY; type++) {
    u8 *bdat = gf::GfDataBdat::getFP(s_bdatDefs[type]);
    int id = Bdat::getIdTop(bdat);
    int count = Bdat::getIdCount(bdat);
    u32 previous = 0;
    for (int end = id + count; id < end; id++) {
      u8 group = Bdat::getValCheck(bdat, "Group", id, 1);
      if (group == 0) {
        previous = 0;
      } else if (group != previous) {
        unknown14dc[group] = id;
        previous = group;
      }
    }
  }
}

void TalkManager::Initialize() { InitializeGroupTopData(); }

void TalkManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void TalkManager::Finalize() {}

void TalkManager::NotifyMapChange() { unknown898.clear(); }

bool TalkManager::IsEnableFieldBladeChange() const { return true; }

bool TalkManager::IsTalk(int id) const {
  if (id < 0) {
    return !unknown08.empty();
  }

  return std::any_of(unknown08.begin(), unknown08.end(), [id](const CHR_VOICE_DATA &data) { return data.unknown11_5 == id; });
}

bool TalkManager::IsPlayingEnemyVoice() const {
  return std::any_of(unknown08.begin(), unknown08.end(), [](const CHR_VOICE_DATA &data) { return data.unknown10_0 == VOICE_TYPE_ENEMY; });
}

bool TalkManager::IsPlayingEnemyWinVoice() const {
  return std::any_of(unknown08.begin(), unknown08.end(), [this](const CHR_VOICE_DATA &data) {
    return GetBdatData(data.unknown10_0, data.unknown10_3, BDAT_DATA_TYPE_GROUP).unknown00.valueU8 == VOICE_GROUP_UNKNOWN_75;
  });
}

TalkManager::unknown004 TalkManager::GetBdatData(int type, u32 id, BDAT_DATA_TYPE dataType) const {
  if (type < VOICE_TYPE_DRIVER || type > VOICE_TYPE_WIN_SP) {
    unknown004 data;
    return data;
  }

  CBdatWrapper bdat = {gf::GfDataBdat::getFP(s_bdatDefs[type])};
  return GetBdatData(bdat, id, dataType);
}

void TalkManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void TalkManager::PreUpdateProc(const fw::UpdateInfo &) {}

gf::GAME_VOICE_HANDLE *TalkManager::PlayNarrationVoice(NARRATION_TYPE type, int id, int param) {
  int category;
  int group;
  int number;
  switch (type) {
  case NARRATION_TYPE_UNKNOWN_1:
    category = 1;
    group = id;
    number = param;
    break;
  case NARRATION_TYPE_UNKNOWN_2:
    category = 2;
    group = 1;
    number = id;
    break;
  case NARRATION_TYPE_UNKNOWN_3:
    number = param >= 2 ? ml::mtRand(param) + 1 : 1;
    category = 3;
    group = id;
    break;
  case NARRATION_TYPE_UNKNOWN_4:
    switch (id) {
    case 0:
      number = ml::mtRand(2) + 1;
      category = 3;
      group = 3;
      break;
    case 1:
      category = 4;
      group = 1;
      number = 1;
      break;
    case 2:
    case 3:
      category = 4;
      group = 1;
      number = id;
      break;
    case 4:
      category = 4;
      group = 2;
      number = 1;
      break;
    case 5:
      category = 4;
      group = 3;
      number = 1;
      break;
    case 6:
      category = 4;
      group = 3;
      number = 2;
      break;
    case 7:
      category = 4;
      group = 3;
      number = 3;
      break;
    default:
      return nullptr;
    }
    break;
  default:
    return nullptr;
  }

  if (group < 0) {
    return nullptr;
  }

  mm::mtl::FixStr<16> name;
  name.format("301%02d%02d%02d", category, group, number);
  return gf::GfGameVoice::playNarrationVoice(name.c_str());
}

void TalkManager::StartBattleCallback() {
  for (auto it = unknown880.begin(); it != unknown880.end();) {
    if (it->unknown02 != 0) {
      it->unknown02--;
      ++it;
    } else {
      it = unknown880.erase(it);
    }
  }
}

void TalkManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void TalkManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  f32 time = updateInfo.unknown04;
  if (unknown1578) {
    bool isRest = false;
    for (int i = 1; i < 52; i++) {
      f32 rest = unknown12d8[i] - time;
      unknown12d8[i] = rest > 0.0f ? rest : 0.0f;
      isRest |= rest > 0.0f;
    }
    unknown1578 = isRest;
  }
  if (unknown1579) {
    bool isRest = false;
    for (int i = 1; i < 77; i++) {
      f32 rest = unknown13a8[i] - time;
      unknown13a8[i] = rest > 0.0f ? rest : 0.0f;
      isRest |= rest > 0.0f;
    }
    unknown1579 = isRest;
  }

  for (auto it = unknown898.begin(); it != unknown898.end();) {
    CHR_INTERVAL_DATA &data = *it;
    f32 rest = data.unknown00 - time;
    if (rest <= 0.0f) {
      it = unknown898.erase(it);
    } else {
      data.unknown00 = rest;
      ++it;
    }
  }

  for (auto it = unknown08.begin(); it != unknown08.end();) {
    gf::GAME_VOICE_HANDLE *voice = it->unknown08;
    int result = gf::GfGameVoice::getResult(voice);
    if (result != 2) {
      if (BattleGlobal::get()->IsEnableBattle() && (result == 6 || result == 3)) {
        RegisterNextVoice(*it);
      }
      if (it->unknown08 == voice) {
        it->unknown007();
        it = unknown08.erase(it);
        continue;
      }
    }
    ++it;
  }
}

bool TalkManager::CheckPriority(gf::GF_OBJ_HANDLE *handle, int priority, bool isExcludeSame) const { return CheckPriority(GetRegisterDataConst(handle), priority, isExcludeSame); }

void TalkManager::RegisterNextVoice(const CHR_VOICE_DATA &data) {
  if (data.unknown10_0 == VOICE_TYPE_UNKNOWN_0) {
    return;
  }

  switch (data.unknown10_0) {
  case VOICE_TYPE_WIN_SP: {
    int lot = data.unknown13_4 + 1;
    if (lot > 2) {
      return;
    }

    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_VO_WIN_SP);
    int chr = Bdat::getArrayValCheck(bdat, "ChrID", data.unknown10_3, lot, 2).valueU16;
    if (chr == 0) {
      return;
    }

    gf::GF_OBJ_HANDLE *handle = gf::unknown020;
    if (chr < 10) {
      for (int party = 0; party < 3; party++) {
        gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(party);
        if (driver != gf::unknown020) {
          gf::DataParamAcc acc(driver);
          int driverId = acc.isValid() && acc.getObjType() == gf::OBJECT_TYPE_PC ? acc.getBdatId() : 0;
          if (driverId == chr) {
            handle = driver;
            break;
          }
        }
      }
    } else {
      for (int party = 0; party < 3; party++) {
        for (int slot = 0; slot < 5; slot++) {
          gf::GF_OBJ_HANDLE *blade = gf::GfGameParty::getHandleBlade(party, slot);
          if (blade != gf::unknown020) {
            gf::DataParamAcc acc(blade);
            int bladeId = acc.isValid() ? acc.getBdatId() : 0;
            if (bladeId == chr) {
              handle = gf::GfGameParty::getHandleBlade(party, -1);
              break;
            }
          }
        }
        if (handle != gf::unknown020) {
          break;
        }
      }
    }
    if (handle == gf::unknown020) {
      handle = Utility::GetLeader();
    }

    if (!CheckPriority(handle, 15, false)) {
      return;
    }

    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
    if (character == nullptr || !character->IsEnableSpeakVoice()) {
      return;
    }

    Bdat::uVal voiceId = Bdat::getArrayValCheck(bdat, "Voice", data.unknown10_3, lot, 3);
    mm::mtl::FixStr<16> name;
    name.format("%08u", voiceId);
    gf::GAME_VOICE_HANDLE *voice = gf::GfGameVoice::playVoice(handle, name.c_str(), gf::CV_PRIO_UNKNOWN_2);
    if (voice == nullptr) {
      return;
    }

    CHR_VOICE_DATA next = {handle, voice, VOICE_TYPE_WIN_SP, data.unknown10_3, 0, 15, static_cast<u32>(lot), 0, 0, {CHARACTER_COUNT, CHARACTER_COUNT, CHARACTER_COUNT, CHARACTER_COUNT}};
    CHR_VOICE_DATA *registered = unknown008(handle);
    if (registered != nullptr) {
      *registered = next;
    } else {
      unknown08.push_back(next);
    }
    return;
  }
  }

  unknown004 reply = GetBdatData(data.unknown10_0, data.unknown10_3, BDAT_DATA_TYPE_REPLY);
  int voice = reply.unknown08 ? -999999 : reply.unknown00.valueU32;
  if (voice == 0) {
    return;
  }

  int replyGroup = unknown005(data.unknown10_0, data.unknown10_3, BDAT_DATA_TYPE_REPLY_GROUP);
  if (replyGroup < 1 || replyGroup > 4) {
    return;
  }

  CharacterManager *manager = CharacterManager::get();
  BattleCharacter *speaker = manager->GetCharacterConst(data.unknown11_5);
  if (speaker == nullptr) {
    return;
  }
  const CharacterParameter *parameter = speaker->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }

  static const int s_replyTypes[] = {VOICE_TYPE_DRIVER, VOICE_TYPE_DRIVER, VOICE_TYPE_BLADE, VOICE_TYPE_ENEMY};
  int type = s_replyTypes[replyGroup - 1];
  int id = -1;
  if (replyGroup == 2) {
    id = manager->unknown65488;
  } else {
    int group = unknown005(data.unknown10_0, data.unknown10_3, BDAT_DATA_TYPE_GROUP);
    if (group == 23 || group == 18) {
      int chrs[2] = {};
      switch (unknown005(data.unknown10_0, data.unknown10_3, BDAT_DATA_TYPE_COND_0)) {
      case 17:
        chrs[0] = 1;
        break;
      case 18:
        chrs[0] = 2;
        break;
      case 19:
        chrs[0] = 4;
        break;
      case 20:
        chrs[0] = 5;
        break;
      case 21:
        chrs[0] = 6;
        break;
      case 22:
        chrs[0] = 3;
        break;
      case 23:
        chrs[0] = 7;
        chrs[1] = 9;
        break;
      case 24:
        chrs[0] = 8;
        break;
      }

      if (chrs[0] != 0) {
        for (int i = 0; i < 20; i++) {
          BattleCharacter *character = manager->GetCharacterConst(i);
          if (character != nullptr && character->IsPlayer() && !character->IsBlade()) {
            int chr = character->unknowncc8;
            for (int j = 0; j < 2 && chrs[j] != 0; j++) {
              bool isSame = chr == chrs[j];
              if (isSame) {
                id = i;
              }
              if (isSame) {
                break;
              }
            }
            if (id >= 0) {
              break;
            }
          }
        }
      }
    } else {
      switch (type) {
      case VOICE_TYPE_DRIVER:
        if (!parameter->m_invalidTarget || parameter->unknown5df_6) {
          if (data.unknown13_7) {
            BattleCharacter *driver = manager->GetCharacterConst(gf::GfGameParty::getHandleDriver(BattleGlobal::get()->unknown65db));
            if (driver == nullptr || (!data.unknown13_6 && driver->IsDead(0))) {
              return;
            }
            id = driver->unknownf7d;
          } else {
            int self = parameter->unknown1c;
            int num = 0;
            int ids[3];
            for (int i = 0; i < 3; i++) {
              if (i == self) {
                continue;
              }
              BattleCharacter *driver = manager->GetCharacterConst(gf::GfGameParty::getHandleDriver(i));
              if (driver != nullptr && (data.unknown13_6 || !driver->IsDead(0))) {
                int chr = driver->unknownf7d;
                if (!data.unknown010(chr) && driver->IsEnableSpeakVoice()) {
                  ids[num++] = chr;
                }
              }
            }
            if (num == 1) {
              id = ids[0];
            } else if (num > 0) {
              id = ids[ml::mtRand(num)];
            }
          }
          break;
        }
      case VOICE_TYPE_BLADE: {
        BattleCharacter *buddy = manager->GetCharacterConst(parameter->unknown10);
        if (buddy == nullptr) {
          return;
        }
        id = buddy->unknownf7d;
        break;
      }
      case VOICE_TYPE_ENEMY: {
        int number = unknown005(VOICE_TYPE_ENEMY, voice, BDAT_DATA_TYPE_ENEMY_VC);
        if (number == 0) {
          return;
        }
        mm::mtl::FixStr<4> name;
        name.format("%d", number);
        for (int i = 20; i < CHARACTER_COUNT; i++) {
          BattleCharacter *enemy = manager->GetCharacterConst(i);
          if (enemy != nullptr && strcmp(name.c_str(), enemy->unknownc58.c_str()) == 0) {
            if (data.unknown13_6 || !enemy->IsDead(0)) {
              id = i;
            }
            break;
          }
        }
        if (id < 0 && unknown005(VOICE_TYPE_ENEMY, voice, BDAT_DATA_TYPE_GROUP) == VOICE_GROUP_UNKNOWN_75) {
          id = data.unknown11_5;
        }
        break;
      }
      default:
        return;
      }
    }
  }
  if (id < 0) {
    return;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
  if (character == nullptr || !character->IsEnableSpeakVoice()) {
    return;
  }

  int chr = unknown005(type, voice, BDAT_DATA_TYPE_GROUP) == 24 ? speaker->unknowncc8 : 0;
  if (!RegisterTalk(id, voice, type, data.unknown13_4, chr, 0, true)) {
    return;
  }

  CHR_VOICE_DATA *registered = unknown003(id);
  if (registered != nullptr) {
    for (int i = 0; i < 4; i++) {
      if (data.unknown14[i] >= CHARACTER_COUNT) {
        registered->unknown14[i] = data.unknown11_5;
        break;
      }
      registered->unknown14[i] = data.unknown14[i];
    }
  }
}

bool TalkManager::RegisterTalk(int id, int voice, int type, int lot, int param5, int param6, bool isDecide) {
  if (!BattleGlobal::get()->IsEnableBattle() && !GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_DEAD).unknown006()) {
    return false;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
  if (character == nullptr) {
    return false;
  }
  if (character->IsPlayer() && character->IsBlade() && gf::GfDataBlade::isDummyBlade(character->unknowncc8)) {
    return false;
  }

  if (type < 0) {
    if (character->IsBlade()) {
      type = VOICE_TYPE_BLADE;
    } else if (character->IsPlayer()) {
      type = VOICE_TYPE_DRIVER;
    } else {
      type = VOICE_TYPE_ENEMY;
    }
  }

  if (isDecide) {
    voice = DecideVoiceBdatID(id, voice, type, param5, param6);
    if (voice < 0) {
      return voice == VOICE_ID_UNKNOWN_M99;
    }
  }

  if (character->IsDead(0) && !GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_DEAD).unknown006()) {
    return false;
  }

  int priority = unknown005(type, voice, BDAT_DATA_TYPE_PRIORITY);
  bool isNoOverwrite = GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_NO_OVERWRITE).unknown006();
  if (!CheckPriority(id, priority, isNoOverwrite)) {
    return false;
  }

  int group = unknown005(type, voice, BDAT_DATA_TYPE_GROUP);
  bool isGroup = group != 0;
  if (isGroup && unknown13a8[group] > 0.0f) {
    return false;
  }

  for (const CHR_INTERVAL_DATA &data : unknown898) {
    if (data.unknown04 == voice && data.unknown06 == id) {
      return false;
    }
  }

  bool isDirecting = BattleGlobal::get()->unknown5af0.unknown5b00.get() != nullptr || SpAttackManager::get()->unknown08.get() != nullptr;
  if (isDirecting && GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_NO_DIR).unknown006()) {
    return false;
  }

  bool isChain = ChainAttackManager::get()->IsProc(true);
  if (isChain && GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_NO_CHAIN).unknown006()) {
    return false;
  }

  // Selecting &lot directly reverses the earlier comparisons; assigning an index folds the second sign test at 0x710008ad68.
  const int candidate = lot;
  const int *selected = type != VOICE_TYPE_ENEMY && lot >= 0 && GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_LOT_NUM).unknown006() ? &candidate : nullptr;
  int index = selected ? *selected : -1;
  if (index < 0) {
    u8 soloMode = 0;
    if (type == VOICE_TYPE_DRIVER && Utility::IsSatisfyCondition(CONDITION_UNKNOWN_13)) {
      unknown004 data = GetBdatData(type, voice, BDAT_DATA_TYPE_SOLO_MODE);
      if (data.unknown08) {
        return false;
      }
      soloMode = data.unknown00.valueU32;
    }

    if (soloMode == 1) {
      index = 0;
    } else if (soloMode == 2) {
      return false;
    } else {
      int count = 0;
      for (int i = 0; i < 4; i++) {
        unknown004 data = GetBdatData(type, voice, static_cast<BDAT_DATA_TYPE>(BDAT_DATA_TYPE_VOICE_0 + i));
        const char *entry = data.unknown009();
        if (entry == nullptr) {
          break;
        }
        if (entry[0] == '\0') {
          break;
        }
        count++;
      }
      if (count <= 0) {
        return false;
      }
      index = count == 1 ? 0 : ml::mtRand(count);
    }
  }

  index = index < 0 ? 0 : index;
  mm::mtl::FixStr<16> name;
  unknown004 voiceData = GetBdatData(type, voice, static_cast<BDAT_DATA_TYPE>(BDAT_DATA_TYPE_VOICE_0 + index));
  const char *voiceName = voiceData.unknown009();

  bool isCommon = false;
  gf::GAME_VOICE_HANDLE *handle;
  u32 length = strlen(voiceName);
  if (length >= 8) {
    name = voiceName;
    int number = atoi(name.c_str());
    if (number >= 10000000 && number <= 10999999) {
      isCommon = true;
    }
  } else {
    switch (length) {
    case 6:
      name.format("%s%s", character->unknownc58.c_str(), voiceName);
      break;
    case 2:
      name.format("%s%s%04d", character->unknownc58.c_str(), voiceName, param6 - 1000);
      break;
    case 4:
      name.format("%s%s%02d", character->unknownc58.c_str(), voiceName, param6);
      break;
    default:
      return false;
    }
  }

  gf::CV_PRIO voicePriority = group == 10 ? gf::CV_PRIO_UNKNOWN_4 : gf::CV_PRIO_UNKNOWN_2;
  if (isCommon) {
    handle = gf::GfGameVoice::playVoice(6, 2001, name.c_str(), voicePriority);
  } else {
    if (character->unknown118 == gf::unknown020) {
      return false;
    }
    handle = gf::GfGameVoice::playVoice(character->unknown118, name.c_str(), voicePriority);
  }
  if (handle == nullptr) {
    return false;
  }

  CHR_VOICE_DATA data;
  data.unknown00 = character->unknown118;
  data.unknown08 = handle;
  data.unknown10_0 = type;
  data.unknown10_3 = voice;
  data.unknown11_5 = id;
  data.unknown12_4 = priority;
  data.unknown13_4 = index;
  unknown004 deadData = GetBdatData(type, voice, BDAT_DATA_TYPE_FLAG_DEAD);
  data.unknown13_6 = deadData.unknown00.valueU8 && !deadData.unknown08;
  data.unknown13_7 = isCommon;
  memset(data.unknown14, CHARACTER_COUNT, sizeof(data.unknown14));
  CHR_VOICE_DATA *registered = unknown003(id);
  if (registered != nullptr) {
    *registered = data;
  } else {
    unknown08.push_back(data);
  }

  if (isGroup) {
    u32 rest = static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_VO_GROUP), "Interval", group, 1));
    unknown13a8[group] = rest;
    if (rest != 0) {
      unknown1579 = true;
    }
  }

  int interval = GetBdatData(type, voice, BDAT_DATA_TYPE_INTERVAL).unknown00.valueU32;
  if (interval != 0) {
    bool hasRoom = unknown898.size() < 200;
    if (!hasRoom) {
      unknown898.pop_front();
    }
    CHR_INTERVAL_DATA data;
    data.unknown00 = interval;
    data.unknown04 = voice;
    data.unknown06 = id;
    unknown898.push_back(data);
  }

  return true;
}

int TalkManager::GetBdatDef(int type) const {
  if (type >= VOICE_TYPE_UNKNOWN_0 && type < VOICE_TYPE_COUNT) {
    return s_bdatDefs[type];
  }

  return -1;
}

TalkManager::unknown004 TalkManager::GetBdatData(CBdatWrapper &bdat, u32 id, BDAT_DATA_TYPE dataType) const {
  Bdat::uVal value = {0};
  bool isError = true;
  switch (dataType) {
  case BDAT_DATA_TYPE_PRIORITY:
    value.valueU32 = static_cast<u8>(Bdat::getValCheck(bdat.unknown00, "Priority", id, 1));
    isError = false;
    break;
  case BDAT_DATA_TYPE_GROUP:
    value.valueU32 = static_cast<u8>(Bdat::getValCheck(bdat.unknown00, "Group", id, 1));
    isError = false;
    break;
  case BDAT_DATA_TYPE_CT_DRIVER:
    value.valueU32 = static_cast<u16>(Bdat::getValCheck(bdat.unknown00, "CTDriver", id, 2));
    isError = false;
    break;
  case BDAT_DATA_TYPE_ENEMY_VC:
    value.valueU32 = static_cast<u16>(Bdat::getValCheck(bdat.unknown00, "EnemyVC", id, 2));
    isError = false;
    break;
  case BDAT_DATA_TYPE_COND_0:
    value.valueU32 = Bdat::getArrayValCheck(bdat.unknown00, "Cond", id, 0, 1).valueU8;
    isError = false;
    break;
  case BDAT_DATA_TYPE_COND_1:
    value.valueU8 = Bdat::getArrayValCheck(bdat.unknown00, "Cond", id, 1, 1).valueU8;
    isError = false;
    break;
  case BDAT_DATA_TYPE_LOT_RATE:
    value.valueF32 = static_cast<u32>(static_cast<u8>(Bdat::getValCheck(bdat.unknown00, "LotRate", id, 1))) * 0.01f;
    isError = false;
    break;
  case BDAT_DATA_TYPE_REPLY:
    value.valueU32 = static_cast<u16>(Bdat::getValCheck(bdat.unknown00, "Reply", id, 2));
    isError = false;
    break;
  case BDAT_DATA_TYPE_REPLY_GROUP:
    value.valueU32 = static_cast<u8>(Bdat::getValCheck(bdat.unknown00, "ReplyGroup", id, 1));
    isError = false;
    break;
  case BDAT_DATA_TYPE_VOICE_0:
    value = Bdat::getArrayValCheck(bdat.unknown00, "Voice", id, 0, 7);
    isError = false;
    break;
  case BDAT_DATA_TYPE_VOICE_1:
    value = Bdat::getArrayValCheck(bdat.unknown00, "Voice", id, 1, 7);
    isError = false;
    break;
  case BDAT_DATA_TYPE_VOICE_2:
    value = Bdat::getArrayValCheck(bdat.unknown00, "Voice", id, 2, 7);
    isError = false;
    break;
  case BDAT_DATA_TYPE_VOICE_3:
    value = Bdat::getArrayValCheck(bdat.unknown00, "Voice", id, 3, 7);
    isError = false;
    break;
  case BDAT_DATA_TYPE_INTERVAL:
    value.valueU32 = static_cast<u8>(Bdat::getValCheck(bdat.unknown00, "Interval", id, 1));
    isError = false;
    break;
  case BDAT_DATA_TYPE_SOLO_MODE:
    value.valueU32 = static_cast<u8>(Bdat::getValCheck(bdat.unknown00, "SoloMode", id, 1));
    isError = false;
    break;
  case BDAT_DATA_TYPE_COND_EX:
    value.valueU32 = static_cast<u16>(Bdat::getValCheck(bdat.unknown00, "CondEx", id, 2));
    isError = false;
    break;
  case BDAT_DATA_TYPE_FLAG_LOT_NUM:
    value.valueU8 = Bdat::getFlagVal(bdat.unknown00, "Flag", id, "LotNum") != 0;
    isError = false;
    break;
  case BDAT_DATA_TYPE_FLAG_NO_OVERWRITE:
    value.valueU8 = Bdat::getFlagVal(bdat.unknown00, "Flag", id, "NoOverwrite") != 0;
    isError = false;
    break;
  case BDAT_DATA_TYPE_FLAG_DEAD:
    value.valueU8 = Bdat::getFlagVal(bdat.unknown00, "Flag", id, "Dead") != 0;
    isError = false;
    break;
  case BDAT_DATA_TYPE_FLAG_NO_DIR:
    value.valueU8 = Bdat::getFlagVal(bdat.unknown00, "Flag", id, "NoDir") != 0;
    isError = false;
    break;
  case BDAT_DATA_TYPE_FLAG_NO_CHAIN:
    value.valueU8 = Bdat::getFlagVal(bdat.unknown00, "Flag", id, "NoChain") != 0;
    isError = false;
    break;
  case BDAT_DATA_TYPE_FLAG_NO_REPLY_OK:
    value.valueU8 = Bdat::getFlagVal(bdat.unknown00, "Flag", id, "NoReplyOK") != 0;
    isError = false;
    break;
  }
  unknown004 data = {value, isError};
  return data;
}

bool TalkManager::CheckPriority(int id, int priority, bool isExcludeSame) const { return CheckPriority(GetRegisterDataConst(id), priority, isExcludeSame); }

bool TalkManager::IsBladeChangeCondition(int condition, int bdatId, BattleCharacter *character) const {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_PERSONALITY);
  u8 type;
  int param;
  switch (condition) {
  case 33:
    type = Bdat::getValCheck(bdat, "BLC_A", bdatId, 1);
    param = static_cast<u16>(Bdat::getValCheck(bdat, "BLC_PARAM_A", bdatId, 2));
    break;
  case 34:
    type = Bdat::getValCheck(bdat, "BLC_B", bdatId, 1);
    param = static_cast<u16>(Bdat::getValCheck(bdat, "BLC_PARAM_B", bdatId, 2));
    break;
  case 35: {
    u16 blade = Bdat::getValCheck(bdat, "BLC_C", bdatId, 2);
    return BladeChangeManager::get()->GetBaseBladeBdatID(character->unknown118) == blade;
  }
  case 36: {
    u16 blade = Bdat::getValCheck(bdat, "BLC_D", bdatId, 2);
    return BladeChangeManager::get()->GetBaseBladeBdatID(character->unknown118) == blade;
  }
  default:
    return false;
  }

  switch (type) {
  case 1: {
    BattleCharacter *target = CharacterManager::get()->GetCharacterConst(character->GetBuddyTargetObjectHandle());
    if (target != nullptr) {
      const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
        if (targetParameter != nullptr) {
          int attribute = parameter->GetAttribute();
          if ((targetParameter->GetWeakAttributeFlag() & (1 << attribute)) != 0) {
            return true;
          }
        }
      }
    }
  } break;
  case 2: {
    u32 role = gf::GfDataBlade::getRole(character->unknowncc8);
    bool isUnique = true;
    mm::mtl::FixedVector<u8, 90> list;
    Utility::GetCharacterList(list, character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
    CharacterManager *manager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *other = manager->GetCharacterConst(id);
      if (other != nullptr && other->IsBlade() && gf::GfDataBlade::getRole(other->unknowncc8) == role) {
        isUnique = false;
        break;
      }
    }
    return isUnique;
  }
  case 3: {
    BattleCharacter *target = CharacterManager::get()->GetCharacterConst(character->GetBuddyTargetObjectHandle());
    if (target != nullptr) {
      const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
      if (targetParameter != nullptr && targetParameter->unknown5a7Data.unknown5a8_4 == param) {
        return true;
      }
    }
  } break;
  case 4: {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (buddy != nullptr && buddy->unknowncc8 == param) {
        return true;
      }
    }
  } break;
  // The breaks of cases 5 and 6 stay outside the braces: inside them clang merges away the list's cleanup switch.
  case 5: {
    mm::mtl::FixedVector<u8, 90> list;
    Utility::GetCharacterList(list, character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
    CharacterManager *manager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *other = manager->GetCharacterConst(id);
      if (other == nullptr || !other->IsBlade()) {
        continue;
      }
      if (other->unknowncc8 == param) {
        return true;
      }
    }
  } break;
  case 6: {
    f32 rate = param * 0.01f;
    mm::mtl::FixedVector<u8, 90> list;
    Utility::GetCharacterList(list, character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
    CharacterManager *manager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *other = manager->GetCharacterConst(id);
      if (other == nullptr) {
        continue;
      }
      const CharacterParameter *parameter = other->GetCharacterParameterConst(true);
      if (parameter == nullptr) {
        continue;
      }
      if (parameter->GetHPRate() <= rate) {
        return true;
      }
    }
  } break;
  case 7:
    return Utility::AI_GetDeadCharacterNum(character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND) >= param;
  case 8: {
    BattleGlobal *global = BattleGlobal::get();
    return global->unknown65e0_2 || global->unknown65e0_3;
  }
  default:
    break;
  }

  return false;
}

const TalkManager::CHR_VOICE_DATA *TalkManager::GetRegisterDataConst(int id) const {
  for (const CHR_VOICE_DATA &data : unknown08) {
    if (data.unknown11_5 == id) {
      return &data;
    }
  }

  return nullptr;
}

const TalkManager::CHR_VOICE_DATA *TalkManager::GetRegisterDataConst(gf::GF_OBJ_HANDLE *handle) const {
  for (const CHR_VOICE_DATA &data : unknown08) {
    if (data.unknown00 == handle) {
      return &data;
    }
  }

  return nullptr;
}

int TalkManager::GetPlayVoiceID(int id) const {
  const CHR_VOICE_DATA *data = GetRegisterDataConst(id);
  if (data == nullptr) {
    return 0;
  }

  return data->unknown10_3;
}

bool TalkManager::CheckPriority(const CHR_VOICE_DATA *data, int priority, bool isExcludeSame) const {
  if (data == nullptr) {
    return true;
  }

  if (data->unknown12_4 < priority) {
    return false;
  }

  if (data->unknown12_4 == priority && isExcludeSame) {
    return false;
  }

  return true;
}

// Inferred role: groups and rest time of each trigger; original type name unknown.
struct unknown006 {
  u8 unknown00;       // Inferred role: voice group of a driver; original member name unknown.
  u8 unknown01;       // Inferred role: voice group of a blade; original member name unknown.
  u8 unknown02;       // Inferred role: voice group of an enemy; original member name unknown.
  u8 unknown03 : 7;   // Inferred role: rest time; original member name unknown.
  u8 unknown03_7 : 1; // Inferred role: only while the arts palette is locked; original member name unknown.
};

static const unknown006 unknown009[52] = {{3, 0, 0, 0, 0},   {2, 0, 0, 0, 0},    {19, 0, 0, 0, 1},  {5, 0, 67, 0, 0}, {6, 0, 0, 0, 0},  {7, 0, 0, 0, 1},   {8, 0, 0, 0, 1},   {9, 0, 68, 0, 0},
                                          {10, 0, 69, 0, 0}, {11, 0, 70, 0, 1},  {12, 0, 0, 0, 1},  {21, 0, 0, 0, 0}, {23, 0, 0, 0, 1}, {25, 54, 0, 1, 0}, {26, 55, 0, 0, 0}, {27, 0, 72, 0, 0},
                                          {28, 0, 0, 0, 0},  {29, 56, 73, 0, 0}, {30, 0, 74, 0, 0}, {0, 60, 0, 0, 0}, {31, 0, 0, 0, 0}, {32, 59, 0, 0, 0}, {33, 0, 0, 0, 0},  {20, 0, 0, 0, 0},
                                          {34, 0, 0, 1, 1},  {0, 45, 0, 0, 1},   {35, 0, 75, 0, 0}, {0, 46, 0, 0, 0}, {0, 47, 0, 0, 0}, {0, 48, 0, 0, 0},  {0, 49, 0, 0, 0},  {0, 61, 0, 0, 0},
                                          {0, 50, 0, 0, 1},  {0, 51, 0, 0, 1},   {0, 52, 0, 0, 1},  {0, 53, 0, 0, 1}, {13, 0, 0, 0, 1}, {15, 0, 0, 0, 1},  {16, 0, 0, 0, 1},  {18, 0, 0, 0, 1},
                                          {17, 0, 0, 0, 1},  {0, 57, 0, 0, 1},   {22, 58, 0, 0, 1}, {0, 62, 0, 0, 0}, {0, 63, 0, 0, 0}, {0, 64, 0, 0, 0},  {37, 0, 0, 0, 1},  {38, 0, 0, 5, 1},
                                          {39, 0, 0, 0, 1},  {40, 0, 0, 0, 1},   {41, 0, 0, 3, 1},  {0, 0, 71, 0, 1}};

bool TalkManager::NotifyTrigger(int id, TRIGGER trigger, int lot, int param) {
  bool result = false;
  if (!(unknown12d8[trigger] > 0.0f)) {
    bool isEnable = true;
    if (trigger >= 0 && trigger <= 1) {
      if (unknown1577) {
        isEnable = false;
      } else {
        unknown1577 = true;
      }
    }

    if (isEnable && static_cast<u32>(trigger) < 52 && (!unknown009[trigger].unknown03_7 || BattleGlobal::get()->unknown65de_0)) {
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
      if (character != nullptr) {
        int group;
        if (character->IsBlade()) {
          group = unknown009[trigger].unknown01;
        } else if (character->IsPlayer()) {
          group = unknown009[trigger].unknown00;
        } else {
          group = unknown009[trigger].unknown02;
        }

        if (group == 0) {
          unknown1576 = false;
          return false;
        }
        u8 rest = unknown009[trigger].unknown03;
        int top = GetGroupTop(group);
        if (top >= 0) {
          int type;
          if (group < 42) {
            type = VOICE_TYPE_DRIVER;
          } else if (group < 65) {
            type = VOICE_TYPE_BLADE;
          } else if (group <= 75) {
            type = VOICE_TYPE_ENEMY;
          } else {
            type = VOICE_TYPE_UNKNOWN_0;
          }

          if (type != VOICE_TYPE_UNKNOWN_0 && RegisterTalk(id, top, type, -1, lot, param, true)) {
            unknown12d8[trigger] = rest;
            if (rest != 0) {
              unknown1578 = true;
            }
            result = true;
          }
        }
      }
    }
  }

  unknown1576 = false;
  return result;
}

int TalkManager::GetGroupTop(int group) const {
  if (group >= 0 && group <= 76) {
    u16 top = unknown14dc[group];
    return top == 0 ? -1 : top;
  }

  return -1;
}

gf::GAME_VOICE_HANDLE *TalkManager::PlayVoice(int id, int voice) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
  if (character != nullptr) {
    int type;
    if (character->IsBlade()) {
      type = VOICE_TYPE_BLADE;
    } else if (character->IsPlayer()) {
      type = VOICE_TYPE_DRIVER;
    } else {
      type = VOICE_TYPE_ENEMY;
    }
    if (RegisterTalk(id, voice, type, -1, 0, 0, false)) {
      const CHR_VOICE_DATA *data = GetRegisterDataConst(id);
      if (data != nullptr) {
        return data->unknown08;
      }
    }
  }
  return nullptr;
}

gf::GAME_VOICE_HANDLE *TalkManager::PlayVoice(int id, const char *name) {
  gf::GAME_VOICE_HANDLE *voice = nullptr;
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
  if (character != nullptr && character->unknown118 != gf::unknown020) {
    voice = gf::GfGameVoice::playVoice(character->unknown118, name, gf::CV_PRIO_UNKNOWN_2);
    if (voice != nullptr) {
      CHR_VOICE_DATA data;
      data.unknown00 = character->unknown118;
      data.unknown08 = voice;
      data.unknown10_0 = 0;
      data.unknown10_3 = 0;
      data.unknown11_5 = id;
      data.unknown12_4 = 0;
      data.unknown13_4 = 0;
      data.unknown13_6 = 0;
      data.unknown13_7 = 0;
      memset(data.unknown14, CHARACTER_COUNT, sizeof(data.unknown14));
      CHR_VOICE_DATA *registered = unknown003(id);
      if (registered != nullptr) {
        *registered = data;
        return voice;
      }
      unknown08.push_back(data);
    }
  }
  return voice;
}

bool TalkManager::RegisterSpecialWin() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_VO_WIN_SP);
  bool isHomuri = BattleGlobal::get()->unknown65df_6;
  int id = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  int num = 0;
  gf::GF_OBJ_HANDLE *handles[30];
  u16 ids[30];
  for (int end = id + count; id < end; id++) {
    u16 condition = Bdat::getValCheck(bdat, "FLD_CondID", id, 2);
    if (condition && !Utility::IsSatisfyConditionFld(condition)) {
      continue;
    }

    bool isAll = true;
    gf::GF_OBJ_HANDLE *speaker = gf::unknown020;
    for (int i = 0; i < 4; i++) {
      int slot;
      u32 value;
      if (i == 0) {
        slot = -1;
        value = Bdat::getValCheck(bdat, "NeedChrID", id, 2);
        if (!static_cast<u16>(value)) {
          continue;
        }
      } else {
        slot = i - 1;
        value = Bdat::getArrayValCheck(bdat, "ChrID", id, slot, 2).valueU32;
        if (!static_cast<u16>(value)) {
          isAll &= slot != 0;
          break;
        }
      }
      int chr = static_cast<u16>(value);

      bool isFound = false;
      if (chr < 10) {
        for (int party = 0; party < 3; party++) {
          gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(party);
          if (driver != gf::unknown020) {
            gf::DataParamAcc acc(driver);
            int driverId = acc.isValid() && acc.getObjType() == gf::OBJECT_TYPE_PC ? acc.getBdatId() : 0;
            if (driverId == chr) {
              isFound = true;
              if (isSpeakerSlot(slot)) {
                speaker = driver;
              }
              break;
            }
          }
        }
        if (slot >= 0 && chr == gf::DRIVER_UNKNOWN_1 && isFound) {
          int voice = Bdat::getArrayValCheck(bdat, "Voice", id, slot, 3).valueU32;
          if (voice >= 10000000 && voice <= 10999999 && !Utility::IsSatisfyCondition(8)) {
            isFound = false;
          }
        }
      } else {
        for (int party = 0; party < 3; party++) {
          gf::GF_OBJ_HANDLE *blade = gf::GfGameParty::getHandleBlade(party, -1);
          if (blade != gf::unknown020) {
            gf::DataParamAcc acc(blade);
            int bladeId = acc.isValid() ? acc.getBdatId() : 0;
            if (isHomuri && (bladeId == gf::BLADE_HOMURA || bladeId == gf::BLADE_HIKARI)) {
              bladeId = gf::BLADE_HOMURI;
            }
            if (bladeId == chr) {
              isFound = true;
              if (isSpeakerSlot(slot)) {
                speaker = blade;
              }
              break;
            }
          }
        }
      }

      isAll &= isFound;
      if (!isFound) {
        break;
      }
    }

    if (!isAll) {
      continue;
    }

    bool isWaiting = false;
    for (const unknown001 &data : unknown880) {
      bool isSame = data.unknown00 == id;
      isWaiting |= isSame;
      if (isSame) {
        break;
      }
    }
    bool isAdd = num < 30 && !isWaiting;
    if (isAdd) {
      handles[num] = speaker;
      ids[num] = id;
      num++;
    }
  }

  if (num <= 0) {
    return false;
  }

  int index = num == 1 ? 0 : ml::mtRand(num);
  gf::GF_OBJ_HANDLE *handle = handles[index];
  u16 voiceId = ids[index];
  if (!CheckPriority(handle, 15, false)) {
    return false;
  }

  Bdat::uVal number = Bdat::getArrayValCheck(bdat, "Voice", voiceId, 0, 3);
  mm::mtl::FixStr<16> name;
  name.format("%08u", number);
  gf::GAME_VOICE_HANDLE *voice = gf::GfGameVoice::playVoice(handle, name.c_str(), gf::CV_PRIO_UNKNOWN_2);
  if (voice == nullptr) {
    return false;
  }

  CHR_VOICE_DATA next = {handle, voice, VOICE_TYPE_WIN_SP, voiceId, 0, 15, 0, 0, 0, {CHARACTER_COUNT, CHARACTER_COUNT, CHARACTER_COUNT, CHARACTER_COUNT}};
  CHR_VOICE_DATA *registered = unknown008(handle);
  if (registered != nullptr) {
    *registered = next;
  } else {
    unknown08.push_back(next);
  }

  if (unknown880.size() >= 4) {
    unknown880.erase(unknown880.begin());
  }
  unknown001 data = {voiceId, 3};
  unknown880.push_back(data);
  return true;
}

} // namespace btl
