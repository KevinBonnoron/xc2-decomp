#include "gf/object/component/behavior/movement/gf_move_slide.h"

#include <math.h>

#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reflection.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_math.h"

namespace gf {

void GfMoveSlideControler::createReflection(fw::Reflection *reflection, const char *name, u32 index) {
#line 15
  fw::ReflectionValueStruct *value = new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueStruct(name, sizeof(Param));
#line 16
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("sideVel", offsetof(Param, sideVel), 0.0f, 10000.0f, 1.0f));
#line 17
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("frontBrake", offsetof(Param, frontBrake), 0.0f, 1000.0f, 15.0f));
#line 18
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("angularVelMin", offsetof(Param, angularVelMin), 0.0f, 10000.0f, 10.0f));
#line 19
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("angularVelMaxs", offsetof(Param, angularVelMaxs), 0.0f, 10000.0f, 10.0f));
  reflection->setReflectionStruct(index, value);
}

void GfMoveSlideControler::update(const fw::UpdateInfo &info, Packet &packet) {
  const Param *param = packet.m_paramAdapter.get<Param>();
  mm::Vec3 side;
  side.unknown004(packet.unknown50, mm::Vec3::unitY);
  if (!side.unknown003()) {
    side.unknown001();
  }
  mm::Vec3 front;
  front.unknown004(mm::Vec3::unitY, side);
  if (!front.unknown003()) {
    front.unknown001();
  }
  f32 cosine = packet.unknown40.unknown005(front);
  mm::clampRef(cosine, -1.0f, 1.0f);
  if (cosine > 0.99f) {
    cosine = 1.0f;
  }
  f32 angle = mm::acos(cosine);
  f32 angularVel = param->angularVelMin + (param->angularVelMaxs - param->angularVelMin) * (angle / 3.1415927f);
  mm::Vec3 turn;
  turn.unknown004(front, packet.unknown40);
  f32 sign = turn.unknown005(mm::Vec3::unitY) >= 0.0f ? -1.0f : 1.0f;
  packet.unknown10 = mm::min(angularVel, fabsf(angle / info.unknown04)) * sign;
  packet.unknown00 = side * (param->sideVel * side.unknown005(packet.unknown30 * packet.unknown20));
  mm::Vec3 direction = packet.unknown50;
  f32 inputDot = direction.unknown005(packet.unknown30);
  if (inputDot < 0.0f) {
    f32 brake = inputDot * param->frontBrake;
    f32 speed = packet.unknown14 + brake * info.unknown04;
    if (speed >= packet.unknown60) {
      packet.unknown14 = speed;
    }
  }
}

} // namespace gf
