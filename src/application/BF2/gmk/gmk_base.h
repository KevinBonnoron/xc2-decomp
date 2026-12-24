#pragma once
#include <stddef.h>

#include "gf/data/gf_bdat_wrapper.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/rtti.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
}

namespace gmk {

class IGmkList;

// Inferred role: gmk info; original type name unknown.
// Layout evidence: GmkEnemy::create (0x71005f05d0) reads the u16 at 0x04 and 0x06 of the info of an enemy gimmick.
struct unknown071 {
  u16 id;
  u16 unknown02; // Role and original member name unknown.
  u16 unknown04; // Inferred role: display radius of an enemy gimmick; original member name unknown.
  u16 unknown06; // Inferred role: display height of an enemy gimmick; original member name unknown.
};

struct Xform {
  mm::Vec3 unknown00; // Inferred role: position; original member name unknown.
  mm::Vec3 unknown10; // Inferred role: rotation; original member name unknown.
  mm::Vec3 unknown20; // Inferred role: scale; original member name unknown.
  u8 _30[0x40 - 0x30];

  mm::Mat44 &toMatrix(mm::Mat44 &matrix, bool isNoScale) const;
};

static_assert(sizeof(Xform) == 0x40, "");

// Inferred role: gob info; original type name unknown.
struct unknown072 {
  const char *unknown00; // Inferred role: name; original member name unknown.
  u32 unknown08;         // Inferred role: xform index; original member name unknown.
  ShapeType unknown0c;   // Inferred role: shape type; original member name unknown.
};

static_assert(sizeof(unknown072) == 0x10, "");

// Inferred helper: matrix of a debug drawing, the identity moved to a position; original name unknown.
inline void unknown001(mm::Mat44 &matrix, const mm::Vec3 &position) {
  for (int row = 0; row < 3; row++) {
    for (int column = 0; column < 4; column++) {
      matrix.rows[row][column] = row == column ? 1.0f : 0.0f;
    }
  }
  matrix.rows[3][0] = position.x;
  matrix.rows[3][1] = position.y;
  matrix.rows[3][2] = position.z;
  matrix.rows[3][3] = 1.0f;
}

// Inferred helper: sets or clears the target attribute of a game object; original name unknown.
inline void unknown002(gf::GF_OBJ_HANDLE *handle, bool isTargetable) {
  gf::GfObjAcc acc(handle);
  if (acc.isValid()) {
    gf::GfObjSetupGimmick *setup = mm::mtl::dynamicCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(handle)->unknown30);
    if (isTargetable) {
      setup->unknown6c |= gf::OBJ_UNKNOWN_7;
    } else {
      setup->unknown6c &= ~gf::OBJ_UNKNOWN_7;
    }
  }
  gf::GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    if (isTargetable) {
      obj->unknown110 |= gf::OBJ_UNKNOWN_7;
    } else {
      obj->unknown110 &= ~gf::OBJ_UNKNOWN_7;
    }
  }
}

// Inferred helper: places a game object setup at the position and rotation of a transform; original name unknown.
inline void unknown003(gf::GfObjSetup *setup, const Xform *xform) {
  setup->unknown20 = xform->unknown00;
  setup->unknown30 = xform->unknown10;
}

// Inferred helper: rotation of a vector around the Y axis, the debug drawings of the jump and warp points; original name unknown.
inline mm::Vec3 unknown017(mm::Vec3 vector, f32 angle) {
  mm::Mat44 matrix;
  matrix.setRotY(angle);
  mm::Vec3 result;
  result.x = vector.x * matrix.rows[0][0] + vector.y * matrix.rows[1][0] + vector.z * matrix.rows[2][0] + matrix.rows[3][0];
  result.y = vector.x * matrix.rows[0][1] + vector.y * matrix.rows[1][1] + vector.z * matrix.rows[2][1] + matrix.rows[3][1];
  result.z = vector.x * matrix.rows[0][2] + vector.y * matrix.rows[1][2] + vector.z * matrix.rows[2][2] + matrix.rows[3][2];
  return result;
}

// Inferred helper: rotation of a vector by Euler angles, the debug drawings of the door and the salvage locator; original name unknown.
inline mm::Vec3 unknown095(mm::Vec3 vector, mm::Vec3 rotation) {
  mm::Mat44 matrix;
  matrix.setRotXYZ(rotation);
  mm::Vec3 result;
  result.x = vector.x * matrix.rows[0][0] + vector.y * matrix.rows[1][0] + vector.z * matrix.rows[2][0] + matrix.rows[3][0];
  result.y = vector.x * matrix.rows[0][1] + vector.y * matrix.rows[1][1] + vector.z * matrix.rows[2][1] + matrix.rows[3][1];
  result.z = vector.x * matrix.rows[0][2] + vector.y * matrix.rows[1][2] + vector.z * matrix.rows[2][2] + matrix.rows[3][2];
  return result;
}

class AGmkBase {
public:
  struct CreateBaseInfo {
    IGmkList *m_ownerGmkEnemyList; // Inferred role: list; named after the game accessor gmk::GmkEnemy::getOwnerGmkEnemyList.
    const Xform *m_xform;          // Inferred role: xform; original member name unknown.
    const unknown072 *unknown10;   // Inferred role: gob info; original member name unknown.
  };

  struct CreateInfo {
    CreateInfo() : unknown00(0), unknown08(nullptr), unknown10(nullptr), unknown18(-1) {}

    u32 unknown00;               // Inferred role: version; original member name unknown.
    void *unknown08;             // Inferred role: data; original member name unknown.
    const unknown071 *unknown10; // Inferred role: info; original member name unknown.
    int unknown18;               // Inferred role: bdat index; original member name unknown.
  };

  AGmkBase();
  virtual ~AGmkBase() { m_createBaseInfo = CreateBaseInfo(); }
  virtual GmkType getGmkType() const = 0;
  virtual bool isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr && m_createInfo.unknown10 != nullptr; }

  virtual void create(const CreateInfo &info) {
    dispose();
    m_createInfo = info;
  }

  virtual void dispose() {
    m_createInfo.unknown00 = 0;
    m_createInfo.unknown08 = nullptr;
    m_createInfo.unknown10 = nullptr;
  }

  virtual void update(f32 deltaTime);
  virtual void debugDraw() const;
  virtual void onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle);
  virtual void onPlayerAccessed(gf::GF_OBJ_HANDLE *handle) {}
  virtual void debugUpdateMmf() {}

  void disposeBase();
  u8 *getBindedBdatFp() const;

  // Inferred helper: wraps the bdat of the list; original name unknown.
  CBdatWrapper unknown004() const {
    CBdatWrapper bdat = {getBindedBdatFp()};
    return bdat;
  }
  bool canCreateGameEntity() const;
  f32 getYSnapRayLength() const;
  void createBase(const CreateBaseInfo &info);
  void bindToGameObj(gf::GF_OBJ_HANDLE *handle) const;
  void unbindToGameObj(gf::GF_OBJ_HANDLE *handle) const;
  int findBdatRowIndex() const;
  mm::Mat44 &getMatrix(mm::Mat44 &matrix, bool isRotation) const;
  mm::Vec3 &getPositionInShape(mm::Vec3 &position, bool isRandom) const;
  bool isInsideShape(const mm::Vec3 &position, f32 margin) const;
  bool getYSnapPosInShape(mm::Vec3 &position) const;
  bool getPositionAppliedYSnap(mm::Vec3 &result, const mm::Vec3 &position, bool isXformY) const;

  CreateBaseInfo m_createBaseInfo; // Inferred role: base info; original member name unknown.
  CreateInfo m_createInfo;         // Inferred role: create info; original member name unknown.
  alignas(8) u8 _40[0x48 - 0x40];
};

static_assert(offsetof(AGmkBase, m_createBaseInfo) == 0x08, "");
static_assert(offsetof(AGmkBase, m_createInfo) == 0x20, "");
static_assert(sizeof(AGmkBase) == 0x48, "");

} // namespace gmk
