#pragma once
#include <stddef.h>

#include "gf/data/gf_bdat_wrapper.h"
#include "gf/object/gf_obj_manager.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_trigger.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace mm {
struct Vec3;
} // namespace mm

namespace gmk {

class GmkEnemyGob;
class GmkSquad;

// Layout evidence: gmk::GmkEnemyInsts::reqForcePopGobInst (0x71005efab8) copies these 8 bytes to offset 0x144 of the
// instances and GfSmnEnemyManager fills them; GmkEnemyInsts::createGobInsts copies the first byte to PopInfo::CreateInfo::unknown0c.
// The first four bytes are four members: the constructor and createGobInsts access the first byte alone, while
// gmk::GmkGrave::reqPopEnemy (0x710061207c, 0x71006122f0) clears the four with one 4 byte store (str wzr, [x20, #0x18c]); a u32
// first member breaks the byte accesses and a lone u8 gives a strb.
struct ForcePopEnemyInfo {
  ForcePopEnemyInfo() : unknown00(0), unknown04(0) {}

  u8 unknown00;  // Role and original member name unknown.
  u8 unknown01;  // Role and original member name unknown.
  u8 unknown02;  // Role and original member name unknown.
  u8 unknown03;  // Role and original member name unknown.
  f32 unknown04; // Role and original member name unknown.
};

static_assert(sizeof(ForcePopEnemyInfo) == 0x8, "");

class GmkEnemyInsts {
public:
  class IPopXformFinder;

  // Layout evidence: GmkEnemy::create at 0x71005f05d0 fills it on the stack, GmkEnemyInsts::create copies 0x38 bytes of it
  // to the start of the instances and GmkEnemyInsts::dispose restores the defaults written by GmkEnemyInsts::GmkEnemyInsts.
  struct CreateInfo {
    CreateInfo()
        : m_aGmkBase(nullptr), m_cBdatWrapper(nullptr), unknown10(-1), unknown14(100.0f), unknown18(50.0f), unknown1c(110.0f), unknown20(55.0f), unknown24(0.0f), unknown28(0), unknown2c(0),
          unknown30(0), unknown34(0) {}

    AGmkBase *m_aGmkBase;        // Inferred role: owner gimmick; original member name unknown.
    CBdatWrapper m_cBdatWrapper; // Inferred role: bdat; original member name unknown.
    int unknown10;               // Inferred role: bdat id; original member name unknown.
    f32 unknown14;               // Inferred role: display radius; original member name unknown.
    f32 unknown18;               // Inferred role: display height; original member name unknown.
    f32 unknown1c;               // Inferred role: release radius; original member name unknown.
    f32 unknown20;               // Inferred role: release height; original member name unknown.
    f32 unknown24;               // Inferred role: repop time in seconds; original member name unknown.
    u32 unknown28;               // Role and original member name unknown.
    u32 unknown2c;               // Role and original member name unknown.
    u32 unknown30;               // Role and original member name unknown.
    u32 unknown34;               // Role and original member name unknown.
  };

  struct UpdateInfo {
    f32 unknown00;                            // Inferred role: delta time; original member name unknown.
    const mm::Vec3 *unknown08;                // Inferred role: position; original member name unknown.
    const IPopXformFinder *m_iPopXformFinder; // Inferred role: pop xform finder; original member name unknown.
  };

  struct BdatInfo {
    BdatInfo()
        : unknown00(0), unknown02(false), unknown03(false), unknown04(0), unknown06(100), unknown08(0), unknown09(0), unknown0a(0), unknown0c(false), m_scenarioFlagCond(), unknown12(), m_timeCond(),
          m_weatherCond(), m_cloudCond(), unknown48() {}

    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
    bool isInvincibleCondMatched() const;
    bool isPopCondMatched() const;
    bool isPopCondMatchedOfSmn() const;

    u16 unknown00;                       // Inferred role: condition; original member name unknown.
    bool unknown02;                      // Inferred role: enemy priority; original member name unknown.
    bool unknown03;                      // Inferred role: pop summon; original member name unknown.
    u16 unknown04;                       // Inferred role: squad id; original member name unknown.
    u16 unknown06;                       // Inferred role: squad scale; original member name unknown.
    u8 unknown08;                        // Inferred role: form; original member name unknown.
    u8 unknown09;                        // Inferred role: form range; original member name unknown.
    u16 unknown0a;                       // Inferred role: invincible condition; original member name unknown.
    bool unknown0c;                      // Role and original member name unknown.
    ScenarioFlagCond m_scenarioFlagCond; // Inferred role: scenario flag; original member name unknown.
    QuestFlagCond unknown12;             // Inferred role: quest flag; original member name unknown.
    TimeCond m_timeCond;                 // Inferred role: time cond; original member name unknown.
    WeatherCond m_weatherCond;           // Inferred role: weather cond; original member name unknown.
    CloudCond m_cloudCond;               // Inferred role: cloud cond; original member name unknown.
    QuestFlagCond unknown48;             // Inferred role: invincible quest flag; original member name unknown.
  };

  struct PopInfo {
    // Layout evidence: GmkEnemyInsts::createGobInsts (0x71005efc40) fills it on the stack and PopInfo::create reads it.
    struct CreateInfo {
      CBdatWrapper unknown00; // Inferred role: bdat; original member name unknown.
      int unknown08;          // Inferred role: bdat id; original member name unknown.
      u8 unknown0c;           // Inferred role: type genus filter; original member name unknown.
    };

    // PopInfo::create (0x71005ed160) resets an entry by assigning a default unknown205, which has no destructor: it copies the first 16 bytes as one block, then each pointer, then the rest.
    // Measured: a single class, or lists with the implicit copy, give one memcpy (352 to 359 instructions against 355), and an assignment of PopEnemyInfo itself 362; the two counters in a
    // struct of their own change the loop base of PopInfo::update.
    // Inferred role: the values read from the bdat tables; original name unknown.
    struct unknown203 {
      unknown203() : unknown00(0), unknown02(0), unknown03(0), unknown04(0), unknown05(0), unknown06(0), unknown07(0), unknown08(0.0f), unknown0c(0) {}

      u16 unknown00; // Inferred role: enemy id; original member name unknown.
      u8 unknown02;  // Inferred role: enemy level; original member name unknown.
      u8 unknown03;  // Inferred role: enemy pop percent; original member name unknown.
      u8 unknown04;  // Inferred role: enemy num; original member name unknown.
      u8 unknown05;  // Inferred role: field move type; original member name unknown.
      u8 unknown06;  // Inferred role: act type; original member name unknown.
      u8 unknown07;  // Inferred role: type genus; original member name unknown.
      f32 unknown08; // Inferred role: chest height; original member name unknown.
      u8 unknown0c;  // Inferred role: whether the act type is not 3; original member name unknown.
      u8 _0d[0x10 - 0x0d];
    };

    // Inferred role: the two lists of game objects of an entry; original name unknown.
    struct unknown204 {
      unknown204() : unknown10(nullptr), unknown18(nullptr) {}
      unknown204 &operator=(const unknown204 &other) {
        unknown10 = other.unknown10;
        unknown18 = other.unknown18;
        return *this;
      }

      mm::mtl::Vector<gf::GF_OBJ_HANDLE *> *unknown10; // Inferred role: game objects; original member name unknown.
      mm::mtl::Vector<gf::GF_OBJ_HANDLE *> *unknown18; // Inferred role: game objects; original member name unknown.
    };

    // Inferred role: everything of an entry but its ownership of the lists; original name unknown.
    struct unknown205 : unknown203, unknown204 {
      unknown205() : unknown20(0), unknown21(0), unknown24(0.0f) {}

      u8 unknown20; // Inferred role: number of enemies removed as dead; original member name unknown.
      u8 unknown21; // Inferred role: number of defeated enemies; original member name unknown.
      u8 _22[0x24 - 0x22];
      f32 unknown24; // Inferred role: seconds since the pop attempts started, validatePopPos adds the frame time and compares it with 5.0; original member name unknown.
    };

    struct PopEnemyInfo : unknown205 {
      PopEnemyInfo() {}
      ~PopEnemyInfo() { dispose(); }
      void dispose();

      // Inferred helper: number of game objects of this enemy; original name unknown.
      u32 unknown001() const {
        if (unknown10 == nullptr || unknown18 == nullptr) {
          return 0;
        }
        return (unknown10->size() + unknown18->size()) & 0xff;
      }

      // Inferred helper: whether every enemy of this entry is there, removed or defeated; original name unknown. A member, not the comparison written in PopInfo::isPopFinished (0x71005ee5b4):
      // clang then widens the load of the two counters to the game's halfword (59 instructions; 60 with two byte loads).
      bool unknown002() const { return unknown04 == unknown001() + unknown20 + unknown21; }
    };

    PopInfo();
    ~PopInfo() { dispose(); }
    void dispose();
    void create(const CreateInfo &info);
    int getGobInstNum() const;
    // Inferred helper: number of game objects of the four enemies, written out; original name unknown.
    // Repeats the body of getGobInstNum (0x71005ed0ac) on purpose (ruling 8, P4): isGobInstExist (0x71005eecd0), seqWaitToFadeOutOfGobInst (0x71005efcb8), canDepopGobInst (0x71005efd78) and
    // disposeGobInsts (0x71005ef3f4) have the sum as add(e1, e0), add(acc, e2), cmn(acc, e3). The call to getGobInstNum (loop over the index, or over a pointer) inlines with the same instruction
    // counts (isGobInstExist 58, seqWaitToFadeOutOfGobInst 48, canDepopGobInst 87, disposeGobInsts 237) but with add(e0, e1) and cmn(e3, acc) (operand order only); the written-out sum matches all
    // four. getGobInstNum itself and its other callers (validateDisp, removeGobInst, reqForcePopGobInst) match with the loop.
    int unknown001() const { return m_popEnemyInfo[0].unknown001() + m_popEnemyInfo[1].unknown001() + m_popEnemyInfo[2].unknown001() + m_popEnemyInfo[3].unknown001(); }
    bool isPopFinished() const;
    void removeGobInst(gf::GF_OBJ_HANDLE *handle, bool isDead);
    void removeDefeatedNamedEnemyInfo();
    bool hasEneID(u16 eneId, bool flag) const;
    bool hasTypeGenus(u8 genus, bool flag) const;
    void validatePopPos(f32 deltaTime, const GmkEnemyInsts &insts, const IPopXformFinder &finder);
    bool findPopPosRot(mm::Vec3 &position, mm::Vec3 &rotation, gf::GF_OBJ_HANDLE *handle, const PopEnemyInfo &info, const IPopXformFinder &finder);
    void update(const GmkEnemyInsts &insts, const IPopXformFinder &finder);

    bool unknown00; // Inferred role: enemy priority, the bdat flag ene_priority (PopInfo::create 0x71005ed1ac); original member name unknown.
    u8 unknown01;   // Inferred role: pop act type, the bdat value pop_act_type; original member name unknown.
    u8 unknown02;   // Role and original member name unknown.
    u8 _03[0x08 - 0x03];
    PopEnemyInfo m_popEnemyInfo[4]; // Inferred role: enemies; original member name unknown.
  };

  // Inferred role: matched; original type name unknown.
  enum unknown004 {
    unknown004_0 = 1 << 0, // Inferred role: pop condition matched; original name unknown.
    unknown004_1 = 1 << 1, // Inferred role: pop distance condition matched; original name unknown.
    unknown004_2 = 1 << 2, // Inferred role: depop distance condition matched; original name unknown.
  };

  // Inferred helper: sets or clears one bit of the matched condition flags; original name unknown. Shared by the three bits of updatePopDepopCond, which the game
  // writes through single selects (0x71005ef928). Forms tried: `isSet ? (x | flag) : (x & ~flag)` puts the orr before the and (the game computes the and first, as the
  // negated test of the first block of updatePopDepopCond writes it) and an if/else gives branches (47 instructions against 46).
  void unknown001(unknown004 flag, bool isSet) { unknown178 = !isSet ? (unknown178 & ~flag) : (unknown178 | flag); }

  GmkEnemyInsts();
  ~GmkEnemyInsts() { dispose(); }
  bool isPopFinished() const;
  bool isGobInstExist() const;
  void validateDisp(gf::GF_OBJ_HANDLE *handle) const;
  void validateDisp() const;
  bool reqForcePopGobInst(const ForcePopEnemyInfo &info) const;
  bool isQuestDead() const;
  int getGobInstCapa() const;
  gf::GF_OBJ_HANDLE *getGobInst(u32 index) const;
  void update(const UpdateInfo &info);
  void updatePopDepopCond(const UpdateInfo &info);
  void seqUpdatePopDepop(const UpdateInfo &info);
  void seqWaitToFadeOutOfGobInst(const UpdateInfo &info);
  bool canDepopGobInst() const;
  void removeGobInst(gf::GF_OBJ_HANDLE *handle);
  void disposeGobInsts(bool isFadeOut, bool isCheckBattle);
  bool reqClearRepopCounter() const;
  void seqUpdateRepopCounter(const UpdateInfo &info);
  void createGobInsts();
  void create(const CreateInfo &info);
  void createSquad(u16 squadId, u32 memberNum, f32 scale);
  void onEnemyDead(gf::GF_OBJ_HANDLE *handle);
  void dispose();
  void disposeSquad();

  CreateInfo m_createInfo; // Inferred role: create info; original member name unknown.
  BdatInfo m_bdatInfo;     // Inferred role: bdat info; original member name unknown.
  DistHvCond unknown88;    // Inferred role: pop dist; original member name unknown.
  DistHvCond unknown90;    // Inferred role: depop dist; original member name unknown.
  PopInfo m_popInfo;       // Inferred role: pop info; original member name unknown.
  mutable bool unknown140; // Inferred role: display enabled; original member name unknown.
  mutable bool unknown141; // Inferred role: force pop requested; original member name unknown.
  u8 _142[0x144 - 0x142];
  mutable ForcePopEnemyInfo m_forcePopEnemyInfo; // Inferred role: force pop request; original member name unknown.
  u8 _14c[0x150 - 0x14c];
  GmkSquad *m_gmkSquad;    // Inferred role: squad; original member name unknown.
  bool unknown158;         // Inferred role: pop condition flag; original member name unknown.
  bool unknown159;         // Inferred role: pop condition matched; original member name unknown.
  mutable bool unknown15a; // Inferred role: request to clear the repop counter; original member name unknown.
  u8 _15b[0x160 - 0x15b];
  void (GmkEnemyInsts::*unknown160)(const UpdateInfo &info); // Inferred role: seq; original member name unknown.
  f32 unknown170;                                            // Inferred role: repop counter; original member name unknown.
  u8 _174[0x178 - 0x174];
  u64 unknown178;  // Inferred role: matched condition flags; original member name unknown.
  bool unknown180; // Role and original member name unknown.
};

static_assert(sizeof(GmkEnemyInsts::BdatInfo) == 0x50, "");
static_assert(sizeof(GmkEnemyInsts::CreateInfo) == 0x38, "");
static_assert(offsetof(GmkEnemyInsts, m_bdatInfo) == 0x38, "");
static_assert(offsetof(GmkEnemyInsts, unknown88) == 0x88, "");
static_assert(offsetof(GmkEnemyInsts, unknown90) == 0x90, "");
static_assert(sizeof(GmkEnemyInsts::PopInfo::PopEnemyInfo) == 0x28, "");
static_assert(offsetof(GmkEnemyInsts::PopInfo::PopEnemyInfo, unknown10) == 0x10, "");
static_assert(offsetof(GmkEnemyInsts::PopInfo::PopEnemyInfo, unknown18) == 0x18, "");
static_assert(offsetof(GmkEnemyInsts::PopInfo::PopEnemyInfo, unknown24) == 0x24, "");
static_assert(sizeof(GmkEnemyInsts::PopInfo) == 0xa8, "");
static_assert(offsetof(GmkEnemyInsts, m_popInfo) == 0x98, "");
static_assert(offsetof(GmkEnemyInsts, unknown140) == 0x140, "");
static_assert(offsetof(GmkEnemyInsts, unknown141) == 0x141, "");
static_assert(offsetof(GmkEnemyInsts, m_forcePopEnemyInfo) == 0x144, "");
static_assert(offsetof(GmkEnemyInsts, m_gmkSquad) == 0x150, "");
static_assert(offsetof(GmkEnemyInsts, unknown15a) == 0x15a, "");
static_assert(offsetof(GmkEnemyInsts, unknown160) == 0x160, "");
static_assert(offsetof(GmkEnemyInsts, unknown158) == 0x158, "");
static_assert(offsetof(GmkEnemyInsts, unknown170) == 0x170, "");
static_assert(offsetof(GmkEnemyInsts, unknown178) == 0x178, "");
static_assert(offsetof(GmkEnemyInsts, unknown180) == 0x180, "");
static_assert(sizeof(GmkEnemyInsts) == 0x188, "");

class GmkEnemyInsts::IPopXformFinder {
public:
  virtual bool findPosRot(mm::Vec3 &position, mm::Vec3 &rotation, gf::GF_OBJ_HANDLE *handle, const GmkEnemyInsts::PopInfo::PopEnemyInfo &info) const = 0;
  virtual bool isYSnap() const = 0;
  virtual bool onPopGob(gf::GF_OBJ_HANDLE *handle) const = 0;
  virtual void onCreateGobInsts(u32 num) const = 0;
};

class GmkEnemy : public AGmkBase {
public:
  struct BdatInfo {
    BdatInfo() : unknown00(0), unknown02(false), unknown04(0), unknown06(0) {}
    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);

    u16 unknown00;  // Inferred role: target point name; original member name unknown.
    bool unknown02; // Inferred role: pop summon; original member name unknown.
    u16 unknown04;  // Inferred role: display radius; original member name unknown.
    u16 unknown06;  // Inferred role: display height; original member name unknown.
  };

  struct Data {
    f32 unknown00; // Inferred role: random walk radius; original member name unknown. The size of this structure is unknown.
    bool m_ySnap;  // Inferred role: snap the pop position to the ground; named after the game accessor gmk::GmkEnemy::PopXformFinder::isYSnap.
  };

  // Layout evidence: the vtable at 0x11a3688 holds the four virtual functions of GmkEnemyInsts::IPopXformFinder in this order
  // (findPosRot called through slot 0 by PopInfo::findPopPosRot, onPopGob through slot 2 and onCreateGobInsts through slot 3).
  class PopXformFinder : public GmkEnemyInsts::IPopXformFinder {
  public:
    bool findPosRot(mm::Vec3 &position, mm::Vec3 &rotation, gf::GF_OBJ_HANDLE *handle, const GmkEnemyInsts::PopInfo::PopEnemyInfo &info) const override;
    bool isYSnap() const override;
    bool onPopGob(gf::GF_OBJ_HANDLE *handle) const override;
    void onCreateGobInsts(u32 num) const override;

    GmkEnemy *m_gmkEnemy; // Inferred role: owner; original member name unknown.
  };

  static const GmkType GMK_TYPE = GMK_TYPE_ENEMY; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkEnemy() {}
  ~GmkEnemy() override { dispose(); }
  GmkType getGmkType() const override;
  bool isValid() const override;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void update(f32 deltaTime) override;
  void debugDraw() const override;
  IGmkList *getOwnerGmkEnemyList() const;
  bool isPointInsideRandomWalk(const mm::Vec3 &position) const;
  mm::Vec3 &getPositionInRandomWalk(mm::Vec3 &result, f32 angleMin, f32 angleMax, f32 distanceMin, f32 distanceMax) const;
  void onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) override;

  // Inferred names; kept as an exception to the unknown-name rule (AGENTS.md): single-user helpers whose existence only the match proves; rename if a sibling build gives a symbol.
  // For gf::GfRelSmnEnemy::create (1.0.0: 0x7100389990), which keeps a pointer to each value (add x8, x19, #100; add x9, x19, #104). With the members named in place, directly or
  // through a reference to the instances, the pointer of the radius is built from the instances.
  const f32 &getReleaseRadius() const { return m_gmkEnemyInsts.m_createInfo.unknown1c; }
  const f32 &getReleaseHeight() const { return m_gmkEnemyInsts.m_createInfo.unknown20; }
  const Data *getData() const { return static_cast<const Data *>(m_createInfo.unknown08); }

  GmkEnemyInsts m_gmkEnemyInsts; // Inferred role: enemy instances; original member name unknown.
};

static_assert(sizeof(GmkEnemy::PopXformFinder) == 0x10, "");
static_assert(offsetof(GmkEnemy, m_gmkEnemyInsts) == 0x48, "");
static_assert(sizeof(GmkEnemy::BdatInfo) == 0x8, "");
static_assert(sizeof(GmkEnemy) == 0x1d0, "");

class GmkEnemyList : public TGmkList<GmkEnemy, GmkEnemy::BdatInfo, 0x4d454e45, 5, GmkEnemyGob> {
public:
  struct BdatInfo {
    BdatInfo() : unknown00(-1), unknown04(100), unknown05(50), unknown06(10), unknown07(5), unknown08(3) {}

    bool create();

    // Inferred helper: sets the display and release sizes and the repop time of the enemy instances, the sizes of the gimmick info first and these defaults when they are zero; original name unknown.
    // Shared by GmkEnemy::create (0x71005f05d0) and GmkRoutedEnemy::create (0x71005f38c0), which compile to the same code.
    void unknown001(GmkEnemyInsts::CreateInfo &createInfo, const unknown071 &info) const {
      int height = info.unknown06;
      if (height == 0) {
        height = unknown05;
      }
      createInfo.unknown18 = height;
      createInfo.unknown20 = static_cast<f32>(height) + unknown07;
      int radius = info.unknown04;
      if (radius == 0) {
        radius = unknown04;
      }
      createInfo.unknown14 = radius;
      createInfo.unknown1c = static_cast<f32>(radius) + unknown06;
      createInfo.unknown24 = unknown08 * 60.0f;
    }

    int unknown00; // Inferred role: map id; original member name unknown.
    u8 unknown04;  // Inferred role: enemy display radius; original member name unknown.
    u8 unknown05;  // Inferred role: enemy display height; original member name unknown.
    u8 unknown06;  // Inferred role: enemy release radius; original member name unknown.
    u8 unknown07;  // Inferred role: enemy release height; original member name unknown.
    u8 unknown08;  // Inferred role: enemy repop time; original member name unknown.
  };

  explicit GmkEnemyList(u32 updateGmkNumPerFrame);
  ~GmkEnemyList() override { dispose(); }

  const AGmkBase *getInst(u32 index) const override;
  void setUpdateGmkNumPerFrame(u32 num) override;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void update(f32 deltaTime) override;
  bool updateImmediate() override;
  void debugUpdateMmf() override;
  void debugDraw() const override;

protected:
  void createGmk(void *data) override;

public:
  GmkEnemyList::BdatInfo m_bdatInfo; // Inferred role: bdat info; original member name unknown.
  GmkTriggerList unknown240;         // Inferred role: trigger list; original member name unknown.
};

static_assert(sizeof(GmkEnemyList::BdatInfo) == 0xc, "");
static_assert(sizeof(GmkEnemyList) == 0x470, "");

} // namespace gmk
