#include "gf/object/component/pc/plugin/gf_pc_access_plugin.h"

#include <math.h>

#include "framework/debug/debug_draw.h"
#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_property_field.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/param/access/gf_param_access.h"
#include "gf/request/gf_req_scom.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"

namespace gf {
namespace pc {

bool isActiveRange(GfComPropertyPc &property, const AccessParam &param, GF_OBJ_HANDLE *target) {
  bool isActive = false;
  GfObj *obj = GfObjUtil::getObj(target);
  if (obj != nullptr && (obj->unknown110 & 1) && GfGameManager::isEnableFieldAccess()) {
    MsgPcFieldGetAccessType message;
    static_cast<GfObj *>(property.unknown08)->sendMessage(obj, message);
    if (message.unknown0c) {
      GfObjAcc acc(obj);
      const mm::Vec3 &position = acc.getWorldTransform().unknown00;
      mm::Vec3 center = property.unknown160.unknown00 + property.unknown160.unknown10.rotate(mm::Vec3::unitZ * param.offsetFront);
      mm::Vec3 difference = position - center;
      bool isInHeight = AccessParam::unknown001(difference.y, param.accessUpper, -param.accessDown);
      f32 distance = sqrtf(difference.x * difference.x + 0.0f + difference.z * difference.z);
      isActive = distance < param.accessRadius && isInHeight;
    }
  }
  return isActive;
}

AccessPlugin::AccessPlugin() : m_GF_OBJ_HANDLE(unknown020), m_comBehaviorPc(nullptr), unknown28(-1) {}

bool AccessPlugin::setup(GfComBehaviorPc &behavior) {
  unknown18 = fw::ParamManager::get()->unknown408[5];
  this->m_comBehaviorPc = &behavior;
  return true;
}

void AccessPlugin::cleanup(GfComBehaviorPc &) {
  if (m_GF_OBJ_HANDLE != unknown020) {
    m_GF_OBJ_HANDLE = unknown020;
    SCOM_ACCESS_TARGET::create(unknown020);
  }
}

void AccessPlugin::onActivate() {}

void AccessPlugin::onDeactivate() {
  if (m_GF_OBJ_HANDLE != unknown020) {
    m_GF_OBJ_HANDLE = unknown020;
    SCOM_ACCESS_TARGET::create(unknown020);
  }
}

// The clear of the target (`active` and the member back to unknown020) is written in both arms of the obj test: the game (0x7100575f18) stores the member in each arm before the shared
// create call and keeps -1 in x23 for both clears. Measured 2026-12-04: one shared else (`obj != nullptr && unknown28 != 0`, or the sunk store of one phi) is 88 instructions against
// the game's 90, the nested form with the clear written twice is 90 and matches.
void AccessPlugin::update(GfComBehaviorPc &behavior, const fw::UpdateInfo &) {
  GF_OBJ_HANDLE *target = StateUtil::getTarget(behavior);
  GF_OBJ_HANDLE *active = unknown020;
  if (target != unknown020) {
    GfComPropertyPc *property = behavior.unknown08->getComponent<GfComPropertyPc>();
    if (isActiveRange(*property, *getParam(getParamIndex(*property)), target)) {
      active = target;
    }
  }

  if (m_GF_OBJ_HANDLE != active) {
    MsgPcFieldGetAccessType message;
    GfObj *obj = GfObjUtil::getObj(active);
    if (obj != nullptr) {
      static_cast<GfObj *>(behavior.unknown08)->sendMessage(obj, message);
      if (unknown28 != 0) {
        m_GF_OBJ_HANDLE = active;
      } else {
        active = unknown020;
        m_GF_OBJ_HANDLE = unknown020;
      }
    } else {
      active = unknown020;
      m_GF_OBJ_HANDLE = unknown020;
    }
    SCOM_ACCESS_TARGET::create(active);
  }
}

void AccessPlugin::drawDebug(GfComBehaviorPc &behavior, u32 index) {
  GfComPropertyPc *property = behavior.unknown08->getComponent<GfComPropertyPc>();
  const mm::Vec3 position = property->unknown160.unknown00;
  const mm::Quat rotation = property->unknown160.unknown10;
  const AccessParam *param = getParam(index);
  const f32 height = param->accessUpper + param->accessDown;
  const f32 offsetY = (param->accessUpper - param->accessDown) * 0.5f;
  mm::Mat44 matrix;
  matrix.unknown007(position + rotation.rotate(mm::Vec3::unitZ * param->offsetFront) + mm::Vec3::unitY * offsetY);
  mm::Col4 color = mm::Col4::blue;
  if (m_GF_OBJ_HANDLE != unknown020) {
    color = mm::Col4::red;
  }
  fw::debug::drawCylinderLine(matrix, height, param->accessRadius, color, 8);
}

const AccessParam *AccessPlugin::getParam(u32 index) const {
  const fw::ParamList *list = unknown18.operator->();
  const fw::ParamList::unknown005 *entry = index < list->unknown0c ? &list->unknown10[index] : nullptr;
  return entry != nullptr ? static_cast<const AccessParam *>(entry->param) : nullptr;
}

u32 AccessPlugin::getParamIndex(GfComPropertyPc &property) const {
  if (property.unknown110.unknown113_7) {
    return property.m_propertyField.unknown10_4 | 2;
  }
  return property.m_propertyField.unknown10_4;
}

} // namespace pc
} // namespace gf
