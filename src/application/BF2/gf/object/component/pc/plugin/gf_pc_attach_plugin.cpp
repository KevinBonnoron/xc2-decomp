#include "gf/object/component/pc/plugin/gf_pc_attach_plugin.h"

#include "framework/dynamics/dynamics_updater.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "gf/game/gf_game_ride.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_dynamics.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {
namespace pc {

AttachPlugin::AttachPlugin() : unknown0c(0), m_GF_OBJ_HANDLE(unknown020), m_comBehaviorPc(nullptr), unknown20(mm::Vec3::zero), unknown30(mm::Quat::identity) {}

AttachPlugin::~AttachPlugin() {}

bool AttachPlugin::setup(GfComBehaviorPc &behavior) {
  m_comBehaviorPc = &behavior;
  return true;
}

void AttachPlugin::cleanup(GfComBehaviorPc &) {
  unknown0c &= ~1u;
  m_comBehaviorPc = nullptr;
}

void AttachPlugin::onActivate() {}

void AttachPlugin::onDeactivate() { dettachObj(); }

void AttachPlugin::update(GfComBehaviorPc &behavior, const fw::UpdateInfo &info) {
  GfComPropertyPc *property = behavior.unknown08->getComponent<GfComPropertyPc>();
  EnviromentSensor *sensor = property->getEnvSensor();
  GF_OBJ_HANDLE *ground = unknown020;
  if (sensor->unknown24_0) {
    ground = sensor->m_verticalData.m_GF_OBJ_HANDLE;
  }
  if ((unknown0c & 2) == 0) {
    if ((unknown0c & 1) == 0) {
      if (!property->unknown110.unknown110_4 || ground == unknown020) {
        return;
      }
      attachObj(ground);
      unknown0c |= 1;
    } else {
      notifyMovement();
      EnviromentSensor::GroundInfo *groundInfo = StateUtil::getGroundInfo(behavior);
      if (groundInfo == nullptr || property->unknown160.unknown00.y - groundInfo->unknown00.y >= 3.0f || ground == unknown020) {
        dettachObj();
        unknown0c &= ~1u;
      } else {
        if (m_GF_OBJ_HANDLE == ground) {
          return;
        }
        dettachObj();
        attachObj(ground);
      }
    }
  }
}

void AttachPlugin::dettachObj() {
  if (m_GF_OBJ_HANDLE != unknown020) {
    GfObjUtil::dettachGfObject(m_GF_OBJ_HANDLE, static_cast<GfObj *>(m_comBehaviorPc->unknown08)->unknownf8);
    m_GF_OBJ_HANDLE = unknown020;
    GfComDynamics *dynamics = m_comBehaviorPc->unknown08->getComponent<GfComDynamics>();
    if (dynamics != nullptr) {
      fw::Transform transform;
      transform.unknown00 = mm::Vec3::zero;
      transform.unknown10 = mm::Quat::identity;
      dynamics->unknown10.unknown50 = transform;
      notifyExcludeMovementRider(transform);
    }
  }
}

void AttachPlugin::attachObj(GF_OBJ_HANDLE *handle) {
  GfObjUtil::attachGfObj(handle, static_cast<GfObj *>(m_comBehaviorPc->unknown08)->unknownf8);
  m_GF_OBJ_HANDLE = handle;
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj != nullptr) {
    GfComTransform *comTransform = obj->getComponent<GfComTransform>();
    if (comTransform != nullptr) {
      fw::ReferenceFrame *frame = comTransform->unknown001().operator->();
      frame->syncWorldTransform();
      unknown20 = frame->unknown40.unknown00;
      unknown30 = frame->unknown40.unknown10;
    }
    GfComDynamics *dynamics = m_comBehaviorPc->unknown08->getComponent<GfComDynamics>();
    if (dynamics != nullptr) {
      fw::Transform transform;
      transform.unknown00 = mm::Vec3::zero;
      transform.unknown10 = mm::Quat::identity;
      dynamics->unknown10.unknown50 = transform;
      notifyExcludeMovementRider(transform);
    }
  }
}

void AttachPlugin::notifyMovement() {
  GfObj *obj = GfObjUtil::getObj(m_GF_OBJ_HANDLE);
  if (obj != nullptr) {
    GfComTransform *transform = obj->getComponent<GfComTransform>();
    GfComDynamics *dynamics = m_comBehaviorPc->unknown08->getComponent<GfComDynamics>();
    if (transform != nullptr && dynamics != nullptr) {
      fw::Transform world = transform->unknown001()->getSyncedWorldTransform();
      fw::Transform delta;
      delta.unknown00 = world.unknown00 - unknown20;
      mm::Quat::inverse(unknown30);
      delta.unknown10 = mm::Quat::mul(world.unknown10, unknown30);
      dynamics->unknown10.unknown50 = delta;
      notifyExcludeMovementRider(delta);
      unknown20 = world.unknown00;
      unknown30 = world.unknown10;
    }
  }
}

void AttachPlugin::notifyExcludeMovementRider(const fw::Transform &transform) {
  if (GfGameRide::get() != nullptr && GfGameRide::isVehicle(static_cast<GfObj *>(m_comBehaviorPc->unknown08)->unknownf8)) {
    GfObj *buddy = GfObjUtil::getObj(StateUtil::getBuddyHandle(*m_comBehaviorPc));
    if (buddy != nullptr) {
      GfComPropertyPc *property = buddy->getComponent<GfComPropertyPc>();
      GfComDynamics *dynamics = buddy->getComponent<GfComDynamics>();
      if (property->unknown110.unknown111_1 && dynamics != nullptr) {
        dynamics->unknown10.unknown50 = transform;
      }
    }
  }
}

void AttachPlugin::changeWallMode(bool isWall) {
  if (isWall != ((unknown0c >> 1) & 1)) {
    if (isWall) {
      EnviromentSensor *sensor = m_comBehaviorPc->unknown08->getComponent<GfComPropertyPc>()->getEnvSensor();
      if (sensor->unknown24_1) {
        GF_OBJ_HANDLE *handle = sensor->unknown150.m_GF_OBJ_HANDLE;
        if (handle != unknown020) {
          dettachObj();
          attachObj(handle);
        }
      }
      unknown0c |= 2;
    } else {
      dettachObj();
      unknown0c &= ~2u;
    }
  }
}

} // namespace pc
} // namespace gf
