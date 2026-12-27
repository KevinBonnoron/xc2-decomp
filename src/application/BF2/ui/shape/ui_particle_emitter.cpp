#include "ui/shape/ui_particle_emitter.h"

#include "ui/ui_util.h"

namespace ui {

UIParticleEmitter::UIParticleEmitter()
    : unknown08(1.0f), unknown10(0.0f), unknown14(0.0f), unknown20(0.0f), unknown24(0.0f), unknown28(0.0f), unknown2c(0.0f), unknown30(0), unknown50(), unknowne0(), unknown108(false) {
  unknowne0.setAllocator(UIUtil::getProgAllocator());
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
