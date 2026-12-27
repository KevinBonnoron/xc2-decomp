#pragma once
#include <stddef.h>

#include "gf/data/gf_bdat_wrapper.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_vec3_na.h"
#include "types.h"

namespace mm {
struct Col4;
struct Vec3;
} // namespace mm

namespace gmk {

class GmkRouteGob;
class GmkRoutePoint;
class GmkRoutePointGobCustom;

class GmkRoute : public AGmkBase {
public:
  struct BdatInfo {
    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
  };

  struct Data {
    u32 unknown00; // Inferred role: first point index; original member name unknown.
    u32 unknown04; // Inferred role: end point index; original member name unknown.
    f32 unknown08; // Inferred role: curve radius; original member name unknown.
    u32 unknown0c; // Inferred role: flags; original member name unknown.
    s8 unknown10;  // Inferred role: width side; original member name unknown.
  };

  static const u32 FLAG_UNKNOWN_0 = 1 << 0; // Inferred role: flag closed; original name unknown.
  static const u32 FLAG_UNKNOWN_1 = 1 << 1; // Inferred role: flag forward; original name unknown.
  static const u32 FLAG_UNKNOWN_2 = 1 << 2; // Inferred role: flag reverse; original name unknown.
  static const u32 FLAG_UNKNOWN_3 = 1 << 3; // Inferred role: the routed enemies stop at the end of the route; original name unknown.

  static const GmkType GMK_TYPE = GMK_TYPE_ROUTE; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkRoute();
  ~GmkRoute() override { GmkRoute::dispose(); }
  GmkType getGmkType() const override;
  bool isValid() const override;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void debugDraw() const override;
  void debugUpdateMmf() override;
  virtual const IGmkList *getBindedRoutePointList() const;

  u32 getRoutePointNum() const;
  bool isClosed() const;
  const GmkRoutePoint *getRoutePoint(u32 index) const;
  bool getRoutePointPos(mm::Vec3 &position, u32 index) const;
  bool getNearestPos(mm::Vec3 &nearestPos, const mm::Vec3 &position) const;
  void debugDraw(bool isSelected) const;
  void debugDrawRoute(const mm::Col4 &color) const;

  const Data *getData() const { return static_cast<const Data *>(m_createInfo.unknown08); }

  u8 _48[0x50 - 0x48];
};

static_assert(offsetof(GmkRoute::Data, unknown10) == 0x10, "");
static_assert(sizeof(GmkRoute) == 0x50, "");

typedef TGmkList<GmkRoute, GmkRoute::BdatInfo, 0x56525543, 5, GmkRouteGob> GmkRouteList;

class GmkRoutePoint : public AGmkBase {
public:
  struct BdatInfo {
    void create(CBdatWrapper, int, const AGmkBase &) {}
  };

  // Layout evidence: gf::enemy::StateFieldWalk::seqUpdateMove (0x7100510114) reads the members at 0x1c, 0x20, 0x24 and 0x28.
  struct Data {
    // Evidence for the unaligned type: debugDrawRoute (0x71006061a4) copies it with three word loads; an aligned Vec3 gives one 64-bit load.
    mm::Vec3NA unknown00; // Inferred role: position; original member name unknown.
    f32 unknown0c;        // Role and original member name unknown.
    f32 unknown10;        // Inferred role: side x; original member name unknown.
    f32 unknown14;        // Inferred role: side y; original member name unknown.
    f32 unknown18;        // Inferred role: side z; original member name unknown.
    u32 unknown1c;        // Inferred role: flags; original member name unknown.
    f32 unknown20;        // Role and original member name unknown.
    f32 unknown24;        // Role and original member name unknown.
    u8 unknown28;         // Role and original member name unknown.
  };

  static const u32 FLAG_UNKNOWN_0 = 1 << 0; // Inferred role: flag line; original name unknown.
  static const u32 FLAG_UNKNOWN_1 = 1 << 1;
  static const u32 FLAG_UNKNOWN_2 = 1 << 2;

  static const GmkType GMK_TYPE = GMK_TYPE_ROUTE_POINT; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkRoutePoint() : unknown48(nullptr) {}
  ~GmkRoutePoint() override { dispose(); }
  GmkType getGmkType() const override { return GMK_TYPE; }
  bool isValid() const override { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }
  void create(const CreateInfo &info) override;
  void dispose() override;
  void debugDraw() const override;
  void debugUpdateMmf() override;

  Data *getData() { return static_cast<Data *>(m_createInfo.unknown08); }
  const Data *getData() const { return static_cast<const Data *>(m_createInfo.unknown08); }

  void *unknown48; // Inferred role: cleared by the constructor; original member name unknown.
};

static_assert(offsetof(GmkRoutePoint::Data, unknown1c) == 0x1c, "");
static_assert(offsetof(GmkRoutePoint::Data, unknown20) == 0x20, "");
static_assert(offsetof(GmkRoutePoint::Data, unknown24) == 0x24, "");
static_assert(offsetof(GmkRoutePoint::Data, unknown28) == 0x28, "");
static_assert(sizeof(GmkRoutePoint) == 0x50, "");

class GmkRoutePointList : public TGmkList<GmkRoutePoint, GmkRoutePoint::BdatInfo, 0x54505443, 2, GmkRoutePointGobCustom> {
public:
  explicit GmkRoutePointList(u32 updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame) {}

protected:
  void createGmk(void *data) override;
};

} // namespace gmk
