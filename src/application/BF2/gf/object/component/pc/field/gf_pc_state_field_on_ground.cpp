#include "gf/object/component/pc/field/gf_pc_state_field_on_ground.h"

#include "battle/utility_battle.h"
#include "framework/object/updatable_object.h"
#include "gf/game/gf_game_manager.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/pc/field/gf_pc_state_field_util.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_asm_cmd_id_field.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/component/pc/gf_pc_property_field.h"
#include "gf/object/component/pc/gf_pc_state_id.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/component/pc/gf_pc_state_util_field.h"
#include "gf/object/component/pc/plugin/gf_pc_access_plugin.h"
#include "gf/object/gf_obj.h"
#include "mm_mtl/bitflag.h"

namespace gf {
namespace pc {

void StateFieldOnGround::enter(GfComBehaviorPc *behavior, ai::State *previous) {
  StateUtilField::setAccessFlag(*behavior, true);
  StateUtil::setEnableFootStep(*behavior, true);
  unknown18 = false;
  unknown19 = false;
  StateUtilField::setEnableLure(*behavior, true);
  AccessPlugin *plugin = behavior->unknown001<AccessPlugin>(4);
  if (plugin != nullptr) {
    plugin->unknown28 = 46;
  }
}

void StateFieldOnGround::update(GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  GfComPropertyPc *property = behavior->unknown08->getComponent<GfComPropertyPc>();
  GfComAsm *comAsm = behavior->unknown08->getComponent<GfComAsm>();
  if (property->unknown110.unknown111_2 && GfGameManager::isGmkTutorialSequenceOK()) {
    reqState(STATE_ID_UNKNOWN_61);
    return;
  }

  if (btl::Utility::IsBattleStart(static_cast<GfObj *>(behavior->unknown08)->unknownf8)) {
    if (property->unknown3c == 1) {
      MsgPcBattleStart start(0);
      behavior->unknown08->getComponent<GfComPropertyPc>()->m_battleProperty.SetStartCondition(start);
      reqState(STATE_ID_UNKNOWN_63);
      return;
    }

    if (StateUtilField::requestBattleStart(*property)) {
      return;
    }
  }

  GfObj *target = StateUtilField::getAccessTarget(*behavior);
  if (target != nullptr && property->unknown60.unknown08.test(INPUT_ID_UNKNOWN_0)) {
    DECLARE_ACCESS_TYPE_QUERY(message, behavior, target);
    if (message.unknown0c) {
      GfComAsm *accessAsm = behavior->unknown08->getComponent<GfComAsm>();
      GfMenuManager::acceptAccess(target->unknownf8);
      if (message.unknown0d) {
        property->unknown110.unknown112_0 = true;
      }

      switch (message.unknown08) {
      case 1:
        if (StateUtilField::execAsmCmd(*accessAsm, ASM_CMD_ID_FIELD_ACCESS)) {
          unknown18 = true;
          reqState(STATE_ID_UNKNOWN_9);
          return;
        }
        break;
      case 2:
        unknown18 = true;
        reqState(STATE_ID_UNKNOWN_10);
        return;
      case 3:
        unknown18 = true;
        reqState(STATE_ID_UNKNOWN_16);
        return;
      case 5:
        StateUtilField::execAsmCmd(*accessAsm, ASM_CMD_ID_FIELD_IDLE);
        unknown18 = true;
        reqState(STATE_ID_UNKNOWN_9);
        return;
      }
    }
  }

  if (property->unknown60.unknown08.test(INPUT_ID_UNKNOWN_4) && StateUtilField::getLureTarget(*behavior) != nullptr && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_LURE)) {
    unknown19 = true;
    reqState(STATE_ID_UNKNOWN_56);
  } else if (StateUtilField::isWallAdsorption(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_UPLANDING_00)) {
    reqState(STATE_ID_UNKNOWN_40);
  } else if (StateUtilField::isWallAdsorptionUnderWall(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_DOWNLANDING_00)) {
    reqState(STATE_ID_UNKNOWN_42);
  } else if (!property->unknown110.unknown001() && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_FALL)) {
    reqState(STATE_ID_UNKNOWN_15);
  } else {
    if (property->unknown114 == 3) {
      if (!property->existInputXY()) {
        if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_WATERIDLE)) {
          reqState(STATE_ID_UNKNOWN_20);
          return;
        }
      } else if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_SWIM_00)) {
        reqState(STATE_ID_UNKNOWN_22);
        return;
      }
    }

    if (property->unknown60.unknown08.test(INPUT_ID_UNKNOWN_2) && property->m_propertyField.unknown12_1 && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_JUMP)) {
      property->unknownc0 = 0.0f;
      reqState(STATE_ID_UNKNOWN_12);
    } else if (StateUtilField::isStartSlidePosuture(*behavior) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_SLOPE)) {
      reqState(STATE_ID_UNKNOWN_54);
    }
  }
}

void StateFieldOnGround::leave(GfComBehaviorPc *behavior, ai::State *next) {
  if (!unknown18) {
    StateUtilField::setAccessFlag(*behavior, false);
  }
  StateUtil::setEnableFootStep(*behavior, false);
  if (!unknown19) {
    StateUtilField::setEnableLure(*behavior, false);
  }
  AccessPlugin *plugin = behavior->unknown001<AccessPlugin>(4);
  if (plugin != nullptr) {
    plugin->unknown28 = 0;
  }
}

} // namespace pc
} // namespace gf
