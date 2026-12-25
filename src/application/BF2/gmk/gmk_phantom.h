#pragma once
#include <stddef.h>

#include "framework/coli/coli_object.h"
#include "fw/fw_coli_check.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

class AGmkBase;
class GmkPhantom;

class GmkDmgPhantomTargetInfo {
public:
  u32 getTargetType() const;
  bool isTargetPlayer() const;

  gf::GF_OBJ_HANDLE *unknown00; // Inferred role: target handle; original member name unknown.
  int unknown08;                // Inferred role: remaining time; original member name unknown.
  f32 unknown0c;                // Role and original member name unknown.
};

static_assert(sizeof(GmkDmgPhantomTargetInfo) == 0x10, "");
static_assert(offsetof(GmkDmgPhantomTargetInfo, unknown08) == 0x8, "");
static_assert(offsetof(GmkDmgPhantomTargetInfo, unknown0c) == 0xc, "");

class GmkDoorPhantomTargetInfo {
public:
  u32 getTargetType() const;

  gf::GF_OBJ_HANDLE *unknown00; // Inferred role: target handle; original member name unknown.
};

static_assert(sizeof(GmkDoorPhantomTargetInfo) == 0x8, "");

typedef mm::mtl::FixedArray<fw::TColiCheckResult<256>, 3> GmkPhantomCheckResults;

class IGmkPhantomEventListener {
public:
  struct OnEnterInfo {
    GmkPhantom *phantom;
    const fw::TColiCheckResult<256> *result;
    int hitIndex;
  };

  struct OnLeaveInfo {
    GmkPhantom *phantom;
  };

  virtual void onEnterPhantom(const OnEnterInfo &info) = 0;
  virtual void onLeavePhantom(const OnLeaveInfo &info) = 0;
};

class GmkPhantom : public mm::mtl::IntrusiveListNode<GmkPhantom>, public fw::ColiUserData {
public:
  enum ShapeType {
    SHAPE_TYPE_UNKNOWN_0 = 0, // Inferred role: none; original name unknown.
    SHAPE_TYPE_UNKNOWN_1 = 1, // Inferred role: sphere; original name unknown.
    SHAPE_TYPE_UNKNOWN_2 = 2, // Inferred role: capsule; original name unknown.
    SHAPE_TYPE_UNKNOWN_3 = 3, // Inferred role: box; original name unknown.
  };

  // Inferred role: the three values of a shape size; original name unknown. A struct and not an f32[3]: the thunk of GmkLandmark::onLeavePhantom (0x7100605e1c)
  // keeps `this` - 0x48 apart from the offset of the list node, which clang only does when byte 0x38 of CreateInfo is a member and not an array element.
  struct unknown002 {
    f32 x;
    f32 y;
    f32 z;
  };

  struct CreateInfo {
    CreateInfo() : unknown00(SHAPE_TYPE_UNKNOWN_0), unknown10(0.0f, 0.0f, 0.0f), unknown20(0.0f, 0.0f, 0.0f), m_iGmkPhantomEventListener(nullptr), unknown48(false) { unknown30 = unknown002(); }

    ShapeType unknown00;                                  // Inferred role: shape type; original member name unknown.
    mm::Vec3 unknown10;                                   // Inferred role: position; original member name unknown.
    mm::Vec3 unknown20;                                   // Inferred role: rotation; original member name unknown.
    unknown002 unknown30;                                 // Inferred role: size; original member name unknown.
    IGmkPhantomEventListener *m_iGmkPhantomEventListener; // Inferred role: listener; original member name unknown.
    bool unknown48;                                       // Inferred role: check party; original member name unknown.
  };

  static mm::mtl::RTTI m_rtti;

  explicit GmkPhantom(const CreateInfo *info = nullptr);
  void create(const CreateInfo &info);
  virtual ~GmkPhantom();
  void dispose();
  void create(const AGmkBase &gmk, IGmkPhantomEventListener *listener, bool isCheckParty);
  void update(const GmkPhantomCheckResults &results);
  const mm::mtl::RTTI *getRTTI() const override { return &m_rtti; }

  // Inferred helper: true when there is no phantom or something is inside it; original name unknown.
  bool unknown001() const { return unknown78 == nullptr || unknown83; }

  CreateInfo m_createInfo;   // Inferred role: create info; original member name unknown.
  const char *unknown70;     // Inferred role: name; original member name unknown.
  fw::ColiObject *unknown78; // Inferred role: phantom; original member name unknown.
  bool unknown80;            // Inferred role: hit; original member name unknown.
  bool unknown81;            // Inferred role: entered; original member name unknown.
  bool unknown82;            // Inferred role: left; original member name unknown.
  bool unknown83;            // Inferred role: inside; original member name unknown.
};

static_assert(sizeof(GmkPhantom::CreateInfo) == 0x50, "");
static_assert(offsetof(GmkPhantom, m_createInfo) == 0x20, "");
static_assert(offsetof(GmkPhantom, unknown70) == 0x70, "");
static_assert(offsetof(GmkPhantom, unknown78) == 0x78, "");
static_assert(offsetof(GmkPhantom, unknown80) == 0x80, "");
static_assert(offsetof(GmkPhantom, unknown83) == 0x83, "");
static_assert(sizeof(GmkPhantom) == 0x90, "");

class GmkPhantomSimple {
public:
  struct CreateInfo {
    CreateInfo() : unknown00(GmkPhantom::SHAPE_TYPE_UNKNOWN_0), unknown10(0.0f, 0.0f, 0.0f), unknown20(0.0f, 0.0f, 0.0f) {
      for (u32 i = 0; i < 3; i++) {
        unknown30[i] = 0.0f;
      }
    }
    void validateByAGmkBase(const AGmkBase &gmk);

    GmkPhantom::ShapeType unknown00; // Inferred role: shape type; original member name unknown.
    mm::Vec3 unknown10;              // Inferred role: position; original member name unknown.
    mm::Vec3 unknown20;              // Inferred role: rotation; original member name unknown.
    f32 unknown30[3];                // Inferred role: size; original member name unknown.
  };

  explicit GmkPhantomSimple(const CreateInfo *info = nullptr);
  virtual ~GmkPhantomSimple() { dispose(); }
  void create(const CreateInfo &info);
  void dispose();

  CreateInfo m_createInfo;   // Inferred role: create info; original member name unknown.
  fw::ColiObject *unknown50; // Inferred role: phantom; original member name unknown.
};

static_assert(sizeof(GmkPhantomSimple::CreateInfo) == 0x40, "");
static_assert(offsetof(GmkPhantomSimple, m_createInfo) == 0x10, "");
static_assert(offsetof(GmkPhantomSimple, unknown50) == 0x50, "");
static_assert(sizeof(GmkPhantomSimple) == 0x60, "");

class GmkPhantomManager : public mm::mtl::PtrSingleton<GmkPhantomManager> {
public:
  void update(f32 deltaTime);
  void addGmkPhantom(GmkPhantom *phantom);
  void removeGmkPhantom(GmkPhantom *phantom);
  GmkPhantomManager();
  ~GmkPhantomManager() override;

  mm::mtl::IntrusiveList<GmkPhantom> unknown08; // Inferred role: phantoms; original member name unknown.
  GmkPhantomCheckResults unknown20;             // Inferred role: results; original member name unknown.
};

static_assert(offsetof(GmkPhantomManager, unknown08) == 0x08, "");
static_assert(offsetof(GmkPhantomManager, unknown20) == 0x20, "");

} // namespace gmk
