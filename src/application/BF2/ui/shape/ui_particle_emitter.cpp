#include "ui/shape/ui_particle_emitter.h"

#include "framework/memory/framework_memory.h"
#include "ui/ui_util.h"

namespace ui {

UIParticleEmitter::UIParticleEmitter()
    : unknown08(1.0f), unknown10(0.0f), unknown14(0.0f), unknown20(0.0f), unknown24(0.0f), unknown28(0), unknown2c(0.0f), unknown30(0), unknown50(), unknowne0(), unknown108(false) {
  unknowne0.setAllocator(UIUtil::getProgAllocator());
}

UIParticleEmitter *UIParticleEmitter::create(const UIParticleData &data) {
// __LINE__ is the line argument of the operator new call.
#line 58
  UIParticleEmitter *emitter = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIParticleEmitter();
  emitter->unknown28 = data.unknown68;
  emitter->unknown2c = 1.0f / data.unknown74;
  emitter->unknown40 = data.unknown90 * (1.0f / 900.0f);
  emitter->unknown44 = data.unknown94 * (-1.0f / 900.0f);
  emitter->unknown30 = 0;
  emitter->unknown50[0] = data.unknown08;
  emitter->unknown50[1] = data.unknown10;
  emitter->unknown50[2] = data.unknown18;
  emitter->unknown50[3] = data.unknown20;
  emitter->unknown50[7] = data.unknown40;
  emitter->unknown50[6] = data.unknown38;
  emitter->unknown50[5] = data.unknown30;
  emitter->unknown50[4] = data.unknown28;
  emitter->unknown50[11] = data.unknown60;
  emitter->unknown50[10] = data.unknown58;
  emitter->unknown50[9] = data.unknown50;
  emitter->unknown50[8] = data.unknown48;
  emitter->unknown50[12] = data.unknown6c;
  emitter->unknown50[13].unknown00 = data.unknown88;
  emitter->unknown50[13].unknown04 = data.unknown8c;
  emitter->unknown50[14] = data.unknown78;
  emitter->unknown50[15] = data.unknown80;
  emitter->unknown50[16] = data.unknown98;
  emitter->unknown50[17] = data.unknowna0;
  const u32 count = static_cast<u32>((data.unknown6c.unknown00 + data.unknown6c.unknown04) * data.unknown74);
  emitter->unknowne0.reserve(count, 16);
  return emitter;
}

UIParticleEmitter::~UIParticleEmitter() {
  if (unknowne0.capacity() != 0) {
    unknowne0.destroy();
  }
}

} // namespace ui

template ui::UIParticleEmitter::Particle *mm::mtl::Vector<ui::UIParticleEmitter::Particle>::erase(ui::UIParticleEmitter::Particle *);
template void mm::mtl::Vector<ui::UIParticleEmitter::Particle>::push_back(const ui::UIParticleEmitter::Particle &);
template void mm::mtl::Vector<ui::UIParticleEmitter::Particle>::expand(size_t, size_t);
