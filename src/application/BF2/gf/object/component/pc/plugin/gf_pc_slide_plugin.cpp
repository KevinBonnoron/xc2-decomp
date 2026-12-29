#include <math.h>

#include "framework/object/updatable_object.h"
#include "fw/fw_update_info.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/component/pc/param/gf_pc_param.h"
#include "gf/object/component/pc/plugin/gf_pc_slide_plugin.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
namespace pc {

SlidePlugin::SlidePlugin() {}

bool SlidePlugin::setup(GfComBehaviorPc &) { return true; }

void SlidePlugin::cleanup(GfComBehaviorPc &) {}

void SlidePlugin::onActivate() {}

void SlidePlugin::onDeactivate() {}

void SlidePlugin::update(GfComBehaviorPc &behavior, const fw::UpdateInfo &info) {
  GfComPropertyPc *property = behavior.unknown08->getComponent<GfComPropertyPc>();
  if (property->unknown110.unknown111_7) {
    property->unknownc0 = 0.0f;
  } else if (property->unknown110.unknown110_4) {
    property->getEnvSensor();
    EnviromentSensor::GroundInfo *ground = StateUtil::getGroundInfo(behavior);
    if (ground != nullptr) {
      mm::Vec3 velocity = ground->unknown40;
      const SlideParam *param = property->unknown004();
      const mm::Vec3 &normal = ground->unknown10.normal;
      f32 cosine = mm::clamp(normal.unknown005(mm::Vec3::unitY), -1.0f, 1.0f);
      bool isFlat = mm::acos(cosine) * mm::RAD_TO_DEG < param->minAngle;
      mm::Vec3 up;
      up.z = isFlat ? mm::Vec3::unitY.z : normal.z;
      up.y = isFlat ? mm::Vec3::unitY.y : normal.y;
      up.x = isFlat ? mm::Vec3::unitY.x : normal.x;
      f32 speed = 1.0f;
      if (!velocity.unknown003()) {
        speed = velocity.unknown007();
      }
      mm::Vec3 pull = mm::Vec3::unitY;
      pull *= param->gravity;
      mm::Vec3 force = -pull * speed;
      f32 pressure = up.unknown005(force);
      f32 friction = fabsf(pressure);
      mm::Vec3 acceleration = force - up * pressure;
      mm::Vec3 slide = property->unknownd0 * property->unknownc0 + acceleration * info.unknown04;
      slide -= normal * slide.unknown005(normal);
      if (!slide.unknown003()) {
        f32 deceleration = friction * (StateUtil::isOnSlideGround(behavior) ? param->slideFriction : param->friction);
        f32 length = slide.unknown007();
        property->unknownc0 = mm::clamp(length - deceleration * info.unknown04, 0.0f, param->maxSpeed);
        slide.unknown001();
        property->unknownd0 = slide;
      } else {
        property->unknownc0 = 0.0f;
      }
      if (!velocity.unknown003()) {
        velocity.unknown001();
        property->unknownd0 = velocity;
        property->unknowne0 = velocity;
      } else {
        mm::Vec3 down = -mm::Vec3::unitY;
        mm::Vec3 tangent = down - normal * normal.unknown005(down);
        if (!tangent.unknown003()) {
          tangent.unknown001();
        } else {
          const mm::Vec3 &axis = property->unknowne0;
          mm::Vec3 side;
          side.unknown004(axis, mm::Vec3::unitY);
          if (!side.unknown003()) {
            side.unknown001();
          }
          tangent.unknown004(mm::Vec3::unitY, side);
        }
        property->unknowne0 = tangent;
      }
    }
  }
}

} // namespace pc
} // namespace gf
