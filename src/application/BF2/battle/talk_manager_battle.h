#pragma once
#include <stddef.h>

#include "battle/character/character_manager_battle.h"
#include "bdat.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

struct CBdatWrapper;

namespace fw {
struct UpdateInfo;
}

namespace gf {
struct GF_OBJ_HANDLE;
struct GAME_VOICE_HANDLE;
} // namespace gf

namespace btl {

class BattleCharacter;

class TalkManager : public mm::mtl::PtrSingleton<TalkManager> {
public:
  enum TRIGGER {
    TRIGGER_UNKNOWN_36 = 36, // Inferred role: raised by AI_ChainAttack when the chain attack starts; original name unknown.
    TRIGGER_STRIKE_DAMAGE = 20,
    TRIGGER_UNKNOWN_4 = 4,   // Inferred role: a reaction starts, with the reaction id; original name unknown.
    TRIGGER_UNKNOWN_8 = 8,   // Inferred role: a character dies; original name unknown.
    TRIGGER_UNKNOWN_10 = 10, // Inferred role: the party gauge reaches a new stage; original name unknown.
    TRIGGER_UNKNOWN_19 = 19, // Inferred role: CheckInvalidSpAttack has reset the recast of the special attack; original name unknown.
    TRIGGER_UNKNOWN_28 = 28, // Inferred role: blade guard, one less for a player; original name unknown.
    TRIGGER_ENEMY_WIN = 26,
    TRIGGER_UNKNOWN_43 = 43, // Inferred role: first of three triggers raised when the character gets the hate, one per custom voice slot; original name unknown.
  };

  enum VOICE_TYPE {
    VOICE_TYPE_UNKNOWN_0, // Inferred role: no voice type; original name unknown.
    VOICE_TYPE_DRIVER,
    VOICE_TYPE_BLADE,
    VOICE_TYPE_ENEMY,
    VOICE_TYPE_WIN_SP,
    VOICE_TYPE_COUNT,
  };

  enum NARRATION_TYPE {
    NARRATION_TYPE_UNKNOWN_1 = 1, // Inferred role: the voice of one character; original name unknown.
    NARRATION_TYPE_UNKNOWN_2 = 2, // Inferred role: a common voice; original name unknown.
    NARRATION_TYPE_UNKNOWN_3 = 3, // Inferred role: a random voice of one character; original name unknown.
    NARRATION_TYPE_UNKNOWN_4 = 4,
  };

  struct CHR_VOICE_DATA {
    gf::GF_OBJ_HANDLE *unknown00;     // Inferred role: handle; original member name unknown.
    gf::GAME_VOICE_HANDLE *unknown08; // Inferred role: voice handle; original member name unknown.
    u32 unknown10_0 : 3;              // Inferred role: type; original member name unknown.
    u32 unknown10_3 : 10;             // Inferred role: voice id; original member name unknown.
    u32 unknown11_5 : 7;              // Inferred role: id; original member name unknown.
    u32 unknown12_4 : 8;              // Inferred role: priority; original member name unknown.
    u32 unknown13_4 : 2;              // Inferred role: lot of the voice; original member name unknown.
    u32 unknown13_6 : 1;              // Inferred role: played even by a dead character; original member name unknown.
    u32 unknown13_7 : 1;              // Inferred role: common voice; original member name unknown.
    u8 unknown14[4];                  // Inferred role: characters which answered, CHARACTER_COUNT past the last; original member name unknown.

    // Inferred role: clears the voice; original name unknown.
    void unknown007() { *this = CHR_VOICE_DATA{gf::unknown020, nullptr, 0, 0, 0, 0, 0, 0, 0, {CHARACTER_COUNT, CHARACTER_COUNT, CHARACTER_COUNT, CHARACTER_COUNT}}; }

    // Inferred role: the character has answered the voice already; original name unknown.
    bool unknown010(int id) const {
      bool isFound = false;
      for (int i = 0; i < 4 && unknown14[i] < CHARACTER_COUNT; i++) {
        bool isSame = unknown14[i] == id;
        isFound |= isSame;
        if (isSame) {
          break;
        }
      }
      return isFound;
    }
  };

  // Enumerator names are the column each case of GetBdatData reads, with the element of an array column or the flag name.
  enum BDAT_DATA_TYPE {
    BDAT_DATA_TYPE_PRIORITY,
    BDAT_DATA_TYPE_GROUP,
    BDAT_DATA_TYPE_CT_DRIVER,
    BDAT_DATA_TYPE_ENEMY_VC,
    BDAT_DATA_TYPE_COND_0,
    BDAT_DATA_TYPE_COND_1,
    BDAT_DATA_TYPE_LOT_RATE,
    BDAT_DATA_TYPE_REPLY,
    BDAT_DATA_TYPE_REPLY_GROUP,
    BDAT_DATA_TYPE_VOICE_0,
    BDAT_DATA_TYPE_VOICE_1,
    BDAT_DATA_TYPE_VOICE_2,
    BDAT_DATA_TYPE_VOICE_3,
    BDAT_DATA_TYPE_FLAG_LOT_NUM,
    BDAT_DATA_TYPE_FLAG_NO_OVERWRITE,
    BDAT_DATA_TYPE_FLAG_DEAD,
    BDAT_DATA_TYPE_FLAG_NO_DIR,
    BDAT_DATA_TYPE_FLAG_NO_CHAIN,
    BDAT_DATA_TYPE_FLAG_NO_REPLY_OK,
    BDAT_DATA_TYPE_INTERVAL,
    BDAT_DATA_TYPE_SOLO_MODE,
    BDAT_DATA_TYPE_COND_EX,
  };

  // Inferred role: a value read from a voice table; original type name unknown.
  struct unknown004 {
    Bdat::uVal unknown00; // Inferred role: value; original member name unknown.
    u8 unknown08;         // Inferred role: there is no table for the voice type; original member name unknown.

    unknown004() : unknown00(), unknown08(true) {}
    unknown004(Bdat::uVal val, bool error) : unknown00(val), unknown08(error) {}

    // Inferred role: the string of the column, nullptr without a table; original name unknown.
    const char *unknown009() const { return unknown08 ? nullptr : unknown00.valueString; }

    // Inferred role: the column was read and its flag is set; original name unknown.
    bool unknown006() const { return !unknown08 && unknown00.valueU8; }
  };

  // Inferred role: a waiting talk; original type name unknown.
  struct unknown001 {
    u16 unknown00; // Inferred role: voice id; original member name unknown.
    s8 unknown02;  // Inferred role: rest count; original member name unknown.
    u8 _03[0x4 - 0x3];
  };

  struct CHR_INTERVAL_DATA {
    f32 unknown00; // Inferred role: rest time; original member name unknown.
    u16 unknown04; // Inferred role: voice id; original member name unknown.
    u8 unknown06;  // Inferred role: character id; original member name unknown.
  };

  TalkManager();
  ~TalkManager();
  void ResetVoiceGroupID();
  static void Create();
  void Initialize();
  void NotifyMapChange();
  static void Destroy();
  void Finalize();
  void InitializeGroupTopData();
  bool IsTalk(int id) const;
  unknown004 GetBdatData(int type, u32 id, BDAT_DATA_TYPE dataType) const;
  unknown004 GetBdatData(CBdatWrapper &bdat, u32 id, BDAT_DATA_TYPE dataType) const;
  bool IsEnableFieldBladeChange() const;
  bool IsPlayingEnemyVoice() const;
  bool IsPlayingEnemyWinVoice() const;
  void StartBattleCallback();
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  bool CheckPriority(gf::GF_OBJ_HANDLE *handle, int priority, bool isExcludeSame) const;
  int GetBdatDef(int type) const;
  bool CheckPriority(int id, int priority, bool isExcludeSame) const;
  const CHR_VOICE_DATA *GetRegisterDataConst(int id) const;
  const CHR_VOICE_DATA *GetRegisterDataConst(gf::GF_OBJ_HANDLE *handle) const;
  int GetPlayVoiceID(int id) const;
  bool CheckPriority(const CHR_VOICE_DATA *data, int priority, bool isExcludeSame) const;
  int GetGroupTop(int group) const;
  bool NotifyTrigger(int id, TRIGGER trigger, int, int);
  gf::GAME_VOICE_HANDLE *PlayVoice(int id, int voice);
  gf::GAME_VOICE_HANDLE *PlayVoice(int id, const char *name);
  gf::GAME_VOICE_HANDLE *PlayNarrationVoice(NARRATION_TYPE type, int id, int param);

  // Inferred role: non-const GetRegisterDataConst; original name unknown.
  CHR_VOICE_DATA *unknown003(int id) {
    for (CHR_VOICE_DATA &data : unknown08) {
      if (data.unknown11_5 == id) {
        return &data;
      }
    }

    return nullptr;
  }

  // Inferred role: non-const GetRegisterDataConst by handle; original name unknown.
  CHR_VOICE_DATA *unknown008(gf::GF_OBJ_HANDLE *handle) {
    for (CHR_VOICE_DATA &data : unknown08) {
      if (data.unknown00 == handle) {
        return &data;
      }
    }

    return nullptr;
  }

  // Inferred role: value of a voice table as a number; original name unknown.
  int unknown005(int type, u32 id, BDAT_DATA_TYPE dataType) const {
    unknown004 data = GetBdatData(type, id, dataType);
    return data.unknown08 ? -999999 : data.unknown00.valueU32;
  }

  void RegisterNextVoice(const CHR_VOICE_DATA &data);
  bool RegisterSpecialWin();
  int DecideVoiceBdatID(int id, int voice, int type, int param5, int param6);
  bool RegisterTalk(int id, int voice, int type, int lot, int param5, int param6, bool isDecide);
  bool IsBladeChangeCondition(int condition, int bdatId, BattleCharacter *character) const;

  mm::mtl::FixedVector<CHR_VOICE_DATA, CHARACTER_COUNT> unknown08; // Inferred role: registered voices; original member name unknown.
  mm::mtl::FixedVector<unknown001, 4> unknown880;                  // Inferred role: waiting talks; original member name unknown.
  mm::mtl::FixedList<CHR_INTERVAL_DATA, 200> unknown898;           // Inferred role: rest times of the characters; original member name unknown.
  f32 unknown12d8[52];                                             // Inferred role: rest time of each trigger; original member name unknown.
  f32 unknown13a8[77];                                             // Inferred role: rest time of each voice group; original member name unknown.
  u16 unknown14dc[77];                                             // Inferred role: group tops; original member name unknown.
  bool unknown1576;                                                // Role and original member name unknown.
  bool unknown1577;                                                // Inferred role: one of the first two triggers was raised; original member name unknown.
  bool unknown1578;                                                // Inferred role: a trigger rest time runs; original member name unknown.
  bool unknown1579;                                                // Inferred role: a voice group rest time runs; original member name unknown.
};

static_assert(offsetof(TalkManager::CHR_INTERVAL_DATA, unknown04) == 0x04, "");
static_assert(offsetof(TalkManager::CHR_INTERVAL_DATA, unknown06) == 0x06, "");
static_assert(sizeof(TalkManager::CHR_INTERVAL_DATA) == 0x08, "");
static_assert(offsetof(TalkManager::CHR_VOICE_DATA, unknown08) == 0x8, "");
static_assert(offsetof(TalkManager::CHR_VOICE_DATA, unknown14) == 0x14, "");
static_assert(sizeof(TalkManager::CHR_VOICE_DATA) == 0x18, "");
static_assert(offsetof(TalkManager, unknown08) == 0x8, "");
static_assert(offsetof(TalkManager, unknown880) == 0x880, "");
static_assert(offsetof(TalkManager, unknown898) == 0x898, "");
static_assert(offsetof(TalkManager, unknown14dc) == 0x14dc, "");

} // namespace btl
