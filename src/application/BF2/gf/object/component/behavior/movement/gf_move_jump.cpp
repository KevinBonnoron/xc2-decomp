#include "gf/object/component/behavior/movement/gf_move_jump.h"

#include <math.h>

#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reflection.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace gf {

void GfMoveJumpControler::createReflection(fw::Reflection *reflection, const char *name, u32 index) {
#line 15
  fw::ReflectionValueStruct *value = new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueStruct(name, sizeof(Param));
#line 16
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("velocityMax", offsetof(Param, velocityMax), 0.001f, 10000.0f, 7.8f));
#line 17
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("accel", offsetof(Param, accel), 0.0f, 10000.0f, 10.0f));
#line 18
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("angularVelMax", offsetof(Param, angularVelMax), 0.0f, 10000.0f, 10.0f));
#line 19
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("angularAccel", offsetof(Param, angularAccel), 0.0f, 10000.0f, 10.0f));
  reflection->setReflectionStruct(index, value);
}

void GfMoveJumpControler::update(const fw::UpdateInfo &info, Packet &packet) {
  calcVelocity(info.unknown04, packet);
  calcAngularVelocity(info.unknown04, packet);
}

void GfMoveJumpControler::calcVelocity(f32 deltaTime, Packet &packet) {
  const Param *param = packet.m_paramAdapter.get<Param>();
  f32 speedMax = param->velocityMax * packet.unknown20;
  f32 speed = packet.unknown00.x * packet.unknown40.x + packet.unknown00.y * packet.unknown40.y + packet.unknown00.z * packet.unknown40.z;
  if (speedMax > speed) {
    speed = speed + param->accel * deltaTime;
    speed = speed < speedMax ? speed : speedMax;
  } else if (speedMax < speed) {
    speed = speed - param->accel * deltaTime;
    speed = speed > speedMax ? speed : speedMax;
  }
  packet.unknown00 = mm::Vec3(speed * packet.unknown40.x, speed * packet.unknown40.y, speed * packet.unknown40.z);
}

// 1.0.0: 0x71004fcc94, 130 instructions. The cosine is the clamp of the dot product with its result snapped to 1 above 0.99, written as the ternary on two copies of the clamp (the
// same duplicated-operand ternary as the radius of GfGameStuckMeter): the game branches on dot < -1 with -1 preset and then selects 1.0 with an fccmp, which a clamp read into a local
// (`clamped > 0.99f ? 1.0f : clamped`, 51 differing lines; `if (cosine > 0.99f) cosine = 1.0f`, 51; the snap inside the clamp, 48; both, 43) does not give. The second test of the
// speed is written `current > target` (the game compares the operands in that order, so the flags of the first compare are not reused). `angle` stays a local: inlined into the division
// the function has 133 instructions.
void GfMoveJumpControler::calcAngularVelocity(f32 deltaTime, Packet &packet) {
  const Param *param = packet.m_paramAdapter.get<Param>();
  const mm::Vec3 &target = packet.unknown30;
  const mm::Vec3 &current = packet.unknown40;
  f32 dot = current.x * target.x + current.y * target.y + current.z * target.z;
  f32 angle = mm::acos(mm::clamp(dot, -1.0f, 1.0f) > 0.99f ? 1.0f : mm::clamp(dot, -1.0f, 1.0f));
  mm::Vec3 axis(target.y * current.z - target.z * current.y, target.z * current.x - current.z * target.x, current.y * target.x - target.y * current.x);
  f32 rate = angle / deltaTime;
  f32 speed = fabsf(rate);
  speed = speed * (axis.x * mm::Vec3::unitY.x + axis.y * mm::Vec3::unitY.y + axis.z * mm::Vec3::unitY.z >= 0.0f ? -1.0f : 1.0f);
  if (speed > packet.unknown10) {
    packet.unknown10 = packet.unknown10 + param->angularAccel * deltaTime;
  } else if (packet.unknown10 > speed) {
    packet.unknown10 = packet.unknown10 - param->angularAccel * deltaTime;
  }
  packet.unknown10 = mm::clamp(packet.unknown10, -rate, rate);
  packet.unknown10 = mm::clamp(packet.unknown10, -param->angularVelMax, param->angularVelMax);
}

} // namespace gf
