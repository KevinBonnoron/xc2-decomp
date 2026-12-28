#pragma once
#include <stddef.h>

#include "gf/object/gf_obj_manager.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_vec3_na.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

struct CBdatWrapper;

namespace gmk {

class GmkWarpGobCustom;

class GmkWarp : public AGmkBase {
public:
  struct BdatInfo {
    BdatInfo() : unknown00(0), unknown02(10), unknown08(), unknown10() {}
    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
    bool isPopCondMatched(const mm::Vec3 &position) const;
    bool isPopCondCommonMatched() const;
    bool isDepopCondMatched(const mm::Vec3 &position) const;
    void debugDraw(const AGmkBase &gmk) const;

    u16 unknown00;                 // Inferred role: condition; original member name unknown.
    u16 unknown02;                 // Inferred role: name radius; original member name unknown.
    BootedGmkCond m_bootedGmkCond; // Inferred role: booted gmk; original member name unknown.
    DistHvCond unknown08;          // Inferred role: pop dist; original member name unknown.
    DistHvCond unknown10;          // Inferred role: depop dist; original member name unknown.
  };

  // Inferred role: the gimmick data, two warp points; original type name unknown. The layout is flat: validateIconPos (0x71006148a0) computes the address of the second
  // position after it has loaded either rotation (0x710061498c, 0x710061499c), which an array of two points does not give (the rotation of the second one is then reached
  // through that address).
  struct unknown004 {
    mm::Vec3NA unknown00; // Inferred role: position of the first point; original member name unknown.
    f32 unknown0c;        // Inferred role: rotation of the first point; original member name unknown.
    mm::Vec3NA unknown10; // Inferred role: position of the second point; original member name unknown.
    f32 unknown1c;        // Inferred role: rotation of the second point; original member name unknown.
  };

  static const GmkType GMK_TYPE = GMK_TYPE_WARP; // Inferred name; shared by every gimmick class for the TGmkList templates.

  static const u32 POINT_UNKNOWN_2 = 2; // Inferred role: point num; original name unknown.

  GmkWarp();
  ~GmkWarp() override { dispose(); }
  GmkType getGmkType() const override { return GMK_TYPE; }

  // Inferred helper: bdat info of the warp; original name unknown.
  const BdatInfo *unknown002() const { return reinterpret_cast<const BdatInfo *>(m_createInfo.unknown10); }
  // Inferred helper: warp points of the gimmick data, in the order of unknown50; original name unknown.
  const unknown004 *unknown005() const { return static_cast<const unknown004 *>(m_createInfo.unknown08); }

  void create(const CreateInfo &info) override;
  void dispose() override;
  void clearIcons();
  void clearGobInsts();
  void update(f32 deltaTime) override;
  void createIcon(u32 index);
  void disposeIcon(u32 index, bool isFadeOut);
  void debugDraw() const override;
  void debugUpdateMmf() override;
  void validateIconPos();
  void validateDisp() const;
  void reqDeadIcon();
  void reqRecreateIcon();
  void onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) override;
  void onPlayerAccessed(gf::GF_OBJ_HANDLE *handle) override {}

  u8 _48[0x50 - 0x48];
  gf::GF_OBJ_HANDLE *unknown50[POINT_UNKNOWN_2]; // Inferred role: handles; original member name unknown.
  u32 unknown60[POINT_UNKNOWN_2];                // Inferred role: icon handles; original member name unknown.
  DistCond m_distCond;                           // Inferred role: icon dist; original member name unknown.
  bool unknown6c;                                // Inferred role: icon dead; original member name unknown.
  mutable bool unknown6d;                        // Inferred role: disp; original member name unknown.
};

static_assert(sizeof(GmkWarp::unknown004) == 0x20, "");
static_assert(offsetof(GmkWarp::unknown004, unknown0c) == 0xc, "");
static_assert(offsetof(GmkWarp::unknown004, unknown10) == 0x10, "");
static_assert(offsetof(GmkWarp::unknown004, unknown1c) == 0x1c, "");
static_assert(offsetof(GmkWarp, unknown50) == 0x50, "");
static_assert(offsetof(GmkWarp, unknown60) == 0x60, "");
static_assert(offsetof(GmkWarp, m_distCond) == 0x68, "");
static_assert(offsetof(GmkWarp, unknown6c) == 0x6c, "");
static_assert(offsetof(GmkWarp, unknown6d) == 0x6d, "");

static_assert(sizeof(GmkWarp::BdatInfo) == 0x18, "");
static_assert(sizeof(GmkWarp) == 0x70, "");

typedef TGmkList<GmkWarp, GmkWarp::BdatInfo, 0x50524157, 1, GmkWarpGobCustom> GmkWarpList;

} // namespace gmk
