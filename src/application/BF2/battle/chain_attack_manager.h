#pragma once
#include "fw/fw_camera.h" // IWYU pragma: keep
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/singleton.h"
#include "types.h"
#include <stddef.h>

namespace fw {
struct UpdateInfo;
}

namespace gf {
class GfChainAttack;
class GfMenuCallContext;
struct GF_OBJ_HANDLE;
} // namespace gf

namespace btl {

class ChainAttackManager : public mm::mtl::PtrSingleton<ChainAttackManager> {
public:
  enum STATE {
    STATE_NONE = 0,
    STATE_START_WAIT = 1,
    STATE_SELECT_ACTION = 9,
    STATE_UNKNOWN_22 = 22, // Inferred role: state rejected by ElementalBurst; original name unknown.
    STATE_RESULT = 51,
  };

  enum TURN_BTN_RESULT_TYPE {
    TURN_BTN_RESULT_TYPE_UNKNOWN_0 = 0, // Inferred role: raises the SP attack level and recovers the recast; original name unknown.
    TURN_BTN_RESULT_TYPE_UNKNOWN_1 = 1, // Inferred role: lowers the SP attack level; original name unknown.
  };

  struct SP_ATTACK_BLADE_DATA {
    f32 unknown00; // Inferred role: recast; original member name unknown.
    s8 unknown04;  // Inferred role: blade; original member name unknown.
  };

  struct DROP_ITEM_DATA {
    // The game clears the item queue here; removing this redundant clear changes the queue header store order.
    DROP_ITEM_DATA() : unknown00(gf::unknown020), unknown10(mm::Vec3::zero), unknowna0(0), unknowna4(0), unknowna8(0), unknownac(0.0f), unknownb0(mm::DEG_TO_RAD * 180.0f) { unknown20.clear(); }

    // Inferred role: empties the entry after its items were dropped; original name unknown. Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper
    // whose existence only the match proves; rename if a sibling build gives a symbol. User: DropAllItem (0x710001c54c). Written in its loop, the stores of unknownac and unknownb0 are
    // merged and it has 440 instructions against 427.
    void Reset() {
      unknown00 = gf::unknown020;
      unknown10 = mm::Vec3::zero;
      unknowna0 = 0;
      unknowna4 = 0;
      unknowna8 = 0;
      unknownac = 0.0f;
      unknownb0 = mm::DEG_TO_RAD * 180.0f;
      unknown80.clear();
      unknown20.clear();
    }

    gf::GF_OBJ_HANDLE *unknown00;           // Inferred role: drop handle; original member name unknown.
    mm::Vec3 unknown10;                     // Inferred role: drop position; original member name unknown.
    mm::mtl::FixedQueue<u32, 20> unknown20; // Inferred role: dropped item ids; original member name unknown.
    mm::mtl::FixedQueue<u8, 12> unknown80;  // Inferred role: healpot levels; original member name unknown.
    u32 unknowna0;                          // Inferred role: drop type; original member name unknown.
    int unknowna4;                          // Inferred role: total dropped gold; original member name unknown.
    int unknowna8;                          // Inferred role: highest dropped gold count; original member name unknown.
    f32 unknownac;                          // Inferred role: drop angle; original member name unknown.
    f32 unknownb0;                          // Inferred role: drop spread; original member name unknown.
  };

  struct SP_ATTACK_DATA {
    SP_ATTACK_BLADE_DATA unknown00[3]; // Inferred role: blades; original member name unknown.
    u8 unknown18;                      // Inferred role: level; original member name unknown.
    u8 unknown19;                      // Inferred role: index into unknown00, first argument of StartArts (0x7100018d8c, 0x7100019ee8); original member name unknown.
    u8 unknown1a;                      // Inferred role: nonzero calls StartArts, zero StartBladeArts with unknown18 - 1 (0x7100019ed8 to 0x7100019f20); original member name unknown.

    // Inferred role: initial state of one SP attack; original name unknown.
    // Inlined into the constructor (0x7100017e54), Reset(int) (0x7100018314, the block at 0x710001849c) and UpdateProc (0x7100018838, the block at 0x710001a36c).
    void unknown001() {
      for (int i = 0; i < 3; i++) {
        unknown00[i].unknown00 = 0.0f;
        unknown00[i].unknown04 = -1;
      }
      unknown18 = 1;
      unknown19 = 0;
      unknown1a = 0;
    }

    // Inferred role: one of the blades has a full gauge; original name unknown. Inlined into UpdateProc twice (0x7100019058 and 0x710001ae98).
    bool unknown002() const {
      for (int i = 0; i < 3; i++) {
        if (unknown00[i].unknown04 >= 0 && unknown00[i].unknown00 >= 1.0f) {
          return true;
        }
      }
      return false;
    }
  };

  // Inferred role: where a driver and its blade stood before the chain attack; original type name unknown.
  struct unknown005 {
    // Inferred role: saves the driver, or the blade; original names unknown. Needed in UpdateProc (0x7100018838): the members set there give 2628 instructions against 2624.
    void unknown001(const mm::Vec3 &position, const mm::Vec3 &direction) {
      unknown00 = position;
      unknown20 = direction;
    }

    void unknown002(const mm::Vec3 &position, const mm::Vec3 &direction) {
      unknown10 = position;
      unknown30 = direction;
    }

    mm::Vec3 unknown00; // Inferred role: driver position; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: blade position; original member name unknown.
    mm::Vec3 unknown20; // Inferred role: driver direction; original member name unknown.
    mm::Vec3 unknown30; // Inferred role: blade direction; original member name unknown.
    bool unknown40;     // Role and original member name unknown; a copy of BattleCharacter::unknownf8d_4 (0x7100018ba4).
  };

  ChainAttackManager();
  ~ChainAttackManager();
  void Initialize();
  static void Create();
  static void Destroy();
  void Finalize();
  void Reset(int);
  inline void PopResultCamera(mm::mtl::IntrusivePtr<fw::Camera> &camera);
  void Start(gf::GF_OBJ_HANDLE *handle);
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  void AddDamageRate(int rate);
  bool ChainAttackStartDirectionProc();
  void ModifyPosition();
  void UpdateDropPos();
  void DropAllItem();
  void ModifyPositionDriver(gf::GF_OBJ_HANDLE *driver);
  void ModifyPositionBlade(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade);
  f32 GetDamageRate() const;
  int GetSpAttackLevel(int group) const;
  f32 GetSpAttackRecast(int group, int blade) const;
  void ElementalBurst(int attribute, bool isBurst);
  int GetOrderAttr(int order) const;
  int GetAttrOrder(int attr) const;
  void RecoveryRecastAll(f32 recast);
  void RecoveryRecastOne(int group, f32 recast);
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
  // existence only the match proves; rename if a sibling build gives a symbol. User: UpdateProc
  // (0x7100018838). The bit read in the ternary: 2622, 9 wrong targets; the helper in the test too: 3.
  bool isFullBurst() const { return unknown19e4_2; }
  bool IsProc(bool isExcludeStartWait) const;
  bool IsResult() const;
  bool IsExitChainAttack(int group) const;
  void TurnButtonChllengeResultProc(TURN_BTN_RESULT_TYPE type);
  void AddTotalDamage(u32 damage);
  void AddDropData(gf::GF_OBJ_HANDLE *handle, int gold, int goldNum, u32 *items, int itemNum, int type, const mm::Vec3 &position, f32 angle, f32 spread);
  void AddDropHealpotData(gf::GF_OBJ_HANDLE *handle, int num, int lvMin, int lvMax, int type, const mm::Vec3 &position, f32 angle, f32 spread);
  void RecoveryKizuna(int partyId);
  int GetGroupIndex() const;
  bool IsStartWait() const;
  bool IsSelectAction() const;
  bool IsStopTime() const;
  bool IsTargetDead() const;
  f32 GetBonusRate() const;

  gf::GF_OBJ_HANDLE *unknown08;                       // Inferred role: target handle; original member name unknown.
  gf::GfChainAttack *m_chainAttack;                   // Destroyed with GfChainAttack::destroy by Reset (0x7100018334).
  gf::GfMenuCallContext *unknown18;                   // Inferred role: status menu call; original member name unknown. Set from GfMenuCallContext::create (0x710001ab4c).
  mm::mtl::FixedVector<DROP_ITEM_DATA, 32> unknown20; // Inferred role: drop items; original member name unknown.
  unknown005 unknown1830[3];                          // Inferred role: saved transforms of the party; original member name unknown. Filled by UpdateProc (0x7100018b74).
  f32 unknown1920;                                    // Role and original member name unknown; UpdateProc adds to it (0x7100019708).
  f32 unknown1924;                                    // Role and original member name unknown; UpdateProc counts it down (0x7100019d38).
  f32 unknown1928;                                    // Role and original member name unknown; UpdateProc compares unknown192c with it (0x71000196d4).
  f32 unknown192c;                                    // Inferred role: bonus rate time; original member name unknown.
  u32 unknown1930;                                    // Inferred role: total damage; original member name unknown.
  u32 unknown1934;                                    // Inferred role: elemental burst slow id; original member name unknown.
  // Inferred start direction state; original type name unknown. ChainAttackStartDirectionProc keeps this + 0x1938
  // across the switch (0x710001b20c) and reloads it in the loop (0x710001bb50). Flat members give 725 instructions instead of 734.
  struct unknown003 {
    // Inferred role: reset the start direction in Reset and on both exits from the sequence; original name unknown.
    void unknown002() {
      unknown00 = nullptr;
      unknown18 = 0;
      unknown10 = 0;
      unknown14 = 0.0f;
      m_menuCallContext = nullptr;
    }

    mm::mtl::IntrusivePtr<fw::Camera> unknown00; // Inferred role: direction camera; original member name unknown.
    gf::GfMenuCallContext *m_menuCallContext;    // GfMenuCallContext::create (0x710001bca0).
    u32 unknown10;                               // Inferred role: effect id; original member name unknown. Passed to fw::EffectManager::remove (0x710001b65c).
    f32 unknown14;                               // Inferred role: elapsed frames in the current wait; original member name unknown (0x710001b4fc).
    u8 unknown18;                                // Inferred role: start direction state; original member name unknown.
    u8 unknown19[3];                             // Inferred role: motion of each group; original member name unknown (0x710001ba70).
  } unknown1938;
  mm::mtl::IntrusivePtr<fw::Camera> unknown1958; // Inferred role: result camera; original member name unknown.
  gf::GfMenuCallContext *unknown1960;            // Inferred role: full burst menu call; original member name unknown. Set from GfMenuCallContext::create (0x710001959c).
  u32 unknown1968;                               // Inferred role: slow id; original member name unknown.
  u8 _196c[0x1970 - 0x196c];
  u32 unknown1970;               // Inferred role: effect id; original member name unknown.
  SP_ATTACK_DATA unknown1974[3]; // Inferred role: SP attacks; original member name unknown.
  u16 unknown19c8;               // Inferred role: party gauge, accumulated by ElementalBurst and shown by the result; original member name unknown.
  u16 unknown19ca;               // Inferred role: elemental burst attribute flags; original member name unknown.
  u16 unknown19cc;               // Inferred role: damage rate; original member name unknown.
  u8 unknown19ce;                // Inferred role: state; original member name unknown.
  u8 unknown19cf;                // Role and original member name unknown; compared with 8 before opening the round extend menu.
  u8 unknown19d0;                // Inferred role: frame counter of the current state; original member name unknown (0x710001887c, 0x7100018d48).
  u8 unknown19d1;                // Inferred role: group index; original member name unknown.
  u8 unknown19d2[3];             // Inferred role: groups; original member name unknown.
  u8 unknown19d5;                // Inferred role: group count; original member name unknown.
  u8 unknown19d6[9];             // Inferred role: order attributes; original member name unknown.
  u8 unknown19df;                // Inferred role: burst count; original member name unknown.
  u8 unknown19e0;                // Inferred role: elemental burst count used for the Bdat row and the round extend check; original member name unknown.
  u8 unknown19e1[3];             // Role and original member name unknown; UpdateProc sets blade set bits in the entry of a group (0x710001addc).
  u16 unknown19e4_0 : 1;         // Role and original member name unknown; UpdateProc sets it (0x7100019bb4).
  u16 unknown19e4_1 : 1;         // Inferred role: the bonus was applied; original member name unknown.
  u16 unknown19e4_2 : 1;         // Inferred role: party gauge is full (300); original member name unknown.
  u16 unknown19e4_3 : 1;         // Role and original member name unknown; UpdateProc sets it (0x7100018fb0).
  u16 unknown19e4_4 : 1;         // Inferred role: the elemental burst narration was played this update; original member name unknown.
  u16 unknown19e4_5 : 1;         // Role and original member name unknown; UpdateProc sets it (0x7100018e20).
  u16 unknown19e4_6 : 1;         // Inferred role: the SP gauges come from the chain attack; original member name unknown.
  u16 unknown19e4_7 : 1;         // Inferred role: round extend menu opened; original member name unknown.
  u16 unknown19e5_0 : 1;         // Role and original member name unknown; UpdateProc sets it (0x7100018c38).
  u16 unknown19e5_1 : 1;         // Role and original member name unknown; UpdateProc sets it (0x710001b128).
  u16 : 6;
};

static_assert(sizeof(ChainAttackManager::DROP_ITEM_DATA) == 0xc0, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknown00) == 0x0, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknown10) == 0x10, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknown20) == 0x20, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknown80) == 0x80, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknowna0) == 0xa0, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknowna4) == 0xa4, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknowna8) == 0xa8, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknownac) == 0xac, "");
static_assert(offsetof(ChainAttackManager::DROP_ITEM_DATA, unknownb0) == 0xb0, "");
static_assert(sizeof(ChainAttackManager::SP_ATTACK_DATA) == 0x1c, "");
static_assert(offsetof(ChainAttackManager, unknown08) == 0x8, "");
static_assert(offsetof(ChainAttackManager, m_chainAttack) == 0x10, "");
static_assert(offsetof(ChainAttackManager, unknown18) == 0x18, "");
static_assert(offsetof(ChainAttackManager, unknown20) == 0x20, "");
static_assert(sizeof(ChainAttackManager::unknown005) == 0x50, "");
static_assert(offsetof(ChainAttackManager, unknown1830) == 0x1830, "");
static_assert(offsetof(ChainAttackManager, unknown1920) == 0x1920, "");
static_assert(offsetof(ChainAttackManager, unknown1924) == 0x1924, "");
static_assert(offsetof(ChainAttackManager, unknown1928) == 0x1928, "");
static_assert(offsetof(ChainAttackManager, unknown192c) == 0x192c, "");
static_assert(offsetof(ChainAttackManager, unknown1930) == 0x1930, "");
static_assert(offsetof(ChainAttackManager, unknown1934) == 0x1934, "");
static_assert(offsetof(ChainAttackManager, unknown1938) == 0x1938, "");
static_assert(offsetof(ChainAttackManager, unknown1938.m_menuCallContext) == 0x1940, "");
static_assert(offsetof(ChainAttackManager, unknown1938.unknown10) == 0x1948, "");
static_assert(offsetof(ChainAttackManager, unknown1938.unknown14) == 0x194c, "");
static_assert(offsetof(ChainAttackManager, unknown1938.unknown18) == 0x1950, "");
static_assert(offsetof(ChainAttackManager, unknown1938.unknown19) == 0x1951, "");
static_assert(offsetof(ChainAttackManager, unknown1958) == 0x1958, "");
static_assert(offsetof(ChainAttackManager, unknown1960) == 0x1960, "");
static_assert(offsetof(ChainAttackManager, unknown1968) == 0x1968, "");
static_assert(offsetof(ChainAttackManager, unknown1970) == 0x1970, "");
static_assert(offsetof(ChainAttackManager, unknown1974) == 0x1974, "");
static_assert(offsetof(ChainAttackManager, unknown19ca) == 0x19ca, "");
static_assert(offsetof(ChainAttackManager, unknown19cc) == 0x19cc, "");
static_assert(offsetof(ChainAttackManager, unknown19ce) == 0x19ce, "");
static_assert(offsetof(ChainAttackManager, unknown19cf) == 0x19cf, "");
static_assert(offsetof(ChainAttackManager, unknown19df) == 0x19df, "");
static_assert(offsetof(ChainAttackManager, unknown19e0) == 0x19e0, "");
static_assert(offsetof(ChainAttackManager, unknown19d0) == 0x19d0, "");
static_assert(offsetof(ChainAttackManager, unknown19d1) == 0x19d1, "");
static_assert(offsetof(ChainAttackManager, unknown19d2) == 0x19d2, "");
static_assert(offsetof(ChainAttackManager, unknown19d5) == 0x19d5, "");
static_assert(offsetof(ChainAttackManager, unknown19d6) == 0x19d6, "");
static_assert(offsetof(ChainAttackManager, unknown19e1) == 0x19e1, "");

} // namespace btl
