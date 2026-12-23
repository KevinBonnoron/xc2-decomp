#include "gf/object/component/pc/plugin/gf_pc_col_velocity_plugin.h"

#include <math.h>

#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/component/pc/param/gf_pc_param.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
namespace pc {

ColVelCalculatorPlugin::ColVelCalculatorPlugin() : unknown09(true) {}

void ColVelCalculatorPlugin::onActivate() { unknown09 = true; }

void ColVelCalculatorPlugin::update(GfComBehaviorPc &behavior, const fw::UpdateInfo &info) {
  GfComPropertyPc *property = behavior.unknown08->getComponent<GfComPropertyPc>();
  const MoveParam *param = property->unknown005();
  EnviromentSensor *sensor = property->getEnvSensor();
  u32 state = sensor->unknown24;
  EnviromentSensor::GroundInfo *ground = (state & 1) != 0 ? &sensor->m_verticalData : nullptr;
  if (property->unknown110.unknown110_4) {
    property->getEnvSensor();
    mm::Vec3 velocity = mm::Vec3::zero;
    bool isOnSlide = StateUtil::isOnSlideGround(behavior);
    bool isMove = (state & 1) != 0 && !isOnSlide;
    if (isMove) {
      velocity = ground->unknown40;
    }
    property->unknown100 = velocity;
    unknown09 = true;
  } else {
    // The velocity is declared before the launch test and assigned where it is read: the game's registers of its components at the
    // join of the launch (0x71005775b8) need this form (found with the permuter), with the slide case written first (the if/else swapped).
    mm::Vec3 velocity;
    if (ground != nullptr && unknown09 &&
        (property->unknown160.unknown00.x * ground->unknown10.normal.x + property->unknown160.unknown00.y * ground->unknown10.normal.y +
         property->unknown160.unknown00.z * ground->unknown10.normal.z) +
                ground->unknown10.distance <=
            2.0f &&
        ground->unknown40.unknown003()) {
      velocity = property->unknown100;
      if (!velocity.unknown003()) {
        f32 length = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
        f32 speed = length < param->colVelLanchMax ? length : param->colVelLanchMax;
        velocity.unknown001();
        velocity = mm::Vec3(speed * velocity.x, speed * velocity.y, speed * velocity.z);
      }
      property->unknown100 = velocity;
    }
    unknown09 = false;
    velocity = property->unknown100;
    f32 speed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
    if (!velocity.unknown003()) {
      velocity.unknown001();
    }
    speed = fmaxf(speed - param->colVelDamping * info.unknown04, 0.0f);
    velocity *= speed;
    property->unknown100 = velocity;
  }
}

} // namespace pc
} // namespace gf
