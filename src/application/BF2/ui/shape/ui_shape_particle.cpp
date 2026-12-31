#include "ui/shape/ui_shape_particle.h"

#include "layer/layer_acc_poly_obj.h"
#include "mm_math/mm_mat33.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/vector.h"
#include "ui/shape/ui_particle_data.h"
#include "ui/shape/ui_particle_emitter.h"
#include "ui/shape/ui_particle_manager.h"
#include "ui/ui_object_acc.h"

namespace ui {

UIShapeParticle::UIShapeParticle(void *data, u32 size, u32 width, u32 height) : unknown40(-1), unknown44(width), unknown48(height) {
  UIParticleData particleData;
  particleData.deserialize(data, size);
  unknown40 = UIParticleManager::get()->create(particleData);
  if (unknown40 != -1) {
    u32 quadNum = static_cast<u32>((particleData.unknown6c.unknown00 + particleData.unknown6c.unknown04) * particleData.unknown74);
    setupBuffer(quadNum * 4, quadNum * 6);
    for (u32 i = 0; i < quadNum; i++) {
      u32 index[6] = {i * 4, i * 4 + 1, i * 4 + 2, i * 4 + 1, i * 4 + 2, i * 4 + 3};
      writeIndex(index, 6, i * 6);
    }
  }
}

UIShapeParticle::~UIShapeParticle() {
  if (unknown40 != -1) {
    UIParticleManager::get()->remove(unknown40);
  }
}

void UIShapeParticle::activate(bool activate) { UIParticleManager::get()->setActivate(unknown40, activate); }

bool UIShapeParticle::isActive() const { return UIParticleManager::get()->isActive(unknown40); }

void UIShapeParticle::update(u32 handle) {
  UIParticleEmitter *emitter = UIParticleManager::get()->getEmitter(unknown40);
  mm::Pnt<s16> pos;
  layer::LayerPolyVertex vertex[4];
  // All u before all v: with the two set vertex by vertex the last pair of 1.0f is merged into one 64 bit store (313 instructions against 312).
  vertex[0].unknown0c = 0.0f;
  vertex[1].unknown0c = 1.0f;
  vertex[2].unknown0c = 0.0f;
  vertex[3].unknown0c = 1.0f;
  vertex[0].unknown10 = 0.0f;
  vertex[1].unknown10 = 0.0f;
  vertex[2].unknown10 = 1.0f;
  vertex[3].unknown10 = 1.0f;

  {
    UIObjectAcc acc(handle);
    acc.getPosCenter(pos);
    pos.x = pos.x * 2;
    pos.y = pos.y * 2;
    f32 rot;
    acc.getRot(rot);
    UIParticleManager::get()->setEmitterPos(unknown40, pos);
    UIParticleManager::get()->setEmitterRot(unknown40, rot);
  }

  for (u32 i = 0; i < emitter->unknowne0.size(); i++) {
    const mm::mtl::Vector<UIParticleEmitter::Particle> &particles = emitter->unknowne0;
    const UIParticleEmitter::Particle &particle = particles[i];
    f32 t = particle.unknown58 / particle.unknown5c;
    f32 size = particle.unknown00;
    if (particle.unknown04 != -1.0f) {
      size = (particle.unknown00 + t * (particle.unknown04 - particle.unknown00)) * 0.5f;
    }
    vertex[0].unknown00 = -size;
    vertex[0].unknown04 = -size;
    vertex[1].unknown00 = size;
    vertex[1].unknown04 = -size;
    vertex[2].unknown00 = -size;
    vertex[2].unknown04 = size;
    vertex[3].unknown00 = size;
    vertex[3].unknown04 = size;
    // The angle in degrees has its own variable: scaled in that statement, or computed in the argument of rotateZ, the three spilled matrix elements are copied earlier (313 instructions).
    f32 angle = particle.unknown28 + t * (particle.unknown2c - particle.unknown28);
    mm::Mat33 mat = mm::Mat33::identity;
    mat.rotateZ(angle * mm::DEG_TO_RAD);
    for (u32 j = 0; j < 4; j++) {
      // Set member by member and read back through a second vector: with Vec3(x, y, 1.0f) as the argument or as a named vector the result has 310 or 311 instructions.
      mm::Vec3 vector;
      vector.x = vertex[j].unknown00;
      vector.y = vertex[j].unknown04;
      vector.z = 1.0f;
      mm::Vec3 point;
      mat.unknown002(point, vector);
      vertex[j].unknown00 = point.x + particle.unknown30.x - pos.x;
      vertex[j].unknown04 = point.y + particle.unknown30.y - pos.y;
    }
    u8 r = static_cast<u8>((particle.unknown08 + t * (particle.unknown18 - particle.unknown08)) * 255.0f);
    u8 g = static_cast<u8>((particle.unknown0c + t * (particle.unknown1c - particle.unknown0c)) * 255.0f);
    u8 b = static_cast<u8>((particle.unknown10 + t * (particle.unknown20 - particle.unknown10)) * 255.0f);
    u8 a = static_cast<u8>((particle.unknown14 + t * (particle.unknown24 - particle.unknown14)) * 255.0f);
    // One loop: with the division in its own loop after the colours there are 316 instructions, with the division ahead of the colours 304.
    for (u32 j = 0; j < 4; j++) {
      vertex[j].unknown08 = r;
      vertex[j].unknown09 = g;
      vertex[j].unknown0a = b;
      vertex[j].unknown0b = a;
      vertex[j].unknown00 /= unknown44;
      vertex[j].unknown04 /= unknown48;
    }
    writeVertex(vertex, 4, i * 4);
  }
  setIndexRange(emitter->unknowne0.size() * 6);
}

const mm::mtl::RTTI *UIShapeParticle::getRTTI() const { return &m_rtti; }

} // namespace ui
