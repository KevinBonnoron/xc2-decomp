#pragma once
#include <stddef.h>

#include "dr/dr_res_chank_list.h"
#include "types.h"

namespace ml {
class DrMdlObj;
class DrMdoSmlShadowMan;
class DrPixlShadowCacheObj;

// Inferred role: mdl type; original type name unknown.
enum unknown037 {
  unknown037_0, // Inferred role: normal; original name unknown.
  unknown037_1, // Inferred role: position; original name unknown.
  unknown037_2, // Inferred role: mpf; original name unknown.
  unknown037_3, // Inferred role: seam; original name unknown.
  unknown037_4, // Inferred role: cloud model; original name unknown.
  unknown037_5, // Inferred role: group; original name unknown.
};

class DrMdlBase : public unknown199<DrMdlBase> {
public:
  // Inferred role: update flag; original type name unknown.
  enum unknown038 {
    unknown038_0 = 1 << 0, // Inferred role: disp; original name unknown.
    unknown038_1 = 1 << 1, // Inferred role: clip; original name unknown.
    unknown038_2 = 1 << 2, // Inferred role: group member; original name unknown.
    unknown038_3 = 1 << 3, // Inferred role: delete call; original name unknown.
    unknown038_5 = 1 << 5, // Inferred role: view state, cleared when a view is removed; original name unknown.
    unknown038_6 = 1 << 6, // Inferred role: view state, cleared when a view is removed; original name unknown.
    unknown038_7 = 1 << 7, // Inferred role: change view num request of the first buffer, cleared by DrMdlMan::updateList; original name unknown.
    unknown038_8 = 1 << 8, // Inferred role: change view num request of the second buffer, cleared by DrMdlMan::updateList; original name unknown.
  };

  // Inferred role: stores of the constructor of the base, inlined in the constructors of the game (no DrMdlBase symbol); original body unknown.
  DrMdlBase(int viewNum) {
    unknown10 = nullptr;
    unknown1a = viewNum;
    m_groups = 0;
    unknown1c = unknown037_0;
    unknown1d = 0;
    unknown08 = nullptr;
    unknown1e = 0;
    m_disp = unknown038_0 | unknown038_1;
  }

  virtual ~DrMdlBase() {}
  virtual void update() = 0;
  virtual void dispOffUpdate();
  virtual void noOffScreenUpdate();
  virtual void resourceInit() = 0;
  virtual void shadowRender();
  virtual bool shadowCacheRender(DrPixlShadowCacheObj &cache);
  virtual void shadowCacheAddRender(int index);
  virtual void shadowCacheOnlyRender();
  virtual void shadowPartsRender(int index);
  virtual void callShadowCacheUpdate(u64 flags);
  virtual void occRender();
  virtual bool cloneMdlObj(DrMdlObj *source);
  virtual void chageShadowObject(DrMdoSmlShadowMan *shadowMan);
  virtual void setDisp(bool isDisp) { m_disp = !isDisp ? m_disp & ~unknown038_0 : m_disp | unknown038_0; }
  virtual void setDeleteCall(int deleteCall) { m_disp |= unknown038_3 << deleteCall; }

  void setClip(bool isClip) {
    if (isClip) {
      m_disp |= unknown038_1;
    } else {
      m_disp &= ~unknown038_1;
    }
  }

  s16 m_groups;  // Inferred role: groups; named after the game accessor ml::ScnObjModelDrSys::getGroups.
  s16 unknown1a; // Inferred role: view num; original member name unknown.
  u8 unknown1c;  // Inferred role: type; original member name unknown.
  u8 unknown1d;  // Inferred role: change view num; original member name unknown.
  u16 unknown1e; // Inferred role: unused, cleared by the constructor; original member name unknown.
  u32 m_disp;    // Inferred role: update flags; named after the game accessor ml::DrMdlBase::setDisp.
};

static_assert(offsetof(DrMdlBase, unknown08) == 0x08, "");
static_assert(offsetof(DrMdlBase, unknown10) == 0x10, "");
static_assert(offsetof(DrMdlBase, m_groups) == 0x18, "");
static_assert(offsetof(DrMdlBase, unknown1a) == 0x1a, "");
static_assert(offsetof(DrMdlBase, unknown1c) == 0x1c, "");
static_assert(offsetof(DrMdlBase, unknown1d) == 0x1d, "");
static_assert(offsetof(DrMdlBase, m_disp) == 0x20, "");

} // namespace ml
