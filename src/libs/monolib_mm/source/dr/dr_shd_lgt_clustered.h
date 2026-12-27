#pragma once
#include <stddef.h>

#include "dr/dr_res_fetch.h"
#include "dr/dr_shd_lgt_dynamic.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace grlib {
class CGLibTexture;
} // namespace grlib

namespace mm {
struct Vec2;
struct Vec3;
} // namespace mm

namespace ml {
class DrMan;

class DrShdLgtClustered : public DrShdLgtDynamic {
public:
  // Inferred role: cluster setting; original type name unknown.
  struct unknown001 {
    s32 unknown00; // Inferred role: div x; original member name unknown.
    s32 unknown04; // Inferred role: div y; original member name unknown.
    s32 unknown08; // Inferred role: div z; original member name unknown.
    s32 unknown0c; // Inferred role: light list entries per cluster; original member name unknown.
    s32 unknown10; // Inferred role: maximum light count; original member name unknown.
  };

  // Inferred role: view info; original type name unknown.
  struct unknown002 {
    grlib::CGLibDblUniformBlock unknown00;  // Inferred role: pnt light; original member name unknown.
    grlib::CGLibDblUniformBlock unknown38;  // Inferred role: spt light; original member name unknown.
    grlib::CGLibDblUniformBlock unknown70;  // Inferred role: pointer list; original member name unknown.
    grlib::CGLibDblUniformBlock unknowna8;  // Inferred role: light list; original member name unknown.
    grlib::CGLibDblUniformBlock unknowne0;  // Inferred role: cluster uniform; original member name unknown.
    grlib::CGLibDblUniformBlock unknown118; // Inferred role: param; original member name unknown.
    s32 unknown150;                         // Inferred role: pnt light count; original member name unknown.
    s32 unknown154;                         // Inferred role: spt light count; original member name unknown.
    s32 unknown158;                         // Inferred role: light list count; original member name unknown.
    f32 unknown15c;                         // Inferred role: first depth slice distance magnitude, set to 5.0f by addViewInfo; original member name unknown.
    f32 unknown160;                         // Inferred role: depth slice ratio, set to 1.36f by addViewInfo; original member name unknown.
    u8 _164[0x168 - 0x164];
    f32 *unknown168; // Inferred role: depth slice table; original member name unknown.
    u8 _170[0x188 - 0x170];
    u8 *m_lightListData; // Inferred role: light list data; named after the game accessor ml::DrShdLgtClustered::getLightListData.
  };

  // Inferred role: pnt light entry of the light buffer; original type name unknown.
  struct unknown003 {
    f32 unknown00;        // Inferred role: color r; original member name unknown.
    f32 unknown04;        // Inferred role: color g; original member name unknown.
    f32 unknown08;        // Inferred role: color b; original member name unknown.
    f32 unknown0c;        // Inferred role: spot param 0; original member name unknown.
    mm::Vec3NA unknown10; // Inferred role: view position; original member name unknown.
    f32 unknown1c;        // Inferred role: size; original member name unknown.
    f32 unknown20;        // Inferred role: reciprocal size factor; original member name unknown.
    f32 unknown24;        // Inferred role: cleared; original member name unknown.
    f32 unknown28;        // Inferred role: spot param 1; original member name unknown.
    f32 unknown2c;        // Inferred role: intensity; original member name unknown.
  };

  // Inferred role: cluster parameter block of the shaders; original type name unknown.
  struct unknown004 {
    s32 unknown00;      // Inferred role: cluster width; original member name unknown.
    s32 unknown04;      // Inferred role: cluster height; original member name unknown.
    s32 unknown08;      // Inferred role: screen width; original member name unknown.
    s32 unknown0c;      // Inferred role: screen height; original member name unknown.
    s32 unknown10;      // Inferred role: div x; original member name unknown.
    s32 unknown14;      // Inferred role: div y; original member name unknown.
    s32 unknown18;      // Inferred role: div z; original member name unknown.
    s32 unknown1c;      // Inferred role: cleared; original member name unknown.
    mm::Vec4 unknown20; // Inferred role: depth slice parameters: negated log of the first slice, reciprocal log of the ratio, last slice and light list count; original member name unknown.
  };

  // Inferred role: spt light entry of the light buffer; original type name unknown.
  struct unknown005 {
    f32 unknown00;        // Inferred role: color r; original member name unknown.
    f32 unknown04;        // Inferred role: color g; original member name unknown.
    f32 unknown08;        // Inferred role: color b; original member name unknown.
    f32 unknown0c;        // Inferred role: light value; original member name unknown.
    mm::Vec3NA unknown10; // Inferred role: view position; original member name unknown.
    f32 unknown1c;        // Inferred role: size; original member name unknown.
    f32 unknown20;        // Inferred role: cosine of the half angle; original member name unknown.
    f32 unknown24;        // Inferred role: reciprocal of the cosine difference; original member name unknown.
    f32 unknown28;        // Inferred role: spot param 1; original member name unknown.
    f32 unknown2c;        // Inferred role: color intensity; original member name unknown.
    mm::Vec3NA unknown30; // Inferred role: view direction; original member name unknown.
    f32 unknown3c;        // Inferred role: reciprocal size; original member name unknown.
  };

  // Inferred role: entry of the pointer list of a cluster; original type name unknown.
  struct unknown006 {
    u32 unknown00; // Inferred role: first light list entry; original member name unknown.
    u32 unknown04; // Inferred role: light counts, pnt in the low half and spt in the high half; original member name unknown.
    // With a named member, an array member or a helper in place of this operator, updateCluster has 1021 to 1023 instructions against 1019.
    u32 operator[](u32 index) const { return (&unknown00)[index]; }
  };

  // Inferred role: node of the light list of a cluster; original type name unknown.
  struct unknown008 {
    unknown008 *unknown00; // Inferred role: next node; original member name unknown.
    u16 unknown08;         // Inferred role: light index; original member name unknown.
  };

  // Inferred role: layout of the light uniform block filled by render (unknowne0 of the view info); original type name unknown. Evidence: the stores of
  // DrShdLgtClustered::render (0x71008926a4).
  struct unknown009 {
    f32 unknown00[16];
    f32 unknown40[4];
    f32 unknown50;
    f32 unknown54;
    f32 unknown58;
    f32 unknown5c;
    f32 unknown60;
    f32 unknown64;
    f32 unknown68;
    f32 unknown6c;
    f32 unknown70;
    f32 unknown74;
    f32 unknown78;
    f32 unknown7c;
    f32 unknown80;
    f32 unknown84;
    f32 unknown88;
    f32 unknown8c;
    f32 unknown90[16];
    f32 unknownd0[8];
    f32 unknownf0[8];
    f32 unknown110[4];
    f32 unknown120[4];
    f32 unknown130[4];
    f32 unknown140[8];
    f32 unknown160[24];
    f32 unknown1c0[4];
  };

  DrShdLgtClustered(DrMan *drMan, bool isLowResolution);
  ~DrShdLgtClustered() override;
  void createWork();
  void createPlaneEquation(mm::Vec3 &result, const mm::Vec3 &first, const mm::Vec3 &second);
  bool planeVsCone(const mm::Vec3 &first, const mm::Vec3 &normal, const mm::Vec3 &second, const mm::Vec3 &direction, f32 range, f32 angle) const;
  const unknown001 *getClusterSetting(u32 cate) const;
  void updateCluster();
  void calcBoundingOnGrid(int &xMin, int &xMax, int &yMin, int &yMax, int &zMin, int &zMax, const mm::Vec3 &position, float range);

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Forms tried without it in stockPntList (0x71008919ac): `a0 ? a4 : 2.0f`, `!a0 ? 2.0f : a4`, `a0 == false ? ...`, if/else, `intensity = 2.0f; if (a0) intensity = a4;`,
  // `(a0 & 0xff) != 0 ? ...` and a u8 flag; all give `fcsel s0, s1, s0, eq` where the game has `fcsel s0, s0, s1, ne`.
  static f32 selectIntensity(bool enable, f32 intensity) { return enable ? intensity : 2.0f; }
  void stockBegin() override;
  void stockEnd() override;
  void update() override;
  void addViewInfo(int cate) override;
  void delViewInfo(int cate) override;
  void stockPntList(DrLightObjPnt *light) override;
  void stockSptList(DrLightObjSpt *light) override;
  void setPntLightUniformBlock(u32 cate, u32 index);
  void setSptLightUniformBlock(u32 cate, u32 index);
  void setPointerListUniformBlock(u32 cate, u32 index);
  void setLightListUniformBlock(u32 cate, u32 index);
  void setParamUniformBlock(u32 cate, u32 index);
  void setPntLightStorageBuffer(u32 cate, u32 index);
  void setSptLightStorageBuffer(u32 cate, u32 index);
  void setPointerListStorageBuffer(u32 cate, u32 index);
  void setLightListStorageBuffer(u32 cate, u32 index);
  void setParamStorageBuffer(u32 cate, u32 index);
  grlib::CGLibTexture *getLightListTexture(u32 cate) const;
  void beginLightList();
  void setLightListData(u32 index, int data);
  u8 getLightListData(u32 index);
  void endLightList();
  bool isSameLightList(const u32 &first, u32 second, u32 total);
  void render(DrShdLgtMan *shdLgtMan, DrLightMan *lightMan) override;
  void debugRender() override;
  void ssboBiteSwap();
  void convertToViewProj(mm::Vec3 &result, const mm::Vec2 &position);

  static const unknown001 c_ClusterSettings[4]; // Name from the game symbol _ZN2ml17DrShdLgtClustered17c_ClusterSettingsE; also in torna and xc1de.

  DrMan *m_drMan;          // Inferred role: dr man; original member name unknown.
  bool unknown18;          // Inferred role: is low resolution; original member name unknown.
  unknown002 unknown20[4]; // Inferred role: view infos; original member name unknown.
  void *unknown660;        // Inferred role: allocated cluster work; original member name unknown.
  u32 unknown668;          // Inferred role: remaining size of the pnt light buffer; original member name unknown.
  u32 unknown66c;          // Inferred role: remaining size of the spt light buffer; original member name unknown.
  void *unknown670;        // Inferred role: pnt light buffer position; original member name unknown.
  void *unknown678;        // Inferred role: spt light buffer position; original member name unknown.
  unknown008 **unknown680; // Inferred role: pnt light list of each cluster; original member name unknown.
  unknown008 **unknown688; // Inferred role: spt light list of each cluster; original member name unknown.
  u32 unknown690;          // Inferred role: light list node count; original member name unknown.
  u32 unknown694;          // Inferred role: light list node maximum; original member name unknown.
  unknown008 *unknown698;  // Inferred role: light list nodes; original member name unknown.
  DrResFetch m_drResFetch; // Inferred role: light vertex fetch; original member name unknown.
};

static_assert(sizeof(DrShdLgtClustered::unknown001) == 0x14, "");
static_assert(sizeof(DrShdLgtClustered::unknown004) == 0x30, "");
static_assert(sizeof(DrShdLgtClustered::unknown005) == 0x40, "");
static_assert(sizeof(DrShdLgtClustered::unknown009) == 0x1d0, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, unknown15c) == 0x15c, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, unknown160) == 0x160, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, unknown168) == 0x168, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, unknown150) == 0x150, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, unknown158) == 0x158, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, m_lightListData) == 0x188, "");
static_assert(offsetof(DrShdLgtClustered::unknown002, unknown154) == 0x154, "");
static_assert(sizeof(DrShdLgtClustered::unknown002) == 0x190, "");
static_assert(offsetof(DrShdLgtClustered, m_drMan) == 0x10, "");
static_assert(offsetof(DrShdLgtClustered, unknown18) == 0x18, "");
static_assert(offsetof(DrShdLgtClustered, unknown20) == 0x20, "");
static_assert(offsetof(DrShdLgtClustered, unknown660) == 0x660, "");
static_assert(offsetof(DrShdLgtClustered, unknown698) == 0x698, "");
static_assert(offsetof(DrShdLgtClustered, m_drResFetch) == 0x6a0, "");
static_assert(sizeof(DrShdLgtClustered) == 0x6b0, "");

} // namespace ml
