#pragma once
#include <stddef.h>
#include <string.h>

#include "battle/arts_data.h"
#include "battle/character/action_command.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/character/elemental_combo_manager.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace fw {
struct Message;
struct UpdateInfo;
} // namespace fw

namespace navi {
class NvmshAcObj;
} // namespace navi

namespace gf {
struct GF_OBJ_HANDLE;
class EnviromentSensor;
class GfComEffectCaster;
class GfComProperty;
class GfObj;
class GfWeapon;
struct MsgObjectNotifyAsmCallback;
struct MsgObjectNotifyDamage;
struct MsgObjectNotifyDead;
} // namespace gf

enum BTL_SE {
  BTL_SE_HIT = 1,
};

namespace btl {

class GROUP_BLADE_DATA;
class GROUP_DATA;

constexpr u16 ANIMATION_INVALID = 39; // Inferred role: no animation; original name unknown.

class BattleCharacter {
public:
  // Names derived from the strings of the table read by GetAnimationCommandName (0x710002777c): ANIM_ID_ plus the string without its format, upper-cased.
  enum ANIM_ID : u8 {
    ANIM_ID_C_BTIDLE = 0,
    ANIM_ID_C_IDLE = 1,
    ANIM_ID_UNKNOWN_4 = 4, // Inferred role: locked walk; original name unknown.
    ANIM_ID_UNKNOWN_5 = 5, // Inferred role: locked walk backwards; original name unknown.
    ANIM_ID_C_MOVE = 6,
    ANIM_ID_C_BTTURNLA = 7,
    ANIM_ID_C_BTTURNLB = 8,
    ANIM_ID_C_BTTURNRA = 9,
    ANIM_ID_C_BTTURNRB = 10,
    ANIM_ID_C_ATTACK = 12,
    ANIM_ID_UNKNOWN_13 = 13, // Inferred role: arts, C_arts_%02d_%02d like 20; original name unknown.
    ANIM_ID_C_DEATHBLOW = 14,
    ANIM_ID_C_INCULDE = 15,
    ANIM_ID_C_BLADEARTS = 19,
    ANIM_ID_UNKNOWN_20 = 20, // Inferred role: arts, C_arts_%02d_%02d like 13; original name unknown.
    ANIM_ID_C_CHEER = 21,
    ANIM_ID_C_CHANGE = 27,
    ANIM_ID_UNKNOWN_30 = 30, // Inferred role: damage, C_damage like 29; original name unknown.
    ANIM_ID_C_KNOCKBACK = 31,
    ANIM_ID_C_DOWN_00 = 32,
    ANIM_ID_C_DOWN_01 = 33,
    ANIM_ID_C_BOUNCE = 34,
    ANIM_ID_C_DOWNPOSE = 35,
    ANIM_ID_C_RISE = 36,
    ANIM_ID_C_DEAD = 37,
  };
  enum SLOW_PROC_ID {};
  enum DELAY_VOICE_TYPE {
    DELAY_VOICE_TYPE_NORMAL,
  };
  enum ALPHA_PROC_ID {};
  enum ANIM_SPDATA_TYPE {
    ANIM_SPDATA_TYPE_UNKNOWN_0, // Inferred role: frame span, GetAnimSpecialProcData returns unknowndcc - unknowndc8; original name unknown.
  };
  enum BLADE_TIMER_MODE {};
  enum DROP_HEALPOT_TRIGGER {
    DROP_HEALPOT_TRIGGER_UNKNOWN_0 = 0, // Inferred role: raised by death; original name unknown.
    DROP_HEALPOT_TRIGGER_UNKNOWN_1 = 1, // Inferred role: raised by the fourth reaction; original name unknown.
    DROP_HEALPOT_TRIGGER_UNKNOWN_2 = 2, // Inferred role: raised by the fifth reaction; original name unknown.
    DROP_HEALPOT_TRIGGER_UNKNOWN_3 = 3, // Inferred role: raised by the strike damage; original name unknown.
  };
  enum DROP_ITEM_TYPE {
    DROP_ITEM_TYPE_UNKNOWN_0 = 0, // Inferred role: gold and items; original name unknown.
    DROP_ITEM_TYPE_UNKNOWN_1 = 1, // Inferred role: items only; original name unknown.
    DROP_ITEM_TYPE_UNKNOWN_2 = 2, // Inferred role: gold only; original name unknown.
    DROP_ITEM_TYPE_UNKNOWN_3 = 3, // Inferred role: dropped by the strike damage; original name unknown.
  };
  enum RIMBLOOM_ID {};
  enum ACTION_ID : u8 {
    ACTION_ID_UNKNOWN_0 = 0, // Inferred role: battle start, no action; original name unknown.
    ACTION_ID_IDLE = 1,
    ACTION_ID_UNKNOWN_2 = 2, // Inferred role: put out weapon; original name unknown.
    ACTION_ID_PUT_AWAY_WEAPON = 3,
    ACTION_ID_MOVE = 4,
    ACTION_ID_UNKNOWN_5 = 5, // Inferred role: kizuna max, paired with STATE_ID_UNKNOWN_68; original name unknown.
    ACTION_ID_ATTACK = 6,
    ACTION_ID_ARTS = 7,
    ACTION_ID_BLADE_ARTS = 8,
    ACTION_ID_BLADE_CHANGE = 9,
    ACTION_ID_SP_ATTACK = 10,
    ACTION_ID_UNKNOWN_11 = 11, // Inferred role: support, paired with STATE_ID_UNKNOWN_74; original name unknown.
    ACTION_ID_UNKNOWN_0E = 14, // Inferred role: lever gacha action; original name unknown.
    ACTION_ID_UNKNOWN_12 = 12, // Inferred role: set on a BLADE_GUARD action command; original name unknown.
    ACTION_ID_UNKNOWN_13 = 13, // Inferred role: set on an ATTACK_REPELLED action command; original name unknown.
    ACTION_ID_UNKNOWN_15 = 15, // Inferred role: knock back, paired with STATE_ID_UNKNOWN_78; original name unknown.
    ACTION_ID_UNKNOWN_16 = 16, // Inferred role: break, paired with STATE_ID_UNKNOWN_79; original name unknown.
    ACTION_ID_UNKNOWN_17 = 17, // Inferred role: dead, paired with STATE_ID_UNKNOWN_80; original name unknown.
    ACTION_ID_RESCUE = 18,
    ACTION_ID_UNKNOWN_20 = 20, // Inferred role: pick up a healing pot; original name unknown.
  };

  enum ATTACK_POSITION : u8 {
    ATTACK_POSITION_UNKNOWN_0 = 0, // Inferred role: no accuracy bonus; original name unknown.
    ATTACK_POSITION_UNKNOWN_3 = 3, // Inferred role: back of the target; original name unknown.
  };

  enum {
    DEAD_CHECK_IGNORE_CHAIN_ATTACK = 0x02,
  };

  enum {
    AI_FLAG_STOP = 0x02,
    AI_FLAG_STOP_FORCE = 0x04,
    AI_FLAG_SCOUT = 0x10,
  };

  enum MOVE_TYPE {
    MOVE_TYPE_TARGET = 0,
    MOVE_TYPE_FRONT = 2,
    MOVE_TYPE_SIDE = 3,
    MOVE_TYPE_LEFT = 4,
    MOVE_TYPE_RIGHT = 5,
    MOVE_TYPE_BACK = 6,
    MOVE_TYPE_BACKWARD = 7,
    MOVE_TYPE_SATELLITE_CLOCKWISE = 8,
    MOVE_TYPE_SATELLITE_COUNTERCLOCKWISE = 9,
    MOVE_TYPE_POSITION = 10,
  };

  struct CUSTOM_VOICE_DATA {
    CUSTOM_VOICE_DATA() : unknown00(0), unknown01(0) {}

    u8 unknown00; // Inferred role: voice id; original member name unknown.
    u8 unknown01; // Inferred role: voice type; original member name unknown.
  };

  enum EFFECT_ID {
    EFFECT_ID_KIZUNA_LINK = 1,
    EFFECT_ID_KIZUNA_AURA = 2,
    EFFECT_ID_NUM = 13,
  };

  // Layout evidence: SetAnimationMoveDistance (0x7100028cc4) fills the four halves of an 8-byte entry at 0xce4, and
  // GetAnimationMoveDistance (0x7100028e14) matches the first, third and fourth ones and reads the second unsigned.
  struct ANIMATION_MOVE_DISTANCE_DATA {
    ANIMATION_MOVE_DISTANCE_DATA() : unknown00(ANIMATION_INVALID) {}

    u16 unknown00; // Inferred role: animation id; original member name unknown.
    u16 unknown02; // Inferred role: distance in hundredths; original member name unknown.
    s16 unknown04; // Inferred role: first animation parameter; original member name unknown.
    s16 unknown06; // Inferred role: second animation parameter; original member name unknown.
  };

  struct ALPHA_PROC_DATA {
    ALPHA_PROC_DATA() {
      unknown10 = 0.0f;
      unknown0c = 0.0f;
      unknown08 = -1.0f;
      unknown04 = -1.0f;
      unknown00 = -1.0f;
    }

    f32 unknown00; // Inferred role: target alpha rate; original member name unknown.
    f32 unknown04; // Inferred role: start alpha rate; original member name unknown.
    f32 unknown08; // Inferred role: alpha rate; original member name unknown.
    f32 unknown0c; // Inferred role: time; original member name unknown.
    f32 unknown10; // Inferred role: duration; original member name unknown.
  };

  struct SLOW_PROC_DATA {
    SLOW_PROC_DATA() : unknown00(1.0f), unknown04(0.0f), unknown08(0.0f) {}

    f32 unknown00; // Inferred role: slow rate; original member name unknown.
    f32 unknown04; // Inferred role: time; original member name unknown.
    f32 unknown08; // Inferred role: counter; original member name unknown.
  };

  // Inferred role: delay voice entry; original name unknown.
  struct unknown009 {
    unknown009() : unknown00(-1) {}

    u16 unknown00; // Inferred role: time; original member name unknown.
    u16 unknown02; // Inferred role: priority; original member name unknown.
    s16 unknown04; // Inferred role: group; original member name unknown.
    u8 unknown06;  // Inferred role: voice id; original member name unknown.
  };

  struct AI_ACTION_DATA {
    int unknown00; // Inferred role: action; original member name unknown.
    int unknown04; // Inferred role: target; original member name unknown.
  };

  struct AI_MOVE_TARGET_PARAM {
    AI_MOVE_TARGET_PARAM() : unknown00(gf::unknown020), unknown30(0.0f), unknown34(0), unknown38(0), unknown3c(0.0f), unknown40(0), unknown44(0) {}

    gf::GF_OBJ_HANDLE *unknown00; // Inferred role: target handle; original member name unknown.
    mm::Vec3 unknown10;           // Inferred role: position used without a target; original member name unknown.
    mm::Vec3 unknown20;           // Inferred role: second position; original member name unknown.
    f32 unknown30;                // Inferred role: attack distance; original member name unknown.
    u8 unknown34;                 // Inferred role: action; original member name unknown.
    int unknown38;                // Inferred role: action target; original member name unknown.
    f32 unknown3c;                // Inferred role: scout time; original member name unknown.
    int unknown40;                // Role and original member name unknown.
    u8 unknown44;                 // Role and original member name unknown.
  };

  // Name from the symbol of SetReaction.
  struct RACTION_FCOMBO_DATA {
    int unknown00; // Inferred role: fight combo; original member name unknown.
    int unknown04; // Role and original member name unknown.
    u32 unknown08; // Role and original member name unknown.
  };

  struct HEALER_ENHANCE_PARAM {
    BattleCharacter *unknown00; // Inferred role: the other character; original member name unknown.
    bool unknown08;             // Inferred role: restricts the enhance to the healer; original member name unknown.
  };

  struct HEAL_TARGET_ENHANCE_PARAM {
    BattleCharacter *unknown00; // Inferred role: the other character; original member name unknown.
    bool unknown08;             // Inferred role: selects the second enhance; original member name unknown.
  };

  // Inferred role: the computed damage of a hit; original type name unknown.
  // Layout evidence: CalcDamage (0x710004e428) returns it and clears 0x00 and 0x0c to 0x13.
  struct unknown043 {
    unknown043() {
      unknown00 = 0;
      memset(&unknown0c, 0, sizeof(*this) - offsetof(unknown043, unknown0c));
    }

    u32 unknown00;        // Inferred role: damage; original member name unknown.
    u32 unknown04;        // Inferred role: damage blocked by the armor; original member name unknown.
    u32 unknown08;        // Inferred role: damage over the lowest HP; original member name unknown.
    u8 unknown0c;         // Inferred role: attribute; original member name unknown.
    u8 unknown0d;         // Inferred role: kind of direct damage; original member name unknown.
    u8 unknown0e;         // Inferred role: effect type of the hit; original member name unknown.
    u8 unknown0f_0 : 1;   // Inferred role: the arts targets the own side; original member name unknown.
    bool unknown0f_1 : 1; // Inferred role: status damage; original member name unknown.
    u8 unknown0f_2 : 1;   // Role and original member name unknown.
    u8 unknown0f_3 : 1;   // Role and original member name unknown.
    bool unknown0f_4 : 1; // Inferred role: fixed damage, set when the hit fails; original member name unknown.
    u8 unknown0f_5 : 1;   // Inferred role: missed; original member name unknown.
    u8 unknown0f_6 : 1;   // Inferred role: perfect avoid; original member name unknown.
    u8 unknown0f_7 : 1;   // Inferred role: guarded; original member name unknown.
    u8 unknown10_0 : 1;   // Inferred role: critical; original member name unknown.
    u8 unknown10_1 : 1;   // Inferred role: weak attribute; original member name unknown.
    u8 unknown10_2 : 1;   // Inferred role: overwrites the damage; original member name unknown.
    u8 unknown10_3 : 1;   // Role and original member name unknown.
    u8 unknown10_4 : 1;   // Inferred role: absorbed; original member name unknown.
    u8 unknown10_5 : 1;   // Role and original member name unknown.
    u8 unknown10_6 : 1;   // Inferred role: kills; original member name unknown.
    u8 unknown10_7 : 1;   // Inferred role: ignores the armor; original member name unknown.
    u8 unknown11_0 : 1;   // Role and original member name unknown.
    bool unknown11_1 : 1; // Role and original member name unknown.
    u8 unknown11_2 : 1;   // Inferred role: damage avoided; original member name unknown.
    u8 : 5;
    u8 unknown12; // Role and original member name unknown.
    u8 unknown13; // Role and original member name unknown.
  };

  // Layout evidence: DecideDamage (0x71000555b0) and NotifyDamage (0x7100050988). Name from the symbol of DecideDamage.
  struct NOTIFY_DAMAGE_DATA {
    NOTIFY_DAMAGE_DATA() {
      unknown00 = nullptr;
      unknown08 = nullptr;
      unknown10 = nullptr;
      unknown18 = 0;
      unknown1c = 0;
      unknown20 = 0.0f;
      unknown24 = 0.0f;
      unknown3c = 0;
      unknown40 = 1.0f;
      unknown44 = 0;
      unknown45 = 0;
      unknown46 = 0;
      unknown47 = 0;
      unknown48 = true;
      unknown49 = false;
      unknown4a = true;
      unknown4b = true;
      unknown4c = true;
      unknown4d = true;
    }

    BattleCharacter *unknown00; // Inferred role: attacker; original member name unknown.
    BattleCharacter *unknown08; // Role and original member name unknown.
    const ARTS_DATA *unknown10; // Inferred role: arts; original member name unknown.
    int unknown18;              // Inferred role: hit index; original member name unknown.
    u32 unknown1c;              // Inferred role: attack id; original member name unknown.
    f32 unknown20;              // Inferred role: recast and gauge value of the hit; original member name unknown.
    f32 unknown24;              // Inferred role: shake of the damage position; original member name unknown.
    unknown043 unknown28;       // Inferred role: damage of the hit; original member name unknown.
    u8 unknown3c;               // Inferred role: attack position; original member name unknown.
    f32 unknown40;              // Inferred role: buff time; original member name unknown.
    u8 unknown44;               // Inferred role: buff of the hit; original member name unknown.
    u8 unknown45;               // Inferred role: fight combo of the hit; original member name unknown.
    u8 unknown46;               // Inferred role: reaction of the fight combo; original member name unknown.
    u8 unknown47;               // Inferred role: the buff is only displayed; original member name unknown.
    bool unknown48;             // Inferred role: not a critical hit sound; original member name unknown.
    bool unknown49;             // Role and original member name unknown.
    bool unknown4a;             // Role and original member name unknown.
    bool unknown4b;             // Inferred role: the hit raises hate; original member name unknown.
    bool unknown4c;             // Inferred role: the arts decides whether the hit is an attack; original member name unknown.
    bool unknown4d;             // Inferred role: the hit has an effect; original member name unknown.
  };

  // Parameters of GetDamageEnhanceRate. Name from its symbol; layout evidence: CalcDamage (0x710004e428).
  struct DAMAGE_ENHANCE_PARAM {
    BattleCharacter *unknown00;      // Inferred role: target; original member name unknown.
    const ARTS_SLOT_DATA *unknown08; // Inferred role: arts slot; original member name unknown.
    const ARTS_DATA *unknown10;      // Inferred role: arts; original member name unknown.
    int unknown18;                   // Inferred role: attribute; original member name unknown.
    int unknown1c;                   // Inferred role: attack position; original member name unknown.
    u8 unknown20;                    // Inferred role: overwrites the damage, output; original member name unknown.
  };

  // Parameters of GetDefenseEnhanceRate. Name from its symbol; layout evidence: CalcDamage (0x710004e428).
  struct DEFENSE_ENHANCE_PARAM {
    BattleCharacter *unknown00; // Inferred role: attacker; original member name unknown.
    int unknown08;              // Inferred role: attribute; original member name unknown.
    int unknown0c;              // Inferred role: attack position; original member name unknown.
    bool unknown10;             // Inferred role: physical attack; original member name unknown.
  };

  // Layout evidence: DecideDamage (0x71000555b0). Name from the symbol of DecideDamage.
  struct NOTIFY_DAMAGE_RET {
    NOTIFY_DAMAGE_RET() {
      unknown08 = false;
      memset(unknown00, 0, sizeof(unknown00));
    }

    bool unknown00[8]; // Inferred role: results, the last one is set when the hit kills; original member name unknown.
    bool unknown08;    // Inferred role: immortal; original member name unknown.
  };

  enum HATE_FLUCTUATE_TYPE {
    HATE_FLUCTUATE_TYPE_UNKNOWN_0 = 0, // Inferred role: rate of the value with the enhance; original name unknown.
    HATE_FLUCTUATE_TYPE_UNKNOWN_1 = 1, // Inferred role: rate of the value; original name unknown.
    HATE_FLUCTUATE_TYPE_UNKNOWN_2 = 2, // Inferred role: passed to the enemies as type 3; original name unknown.
    HATE_FLUCTUATE_TYPE_UNKNOWN_3 = 3, // Inferred role: rate of the value and count; original name unknown.
    HATE_FLUCTUATE_TYPE_UNKNOWN_4 = 4, // Inferred role: passed to the enemies as type 5; original name unknown.
    HATE_FLUCTUATE_TYPE_UNKNOWN_5 = 5, // Inferred role: per count amount; original name unknown.
  };

  // Parameters of GetHitEnhanceRate and GetAvoidEnhanceRate. Names from their symbols; neither reads it.
  struct HIT_ENHANCE_PARAM {
    BattleCharacter *unknown00; // Role and original member name unknown.
  };
  struct AVOID_ENHANCE_PARAM {
    BattleCharacter *unknown00; // Role and original member name unknown.
  };

  struct DIRECT_DAMAGE_DATA {
    BattleCharacter *unknown00; // Inferred role: healer; original member name unknown.
    int unknown08;              // Inferred role: damage type; original member name unknown.
    u32 unknown0c;              // Inferred role: value; original member name unknown.
    u8 unknown10;               // Inferred role: heal flag; original member name unknown.
    bool unknown11;             // Role and original member name unknown.
    bool unknown12;             // Role and original member name unknown.
  };

  struct AI_MOVE_PARAM {
    AI_MOVE_PARAM() : unknown00(0.0f), unknown04(0.0f), unknown08(MOVE_TYPE_TARGET), unknown10(nullptr), unknown18(reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1)) {}

    f32 unknown00;                // Inferred role: distance; original member name unknown.
    f32 unknown04;                // Inferred role: time; original member name unknown.
    MOVE_TYPE unknown08;          // Inferred role: move type; original member name unknown.
    const mm::Vec3 *unknown10;    // Inferred role: position; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown18; // Inferred role: target handle; original member name unknown.
  };

  struct CALC_BLADE_MOVE_POS_PARAM {
    const BattleCharacter *unknown00; // Inferred role: driver; original member name unknown.
    const BattleCharacter *unknown08; // Inferred role: blade; original member name unknown.
    const mm::Vec3 *unknown10;        // Inferred role: direction; original member name unknown.
    u8 unknown18;                     // Inferred role: keeps the side chosen before; original member name unknown.
  };

  // Inferred role: input and result of CheckValidPosition; original type name unknown.
  struct CHECK_VALID_POS_DATA {
    CHECK_VALID_POS_DATA(const mm::Vec3 &position, f32 time) : unknown59(false) {
      unknown10 = position;
      unknown20 = position;
      unknown40 = 1.5f;
      unknown44 = 0.5f;
      unknown48 = time;
      unknown4c = 0.5f;
      unknown50 = 8;
      unknown54 = 10;
      unknown58 = false;
    }

    mm::Vec3 unknown00; // Inferred role: result position; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: target position; original member name unknown.
    mm::Vec3 unknown20; // Inferred role: start position; original member name unknown.
    mm::Vec3 unknown30; // Inferred role: direction; original member name unknown.
    f32 unknown40;      // Role and original member name unknown.
    f32 unknown44;      // Role and original member name unknown.
    f32 unknown48;      // Inferred role: time; original member name unknown.
    f32 unknown4c;      // Role and original member name unknown.
    int unknown50;      // Role and original member name unknown.
    int unknown54;      // Role and original member name unknown.
    bool unknown58;     // Role and original member name unknown.
    bool unknown59;     // Inferred role: the direction is set; original member name unknown.
  };

  BattleCharacter();
  virtual ~BattleCharacter();
  virtual void BeforeUpdate(const fw::UpdateInfo &updateInfo);
  virtual void Update();
  virtual void AfterUpdate();
  virtual void SetAnimationCallback(ANIM_ID animId, int, int, const char *);
  virtual void OnLandCallback(bool, bool);
  virtual void LandingCallback();
  virtual void BoundCallback();
  virtual void SetActionCallback(ACTION_ID actionId);

  void ResetCustomVoiceData();
  void SetupCustomVoiceData();
  void ResetAnimationMoveDistance();
  void ResetAlphaAnimation();
  void InitializeEnhanceProcData(bool isFinalizeArtsEffect);
  const CharacterParameter *GetCharacterParameterConst(bool) const;
  bool IsPlayer() const;
  bool IsBlade() const;
  bool IsEnemy() const;
  bool IsDriver() const;
  void NotifySufferDamage(const gf::MsgObjectNotifyDamage &message);
  void NotifyBattleStart(bool isStart);
  void AsmCallback(const gf::MsgObjectNotifyAsmCallback &message);
  void SetFightCombo(int combo, int unknown, bool isReaction, int reaction, const mm::Vec3 *position, u32 attribute);
  bool SetReaction(int reaction, int level, BattleCharacter *attacker, bool isFightCombo, int *result, const RACTION_FCOMBO_DATA *combo);
  bool CheckRequestPermit();
  f32 GetWeaponAttack(bool isRevised, bool isAverage) const;
  f32 GetCriticalRate(const ARTS_DATA &data, int kizunaStage) const;
  f32 GetGuardDamageRate(int attribute);
  f32 GetDamageEnhanceRate(DAMAGE_ENHANCE_PARAM &param) const;
  f32 GetDefenseEnhanceRate(DEFENSE_ENHANCE_PARAM &param) const;
  unknown043 CalcDamage(gf::GF_OBJ_HANDLE *handle, ATTACK_POSITION position, const ARTS_SLOT_DATA &slot, const ARTS_DATA &data, int hit, u32 attack, int count, bool isArtsPermit);
  f32 GetCriticalProbabilityEnhanceRate() const;
  int CheckResistReaction(int reaction, BattleCharacter *attacker, bool isFightCombo);
  void DispReactionUI(int reaction, int resist, const mm::Vec3 *position);
  void FluctuateIdea(int type, int level, int levelDiff);
  bool StartBladeArts(int arts, bool isUnknown, bool isForce);
  bool StartArts(int arts, bool isMove, bool isForce);
  void NotifyBattleEnd();
  void JoinProc(f32 rate, bool isScout);
  void SummonProc(int summon, bool isRelative);
  void CalcDownAnimationStepFrame(f32 height);
  void SpeakArtsVoice(const ARTS_DATA &data);
  void InitializeArtsEffect(const ARTS_SLOT_DATA &slot, const ARTS_DATA &data);
  void SetWeaponType(int weaponType);
  void SetCollisionPriority(int priority);
  void ResetCollisionPriority();
  void SetChrCollisionFlag(bool isEnable);
  void WriteBackChrCollisionFlag();
  bool IsOnSlide() const;
  void TurnObject(gf::GF_OBJ_HANDLE *handle, bool, bool);
  void ActionRun();
  void LockTarget();
  bool CheckPermitArts(u32 attack);
  void FluctuateTrust(int type, int level);
  void IsKakuseiEffect(bool &isEnable, bool &isKakusei) const;
  bool IsGuardReflect(int guard);
  bool IsEnableGuard(ATTACK_POSITION position) const;
  bool StartBladeSupport(int support);
  void PostManagerUpdate(const fw::UpdateInfo &updateInfo);
  void UpdateHateRingData();
  void AchieveCondition(int condition, u32 value) const;
  void SetAttackTarget(gf::GF_OBJ_HANDLE *handle, bool isNotify);
  void CheckWeaponDistance(gf::GF_OBJ_HANDLE *handle);
  f32 GetArtsAttackDistance(const ARTS_DATA &data) const;
  void NotifyBuffStart(int buff);
  void CreateBuffEffect(int buff, bool);
  void FinishLaunchRotate();
  bool IsPlayAnimation(ANIM_ID animId, int, int) const;
  const char *GetAnimationCommandName(ANIM_ID animId, int, int) const;
  const char *GetAnimationStateName(ANIM_ID animId, int, int) const;
  bool DeleteRegisterCommand(ActionCommand::COMMAND_TYPE type);
  void SetUpperCollisionPriority(int priority);
  void StopEnd();
  bool StartBackHome();
  void SetPosition(const mm::Vec3 &position, bool);
  void SetOneShotRimBloom(int id);
  void InitializeAiData(bool isReset);
  void InitializeActionData(ACTION_ID actionId);
  void ReflectAnimationSpeed();
  void UpdateCustomVoiceEndFlag();
  void RegisterAlphaAnimation(ALPHA_PROC_ID id, f32 rate, f32 time, bool isGroup);
  void DeleteAnimSpecialProc();
  void NotifyBuddyWarp();
  void SetWarpPostureByDir(const mm::Vec3 &direction);
  bool IsInputStick(mm::Vec3 *stick, bool isCamera) const;
  bool IsBanOperate() const;
  bool IsInputButton(gf::pc::InputID input) const;
  bool IsInputButtonDirect(gf::pc::InputID input) const;
  void RegisterBladeGuardCommand();
  void SetExitBattle(bool, bool);
  void ActionCommandEndBladeArts();
  int SetAnimation(ANIM_ID animId, bool, int, int, bool, bool);
  void StartFullBurst(int value);
  CharacterParameter *GetCharacterParameter(bool);
  bool IsControlCharacter() const;
  bool AI_Warp(ACTION_ID action);
  bool CheckWarp(ACTION_ID action, mm::Vec3 &position, bool &isDirect);
  bool SetWarp(const mm::Vec3 &position, bool isDirect, f32 time);
  void SetLimitHP(int limit);
  bool IsControlCharacterGroup() const;
  bool IsDead(u32 flags) const;
  bool IsMoveHealPot() const;
  void NotifyAngryEnd();
  void DispEnhanceName(const CharacterParameter::ENHANCE_DATA &data) const;
  void DispEnhanceNameDirect(int text, bool flag) const;
  int GetArtsAttr(const ARTS_DATA &data, u32 attack) const;
  f32 GetAnimationMoveLength(f32 start, f32 end, bool isCache);
  bool GetObjectNearPosition(gf::GF_OBJ_HANDLE *handle, gf::GF_OBJ_HANDLE *target, mm::Vec3 &position, mm::Vec3 *, mm::Vec3 *) const;
  void GetObjectNearPosition(const mm::Vec3 &, const mm::Vec3 &, f32, mm::Vec3 &, mm::Vec3 *) const;
  void ExitSendPowerProc(f32 time);
  void CalcLocomotionMoveRate(f32 maxRate);
  bool IsNoDamage(bool) const;
  bool GetTargetPosDirection(const mm::Vec3 &position, mm::Vec3 &direction, bool, bool) const;
  bool GetTargetDirection(mm::Vec3 &direction, bool, bool, gf::GF_OBJ_HANDLE *target) const;
  void AddTrust(u32 point, int level);
  void StopStart(f32 time, bool isSyncBuddy);
  bool CheckPowerCharge(u32 attack);
  void NotifyBuddyFightCombo(gf::GF_OBJ_HANDLE *handle, int fightCombo);
  void NotifyBuddySufferFightCombo(int id, int fightCombo);
  void NotifyElementalCombo(gf::GF_OBJ_HANDLE *handle, int combo, bool isUnite);
  void NotifySufferElementalCombo(int id, int combo);
  void NotifyBuffEnd(int buff, f32 rest, bool isEnd);
  void NotifyAngryStart();
  void NotifyBackAttack(int id);
  void NotifyChangeAttr(gf::GF_OBJ_HANDLE *handle, u32 attribute, u32 oldAttribute);
  void NotifyDropHealpot();
  void NotifyEnemyAngry(gf::GF_OBJ_HANDLE *handle);
  void NotifyFriendDead(int id);
  void NotifyKillSpAttack();
  bool NotifyBuddyAvoid(int level);
  void NotifyLostHateTarget(int);
  void NotifyGetHateTarget(int id, bool isFirst);
  void ResetHate();
  void SetAction(ACTION_ID actionId, bool, bool, int, f32);
  void AttackProc(const ARTS_SLOT_DATA &slot, const ARTS_DATA &arts, int, gf::GF_OBJ_HANDLE *target, const mm::Vec3 *, const mm::Vec3 *, u32, bool);
  void AttackTimingRactProc(const ARTS_DATA &data, int hit, gf::GF_OBJ_HANDLE *target, u32 attack);
  u8 CheckAttackPosition(gf::GF_OBJ_HANDLE *handle, bool, bool *) const;
  bool IsBattle() const;
  void DeleteKizunaAuraEffect();
  void DeleteKizunaLinkEffect();
  int GetBuffEffectIndex(int buff) const;
  void DeleteEffect(int effect, int fadeFrame);
  void CancelButtonChallenge();
  void UpdateBladeGuardEffect(const mm::Vec3 *position);
  void AlphaAnimation(ALPHA_PROC_ID alpha);
  void AnimationSpecialProc();
  void ModifyDirection();
  void TurnProc();
  void ResetWarp();
  void DropHeadPotTrigger(DROP_HEALPOT_TRIGGER trigger);
  void DropHeadPot(f32 rate, int numMin, int numMax, int lvMin, int lvMax, int num);
  void DropItem(DROP_ITEM_TYPE type, bool);
  void UpdateTarget();
  void SetupSpecialEnhanceData();
  void WeaponMountProc();
  void UpdateEffect();
  void KizunaLinkEffectProc();
  void KizunaAuraEffectProc();
  void AIUpdate();
  void AttackUpdate();
  bool ExternalForceProc();
  bool ModifyMoveData();
  void AimIKProc();
  void ElementalComboDirectionFinalize(int *intData, f32 *floatData);
  void FluctuateKizuna(int type, f32 value);
  void PlayArtsSE(int number);
  void ActionProc();
  void SendPowerProc();
  void unknown013();
  void FullBurstProc();
  void ActionIdle();
  void ActionPutOutWeapon();
  void ActionPutAwayWeapon();
  void ActionKizunaMax();
  void ActionAttack();
  void ActionArts();
  void ActionBladeArts();
  void ActionBladeChange();
  void ActionSpAttack();
  void ActionSupport();
  void ActionRepelled();
  void ActionDown();
  void ActionKnockBack();
  void ActionDead();
  void ActionRescue();
  void ModifyMoveData_FlyHeight();
  void ModifyMoveData_AttackTarget();
  void ModifyMoveData_CheckFall();
  void ModifyMoveData_NotOnLandHorz();
  bool IsDispWeaponAlpha(int alpha) const;
  bool IsBoss() const;
  bool IsNamed() const;
  bool IsBossOrNamed() const;
  bool IsMove() const;
  bool IsBound() const;
  void SetRimBloom(RIMBLOOM_ID id, bool isEnable);
  int GetGroupIndex() const;
  void AddUseWeapon();
  void StartBladeTimer(BLADE_TIMER_MODE mode);
  void EndBladeTimer(BLADE_TIMER_MODE mode);
  bool PlaySE(BTL_SE se, int number, const mm::Vec3 *position, bool isFollow);
  void PlayHitSE(int kind, bool isCritical, const mm::Vec3 *position);
  void PlayHitAttrSE(int attribute, const mm::Vec3 *position);
  void PlayHitBulletSE(int attribute, const mm::Vec3 *position);
  int GetIKData(f32 &weight, f32 &height) const;
  void SetupPosDir();
  const GROUP_DATA *GetGroupDataConst() const;
  bool IsEnableSpeakVoice() const;
  gf::GF_OBJ_HANDLE *GetBuddyTargetObjectHandle() const;
  const GROUP_BLADE_DATA *GetBladeDataConst(int index) const;
  int GetTrustRank(int index) const;
  bool IsPriorityReaction(int left, int right) const;
  int GetArtsSlotIndex(int arts) const;
  bool IsBladeArtsEnd() const;
  const ARTS_SLOT_DATA &GetSupportSlotData(int slot) const;
  const ARTS_SLOT_DATA &GetArtsSlotData(int slot, bool isTalent, int index) const;
  void GetSlotArtsData(ARTS_DATA &data, int slot, bool isTalent, int index) const;
  bool IsPerfectAvoid() const;
  gf::GF_OBJ_HANDLE *GetWeaponObjectHandle(bool isAlternate) const;
  void ResetRequestPermit();
  gf::GfComProperty *GetComPropertyConst() const;
  gf::GfComEffectCaster *GetEffectCaster();
  gf::GfWeapon *GetWeaponInfo() const;
  gf::GfComEffectCaster *GetWeaponEffectCaster();
  int GetDriverType() const;
  bool IsAnimationEnd() const;
  // TurnProc (0x7100026674): testing unknownf91_1 directly or comparing it with zero gives 252 instructions instead of 253, folding the cset for returning to idle.
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  bool IsAnimationLoop() const { return unknownf91_1; }
  const void *GetAnimationAppendix(const char *) const;
  const char *GetNowAnimationStateName() const;
  bool IsAnimationState(const char *) const;
  f32 GetAnimationTime() const;
  f32 GetAnimationFrame() const;
  f32 GetAnimationLengthFrame() const;
  f32 GetAnimationLengthSec() const;
  bool IsEnableTurnAI() const;
  void TurnDirection(const mm::Vec3 &direction, bool, bool);
  void TurnTarget(bool, bool, bool);
  int GetKizunaStage(f32 *rate) const;
  int GetHateEnemyNum() const;
  int GetSeType(int type, int attr) const;
  void AddRecast(f32 recast, bool isRate, int slot);
  bool SetAngry(bool isAngry, f32 time);
  void RegisterDelayVoice(DELAY_VOICE_TYPE type, f32 time, int voice, int group, int priority);
  bool IsAngry() const;
  void UpdateBuffEffect();
  void UpdateBuffEffect(int buff);
  void UpdateLaunchEffect();
  f32 GetLaunchEffectScale() const;
  void UpdateTargetLockArrow();
  void DispElementalEffectUI(int effect);
  void SlowProc();
  void ScoutProc();
  f32 GetChainSec();
  f32 SatisfyEnhanceCondition(int enhance, int, f32, void *, bool);
  void ResetChangeActionStopSeData();
  void ReturnBladeChange();
  void ReturnBladeArts();
  void FinalizeArtsEffect(bool);
  ActionCommand *GetFreeCommand();
  ActionCommand *GetActionCommand(ACTION_ID action, bool isSet);
  bool IsRegisterCommand(ActionCommand::COMMAND_TYPE type) const;
  void ActionCommandRun(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandBladeArts(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void HealDirect(u32 value, int, BattleCharacter *healer);
  void HealHpRate(f32 rate, int, BattleCharacter *healer);
  void HealByRate(u32 value, f32 rate, int, BattleCharacter *healer);
  void HealFriendByRate(u32 value, f32 rate, int, BattleCharacter *healer);
  void HealFriendHpRate(f32 rate, int, BattleCharacter *healer);
  void ReviveHeal(BattleCharacter *reviver);
  bool IsEnableBladeGuard() const;
  bool IsEnableCancelReaction() const;
  void AddPartyGauge(f32 value);
  void FluctuatePartyGauge(int);
  bool IsInAttackRange(int slot, f32 *distance) const;
  int IsEnableArts(int, int slot, int, gf::GF_OBJ_HANDLE *target) const;
  bool IsRescue() const;
  void AddKizuna(f32 kizuna);
  void AddKizunaStage(int stage);
  void SetKizunaStage(int stage);
  void SetSpAttackRecastByLevel(int level, bool);
  void SetSuperArmorTime(f32 time);
  void AddSlotRecast(int slot, f32 recast, bool isRate);
  bool isAnyRescueMoving() const;
  bool AI_Rescue(ACTION_ID actionId, int target);
  bool AI_BladeChange(ACTION_ID actionId, int blade);
  bool AI_SpAttack(ACTION_ID actionId, bool, bool);
  bool AI_Arts(ACTION_ID actionId, int slot);
  bool AI_Attack(ACTION_ID actionId, bool);
  bool IsProcAI(bool) const;
  bool AI_Move(ACTION_ID actionId, bool, const AI_MOVE_PARAM *param);
  bool MoveStop(bool isForce);
  AI_ACTION_DATA GetAIActionData() const { return unknown1160; }
  void SetScout(bool isScout);
  bool IsScout() const;
  gf::GF_OBJ_HANDLE *GetRescueTarget() const;
  void Initialize(gf::GF_OBJ_HANDLE *handle, int id);
  void BattleEndInitialize();
  void PreManagerUpdate(const fw::UpdateInfo &updateInfo);
  void DelayVoiceProc();
  void ManagerUpdate(const fw::UpdateInfo &updateInfo);
  void ResetHateRingData();
  void ResetDelayVoice();
  void DispBladeLine(bool isOn, f32 time);
  gf::GfObj *GetObject() const;
  gf::GF_OBJ_HANDLE *GetControlCharacterHandle() const;
  gf::GfObj *GetObject(gf::GF_OBJ_HANDLE *handle) const;
  bool IsEnableBackHome() const;
  bool IsDisp() const;
  int GetWeaponType(bool isAsm) const;
  const CUSTOM_VOICE_DATA *GetCustomVoiceData(int voice, int *index) const;
  bool IsCustomVoice(int voice) const;
  void SetCustomVoiceEndFlag(int voice, bool isEnd);
  bool PlayCustomVoice(int voice);
  void ClearCustomVoiceEndFlag(u32 flags);
  int GetWeaponSeType() const;
  void GetMoveDataPerSec(mm::Vec3 &moveData) const;
  void SetAnimationSpeed(f32 speed);
  void SetBattleFace(bool isEnable, f32 time);
  void SetAnimationMoveDistance(f32 distance);
  f32 GetAnimationMoveDistance();
  void SetIKData(const ARTS_DATA &data);
  void StrikeDamageProc();
  bool RegisterAnimSpecialProc(ANIM_ID animId, int, int);
  void NotifyStrikeDamage(int);
  void NotifyDirectDamage(const DIRECT_DAMAGE_DATA &data);
  void ResetAlphaRate(int alpha);
  void UpdateEffectPositionScale(int effect, const char *node, f32 scale);
  f32 GetSyncCount(bool isSlow) const;
  f32 GetDt(bool isSlow, bool isStopCheck) const;
  void RegisterSlow(SLOW_PROC_ID slow, f32 rate, f32 time);
  void DeleteSlow(SLOW_PROC_ID slow);
  int GetAlphaSetID(ALPHA_PROC_ID alpha);
  bool IsPause() const;
  f32 GetSystemDt() const;
  f32 GetSystemSyncCount() const;
  bool IsEnableBladeChangeAction(ACTION_ID actionId) const;
  void EnhanceProc();
  bool IsEnableBattleFace() const;
  void NotifyHateElse();
  void SetBladeSupportCondition(int condition);
  void AddIdea(u32 idea, u32 point);
  bool CheckIdeaJustLevel(int level) const;
  void SetNoDamageTime(f32 time);
  void SetPerfectAvoidTime(f32 time);
  f32 GetFriendEnhanceRate(int enhance, bool) const;
  f32 GetHealerEnhanceRate(HEALER_ENHANCE_PARAM &param) const;
  f32 GetHealTargetEnhanceRate(HEAL_TARGET_ENHANCE_PARAM &param) const;
  f32 GetGuardRate() const;
  bool GetReactionBlowParam(int reaction, int level, f32 &horizontal, f32 &vertical) const;
  f32 GetArtsDamageRate(const ARTS_DATA::LEVEL_DATA &level) const;
  f32 ApplyResistantAttr(f32 damage, int attribute) const;
  f32 GetArtsDamageRate(const ARTS_DATA &data, int level) const;
  u32 CreateElementalComboEffect(int combo);
  void CreateElementalEffect(int effect);
  void EnhanceTimerProc();
  void StopAI(f32 time);
  bool CheckRandFriendEnhanceRate(int enhance) const;
  void ResetBladeSupportConditionFlag();
  void LeverReduceProc();
  void UpdateInvincible();
  bool IsImmortal(bool, bool *);
  bool CheckForceExit(ACTION_ID action);
  void ResetActionCommand();
  void ActionCommandEndRun();
  void UpdateCulling();
  void ActionCommandIdle(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandAttack(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandArts(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndIdle();
  void ActionCommandPutOutWeapon(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndPutOutWeapon();
  void ActionCommandPutAwayWeapon(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndPutAwayWeapon();
  void ActionCommandKizunaMax(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndKizunaMax();
  void ActionCommandEndAttack();
  void ActionCommandEndArts();
  void ActionCommandBladeChange(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndBladeChange();
  void ActionCommandSpAttack(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndSpAttack();
  void ActionCommandSupport(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndSupport();
  void ActionCommandBladeGuard(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndBladeGuard();
  void ActionCommandRepelled(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndRepelled();
  void ActionCommandDown(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndDown();
  void ActionCommandKnockBack(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndKnockBack();
  void ActionCommandBreak(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndBreak();
  void ActionCommandDead(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndDead();
  void ActionCommandRescue(const ActionCommand *command, ActionCommand::COMMAND_TYPE type);
  void ActionCommandEndRescue();
  bool CheckAttackAction(ACTION_ID action, bool isIncludeBladeArts) const;
  f32 GetCriticalDamageRate(bool isUnknown);
  void ResetBattleEnd_Attack();
  u64 GetAnimSpecialProcData(ANIM_SPDATA_TYPE type) const;
  bool IsSuperArmor(int level) const;
  bool IsSlide(bool isIgnoreBladeChange) const;
  f32 GetLandHeight() const;
  bool IsEnableRecastSpAttack() const;
  int CheckFightCombo(gf::GF_OBJ_HANDLE *handle, const ARTS_DATA &data, int hit, int &fightCombo);
  int CheckFightCombo(gf::GF_OBJ_HANDLE *handle, int fightCombo, bool isForce, int &reaction);
  bool CheckValidPosition(CHECK_VALID_POS_DATA &data) const;
  bool GetBladeMovePos(mm::Vec3 &position, const CALC_BLADE_MOVE_POS_PARAM *param) const;
  bool IsEnableArtsHeight(bool isBuddy) const;
  void AddFriendKizuna(f32 kizuna);
  f32 GetKizunaMoveSpeedRate() const;
  void SetAiMoveTarget(const AI_MOVE_TARGET_PARAM &param);
  const gf::EnviromentSensor *GetEnviromentSensor() const;
  bool ProgressActionState(ACTION_ID actionId, int step, bool isCheck);
  bool CheckAttackTiming(int start, int end);
  void AttackTimingProc(const ARTS_SLOT_DATA &slot, const ARTS_DATA &data, int hit);
  void CreateReflectEffect(const BattleCharacter *attacker);
  bool IsOverlapVert(const BattleCharacter *target) const;
  void ActionBladeGuard();
  void ActionBreak();
  void SetWarpDirect(const mm::Vec3 &position);
  bool AI_KizunaMax(ACTION_ID actionId);
  bool AI_Support(ACTION_ID actionId);
  bool AI_ChainAttack(ACTION_ID actionId);
  bool AI_Exit(ACTION_ID actionId);
  bool AI_Order(ACTION_ID actionId);
  bool AI_PickupHealPot(ACTION_ID actionId);
  void HateFluctuate(HATE_FLUCTUATE_TYPE type, BattleCharacter *target, f32 value, int count);
  gf::GF_OBJ_HANDLE *GetNearHealPotPosition(f32 range, mm::Vec3 &position) const;
  f32 GetHitEnhanceRate(HIT_ENHANCE_PARAM &param) const;
  f32 GetHateEnhanceRate(const ARTS_DATA *data) const;
  f32 GetAvoidEnhanceRate(AVOID_ENHANCE_PARAM &param) const;
  void DecideDamage(NOTIFY_DAMAGE_DATA &data, NOTIFY_DAMAGE_RET &ret);
  void NotifyDamage(NOTIFY_DAMAGE_DATA &data, NOTIFY_DAMAGE_RET &ret, const mm::Vec3 *position);
  void WarpMirrorCopy();
  bool SetBlow(const mm::Vec3 &direction, f32 horizontalRate, f32 verticalRate, f32 time);
  f32 GetPosLandHeight(const mm::Vec3 &position, f32, f32) const;
  int CheckHitTarget(gf::GF_OBJ_HANDLE *target, const ARTS_DATA &arts, u32 attackId, gf::GF_OBJ_HANDLE **targets, const mm::Vec3 *, const mm::Vec3 *, bool);
  void ModifyMoveData_FloatWater();
  int IsActBladeArts(int arts, bool) const;
  bool CheckInvalidSpAttack();
  void ManagerUpdate_Attack();
  void ArtsGravityProc(const ARTS_DATA &arts, int level);
  void SuccessChain(int chain, bool isUnknown);
  void AddBladeArtsRecast(int, f32);
  void NotifyDead(const gf::MsgObjectNotifyDead &message);
  void CreateDeadEffect();
  void InitializeAttackData(bool isReset);
  void ResetAllEffect();
  bool SetAnimationNoComplement(ANIM_ID animId, int, int, bool);
  void StopSE(BTL_SE se, int number);
  void PlaySystemSE(BTL_SE se, int number, bool, bool);
  bool CheckRandSatisfyEnhanceCondition(int enhance, int, f32, void *);
  void RecoverNextBladeArtsRecast();
  bool IsInvalidDead(bool isIgnoreBattle) const;
  bool SetFallDead();
  void DeadProc();

  // Inferred role: sets the stop time to the longest of the current and the new one; original name unknown.
  void unknown001(f32 time) {
    f32 stop;
    if (time <= 0.0f) {
      stop = 0.0f;
    } else {
      stop = unknownccc > time ? unknownccc : time;
    }
    unknownccc = stop;
  }

  // Inferred role: handlers of one action id; original type name unknown.
  struct ACTION_FUNC_DATA {
    void (BattleCharacter::*unknown00)();                                                               // Inferred role: update; original member name unknown.
    void (BattleCharacter::*unknown10)(const ActionCommand *command, ActionCommand::COMMAND_TYPE type); // Inferred role: command; original member name unknown.
    void (BattleCharacter::*unknown20)();                                                               // Inferred role: end; original member name unknown.
  };

  static const ACTION_FUNC_DATA m_aActionFuncList[ACTION_ID_RESCUE];

  u8 _08[0x10 - 0x08];
  mm::Vec3 unknown10;            // Inferred role: position; original member name unknown.
  mm::Vec3 unknown20;            // Inferred role: warp position; original member name unknown.
  mm::Vec3 unknown30;            // Inferred role: previous position; original member name unknown.
  mm::Vec3 unknown40;            // Inferred role: position after the update; original member name unknown.
  mm::Vec3 unknown50;            // Inferred role: direction; original member name unknown.
  mm::Vec3 unknown60;            // Role and original member name unknown.
  mm::Vec3 unknown70;            // Role and original member name unknown.
  mutable mm::Vec3 unknown80;    // Inferred role: end of the navi move when it is set; original member name unknown.
  mm::Quat unknown90;            // Role and original member name unknown.
  mm::Quat unknowna0;            // Inferred role: warp posture; original member name unknown.
  mm::Vec3 unknownb0;            // Inferred role: move data; original member name unknown.
  mm::Vec3 unknownc0;            // Inferred role: move data of the previous update; original member name unknown.
  mm::Vec3 unknownd0;            // Role and original member name unknown.
  f32 unknowne0;                 // Role and original member name unknown.
  f32 unknowne4;                 // Role and original member name unknown.
  f32 unknowne8;                 // Inferred role: fly height limit, FLT_MAX for none; original member name unknown.
  f32 unknownec;                 // Inferred role: fly height above the ground; original member name unknown.
  f32 unknownf0;                 // Role and original member name unknown.
  mutable f32 unknownf4;         // Inferred role: land height, FLT_MAX until computed; original member name unknown.
  f32 unknownf8;                 // Inferred role: height limit of the move, FLT_MAX for none; original member name unknown.
  f32 unknownfc;                 // Inferred role: height after the move; original member name unknown.
  f32 unknown100;                // Inferred role: horizontal length of the move; original member name unknown.
  f32 unknown104;                // Inferred role: collision adsorption; original member name unknown.
  f32 unknown108;                // Inferred role: fall damage rate; original member name unknown.
  f32 unknown10c;                // Inferred role: height the fall started from; original member name unknown.
  f32 unknown110;                // Role and original member name unknown.
  f32 unknown114;                // Role and original member name unknown.
  gf::GF_OBJ_HANDLE *unknown118; // Inferred role: object handle; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown120; // Inferred role: target handle; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown128; // Inferred role: second target handle; original member name unknown.
  u32 unknown130[EFFECT_ID_NUM]; // Inferred role: effects; original member name unknown.
  u8 _164[0x168 - 0x164];
  mutable const CharacterParameter *unknown168; // Inferred role: parameter; original member name unknown.
  navi::NvmshAcObj *unknown170;                 // Inferred role: navi object; original member name unknown.
  u8 _178[0x180 - 0x178];
  ElementalComboManager unknown180;       // Inferred role: elemental combo manager; original member name unknown.
  mm::mtl::FixStr<16> unknownc30;         // Inferred role: default effect node name; original member name unknown.
  mm::mtl::FixStr<16> unknownc44;         // Role and original member name unknown.
  mm::mtl::FixStr<4> unknownc58;          // Inferred role: voice code; original member name unknown.
  mm::mtl::FixStr<24> unknownc60;         // Role and original member name unknown.
  mutable mm::mtl::FixStr<20> unknownc7c; // Inferred role: animation command name; original member name unknown.
  mutable mm::mtl::FixStr<24> unknownc94; // Inferred role: animation state name; original member name unknown.
  int unknowncb0;                         // Inferred role: first animation parameter (SetAnimation); original member name unknown.
  int unknowncb4;                         // Inferred role: second animation parameter (SetAnimation); original member name unknown.
  f32 m_animationSpeed;
  f32 unknowncbc; // Role and original member name unknown.
  f32 unknowncc0; // Inferred role: delta time; original member name unknown.
  f32 m_systemDt;
  int unknowncc8;                              // Inferred role: bdat id; original member name unknown.
  f32 unknownccc;                              // Inferred role: stop time; original member name unknown.
  f32 unknowncd0;                              // Inferred role: blade timer; original member name unknown.
  f32 unknowncd4;                              // Inferred role: target lock arrow timer; original member name unknown.
  f32 unknowncd8;                              // Inferred role: time the position is still kept inside the battle lock; original member name unknown.
  f32 unknowncdc;                              // Role and original member name unknown.
  f32 unknownce0;                              // Role and original member name unknown.
  ANIMATION_MOVE_DISTANCE_DATA unknownce4[20]; // Inferred role: animation move distances; original member name unknown.
  f32 unknownd84;                              // Inferred role: turn start speed; original member name unknown.
  f32 unknownd88;                              // Inferred role: turn speed limit; original member name unknown.
  f32 unknownd8c;                              // Inferred role: angle of the short turn animation; original member name unknown.
  f32 unknownd90;                              // Inferred role: angle of the long turn animation; original member name unknown.
  f32 unknownd94;                              // Inferred role: angle subtracted from the turn of the animation move; original member name unknown.
  f32 unknownd98;                              // Inferred role: blow time; original member name unknown.
  f32 unknownd9c;                              // Inferred role: turn animation direction X; original member name unknown.
  f32 unknownda0;                              // Inferred role: turn animation direction Z; original member name unknown.
  f32 unknownda4;                              // Inferred role: reserved turn direction X; original member name unknown.
  f32 unknownda8;                              // Inferred role: reserved turn direction Z; original member name unknown.
  f32 unknowndac;                              // Inferred role: turn animation angle; original member name unknown.
  f32 unknowndb0;                              // Inferred role: rate of the turn animation rotation; original member name unknown.
  s8 unknowndb4;                               // Inferred role: turn animation state, -1 when none; original member name unknown.
  u8 unknowndb5;                               // Inferred role: turn direction reserved; original member name unknown.
  bool unknowndb6;                             // Inferred role: turns to the left; original member name unknown.
  bool unknowndb7;                             // Inferred role: the short turn animation plays; original member name unknown.
  f32 unknowndb8;                              // Inferred role: IK weight; original member name unknown.
  f32 unknowndbc;                              // Inferred role: IK height; original member name unknown.
  u32 unknowndc0_0 : 7;                        // Inferred role: IK id; original member name unknown.
  u32 unknowndc0_7 : 4;                        // Inferred role: IK start number; original member name unknown.
  u32 unknowndc1_3 : 8;                        // Inferred role: IK start frame; original member name unknown.
  u32 unknowndc2_3 : 4;                        // Inferred role: IK end number; original member name unknown.
  u32 unknowndc2_7 : 8;                        // Inferred role: IK end frame; original member name unknown.
  u32 unknowndc3_7 : 1;                        // Inferred role: IK flag; original member name unknown.
  // Inferred role: the special proc of the current animation; original name unknown. A struct: AnimationSpecialProc copies its four bytes with one word load.
  struct unknown021 {
    u8 unknown00;       // Inferred role: animation id; original member name unknown.
    u8 unknown01;       // Inferred role: first animation parameter; original member name unknown.
    u8 unknown02;       // Inferred role: second animation parameter; original member name unknown.
    u8 unknown03_0 : 3; // Inferred role: type; original member name unknown.
    u8 unknown03_3 : 5; // Inferred role: step; original member name unknown.

    unknown021() : unknown03_0(0), unknown03_3(0) {}
    // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a
    // sibling build gives a symbol. Role: tests that the proc belongs to another animation; user AnimationSpecialProc (0x710002b3ec). Without it the byte
    // is compared as `cmp w9, w8, uxtb` (300/301): the plain compare in both operand orders, an int local, a cast to int, a free function on two values.
    bool isOtherAnimation(u8 animId) const { return unknown00 != animId; }
  } unknowndc4;
  unknown021 unknown023() const { return unknowndc4; } // Inferred role: a copy of the special proc; original name unknown.
  u32 unknowndc8;                                      // Inferred role: animation special proc start; original member name unknown.
  u32 unknowndcc;                                      // Inferred role: animation special proc end; original member name unknown.
  unknown009 unknowndd0;                               // Inferred role: delay voice; original member name unknown.
  ALPHA_PROC_DATA unknowndd8[17];                      // Inferred role: alpha procs; original member name unknown.
  f32 unknownf2c[7];                                   // Inferred role: alpha rates; original member name unknown.
  f32 unknownf48;                                      // Role and original member name unknown.
  SLOW_PROC_DATA unknownf4c[1];                        // Inferred role: slows; original member name unknown.
  f32 unknownf58;                                      // Inferred role: slow rate; original member name unknown.
  u32 unknownf5c;                                      // Inferred role: custom voice flags; original member name unknown.
  u32 unknownf60;                                      // Inferred role: custom voice end flags; original member name unknown.
  CUSTOM_VOICE_DATA unknownf64[3];                     // Inferred role: custom voices; original member name unknown.
  s16 unknownf6a;                                      // Inferred role: parameter id; original member name unknown.
  s16 unknownf6c;                                      // Inferred role: saved collision priority; original member name unknown.
  s16 unknownf6e;                                      // Inferred role: saved object collision priority; original member name unknown.
  u16 unknownf70;                                      // Inferred role: bone of the blow rotation; original member name unknown.
  u16 unknownf72;                                      // Inferred role: effect scale rate; original member name unknown.
  u16 unknownf74;                                      // Inferred role: landing sound cooldown; original member name unknown.
  u16 m_driverType : 3;
  u16 unknownf76_3 : 3;         // Inferred role: turn animation type; original member name unknown.
  u16 unknownf76_6 : 3;         // Inferred role: weapon mount type; original member name unknown.
  u16 unknownf77_1 : 3;         // Inferred role: blade timer mode; original member name unknown.
  u16 unknownf77_4 : 4;         // Inferred role: SE attribute; original member name unknown.
  u16 unknownf78_0 : 10;        // Inferred role: SE type; original member name unknown.
  u16 unknownf79_2 : 6;         // Inferred role: shown rim bloom id; original member name unknown.
  u16 unknownf7a;               // Inferred role: rim bloom flags; original member name unknown.
  u8 unknownf7c;                // Inferred role: bound action id; original member name unknown.
  s8 unknownf7d;                // Inferred role: id; original member name unknown.
  s8 unknownf7e;                // Inferred role: AI id; original member name unknown.
  s8 unknownf7f;                // Inferred role: weapon type; original member name unknown.
  u8 unknownf80;                // Inferred role: loop count of the animation; original member name unknown.
  u8 unknownf81_0 : 4;          // Inferred role: rebound limit; original member name unknown.
  u8 unknownf81_4 : 4;          // Inferred role: rebound count; original member name unknown.
  u8 unknownf82;                // Role and original member name unknown.
  u8 unknownf83;                // Inferred role: camera fade disable for battle; original member name unknown.
  u8 unknownf84;                // Inferred role: fight combo flags of the driver; original member name unknown.
  u8 unknownf85;                // Inferred role: flags, bit 0 set by an arts which is done last; original member name unknown.
  u8 unknownf86;                // Role and original member name unknown.
  u8 unknownf87;                // Inferred role: frames spent falling fast; original member name unknown.
  u8 unknownf88;                // Inferred role: frames spent turning sharply; original member name unknown.
  u8 unknownf89;                // Role and original member name unknown.
  u8 unknownf8a;                // Inferred role: frames spent moving fast; original member name unknown.
  u64 unknownf8b_0 : 3;         // Inferred role: voice type; original member name unknown.
  u64 unknownf8b_3 : 5;         // Inferred role: last kizuna stage; original member name unknown.
  mutable u64 unknownf8c_0 : 1; // Inferred role: cached control character result; original member name unknown.
  mutable u64 unknownf8c_1 : 1; // Inferred role: control character result is cached; original member name unknown.
  mutable u64 unknownf8c_2 : 1; // Inferred role: cached control character group result; original member name unknown.
  mutable u64 unknownf8c_3 : 1; // Inferred role: control character group result is cached; original member name unknown.
  mutable u64 unknownf8c_4 : 1; // Inferred role: the end of the navi move is set; original member name unknown.
  mutable u64 unknownf8c_5 : 1; // Role and original member name unknown.
  u64 unknownf8c_6 : 1;         // Role and original member name unknown.
  u64 m_player : 1;
  u64 m_battle : 1;
  u64 unknownf8d_1 : 1;  // Role and original member name unknown.
  u64 unknownf8d_2 : 1;  // Role and original member name unknown.
  u64 unknownf8d_3 : 1;  // Role and original member name unknown.
  u64 unknownf8d_4 : 1;  // Inferred role: keep the position inside the battle lock; original member name unknown.
  u64 unknownf8d_5 : 1;  // Inferred role: warp pending; original member name unknown.
  u64 unknownf8d_6 : 1;  // Role and original member name unknown.
  u64 unknownf8d_7 : 1;  // Role and original member name unknown.
  u64 unknownf8e_0 : 1;  // Role and original member name unknown.
  u64 unknownf8e_1 : 1;  // Role and original member name unknown.
  u64 unknownf8e_2 : 1;  // Role and original member name unknown.
  u64 unknownf8e_3 : 1;  // Inferred role: the animation moves upwards; original member name unknown.
  u64 unknownf8e_4 : 1;  // Inferred role: event flag; original member name unknown.
  u64 unknownf8e_5 : 1;  // Role and original member name unknown.
  u64 unknownf8e_6 : 1;  // Role and original member name unknown.
  u64 unknownf8e_7 : 1;  // Role and original member name unknown.
  u64 unknownf8f_0 : 1;  // Inferred role: remove the dead character without the dead action; original member name unknown.
  u64 unknownf8f_1 : 1;  // Role and original member name unknown.
  u64 unknownf8f_2 : 1;  // Inferred role: send the dead message when the object is destroyed; original member name unknown.
  u64 unknownf8f_3 : 1;  // Role and original member name unknown.
  u64 unknownf8f_4 : 1;  // Role and original member name unknown.
  bool unknownf8f_5 : 1; // Inferred role: turn requested; original member name unknown.
  u64 unknownf8f_6 : 1;  // Inferred role: immediate turn; original member name unknown.
  u64 unknownf8f_7 : 1;  // Inferred role: fly flag; original member name unknown.
  u64 unknownf90_0 : 1;  // Role and original member name unknown.
  u64 unknownf90_1 : 1;  // Role and original member name unknown.
  u64 unknownf90_2 : 1;  // Inferred role: the move data was modified; original member name unknown.
  u64 unknownf90_3 : 1;  // Inferred role: bound flag; original member name unknown.
  u64 unknownf90_4 : 1;  // Inferred role: enable character collision; original member name unknown.
  u64 unknownf90_5 : 1;  // Inferred role: character collision needs write back; original member name unknown.
  u64 unknownf90_6 : 1;  // Role and original member name unknown.
  u64 unknownf90_7 : 1;  // Role and original member name unknown.
  u64 unknownf91_0 : 1;  // Role and original member name unknown.
  u64 unknownf91_1 : 1;  // Inferred role: the current action animation loops; original member name unknown.
  u64 unknownf91_2 : 1;  // Role and original member name unknown.
  u64 unknownf91_3 : 1;  // Role and original member name unknown.
  u64 unknownf91_4 : 1;  // Role and original member name unknown.
  u64 unknownf91_5 : 1;  // Role and original member name unknown.
  u64 unknownf91_6 : 1;  // Role and original member name unknown.
  u64 unknownf91_7 : 1;  // Role and original member name unknown.
  u64 unknownf92_0 : 1;  // Role and original member name unknown.
  u64 unknownf92_1 : 1;  // Role and original member name unknown.
  u64 unknownf92_2 : 1;  // Role and original member name unknown.
  u64 unknownf92_3 : 1;  // Inferred role: the weapon was mounted in this update; original member name unknown.
  u64 unknownf92_4 : 1;  // Role and original member name unknown.
  u64 unknownf92_5 : 1;  // Inferred role: shows the kizuna line; original member name unknown.
  u64 unknownf92_6 : 1;  // Inferred role: the kizuna is at its maximum stage; original member name unknown.
  bool unknownf92_7 : 1; // Role and original member name unknown.
  u64 unknownf93_0 : 1;  // Role and original member name unknown.
  u64 unknownf93_1 : 1;  // Role and original member name unknown.
  u64 unknownf93_2 : 1;  // Inferred role: fall death of an enemy; original member name unknown.
  u64 unknownf93_3 : 1;  // Inferred role: the hit took the whole HP; original member name unknown.
  u64 unknownf93_4 : 1;  // Role and original member name unknown.
  u64 unknownf93_5 : 1;  // Inferred role: the object is being destroyed; original member name unknown.
  u64 unknownf93_6 : 1;  // Inferred role: stop flag; original member name unknown.
  u64 unknownf93_7 : 1;  // Role and original member name unknown.
  u64 unknownf94_0 : 1;  // Inferred role: the target differs from the one of the field; original member name unknown.
  u64 unknownf94_1 : 1;  // Role and original member name unknown.
  u64 unknownf94_2 : 1;  // Role and original member name unknown.
  u64 unknownf94_3 : 1;  // Role and original member name unknown.
  u64 unknownf94_4 : 1;  // Role and original member name unknown.
  u64 unknownf94_5 : 1;  // Inferred role: the awakening voice was said; original member name unknown.
  u64 unknownf94_6 : 1;  // Role and original member name unknown.
  u64 unknownf94_7 : 1;  // Role and original member name unknown.
  u64 unknownf95_0 : 1;  // Inferred role: blade line shown; original member name unknown.
  u64 unknownf95_1 : 1;  // Inferred role: battle face shown; original member name unknown.
  u64 unknownf95_2 : 1;  // Inferred role: one shot rim bloom played; original member name unknown.
  u64 unknownf95_3 : 1;  // Inferred role: cached invincible state; original member name unknown.
  u64 unknownf95_4 : 1;  // Inferred role: invincible state is cached; original member name unknown.
  u64 unknownf95_5 : 1;  // Inferred role: dynamics flag applied; original member name unknown.
  u64 unknownf95_6 : 1;  // Inferred role: dynamics flag requested this frame; original member name unknown.
  u64 : 16;
  u64 : 1;
  u64 : 24;
  u8 _f9b[0xfa0 - 0xf9b];
  mm::Vec3 unknownfa0;          // Role and original member name unknown.
  ActionCommand unknownfb0[10]; // Inferred role: action commands; original member name unknown.
  int unknown1078;              // Inferred role: command count; original member name unknown.
  u8 unknown107c;               // Inferred role: action id; original member name unknown.
  u8 unknown107d;               // Inferred role: previous action id; original member name unknown.
  s16 unknown107e;              // Inferred role: action phase; original member name unknown.
  int unknown1080;              // Inferred role: action phase time; original member name unknown.
  int unknown1084;              // Inferred role: phase of the down action run by the dead action; original member name unknown.
  int unknown1088;              // Inferred role: slow motion id or update counter of the action; original member name unknown.
  int unknown108c;              // Inferred role: rescue target; original member name unknown.
  // Both uses: ActionSupport stores a float, ActionBladeArts an integer; the action data clears the block with a memset.
  union {
    f32 unknown1090;     // Inferred role: frame of the support animation where the support applies; original member name unknown.
    int unknown1090_s32; // Inferred role: elemental combo of the blade arts; original member name unknown.
  };
  union {
    u32 unknown1094;     // Inferred role: elemental combo direction UI; original member name unknown.
    f32 unknown1094_f32; // Inferred role: time of the slow of the launched state; original member name unknown.
  };
  f32 unknown1098; // Inferred role: time in the down action of the dead action; original member name unknown.
  f32 unknown109c; // Inferred role: time passed to SetAction; original member name unknown.
  int unknown10a0; // Inferred role: send power state; original member name unknown.
  f32 unknown10a4; // Inferred role: send power time; original member name unknown.
  f32 unknown10a8; // Inferred role: send power value; original member name unknown.
  s16 unknown10ac; // Inferred role: full burst counter; original member name unknown.
  u8 unknown10ae;  // Inferred role: full burst count; original member name unknown.
  u8 _10af[0x10b0 - 0x10af];
  f32 unknown10b0;        // Inferred role: full burst time; original member name unknown.
  f32 unknown10b4;        // Role and original member name unknown.
  f32 unknown10b8;        // Inferred role: angle of the blow rotation; original member name unknown.
  f32 unknown10bc;        // Inferred role: time of the blow rotation; original member name unknown.
  u32 unknown10c0;        // Inferred role: button challenge id; original member name unknown.
  u32 unknown10c4_0 : 11; // Inferred role: change action stop SE; original member name unknown.
  u32 unknown10c5_3 : 5;  // Inferred role: number of the change action stop SE; original member name unknown.
  u32 unknown10c6_0 : 5;  // Inferred role: reaction id; original member name unknown.
  u32 unknown10c6_5 : 3;  // Inferred role: reaction state; original member name unknown.
  s8 unknown10c7;         // Inferred role: arts chain count of the last arts success; original member name unknown.
  s8 unknown10c8;         // Inferred role: arts target; original member name unknown.
  u8 unknown10c9_0 : 1;   // Role and original member name unknown.
  u8 unknown10c9_1 : 1;   // Role and original member name unknown.
  u8 unknown10c9_2 : 1;   // Role and original member name unknown.
  u8 unknown10c9_3 : 1;   // Inferred role: launch rotate; original member name unknown.
  u8 unknown10c9_4 : 1;   // Role and original member name unknown.
  u8 unknown10c9_5 : 1;   // Role and original member name unknown.
  u8 unknown10c9_6 : 1;   // Inferred role: a successful fade of an arts of level 13 or 15; original member name unknown.
  u8 unknown10c9_7 : 1;   // Inferred role: the chain of an arts succeeded; original member name unknown.
  u8 _10ca[0x10cc - 0x10ca];
  u32 unknown10cc;        // Inferred role: attack id; original member name unknown.
  f32 unknown10d0;        // Role and original member name unknown.
  f32 unknown10d4;        // Role and original member name unknown.
  u8 unknown10d8;         // Inferred role: slot of the delayed attack; original member name unknown.
  u8 unknown10d9;         // Inferred role: hit number of the delayed attack; original member name unknown.
  u8 unknown10da;         // Inferred role: the delayed attack is a talent art; original member name unknown.
  u8 unknown10db;         // Role and original member name unknown.
  f32 unknown10dc;        // Inferred role: blade guard effect rotation; original member name unknown.
  f32 unknown10e0;        // Inferred role: no damage time; original member name unknown.
  f32 unknown10e4;        // Inferred role: super armor time; original member name unknown.
  f32 unknown10e8;        // Inferred role: perfect avoid time; original member name unknown.
  f32 unknown10ec;        // Role and original member name unknown.
  f32 unknown10f0;        // Role and original member name unknown.
  u16 unknown10f4;        // Inferred role: displayed elemental effect flags; original member name unknown.
  u16 unknown10f6;        // Role and original member name unknown.
  u16 unknown10f8;        // Role and original member name unknown.
  s8 unknown10fa;         // Role and original member name unknown.
  u8 unknown10fb;         // Role and original member name unknown.
  s16 unknown10fc;        // Role and original member name unknown.
  s16 unknown10fe;        // Inferred role: back attacker; original member name unknown.
  u8 unknown1100;         // Role and original member name unknown.
  u8 unknown1101;         // Inferred role: attack position; original member name unknown.
  u8 unknown1102;         // Role and original member name unknown.
  u8 unknown1103;         // Role and original member name unknown.
  s8 unknown1104;         // Role and original member name unknown.
  u32 unknown1105_0 : 4;  // Role and original member name unknown.
  u32 unknown1105_4 : 4;  // Role and original member name unknown.
  u32 unknown1106_0 : 1;  // Role and original member name unknown.
  u32 unknown1106_1 : 1;  // Inferred role: the damage of the first timing is decided; original member name unknown.
  u32 unknown1106_2 : 1;  // Inferred role: the last hit of the attack passed; original member name unknown.
  u32 unknown1106_3 : 1;  // Role and original member name unknown.
  u32 unknown1106_4 : 1;  // Role and original member name unknown.
  u32 unknown1106_5 : 1;  // Role and original member name unknown.
  u32 unknown1106_6 : 1;  // Role and original member name unknown.
  u32 unknown1106_7 : 1;  // Role and original member name unknown.
  u32 unknown1107_0 : 1;  // Role and original member name unknown.
  u32 unknown1105_17 : 1; // Role and original member name unknown.
  u32 unknown1107_2 : 1;  // Role and original member name unknown.
  u32 unknown1107_3 : 1;  // Role and original member name unknown.
  u32 unknown1107_4 : 1;  // Role and original member name unknown.
  u32 : 3;
  f32 unknown1108[7];                           // Inferred role: enhance timers; original member name unknown.
  CharacterParameter::ENHANCE_DATA unknown1124; // Inferred role: last satisfied enhance; original member name unknown.
  u8 unknown112c;                               // Role and original member name unknown.
  u8 _112d[0x1130 - 0x112d];
  gf::GF_OBJ_HANDLE *unknown1130; // Inferred role: AI target handle; original member name unknown.
  u8 _1138[0x1140 - 0x1138];
  mm::Vec3 unknown1140;       // Inferred role: AI target position; original member name unknown.
  mm::Vec3 unknown1150;       // Inferred role: second AI position; original member name unknown.
  AI_ACTION_DATA unknown1160; // Inferred role: AI action; original member name unknown.
  int unknown1168;            // Role and original member name unknown.
  int unknown116c;            // Role and original member name unknown.
  f32 unknown1170;            // Inferred role: AI attack distance; original member name unknown.
  f32 unknown1174;            // Inferred role: AI scout time; original member name unknown.
  int unknown1178;            // Inferred role: AI state; original member name unknown.
  f32 unknown117c;            // Inferred role: frames since the AI action started; original member name unknown.
  u32 unknown1180;            // Inferred role: AI flags; original member name unknown.
  u8 _1184[0x1190 - 0x1184];
  f32 unknown1190;         // Inferred role: AI timer; original member name unknown.
  f32 unknown1194;         // Inferred role: AI timer; original member name unknown.
  f32 unknown1198;         // Inferred role: AI timer; original member name unknown.
  mutable f32 unknown119c; // Inferred role: AI timer, side chosen by GetBladeMovePos; original member name unknown.
  f32 unknown11a0;         // Inferred role: AI timer; original member name unknown.
  f32 unknown11a4;         // Role and original member name unknown.
  f32 unknown11a8[9];      // Role and original member name unknown.
  f32 unknown11cc;         // Inferred role: stop AI time; original member name unknown.
  f32 unknown11d0;         // Inferred role: AI timer; original member name unknown.
  f32 unknown11d4;         // Inferred role: time without a weapon command; original member name unknown.
  int unknown11d8;         // Inferred role: stamp; original member name unknown.
  u16 unknown11dc;         // Role and original member name unknown.
  u8 unknown11de;          // Inferred role: AI warp retry count; original member name unknown.
  u8 unknown11df_0 : 5;    // Inferred role: angle steps of the blade position; original member name unknown.
  u8 unknown11df_5 : 3;    // Inferred role: side of the blade position; original member name unknown.
  u8 unknown11e0[2];       // Inferred role: blade support condition flags; original member name unknown.
  u16 unknown11e2_0 : 4;   // Role and original member name unknown.
  u16 unknown11e2_4 : 4;   // Inferred role: blade set chosen for a chain attack, 3 for none; original member name unknown.
  u16 unknown11e3_0 : 1;   // Role and original member name unknown.
  u16 unknown11e3_1 : 1;   // Role and original member name unknown.
  u16 unknown11e3_2 : 1;   // Inferred role: use navi flag; original member name unknown.
  u16 unknown11e3_3 : 1;   // Inferred role: battle opening flag; original member name unknown.
  u16 unknown11e3_4 : 1;   // Role and original member name unknown.
  u16 unknown11e3_5 : 1;   // Role and original member name unknown.
  u16 unknown11e3_6 : 1;   // Role and original member name unknown.
  u16 unknown11e3_7 : 1;   // Role and original member name unknown.
  u8 _11e4[0x11f0 - 0x11e4];

  // Inferred role: clears the fall velocity and resets its rates; original name unknown.
  void unknown050() {
    unknownd0 = mm::Vec3::zero;
    unknowne0 = 1.0f;
    unknowne4 = 1.0f;
  }

private:
  // Inferred role: sets the direction which the turn goes to; original name unknown.
  void unknown019(const mm::Vec3 &direction, bool isImmediate) {
    unknownd84 = 3.0f * mm::DEG_TO_RAD;
    unknownd88 = 18.0f * mm::DEG_TO_RAD;
    unknown60 = direction;
    unknownf8f_5 = true;
    unknownf8f_6 = isImmediate;
  }
  // Inferred role: sets which parts of the animation movement Update applies, across the ground and in height; original name unknown.
  void unknown066(bool isMove, bool isMoveVertical) {
    unknownf91_3 = isMove;
    unknownf91_4 = isMoveVertical;
  }
  bool unknown067(const ARTS_DATA &arts, int step);
  bool unknown034(fw::Message &message);
  bool isAt(const mm::Vec3 &position) const;
  f32 unknown011(const CharacterParameter *parameter, int enhance, f32 rate) const;
  void unknown016();
  void unknown017();
  int unknown018() const;
  bool findKizunaLineParameter(const CharacterParameter *&parameter) const;
  bool startChosenBladeChange(gf::GF_OBJ_HANDLE *blade, bool isRunning);
};

static_assert(sizeof(BattleCharacter::DIRECT_DAMAGE_DATA) == 0x18, "");
static_assert(offsetof(BattleCharacter, unknown10) == 0x10, "");
static_assert(offsetof(BattleCharacter, unknown20) == 0x20, "");
static_assert(offsetof(BattleCharacter, unknown30) == 0x30, "");
static_assert(offsetof(BattleCharacter, unknown50) == 0x50, "");
static_assert(offsetof(BattleCharacter, unknown60) == 0x60, "");
static_assert(offsetof(BattleCharacter, unknown70) == 0x70, "");
static_assert(offsetof(BattleCharacter, unknowna0) == 0xa0, "");
static_assert(offsetof(BattleCharacter, unknownb0) == 0xb0, "");
static_assert(offsetof(BattleCharacter, unknownd0) == 0xd0, "");
static_assert(offsetof(BattleCharacter, unknowne0) == 0xe0, "");
static_assert(offsetof(BattleCharacter, unknowne4) == 0xe4, "");
static_assert(offsetof(BattleCharacter, unknownf0) == 0xf0, "");
static_assert(offsetof(BattleCharacter, unknownf4) == 0xf4, "");
static_assert(offsetof(BattleCharacter, unknown110) == 0x110, "");
static_assert(offsetof(BattleCharacter, unknown114) == 0x114, "");
static_assert(offsetof(BattleCharacter, unknown118) == 0x118, "");
static_assert(offsetof(BattleCharacter, unknown120) == 0x120, "");
static_assert(offsetof(BattleCharacter, unknown128) == 0x128, "");
static_assert(offsetof(BattleCharacter, unknown130) == 0x130, "");
static_assert(offsetof(BattleCharacter, unknown168) == 0x168, "");
static_assert(offsetof(BattleCharacter, unknown170) == 0x170, "");
static_assert(offsetof(BattleCharacter, unknown180) == 0x180, "");
static_assert(offsetof(BattleCharacter, unknownc30) == 0xc30, "");
static_assert(offsetof(BattleCharacter, unknownc58) == 0xc58, "");
static_assert(offsetof(BattleCharacter, m_animationSpeed) == 0xcb8, "");
static_assert(offsetof(BattleCharacter, m_systemDt) == 0xcc4, "");
static_assert(offsetof(BattleCharacter, unknowncc8) == 0xcc8, "");
static_assert(offsetof(BattleCharacter, unknownccc) == 0xccc, "");
static_assert(offsetof(BattleCharacter, unknowncd4) == 0xcd4, "");
static_assert(offsetof(BattleCharacter, unknowncdc) == 0xcdc, "");
static_assert(offsetof(BattleCharacter, unknowncb0) == 0xcb0, "");
static_assert(offsetof(BattleCharacter, unknowncb4) == 0xcb4, "");
static_assert(offsetof(BattleCharacter, unknownce0) == 0xce0, "");
static_assert(offsetof(BattleCharacter, unknownce4) == 0xce4, "");
static_assert(sizeof(BattleCharacter::ANIMATION_MOVE_DISTANCE_DATA) == 0x8, "");
static_assert(offsetof(BattleCharacter, unknownd90) == 0xd90, "");
static_assert(offsetof(BattleCharacter, unknownd94) == 0xd94, "");
static_assert(offsetof(BattleCharacter, unknownd98) == 0xd98, "");
static_assert(offsetof(BattleCharacter, unknowndb0) == 0xdb0, "");
static_assert(offsetof(BattleCharacter, unknowndb4) == 0xdb4, "");
static_assert(offsetof(BattleCharacter, unknowndb5) == 0xdb5, "");
static_assert(offsetof(BattleCharacter, unknowndb6) == 0xdb6, "");
static_assert(offsetof(BattleCharacter, unknowndb7) == 0xdb7, "");
static_assert(offsetof(BattleCharacter, unknowndb8) == 0xdb8, "");
static_assert(offsetof(BattleCharacter, unknowndc8) == 0xdc8, "");
static_assert(offsetof(BattleCharacter, unknowndd0) == 0xdd0, "");
static_assert(sizeof(BattleCharacter::unknown009) == 0x8, "");
static_assert(offsetof(BattleCharacter, unknowndd8) == 0xdd8, "");
static_assert(offsetof(BattleCharacter, unknownf2c) == 0xf2c, "");
static_assert(offsetof(BattleCharacter, unknowncc0) == 0xcc0, "");
static_assert(offsetof(BattleCharacter, unknownf4c) == 0xf4c, "");
static_assert(offsetof(BattleCharacter, unknownf58) == 0xf58, "");
static_assert(offsetof(BattleCharacter, unknownf5c) == 0xf5c, "");
static_assert(offsetof(BattleCharacter, unknownf64) == 0xf64, "");
static_assert(offsetof(BattleCharacter, unknownf6a) == 0xf6a, "");
static_assert(offsetof(BattleCharacter, unknownf6c) == 0xf6c, "");
static_assert(offsetof(BattleCharacter, unknownf6e) == 0xf6e, "");
static_assert(offsetof(BattleCharacter, unknownf72) == 0xf72, "");
static_assert(offsetof(BattleCharacter, unknownf7a) == 0xf7a, "");
static_assert(offsetof(BattleCharacter, unknownf7c) == 0xf7c, "");
static_assert(offsetof(BattleCharacter, unknownf7d) == 0xf7d, "");
static_assert(offsetof(BattleCharacter, unknownf7e) == 0xf7e, "");
static_assert(offsetof(BattleCharacter, unknownf7f) == 0xf7f, "");
static_assert(offsetof(BattleCharacter, unknownf82) == 0xf82, "");
static_assert(offsetof(BattleCharacter, unknownf83) == 0xf83, "");
static_assert(offsetof(BattleCharacter, unknownf86) == 0xf86, "");
static_assert(offsetof(BattleCharacter, unknownfb0) == 0xfb0, "");
static_assert(offsetof(BattleCharacter, unknown1078) == 0x1078, "");
static_assert(offsetof(BattleCharacter, unknown107c) == 0x107c, "");
static_assert(offsetof(BattleCharacter, unknown107e) == 0x107e, "");
static_assert(offsetof(BattleCharacter, unknown1080) == 0x1080, "");
static_assert(offsetof(BattleCharacter, unknown108c) == 0x108c, "");
static_assert(offsetof(BattleCharacter, unknown109c) == 0x109c, "");
static_assert(offsetof(BattleCharacter, unknown10a0) == 0x10a0, "");
static_assert(offsetof(BattleCharacter, unknown10a4) == 0x10a4, "");
static_assert(offsetof(BattleCharacter, unknown10b8) == 0x10b8, "");
static_assert(offsetof(BattleCharacter, unknown10c0) == 0x10c0, "");
static_assert(offsetof(BattleCharacter, unknown10c8) == 0x10c8, "");
static_assert(offsetof(BattleCharacter, unknown10cc) == 0x10cc, "");
static_assert(offsetof(BattleCharacter, unknown10d0) == 0x10d0, "");
static_assert(offsetof(BattleCharacter, unknown10d4) == 0x10d4, "");
static_assert(offsetof(BattleCharacter, unknown10db) == 0x10db, "");
static_assert(offsetof(BattleCharacter, unknown10dc) == 0x10dc, "");
static_assert(offsetof(BattleCharacter, unknown10f4) == 0x10f4, "");
static_assert(offsetof(BattleCharacter, unknown10e0) == 0x10e0, "");
static_assert(offsetof(BattleCharacter, unknown10ec) == 0x10ec, "");
static_assert(offsetof(BattleCharacter, unknown10f0) == 0x10f0, "");
static_assert(offsetof(BattleCharacter, unknown10f6) == 0x10f6, "");
static_assert(offsetof(BattleCharacter, unknown10f8) == 0x10f8, "");
static_assert(offsetof(BattleCharacter, unknown10fa) == 0x10fa, "");
static_assert(offsetof(BattleCharacter, unknown10fb) == 0x10fb, "");
static_assert(offsetof(BattleCharacter, unknown10fc) == 0x10fc, "");
static_assert(offsetof(BattleCharacter, unknown10fe) == 0x10fe, "");
static_assert(offsetof(BattleCharacter, unknown1100) == 0x1100, "");
static_assert(offsetof(BattleCharacter, unknown1104) == 0x1104, "");
static_assert(offsetof(BattleCharacter, unknown1101) == 0x1101, "");
static_assert(offsetof(BattleCharacter, unknown1102) == 0x1102, "");
static_assert(offsetof(BattleCharacter, unknown1103) == 0x1103, "");
static_assert(offsetof(BattleCharacter, unknown1108) == 0x1108, "");
static_assert(offsetof(BattleCharacter, unknown1124) == 0x1124, "");
static_assert(offsetof(BattleCharacter, unknown112c) == 0x112c, "");
static_assert(offsetof(BattleCharacter, unknown1130) == 0x1130, "");
static_assert(offsetof(BattleCharacter, unknown1140) == 0x1140, "");
static_assert(offsetof(BattleCharacter, unknown1160) == 0x1160, "");
static_assert(offsetof(BattleCharacter, unknown1170) == 0x1170, "");
static_assert(sizeof(BattleCharacter::AI_MOVE_TARGET_PARAM) == 0x50, "");
static_assert(offsetof(BattleCharacter, unknown1174) == 0x1174, "");
static_assert(offsetof(BattleCharacter, unknown1178) == 0x1178, "");
static_assert(offsetof(BattleCharacter, unknown1180) == 0x1180, "");
static_assert(offsetof(BattleCharacter, unknown11cc) == 0x11cc, "");
static_assert(offsetof(BattleCharacter, unknown11d8) == 0x11d8, "");
static_assert(offsetof(BattleCharacter, unknown11de) == 0x11de, "");
static_assert(offsetof(BattleCharacter, unknown11e0) == 0x11e0, "");
static_assert(sizeof(BattleCharacter) == 0x11f0, "");

} // namespace btl
