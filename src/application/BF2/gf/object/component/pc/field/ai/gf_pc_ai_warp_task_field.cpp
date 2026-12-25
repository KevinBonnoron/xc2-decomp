#include "gf/object/component/pc/field/ai/gf_pc_ai_warp_task_field.h"

#include <math.h>

#include "framework/object/updatable_object.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_player_formation.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/pc/field/gf_pc_param_field.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_agent_util_field.h"
#include "gf/object/component/pc/gf_pc_property_field.h"
#include "gf/object/component/pc/param/gf_pc_param.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"

namespace gf {
namespace pc {

void TaskFieldCheckWarp::onEvent(ai::BlackBoard &blackBoard, const ai::Event &event) {
  BlackBoardField *pBB = mm::mtl::dynamicCast<BlackBoardField>(&blackBoard);
  // __LINE__ must be 33 as in the original file: it is the line argument of the assert.
#line 33
  MM_ASSERT(pBB);
  switch (event.unknown00) {
  case ai::UNKNOWN002_UNKNOWN_1:
    onChangeActivate(*pBB, static_cast<const ai::ActivateEvent &>(event));
    break;
  }
}

void TaskFieldCheckWarp::onChangeActivate(BlackBoardField &blackBoard, const ai::ActivateEvent &event) {
  if (event.unknown04) {
    unknown38 = 0.0f;
  }
}

bool TaskFieldCheckWarp::testCondition(const BlackBoardField &blackBoard) {
  bool isBusy = blackBoard.unknown200.test(6) || blackBoard.unknown200.test(7) || blackBoard.unknown200.test(8) || blackBoard.unknown200.test(9);
  if (blackBoard.m_comPropertyPc->m_propertyField.unknown11_2) {
    isBusy = true;
  }
  if (isBusy) {
    return false;
  }
  return !blackBoard.m_comPropertyPc->unknown110.unknown111_3;
}

void TaskFieldCheckWarp::update(BlackBoardField &blackBoard) {
  GfComPropertyPc *property = blackBoard.m_comPropertyPc;
  const WarpParam *param = property->unknown006();
  if (blackBoard.unknown200.test(0)) {
    unknown38 += blackBoard.unknown18->unknown04;
  } else {
    unknown38 = 0.0f;
  }

  if (!blackBoard.unknown200.test(4)) {
    GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
    GfObjProperty *mainProperty = GfObjUtil::getProperty(formation->unknown1a0[formation->unknown1a0[property->unknown38].unknown00].m_playerHandle);
    if (mainProperty->unknown18 != nullptr) {
      if (mainProperty->unknown18->unknown00 == PROPERTY_MOVE_UNKNOWN_1 || mainProperty->unknown18->unknown00 == PROPERTY_MOVE_UNKNOWN_5) {
        return;
      }
      if (mainProperty->unknown18->unknown80) {
        return;
      }
    }
    fw::Transform transform = formation->getFollowTransform(property->unknown38);
    transform.unknown00 = formation->unknown80[property->unknown38];
    if (unknown38 >= param->stackTime || fabsf(transform.unknown00.y - property->unknown160.unknown00.y) >= param->distanceVert) {
      property->unknown003(transform, 0);
    } else {
      mm::Vec3 diff = transform.unknown00 - property->unknown160.unknown00;
      diff.y = 0.0f;
      if (sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) >= param->distanceHorz) {
        property->unknown003(transform, 0);
      }
    }
  } else {
    if (property->unknown38 & 1) {
      return;
    }
    const WallAiParam *wallParam = AgentUtilField::getAIParamAdapter(*property, PARAM_ID_FIELD_AI_UNKNOWN_5).get<WallAiParam>();
    fw::Transform transform;
    if (!AgentUtilField::getWallFollowTransform(blackBoard, &transform)) {
      return;
    }
    mm::Vec3 push;
    if (AgentUtilField::calcParentPlayerPush(*property, transform.unknown00, wallParam->escapeRange, &push)) {
      return;
    }
    mm::Vec3 diff = transform.unknown00 - property->unknown160.unknown00;
    if (fabsf(diff.y) >= param->distanceVertWall) {
      property->unknown003(transform, 1);
    } else {
      diff.y = 0.0f;
      if (sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) >= param->distanceHorzWall) {
        property->unknown003(transform, 1);
      }
    }
  }
}

void TaskFieldCheckWarpBattleWaterDead::onEvent(ai::BlackBoard &blackBoard, const ai::Event &event) {
  BlackBoardField *pBB = mm::mtl::dynamicCast<BlackBoardField>(&blackBoard);
  // __LINE__ must be 191 as in the original file: it is the line argument of the assert.
#line 191
  MM_ASSERT(pBB);
  switch (event.unknown00) {
  case ai::UNKNOWN002_UNKNOWN_1:
    onChangeActivate(*pBB, static_cast<const ai::ActivateEvent &>(event));
    break;
  case ai::UNKNOWN002_UNKNOWN_2:
    onCreate(*pBB, static_cast<const ai::CreateEvent &>(event));
    break;
  }
}

void TaskFieldCheckWarpBattleWaterDead::onChangeActivate(BlackBoardField &blackBoard, const ai::ActivateEvent &event) {
  if (event.unknown04) {
    unknown38 = 0.0f;
  }
}

void TaskFieldCheckWarpBattleWaterDead::onCreate(BlackBoardField &blackBoard, const ai::CreateEvent &event) {
  mm::mtl::IntrusivePtr<fw::ParamList> paramList = fw::ParamManager::get()->unknown408[10];
  if (paramList.get() != nullptr) {
    m_paramAdapter.unknown00 = paramList->unknown0c > 0 ? &paramList->unknown10[0] : nullptr;
  }
}

namespace {

// Inferred role: param of the dead-in-water-during-battle warp; original type name unknown.
struct unknown001 {
  f32 unknown00; // Inferred role: time before the warp; original member name unknown.
};

} // namespace

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Tells whether the character is in battle control on the ground. Single user: TaskFieldCheckWarpBattleWaterDead::update (0x7100546288), which keeps the null test of the component
// (cbz x20, joining at the flag load). Without it the test is dropped: the flags read after getComponent, through a reference to the component, or by a helper taking a reference or the object give
// 130 instructions against 133 (cause at UpdatableObject::getComponent).
static bool isBattleOnGround(const GfComPropertyPc *property) { return property->unknown110.unknown003() && property->unknown114 == 0; }

void TaskFieldCheckWarpBattleWaterDead::update(BlackBoardField &blackBoard) {
  unknown38 += blackBoard.unknown18->unknown04;
  if (!GfGameManager::isBattle()) {
    return;
  }
  const unknown001 *param = m_paramAdapter.get<unknown001>();
  if (param == nullptr || !(unknown38 >= param->unknown00)) {
    return;
  }
  GfComPropertyPc *property = blackBoard.m_comPropertyPc;
  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  GfObj *obj = GfObjUtil::getObj(formation->unknown1a0[formation->unknown1a0[property->unknown38].unknown00].m_playerHandle);
  if (obj == nullptr) {
    return;
  }
  if (!isBattleOnGround(obj->getComponent<GfComPropertyPc>())) {
    return;
  }
  fw::Transform transform = formation->getFollowTransform(property->unknown38);
  const mm::Vec3 &position = formation->unknown20[property->unknown38];
  const EnviromentSensor::Parameter *sensorParam = property->unknown08->getComponent<GfComEnvSensor>()->unknown2e0.get<EnviromentSensor::Parameter>();
  EnviromentSensor::VerticalPacket packet;
  packet.unknown00 = 3;
  packet.unknown10 = mm::Vec3(-mm::Vec3::unitY.x, -mm::Vec3::unitY.y, -mm::Vec3::unitY.z);
  packet.unknown20 = -sensorParam->searchVertUp;
  packet.unknown24 = sensorParam->searchVertDown;
  EnviromentSensor::VerticalData data;
  packet.unknown30 = &data;
  EnviromentSensor::searchVertical(position, &packet);
  if (!((packet.unknown28 & 2) != 0 && data.unknown70.unknown00 - data.unknown00.y >= 0.0f)) {
    transform.unknown00 = position;
    property->unknown003(transform, 0);
  }
}

bool TaskFieldCheckWarpBattleWaterDead::testCondition(const BlackBoardField &blackBoard) {
  return blackBoard.m_comPropertyPc->m_propertyField.unknown11_7 && blackBoard.m_comPropertyPc->unknown110.unknown111_3;
}

bool TaskFieldCheckWarpFallDead::testCondition(const BlackBoardField &blackBoard) { return blackBoard.m_comPropertyPc->unknown110.unknown111_3; }

void TaskFieldCheckWarpFallDead::update(BlackBoardField &blackBoard) {
  GfComPropertyPc *property = blackBoard.m_comPropertyPc;
  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  GfObjProperty *mainProperty = GfObjUtil::getProperty(formation->unknown1a0[formation->unknown1a0[property->unknown38].unknown00].m_playerHandle);
  if (mainProperty->unknown18 == nullptr || mainProperty->unknown18->unknown00 == PROPERTY_MOVE_UNKNOWN_0) {
    fw::Transform transform = formation->getFollowTransform(property->unknown38);
    transform.unknown00 = formation->unknown80[property->unknown38];
    property->unknown003(transform, 3);
  }
}

} // namespace pc
} // namespace gf
