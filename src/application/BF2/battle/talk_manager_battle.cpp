#include "battle/talk_manager_battle.h"

#include "battle/battle_global.h"
#include "battle/character/battle_character.h"
#include "bdat.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_voice.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/rand.h"
#include "mm_mtl/fixstr.h"

namespace btl {

static const int s_bdatDefs[TalkManager::VOICE_TYPE_COUNT] = {-1, gf::BDAT_VO_BATTLE_DRIVER, gf::BDAT_VO_BATTLE_BLADE, gf::BDAT_VO_BATTLE_ENEMY, gf::BDAT_VO_WIN_SP};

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

int TalkManager::GetBdatDef(int type) const {
  if (type >= VOICE_TYPE_NONE && type < VOICE_TYPE_COUNT) {
    return s_bdatDefs[type];
  }

  return -1;
}

bool TalkManager::CheckPriority(int id, int priority, bool isExcludeSame) const { return CheckPriority(GetRegisterDataConst(id), priority, isExcludeSame); }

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
      data.unknown14 = 0x5a5a5a5a;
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

} // namespace btl
