#include "gf/object/component/pc/field/gf_pc_state_field_water_swim.h"

#include "framework/object/updatable_object.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_asm_cmd_id_field.h"
#include "gf/object/component/pc/gf_pc_move_util_field.h"
#include "gf/object/component/pc/gf_pc_state_id.h"
#include "gf/object/component/pc/gf_pc_state_util_field.h"

namespace gf {
namespace pc {

void StateFieldWaterSwim::enter(GfComBehaviorPc *behavior, ai::State *previous) { MoveUtilField::enterMoveSwim(*behavior->unknown08->getComponent<GfComPropertyPc>()); }

void StateFieldWaterSwim::leave(GfComBehaviorPc *behavior, ai::State *next) {}

void StateFieldWaterSwim::update(GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  GfComPropertyPc *property = behavior->unknown08->getComponent<GfComPropertyPc>();
  GfComAsm *comAsm = behavior->unknown08->getComponent<GfComAsm>();
  if (StateUtilField::isTurnRange(*property, unknown20) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_SWIM_01)) {
    reqState(STATE_ID_UNKNOWN_21);
  } else if (property->existInputXY()) {
    MoveUtilField::updateMoveSwim(info, *property);
    StateUtilField::setAsmSpeedSwim(*property);
  } else {
    reqState(STATE_ID_UNKNOWN_23);
  }
}

} // namespace pc
} // namespace gf
