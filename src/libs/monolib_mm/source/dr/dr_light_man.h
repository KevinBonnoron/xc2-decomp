#pragma once
#include <stddef.h>

#include "dr/dr_res_chank_list.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace ml {

class DrLightObj;
class DrLightObjAmb;
class DrLightObjDir;
class DrLightObjPnt;
class DrMan;
class DrLightObjSpt;
class DrShdLgtMan;

class DrLightMan {
public:
  DrLightMan(DrMan *drMan);
  ~DrLightMan();
  void render();
  void renderDir();
  void renderPnt();
  void renderSpt();
  void renderDebugDir();
  void stockBegin();
  void stockEnd();
  void update();
  void updateAfterPnt();
  void updateAfterSpt();
  void releaseFastLight();
  f32 getSkyLuminance() const;
  void releaseAmbLight(DrLightObjAmb *light);
  void releaseDirLight(DrLightObjDir *light);
  void releaseAllAmbLight();
  void releaseAllDirLight();
  void releaseAllPntLight();
  void releaseAllSptLight();
  void releasePntLight(DrLightObjPnt *light);
  void releaseSptLight(DrLightObjSpt *light);
  DrLightObjAmb *createAmbLight();
  DrLightObjDir *createDirLight();
  DrLightObjPnt *createPntLight();
  DrLightObjSpt *createSptLight();
  void releaseAll();
  DrLightObjPnt *createInstantPntLight();
  DrLightObjSpt *createInstantSptLight();
  void releaseInstantPntLight(DrLightObjPnt *light);
  void releaseInstantSptLight(DrLightObjSpt *light);
  void debugRender();
  void renderDebugPnt();
  void renderDebugSpt();
  void updateAmb();
  void updatePnt();
  void updateSpt();

  DrResChankList<DrLightObj> unknown000;    // Inferred role: ambient light list; original member name unknown.
  DrResChankList<DrLightObj> unknown010;    // Inferred role: directional light list; original member name unknown.
  DrResChankList<DrLightObj> unknown020;    // Inferred role: point light list; original member name unknown.
  DrResChankList<DrLightObj> unknown030;    // Inferred role: spot light list; original member name unknown.
  DrResChankList<DrLightObj> unknown040[2]; // Inferred role: requested ambient lights per buffer; original member name unknown.
  DrResChankList<DrLightObj> unknown060[2]; // Inferred role: requested directional lights per buffer; original member name unknown.
  DrResChankList<DrLightObj> unknown080[2]; // Inferred role: requested point lights per buffer; original member name unknown.
  DrResChankList<DrLightObj> unknown0a0[2]; // Inferred role: requested spot lights per buffer; original member name unknown.
  DrResChankList<DrLightObj> unknown0c0;    // Inferred role: requested instant point lights; original member name unknown.
  DrResChankList<DrLightObj> unknown0d0;    // Inferred role: requested instant spot lights; original member name unknown.
  DrMan *m_drMan;                           // Inferred role: dr man; original member name unknown.
  DrShdLgtMan *m_drShdLgtMan;               // Inferred role: shd light man; original member name unknown.
  DrLightObjAmb *m_drLightObjAmb;           // Inferred role: fast ambient light; original member name unknown.
  DrLightObjDir *m_drLightObjDir;           // Inferred role: fast directional light; original member name unknown.
  s32 unknown100;                           // Inferred role: ambient light count; original member name unknown.
  s32 unknown104;                           // Inferred role: directional light count; original member name unknown.
  s32 unknown108;                           // Inferred role: instant point light count; original member name unknown.
  s32 unknown10c;                           // Inferred role: instant spot light count; original member name unknown.
  u8 _110[0x120 - 0x110];
  mm::Col3 unknown120; // Inferred role: ambient color of the other buffer; original member name unknown.
  mm::Col3 unknown12c; // Inferred role: ambient color; original member name unknown.
  u8 _138[0x140 - 0x138];
  mm::Col3 unknown140; // Inferred role: vector copied into the fog table by DrFogMan::calcTbl; original member name unknown.
  u8 _14c[0x160 - 0x14c];
  f32 unknown160; // Inferred role: sun shadow strength; original member name unknown.
  u8 _164[0x168 - 0x164];
  u32 unknown168;         // Inferred role: stocked dir light count; original member name unknown.
  mm::Col3 unknown16c[3]; // Inferred role: colors of the stocked directional lights; original member name unknown.
  mm::Vec3 unknown190[2]; // Inferred role: view space directions of the stocked directional lights; original member name unknown.
  u8 _1b0[0x1b8 - 0x1b0];
  bool unknown1b8; // Inferred role: sun shadow stock; original member name unknown.
  bool unknown1b9; // Inferred role: sun shadow enable; original member name unknown.
};

static_assert(offsetof(DrLightMan, unknown000) == 0x00, "");
static_assert(offsetof(DrLightMan, unknown020) == 0x20, "");
static_assert(offsetof(DrLightMan, unknown030) == 0x30, "");
static_assert(offsetof(DrLightMan, unknown040) == 0x40, "");
static_assert(offsetof(DrLightMan, unknown080) == 0x80, "");
static_assert(offsetof(DrLightMan, unknown0a0) == 0xa0, "");
static_assert(offsetof(DrLightMan, unknown0c0) == 0xc0, "");
static_assert(offsetof(DrLightMan, unknown0d0) == 0xd0, "");
static_assert(offsetof(DrLightMan, m_drMan) == 0xe0, "");
static_assert(offsetof(DrLightMan, m_drShdLgtMan) == 0xe8, "");
static_assert(offsetof(DrLightMan, m_drLightObjAmb) == 0xf0, "");
static_assert(offsetof(DrLightMan, unknown100) == 0x100, "");
static_assert(offsetof(DrLightMan, unknown108) == 0x108, "");
static_assert(offsetof(DrLightMan, unknown10c) == 0x10c, "");
static_assert(offsetof(DrLightMan, unknown120) == 0x120, "");
static_assert(offsetof(DrLightMan, unknown16c) == 0x16c, "");
static_assert(offsetof(DrLightMan, unknown140) == 0x140, "");
static_assert(offsetof(DrLightMan, unknown12c) == 0x12c, "");
static_assert(offsetof(DrLightMan, unknown160) == 0x160, "");
static_assert(offsetof(DrLightMan, unknown168) == 0x168, "");
static_assert(offsetof(DrLightMan, unknown1b8) == 0x1b8, "");
static_assert(offsetof(DrLightMan, unknown1b9) == 0x1b9, "");

} // namespace ml
