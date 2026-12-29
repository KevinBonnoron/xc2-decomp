#pragma once
#include <stddef.h>

#include "battle/button_challenge.h"
#include "fw/fw_camera.h" // IWYU pragma: keep
#include "gf/data/gf_data_weapon.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/sound/gf_sound.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
}

namespace gf {
struct GF_OBJ_HANDLE;
struct GF_SE_CATEGORY_HANDLE;
class GfComEffectCaster;
} // namespace gf

namespace btl {

constexpr f32 FRAME_RATE = 30.0f;

enum BTL_TUTORIAL_COND {
  BTL_TUTORIAL_COND_DRIVER_ARTS_RECAST_END = 2,
  BTL_TUTORIAL_COND_BLADE_ARTS_RECAST_END = 3,
  BTL_TUTORIAL_COND_SP_ATTACK_LEVEL3_RECAST_END = 4,
  BTL_TUTORIAL_COND_UNKNOWN_0B = 11, // Inferred role: raised on a player's elemental combo; original name unknown.
};

class BattleCharacter;
class ShakeCameraManager;

class BattleGlobal : public mm::mtl::PtrSingleton<BattleGlobal> {
public:
  enum JINGLE_TYPE {};

  enum PAUSE {
    PAUSE_BUTTON_CHALLENGE = 4,
  };

  struct SLOW_PROC_DATA {
    void Finalize();

    f32 unknown00; // Inferred role: slow rate; original member name unknown.
    f32 unknown04; // Inferred role: slow time; original member name unknown.
    f32 unknown08; // Inferred role: slow fade; original member name unknown.
    u32 unknown0c; // Inferred role: slow id; original member name unknown.
    u8 unknown10;  // Inferred role: character id; original member name unknown.
    u8 _11[0x12 - 0x11];
    u16 unknown12; // Inferred role: dynamics speed; original member name unknown.
  };

  struct ATTACK_DAMAGE_DATA {
    u32 unknown00;        // Inferred role: attack id; original member name unknown.
    u32 unknown04;        // Inferred role: damage; original member name unknown.
    u32 unknown08_0 : 27; // Inferred role: damage rate; original member name unknown.
    u32 unknown0b_3 : 5;  // Inferred role: attribute; original member name unknown.
    u32 unknown0c_0 : 7;  // Inferred role: accumulated damage count; original member name unknown.
    u32 unknown0c_7 : 25; // Inferred role: remaining lifetime with 16 fractional bits (UpdateProc, 0x7100006188); original member name unknown.
    u32 : 0;
    u8 unknown10_0 : 1;         // Inferred role: just distance attack; original member name unknown.
    u8 unknown10_1 : 1;         // Inferred role: resistant break damage end; original member name unknown.
    u8 unknown10_2 : 1;         // Inferred role: permit arts; original member name unknown.
    u8 unknown10_3 : 1;         // Inferred role: do not shoot bullet; original member name unknown.
    u8 unknown10_4 : 1;         // Inferred role: overwrite damage rate; original member name unknown.
    u8 unknown10_5 : 1;         // Inferred role: end drop heal pot 2; original member name unknown.
    u8 unknown10_6 : 1;         // Inferred role: end critical recast enhance; original member name unknown.
    mutable u8 unknown10_7 : 1; // Inferred role: updated; original member name unknown.
    u8 _11[0x12 - 0x11];
    u8 unknown12; // Inferred role: attack flags, bit 0 enable add elemental ball and bit 1 valid attack range; original member name unknown.
    u8 unknown13; // Inferred role: main target; original member name unknown.
  };

  struct SPECIAL_EFFECT_DATA {
    u32 unknown00; // Inferred role: effect handle; original member name unknown.
    int unknown04; // Inferred role: special effect; original member name unknown.
  };

  struct LINK_JOIN_DATA {
    gf::GF_OBJ_HANDLE *unknown00; // Inferred role: enemy handle; original member name unknown.
    f32 unknown08;                // Inferred role: join time; original member name unknown.
  };

  struct SHAKE_CAMERA_RANDOM_PARAM {
    int unknown00;  // Inferred role: type; original member name unknown.
    f32 unknown04;  // Inferred role: power; original member name unknown.
    f32 unknown08;  // Inferred role: interval; original member name unknown.
    bool unknown0c; // Inferred role: frame time; original member name unknown.
    f32 unknown10;  // Inferred role: fade in time; original member name unknown.
    f32 unknown14;  // Inferred role: keep time; original member name unknown.
    f32 unknown18;  // Inferred role: fade out time; original member name unknown.
    bool unknown1c; // Inferred role: vertical; original member name unknown.
  };

  struct SHAKE_CAMERA_AXIS_PARAM {
    int unknown00;      // Inferred role: type; original member name unknown.
    f32 unknown04;      // Inferred role: power; original member name unknown.
    f32 unknown08;      // Inferred role: interval; original member name unknown.
    bool unknown0c;     // Inferred role: frame time; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: axis, used when unknown20 is 0; original member name unknown.
    int unknown20;      // Inferred role: axis type, 0 for unknown10 and 1 to 6 for a camera axis; original member name unknown.
    int unknown24;      // Inferred role: loop count; original member name unknown.
    int unknown28;      // Inferred role: fade out loop count; original member name unknown.
    bool unknown2c;     // Inferred role: both sides; original member name unknown.
  };

  struct ELEMENTAL_COMBO_FLOW_DATA {
    // The constructor clears just the 18 bytes at +2 in each 0x14-byte entry (0x7100004658).
    ELEMENTAL_COMBO_FLOW_DATA() : unknown02() {}
    u8 unknown00;       // Inferred role: parent combo; original member name unknown.
    u8 unknown01_0 : 3; // Inferred role: stage; original member name unknown.
    u8 unknown01_3 : 5; // Inferred role: attribute; original member name unknown.
    u8 unknown02[9][2]; // Inferred role: next combo and needed attribute count of each attribute; original member name unknown.
  };

  struct LEVER_GACHA_DATA {
    enum BUTTON {};

    LEVER_GACHA_DATA() : unknown00(), unknown10(0xffff), unknown12(0xffff), unknown14(0), unknown15(0), unknown16(false) {}

    f32 unknown00[4]; // Inferred role: button gauges; original member name unknown.
    u16 unknown10;    // Inferred role: last accepted stick input; original member name unknown.
    u16 unknown12;    // Inferred role: latest stick input sample; original member name unknown.
    u8 unknown14;     // Role and original member name unknown.
    u8 unknown15;     // Inferred role: input count; original member name unknown.
    bool unknown16;   // Inferred role: input flag; original member name unknown.
    u8 _17[0x18 - 0x17];
  };

  struct MAP_DRIVER_REV_DATA {
    MAP_DRIVER_REV_DATA() : unknown00_0(1000), unknown01_3(4), unknown01_7(true), unknown02(100), unknown03(100) {}
    u16 unknown00_0 : 11; // Inferred role: kizuna max; original member name unknown.
    u16 unknown01_3 : 4;  // Inferred role: SP level max; original member name unknown.
    u16 unknown01_7 : 1;  // Inferred role: support enabled; original member name unknown.
    u8 unknown02;         // Inferred role: attack rate; original member name unknown.
    u8 unknown03;         // Inferred role: defence rate; original member name unknown.
  };

  BattleGlobal();
  ~BattleGlobal();
  static void Create();
  void Initialize();
  void NotifyMapChange();
  void BattleStartInitialize();
  void BattleEndInitialize();
  static void Destroy();
  void Finalize();
  int GetNormalAttackArtsID(int type, int weapon, int index) const;
  const ELEMENTAL_COMBO_FLOW_DATA *GetElementalComboFlowData(int combo) const;
  int GetElementalComboEffectFlag(int combo) const;
  int GetElementalComboEffectFlagByFlow(const ELEMENTAL_COMBO_FLOW_DATA &flow) const;
  int GetElementalComboStage(int combo) const;
  int GetFirstStageElementalComboData(int combo) const;
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  bool IsSlowProc(u32 slow) const;
  bool RegisterUniteComboDirection(gf::GF_OBJ_HANDLE *handle, int unite, int combo, int elementalCombo, int id, int damage, int time, int party, int damageNum, int timeNum, int partyNum);
  void UpdateUniteComboDirection(const fw::UpdateInfo &updateInfo);
  void StartUniteComboDirection();
  void DeleteUniteComboDirection();
  void DeleteSlowAll();
  void PlayJingle(JINGLE_TYPE jingle);
  void UpdateJingle(const fw::UpdateInfo &updateInfo);
  void StopJingle(bool isReset);
  bool InputLeverGachaButton(LEVER_GACHA_DATA::BUTTON button);
  bool InputLeverGachaStick(f32 angle);
  static void PostUpdate(const fw::UpdateInfo &updateInfo);
  void PostUpdateProc(const fw::UpdateInfo &updateInfo);
  void Tutorial(BTL_TUTORIAL_COND cond, int combo, void *character);
  void ResetBGM();
  void InitializeConditionParameter();
  void InitializeDebuffFlag();
  void InitializeNormalAttackArtsID();
  void DeleteElementalComboSlow();
  void DeleteDelayElementalComboSlow(f32 delay);
  void DeleteElementalComboCamera();
  void UpdateMapRev();
  void RegisterElementalComboCamera(mm::mtl::IntrusivePtr<fw::Camera> camera, gf::GF_OBJ_HANDLE *handle);
  void AddChainCount(bool isControl);
  void InitializeElementalComboFlowData();
  void RegisterElementalComboSlow();
  void RegisterElementalComboInvalidSlowEffect(int type, u32 effect, gf::GfComEffectCaster *caster);
  void FinalizeJingle();
  void SetElementalComboImmortal(gf::GF_OBJ_HANDLE *handle);
  bool IsGameOver() const;
  bool IsEnableBattle() const;
  void NotifyShiftNone();
  void NotifyShiftTimeOver();
  const char *GetSeTag(int se) const;
  int GetAttackDamageDataNum() const;
  const ATTACK_DAMAGE_DATA *GetAttackDamageDataConst(u32 attack) const;
  void UpdateAttackData(u32 attack);
  u32 CreateAttackData(gf::GF_OBJ_HANDLE *handle);
  u32 AddAttackDamage(gf::GF_OBJ_HANDLE *handle, u32 attack, u32 damage, bool isForce);
  int GetAttackDamage(u32 attack) const;
  gf::GF_OBJ_HANDLE *GetAttackMainTargetHandle(u32 attack) const;
  void SetAttackAttr(u32 attack, int attribute);
  int GetAttackAttr(u32 attack) const;
  void SetEndDropHealPot2(u32 attack);
  bool IsEndDropHealPot2(u32 attack) const;
  void SetCriticalRecastEnhanceEnd(u32 attack);
  bool IsEndCriticalRecastEnhance(u32 attack) const;
  void SetJustDistanceAttack(u32 attack);
  bool IsJustDistanceAttack(u32 attack) const;
  void SetEnableAddElementalBall(u32 attack, bool isEnable);
  bool IsEnableAddElementalBall(u32 attack) const;
  void SetResistantBreakDamageEnd(u32 attack);
  bool IsEnableResistantBreakDamage(u32 attack) const;
  void SetPermitArts(u32 attack);
  bool IsPermitArts(u32 attack) const;
  void SetShootBullet(u32 attack, bool isShoot);
  bool IsShootBullet(u32 attack) const;
  void SetValidAttackRange(u32 attack, bool isValid);
  bool IsValidAttackRange(u32 attack) const;
  void SetDamageRate(u32 attack, f32 rate, bool isOverwrite);
  void AddDamageRate(u32 attack, f32 rate, bool isOverwrite);
  void MulDamageRate(u32 attack, f32 rate, bool isOverwrite);
  f32 GetDamageRate(u32 attack, bool *isOverwrite) const;
  void SetPause(int pause, bool isPause);
  bool IsPause(int pause) const;
  void RegisterStop(f32 time);
  int RegisterSlow(f32 rate, f32 time, f32 fade);
  void DeleteSlow(u32 slow);
  void SetSlowDynamicsSpeed(u32 slow, int characterId, u32 speed);
  void CreateSpecialEffect(int special);
  void DeleteSpecialEffect(int special);
  void ShakeCameraRandom(const SHAKE_CAMERA_RANDOM_PARAM &param);
  void ShakeCameraAxis(const SHAKE_CAMERA_AXIS_PARAM &param);
  const SLOW_PROC_DATA *GetSlowProcDataConst(u32 slow) const;
  void SetBGM(u32 bgm);
  void RequestJingle(JINGLE_TYPE jingle);
  bool IsJinglePlaying() const;
  void PlayErrorSE();
  void NotifyLinkJoinBattle(gf::GF_OBJ_HANDLE *handle);
  gf::GF_OBJ_HANDLE *GetLinkJoinEnemyHandle(const mm::Vec3 &position);
  const MAP_DRIVER_REV_DATA *GetMapDriverRevData(const BattleCharacter *character) const;
  const MAP_DRIVER_REV_DATA *GetMapDriverRevDataByBdatID(int driver) const;
  int GetKizunaMax(const BattleCharacter *character) const;
  f32 GetAttackRate(const BattleCharacter *character) const;
  f32 GetDefenceRate(const BattleCharacter *character) const;
  int GetSpLevelMax(const BattleCharacter *character) const;
  bool IsEnableSupport(const BattleCharacter *character) const;
  bool IsKakuseiFinished() const;
  bool IsKakuseiOrder(bool isCheckRestTime) const;
  void ApplyBattleCameraAdjustment(mm::Vec3 &position, mm::Vec3 &target);
  void EndSpecialEffect(SPECIAL_EFFECT_DATA &data);

  gf::GF_OBJ_HANDLE *unknown08;                            // Inferred role: handle whose fight combo timer runs on; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;                            // Inferred role: target kept while the character it names is not in battle; original member name unknown.
  mutable const char *unknown18[185];                      // Inferred role: SE tag names; original member name unknown.
  ShakeCameraManager *unknown5e0;                          // Inferred role: shake camera manager; original member name unknown.
  ButtonChallenge unknown5e8;                              // Inferred role: button challenge; original member name unknown.
  mm::mtl::FixedVector<LINK_JOIN_DATA, 8> unknown620;      // Inferred role: link join enemies; original member name unknown.
  mm::mtl::FixedVector<SPECIAL_EFFECT_DATA, 1> unknown6a8; // Inferred role: special effects; original member name unknown.
  f32 unknown6b8;                                          // Inferred role: stop time; original member name unknown.
  u8 _6bc[0x6c0 - 0x6bc];
  mm::mtl::FixedVector<SLOW_PROC_DATA, 20> unknown6c0; // Inferred role: slow procs; original member name unknown.
  f32 unknown858;                                      // Inferred role: time rate of the special attack, sets the lip speed; original member name unknown. Evidence: 0x710053da38.
  f32 unknown85c;                                      // Inferred role: smallest slow rate of the previous update; original member name unknown. Evidence: PostUpdateProc (0x710000783c, 0x7100007908).
  u32 unknown860;                                      // Inferred role: next slow id, 0 is skipped; original member name unknown. Evidence: RegisterSlow (0x71000093c8).
  s32 unknown864;                                      // Inferred role: battle count; original member name unknown.
  f32 unknown868;                                      // Role and original member name unknown.
  f32 unknown86c;                                      // Inferred role: battle time; original member name unknown.
  u32 unknown870;                                      // Role and original member name unknown.
  u8 _874[0x878 - 0x874];
  mm::mtl::FixedVector<ATTACK_DAMAGE_DATA, 1000> unknown878; // Inferred role: attack damages; original member name unknown.
  ELEMENTAL_COMBO_FLOW_DATA unknown56a0[50];                 // Inferred role: elemental combo flows; original member name unknown.
  LEVER_GACHA_DATA unknown5a88;                              // Inferred role: lever gacha; original member name unknown.
  // Inferred role: jingle state; original type name unknown. SoundHandle::clear at 0x7100004b4c precedes construction of the two camera pointers.
  struct unknown008 {
    unknown008() : m_GF_SE_CATEGORY_HANDLE(reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1)) { unknown001(); }

    // Inferred role: resets playback without releasing the category; original name unknown.
    void unknown001() {
      m_soundHandle.clear();
      unknown10 = 0;
      unknown14 = 0;
      unknown18 = 0.0f;
    }

    gf::GF_SE_CATEGORY_HANDLE *m_GF_SE_CATEGORY_HANDLE;
    gf::SoundHandle m_soundHandle;
    u32 unknown10; // Inferred role: current jingle type; original member name unknown.
    u32 unknown14; // Inferred role: jingle play state; original member name unknown.
    f32 unknown18; // Inferred role: jingle timer; original member name unknown.
  };
  unknown008 unknown5aa0;             // Inferred role: jingle state; original member name unknown.
  MAP_DRIVER_REV_DATA unknown5ac0[9]; // Inferred role: map driver revisions; original member name unknown.
  int unknown5ae4;                    // Inferred role: anti blade area bdat id; original member name unknown.
  // Inferred role: chain count data; original type name unknown.
  struct unknown004 {
    unknown004() : unknown5ae8(0), unknown5aec(0) {}

    u32 unknown5ae8; // Inferred role: chain count; original member name unknown.
    int unknown5aec; // Inferred role: chain stage; original member name unknown.
  };
  unknown004 unknown5ae8; // Inferred role: chain count data; original member name unknown.
  // Inferred role: elemental combo state; original type name unknown.
  struct unknown005 {
    unknown005() : unknown5af0(gf::unknown020), m_elementalComboImmortal(gf::unknown020), unknown5b08(), unknown5b18(), unknown5b20(0) {}

    gf::GF_OBJ_HANDLE *unknown5af0; // Role and original member name unknown.
    gf::GF_OBJ_HANDLE *m_elementalComboImmortal;
    mm::mtl::IntrusivePtr<fw::Camera> unknown5b00; // Inferred role: elemental combo camera; original member name unknown.
    gf::GfComEffectCaster *unknown5b08[2];         // Inferred role: slow effect casters; original member name unknown.
    u32 unknown5b18[2];                            // Inferred role: slow effect ids; original member name unknown.
    u32 unknown5b20;                               // Inferred role: elemental combo slow id; original member name unknown.
  };
  unknown005 unknown5af0;                        // Inferred role: elemental combo state; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown5b28;                // Inferred role: unite combo target; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown5b30;                // Inferred role: unite combo direction character handle; original member name unknown.
  mm::mtl::IntrusivePtr<fw::Camera> unknown5b38; // Inferred role: unite combo camera; original member name unknown.
  u32 unknown5b40;                               // Inferred role: unite combo direction slow id; original member name unknown.
  f32 unknown5b44;                               // Inferred role: unite combo direction timer; original member name unknown.
  f32 unknown5b48;                               // Inferred role: unite combo direction wait time; original member name unknown.
  f32 unknown5b4c;                               // Inferred role: unite combo direction start wait timer; original member name unknown.
  s16 unknown5b50;                               // Inferred role: unite combo direction target id; original member name unknown.
  u16 unknown5b52;                               // Inferred role: unite combo damage bonus; original member name unknown.
  u16 unknown5b54;                               // Inferred role: unite combo time bonus; original member name unknown.
  u16 unknown5b56;                               // Inferred role: unite combo party bonus; original member name unknown.
  u16 unknown5b58_0 : 5;                         // Inferred role: unite combo damage bonus count; original member name unknown.
  u16 unknown5b58_5 : 5;                         // Inferred role: unite combo time bonus count; original member name unknown.
  u16 unknown5b58_10 : 5;                        // Inferred role: unite combo party bonus count; original member name unknown.
  u16 : 1;
  u8 unknown5b5a;                                         // Inferred role: combo id; original member name unknown.
  u8 unknown5b5b;                                         // Inferred role: elemental combo id; original member name unknown.
  u8 unknown5b5c;                                         // Inferred role: unite combo id; original member name unknown.
  u8 unknown5b5d;                                         // Inferred role: unite combo direction bdat row; original member name unknown.
  u8 unknown5b5e;                                         // Inferred role: unite combo direction shown flags; original member name unknown.
  bool unknown5b5f;                                       // Inferred role: unite combo direction; original member name unknown.
  f32 unknown5b60;                                        // Inferred role: rate added by enhance 321; original member name unknown.
  f32 unknown5b64;                                        // Inferred role: elapsed kakusei time (0x7100005a48); original member name unknown.
  f32 unknown5b68;                                        // Inferred role: kakusei rest time; original member name unknown.
  f32 unknown5b6c;                                        // Inferred role: countdown after scouting (0x7100005a94); original member name unknown.
  f32 unknown5b70;                                        // Inferred role: time set before a summon; original member name unknown.
  f32 unknown5b74;                                        // Inferred role: lowest vertical move of the characters; original member name unknown.
  u32 unknown5b78;                                        // Inferred role: previous money amount, subtracted from getMoney() at 0x7100005e38; original member name unknown.
  f32 unknown5b7c;                                        // Inferred role: logarithm base for the money gain bonus; original member name unknown.
  f32 unknown5b80;                                        // Inferred role: accumulated money gain bonus; original member name unknown.
  f32 unknown5b84;                                        // Inferred role: limit on the money gain bonus; original member name unknown.
  u32 unknown5b88;                                        // Inferred role: debuff flags; original member name unknown.
  u16 unknown5b8c;                                        // Inferred role: dead party member count; original member name unknown.
  u16 unknown5b8e;                                        // Inferred role: enemy kill count; original member name unknown.
  u16 unknown5b90[16][gf::WEAPON_TYPE_UNKNOWN_26 + 1][3]; // Inferred role: normal attack arts ids; original member name unknown.
  u16 unknown65b0[16];                                    // Inferred role: condition parameters; original member name unknown. The clear at 0x7100004d80 ends at 0x65d0.
  u16 unknown65d0;                                        // Inferred role: last BGM id, compared with unknown65d2 in UpdateProc (0x7100006018); original member name unknown.
  u16 unknown65d2;                                        // Inferred role: BGM id; original member name unknown.
  u8 unknown65d4;                                         // Inferred role: BGM priority; original member name unknown.
  u8 unknown65d5;                                         // Inferred role: requested jingle; original member name unknown.
  u8 unknown65d6[3];                                      // Inferred role: pause flags and tutorial condition flags; original member name unknown.
  u8 unknown65d9;                                         // Inferred role: flags copied to unknown65da and cleared in PreUpdateProc (0x7100005acc); original member name unknown.
  u8 unknown65da;                                         // Inferred role: previous frame's flags; original member name unknown.
  s8 unknown65db;                                         // Inferred role: party slot of the main driver; original member name unknown.
  s8 unknown65dc;                                         // Inferred role: blade change type; original member name unknown.
  u8 unknown65dd;                                         // Inferred role: link join max level; original member name unknown.
  u64 unknown65de_0 : 1;                                  // Inferred role: lock arts palette; original member name unknown.
  u64 unknown65de_1 : 1;                                  // Inferred role: the battle chooses the targets of the players; original member name unknown.
  u64 unknown65de_2 : 1;                                  // Role and original member name unknown.
  u64 unknown65de_3 : 1;                                  // Inferred role: enemy of a running quest is in battle; original member name unknown.
  u64 unknown65de_4 : 1;                                  // Inferred role: leader has a target, written by the pc battle state; original member name unknown.
  u64 unknown65de_5 : 1;                                  // Role and original member name unknown; PostUpdateProc copies unknown65de_6 into it (0x7100007a7c to 0x7100007ab0).
  u64 unknown65de_6 : 1;                                  // Role and original member name unknown; PostUpdateProc passes it to StateUtil::setTargetLock and clears it (0x7100007a70, 0x7100007ab0).
  u64 unknown65de_7 : 1;                                  // Role and original member name unknown; cleared by the constructor (0x7100004d4c).
  u64 unknown65df_0 : 1;                                  // Role and original member name unknown.
  u64 unknown65df_1 : 1;                                  // Role and original member name unknown.
  u64 unknown65de_10 : 1;
  u64 unknown65df_3 : 1; // Inferred role: kakusei order; original member name unknown.
  u64 unknown65df_4 : 1; // Inferred role: kakusei; original member name unknown.
  u64 unknown65df_5 : 1; // Inferred role: kakusei finished; original member name unknown.
  u64 unknown65df_6 : 1; // Role and original member name unknown.
  u64 unknown65df_7 : 1; // Role and original member name unknown.
  u64 unknown65e0_0 : 1; // Inferred role: game over; original member name unknown.
  u64 unknown65e0_1 : 1; // Role and original member name unknown.
  u64 unknown65e0_2 : 1; // Role and original member name unknown.
  u64 unknown65e0_3 : 1; // Role and original member name unknown.
  u64 unknown65e0_4 : 1; // Inferred role: scout; original member name unknown.
  u64 unknown65e0_5 : 1; // Inferred role: return home distances come from the system balance; original member name unknown.
  u64 unknown65e0_6 : 1; // Inferred role: drops the targets which are not in battle; original member name unknown.
  u64 unknown65e0_7 : 1; // Role and original member name unknown.
  u64 unknown65e1_0 : 1; // Inferred role: kill child; original member name unknown.
  u64 unknown65e1_1 : 1; // Inferred role: the battle started before the enemies noticed; original member name unknown.
  u64 unknown65e1_2 : 1; // Inferred role: forced blade change type; original member name unknown.
  u64 unknown65e1_3 : 1; // Role and original member name unknown.
  u64 unknown65e1_4 : 1; // Role and original member name unknown.
  u64 unknown65e1_5 : 1; // Role and original member name unknown.
  u64 unknown65e1_6 : 1; // Inferred role: shift decided; original member name unknown.
  u64 unknown65e1_7 : 1; // Inferred role: shift time over; original member name unknown.
  u64 unknown65e2_0 : 1; // Role and original member name unknown.
  u64 unknown65e2_1 : 1; // Role and original member name unknown.
  u64 unknown65e2_2 : 1; // Inferred role: play error SE; original member name unknown.
  u64 unknown65e2_3 : 1; // Role and original member name unknown.
  u64 : 4;
  u8 _65e3[0x65e8 - 0x65e3];
};

static_assert(sizeof(BattleGlobal::LINK_JOIN_DATA) == 0x10, "");
static_assert(sizeof(BattleGlobal::LEVER_GACHA_DATA) == 0x18, "");
static_assert(sizeof(BattleGlobal::SPECIAL_EFFECT_DATA) == 0x8, "");
static_assert(sizeof(BattleGlobal::SLOW_PROC_DATA) == 0x14, "");
static_assert(offsetof(BattleGlobal::SLOW_PROC_DATA, unknown04) == 0x4, "");
static_assert(offsetof(BattleGlobal::SLOW_PROC_DATA, unknown08) == 0x8, "");
static_assert(offsetof(BattleGlobal::SLOW_PROC_DATA, unknown0c) == 0xc, "");
static_assert(offsetof(BattleGlobal::SLOW_PROC_DATA, unknown10) == 0x10, "");
static_assert(sizeof(BattleGlobal::ATTACK_DAMAGE_DATA) == 0x14, "");
static_assert(sizeof(BattleGlobal::MAP_DRIVER_REV_DATA) == 0x4, "");
static_assert(sizeof(BattleGlobal::SHAKE_CAMERA_RANDOM_PARAM) == 0x20, "");
static_assert(offsetof(BattleGlobal::SHAKE_CAMERA_RANDOM_PARAM, unknown0c) == 0xc, "");
static_assert(offsetof(BattleGlobal::SHAKE_CAMERA_RANDOM_PARAM, unknown1c) == 0x1c, "");
static_assert(sizeof(BattleGlobal::SHAKE_CAMERA_AXIS_PARAM) == 0x30, "");
static_assert(offsetof(BattleGlobal::SHAKE_CAMERA_AXIS_PARAM, unknown10) == 0x10, "");
static_assert(offsetof(BattleGlobal::SHAKE_CAMERA_AXIS_PARAM, unknown20) == 0x20, "");
static_assert(offsetof(BattleGlobal::SHAKE_CAMERA_AXIS_PARAM, unknown2c) == 0x2c, "");
static_assert(offsetof(BattleGlobal, unknown18) == 0x18, "");
static_assert(offsetof(BattleGlobal, unknown5e0) == 0x5e0, "");
static_assert(sizeof(BattleGlobal::LINK_JOIN_DATA) == 0x10, "");
static_assert(offsetof(BattleGlobal, unknown620) == 0x620, "");
static_assert(offsetof(BattleGlobal, unknown5a88) == 0x5a88, "");
static_assert(offsetof(BattleGlobal, unknown5ae4) == 0x5ae4, "");
static_assert(offsetof(BattleGlobal, unknown5af0) == 0x5af0, "");
static_assert(offsetof(BattleGlobal, unknown6b8) == 0x6b8, "");
static_assert(offsetof(BattleGlobal, unknown6c0) == 0x6c0, "");
static_assert(offsetof(BattleGlobal, unknown85c) == 0x85c, "");
static_assert(offsetof(BattleGlobal, unknown860) == 0x860, "");
static_assert(offsetof(BattleGlobal, unknown864) == 0x864, "");
static_assert(offsetof(BattleGlobal, unknown86c) == 0x86c, "");
static_assert(offsetof(BattleGlobal, unknown870) == 0x870, "");
static_assert(offsetof(BattleGlobal, unknown878) == 0x878, "");
static_assert(offsetof(BattleGlobal, unknown56a0) == 0x56a0, "");
static_assert(offsetof(BattleGlobal, unknown5aa0) == 0x5aa0, "");
static_assert(sizeof(BattleGlobal::unknown008) == 0x20, "");
static_assert(offsetof(BattleGlobal::unknown008, m_soundHandle) == 0x08, "");
static_assert(offsetof(BattleGlobal::unknown008, unknown10) == 0x10, "");
static_assert(offsetof(BattleGlobal, unknown5ac0) == 0x5ac0, "");
static_assert(offsetof(BattleGlobal, unknown5b28) == 0x5b28, "");
static_assert(offsetof(BattleGlobal, unknown5b30) == 0x5b30, "");
static_assert(sizeof(BattleGlobal::unknown005) == 0x38, "");
static_assert(offsetof(BattleGlobal, unknown5b38) == 0x5b38, "");
static_assert(offsetof(BattleGlobal, unknown5b40) == 0x5b40, "");
static_assert(offsetof(BattleGlobal, unknown5b50) == 0x5b50, "");
static_assert(offsetof(BattleGlobal, unknown5b5a) == 0x5b5a, "");
static_assert(offsetof(BattleGlobal, unknown5b5f) == 0x5b5f, "");
static_assert(offsetof(BattleGlobal, unknown5b64) == 0x5b64, "");
static_assert(offsetof(BattleGlobal, unknown5b68) == 0x5b68, "");
static_assert(offsetof(BattleGlobal, unknown5b6c) == 0x5b6c, "");
static_assert(offsetof(BattleGlobal, unknown5b78) == 0x5b78, "");
static_assert(offsetof(BattleGlobal, unknown5b88) == 0x5b88, "");
static_assert(offsetof(BattleGlobal, unknown5b8e) == 0x5b8e, "");
static_assert(offsetof(BattleGlobal, unknown5b90) == 0x5b90, "");
static_assert(offsetof(BattleGlobal, unknown65b0) == 0x65b0, "");
static_assert(offsetof(BattleGlobal, unknown65d0) == 0x65d0, "");
static_assert(offsetof(BattleGlobal, unknown65d2) == 0x65d2, "");
static_assert(offsetof(BattleGlobal, unknown65d6) == 0x65d6, "");
static_assert(offsetof(BattleGlobal, unknown65d9) == 0x65d9, "");
static_assert(offsetof(BattleGlobal, unknown65da) == 0x65da, "");
static_assert(offsetof(BattleGlobal, unknown65dc) == 0x65dc, "");
static_assert(offsetof(BattleGlobal, unknown65dd) == 0x65dd, "");
static_assert(sizeof(BattleGlobal) == 0x65e8, "");

} // namespace btl
