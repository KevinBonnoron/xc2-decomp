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
#include "ptlib/emitter/particle_emitter_manager.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/emitter/particle_emitter_particle.h"
#include "ptlib/math/particle_keyframe_ip.h"
#include "ptlib/particle_intrusive_list.h"
#include "ptlib/particle_math.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_stream.h"
#include "types.h"

namespace ptlib {
namespace emitter {

void EmitterArg::get_keyframe_loop_position(u16 offset, int index, f32 **ppKey) {
  if (ppKey == nullptr) {
    return;
  }
  *ppKey = nullptr;
  f32 *keys = unknown003(offset);
  if (keys == nullptr) {
    return;
  }
  f32 t = -1.0f;
  f32 *head = keys + 1;
  f32 *key = head;
  while (key[-1] >= 0.0f) {
    f32 start = key[-1];
    f32 next = key[index];
    if (next < 0.0f) {
      t = start + next;
      if (t <= 0.0f) {
        return;
      }
      key = head;
    } else {
      key = key + index + 1;
      if (start <= t && t < next) {
        *ppKey = key - index - 2;
        return;
      }
    }
  }
}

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

// The four row helpers below keep EmitterObj::calc_follow (0x710091d8c8, 514 instructions) free of repeated statements. The statements written out match too; loops over the rows and columns
// do not (470 to 512 instructions).
// Inferred role: sets the first three elements of a matrix row; original name unknown.
static inline void unknown039(f32 *row, f32 x, f32 y, f32 z) {
  row[0] = x;
  row[1] = y;
  row[2] = z;
}

// Inferred role: copies the first three elements of a matrix row; original name unknown.
static inline void unknown033(f32 *result, const f32 *row) {
  result[0] = row[0];
  result[1] = row[1];
  result[2] = row[2];
}

// Inferred role: product of the first three elements of a matrix row with the 3x3 part of a matrix; original name unknown.
static inline void unknown034(f32 *result, const f32 *row, const mm::Mat44 &matrix) {
  result[0] = row[0] * matrix.rows[0][0] + row[1] * matrix.rows[1][0] + row[2] * matrix.rows[2][0];
  result[1] = row[0] * matrix.rows[0][1] + row[1] * matrix.rows[1][1] + row[2] * matrix.rows[2][1];
  result[2] = row[0] * matrix.rows[0][2] + row[1] * matrix.rows[1][2] + row[2] * matrix.rows[2][2];
}

// Inferred role: scales the first three elements of a matrix row; original name unknown.
static inline void unknown037(f32 *row, f32 scale) {
  row[0] = scale * row[0];
  row[1] = scale * row[1];
  row[2] = scale * row[2];
}

// Inferred role: the 3x3 part of the product a * b into the 3x3 part of result, which may be a or b; the rest of result is kept. Original name unknown.
// User: EmitterObj::calc_follow, three times.
static inline void unknown032(mm::Mat44 &result, const mm::Mat44 &a, const mm::Mat44 &b) {
  mm::Mat33 product;
  unknown034(product.rows[0], a.rows[0], b);
  unknown034(product.rows[1], a.rows[1], b);
  unknown034(product.rows[2], a.rows[2], b);
  unknown033(result.rows[0], product.rows[0]);
  unknown033(result.rows[1], product.rows[1]);
  unknown033(result.rows[2], product.rows[2]);
}

void EmitterObj::calc_par2(mm::Vec3 &result, const ParticleObj *particle, EmitterArg *arg, CamParam *camParam) {
  mm::Vec3 point = particle->m_particleParam.unknown90;
  if (arg->unknowne0 != 0) {
    // A copy: reading the members of particle->m_particleParam.unknown60 in the products gives another load order.
    mm::Vec3NA scale = particle->m_particleParam.unknown60;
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
    rotation.unknown017(particle->m_particleParam.unknown84.z);
    mm::unknown029(point, rotation, point);
    // The transposed rotation of the view, which turns the point towards the camera.
    mm::Mat34 view = camParam->unknownc0;
    matrix = mm::Mat33{{{view.rows[0][0], view.rows[1][0], view.rows[2][0]}, {view.rows[0][1], view.rows[1][1], view.rows[2][1]}, {view.rows[0][2], view.rows[1][2], view.rows[2][2]}}};
  } else {
    mm::Mat44 rotation;
    rotation.unknown015(mm::Vec3(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, particle->m_particleParam.unknown84.z));
    matrix = mm::Mat33{{{rotation.rows[0][0], rotation.rows[0][1], rotation.rows[0][2]},
                        {rotation.rows[1][0], rotation.rows[1][1], rotation.rows[1][2]},
                        {rotation.rows[2][0], rotation.rows[2][1], rotation.rows[2][2]}}};
  }
  mm::Vec3 offset;
  matrix.unknown002(offset, point);
  result += offset;
}

void EmitterObj::calc_follow_pos(mm::Vec3 &result, const EmitterObj *, const ParticleObj *particle, int type, CamParam *camParam) {
  result = particle->m_particleParam.unknown00;
  if (particle->m_extParam == nullptr || particle->m_extParam->m_emParent == nullptr || particle->m_extParam->m_emParent->unknown98 == nullptr) {
    return;
  }
  EmitterArg *arg = particle->m_extParam->m_emParent->unknown98;
  if (type == 2) {
    calc_par2(result, particle, arg, camParam);
  }
  if (arg->unknown08.unknown00 == 0) {
    return;
  }
  if (arg->unknown08.unknown01 != 0) {
    mm::Mat44 rotation;
    rotation = particle->m_extParam->m_emParent->unknownc0->unknown10;
    mm::unknown029(result, rotation, result);
  } else if (particle->m_particleParam.unknown50.w != 1.0f) {
    mm::Mat44 rotation;
    mm::quatToMatrix(rotation, particle->m_particleParam.unknown50);
    mm::unknown029(result, rotation, result);
  }
  result += particle->m_extParam->m_emParent->unknownc0->unknown10.unknown004();
}

// Inferred role: matrix of an emitter that follows its parent particle; symbol-named, the third parameter is not used.
void EmitterObj::calc_follow(mm::Mat44 *outMtx, EmitterObj *emitter, int) {
  if (emitter == nullptr) {
    *outMtx = mm::Mat44::identity;
    return;
  }
  CamParam &camParam = ParticleManager::get()->getCamParam();
  mm::Mat44 matrix = emitter->unknownc0->unknown10;
  f32 scale = emitter->unknownc0->unknown88;
  EmitterArg *arg = emitter->unknown98;
  u8 isFollow = 0;
  u8 isScale = 0;
  bool isEnable = false;
  // Only read when arg is not null: without it neither isEnable nor isFollow is set. Initialised with 0 the function has 515 instructions against 514.
  int mode;
  if (arg != nullptr) {
    unknown023 flags = arg->unknown005();
    isEnable = flags.unknown00 != 0;
    isFollow = flags.unknown01;
    isScale = flags.unknown02;
    mode = arg->unknown10;
  }
  if (!isEnable) {
    matrix = mm::Mat44::unknown036(mm::Vec3::zero);
  } else {
    ParticleObj *parent = emitter->unknown80;
    if (parent != nullptr && parent->m_extParam->m_emParent != nullptr && emitter->unknown88 == parent->unknown138) {
      mm::Vec3 position;
      calc_follow_pos(position, emitter, parent, mode, &camParam);
      matrix.rows[3][0] += position.x;
      matrix.rows[3][1] += position.y;
      matrix.rows[3][2] += position.z;
      emitter->unknown70 = position;
    } else if (parent != nullptr && (parent->m_extParam->m_emParent == nullptr || emitter->unknown88 != parent->unknown138)) {
      mm::Vec3 position;
      position = emitter->unknown70;
      matrix.rows[3][0] += position.x;
      matrix.rows[3][1] += position.y;
      matrix.rows[3][2] += position.z;
    } else if (mode == 10) {
      matrix.rows[3][0] = camParam.unknown40.rows[3][0];
      matrix.rows[3][1] = camParam.unknown40.rows[3][1];
      matrix.rows[3][2] = camParam.unknown40.rows[3][2];
    }
  }
  if (isFollow != 0) {
    ParticleObj *parent = emitter->unknown80;
    if (emitter->getParentParticleState() == 1 && parent->m_extParam != nullptr) {
      mm::Mat44 rotation;
      if (parent->m_particleParam.unknown50.w != 1.0f) {
        mm::quatToMatrix(rotation, parent->m_particleParam.unknown50);
        unknown032(matrix, rotation, matrix);
      }
      rotation.unknown015(mm::Vec3(parent->m_particleParam.unknown84.x, parent->m_particleParam.unknown84.y, parent->m_particleParam.unknown84.z));
      unknown032(matrix, rotation, matrix);
      EmitterObj *parentEmitter = parent->m_extParam->m_emParent;
      if (parentEmitter != nullptr && parentEmitter->unknown98 != nullptr && parentEmitter->unknown98->unknown08.unknown01 != 0) {
        rotation = parentEmitter->unknownc0->unknown10;
        unknown032(matrix, matrix, rotation);
      }
    } else if (mode == 10) {
      unknown033(matrix.rows[0], camParam.unknown40.rows[0]);
      unknown033(matrix.rows[1], camParam.unknown40.rows[1]);
      unknown033(matrix.rows[2], camParam.unknown40.rows[2]);
    }
  } else {
    unknown039(matrix.rows[0], 1.0f, 0.0f, 0.0f);
    unknown039(matrix.rows[1], 0.0f, 1.0f, 0.0f);
    unknown039(matrix.rows[2], 0.0f, 0.0f, 1.0f);
  }
  if (isScale != 0) {
    unknown037(matrix.rows[0], scale);
    unknown037(matrix.rows[1], scale);
    unknown037(matrix.rows[2], scale);
  }
  *outMtx = matrix;
}

// Inferred role: draws a random point of an emitter shape scaled by range: mode 1 box, 2 torus, 3 cylinder, 4 ellipse, any other ellipsoid (5 keeps y
// non-negative); scale > 0 draws the surface or a shell, scale <= 0 the solid (0x710091e10c).
// Evidence for the forms, each measured on the single function (424 instructions in the game):
// - The cases are in the order 4, default, 1, 2, 3: of the orders of the five blocks tried, only some with case 4 first match.
// - The squared length is built up in sum: as one expression, 5 or 6 lines differ.
// - u is drawn into a local before the expression that uses it: without it 10 to 21 lines differ.
// - range is tested as !(value <= 0.0f): value > 0.0f differs in 2 lines.
void EmitterObj::calc_range3_full(mm::Vec3NA *result, const math::Vec3r *range, int mode, f32 scale, u32 &seed) {
  f32 rx = mm::max(range->unknown0c, 0.0f);
  f32 ry = mm::max(range->unknown10, 0.0f);
  f32 rz = mm::max(range->unknown14, 0.0f);
  mm::Vec3NA position;
  switch (mode) {
  case 4:
    if (scale <= 0.0f) {
      f32 invRx2 = 0.0f;
      f32 invRz2 = 0.0f;
      if (!(range->unknown0c <= 0.0f)) {
        invRx2 = 1.0f / (rx * rx);
      }
      if (!(range->unknown14 <= 0.0f)) {
        invRz2 = 1.0f / (rz * rz);
      }
      f32 sum;
      do {
        position.x = rx * math::unknown001(seed);
        position.z = rz * math::unknown001(seed);
        sum = invRx2 * (position.x * position.x);
        sum += invRz2 * (position.z * position.z);
      } while (!(sum < 1.0f));
      position.y = 0.0f;
    } else {
      f32 phi = math::unknown008(seed) * 6.2831855f;
      position.x = rx * cosf(phi);
      position.y = 0.0f;
      position.z = rz * sinf(phi);
    }
    break;
  default: {
    // Own locals, copied z, y, x: writing position directly differs in 2 lines.
    f32 x;
    f32 y;
    f32 z;
    if (scale <= 0.0f) {
      f32 invRx2 = 0.0f;
      f32 invRy2 = 0.0f;
      f32 invRz2 = 0.0f;
      if (!(range->unknown0c <= 0.0f)) {
        invRx2 = 1.0f / (rx * rx);
      }
      if (!(range->unknown10 <= 0.0f)) {
        invRy2 = 1.0f / (ry * ry);
      }
      if (!(range->unknown14 <= 0.0f)) {
        invRz2 = 1.0f / (rz * rz);
      }
      f32 sum;
      do {
        x = rx * math::unknown001(seed);
        y = ry * math::unknown001(seed);
        z = rz * math::unknown001(seed);
        sum = invRx2 * (x * x);
        sum += invRy2 * (y * y);
        sum += invRz2 * (z * z);
      } while (!(sum < 1.0f));
    } else {
      f32 phi = math::unknown008(seed) * 6.2831855f;
      f32 theta = math::unknown008(seed) * 6.2831855f;
      f32 u = math::unknown008(seed);
      f32 radius = powf(1.0f - (1.0f - scale * scale * scale) * u, 0.33333334f);
      f32 cr = radius * cosf(phi);
      f32 sr = radius * sinf(phi);
      x = rx * cr * cosf(theta);
      y = ry * sr;
      z = rz * cr * sinf(theta);
    }
    position.z = z;
    position.y = y;
    position.x = x;
    if (mode == 5 && position.y < 0.0f) {
      position.y = -position.y;
    }
    break;
  }
  case 1:
    if (scale <= 0.0f) {
      position.x = rx * math::unknown00a(seed);
      position.y = ry * math::unknown00a(seed);
      position.z = rz * math::unknown00a(seed);
    } else {
      u32 choice = (math::unknown009(seed) & 0xffff) * 6;
      f32 u = math::unknown008(seed);
      f32 t = 1.0f - (1.0f - scale) * u;
      switch (choice >> 17) {
      case 0:
        position.x = 0.5f * rx * t;
        position.y = ry * math::unknown00a(seed);
        position.z = rz * math::unknown00a(seed);
        break;
      case 1:
        position.x = rx * math::unknown00a(seed);
        position.y = 0.5f * ry * t;
        position.z = rz * math::unknown00a(seed);
        break;
      case 2:
        position.x = rx * math::unknown00a(seed);
        position.y = ry * math::unknown00a(seed);
        position.z = 0.5f * rz * t;
        break;
      }
      if (choice & 0x10000) {
        position.x = -position.x;
        position.y = -position.y;
        position.z = -position.z;
      }
    }
    break;
  case 2: {
    f32 phi = math::unknown008(seed) * 6.2831855f;
    f32 u = math::unknown008(seed);
    f32 radius = sqrtf(1.0f - (1.0f - scale * scale) * u);
    f32 tube = radius * (ry * cosf(phi));
    // Local, stored after position.x: assigning position.y here differs in 8 lines.
    f32 y = radius * (ry * sinf(phi));
    f32 theta = math::unknown008(seed) * 6.2831855f;
    position.x = (rx + tube) * cosf(theta);
    position.y = y;
    position.z = (rz + tube) * sinf(theta);
    break;
  }
  case 3: {
    f32 phi = math::unknown008(seed) * 6.2831855f;
    f32 u = math::unknown008(seed);
    f32 radius = sqrtf(1.0f - (1.0f - scale * scale) * u);
    position.x = radius * (rx * cosf(phi));
    position.y = ry * math::unknown00a(seed);
    position.z = radius * (rz * sinf(phi));
    break;
  }
  }
  *result = position;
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
      name = ptlib::unknown002<char>(arg->unknown004(), offset);
    } else {
      const u16 offset = arg->unknown02;
      name = ptlib::unknown002<char>(arg->unknown004(), offset);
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
    if (arg != nullptr && arg->unknown08.unknown02 != 0) {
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

// Converts a hue, saturation and value to RGB.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: EmitterObj::calc_scale_col (0x710092033c). Written in place the function has 126 instructions against 131.
static inline void hsvToRgb(const mm::Vec3 &hsv, f32 &r, f32 &g, f32 &b) {
  f32 hue = hsv.x;
  f32 saturation = hsv.y;
  f32 value = hsv.z;
  if (saturation <= 0.000001f) {
    r = value;
    g = value;
    b = value;
  } else {
    f32 h6 = hue * 6.0f;
    mm::clampRef(h6, 0.0f, 5.986111f);
    f32 sector = floorf(h6);
    f32 fraction = h6 - sector;
    f32 p = value * (1.0f - saturation);
    f32 q = value * (1.0f - saturation * fraction);
    f32 t = value * (1.0f - saturation * (1.0f - fraction));
    if (sector < 1.0f) {
      r = value;
      g = t;
      b = p;
    } else if (sector < 2.0f) {
      r = q;
      g = value;
      b = p;
    } else if (sector < 3.0f) {
      r = p;
      g = value;
      b = t;
    } else if (sector < 4.0f) {
      r = p;
      g = q;
      b = value;
    } else if (sector < 5.0f) {
      r = t;
      g = p;
      b = value;
    } else {
      r = value;
      g = p;
      b = q;
    }
  }
}

void EmitterObj::calc_scale_col(mm::Vec3 *result, math::Vec3r *range, f32, u32 &seed) {
  math::Vec3r key = *range;
  f32 end = key.unknown0c;
  f32 start = key.unknown00;
  if (fabsf(start - end) > 0.5f) {
    if (end < start) {
      end += 1.0f;
    } else {
      start += 1.0f;
    }
  }
  result->x = start + (end - start) * fabsf(math::unknown001(seed));
  result->y = key.unknown04 + (key.unknown10 - key.unknown04) * fabsf(math::unknown001(seed));
  result->z = key.unknown08 + (key.unknown14 - key.unknown08) * fabsf(math::unknown001(seed));
  if (result->x > 1.0f) {
    result->x -= 1.0f;
  }
  // With r declared before g, the registers of the gray case and of the last sector differ (7 rows).
  f32 g;
  f32 r;
  f32 b;
  hsvToRgb(*result, r, g, b);
  result->x = r;
  result->y = g;
  result->z = b;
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

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Blends one of the four creation ranges between the start and end keys.
// User: EmitterObj::emitter_create_local_check (0x71009208fc). The four blends written in place do not match (operand order and load order differ), and with
// the rate copied to a local and passed by value the operands of a multiplication swap.
static inline f32 lerpCreation(f32 start, f32 end, const f32 &rate) { return end * rate + start * (1.0f - rate); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Counts the dead value of an emitter down by at least 1, but not from 0x7fff. Returns false when it was already below 1.
// User: EmitterObj::emitter_create_local_check (0x71009208fc). Written in place, or with only the subtraction in a helper, clang reads unknown18c before the
// test of 0x7ffe (13 lines differ).
static inline bool countDown(int &dead, f32 frame) {
  if (dead < 1) {
    return false;
  }
  if (dead <= 0x7ffe) {
    int step = frame;
    if (step < 1) {
      step = 1;
    }
    dead -= step;
    if (dead < 0) {
      dead = 0;
    }
  }
  return true;
}

void EmitterObj::emitter_create_local_check(int &count, f32 frame, int param) {
  if (unknown182 != 0) {
    if (unknown180 != 0) {
      if (unknown180 == 2 && unknown181 == 0) {
        unknown188 = 0;
        for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end(); ++it) {
          if (it->m_particleParam.unknownb0 == 0x7fff) {
            it->m_particleParam.unknownb0 = 0;
          }
        }
        count = 0;
        return;
      }
    } else if (unknown181 >= unknown182) {
      unknown182 = 0;
    }
  }
  if (!countDown(unknown188, frame)) {
    return;
  }
  EmitterArg *arg = unknown98;
  f32 ratio = 1.0f;
  if (arg != nullptr && arg->unknownfe != 0 && unknown278 != 0) {
    ratio = static_cast<f32>(unknown188) / arg->unknownfe;
  }
  unknown184 -= ratio;
  if (!(unknown184 <= 0.0f && unknown98 != nullptr)) {
    return;
  }
  f32 base;
  f32 range;
  f32 intervalBase;
  f32 intervalRange;
  if (unknown18c != 0.0f && arg->unknown74 != 0) {
    math::KeyFrameIP keyFrame;
    arg->get_kf(&keyFrame, arg->unknown74, 2, unknown18c, unknown250[2], nullptr, &unknown2a8, unknown2a8);
    // Each key of this channel is four u16: base and random range of the count, then of the interval (as EmitterArg::unknown78 and unknown7c).
    const u16 *start = reinterpret_cast<const u16 *>(keyFrame.unknown00);
    const u16 *end = reinterpret_cast<const u16 *>(keyFrame.unknown08);
    base = lerpCreation(start[0], end[0], keyFrame.unknown10);
    range = lerpCreation(start[1], end[1], keyFrame.unknown10);
    intervalBase = lerpCreation(start[2], end[2], keyFrame.unknown10);
    intervalRange = lerpCreation(start[3], end[3], keyFrame.unknown10);
  } else {
    u32 counts = arg->unknown78;
    u32 intervals = arg->unknown7c;
    base = counts & 0xffff;
    range = counts >> 16;
    intervalBase = intervals & 0xffff;
    intervalRange = intervals >> 16;
  }
  f32 interval;
  if (m_param.unknown73 != 0) {
    interval = m_param.unknown73;
  } else {
    interval = intervalBase + intervalRange * math::unknown001(unknown268);
  }
  unknown184 = interval;
  f32 random = math::unknown008(unknown268);
  int created = 0;
  bool isOutside = false;
  if (arg->unknown70 > 0.0f) {
    mm::Vec3 position = unknownc0->unknown10.unknown004();
    if (unknown80 != nullptr && unknown80->getExtParam().getEmParent() != nullptr && unknown88 == unknown80->unknown138) {
      position += unknown80->m_particleParam.unknown00;
    }
    CamParam &camParam = ParticleManager::get()->getCamParam();
    mm::Vec3 diff = position;
    diff -= camParam.unknown40.unknown004();
    if (arg->unknown70 < -diff.z || diff.z > arg->unknown70 || arg->unknown70 < -diff.x || diff.x > arg->unknown70 || arg->unknown70 < -diff.y || diff.y > arg->unknown70) {
      unknown270[3] = 1;
      isOutside = true;
    } else {
      unknown270[3] = 0;
    }
  }
  if (!isOutside) {
    created = ratio * (base + range * random);
    if (created >= 1) {
      EmitterManager::get()->emitter_create_local_core(this, created, frame, param);
    }
  }
  count += created;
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
