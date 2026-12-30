#include <math.h>
#include <string.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat33.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/emitter/particle_emitter_ext.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/emitter/particle_emitter_particle.h"
#include "ptlib/math/particle_keyframe_ip.h"
#include "ptlib/particle_math.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_stream.h"
#include "types.h"

namespace ptlib {
namespace renderer {
class RenderSet;
} // namespace renderer

namespace emitter {

void EmitterArg::get_kf(math::KeyFrameIP *ip, u16 offset, int num, f32 frame, s16 &loopFrame, math::EPkey *epkey, f32 **ppKey, f32 *pLoopTop) {
  f32 *key = *ppKey;
  if (key == nullptr) {
    ip->unknown00 = nullptr;
    ip->unknown08 = nullptr;
    ip->unknown10 = 0.0f;
    return;
  }
  f32 t = loopFrame + frame;
  if (t < 0.0f) {
    t += 16384.0f;
    loopFrame += 0x4000;
  }
  if (t >= 0.0f && t < 1.0f) {
    t = 1.0f;
  }
  f32 *next = nullptr;
  bool isLoop = false;
  while (*key >= 0.0f) {
    next = key + num + 1;
    if (*key <= t && t < *next) {
      break;
    }
    if (*next < 0.0f) {
      if (*next + *key > 0.0f) {
        loopFrame += static_cast<s16>(*next);
        isLoop = true;
        t += *next;
        if (pLoopTop != nullptr) {
          next = pLoopTop;
        } else {
          next = unknown003(offset);
        }
      } else {
        break;
      }
    }
    key = next;
  }
  if (key != nullptr) {
    *ppKey = key;
  }
  if (isLoop && epkey != nullptr) {
    epkey->unknown00 = static_cast<int>(*key);
    epkey->unknown04 = epkey->unknown08;
  }
  ip->unknown00 = key + 1;
  if (*next < 0.0f) {
    ip->unknown08 = key + 1;
    ip->unknown10 = 0.0f;
    return;
  }
  ip->unknown08 = next + 1;
  ip->unknown10 = (t - *key) / (*next - *key);
}

void EmitterObj::calc_follow_pos(mm::Vec3 &result, const EmitterObj *, const ParticleObj *particle, int type, CamParam *camParam) {
  result = particle->unknown10;
  if (particle->m_extParam == nullptr || particle->m_extParam->m_emParent == nullptr || particle->m_extParam->m_emParent->unknown98 == nullptr) {
    return;
  }
  EmitterArg *arg = particle->m_extParam->m_emParent->unknown98;
  if (type == 2) {
    calc_par2(result, particle, arg, camParam);
  }
  if (arg->unknown08 == 0) {
    return;
  }
  if (arg->unknown09 != 0) {
    mm::Mat44 rotation;
    rotation = particle->m_extParam->m_emParent->unknownc0->unknown10;
    mm::unknown029(result, rotation, result);
  } else if (particle->unknown60.w != 1.0f) {
    mm::Mat44 rotation;
    mm::quatToMatrix(rotation, particle->unknown60);
    mm::unknown029(result, rotation, result);
  }
  result += particle->m_extParam->m_emParent->unknownc0->unknown10.unknown004();
}

f32 EmitterObj::check_ground(const mm::Vec3 &pos, f32 depth, f32 *rotate) {
  mm::Vec3 normal;
  mm::Vec3 outPos;
  outPos.y = -80.0f;
  mm::Vec3 end(pos.x, pos.y - depth, pos.z);
  bool isHit = ParticleManager::getPtr()->testLineGround(normal, outPos, pos, end);
  f32 groundY = outPos.y;
  if (isHit) {
    if (rotate != nullptr) {
      f32 x = normal.x;
      f32 y = normal.y;
      f32 z = normal.z;
      rotate[0] = atan2f(sqrtf(x * x + z * z), y);
      rotate[1] = atan2f(x, z);
    }
#line 704 "ptlib/emitter/particle_emitter.cpp"
    MM_ASSERT(!outPos.isError());
  } else if (!mm::isValidFloat(groundY)) {
    groundY = -80.0f;
  }
  return groundY;
}

void EmitterObj::check_ground_col(EmitterObj *emitter, const mm::Vec3 &pos, int index) {
  mm::Vec3 end(pos.x, pos.y - 10.0f, pos.z);
  mm::Col4 color;
  if (ParticleManager::getPtr()->testLineGroundColor(color, pos, end)) {
    emitter->m_param.unknown40 = color;
  }
}

bool EmitterObj::tryInverseMat33(const mm::Mat33 &matrix, mm::Mat33 &result) {
  result.rows[0][0] = matrix.rows[1][1] * matrix.rows[2][2] - matrix.rows[1][2] * matrix.rows[2][1];
  result.rows[1][0] = -(matrix.rows[1][0] * matrix.rows[2][2] - matrix.rows[1][2] * matrix.rows[2][0]);
  result.rows[2][0] = matrix.rows[1][0] * matrix.rows[2][1] - matrix.rows[1][1] * matrix.rows[2][0];
  f32 det = matrix.rows[0][0] * result.rows[0][0] + matrix.rows[0][1] * result.rows[1][0] + matrix.rows[0][2] * result.rows[2][0];
  if (det <= 1.0e-6f) {
    return false;
  }
  result.rows[0][1] = -(matrix.rows[0][1] * matrix.rows[2][2] - matrix.rows[0][2] * matrix.rows[2][1]);
  result.rows[0][2] = matrix.rows[0][1] * matrix.rows[1][2] - matrix.rows[0][2] * matrix.rows[1][1];
  result.rows[1][1] = matrix.rows[0][0] * matrix.rows[2][2] - matrix.rows[0][2] * matrix.rows[2][0];
  result.rows[1][2] = -(matrix.rows[0][0] * matrix.rows[1][2] - matrix.rows[0][2] * matrix.rows[1][0]);
  result.rows[2][1] = -(matrix.rows[0][0] * matrix.rows[2][1] - matrix.rows[0][1] * matrix.rows[2][0]);
  result.rows[2][2] = matrix.rows[0][0] * matrix.rows[1][1] - matrix.rows[0][1] * matrix.rows[1][0];
  return true;
}

EmitterObj *EmitterObj::emitter_free() {
  unknown26c_4 = 1;
  unknownc0->unknown00 = nullptr;
  return static_cast<EmitterObj *>(unknown00);
}

void EmitterObj::calc_scale(mm::Vec3 *result, math::Vec3r *range, f32 scale, u32 &seed) {
  f32 x = range->unknown0c * math::unknown001(seed);
  f32 y = range->unknown10 * math::unknown001(seed);
  f32 z = range->unknown14 * math::unknown001(seed);
  result->x = (range->unknown00 + x) * scale;
  result->y = (range->unknown04 + y) * scale;
  result->z = (range->unknown08 + z) * scale;
}

void EmitterObj::emitter_set_param_sub_pos_only(EmitterParam *param) {
  if (unknown80 == nullptr) {
    memcpy(&m_param.unknown00, param, sizeof(unknown001));
  }
  ParticleManager::get()->update_model_spd(this, 1.0f);
}

void EmitterObj::emitter_alloc01_set_move(FxHeader *header, EmitterArg *arg) {
  m_move_type = MOVE_TYPE_UNKNOWN_0;
  unknownd4 = 1;
  switch (arg->unknown00) {
  case 1:
    m_move_type = MOVE_TYPE_UNKNOWN_2;
    break;
  case 4:
    m_move_type = MOVE_TYPE_UNKNOWN_4;
    break;
  case 5:
    m_move_type = MOVE_TYPE_UNKNOWN_5;
    break;
  case 9:
    m_move_type = MOVE_TYPE_UNKNOWN_3;
    break;
  case 0xc:
  case 0xd:
    m_move_type = MOVE_TYPE_UNKNOWN_6;
    break;
  default:
    m_move_type = MOVE_TYPE_UNKNOWN_1;
    break;
  }
}

f32 EmitterObj::calc_fade() {
  if (unknown182 != 0) {
    return static_cast<f32>(unknown181) / unknown182;
  }
  return 1.0f;
}

void *EmitterObj::lockStream(const DrDrawWorkInfoEF *info) { return unknown60->lockStream(info); }

void EmitterObj::unlockStream(const DrDrawWorkInfoEF *info, u32 count) { unknown60->unlockStream(info, count); }

void EmitterObj::renderStreamNum(renderer::RenderSet &renderSet, const DrDrawWorkInfoEF *info) {
  if (unknown60 != nullptr) {
    unknown60->renderStreamNum(renderSet, info);
  }
}

void EmitterObj::releaseStream() {
  if (unknown60 != nullptr) {
    unknown60->release();
  }
}

} // namespace emitter
} // namespace ptlib
