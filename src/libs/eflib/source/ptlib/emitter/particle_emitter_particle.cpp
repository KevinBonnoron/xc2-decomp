#include <math.h>
#include <string.h>

#include "dr/dr_gpu_check_base.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat34.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/emitter/particle_emitter_ext.h"
#include "ptlib/emitter/particle_emitter_manager.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/emitter/particle_emitter_particle.h"
#include "ptlib/math/particle_keyframe_ip.h"
#include "ptlib/particle_intrusive_list.h"
#include "ptlib/particle_math.h"
#include "ptlib/particle_noise.h"
#include "ptlib/particle_system.h"
#include "types.h"

namespace ptlib {

namespace emitter {

namespace {

// Inferred role: wraps an angle back into [-pi, pi] after one step; original name unknown.
inline f32 unknown007(f32 angle) {
  if (angle > 3.1415927f) {
    angle -= 6.2831855f;
  } else if (angle < -3.1415927f) {
    angle += 6.2831855f;
  }
  return angle;
}

// Inferred role: adds step to a uv coordinate and wraps it (below -200 it adds 100, above 200 it adds -100); original name unknown.
// Users: ParticleObj::move_common_keyframe_uv1_3dstep (0x710092ae60) and move_common_keyframe_uv1_full (0x710092a990). In 3dstep, without the reference
// parameter the operands of the first three additions load into swapped registers: the sum written in place, and a helper returning the wrapped value of the
// sum or of (value, step).
inline void unknown016(f32 &result, f32 step) {
  f32 value = result + step;
  if (value < -200.0f) {
    value += 100.0f;
  } else if (value > 200.0f) {
    value += -100.0f;
  }
  result = value;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Blends the three components of a start and an end key value by the keyframe rate.
// User: ParticleObj::move_common_keyframe_uv1_full (0x710092a990). With the six blends written in place in the branch that stores the values it does not match
// (306 instructions against 308); with a scalar blend helper called in both branches clang loads the rate and hoists the blends above the branch.
inline void blendKeys(f32 &x, f32 &y, f32 &z, const mm::Vec3 &start, const mm::Vec3 &end, const f32 &rate) {
  x = start.x * (1.0f - rate) + end.x * rate;
  y = start.y * (1.0f - rate) + end.y * rate;
  z = start.z * (1.0f - rate) + end.z * rate;
}

// Inferred role: evaluates one speed keyframe step and returns the speed value; original name unknown.
inline f32 unknown009(ParticleObj *self, EmitterObj *emitter, unknown006 *speed, EmitterArg *arg, math::KeyFrameIP &keyFrame, f32 frame, f32 emitterFrame) {
  f32 value = 1.0f;
  int hasKey = 0;
  if (speed->unknown0c != 0) {
    arg->get_kf(&keyFrame, speed->unknown0c, 2, frame, self->m_extParam->unknown214[0], &self->m_extParam->unknown190[0], &self->m_particleParam.unknownc8[0], emitter->unknown2b8[0]);
    value = keyFrame.keyrand_get_ip1(&self->m_extParam->unknown190[0], emitter->unknown268);
    hasKey = 1;
  }
  if (speed->unknown08 != 0) {
    value *= self->m_particleParam.unknown9c.z;
  } else if (speed->unknown0a != 0) {
    arg->get_kf(&keyFrame, speed->unknown0a, 2, emitterFrame, emitter->unknown250[3], &emitter->unknown220[0], &self->m_particleParam.unknownc8[0], emitter->unknown2b8[0]);
    value *= keyFrame.keyrand_get_ip1(&emitter->unknown220[0], emitter->unknown268);
  } else if (!hasKey) {
    value = self->m_particleParam.unknown9c.y;
  }
  return value;
}

} // namespace

// 0x7100927d20: channels 0, 1, 9 and 10 skip the store if no key is present. The seven single-offset channels store null instead.
void ParticleParam::setup_keyframe_position(EmitterObj *emitter) {
  if (emitter == nullptr) {
    return;
  }
  EmitterArg *arg = emitter->unknown98;
  const unknown006 *speed = emitter->unknown1c0;
  if (speed != nullptr) {
    if (speed->unknown08 != 0) {
      unknownc8[0] = arg->unknown004() + speed->unknown08;
    } else if (speed->unknown0a != 0) {
      unknownc8[0] = arg->unknown004() + speed->unknown0a;
    } else if (speed->unknown0c != 0) {
      unknownc8[0] = arg->unknown004() + speed->unknown0c;
    }
  }

  const u32 sizes = arg->unknowna4;
  u32 offset = sizes & 0xffff;
  if (offset != 0 || (offset = sizes >> 16) != 0) {
    unknownc8[1] = arg->unknown004() + offset;
  } else if (arg->unknowna8 != 0) {
    unknownc8[1] = arg->unknown004() + arg->unknowna8;
  }

  unknownc8[2] = arg->unknown003(arg->unknownc6);
  unknownc8[3] = arg->unknown003(arg->unknowne2);
  unknownc8[4] = arg->unknown003(arg->unknown152);
  for (int i = 0; i < 2; i++) {
    unknownc8[5 + i] = arg->unknown003(arg->unknown18c[i].unknown04);
  }
  for (int i = 0; i < 2; i++) {
    unknownc8[7 + i] = arg->unknown003(arg->unknown18c[i].unknown06);
  }

  const u32 colors = arg->unknown208;
  if ((colors & 0xffff) != 0) {
    unknownc8[9] = arg->unknown004() + (colors & 0xffff);
  } else if ((colors >> 16) != 0) {
    unknownc8[9] = arg->unknown004() + (colors >> 16);
  } else if (arg->unknown20c != 0) {
    unknownc8[9] = arg->unknown004() + arg->unknown20c;
  }
  if (arg->unknown20e != 0) {
    unknownc8[10] = arg->unknown004() + arg->unknown20e;
  } else if (arg->unknown210 != 0) {
    unknownc8[10] = arg->unknown004() + arg->unknown210;
  } else if (arg->unknown212 != 0) {
    unknownc8[10] = arg->unknown004() + arg->unknown212;
  }
}

f32 EmitterObj::getEmitterScale() {
  f32 scale = 1.0f;
  if (unknownc0 != nullptr) {
    scale = unknownc0->unknown88;
    if (unknownc0->unknown00 == nullptr) {
      scale = 1.0f;
    }
  }
  return scale * m_param.unknown6c;
}

ParticleObj::ParticleObj() { m_particleParam.unknown001(); }

ParticleObj::~ParticleObj() {}

void ParticleObj::free_plight() {}

void ParticleObj::freeUtilObj() {
  if (m_extParam != nullptr) {
    if (unknown13e != 0) {
      ParticleManager::get()->deleteMdl(m_extParam->unknown110);
      m_extParam->unknown110 = nullptr;
      unknown13e = 0;
    }
    if (unknown144 != 0) {
      ParticleManager::get()->deleteLgt(m_extParam->unknown110_u8, m_extParam->unknown108);
      m_extParam->unknown110_u8 = 0;
      m_extParam->unknown108 = nullptr;
      unknown144 = 0;
    }
  }
}

void ParticleObj::particle_clear_union() {
  if (unknown13e != 0) {
    if (m_extParam->unknown110 != nullptr) {
      ParticleManager::deleteMdl(m_extParam->unknown110);
      m_extParam->unknown110 = nullptr;
    }
    unknown13e = 0;
  }
  if (unknown144 != 0) {
    void *light = m_extParam->unknown108;
    if (light != nullptr) {
      ParticleManager::deleteLgt(m_extParam->unknown110_u8, light);
      m_extParam->unknown108 = nullptr;
    }
    unknown144 = 0;
  }
  m_extParam->m_emParent = nullptr;
  m_extParam->unknown108 = nullptr;
  m_extParam->unknown110 = nullptr;
  m_extParam->unknown118 = nullptr;
  m_extParam->unknown120 = nullptr;
  freeUtilObj();
}

void ParticleObj::addCalcTbl(mm::Vec3 &vector, f32 scale) {
  m_particleParam.unknown00.x += vector.x * scale;
  m_particleParam.unknown00.y += vector.y * scale;
  m_particleParam.unknown00.z += vector.z * scale;
}

void ParticleObj::move01_common_keyframe(EmitterObj *emitter, f32 speed, int isMove) {
  math::KeyFrameIP keyFrame;
  f32 frame = move_common_keyframe_life(emitter);
  f32 emitterFrame = emitter->unknown18c;
  calcSpeedKeyframe(emitter, keyFrame, frame, emitterFrame);
  calcParSize(isMove, emitter, keyFrame, frame, emitterFrame, true);
  calcParRot(keyFrame, frame, emitter, true, speed);
  calcParPivot(keyFrame, frame, emitter);
  move_common_keyframe_uv1_full(emitter, frame, speed);
  calcMatColor(frame, keyFrame, emitter, emitterFrame, true);
}

// 0x710092a990: the first key group gives three uv coordinates and the second group a rotation. With a non-zero
// unknown150 they are added to the uv values scaled by the speed (the same body as move_common_keyframe_uv1_3dstep);
// otherwise the key values are stored as they are.
void ParticleObj::move_common_keyframe_uv1_full(EmitterObj *emitter, f32 frame, f32 speed) {
  EmitterArg *arg = emitter->unknown98;
  if (arg->unknown100 == 0x1c || arg->unknown100 == 4) {
    if (arg->unknown152 != 0) {
      math::KeyFrameIP keyFrame;
      arg->get_kf(&keyFrame, arg->unknown152, 14, frame, m_extParam->unknown214[4], &m_extParam->unknown190[4], &m_particleParam.unknownc8[4], emitter->unknown2b8[4]);
      keyFrame.setup_keyrand(&m_extParam->unknown190[4], 7, emitter->unknown268);
      const f32 *startKey = keyFrame.unknown00;
      const f32 *endKey = keyFrame.unknown08;
      // Both keys are two groups of three values with their random ranges, then one value and its range.
      const math::Vec3r startUv = *reinterpret_cast<const math::Vec3r *>(startKey);
      const math::Vec3r endUv = *reinterpret_cast<const math::Vec3r *>(endKey);
      const math::Vec3r startUv2 = *reinterpret_cast<const math::Vec3r *>(startKey + 6);
      const math::Vec3r endUv2 = *reinterpret_cast<const math::Vec3r *>(endKey + 6);
      mm::Vec3 firstStart;
      mm::Vec3 secondStart;
      mm::Vec3 firstEnd;
      mm::Vec3 secondEnd;
      math::unknown003(firstStart, &startUv, keyFrame.unknown14);
      math::unknown003(secondStart, &startUv2, keyFrame.unknown14);
      const f32 rotStart = math::unknown002(startKey + 12, keyFrame.unknown14);
      math::unknown003(firstEnd, &endUv, keyFrame.unknown18);
      math::unknown003(secondEnd, &endUv2, keyFrame.unknown18);
      const f32 rotEnd = math::unknown002(endKey + 12, keyFrame.unknown18);
      if (arg->unknown150 != 0) {
        mm::Vec3 first;
        mm::Vec3 second;
        blendKeys(first.x, first.y, first.z, firstStart, firstEnd, keyFrame.unknown10);
        blendKeys(second.x, second.y, second.z, secondStart, secondEnd, keyFrame.unknown10);
        const f32 rotation = keyFrame.unknown10 * rotEnd + (1.0f - keyFrame.unknown10) * rotStart;
        unknown016(m_extParam->unknown108_f32[0], first.x * speed);
        unknown016(m_extParam->unknown108_f32[1], first.y * speed);
        unknown016(m_extParam->unknown108_f32[2], first.z * speed);
        m_extParam->unknown108_f32[3] = second.x * speed + m_extParam->unknown108_f32[3];
        m_extParam->unknown108_f32[4] = second.y * speed + m_extParam->unknown108_f32[4];
        m_extParam->unknown108_f32[5] = second.z * speed + m_extParam->unknown108_f32[5];
        m_extParam->unknown108_f32[6] = unknown007(rotation * speed + m_extParam->unknown108_f32[6]);
      } else {
        blendKeys(m_extParam->unknown108_f32[0], m_extParam->unknown108_f32[1], m_extParam->unknown108_f32[2], firstStart, firstEnd, keyFrame.unknown10);
        blendKeys(m_extParam->unknown108_f32[3], m_extParam->unknown108_f32[4], m_extParam->unknown108_f32[5], secondStart, secondEnd, keyFrame.unknown10);
        m_extParam->unknown108_f32[6] = keyFrame.unknown10 * rotEnd + (1.0f - keyFrame.unknown10) * rotStart;
      }
    }
  }
}

// 0x710092ae60: the 3D step moves three uv coordinates of the first key group and a rotation of the second group.
void ParticleObj::move_common_keyframe_uv1_3dstep(EmitterObj *emitter, f32 frame, f32 speed) {
  EmitterArg *arg = emitter->unknown98;
  if (arg->unknown100 == 0x1c || arg->unknown100 == 4) {
    if (arg->unknown152 != 0) {
      math::KeyFrameIP keyFrame;
      arg->get_kf(&keyFrame, arg->unknown152, 14, frame, m_extParam->unknown214[4], &m_extParam->unknown190[4], &m_particleParam.unknownc8[4], emitter->unknown2b8[4]);
      keyFrame.setup_keyrand(&m_extParam->unknown190[4], 7, emitter->unknown268);
      mm::Vec3 first;
      mm::Vec3 second;
      keyFrame.get_ip3(&first, 0);
      keyFrame.get_ip3(&second, 6);
      const f32 rotation = keyFrame.get_ip1(12);
      unknown016(m_extParam->unknown108_f32[0], first.x * speed);
      unknown016(m_extParam->unknown108_f32[1], first.y * speed);
      unknown016(m_extParam->unknown108_f32[2], first.z * speed);
      m_extParam->unknown108_f32[3] = second.x * speed + m_extParam->unknown108_f32[3];
      m_extParam->unknown108_f32[4] = second.y * speed + m_extParam->unknown108_f32[4];
      m_extParam->unknown108_f32[5] = second.z * speed + m_extParam->unknown108_f32[5];
      m_extParam->unknown108_f32[6] = unknown007(rotation * speed + m_extParam->unknown108_f32[6]);
    }
  }
}

void ParticleObj::move_common_keyframe_uv23(vec2f *uv0, vec2f *uv1, f32 *rotation, EmitterObj *emitter, int index, f32 frame) {
  math::KeyFrameIP keyFrame;
  // The second and third uv layers use the keyframe channels from 5 on.
  emitter->unknown98->get_kf(&keyFrame,
                             emitter->unknown98->unknown18c[index].unknown04,
                             10,
                             frame,
                             m_extParam->unknown214[6 + index],
                             &m_extParam->unknown190[5] + index,
                             &m_particleParam.unknownc8[5] + index,
                             (&emitter->unknown2b8[5])[index]);
  keyFrame.setup_keyrand(&m_extParam->unknown190[5] + index, 5, emitter->unknown268);
  keyFrame.get_ip2(uv0, 0);
  keyFrame.get_ip2(uv1, 4);
  *rotation = keyFrame.get_ip1(8);
}

void ParticleObj::move01_common_posVec(EmitterObj *emitter, int isFit) {
  EmitterManager *manager = EmitterManager::getPtr();
  f32 speed = emitter->m_param.speed * manager->unknown1700[emitter->m_param.unknown90];
  mm::Vec3 offset;
  offset.x = m_particleParam.unknown9c.x * m_particleParam.unknown20.x;
  offset.y = m_particleParam.unknown9c.x * m_particleParam.unknown20.y;
  offset.z = m_particleParam.unknown9c.x * m_particleParam.unknown20.z;
  calcGravity(emitter, speed, offset);
  calcWind(emitter, offset);
  calcNoise(emitter, offset);
  calcVortex2(emitter, offset);
  calcNewton(emitter, offset);
  m_particleParam.unknown00.x += speed * offset.x;
  m_particleParam.unknown00.y += speed * offset.y;
  m_particleParam.unknown00.z += speed * offset.z;
  calcIsFit(isFit, emitter, offset);
}

// Inferred role: updates a particle and its keyframes, UV included, and returns true when the particle is waiting or removed; original name unknown.
// Users: EmitterObj::update_col (0x7100921ef0), EmitterObj::move01_type0 (0x71009228f4) and EmitterObj::move01_type12 (0x71009235c0).
static inline bool unknown015(EmitterObj *emitter, ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count) {
  if (emitter->localUpdateParticleObj(particle, it, speed, isMove, count)) {
    return true;
  }
  particle->move01_common_keyframe(emitter, speed, 0);
  particle->move01_common_keyframe_uv23(emitter, 0, speed);
  return false;
}

void EmitterObj::update_col(f32 speed, int isMove) {
  int count = 0;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end();) {
    ParticleObj *particle;
    if (unknown015(this, particle, it, speed, isMove, count)) {
      continue;
    }
    if (unknown280 > 1.0f) {
      particle->move01_common_posVec(this, 1);
    }
    ++it;
  }
}

int EmitterObj::move01_type_model(f32 speed, int isMove) {
  EmitterArg *arg = unknown98;
  move_common_cas_update(arg);
  move01_common_posVec_emitter();
  mm::Vec3 start;
  mm::Vec3 end;
  move_field_begin(arg, start, end);
  int count = 0;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end();) {
    ParticleObj *particle;
    if (localUpdateParticleObjMdl(particle, it, speed, isMove, count)) {
      continue;
    }
    particle->move01_common_keyframe(this, speed, 0);
    particle->move01_common_posVec(this, 1);
    particle->move_field_clip(this, start, end);
    ParticleManager::get()->update_model(particle, this, arg);
    ++it;
  }
  return count;
}

int EmitterObj::move01_type5(f32 speed, int isMove) {
  move_common_cas_update(unknown98);
  move01_common_posVec_emitter();
  int count = 0;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end();) {
    ParticleObj *particle;
    if (localUpdateParticleObjLgt(particle, it, speed, isMove, count)) {
      continue;
    }
    particle->move01_common_keyframe(this, speed, 0);
    particle->move01_common_posVec(this, 0);
    ParticleManager::get()->update_plight(particle, this);
    ++it;
  }
  return count;
}

int EmitterObj::move01_type12(f32 speed, int isMove) {
  int count = 0;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end();) {
    ParticleObj *particle;
    if (unknown015(this, particle, it, speed, isMove, count)) {
      continue;
    }
    ++it;
  }
  return count;
}

int EmitterObj::move01_type0(f32 speed, int isMove) {
  EmitterArg *arg = unknown98;
  move_common_cas_update(arg);
  if (getParentParticleState() == 1) {
    if (!unknown80->getExtParam().getEmParent()->isRenderCheck()) {
      return -1;
    }
  } else if (m_pGpuCheck != nullptr) {
    mm::Vec3 position = unknownc0->unknown10.unknown004();
    if (unknown98 != nullptr) {
      position.x = unknown98->unknown14.x + position.x;
      position.y = unknown98->unknown14.y + position.y;
      position.z = unknown98->unknown14.z + position.z;
    }
    m_pGpuCheck->setWorldPos(position, unknown318);
    if (!isRenderCheck()) {
      return -1;
    }
  }
  if (m_param.unknown94 < unknown98->unknown76) {
    return 0;
  }
  move01_common_posVec_emitter();
  mm::Vec3 start;
  mm::Vec3 end;
  move_field_begin(arg, start, end);
  int count = 0;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end();) {
    ParticleObj *particle;
    if (unknown015(this, particle, it, speed, isMove, count)) {
      continue;
    }
    particle->move01_common_posVec(this, 1);
    particle->move_field_clip(this, start, end);
    particle->moveFlowMap(this, isMove);
    ++it;
  }
  return count;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: EmitterObj::move01_type9 (0x7100922f3c), which does not match with the search written in place.
static inline ParticleObj *findLongLifeParticle(IntrusiveList<ParticleObj> &list) {
  for (IntrusiveList<ParticleObj>::iterator it = list.begin(); it != list.end(); ++it) {
    ParticleObj &particle = *it;
    if (particle.m_particleParam.unknownb0 > 100) {
      return &particle;
    }
  }
  return nullptr;
}

int EmitterObj::move01_type9(f32 speed, int isMove) {
  ParticleObj *first = findLongLifeParticle(unknown40);
  if (first != nullptr) {
    first->move01_common_keyframe_uv23(this, 1, speed);
  }
  move01_common_posVec_emitter();
  ParticleObj *prev = nullptr;
  ParticleObj *prev2 = nullptr;
  ParticleObj *particle;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end();) {
    particle = &*it;
    if (particle->move_common_wait(isMove, speed)) {
      ++it;
      continue;
    }
    if (particle != first) {
      if (particle->move_common_life(isMove, speed)) {
        ++it;
        remove_particle_free_tbl(particle);
        continue;
      }
      particle->m_particleParam.unknowna8 += speed;
      particle->m_extParam->unknown110 = prev;
      if (particle->m_extParam->unknown108_u8 == 0) {
        if (prev2 != nullptr) {
          prev2->m_extParam->unknown120 = particle;
        }
        if (prev != nullptr) {
          prev->m_extParam->unknown118 = particle;
        }
        particle->move01_common_keyframe(this, speed, 1);
        particle->move01_common_posVec(this, 0);
        particle->move01_common_keyframe_uv23(this, 0, speed);
        particle->moveFlowMap(this, isMove);
        prev2 = prev;
        prev = particle;
      }
    }
    ++it;
  }
  return 0;
}

void ParticleObj::emitter_create_local_common_grav_wind(EmitterObj *emitter) {
  unknown004 *gravity = emitter->unknown1c8;
  if (gravity != nullptr) {
    m_extParam->unknown20 = gravity->unknown14 + gravity->unknown18 * math::unknown001(emitter->unknown268);
    m_extParam->unknown10 = mm::Vec3::zero;
  }
  unknown012 *wind = emitter->unknown1f0;
  if (wind != nullptr) {
    mm::Vec3NA direction = wind->unknown0c;
    f32 strength = wind->unknown18;
    u32 mode = wind->unknown06;
    if (mode > 11 || ((1 << mode) & 0xd01) == 0) {
      const mm::Mat44 &matrix = emitter->unknownc0->unknown10;
      direction = mm::Vec3NA(direction.x * matrix.rows[0][0] + direction.y * matrix.rows[1][0] + direction.z * matrix.rows[2][0],
                             direction.x * matrix.rows[0][1] + direction.y * matrix.rows[1][1] + direction.z * matrix.rows[2][1],
                             direction.x * matrix.rows[0][2] + direction.y * matrix.rows[1][2] + direction.z * matrix.rows[2][2]);
    }
    m_extParam->unknown30 = mm::Vec3(direction.x * strength, direction.y * strength, direction.z * strength);
  }
  unknown013 *noise = emitter->unknown1f8;
  if (noise != nullptr) {
    m_extParam->unknown40 = mm::Vec3::zero;
  }
}

void ParticleObj::calcGravity(EmitterObj *emitter, f32 speed, mm::Vec3 &result) {
  unknown004 *gravity = emitter->unknown1c8;
  if (gravity != nullptr) {
    if (move_common_check_begin_end(emitter, gravity->unknown00, gravity->unknown02, gravity->unknown04)) {
      ExtObj *ext = m_extParam;
      f32 force = ext->unknown20 * speed * emitter->getEmitterScale();
      f32 x = ext->unknown10.x + force * gravity->unknown08;
      f32 y = ext->unknown10.y + force * gravity->unknown0c;
      f32 z = ext->unknown10.z + force * gravity->unknown10;
      ext->unknown10.x = x;
      ext->unknown10.y = y;
      ext->unknown10.z = z;
      result.x = x + result.x;
      result.y = y + result.y;
      result.z = z + result.z;
    }
  }
}

void ParticleObj::calcWind(EmitterObj *emitter, mm::Vec3 &result) {
  unknown012 *wind = emitter->unknown1f0;
  if (wind != nullptr) {
    f32 rate = move_common_check_begin_end_fin_fout(emitter, wind->unknown00, wind->unknown02, wind->unknown08, wind->unknown0a, wind->unknown04);
    f32 force = rate * emitter->getEmitterScale();
    if (force > 0.0f) {
      result.x += force * m_extParam->unknown30.x;
      result.y += force * m_extParam->unknown30.y;
      result.z += force * m_extParam->unknown30.z;
    }
  }
}

void ParticleObj::calcNoise(EmitterObj *emitter, mm::Vec3 &result) {
  unknown013 *noise = emitter->unknown1f8;
  if (noise != nullptr) {
    f32 rate = move_common_check_begin_end_fin_fout(emitter, noise->unknown00, noise->unknown02, noise->unknown08, noise->unknown0a, noise->unknown04);
    f32 force = rate * emitter->getEmitterScale();
    if (force > 0.0f) {
      mm::Vec3 turbulence;
      TurbulenceN::turb3d(turbulence, m_particleParam.unknown00, noise->unknown0c, noise->unknown10, noise->unknown06);
      m_extParam->unknown40 += turbulence;
      result.x += force * m_extParam->unknown40.x;
      result.y += force * m_extParam->unknown40.y;
      result.z += force * m_extParam->unknown40.z;
    }
  }
}

void ParticleObj::calcParRot(math::KeyFrameIP &keyFrame, f32 frame, EmitterObj *emitter, bool isCreate, f32 speed) {
  EmitterArg *arg = emitter->unknown98;
  if (arg->unknownc6 == 0) {
    return;
  }
  arg->get_kf(&keyFrame, arg->unknownc6, 6, frame, m_extParam->unknown214[2], &m_extParam->unknown190[2], &m_particleParam.unknownc8[2], emitter->unknown2b8[2]);
  if (arg->unknownc5 == 0 && isCreate) {
    keyFrame.keyrand_get_ip3(&m_particleParam.unknown84, &m_extParam->unknown190[2], emitter->unknown268);
    return;
  }
  mm::Vec3 rotation;
  keyFrame.keyrand_get_ip3(&rotation, &m_extParam->unknown190[2], emitter->unknown268);
  rotation.x *= speed;
  rotation.y *= speed;
  rotation.z *= speed;
  if (arg->unknownc5 != 1) {
    if (arg->unknownc5 != 2) {
      return;
    }
    u8 flip = m_particleParam.unknownb2;
    if (flip & 1) {
      rotation.x = -rotation.x;
    }
    if (flip & 2) {
      rotation.y = -rotation.y;
    }
    if (flip & 4) {
      rotation.z = -rotation.z;
    }
  }
  m_particleParam.unknown84.x = unknown007(rotation.x + m_particleParam.unknown84.x);
  m_particleParam.unknown84.y = unknown007(rotation.y + m_particleParam.unknown84.y);
  m_particleParam.unknown84.z = unknown007(rotation.z + m_particleParam.unknown84.z);
}

void ParticleObj::calcParPivot(math::KeyFrameIP &keyFrame, f32 frame, EmitterObj *emitter) {
  u16 offset = emitter->unknown98->unknowne2;
  if (offset != 0) {
    emitter->unknown98->get_kf(&keyFrame, offset, 6, frame, m_extParam->unknown214[3], &m_extParam->unknown190[3], &m_particleParam.unknownc8[3], emitter->unknown2b8[3]);
    keyFrame.keyrand_get_ip3(&m_particleParam.unknown90, &m_extParam->unknown190[3], emitter->unknown268);
  }
}

// 0x710092b7ec: the per-frame version of the colors of EmitterManager::createRGB01 (keyframe channels 9 and 10).
void ParticleObj::calcMatColor(f32 frame, math::KeyFrameIP &keyFrame, EmitterObj *emitter, f32 emitterFrame, bool isCreate) {
  EmitterArg *arg = emitter->unknown98;
  u8 hasColor2 = arg->unknown1fc;
  f32 colorScale = m_extParam->unknown170;
  mm::Vec3 color(colorScale, colorScale, colorScale);
  mm::Vec3 color2(colorScale, colorScale, colorScale);
  bool isColor = false;
  bool isColor2 = false;
  u16 offset = arg->unknown20c;
  if (offset != 0) {
    arg->get_kf(&keyFrame, offset, hasColor2 == 0 ? 6 : 12, frame, m_extParam->unknown214[10], &m_extParam->unknown190[9], &m_particleParam.unknownc8[9], emitter->unknown2b8[9]);
    keyFrame.setup_keyrand(&m_extParam->unknown190[9], hasColor2 == 0 ? 3 : 6, emitter->unknown268);
    keyFrame.mul_ip3_col(&color, 0);
    if (hasColor2 != 0) {
      keyFrame.mul_ip3_col(&color2, 6);
      isColor2 = true;
    }
    isColor = true;
  }
  if (isCreate) {
    u32 value = arg->unknown208;
    if ((value & 0xffff) != 0) {
      color.x = m_extParam->unknown150.x * color.x;
      color.y = m_extParam->unknown150.y * color.y;
      color.z = m_extParam->unknown150.z * color.z;
      if (hasColor2 != 0) {
        color2.x = m_extParam->unknown160.x * color2.x;
        color2.y = m_extParam->unknown160.y * color2.y;
        color2.z = m_extParam->unknown160.z * color2.z;
        isColor2 = true;
      }
      isColor = true;
    } else if ((value >> 16) != 0) {
      arg->get_kf(
          &keyFrame, static_cast<u16>(value >> 16), hasColor2 == 0 ? 6 : 12, emitterFrame, emitter->unknown250[5], &emitter->unknown220[2], &m_particleParam.unknownc8[9], emitter->unknown2b8[9]);
      keyFrame.setup_keyrand(&emitter->unknown220[2], hasColor2 == 0 ? 3 : 6, emitter->unknown268);
      keyFrame.mul_ip3_col(&color, 0);
      if (hasColor2 != 0) {
        keyFrame.mul_ip3_col(&color2, 6);
        isColor2 = true;
      }
      isColor = true;
    }
  }
  bool isFirst = false;
  bool isSecond = false;
  if (isColor) {
    m_extParam->unknown130 = color;
    isFirst = true;
  }
  if (isColor2) {
    m_extParam->unknown140 = color2;
    isSecond = true;
  }
  f32 alpha = 1.0f;
  bool isAlpha = false;
  if (arg->unknown212 != 0) {
    arg->get_kf(&keyFrame, arg->unknown212, 2, frame, m_extParam->unknown214[11], &m_extParam->unknown190[10], &m_particleParam.unknownc8[10], emitter->unknown2b8[10]);
    alpha = keyFrame.keyrand_get_ip1(&m_extParam->unknown190[10], emitter->unknown268);
    isAlpha = true;
  }
  if (arg->unknown20e != 0) {
    alpha = m_extParam->unknown178 * alpha;
    isAlpha = true;
  } else if (arg->unknown210 != 0) {
    arg->get_kf(&keyFrame, arg->unknown210, 2, emitterFrame, emitter->unknown250[6], &emitter->unknown220[3], &m_particleParam.unknownc8[10], emitter->unknown2b8[10]);
    alpha = keyFrame.keyrand_get_ip1(&emitter->unknown220[3], emitter->unknown268) * alpha;
    isAlpha = true;
  }
  if (isAlpha) {
    m_extParam->unknown174 = alpha;
    isFirst = true;
    if (hasColor2 != 0) {
      isSecond = true;
    }
  }
  calcExternalColor(color, emitter, alpha, isFirst, isSecond);
}

void ParticleObj::calcParSize(int isMove, EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame, f32 emitterFrame, bool isCreate) {
  if (isMove != 0) {
    return;
  }
  EmitterArg *arg = emitter->unknown98;
  f32 scale = emitter->getEmitterScale() * m_particleParam.unknownb4;
  mm::Vec3NA size(scale, scale, scale);
  u16 offset = arg->unknowna8;
  if (offset != 0) {
    arg->get_kf(&keyFrame, offset, 6, frame, m_extParam->unknown214[1], &m_extParam->unknown190[1], &m_particleParam.unknownc8[1], emitter->unknown2b8[1]);
    keyFrame.keyrand_mul_ip3(&size, &m_extParam->unknown190[1], emitter->unknown268);
  } else {
    size.x = m_particleParam.unknown6c.x * scale;
    size.y = m_particleParam.unknown6c.y * scale;
    size.z = m_particleParam.unknown6c.z * scale;
  }
  if (isCreate) {
    u32 value = arg->unknowna4;
    if ((value & 0xffff) != 0) {
      size.x = size.x * m_particleParam.unknown78.x;
      size.y = size.y * m_particleParam.unknown78.y;
      size.z = size.z * m_particleParam.unknown78.z;
    } else if ((value >> 16) != 0) {
      arg->get_kf(&keyFrame, static_cast<u16>(value >> 16), 6, emitterFrame, emitter->unknown250[4], &emitter->unknown220[1], &m_particleParam.unknownc8[1], emitter->unknown2b8[1]);
      keyFrame.keyrand_mul_ip3(&size, &emitter->unknown220[1], emitter->unknown268);
    }
  }
  if (m_particleParam.isValidScale()) {
    size.x = size.x * m_particleParam.unknownbc.x;
    size.y = size.y * m_particleParam.unknownbc.y;
    size.z = size.z * m_particleParam.unknownbc.z;
  }
  m_particleParam.unknown60 = size;
}

void ParticleObj::calcNewton(EmitterObj *emitter, mm::Vec3 &result) {
  unknown005 *newton = emitter->unknown1d0;
  if (newton != nullptr) {
    if (move_common_check_begin_end(emitter, newton->unknown00, newton->unknown02, newton->unknown04)) {
      mm::Vec3 direction;
      direction.x = m_particleParam.unknown00.x - emitter->unknown1e0.x;
      direction.y = m_particleParam.unknown00.y - emitter->unknown1e0.y;
      direction.z = m_particleParam.unknown00.z - emitter->unknown1e0.z;
      f32 distanceSquared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
      f32 distance = sqrtf(distanceSquared);
      if (distance > newton->unknown14) {
        f32 strength = newton->unknown18;
        f32 power = powf(distance, newton->unknown1c);
        f32 length = sqrtf(distanceSquared);
        strength = strength * power;
        if (length <= 1e-06f) {
          direction = mm::Vec3::zero;
        } else {
          f32 inverse = 1.0f / length;
          direction.x = direction.x * inverse;
          direction.y = direction.y * inverse;
          direction.z = direction.z * inverse;
        }
        mm::Vec3 force = direction * strength;
        ExtObj *ext = m_extParam;
        ext->unknown90 -= force;
      }
      result.x = m_extParam->unknown90.x + result.x;
      result.y = m_extParam->unknown90.y + result.y;
      result.z = m_extParam->unknown90.z + result.z;
    }
  }
}

void ParticleObj::calcIsFit(int isFit, EmitterObj *emitter, mm::Vec3 &direction) {
  // The original reads the fit mode of the emitter argument even when the argument is null (original bug, reproduced).
  if (isFit != 0 && (emitter->unknown98 == nullptr || emitter->unknown98->unknown00 != 4) && (emitter->unknown98->unknownc4 == 8 || emitter->unknown98->unknownc4 == 9)) {
    if (emitter->unknown98->unknown08.unknown01 != 0 && emitter->unknown80 != nullptr && emitter->unknown80->getExtParam().getEmParent() != nullptr &&
        emitter->unknown88 == emitter->unknown80->unknown138 && emitter->unknown80->getExtParam().getEmParent()->unknown98 != nullptr &&
        (emitter->unknown80->getExtParam().getEmParent()->unknown98->unknownc4 & 8) != 0) {
      m_particleParam.unknown84.x = emitter->unknown80->m_particleParam.unknown84.x;
      m_particleParam.unknown84.y = emitter->unknown80->m_particleParam.unknown84.y;
    } else {
      calc_fit(m_particleParam.unknown84.x, m_particleParam.unknown84.y, &direction);
    }
  }
}

void ParticleObj::calcSpeedKeyframe(EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame, f32 emitterFrame) {
  unknown006 *speed = emitter->unknown1c0;
  if (speed == nullptr) {
    return;
  }
  EmitterArg *arg = emitter->unknown98;
  if (emitter->unknown280 > 1.0f) {
    f32 start = frame - emitter->unknown280 * m_particleParam.unknownac;
    if (start <= 0.0f) {
      start = 1.0f;
    }
    if (speed->unknown0c != 0) {
      m_particleParam.unknownc8[0] = arg->unknown004() + speed->unknown0c;
    } else if (speed->unknown08 != 0) {
      m_particleParam.unknownc8[0] = arg->unknown004() + speed->unknown08;
    } else if (speed->unknown0a != 0) {
      m_particleParam.unknownc8[0] = arg->unknown004() + speed->unknown0a;
    }
    m_particleParam.unknown9c.x = 0.0f;
    while (start <= frame) {
      m_particleParam.unknown9c.x += unknown009(this, emitter, speed, arg, keyFrame, frame, emitterFrame) * emitter->getEmitterScale();
      start += 1.0f;
    }
  } else {
    m_particleParam.unknown9c.x = unknown009(this, emitter, speed, arg, keyFrame, frame, emitterFrame) * emitter->getEmitterScale();
  }
}

void ParticleObj::move_type1_fit(int index, ParticleObj *particle, ParticleObj **table, EmitterObj *emitter) {
  if (emitter->unknown98 != nullptr && emitter->unknown98->unknown00 == 4) {
    return;
  }
  if (emitter->unknown98->unknownc4 > 12 || ((1 << emitter->unknown98->unknownc4) & 0x1300) == 0) {
    return;
  }
  mm::Vec3 direction;
  if (index != 0 && table[index - 1] != nullptr) {
    direction.x = particle->m_particleParam.unknown00.x - table[index - 1]->m_particleParam.unknown00.x;
    direction.y = particle->m_particleParam.unknown00.y - table[index - 1]->m_particleParam.unknown00.y;
    direction.z = particle->m_particleParam.unknown00.z - table[index - 1]->m_particleParam.unknown00.z;
  } else if (table[index + 1] != nullptr) {
    direction.x = table[index + 1]->m_particleParam.unknown00.x - particle->m_particleParam.unknown00.x;
    direction.y = table[index + 1]->m_particleParam.unknown00.y - particle->m_particleParam.unknown00.y;
    direction.z = table[index + 1]->m_particleParam.unknown00.z - particle->m_particleParam.unknown00.z;
  } else {
    direction = mm::Vec3::zero;
  }
  if (direction.x != 0.0f || direction.y != 0.0f || direction.z != 0.0f) {
    calc_fit(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, &direction);
  }
}

void ParticleObj::move_type1_fit(ParticleObj *first, ParticleObj *particle, EmitterObj *emitter, mm::Vec3NA *result) {
  if (emitter->unknown98 != nullptr && emitter->unknown98->unknown00 == 4) {
    return;
  }
  if (emitter->unknown98->unknownc4 > 12 || ((1 << emitter->unknown98->unknownc4) & 0x1300) == 0) {
    return;
  }
  mm::Vec3 direction;
  ParticleObj *previous = particle->unknown08 == particle ? nullptr : static_cast<ParticleObj *>(particle->unknown08);
  if (previous != nullptr && previous != first) {
    direction.x = particle->m_particleParam.unknown00.x - previous->m_particleParam.unknown00.x;
    direction.y = particle->m_particleParam.unknown00.y - previous->m_particleParam.unknown00.y;
    direction.z = particle->m_particleParam.unknown00.z - previous->m_particleParam.unknown00.z;
  } else {
    ParticleObj *next = static_cast<ParticleObj *>(particle->unknown00);
    if (next != particle && next != nullptr) {
      direction.x = next->m_particleParam.unknown00.x - particle->m_particleParam.unknown00.x;
      direction.y = next->m_particleParam.unknown00.y - particle->m_particleParam.unknown00.y;
      direction.z = next->m_particleParam.unknown00.z - particle->m_particleParam.unknown00.z;
    } else {
      direction = mm::Vec3::zero;
    }
  }
  if (direction.x != 0.0f || direction.y != 0.0f || direction.z != 0.0f) {
    calc_fit(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, &direction);
    result->x = particle->m_particleParam.unknown84.x;
    result->y = particle->m_particleParam.unknown84.y;
  }
}

void ParticleObj::calcSpeed(EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame) {
  unknown006 *speed = emitter->unknown1c0;
  if (speed == nullptr) {
    return;
  }
  if (speed->unknown0c != 0) {
    emitter->unknown98->get_kf(&keyFrame, speed->unknown0c, 2, frame, m_extParam->unknown214[0], &m_extParam->unknown190[0], &m_particleParam.unknownc8[0], emitter->unknown2b8[0]);
    m_particleParam.unknown9c.x = keyFrame.keyrand_get_ip1(&m_extParam->unknown190[0], emitter->unknown268) * emitter->getEmitterScale();
  } else {
    m_particleParam.unknown9c.x = m_particleParam.unknown9c.y * emitter->getEmitterScale();
  }
}

void ParticleObj::calcTurb(mm::Vec3 &result, f32 frequency, f32 amplitude, int octaves) { TurbulenceN::turb3d(result, m_particleParam.unknown00, frequency, amplitude, octaves); }

void ParticleObj::calcExternalColor(mm::Vec3 &color, EmitterObj *emitter, f32 &alpha, int isFirst, int isSecond) {
  if (emitter->unknown98->unknown109 != 0) {
    color.x = m_extParam->unknown130.x * emitter->m_param.unknown40.r;
    color.y = m_extParam->unknown130.y * emitter->m_param.unknown40.g;
    color.z = m_extParam->unknown130.z * emitter->m_param.unknown40.b;
    alpha = m_extParam->unknown174 * emitter->m_param.unknown40.a;
    m_extParam->unknown17c_u32 = Utility::conv_rgba(&color, alpha);
  } else if (isFirst != 0) {
    m_extParam->unknown17c_u32 = Utility::conv_rgba(&m_extParam->unknown130, m_extParam->unknown174);
  }
  if (isSecond != 0) {
    mm::Vec3 second;
    second.x = m_extParam->unknown140.x * emitter->m_param.unknown40.r;
    second.y = m_extParam->unknown140.y * emitter->m_param.unknown40.g;
    second.z = m_extParam->unknown140.z * emitter->m_param.unknown40.b;
    m_extParam->unknown180_u32 = Utility::conv_rgba(&second, m_extParam->unknown174 * emitter->m_param.unknown40.a);
  }
}

void ParticleObj::calc_fit(f32 &pitch, f32 &yaw, const mm::Vec3 *direction) {
  f32 y = direction->y;
  f32 length = sqrtf(direction->x * direction->x + direction->z * direction->z);
  pitch = -atan2f(y, length);
  yaw = atan2f(direction->x, direction->z);
}

bool ParticleObj::move_common_wait(int isMove, f32 speed) {
  if (isMove == 0) {
    return false;
  }
  if (m_particleParam.unknownb3 != 0) {
    int step = 1;
    if (0 < static_cast<int>(speed)) {
      step = static_cast<int>(speed);
    }
    m_particleParam.unknownb3 -= step;
    return true;
  }
  return false;
}

bool ParticleObj::move_common_life(int isMove, f32 speed) {
  if (isMove == 0) {
    return false;
  }
  if (m_particleParam.unknownb0 == 0x7fff) {
    return false;
  }
  s16 step = static_cast<s16>(speed);
  if (step < 1) {
    step = 1;
  }
  m_particleParam.unknownb0 -= step;
  if (static_cast<s16>(m_particleParam.unknownb0) < 1) {
    m_particleParam.unknownb0 = 0;
    return true;
  }
  return false;
}

bool EmitterObj::localUpdateParticleObjLgt(ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count) {
  particle = it.get();
  if (particle->move_common_wait(isMove, speed)) {
    ++it;
    return true;
  }
  if (particle->move_common_life(isMove, speed)) {
    ++it;
    remove_particle_free_tbl(particle);
    return true;
  }
  count++;
  particle->m_particleParam.unknowna8 += speed;
  return false;
}

bool EmitterObj::localUpdateParticleObjMdl(ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count) {
  particle = it.get();
  if (particle->move_common_wait(isMove, speed)) {
    ++it;
    return true;
  }
  if (particle->move_common_life(isMove, speed)) {
    ++it;
    remove_particle_free_tbl(particle);
    return true;
  }
  count++;
  particle->m_particleParam.unknowna8 += speed;
  return false;
}

bool EmitterObj::localUpdateParticleObj(ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count) {
  particle = it.get();
  if (0.0001f < speed) {
    particle->m_particleParam.unknown10 = particle->m_particleParam.unknown00;
  }
  if (particle->move_common_wait(isMove, speed)) {
    ++it;
    return true;
  }
  if (particle->move_common_life(isMove, speed)) {
    ++it;
    remove_particle_free_tbl(particle);
    return true;
  }
  count++;
  particle->m_particleParam.unknowna8 += speed;
  return false;
}

ParticleObj *EmitterObj::move_type1_sort(ParticleObj **table, EmitterObj *emitter) {
  if (table != nullptr) {
    memset(table, 0, sizeof(ParticleObj *) * 100);
  }
  ParticleObj *top = nullptr;
  for (IntrusiveList<ParticleObj>::iterator it = emitter->unknown40.begin(); it != emitter->unknown40.end(); ++it) {
    ParticleObj &particle = *it;
    if (table != nullptr) {
      if (particle.m_particleParam.unknownb0 > 100) {
        top = &particle;
      } else {
        table[static_cast<s16>(particle.m_particleParam.unknownb0) - 1] = &particle;
      }
    } else if (particle.m_particleParam.unknownb0 > 100) {
      return &particle;
    }
  }
  return top;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: ParticleObj::move_field_clip (0x7100929e0c). Forms tried without it, both without a match: two locals for the edge values, and the whole interpolation as one expression.
static inline f32 lerpValue(f32 a, f32 b, f32 t) {
  const f32 end = t * b;
  return (1.0f - t) * a + end;
}

void ParticleObj::move_field_clip(EmitterObj *emitter, mm::Vec3 &start, mm::Vec3 &end) {
  if (emitter->unknown270[0] == 0) {
    return;
  }
  CamParam &camParam = ParticleManager::get()->getCamParam();
  f32 oldX = m_particleParam.unknown00.x;
  f32 oldZ = m_particleParam.unknown00.z;
  mm::Mat34 &rotation = camParam.unknownc0;
  rotation.unknown004(0.0f);
  f32 offsetX = m_particleParam.unknown00.x - start.x;
  f32 offsetZ = m_particleParam.unknown00.z - start.z;
  f32 localX = offsetX * rotation.rows[0][0] - offsetZ * rotation.rows[1][0];
  f32 localZ = offsetX * rotation.rows[1][0] + offsetZ * rotation.rows[1][1];
  if (emitter->unknown190 > 0.0f) {
    while (localX < -end.x) {
      localX += emitter->unknown190;
    }
    while (localX > end.x) {
      localX -= emitter->unknown190;
    }
  }
  if (emitter->unknown198 > 0.0f) {
    while (localZ < -end.z) {
      localZ += emitter->unknown198;
    }
    while (localZ > end.z) {
      localZ -= emitter->unknown198;
    }
  }
  f32 rotatedX = localX * rotation.rows[0][0] - localZ * rotation.rows[0][1];
  f32 rotatedZ = localX * rotation.rows[0][1] + localZ * rotation.rows[1][1];
  // The two locals keep the game's operand order: the previous x is loaded after start.x and before the difference is formed.
  const f32 startX = start.x;
  const f32 previousX = m_particleParam.unknown10.x;
  m_particleParam.unknown00.x = startX + rotatedX;
  m_particleParam.unknown00.z = rotatedZ + start.z;
  const f32 deltaX = oldX - m_particleParam.unknown00.x;
  const f32 deltaZ = oldZ - m_particleParam.unknown00.z;
  m_particleParam.unknown10.x = previousX + deltaX;
  m_particleParam.unknown10.z = deltaZ + m_particleParam.unknown10.z;
  if (emitter->unknown270[0] >= 2) {
    f32 bottom = start.y;
    f32 top = end.y;
    if (emitter->unknown270[0] == 3) {
      f32 u = (m_particleParam.unknown00.x - start.x) * emitter->unknown1a0;
      f32 v = (m_particleParam.unknown00.z - start.z) * emitter->unknown1a4;
      f32 height = lerpValue(lerpValue(emitter->unknown1a8, emitter->unknown1ac, u), lerpValue(emitter->unknown1b0, emitter->unknown1b4, u), v);
      bottom += height;
      top += height;
    }
    if (emitter->unknown194 > 0.0f) {
      while (m_particleParam.unknown00.y < bottom) {
        m_particleParam.unknown00.y += emitter->unknown194;
        m_particleParam.unknown10.y += emitter->unknown194;
      }
      while (m_particleParam.unknown00.y > top) {
        m_particleParam.unknown00.y -= emitter->unknown194;
        m_particleParam.unknown10.y -= emitter->unknown194;
      }
    }
  }
}

void EmitterObj::move_field_begin(EmitterArg *arg, mm::Vec3 &start, mm::Vec3 &end) {
  if (unknown270[0] == 0) {
    return;
  }
  CamParam &camParam = ParticleManager::get()->getCamParam();
  start.x = unknownc0->unknown10.rows[3][0];
  start.z = unknownc0->unknown10.rows[3][2];
  if (unknown270[0] == 2) {
    start.y = unknown1a0 * camParam.unknown40.rows[2][1] + camParam.unknown40.rows[3][1];
  } else {
    start.y = 0.0f;
  }
  start.y += arg->unknown14.y;
  start.y -= unknown194 * 0.5f;
  end.y = start.y + unknown194;
  end.x = unknown190 * 0.5f;
  end.z = unknown198 * 0.5f;
  if (unknown270[0] == 3) {
    f32 centerX = unknownc0->unknown10.rows[3][0];
    f32 centerZ = unknownc0->unknown10.rows[3][2];
    f32 halfX = unknown190 * 0.5f;
    f32 halfZ = unknown198 * 0.5f;
    mm::Vec3 corner(centerX, camParam.unknown40.rows[3][1] + unknown19c, centerZ);
    corner.x -= halfX;
    corner.z -= halfZ;
    unknown1a8 = check_ground(corner, 0.0f, nullptr);
    corner.x = centerX + halfX;
    unknown1ac = check_ground(corner, 0.0f, nullptr);
    corner.x = centerX - halfX;
    corner.z = centerZ + halfZ;
    unknown1b0 = check_ground(corner, 0.0f, nullptr);
    corner.x = centerX + halfX;
    unknown1b4 = check_ground(corner, 0.0f, nullptr);
  }
}

void EmitterObj::move_common_cas_update(EmitterArg *arg) {
  calc_start2goal_axis(unknownc0->unknown10, unknownc0->unknown88, this, arg->unknown10, 0, false);
  mm::unknown004(unknownc0->unknown50, unknownc0->unknown10);
}

bool ParticleObj::move_common_check_begin_end(EmitterObj *emitter, u16 begin, u16 end, int mode) {
  f32 frame;
  if (static_cast<u32>(mode) < 2) {
    frame = emitter->unknown18c;
  } else {
    frame = m_particleParam.unknowna8 * m_particleParam.unknownac;
  }
  u16 current = static_cast<u16>(frame);
  if (current >= begin && (end == 0 || current <= end)) {
    return true;
  }
  return false;
}

f32 ParticleObj::move_common_check_begin_end_fin_fout(EmitterObj *emitter, u16 begin, u16 end, u16 fadeIn, u16 fadeOut, int mode) {
  f32 frame;
  if (static_cast<u32>(mode) < 2) {
    frame = emitter->unknown18c;
  } else {
    frame = m_particleParam.unknowna8 * m_particleParam.unknownac;
  }
  u16 current = static_cast<u16>(frame);
  if (current < begin) {
    return 0.0f;
  }
  if (end != 0 && current > end) {
    return 0.0f;
  }
  u16 remain = current >= end - fadeOut ? current + fadeOut - end : -1;
  u16 elapsed = current - begin;
  if (elapsed < fadeIn && fadeIn != 0) {
    return mm::clamp(0.0f, static_cast<f32>(elapsed) / static_cast<f32>(fadeIn), 1.0f);
  }
  if (fadeOut == 0 || remain > fadeOut) {
    return 1.0f;
  }
  return mm::clamp(0.0f, 1.0f - static_cast<f32>(remain) / static_cast<f32>(fadeOut), 1.0f);
}

void ParticleObj::move_common_check_begin_end_sub(EmitterObj *emitter, int mode, u16 &begin, u16 &end) {
  if (static_cast<u32>(mode) < 2) {
    begin = static_cast<int>(emitter->unknown18c);
    end = emitter->unknown188;
    return;
  }
  begin = static_cast<int>(m_particleParam.unknowna8 * m_particleParam.unknownac);
  end = static_cast<int>(static_cast<s16>(m_particleParam.unknownb0) * m_particleParam.unknownac);
}

void ParticleObj::moveFlowMap(EmitterObj *emitter, int isMove) {
  if (isMove != 0) {
    f32 position = m_extParam->unknown22c + m_extParam->unknowne4.unknown18;
    while (1.0f < position) {
      position -= 1.0f;
    }
    m_extParam->unknown22c = position;
    if (1e-06f < m_extParam->unknown22c) {
      m_extParam->unknown230 = 1;
    }
  }
}

f32 ParticleObj::move_common_keyframe_life(EmitterObj *emitter) {
  f32 life = m_particleParam.unknowna8;
  f32 frame = life * m_particleParam.unknownac;
  if (m_particleParam.unknownb0 == 0x7fff) {
    if (emitter->unknown182 != 0 && emitter->unknown180 != 0) {
      frame = static_cast<int>((emitter->unknown182 | 0x10000) - emitter->unknown181);
    }
    if (32768.0f < life) {
      m_particleParam.unknowna8 = life - 16384.0f;
    }
  }
  return frame;
}

} // namespace emitter
} // namespace ptlib
