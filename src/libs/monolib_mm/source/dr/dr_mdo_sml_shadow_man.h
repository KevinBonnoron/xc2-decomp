#pragma once
#include <stddef.h>

#include "dr/dr_res_list_head.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace grlib {
class CGLibUniformEtcUtility;
} // namespace grlib

namespace ml {

class DrMan;
class DrShdDataList;

// Inferred role: header of the shadow data (node count first); original name unknown.
struct unknown002 {
  u32 unknown00; // Inferred role: node count; original member name unknown.
};

// Inferred role: shadow node of the work buffer; original name unknown.
struct unknown960 {
  mm::Vec3 unknown00; // Inferred role: position relative to the view; original member name unknown.
  mm::Vec3 unknown10; // Inferred role: offset relative to the view; original member name unknown.
  u16 unknown20;      // Inferred role: flags; original member name unknown.
  f32 unknown24;      // Inferred role: radius; original member name unknown.
  f32 unknown28;      // Inferred role: offset; original member name unknown.
  f32 unknown2c;      // Inferred role: strength; original member name unknown.
};

static_assert(sizeof(unknown960) == 0x30, "");

class DrMdoSmlShadowObj {
public:
  DrMdoSmlShadowObj(int viewNum, const u8 *data, DrMan *man);
  ~DrMdoSmlShadowObj();
  void renderNode(DrShdDataList *shdList, u32 modelOfs, u32 parmOfs, grlib::CGLibUniformEtcUtility &uniform);

  enum Flag {
    FLAG_UNKNOWN_0 = 1 << 0,
    FLAG_UNKNOWN_14 = 1 << 14,
  };

  DrMdoSmlShadowObj *unknown00; // Inferred role: previous; original member name unknown.
  DrMdoSmlShadowObj *unknown08; // Inferred role: next; original member name unknown.
  const unknown002 *unknown10;  // Inferred role: shadow data; original member name unknown.
  void *unknown18;              // Inferred role: shadow work buffer; original member name unknown.
  unknown960 *unknown20;        // Inferred role: shadow work buffer in use; original member name unknown.
  u16 unknown28;                // Inferred role: flags; original member name unknown.
  s16 unknown2a;                // Inferred role: view number; original member name unknown.
};

static_assert(offsetof(DrMdoSmlShadowObj, unknown08) == 0x08, "");
static_assert(offsetof(DrMdoSmlShadowObj, unknown10) == 0x10, "");
static_assert(offsetof(DrMdoSmlShadowObj, unknown18) == 0x18, "");
static_assert(offsetof(DrMdoSmlShadowObj, unknown20) == 0x20, "");
static_assert(offsetof(DrMdoSmlShadowObj, unknown28) == 0x28, "");
static_assert(offsetof(DrMdoSmlShadowObj, unknown2a) == 0x2a, "");

class DrMdoSmlShadowMan {
public:
  DrMdoSmlShadowMan(DrMan *man);
  ~DrMdoSmlShadowMan();
  void changeViewNum(DrMdoSmlShadowObj *shadow, int viewNum);
  DrMdoSmlShadowObj *createObj(int viewNum, const u8 *data);
  void shadowRender();
  void releaseObj(DrMdoSmlShadowObj *shadow);
  void addObjList(int viewNum);
  void updateList();
  void delObjList();
  bool checkDisp();

  u32 unknown00;                              // Inferred role: unknown, cleared by the constructor; original member name unknown.
  s32 unknown04;                              // Inferred role: view index; original member name unknown.
  DrMan *m_drMan;                             // Inferred role: owner; original member name unknown.
  unknown198<DrMdoSmlShadowObj> unknown10[4]; // Inferred role: object lists per view; original member name unknown.
  unknown198<DrMdoSmlShadowObj> unknown50[2]; // Inferred role: added object lists per buffer; original member name unknown.
  unknown198<DrMdoSmlShadowObj> unknown70;    // Inferred role: object list to delete; original member name unknown.
};

static_assert(offsetof(DrMdoSmlShadowMan, unknown04) == 0x04, "");
static_assert(offsetof(DrMdoSmlShadowMan, m_drMan) == 0x08, "");
static_assert(offsetof(DrMdoSmlShadowMan, unknown10) == 0x10, "");
static_assert(offsetof(DrMdoSmlShadowMan, unknown50) == 0x50, "");
static_assert(offsetof(DrMdoSmlShadowMan, unknown70) == 0x70, "");

} // namespace ml
