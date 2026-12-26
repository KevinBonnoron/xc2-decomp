#pragma once
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_state_util_field.h"
#include "gf/object/gf_obj.h"
#include "mm_math/mm_vec3.h"

namespace gf {
namespace pc {

inline void StateUtilField::unknown003(GfComBehaviorPc &behavior, GfObj *target) {
  MsgPcFieldNotifyAction message(0);
  static_cast<GfObj *>(behavior.unknown08)->sendMessage(target, message);
}

inline void StateUtilField::unknown004(GfComPropertyPc &property) {
  property.unknown80 = mm::Vec3::zero;
  property.unknown90 = 0.0f;
  property.unknown94 = 0.0f;
}

} // namespace pc
} // namespace gf

// Declares `message` and asks the access target which kind of access it takes. A function returning the message costs StateFieldOnGround::update a register, so this is a macro.
// Inferred macro name; macros leave no trace in the binary.
#define DECLARE_ACCESS_TYPE_QUERY(message, behavior, target)                                                                                                                                           \
  MsgPcFieldGetAccessType message;                                                                                                                                                                     \
  static_cast<GfObj *>((behavior)->unknown08)->sendMessage(target, message)
