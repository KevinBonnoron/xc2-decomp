#include "gf/object/component/behavior/movement/gf_move_walk.h"

#include <math.h>

#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reflection.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_math.h"

namespace gf {

void GfMoveWalkControler::createReflection(fw::Reflection *reflection, const char *name, u32 index) {
#line 15
  fw::ReflectionValueStruct *value = new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueStruct(name, sizeof(Param));
#line 16
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("velocity", offsetof(Param, velocity), 0.0f, 10000.0f, 2.0f));
#line 17
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("angularVelMin", offsetof(Param, angularVelMin), 0.0f, 10000.0f, 4.0f));
#line 18
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("angularVelMax", offsetof(Param, angularVelMax), 0.0f, 10000.0f, 10.0f));
  reflection->setReflectionStruct(index, value);
}

void GfMoveWalkControler::enter(Packet &packet) {
  const Param *param = packet.m_paramAdapter.get<Param>();
  packet.unknown00 = packet.unknown30 * param->velocity * packet.unknown40;
}

void GfMoveWalkControler::update(const fw::UpdateInfo &info, Packet &packet) {
  const Param *param = packet.m_paramAdapter.get<Param>();
  // 0x71004feac4: the body of enter is written out (a call to enter gives 110 instructions: the param adapter is tested twice); the operator* chain gives the
  // game's operand order and store order, the per-component form `velocity * direction.x * ratio` does not (107 instructions, prologue schedule differs).
  packet.unknown00 = packet.unknown30 * param->velocity * packet.unknown40;
  const mm::Vec3 &target = packet.unknown20;
  const mm::Vec3 &current = packet.unknown30;
  f32 cosine = mm::clamp(current.unknown005(target), -1.0f, 1.0f);
  if (cosine > 0.9999) {
    cosine = 1.0f;
  }
  f32 angle = mm::acos(cosine);
  f32 angularVel = param->angularVelMin + angle / 3.1415927f * (param->angularVelMax - param->angularVelMin);
  mm::Vec3 axis;
  axis.unknown004(target, current);
  f32 rate = angle / info.unknown04;
  f32 sign = axis.unknown005(mm::Vec3::unitY) >= 0.0f ? -1.0f : 1.0f;
  f32 speed = fabsf(rate);
  packet.unknown10 = (angularVel < speed ? angularVel : speed) * sign;
}

} // namespace gf
