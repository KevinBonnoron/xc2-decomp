#pragma once
#include <stddef.h>

#include "framework/anim/anim_col_pose_modifier.h"
#include "framework/coli/coli_object.h"
#include "framework/message/message_object.h"
#include "framework/reference_frame.h"
#include "gf/object/component/gf_component.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace gf {

struct GF_OBJ_HANDLE;

enum {
  MSG_OBJECT_COLI_UNKNOWN_16777276 = 0x100003c, // Inferred role: msg object coli enter; original name unknown.
  MSG_OBJECT_COLI_UNKNOWN_16777277 = 0x100003d, // Inferred role: msg object coli leave; original name unknown.
  MSG_OBJECT_COLI_UNKNOWN_16777278 = 0x100003e, // Inferred role: msg object coli contact; original name unknown.
};

// Inferred role: object collision enter message; original type name unknown.
struct unknown095 : fw::Message {
  unknown095() : fw::Message(MSG_OBJECT_COLI_UNKNOWN_16777276, 0x40), m_GF_OBJ_HANDLE(reinterpret_cast<GF_OBJ_HANDLE *>(-1)), unknown10(nullptr) {}

  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE;                     // Inferred role: handle; original member name unknown.
  const fw::IColiEventListener::EnterInfo *unknown10; // Inferred role: info; original member name unknown.
};

// Inferred role: object collision leave message; original type name unknown.
struct unknown096 : fw::Message {
  unknown096() : fw::Message(MSG_OBJECT_COLI_UNKNOWN_16777277, 0x40), m_GF_OBJ_HANDLE(reinterpret_cast<GF_OBJ_HANDLE *>(-1)), unknown10(nullptr) {}

  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE;                     // Inferred role: handle; original member name unknown.
  const fw::IColiEventListener::LeaveInfo *unknown10; // Inferred role: info; original member name unknown.
};

// Inferred role: object collision contact message; original type name unknown.
struct unknown097 : fw::Message {
  unknown097() : fw::Message(MSG_OBJECT_COLI_UNKNOWN_16777278, 0x40), m_GF_OBJ_HANDLE(reinterpret_cast<GF_OBJ_HANDLE *>(-1)), unknown10(nullptr) {}

  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE;                     // Inferred role: handle; original member name unknown.
  const fw::IColiEventListener::EnterInfo *unknown10; // Inferred role: info; original member name unknown.
};

static_assert(offsetof(unknown095, m_GF_OBJ_HANDLE) == 0x08, "");
static_assert(offsetof(unknown095, unknown10) == 0x10, "");

class GfComCollider : public GfComponent, public fw::IColiEventListener {
public:
  static mm::mtl::RTTI m_rtti;
  static const u32 COMPONENT_INDEX = 4;

  class UserData : public fw::ColiUserData {
  public:
    static mm::mtl::RTTI m_rtti;

    UserData() : m_comCollider(nullptr) {}
    const mm::mtl::RTTI *getRTTI() const override;

    GfComCollider *m_comCollider; // Inferred role: owner; original member name unknown.
  };

  struct SetupInfo {}; // createComponent (0x710058e1cc) passes an instance to setup.

  GfComCollider();
  ~GfComCollider() override;
  void setup(const SetupInfo &info);
  void cleanup();
  void createColiCharacter(u32 index, const fw::ColiCharacterInfo &info, mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame);
  template <typename Info, typename Creator> void createColi(const Creator &creator, u32 index, const Info &info, mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame);
  void createColiMoveCharacter(u32 index, const fw::ColiCharacterInfo &info, mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame);
  // Inferred role: move character without a reference frame; original name unknown.
  void unknown019(u32 index, const fw::ColiCharacterInfo &info) { createColiMoveCharacter(index, info, nullptr); }
  void createColiPhantom(u32 index, const fw::ColiPhantomInfo &info, mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame);
  void enter(const EnterInfo &info) override;
  void leave(const LeaveInfo &info) override;
  void contact(const EnterInfo &info) override;
  const mm::mtl::RTTI *getRTTI() const override;
  void changeLayer(u32 oldLayer, u32 newLayer) override;

  // Inferred helper: first collision object; original name unknown. Users: DeadColCheckPlugin::testDead (1.0.0: 0x7100577a64), StateUtil::reflectionAdsorption (0x710057254c) and
  // GfComBehaviorPc::warpBattle (0x7100567b5c) and warpExternal (0x7100567dbc). Taking the component keeps the game's null test of the caller's getComponent<GfComCollider>(), see
  // UpdatableObject::getComponent.
  fw::ColiObject *unknown001() const { return unknown18[0]; }
  // Inferred role: the first collision object as a moving one, nullptr without one; original name unknown.
  fw::ColiMoveObject *unknown002() const {
    fw::ColiObject *coli = unknown18[0];
    if (coli != nullptr) {
      return mm::mtl::dynamicCast<fw::ColiMoveObject>(coli);
    }
    return nullptr;
  }

  mm::mtl::Vector<fw::ColiObject *> unknown18;   // Inferred role: colis; original member name unknown.
  UserData m_userData;                           // Inferred role: user data; original member name unknown.
  fw::AnimColPoseModifier m_animColPoseModifier; // Inferred role: pose modifier; original member name unknown.
};

static_assert(offsetof(GfComCollider, unknown18) == 0x18, "");
static_assert(offsetof(GfComCollider, m_userData) == 0x40, "");
static_assert(offsetof(GfComCollider, m_animColPoseModifier) == 0x50, "");

} // namespace gf
