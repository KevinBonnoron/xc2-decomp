#include "gf/object/component/pc/field/gf_pc_state_field_wall.h"

#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/gf_com_sound.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_asm_cmd_id_field.h"
#include "gf/object/component/pc/gf_pc_property_field.h"
#include "gf/object/component/pc/gf_pc_state_id.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/component/pc/gf_pc_state_util_field.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"

namespace gf {
namespace pc {

void StateFieldWall::enter(GfComBehaviorPc *behavior, ai::State *previous) {
  StateUtil::setEnableLookIK(*behavior, false);
  StateUtilField::setWallMoveMode(*behavior, true);
  GfComPropertyPc *property = behavior->getProperty();
  property->m_propertyField.unknown18 = property->m_propertyField.unknown003()->unknown20;
  property->unknown80 = mm::Vec3::zero;
  property->unknown90 = 0.0f;
  property->unknown94 = 0.0f;
  property->unknownc0 = 0.0f;
  flushWallType(behavior);
}

// Leaves the wall with only the yaw of the rotation kept (0x7100559cd8, 149 instructions). The quaternion is copied into a local before the Euler conversion (the game loads its four
// components before the first sum; read in place 57 differing lines) and the new rotation is built in a local `result` and assigned (through a reference to the member, unknown009 stores
// x and y before the w product: 14 differing lines; mm::unknown005, 148 instructions).
void StateFieldWall::leave(GfComBehaviorPc *behavior, ai::State *next) {
  StateUtil::setEnableLookIK(*behavior, true);
  StateUtilField::notifyRiderEvent(*behavior, VEHICLE_EVENT_UNKNOWN_1);
  StateUtilField::setWallMoveMode(*behavior, false);
  GfComPropertyPc *property = behavior->getProperty();
  property->m_propertyField.unknown10_6 = false;
  mm::Quat rotation = property->unknown160.unknown10;
  mm::Vec3 euler;
  mm::quatToEuler(rotation, euler);
  euler.x = 0.0f;
  euler.z = 0.0f;
  mm::Quat result;
  mm::unknown009(result, euler);
  property->unknown160.unknown10 = result;
  property->syncDirection();
  property->m_propertyField.unknown10_7 = false;
}

void StateFieldWall::flushWallType(GfComBehaviorPc *behavior) {
  GfComPropertyPc *property = behavior->unknown08->getComponent<GfComPropertyPc>();
  GfComSound *sound = behavior->unknown08->getComponent<GfComSound>();
  if (property->m_propertyField.unknown10_6) {
    // The game loads the ladder word (ldr w20 at 0x7100559ca8) before the getSoundVariableName call and keeps the
    // branch on its bit after it (tbnz, one call per arm, tails merged): the single-use local places that load
    // (ruling 2026-11-13 #2, P2), the if/else gives the two arms (one expression gives ubfx; 49 vs 45 insns
    // with the name call in each arm).
    bool isLadder = property->m_propertyField.unknown130.unknown24_7;
    const char *name = getSoundVariableName(SOUND_VARIABLE_UNKNOWN_2);
    if (isLadder) {
      sound->unknown001(name, 1);
    } else {
      sound->unknown001(name, 0);
    }
  }
}

void StateFieldWall::update(GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  flushWallType(behavior);
  GfComPropertyPc *property = behavior->unknown08->getComponent<GfComPropertyPc>();
  if (!property->m_propertyField.unknown10_6) {
    GfComAsm *comAsm = behavior->unknown08->getComponent<GfComAsm>();
    if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_IDLE)) {
      reqState(STATE_ID_UNKNOWN_3);
    }
  }
}

} // namespace pc
} // namespace gf
