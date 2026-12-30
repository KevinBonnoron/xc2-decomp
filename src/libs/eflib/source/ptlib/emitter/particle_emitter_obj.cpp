#include <math.h>
#include <string.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat33.h"
#include "mm_math/mm_mat34.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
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

// The row vector rotation Rz * Rx * Ry of the angles (radians). User: EmitterObj::calc_par2 (0x710091d438). Forms tried without the helper: written
// in place in calc_par2 (151 instructions against 167), and Mat44::unknown015, which has the same elements (170).
//
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
inline void setEulerRotation(mm::Mat33 &matrix, f32 x, f32 y, f32 z) {
  f32 sinX = sinf(x);
  f32 cosX = cosf(x);
  f32 sinY = sinf(y);
  f32 cosY = cosf(y);
  f32 sinZ = sinf(z);
  f32 cosZ = cosf(z);
  matrix.rows[0][0] = sinX * sinY * sinZ + cosY * cosZ;
  matrix.rows[1][0] = sinX * sinY * cosZ - cosY * sinZ;
  matrix.rows[2][0] = cosX * sinY;
  matrix.rows[0][1] = cosX * sinZ;
  matrix.rows[1][1] = cosX * cosZ;
  matrix.rows[2][1] = -sinX;
  matrix.rows[0][2] = sinX * cosY * sinZ - sinY * cosZ;
  matrix.rows[1][2] = sinY * sinZ + sinX * cosY * cosZ;
  matrix.rows[2][2] = cosX * cosY;
}

void EmitterObj::calc_par2(mm::Vec3 &result, const ParticleObj *particle, EmitterArg *arg, CamParam *camParam) {
  mm::Vec3 point = particle->unknowna0;
  if (arg->unknowne0 != 0) {
    // A copy: reading the members of particle->unknown70 in the products gives another load order.
    mm::Vec3NA scale = particle->unknown70;
    point.x *= scale.x;
    point.y *= scale.y;
    point.z *= scale.z;
  }
  switch (arg->unknownc4) {
  case 5:
    point = mm::Vec3(point.x, point.z, point.y);
    break;
  case 6:
    point = mm::Vec3(point.z, point.y, point.x);
    break;
  case 7:
    point = mm::Vec3(point.y, point.x, point.z);
    break;
  }
  mm::Mat33 matrix;
  if (arg->unknownc4 == 0) {
    mm::Mat44 rotation;
    rotation.unknown017(particle->unknown94.z);
    mm::unknown029(point, rotation, point);
    // The transposed rotation of the view, which turns the point towards the camera.
    mm::Mat34 view = camParam->unknownc0;
    matrix = mm::Mat33{{{view.rows[0][0], view.rows[1][0], view.rows[2][0]}, {view.rows[0][1], view.rows[1][1], view.rows[2][1]}, {view.rows[0][2], view.rows[1][2], view.rows[2][2]}}};
  } else {
    setEulerRotation(matrix, particle->unknown94.x, particle->unknown94.y, particle->unknown94.z);
  }
  mm::Vec3 offset;
  matrix.unknown002(offset, point);
  result += offset;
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

// Inferred role: transform and scale of the point an emitter moves from (isSecond false) or to; symbol-named. The jump table (0x7100f84ae8) sends the modes 0 to 5, 7 and 9 to the code of
// the default, and the mode 0x263 takes its node name from the keyframe block. outMtx is the name of the assertion text at line 883.
void EmitterObj::calc_start2goal_axis(mm::Mat44 &outMtx, f32 &scale, EmitterObj *emitter, u16 mode, u32 unknown, bool isSecond) {
  EmitterArg *arg = emitter->unknown98;
  CamParam &camParam = ParticleManager::get()->getCamParam();
  outMtx = mm::Mat44::identity;
  scale = 1.0f;
  const unknown021 *model = nullptr;
  const char *name = nullptr;
  switch (mode) {
  case 8: {
    const f32 sin = camParam.unknownc0.rows[2][0];
    const f32 cos = camParam.unknownc0.rows[0][0];
    outMtx.rows[0][0] = cos;
    outMtx.rows[0][2] = sin;
    outMtx.rows[2][0] = -sin;
    outMtx.rows[2][2] = cos;
    f32 offset = 0.0f;
    if (arg != nullptr) {
      offset = (arg->unknown10c + arg->unknown118) * -0.5f;
    }
    outMtx.rows[3][0] = offset * camParam.unknown40.rows[2][0] + camParam.unknown40.rows[3][0];
    outMtx.rows[3][2] = offset * camParam.unknown40.rows[2][2] + camParam.unknown40.rows[3][2];
    mm::Vec3 position;
    position.x = outMtx.rows[3][0];
    position.y = camParam.unknown40.rows[3][1];
    position.z = outMtx.rows[3][2];
    outMtx.rows[3][1] = check_ground(position, 0.0f, nullptr);
    break;
  }
  // The same code as the default: with these labels the jump table covers the modes 0 to 11, and the game's table sends them there.
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    model = static_cast<const unknown021 *>(emitter->unknownc0->unknown00);
    name = emitter->unknownc0->unknown70;
    break;
  default:
    model = static_cast<const unknown021 *>(emitter->unknownc0->unknown00);
    name = emitter->unknownc0->unknown70;
    break;
  case 0x263:
    model = static_cast<const unknown021 *>(emitter->unknownc0->unknown00);
    if (isSecond) {
      const u16 offset = arg->unknown04;
      name = ptlib::unknown002<char>(arg->unknown24c, offset);
    } else {
      const u16 offset = arg->unknown02;
      name = ptlib::unknown002<char>(arg->unknown24c, offset);
    }
    break;
  case 10:
    outMtx = camParam.unknown40;
    break;
  case 11: {
    outMtx = camParam.unknown40;
    const f32 sin = camParam.unknownc0.rows[2][0];
    outMtx.rows[2][1] = 0.0f;
    outMtx.rows[2][0] = -sin;
    outMtx.rows[2][2] = camParam.unknownc0.rows[0][0];
    break;
  }
  case 6:
    break;
  }
  if (model != nullptr) {
    scale = emitter->m_param.unknown6c;
    if (name != nullptr && strlen(name) >= 2) {
      model->unknown009(outMtx, name);
    } else {
      memcpy(&outMtx, &emitter->m_param.unknown00, sizeof(outMtx));
      scale = emitter->m_param.unknown6c;
    }
    f32 modelScale = 1.0f;
    if (arg != nullptr && arg->unknown0a != 0) {
      modelScale = model->unknown007() * scale;
    }
    scale = modelScale;
#line 883 "ptlib/emitter/particle_emitter.cpp"
    MM_ASSERT(!outMtx.isError());
    return;
  }
  if (name != nullptr) {
    memcpy(&outMtx, &emitter->m_param.unknown00, sizeof(outMtx));
    scale = emitter->m_param.unknown6c;
  }
  if (outMtx.isError()) {
    outMtx = mm::Mat44::identity;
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
