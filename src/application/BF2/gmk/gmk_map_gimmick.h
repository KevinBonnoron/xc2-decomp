#pragma once
#include <stddef.h>

#include "gf/field/gf_field_lod.h"
#include "gf/object/gf_obj_manager.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_trigger.h"
#include "types.h"

struct CBdatWrapper;
namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

class GmkMapGimmickGob;

class GmkMapGimmick : public AGmkBase {
public:
  struct BdatInfo {
    BdatInfo() : unknown00(0), unknown02(5), unknown04(0), unknown06(false) {}
    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
    bool isPopCondMatched() const;
    void debugDraw(const AGmkBase &gmk) const;

    u16 unknown00;                 // Inferred role: condition; original member name unknown.
    u16 unknown02;                 // Inferred role: name radius; original member name unknown.
    u16 unknown04;                 // Inferred role: map object id; original member name unknown.
    bool unknown06;                // Inferred role: msg ray; original member name unknown.
    TimeCond m_timeCond;           // Inferred role: time cond; original member name unknown.
    WeatherCond m_weatherCond;     // Inferred role: weather cond; original member name unknown.
    BootedGmkCond m_bootedGmkCond; // Inferred role: booted gmk; original member name unknown.
  };

  static const GmkType GMK_TYPE = GMK_TYPE_MAP_GIMMICK; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkMapGimmick();
  ~GmkMapGimmick() override { dispose(); }
  GmkType getGmkType() const override;
  int getGameFlagId() const;
  bool isNotSolved() const;
  void setSolved() const;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void createGobInst();
  void disposeGobInst();
  bool validateEffectWithoutLodControl(int lodId, bool isDisp) const;
  void update(f32 deltaTime) override;
  void debugDraw() const override;
  void onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) override;
  void onPlayerAccessed(gf::GF_OBJ_HANDLE *handle) override;
  void seqInit(f32 deltaTime);
  void seqUpdate(f32 deltaTime);
  void validateLodState() const;
  bool canPopGobInst() const;
  bool canDepopGobInst() const;

  const BdatInfo *getBdatInfo() const { return reinterpret_cast<const BdatInfo *>(m_createInfo.unknown10); }

  f32 unknown48;                         // Inferred role: pop distance squared; original member name unknown.
  void (GmkMapGimmick::*unknown50)(f32); // Inferred role: sequence; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown60;          // Inferred role: gob instance handle; original member name unknown.
  bool unknown68;                        // Inferred role: message ray clear; original member name unknown.
  u8 _69[0x70 - 0x69];
  // Mutable: the const validateEffectWithoutLodControl (0x710060ea98) calls GfFieldLodEffect::createAsset and createInst on it.
  mutable gf::GfFieldLodEffect m_fieldLodEffect; // Inferred role: lod effect; original member name unknown.
  bool unknowna8;                                // Inferred role: pop condition flag; original member name unknown.
  bool unknowna9;                                // Inferred role: pop condition matched; original member name unknown.
  u8 _aa[0xb0 - 0xaa];
};

static_assert(sizeof(GmkMapGimmick::BdatInfo) == 0x30, "");
static_assert(offsetof(GmkMapGimmick, unknown48) == 0x48, "");
static_assert(offsetof(GmkMapGimmick, unknown50) == 0x50, "");
static_assert(offsetof(GmkMapGimmick, unknown60) == 0x60, "");
static_assert(offsetof(GmkMapGimmick, m_fieldLodEffect) == 0x70, "");
static_assert(offsetof(GmkMapGimmick, unknowna8) == 0xa8, "");
static_assert(offsetof(GmkMapGimmick, unknowna9) == 0xa9, "");
static_assert(sizeof(GmkMapGimmick) == 0xb0, "");

class GmkMapGimmickList : public TGmkList<GmkMapGimmick, GmkMapGimmick::BdatInfo, 0x4750414d, 2, GmkMapGimmickGob> {
public:
  explicit GmkMapGimmickList(u32 updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), unknown230(0xffffffff) {}
  ~GmkMapGimmickList() override { dispose(); }

  const AGmkBase *getInst(u32 index) const override;
  void setUpdateGmkNumPerFrame(u32 num) override;
  void dispose() override;
  void update(f32 deltaTime) override;
  bool updateImmediate() override;
  void debugUpdateMmf() override;
  void debugDraw() const override;

protected:
  void createGmk(void *data) override;

private:
  GmkTriggerList unknown230; // Inferred role: trigger list; original member name unknown.
};

static_assert(sizeof(GmkMapGimmickList) == 0x460, "");

} // namespace gmk
