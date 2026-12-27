#include "gf/object/component/pc/plugin/gf_pc_fall_damage_plugin.h"

#include <math.h>

#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/plugin/gf_pc_attach_plugin.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/unique_ptr.h"

namespace gf {
namespace pc {

FallDamagePlugin::FallDamagePlugin() : m_comPropertyPc(nullptr), unknown18(0.0f), unknown1c(false), m_GF_OBJ_HANDLE(unknown020) {}

FallDamagePlugin::~FallDamagePlugin() {}

bool FallDamagePlugin::setup(GfComBehaviorPc &behavior) {
  m_comPropertyPc = behavior.unknown08->getComponent<GfComPropertyPc>();
  return true;
}

void FallDamagePlugin::cleanup(GfComBehaviorPc &) {}

void FallDamagePlugin::onActivate() {
  unknown18 = m_comPropertyPc->unknown160.unknown00.y;
  m_GF_OBJ_HANDLE = getAttachObj();
}

void FallDamagePlugin::cacheMaxHeight(bool isReset) {
  GfComPropertyPc *property = m_comPropertyPc;
  if (isReset || property->unknown160.unknown00.y > unknown18) {
    unknown18 = property->unknown160.unknown00.y;
  }
  m_GF_OBJ_HANDLE = getAttachObj();
}

void FallDamagePlugin::onDeactivate() {
  if (!unknown1c && (m_GF_OBJ_HANDLE == unknown020 || getAttachObj() != m_GF_OBJ_HANDLE)) {
    GfComPropertyPc *property = m_comPropertyPc;
    f32 height = unknown18 - property->unknown160.unknown00.y + 1.0f;
    f32 ratio = mm::clamp(floorf(height / 10.0f) * 0.2f, 0.0f, 1.0f);
    GfStatusProperty *status = property->unknown10.get();
    u32 damage = static_cast<u32>(static_cast<f32>(status->unknown0c) * ratio);
    bool isDisable = property->unknown30.get() != nullptr && property->unknown30.get()->disableFallDead;
    // 0x7100577ff8 (83 instructions): the game extracts the two flag bits with `and #0x400; lsr #10` and `and #2; lsr #1` (not ubfx) and keeps the branch on damage >= hp;
    // that only comes from the two bool locals read inside the `if` and the `(pad && !disable) || battle` order (measured: without the locals tst/cset, ubfx with u32 locals,
    // `(!disable && pad)` swaps the two ands). The fall height is stored as a float at 0x34 of MsgObjectDamage (str s0, [sp, #52]).
    if (damage >= status->unknown10) {
      bool isPad = property->unknown110.unknown111_2;
      bool isBattle = property->unknown110.unknown110_1;
      if (!((isPad && !isDisable) || isBattle)) {
        damage = status->unknown10 - 1;
      }
    }
    if (damage != 0) {
      GfObj *obj = static_cast<GfObj *>(property->unknown08);
      MsgObjectDamage message(damage, 1);
      message.unknown34 = height;
      obj->sendMessage(obj, message);
    }
  }
}

GF_OBJ_HANDLE *FallDamagePlugin::getAttachObj() const {
  if (m_comPropertyPc == nullptr) {
    return unknown020;
  }
  GfComBehaviorPc *behavior = m_comPropertyPc->unknown08->getComponent<GfComBehaviorPc>();
  return behavior->unknown001<AttachPlugin>(12)->m_GF_OBJ_HANDLE;
}

void FallDamagePlugin::update(GfComBehaviorPc &, const fw::UpdateInfo &) {
  if (m_comPropertyPc->unknown160.unknown00.y > unknown18) {
    unknown18 = m_comPropertyPc->unknown160.unknown00.y;
  }
  m_GF_OBJ_HANDLE = getAttachObj();
}

void FallDamagePlugin::procMsgPcFieldGetFallMaxHeight(fw::MessageObject *, MsgPcFieldGetFallMaxHeight &message) {
  bool isValid = unknown08;
  message.unknown0c = isValid;
  if (isValid) {
    message.unknown08 = unknown18;
  }
}

void FallDamagePlugin::procMsgPcFieldSetFallMaxHeight(fw::MessageObject *, MsgPcFieldSetFallMaxHeight &message) {
  if (unknown08) {
    unknown18 = message.unknown08;
  }
}

} // namespace pc
} // namespace gf
