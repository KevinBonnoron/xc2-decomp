#pragma once
#include <stddef.h>

#include "gf/data/gf_bdat_wrapper.h"
#include "gf/object/gf_obj_manager.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

class GmkMobGob;
class GmkSquad;

class GmkMobInsts {
public:
  class IPopXformFinder;

  // Inferred role: matched pop and depop conditions; original type name unknown.
  enum unknown002 {
    UNKNOWN002_UNKNOWN_0 = 1 << 0, // Inferred role: pop condition matched; original name unknown.
    UNKNOWN002_UNKNOWN_1 = 1 << 1, // Inferred role: pop distance condition matched; original name unknown.
    UNKNOWN002_UNKNOWN_2 = 1 << 2, // Inferred role: depop distance condition matched; original name unknown.
  };

  struct CreateInfo {
    CreateInfo() : m_aGmkBase(nullptr), unknown08(nullptr), unknown10(-1) {}

    AGmkBase *m_aGmkBase; // Inferred role: owner gimmick; original member name unknown.
    u8 *unknown08;        // Inferred role: bdat; original member name unknown.
    int unknown10;        // Inferred role: bdat id; original member name unknown.
  };

  struct UpdateInfo {
    f32 unknown00;                            // Inferred role: delta time; original member name unknown.
    const mm::Vec3 *unknown08;                // Inferred role: position; original member name unknown.
    const IPopXformFinder *m_iPopXformFinder; // Inferred role: pop xform finder; original member name unknown.
  };

  struct BdatInfo {
    BdatInfo()
        : unknown00(0), unknown02(0), unknown04(0), unknown06(0), unknown08(0), unknown0a(0), unknown0c(0), unknown0e(0), unknown10(0), m_scenarioFlagCond(0, 0),
          m_questFlagCond(static_cast<u16>(0), static_cast<u8>(0), static_cast<u8>(0)), unknown30(), unknown38() {}

    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
    void debugDraw(const AGmkBase &gmk) const;
    bool isPopCommonCondMatched(const AGmkBase &gmk) const;
    bool isMobPopDistCondMatched(const mm::Vec3 &position) const;

    u16 unknown00;                       // Inferred role: condition; original member name unknown.
    u16 unknown02;                       // Inferred role: group; original member name unknown.
    u16 unknown04;                       // Inferred role: squad id; original member name unknown.
    u16 unknown06;                       // Inferred role: motion; original member name unknown.
    u16 unknown08;                       // Inferred role: collision; original member name unknown.
    u16 unknown0a;                       // Inferred role: reaction range; original member name unknown.
    u16 unknown0c;                       // Inferred role: reaction percent; original member name unknown.
    u16 unknown0e;                       // Inferred role: reaction motion; original member name unknown.
    u16 unknown10;                       // Inferred role: battle reaction; original member name unknown.
    ScenarioFlagCond m_scenarioFlagCond; // Inferred role: scenario flag; original member name unknown.
    QuestFlagCond m_questFlagCond;       // Inferred role: quest flag; original member name unknown.
    TimeCond m_timeCond;                 // Inferred role: time cond; original member name unknown.
    DistHvCond unknown30;                // Inferred role: pop dist; original member name unknown.
    DistHvCond unknown38;                // Inferred role: depop dist; original member name unknown.
  };

  struct PopInfo {
    PopInfo()
        : unknown00(100), unknown01(100), unknown02(100), unknown03(100), unknown04(0), unknown08(0), unknown0c(0), unknown0e(0), unknown10(0), unknown12(0), unknown14(0), unknown40(0),
          unknown44(false) {}

    void create(CBdatWrapper bdat, int id);
    void dispose();
    void update(GmkMobInsts &insts, mm::mtl::Vector<gf::GF_OBJ_HANDLE *> &handles, const IPopXformFinder &finder);

    u8 unknown00;                           // Inferred role: scale min; original member name unknown.
    u8 unknown01;                           // Inferred role: scale max; original member name unknown.
    u8 unknown02;                           // Inferred role: motion speed min; original member name unknown.
    u8 unknown03;                           // Inferred role: motion speed max; original member name unknown.
    u16 unknown04;                          // Inferred role: group; original member name unknown.
    u32 unknown08;                          // Inferred role: group member num; original member name unknown.
    u16 unknown0c;                          // Inferred role: motion; original member name unknown.
    u16 unknown0e;                          // Inferred role: mount point; original member name unknown.
    u16 unknown10;                          // Inferred role: mount object; original member name unknown.
    u16 unknown12;                          // Inferred role: mount point 2; original member name unknown.
    u16 unknown14;                          // Inferred role: mount object 2; original member name unknown.
    mm::mtl::FixedVector<u32, 8> unknown18; // Inferred role: mob ids; original member name unknown.
    u32 unknown40;                          // Inferred role: pop num; original member name unknown.
    bool unknown44;                         // Inferred role: has squad; original member name unknown.
  };

  GmkMobInsts();
  ~GmkMobInsts() { dispose(); }
  void validateDisp(gf::GF_OBJ_HANDLE *handle) const;
  void validateDisp() const;
  bool isValid() const;
  bool isPopFinished() const;
  bool isGobInstExist() const;
  bool canPopGobInst(const mm::Vec3 &position) const;
  bool canDepopGobInst(const mm::Vec3 &position) const;
  void removeGobInst(gf::GF_OBJ_HANDLE *handle);
  void update(const UpdateInfo &info);
  void create(const CreateInfo &info);
  void createGobInsts();
  void createSquad(u16 squadId);
  void updatePopDepopCond(const UpdateInfo &info);
  void seqUpdatePopDepop(const UpdateInfo &info);
  void seqWaitToFadeOutOfGobInst(const UpdateInfo &info);
  void disposeGobInsts(bool isFadeOut);
  void dispose();
  void disposeSquad();

  CreateInfo m_createInfo;                                // Inferred role: create info; original member name unknown.
  BdatInfo m_bdatInfo;                                    // Inferred role: bdat info; original member name unknown.
  PopInfo m_popInfo;                                      // Inferred role: pop info; original member name unknown.
  mutable bool unknowna0;                                 // Inferred role: display enabled; original member name unknown.
  mm::mtl::Vector<gf::GF_OBJ_HANDLE *> *unknowna8;        // Inferred role: game object handles; original member name unknown.
  GmkSquad *m_gmkSquad;                                   // Inferred role: squad; original member name unknown.
  u64 unknownb8;                                          // Inferred role: matched condition flags; original member name unknown.
  void (GmkMobInsts::*unknownc0)(const UpdateInfo &info); // Inferred role: seq; original member name unknown.
};

static_assert(sizeof(GmkMobInsts::BdatInfo) == 0x40, "");
static_assert(sizeof(GmkMobInsts::PopInfo) == 0x48, "");
static_assert(offsetof(GmkMobInsts, m_bdatInfo) == 0x18, "");
static_assert(offsetof(GmkMobInsts, m_popInfo) == 0x58, "");
static_assert(offsetof(GmkMobInsts, unknowna0) == 0xa0, "");
static_assert(offsetof(GmkMobInsts, unknowna8) == 0xa8, "");
static_assert(offsetof(GmkMobInsts, m_gmkSquad) == 0xb0, "");
static_assert(offsetof(GmkMobInsts, unknownc0) == 0xc0, "");
static_assert(sizeof(GmkMobInsts) == 0xd0, "");

class GmkMobInsts::IPopXformFinder {
public:
  virtual bool findPosRot(mm::Vec3 &position, mm::Vec3 &rotation) const = 0;
  virtual void onPopGob(gf::GF_OBJ_HANDLE *handle) const = 0;
  virtual void onCreateGobInsts(u32 num) const = 0;
};

class GmkMob : public AGmkBase {
public:
  struct BdatInfo {
    void create(CBdatWrapper, int, const AGmkBase &) {}
  };

  struct Data {
    u8 unknown00; // Inferred role: snap to the ground; original member name unknown. The size of this structure is unknown.
  };

  class PopXformFinder : public GmkMobInsts::IPopXformFinder {
  public:
    bool findPosRot(mm::Vec3 &position, mm::Vec3 &rotation) const override;
    void onPopGob(gf::GF_OBJ_HANDLE *handle) const override;
    void onCreateGobInsts(u32 num) const override;

    GmkMob *m_gmkMob; // Inferred role: owner; original member name unknown.
  };

  static const GmkType GMK_TYPE = GMK_TYPE_MOB; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkMob() {}
  ~GmkMob() override { dispose(); }
  GmkType getGmkType() const override;
  bool isValid() const override;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void update(f32 deltaTime) override;
  void debugDraw() const override;
  void onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) override;

  const Data *getData() const { return static_cast<const Data *>(m_createInfo.unknown08); }

  GmkMobInsts m_gmkMobInsts; // Inferred role: mob instances; original member name unknown.
};

static_assert(offsetof(GmkMob, m_gmkMobInsts) == 0x48, "");
static_assert(sizeof(GmkMob::PopXformFinder) == 0x10, "");
static_assert(sizeof(GmkMob) == 0x118, "");

class GmkMobList : public TGmkList<GmkMob, GmkMob::BdatInfo, 0x424f4d, 2, GmkMobGob> {
public:
  explicit GmkMobList(u32 updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), unknown228(0) {}

protected:
  void onResetUpdateGmkIndex() override;

private:
  u32 unknown228; // Inferred role: update round count; original member name unknown.
};

static_assert(sizeof(GmkMobList) == 0x230, "");

} // namespace gmk
