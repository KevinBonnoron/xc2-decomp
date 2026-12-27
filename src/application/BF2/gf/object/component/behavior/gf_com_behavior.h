#pragma once
#include <stddef.h>

#include "framework/memory/allocator.h"
#include "framework/message/message_object.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/plugin/gf_plugin_manager.h"
#include "gf/object/component/gf_component.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace gf {

class GfComEvtAnim;
class Plugin;

enum {
  MSG_UNKNOWN_16777224 = 0x1000008, // Inferred role: msg pc get look point; original name unknown.
  MSG_UNKNOWN_16777228 = 0x100000c, // Inferred role: msg pc field get access type; original name unknown.
  MSG_UNKNOWN_16777229 = 0x100000d, // Inferred role: msg pc field notify action; original name unknown.
  MSG_UNKNOWN_16777286 = 0x1000046, // Inferred role: msg object get velocity; original name unknown.
};

struct MsgPcGetLookPoint : fw::Message {
  MsgPcGetLookPoint() : fw::Message(MSG_UNKNOWN_16777224, 0x40), unknown10(mm::Vec3::zero), unknown20(false) {}

  mm::Vec3 unknown10; // Inferred role: look point; original member name unknown.
  bool unknown20;     // Inferred role: valid; original member name unknown.
};

static_assert(offsetof(MsgPcGetLookPoint, unknown10) == 0x10, "");
static_assert(offsetof(MsgPcGetLookPoint, unknown20) == 0x20, "");

struct MsgObjectGetVelocity : fw::Message {
  MsgObjectGetVelocity() : fw::Message(MSG_UNKNOWN_16777286, 0x40), unknown10(mm::Vec3::zero) {}

  mm::Vec3 unknown10; // Inferred role: velocity; original member name unknown.
};

static_assert(offsetof(MsgObjectGetVelocity, unknown10) == 0x10, "");

struct MsgPcFieldNotifyAction : fw::Message {
  MsgPcFieldNotifyAction(u32 action) : fw::Message(MSG_UNKNOWN_16777229, 0x40), unknown08(action) {}

  u32 unknown08; // Inferred role: action, 0 when the player accesses the object, 1 when the access ends; original member name unknown.
};

static_assert(offsetof(MsgPcFieldNotifyAction, unknown08) == 0x08, "");

struct MsgPcFieldGetAccessType : fw::Message {
  MsgPcFieldGetAccessType() : fw::Message(MSG_UNKNOWN_16777228, 0x40), unknown08(0), unknown0c(true), unknown0d(false) {}

  u32 unknown08;  // Inferred role: access type; original member name unknown.
  bool unknown0c; // Inferred role: access enabled; original member name unknown.
  bool unknown0d; // Inferred role: set for a salvage point; original member name unknown.
};

static_assert(offsetof(MsgPcFieldGetAccessType, unknown08) == 0x08, "");
static_assert(offsetof(MsgPcFieldGetAccessType, unknown0c) == 0x0c, "");
static_assert(offsetof(MsgPcFieldGetAccessType, unknown0d) == 0x0d, "");

class GfComBehavior : public GfComponent {
public:
  static mm::mtl::RTTI m_rtti;
  static const u32 COMPONENT_INDEX = 6;

  GfComBehavior() : m_pluginManager(fw::Allocator::getProcAllocator()) {}

  const mm::mtl::RTTI *getRTTI() const override { return &m_rtti; }
  void changeLayer(u32 oldLayer, u32 newLayer) override {}
  virtual void update(const fw::UpdateInfo &info) = 0;
  virtual void procAnimCallback(GfComAsm *comAsm, const CallBackCache &cache) {}

  void callbackAnim(GfComAsm *comAsm, const CallBackCache &cache);
  void callbackAnimForEvent(GfComEvtAnim *evtAnim, const CallBackCache &cache);
  bool procAsmCallbackCommon(const CallBackCache &cache);

  // Inferred helper: plugin at index when it has the type T; original name unknown.
  // The bound is written `size() > index`: with `index < size()` the inlined constant index leaves the compare with the constant on the left and JumpThreading does not thread
  // the size assert of operator[] away on the non-null edge of the buffer test; FallDamagePlugin::getAttachObj (0x7100578144) has it threaded (`cbnz` to the final load, measured
  // 50/50 with one branch target different).
  template <typename T> T *unknown001(u32 index) const {
    if (m_pluginManager.unknown28.size() > index) {
      Plugin *plugin = m_pluginManager.unknown28[index];
      if (plugin != nullptr) {
        return mm::mtl::dynamicCast<T>(plugin);
      }
    }
    return nullptr;
  }

  // Inferred helper: registers callbackAnim as the "system" callback of the asm component; original name unknown. The setup of GfComBehaviorSalvage (0x710057e86c), GfComBehaviorUI (0x7100580990),
  // GfComBehaviorPc (0x71005646e4) and GfComBehaviorEnemy (0x7100516a3c) all hold these two statements inline, with no call; they match with this one helper.
  void unknown014(GfComAsm *comAsm) {
    comAsm->unknown70[0].unknown00 = "system";
    comAsm->unknown70[0].unknown08.bind<GfComBehavior>(this, &GfComBehavior::callbackAnim);
  }

  PluginManager m_pluginManager; // Inferred role: plugin manager; original member name unknown.
};

static_assert(offsetof(GfComBehavior, m_pluginManager) == 0x10, "");
static_assert(sizeof(GfComBehavior) == 0x98, "");

} // namespace gf
