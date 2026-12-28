#include "gf/camera/gimmick/gf_camera_gimmick.h"

#include <math.h>
#include <string.h>

#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "framework/resource/common_resource.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/camera/gf_camera_utilities.h"
#include "gf/camera/gimmick/gf_camera_gimmick_params.h"
#include "gf/gf_static_res.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"

namespace fw {
enum CAMERA_PRIO : int;
} // namespace fw

namespace gf {

void GimmickCamera::updateParams() {
  mm::Vec3 target = unknown171(m_rot.x, m_rot.y, 0.0f);
  target += m_pos;
  m_fov = unknownd0;
  setLookAt(m_pos, target, m_rot.z);
}

static constexpr fw::CAMERA_PRIO CAMERA_PRIO_UNKNOWN_55 = static_cast<fw::CAMERA_PRIO>(55); // Inferred role: camera prio gimmick; original name unknown.

GimmickCamera::GimmickCamera() : GimmickCamera(CAMERA_PRIO_UNKNOWN_55) {}

f32 GimmickCamera::getPitch(const mm::Vec3 &direction, const mm::Vec3 &reference) {
  f32 yaw = getYaw(direction, reference);
  mm::Vec3 from = direction;
  mm::Vec3 to = reference;
  mm::Quat rotation;
  rotation.x = 0.0f;
  rotation.y = sinf(yaw * -0.5f);
  rotation.z = 0.0f;
  rotation.w = cosf(yaw * -0.5f);
  from = rotation.rotate(from);
  from.unknown001();
  to.unknown001();
  f32 angle = mm::unknown034(to, from);
  return from.z * to.y - from.y * to.z < 0.0f ? -angle : angle;
}

f32 GimmickCamera::getYaw(const mm::Vec3 &direction, const mm::Vec3 &reference) {
  mm::Vec3 from(direction.x, 0.0f, direction.z);
  mm::Vec3 to(reference.x, 0.0f, reference.z);
  if ((fabsf(from.x) <= 0.000001f && fabsf(from.z) <= 0.000001f) || (fabsf(to.x) <= 0.000001f && fabsf(to.z) <= 0.000001f)) {
    return 0.0f;
  }
  from.unknown002();
  to.unknown002();
  f32 angle = mm::unknown034(to, from);
  return from.x * to.z - from.z * to.x < 0.0f ? 6.2831855f - angle : angle;
}

GimmickCamera::GimmickCamera(fw::CAMERA_PRIO prio)
    : fw::Camera(prio), m_pos(mm::Vec3::zero), m_rot(mm::Vec3::zero), unknownd0(45.0f), unknown100f0(0), unknown100f4(0), unknown100f8(false), unknown100f9(false), m_auto(true), m_collision(false),
      m_speedFlag(true), m_pause(false), m_index(0), m_frame(0.0f), m_speed(0.0f), m_controlSpeed(1.0f) {
  m_lookUnlock = false;
  unknown10160 = mm::Vec3::zero;
  m_nearClip = 0.4f;
  m_farClip = 80000.0f;
  mm::Mat44 matrix = fw::CameraManager::get()->unknown20[0].unknown40;
  matrix.unknown012();
  m_pos = matrix.unknown004();
  mm::Vec3 direction = matrix.unknown023(-mm::Vec3::unitZ) - m_pos;
  mm::Vec3 reference = mm::Vec3::unitZ;
  m_rot.x = getPitch(direction, reference);
  m_rot.y = getYaw(direction, reference);
  m_rot.z = 0.0f;
  unknown10110 = mm::Vec3::zero;
  unknown10120 = 0.0f;
  m_handle = unknown020;
  unknown10130 = nullptr;
  m_coliCheckConfig.unknown00 = 9;
  m_coliCheckConfig.unknown10 = 1;
  m_coliCheckConfig.unknown04 = 0xfffffff7;
}

// __LINE__ must be 110, 117, 128 and 140 as in the original file: they are the line arguments of the allocations.
mm::mtl::IntrusivePtr<fw::Camera> GimmickCamera::create() {
#line 110
  return new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) GimmickCamera;
}

mm::mtl::IntrusivePtr<fw::Camera> GimmickCamera::create(fw::CAMERA_PRIO prio) {
#line 110
  return new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) GimmickCamera(prio);
}

mm::mtl::IntrusivePtr<fw::Camera> GimmickCamera::create(const char *name) {
#line 117
  GimmickCamera *camera = new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) GimmickCamera;
  camera->unknown100f0 = 1;
  camera->unknown100f4 = 0;
  camera->setReadFile(name);
  return camera;
}

mm::mtl::IntrusivePtr<fw::Camera> GimmickCamera::create(const char *name, GF_OBJ_HANDLE *handle) {
#line 128
  GimmickCamera *camera = new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) GimmickCamera;
  camera->unknown100f0 = 1;
  camera->unknown100f4 = 1;
  camera->m_handle = handle;
  camera->setReadFile(name);
  return camera;
}

mm::mtl::IntrusivePtr<fw::Camera> GimmickCamera::create(const char *name, const mm::Vec3 &position, f32 rotation) {
#line 140
  GimmickCamera *camera = new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) GimmickCamera;
  camera->unknown100f0 = 1;
  camera->unknown100f4 = 2;
  camera->unknown10110 = position;
  camera->unknown10120 = rotation;
  camera->setReadFile(name);
  return camera;
}

namespace {

// Inferred role: entry of the table of "/camera/params.gca"; original name unknown.
struct unknown003 {
  s32 unknown00; // Inferred role: offset of the entry data; original member name unknown.
  s32 unknown04; // Inferred role: offset of the entry name; original member name unknown.
};

// Inferred role: header of "/camera/params.gca"; original name unknown.
struct unknown004 {
  u8 _00[4];
  s32 unknown04;           // Inferred role: entry count; original member name unknown.
  s32 unknown08;           // Inferred role: offset of the entry data; original member name unknown.
  s32 unknown0c;           // Inferred role: offset of the entry names; original member name unknown.
  unknown003 unknown10[1]; // Inferred role: entries; original member name unknown.
};

// Inferred role: header of the data of one entry; original name unknown.
struct unknown005 {
  u8 _00[8];
  s32 unknown08; // Inferred role: version passed to GimmickCameraParams; original member name unknown.
};

} // namespace

// 1.0.0: 0x71001e1a1c, 143 instructions. The offset of the data is read as an integer before the loop and the base of the names is formed after it (the other order swaps x23 and x24), the
// version is read before `unknown10130` is stored, and `unknown00e0[0]` is bound once (a reference per use repeats the `index < size()` assert, 160 instructions).
void GimmickCamera::setReadFile(const char *name) {
  fw::CommonResource *resource = GfStaticRes::search("/camera/params.gca");
  if (resource == nullptr) {
    return;
  }
  unknown004 *asset = static_cast<unknown004 *>(resource->getAssetData());
  char *bytes = static_cast<char *>(static_cast<void *>(asset));
  s32 dataOffset = asset->unknown08;
  const char *names = bytes + asset->unknown0c;
  for (s32 i = 0; i < asset->unknown04; i++) {
    if (strcmp(names + asset->unknown10[i].unknown04, name) != 0) {
      continue;
    }
    unknown005 *entry = static_cast<unknown005 *>(static_cast<void *>(bytes + dataOffset + asset->unknown10[i].unknown00));
    s32 version = entry->unknown08;
    unknown10130 = entry;
    clear();
    GimmickCameraParams params(entry, version);
    for (int j = 0; j < params.getSize(); j++) {
      const GimmickCameraParams::Param &source = params.getParam(j);
      Param param;
      param.unknown00 = mm::Vec3(source.unknown00, source.unknown04, source.unknown08);
      param.unknown10 = mm::Vec3(source.unknown0c, source.unknown10, source.unknown14);
      param.unknown20 = source.unknown18;
      param.unknown24 = source.unknown1c;
      param.unknown28 = source.unknown20;
      param.unknown2c = source.unknown24;
      param.unknown30 = source.unknown28;
      add(param);
    }
    const Param &first = unknown00e0[0];
    m_pos = first.unknown00;
    m_rot = first.unknown10;
    unknownd0 = first.unknown20;
    updateParamsByCoordinateType();
    updateParams();
    return;
  }
}

void GimmickCamera::setHandle(GF_OBJ_HANDLE *handle) {
  m_handle = handle;
  fw::UpdateInfo info;
  info.unknown04 = 0.0f;
  updatePlayCamera(info);
  updateParams();
}

void GimmickCamera::setLookLock(const mm::Vec3 &position) {
  m_lookUnlock = true;
  unknown10160 = position;
  mm::Vec3 delta = unknown10160 - m_pos;
  f32 distance = delta.unknown007();
  if (distance <= 1.0f) {
    distance = 1.0f;
  }
  mm::Vec3 direction = unknown10160 - m_pos;
  mm::Vec3 reference = mm::Vec3::unitZ;
  m_rot.x = getPitch(direction, reference);
  m_rot.y = getYaw(direction, reference);
  mm::Quat quat = unknown169(m_rot.x, m_rot.y, 0.0f);
  mm::Vec3 offset = mm::Vec3::unitZ * distance;
  m_pos = unknown10160 + quat.rotate(mm::Vec3(-offset.x, -offset.y, -offset.z));
}

void GimmickCamera::add(const Param &param) {
  if (!unknown100f8) {
    unknown00e0.push_back(param);
  }
}

void GimmickCamera::onActivate() {}

bool GimmickCamera::isPlayEnd() const {
  if (unknown100f9) {
    return !unknown100f8;
  }

  return false;
}

void GimmickCamera::calcSpeedTypeLinearSpacing(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = m_frame / from.unknown30;
  position = from.unknown00 + (to.unknown00 - from.unknown00) * rate;
  rotation = from.unknown10 + (to.unknown10 - from.unknown10) * rate;
  fov = from.unknown20 + (to.unknown20 - from.unknown20) * rate;
}

void GimmickCamera::calcSpeedTypeSlowOut(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = slowOut(m_frame / from.unknown30);
  position = from.unknown00 + (to.unknown00 - from.unknown00) * rate;
  rotation = from.unknown10 + (to.unknown10 - from.unknown10) * rate;
  fov = from.unknown20 + (to.unknown20 - from.unknown20) * rate;
}

void GimmickCamera::calcSpeedTypeFastOut(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = fastOut(m_frame / from.unknown30);
  position = from.unknown00 + (to.unknown00 - from.unknown00) * rate;
  rotation = from.unknown10 + (to.unknown10 - from.unknown10) * rate;
  fov = from.unknown20 + (to.unknown20 - from.unknown20) * rate;
}

void GimmickCamera::calcSpeedTypeFastInFastOut(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = fastInFastOut(m_frame / from.unknown30);
  position = from.unknown00 + (to.unknown00 - from.unknown00) * rate;
  rotation = from.unknown10 + (to.unknown10 - from.unknown10) * rate;
  fov = from.unknown20 + (to.unknown20 - from.unknown20) * rate;
}

// 1.0.0: 0x71001e47b4, 151 instructions. Written as two arms with their own `rate` (as FusionComboCamera::calcSpeedTypeSlowInSlowOut): the call form `slowInSlowOut(t)` before one
// `t >= 0.5f` test gives 152 instructions, the game tests `t` once and inlines fastOut(t + t) and slowOut((t - 0.5f) * 2) in the arms.
void GimmickCamera::calcSpeedTypeSlowInSlowOut(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 t = m_frame / from.unknown30;
  if (t < 0.5f) {
    f32 rate = fastOut(t + t);
    position = from.unknown00 + (to.unknown00 - from.unknown00) * 0.5f * rate;
    rotation = from.unknown10 + (to.unknown10 - from.unknown10) * 0.5f * rate;
    fov = from.unknown20 + (to.unknown20 - from.unknown20) * 0.5f * rate;
  } else {
    f32 rate = slowOut((t - 0.5f) * 2.0f);
    position = from.unknown00 + (to.unknown00 - from.unknown00) * 0.5f + (to.unknown00 - from.unknown00) * 0.5f * rate;
    rotation = from.unknown10 + (to.unknown10 - from.unknown10) * 0.5f + (to.unknown10 - from.unknown10) * 0.5f * rate;
    fov = from.unknown20 + (to.unknown20 - from.unknown20) * 0.5f + (to.unknown20 - from.unknown20) * 0.5f * rate;
  }
}

bool GimmickCamera::isLoaded() const { return true; }

void GimmickCamera::play() {
  if (!unknown100f8 && !unknown00e0.empty()) {
    unknown100f8 = true;
    unknown100f9 = true;
    m_index = 0;
    m_frame = 0.0f;
    Param first = unknown00e0.front();
    m_pos = first.unknown00;
    m_rot = first.unknown10;
    unknownd0 = first.unknown20;
  }
}

// 1.0.0: 0x71001e1f24, 413 instructions. Steps `m_index` when the frame passed the duration of the current param (the speed type 5 param takes its duration from the distance to the next
// one and `m_speed`), interpolates position, rotation and fov with the speed type function, and then advances the frame. `time` is never read by the callees, which are all defined in this
// unit, so the game does not set s0 before the six calls of the AxisRotate and SlowInSlowOut functions (the other four are inlined). `from` and `to` are bound before the frame test, the
// asserts of both `operator[]` come before the frame load (so the frame is not read from the wide load of `m_index`); in the step `next` is computed before `from` (the other order gives
// 14 differing lines of registers and scheduling).
void GimmickCamera::updatePlayCamera(const fw::UpdateInfo &info) {
  if (m_pause) {
    return;
  }
  s32 index = m_index;
  s32 next = mm::min(index + 1, static_cast<s32>(unknown00e0.size()) - 1);
  const Param *from = &unknown00e0[index];
  const Param *to = &unknown00e0[next];
  if (from->unknown30 < m_frame) {
    m_index++;
    index = m_index;
    if (unknown00e0.size() <= static_cast<size_t>(index)) {
      unknown100f8 = false;
      m_index = 0;
      m_frame = 0.0f;
      return;
    }
    m_frame = m_frame - from->unknown30;
    next = mm::min(index + 1, static_cast<s32>(unknown00e0.size()) - 1);
    from = &unknown00e0[index];
    to = &unknown00e0[next];
    if (from->unknown2c == 5 && m_speed > 0.0f) {
      mm::Vec3 delta = to->unknown00 - from->unknown00;
      unknown00e0[index].unknown30 = delta.unknown007() / m_speed;
    }
  }
  mm::Vec3 position = mm::Vec3::zero;
  switch (from->unknown24) {
  case 0:
    m_pos = from->unknown00;
    m_rot = from->unknown10;
    unknownd0 = from->unknown20;
    m_speed = 0.0f;
    break;
  case 1:
    if (from->unknown28 == 1) {
      switch (from->unknown2c) {
      case 0:
      case 5:
        calcSpeedTypeLinearSpacingAxisRotate(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 1:
        calcSpeedTypeSlowOutAxisRotate(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 2:
        calcSpeedTypeFastOutAxisRotate(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 3:
        calcSpeedTypeFastInFastOutAxisRotate(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 4:
        calcSpeedTypeSlowInSlowOutAxisRotate(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      }
    } else {
      switch (from->unknown2c) {
      case 0:
      case 5:
        calcSpeedTypeLinearSpacing(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 1:
        calcSpeedTypeSlowOut(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 2:
        calcSpeedTypeFastOut(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 3:
        calcSpeedTypeFastInFastOut(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      case 4:
        calcSpeedTypeSlowInSlowOut(*from, *to, m_frame, position, m_rot, unknownd0);
        break;
      }
    }
    mm::Vec3 delta = position - m_pos;
    m_speed = delta.unknown007();
    m_pos = position;
    break;
  }
  updateParamsByCoordinateType();
  f32 speed = m_speedFlag ? fw::Framework::getLayerUpdateSpeed(4) : 1.0f;
  m_frame += speed * (info.unknown04 / 0.033333335f);
}

void GimmickCamera::update(const fw::UpdateInfo &info) {
  if (unknown10130 != nullptr) {
    if (m_auto) {
      play();
    }
    unknown10130 = nullptr;
  }
  if (unknown100f8) {
    updatePlayCamera(info);
  }
  updateParams();
}

void GimmickCamera::setAuto(bool isAuto) { m_auto = isAuto; }

void GimmickCamera::setCollision(bool isCollision) { m_collision = isCollision; }

void GimmickCamera::setSpeedFlag(bool isEnable) { m_speedFlag = isEnable; }

void GimmickCamera::setPause(bool isPause) { m_pause = isPause; }

bool GimmickCamera::isPause() const { return m_pause; }

void GimmickCamera::setNearClip(f32 nearClip) { m_nearClip = nearClip; }

void GimmickCamera::setFarClip(f32 farClip) { m_farClip = farClip; }

void GimmickCamera::setLookUnlock() { m_lookUnlock = false; }

const mm::Vec3 &GimmickCamera::getPos() const { return m_pos; }

void GimmickCamera::setPos(const mm::Vec3 &position) {
  if (!unknown100f8) {
    m_pos = position;
  }
}

const mm::Vec3 &GimmickCamera::getRot() const { return m_rot; }

void GimmickCamera::setRot(const mm::Vec3 &rotation) {
  if (!unknown100f8) {
    m_rot = rotation;
  }
}

const f32 &GimmickCamera::getFov() const { return unknownd0; }

void GimmickCamera::setFov(const f32 &fov) {
  if (!unknown100f8) {
    unknownd0 = fov;
  }
}

f32 GimmickCamera::curve(f32 a, f32 b, f32 t) {
  f32 x = sinf(t * 1.5707964f + 4.712389f) + 1.0f;
  return (1.0f - x) * a + x * b;
}

// 1.0.0: 0x71001e4ef4, 21 instructions. In slowInSlowOut (0x71001e4fd0), the named `angle` leaves a DBG_VALUE between the fmul and fadd under -g. Comparing -print-after-all with and without
// the local, ignoring debug locations and DBG_VALUE, the machine passes through register allocation are identical; the A57 FP anti-dependency breaker first differs, renaming s0 to s3 without it.
// The game keeps s0. This is the debug-value effect of decisions 44 and 57, as in FusionComboCamera::slowOut.
f32 GimmickCamera::slowOut(f32 t) {
  f32 angle = (1.0f - t) * 1.5707964f;
  f32 x = sinf(angle + 4.712389f) + 1.0f;
  return 1.0f - (x + (1.0f - x) * 0.0f);
}

f32 GimmickCamera::fastOut(f32 t) {
  f32 x = sinf(t * 1.5707964f + 4.712389f) + 1.0f;
  return x + (1.0f - x) * 0.0f;
}

f32 GimmickCamera::fastInFastOut(f32 t) { return (tanf(t * 1.8849556f + 2.1991148f) + 1.38f) / 2.76f; }

f32 GimmickCamera::slowInSlowOut(f32 t) {
  if (t < 0.5f) {
    return fastOut(t * 2.0f);
  }
  return slowOut((t - 0.5f) * 2.0f);
}

mm::Vec3 GimmickCamera::calcAxisRotatePosition(const mm::Vec3 &from, const mm::Vec3 &to, f32 rate, f32 scale, f32 offset) {
  mm::Vec3 fromDelta = mm::Vec3(0.0f, from.y, 0.0f) - from;
  f32 fromRadius = fromDelta.unknown007();
  mm::Vec3 toDelta = mm::Vec3(0.0f, to.y, 0.0f) - to;
  f32 toRadius = toDelta.unknown007();
  f32 radius = fromRadius + (toRadius - fromRadius) * offset + (toRadius - fromRadius) * scale * rate;
  mm::Vec3 position = from + (to - from) * offset + (to - from) * scale * rate;
  mm::Vec3 center(0.0f, position.y, 0.0f);
  mm::Vec3 direction = position - center;
  direction.unknown001();
  return center + direction * radius;
}

// The five AxisRotate functions interpolate the position and the look direction of the two params around the vertical axis (calcAxisRotatePosition), the roll and the fov linearly. The
// direction block (position, the two directions, `direction`, pitch and yaw) is written out in each of them (ruling 8): a file-local helper holding it stays a call, also with `inline`
// (35, 58, 55, 57 and 104 instructions for LinearSpacing, SlowOut, FastOut, FastInFastOut and SlowInSlowOut, against the game's 237, 253, 250, 252 and 483; measured). The same helper with
// `__attribute__((always_inline))` matches all five, an attribute CONTRIBUTING refuses outside the math helpers, so no accepted helper form exists. The two directions are declared with
// `mm::Vec3::zero` before their quaternions and filled by mm::Quat::unknown006, which stores the three components of the rotated unit axis last (the game keeps the zero copy of
// `toDirection` at +0xa0 of LinearSpacing, the stores of `fromDirection` interleaved with the products and the slot of `fromDirection` shared with the temporary of `position`).
// The SlowInSlowOut arms repeat the block, as the game does (0x71001e3c34).

// 1.0.0: 0x71001e2cb4, 237 instructions.
void GimmickCamera::calcSpeedTypeLinearSpacingAxisRotate(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = m_frame / from.unknown30;
  position = calcAxisRotatePosition(from.unknown00, to.unknown00, rate, 1.0f, 0.0f);
  mm::Vec3 fromDirection = mm::Vec3::zero;
  mm::Vec3 toDirection = mm::Vec3::zero;
  mm::Quat fromRotation = unknown169(from.unknown10.x, from.unknown10.y, 0.0f);
  fromRotation.unknown006(mm::Vec3::unitZ, fromDirection);
  mm::Quat toRotation = unknown169(to.unknown10.x, to.unknown10.y, 0.0f);
  toRotation.unknown006(mm::Vec3::unitZ, toDirection);
  mm::Vec3 direction = calcAxisRotatePosition(fromDirection, toDirection, rate, 1.0f, 0.0f);
  rotation.x = getPitch(direction, mm::Vec3::unitZ);
  rotation.y = getYaw(direction, mm::Vec3::unitZ);
  rotation.z = from.unknown10.z + rate * (to.unknown10.z - from.unknown10.z);
  fov = from.unknown20 + rate * (to.unknown20 - from.unknown20);
}

// 1.0.0: 0x71001e3068, 253 instructions.
void GimmickCamera::calcSpeedTypeSlowOutAxisRotate(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = slowOut(m_frame / from.unknown30);
  position = calcAxisRotatePosition(from.unknown00, to.unknown00, rate, 1.0f, 0.0f);
  mm::Vec3 fromDirection = mm::Vec3::zero;
  mm::Vec3 toDirection = mm::Vec3::zero;
  mm::Quat fromRotation = unknown169(from.unknown10.x, from.unknown10.y, 0.0f);
  fromRotation.unknown006(mm::Vec3::unitZ, fromDirection);
  mm::Quat toRotation = unknown169(to.unknown10.x, to.unknown10.y, 0.0f);
  toRotation.unknown006(mm::Vec3::unitZ, toDirection);
  mm::Vec3 direction = calcAxisRotatePosition(fromDirection, toDirection, rate, 1.0f, 0.0f);
  rotation.x = getPitch(direction, mm::Vec3::unitZ);
  rotation.y = getYaw(direction, mm::Vec3::unitZ);
  rotation.z = from.unknown10.z + rate * (to.unknown10.z - from.unknown10.z);
  fov = from.unknown20 + rate * (to.unknown20 - from.unknown20);
}

// 1.0.0: 0x71001e345c, 250 instructions.
void GimmickCamera::calcSpeedTypeFastOutAxisRotate(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = fastOut(m_frame / from.unknown30);
  position = calcAxisRotatePosition(from.unknown00, to.unknown00, rate, 1.0f, 0.0f);
  mm::Vec3 fromDirection = mm::Vec3::zero;
  mm::Vec3 toDirection = mm::Vec3::zero;
  mm::Quat fromRotation = unknown169(from.unknown10.x, from.unknown10.y, 0.0f);
  fromRotation.unknown006(mm::Vec3::unitZ, fromDirection);
  mm::Quat toRotation = unknown169(to.unknown10.x, to.unknown10.y, 0.0f);
  toRotation.unknown006(mm::Vec3::unitZ, toDirection);
  mm::Vec3 direction = calcAxisRotatePosition(fromDirection, toDirection, rate, 1.0f, 0.0f);
  rotation.x = getPitch(direction, mm::Vec3::unitZ);
  rotation.y = getYaw(direction, mm::Vec3::unitZ);
  rotation.z = from.unknown10.z + rate * (to.unknown10.z - from.unknown10.z);
  fov = from.unknown20 + rate * (to.unknown20 - from.unknown20);
}

// 1.0.0: 0x71001e3844, 252 instructions.
void GimmickCamera::calcSpeedTypeFastInFastOutAxisRotate(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 rate = fastInFastOut(m_frame / from.unknown30);
  position = calcAxisRotatePosition(from.unknown00, to.unknown00, rate, 1.0f, 0.0f);
  mm::Vec3 fromDirection = mm::Vec3::zero;
  mm::Vec3 toDirection = mm::Vec3::zero;
  mm::Quat fromRotation = unknown169(from.unknown10.x, from.unknown10.y, 0.0f);
  fromRotation.unknown006(mm::Vec3::unitZ, fromDirection);
  mm::Quat toRotation = unknown169(to.unknown10.x, to.unknown10.y, 0.0f);
  toRotation.unknown006(mm::Vec3::unitZ, toDirection);
  mm::Vec3 direction = calcAxisRotatePosition(fromDirection, toDirection, rate, 1.0f, 0.0f);
  rotation.x = getPitch(direction, mm::Vec3::unitZ);
  rotation.y = getYaw(direction, mm::Vec3::unitZ);
  rotation.z = from.unknown10.z + rate * (to.unknown10.z - from.unknown10.z);
  fov = from.unknown20 + rate * (to.unknown20 - from.unknown20);
}

// 1.0.0: 0x71001e3c34, 483 instructions.
void GimmickCamera::calcSpeedTypeSlowInSlowOutAxisRotate(const Param &from, const Param &to, f32 time, mm::Vec3 &position, mm::Vec3 &rotation, f32 &fov) {
  f32 t = m_frame / from.unknown30;
  if (t < 0.5f) {
    f32 rate = fastOut(t + t);
    position = calcAxisRotatePosition(from.unknown00, to.unknown00, rate, 0.5f, 0.0f);
    mm::Vec3 fromDirection = mm::Vec3::zero;
    mm::Vec3 toDirection = mm::Vec3::zero;
    mm::Quat fromRotation = unknown169(from.unknown10.x, from.unknown10.y, 0.0f);
    fromRotation.unknown006(mm::Vec3::unitZ, fromDirection);
    mm::Quat toRotation = unknown169(to.unknown10.x, to.unknown10.y, 0.0f);
    toRotation.unknown006(mm::Vec3::unitZ, toDirection);
    mm::Vec3 direction = calcAxisRotatePosition(fromDirection, toDirection, rate, 0.5f, 0.0f);
    rotation.x = getPitch(direction, mm::Vec3::unitZ);
    rotation.y = getYaw(direction, mm::Vec3::unitZ);
    rotation.z = from.unknown10.z + (to.unknown10.z - from.unknown10.z) * 0.5f * rate;
    fov = from.unknown20 + (to.unknown20 - from.unknown20) * 0.5f * rate;
  } else {
    f32 rate = slowOut((t - 0.5f) * 2.0f);
    position = calcAxisRotatePosition(from.unknown00, to.unknown00, rate, 0.5f, 0.5f);
    mm::Vec3 fromDirection = mm::Vec3::zero;
    mm::Vec3 toDirection = mm::Vec3::zero;
    mm::Quat fromRotation = unknown169(from.unknown10.x, from.unknown10.y, 0.0f);
    fromRotation.unknown006(mm::Vec3::unitZ, fromDirection);
    mm::Quat toRotation = unknown169(to.unknown10.x, to.unknown10.y, 0.0f);
    toRotation.unknown006(mm::Vec3::unitZ, toDirection);
    mm::Vec3 direction = calcAxisRotatePosition(fromDirection, toDirection, rate, 0.5f, 0.5f);
    rotation.x = getPitch(direction, mm::Vec3::unitZ);
    rotation.y = getYaw(direction, mm::Vec3::unitZ);
    rotation.z = from.unknown10.z + (to.unknown10.z - from.unknown10.z) * 0.5f + (to.unknown10.z - from.unknown10.z) * 0.5f * rate;
    fov = from.unknown20 + (to.unknown20 - from.unknown20) * 0.5f + (to.unknown20 - from.unknown20) * 0.5f * rate;
  }
}

// 1.0.0: 0x71001e4a10, 292 instructions. Coordinate type 1 follows the object of `m_handle` (its world rotation as Euler angles, only the yaw is used), type 2 the base rotation
// `unknown10120`. The near clip is a temporary: the game copies it into a stack slot right before the call (`str w8, [sp, #28]` after the argument registers), a named local gives 14
// differing lines of scheduling.
void GimmickCamera::updateParamsByCoordinateType() {
  switch (unknown100f4) {
  case 1: {
    GfObjAcc acc(m_handle);
    if (acc.isValid()) {
      const fw::Transform &transform = acc.getWorldTransform();
      mm::Vec3 euler;
      mm::quatToEuler(transform.unknown10, euler);
      mm::Quat quat = unknown169(0.0f, euler.y, 0.0f);
      m_pos = quat.rotate(m_pos);
      m_pos += transform.unknown00;
      m_rot.y += euler.y;
      if (m_collision) {
        mm::Vec3 target = transform.unknown00;
        target.y += 0.5f;
        CameraUtilities::updateCollision(m_coliCheckConfig, m_pos, target, unknownd0, f32(m_nearClip));
      }
    }
    break;
  }
  case 2: {
    mm::Quat quat = unknown169(0.0f, unknown10120, 0.0f);
    m_pos = quat.rotate(m_pos);
    m_pos += unknown10110;
    m_rot.y += unknown10120;
    break;
  }
  }
}

const s32 &GimmickCamera::getIndex() const { return m_index; }

const f32 &GimmickCamera::getFrame() const { return m_frame; }

const f32 &GimmickCamera::getSpeed() const { return m_speed; }

const f32 &GimmickCamera::getControlSpeed() const { return m_controlSpeed; }

void GimmickCamera::clear() {
  if (!unknown100f8) {
    unknown00e0.clear();
  }
}

const mm::mtl::RTTI *GimmickCamera::getRTTI() const { return &m_rtti; }

const char *GimmickCamera::getName() const { return "GimmickCamera"; }

} // namespace gf
