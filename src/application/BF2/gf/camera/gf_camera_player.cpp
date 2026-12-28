#include "gf/camera/gf_camera_player.h"

#include <cmath>

#include "battle/battle_global.h"
#include "bdat.h"
#include "framework/framework.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reflection.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/camera/gf_camera_player_target.h"
#include "gf/camera/gf_camera_utilities.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_manager.h"
#include "gf/data/gf_data_option.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "ml/dev_graph.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"

namespace fw {
enum CAMERA_PRIO : int;
} // namespace fw

namespace gf {

class GfObj;

void PlayerCamera::createReflection(fw::Reflection *reflection, const char *name, u32 index) {
#line 45
  fw::ReflectionValueStruct *value = new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueStruct(name, sizeof(unknown002));
#line 46
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("fov", offsetof(unknown002, fov), 1.0f, 90.0f, 40.0f));
#line 47
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("collision_size", offsetof(unknown002, collision_size), 0.01f, 1.0f, 0.25f));
#line 48
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("distance_minimum", offsetof(unknown002, distance_minimum), 0.01f, 100.0f, 2.0f));
#line 49
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("distance_maximum", offsetof(unknown002, distance_maximum), 0.01f, 100.0f, 15.0f));
#line 50
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("distance_default", offsetof(unknown002, distance_default), 0.01f, 100.0f, 7.0f));
#line 51
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("camera_height", offsetof(unknown002, camera_height), 0.0f, 100.0f, 1.7f));
#line 52
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("look_height", offsetof(unknown002, look_height), 0.0f, 100.0f, 1.5f));
#line 53
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("height_min", offsetof(unknown002, height_min), -5.0f, 0.0f, -0.5f));
#line 54
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("height_max", offsetof(unknown002, height_max), 0.0f, 5.0f, 0.5f));
#line 55
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("pitch_limit_upper", offsetof(unknown002, pitch_limit_upper), 0.0f, 89.0f, 75.0f));
#line 56
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("pitch_limit_lower", offsetof(unknown002, pitch_limit_lower), 0.0f, 89.0f, 75.0f));
#line 57
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("damp_horizontal_revise", offsetof(unknown002, damp_horizontal_revise), 0.01f, 1.0f, 0.1f));
#line 58
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("damp_vertical_revise", offsetof(unknown002, damp_vertical_revise), 0.01f, 1.0f, 0.1f));
#line 59
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("zoom_speed", offsetof(unknown002, zoom_speed), 0.01f, 100.0f, 0.8f));
#line 60
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("yaw_speed", offsetof(unknown002, yaw_speed), 0.01f, 10.0f, 4.0f));
#line 61
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("pitch_speed", offsetof(unknown002, pitch_speed), 0.01f, 10.0f, 4.0f));
#line 62
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("height_speed", offsetof(unknown002, height_speed), 0.01f, 0.1f, 0.1f));
#line 63
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("rotate_revise", offsetof(unknown002, rotate_revise), 0.01f, 1.0f, 0.07f));
#line 64
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("rotate_revise_at_manual", offsetof(unknown002, rotate_revise_at_manual), 0.01f, 1.0f, 0.2f));
#line 65
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("rotate_revise_at_reset", offsetof(unknown002, rotate_revise_at_reset), 0.01f, 1.0f, 0.2f));
#line 66
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("rotate_revise_at_slope", offsetof(unknown002, rotate_revise_at_slope), 0.01f, 1.0f, 0.03f));
#line 67
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("distance_revise", offsetof(unknown002, distance_revise), 0.01f, 1.0f, 0.2f));
#line 68
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__)
                 fw::ReflectionValueF32("target_range_width", offsetof(unknown002, target_range_width), 0.0f, static_cast<f32>(ml::DevGraph::getRootWidth()), 100.0f));
#line 69
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__)
                 fw::ReflectionValueF32("target_range_height", offsetof(unknown002, target_range_height), 0.0f, static_cast<f32>(ml::DevGraph::getRootHeight()), 100.0f));
#line 71
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32(
      "target_range_offset_y", offsetof(unknown002, target_range_offset_y), static_cast<f32>(ml::DevGraph::getRootHeight()) * -0.5f, static_cast<f32>(ml::DevGraph::getRootHeight()) * 0.5f, 0.0f));
#line 72
  fw::ReflectionValueBitset32 *flags = new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueBitset32("flags", offsetof(unknown002, flags));
#line 73
  flags->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueFlag("slope_revise_enable", 0x10, true));
#line 74
  flags->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueFlag("horizontal_reverse_enable", 0x20, false));
#line 75
  flags->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueFlag("vertical_reverse_enable", 0x40, false));
#line 76
  flags->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueFlag("semimanual_enable", 0x80, false));
#line 77
  flags->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueFlag("ship_curve", 0x100, false));
#line 78
  flags->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueFlag("ship_random", 0x200, false));
  value->add(flags);
#line 80
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueU32("camera_type", offsetof(unknown002, camera_type), 0u, 1u, 0u));
#line 81
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("ship_roll_min", offsetof(unknown002, ship_roll_min), 1.0f, 90.0f, 2.0f));
#line 82
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("ship_roll_max", offsetof(unknown002, ship_roll_max), 1.0f, 90.0f, 5.0f));
#line 83
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("ship_roll_move", offsetof(unknown002, ship_roll_move), 0.001f, 1.0f, 0.04f));
#line 84
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("ship_pitch_min", offsetof(unknown002, ship_pitch_min), 0.01f, 5.0f, 0.2f));
#line 85
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("ship_pitch_max", offsetof(unknown002, ship_pitch_max), 0.01f, 5.0f, 0.5f));
#line 86
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("ship_pitch_move", offsetof(unknown002, ship_pitch_move), 0.001f, 1.0f, 0.005f));
#line 87
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueS32("look_bone", offsetof(unknown002, look_bone), 0, 1, 0));
#line 88
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("side_distance_min", offsetof(unknown002, side_distance_min), -5.0f, 0.0f, -1.0f));
#line 89
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("side_distance_max", offsetof(unknown002, side_distance_max), 0.0f, 5.0f, 1.0f));
#line 90
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("side_distance1", offsetof(unknown002, side_distance[0]), -5.0f, 5.0f, -0.5f));
#line 91
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("side_distance2", offsetof(unknown002, side_distance[1]), -5.0f, 5.0f, 0.0f));
#line 92
  value->add(new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::ReflectionValueF32("side_distance3", offsetof(unknown002, side_distance[2]), -5.0f, 5.0f, 0.5f));
  reflection->setReflectionStruct(index, value);
}

static bool unknown007; // Inferred role: onActivate already ran, cleared by the constructor and setOnceOff; original variable name unknown.

// Forms of the constructor (1.0.0: 0x71001d9678, 281 instructions), each measured against the game:
// - the stores of the two configs after the camera clip distances are written 00, 10, 04 of each: another order gives the scheduler's other order of the two constants (-9 and -10 as `orr`).
// - `rootHeight` makes the game's order of the two `scvtf` (height first): with both conversions in the division the width goes first.
// - the sums of the speed rows are converted from u32 (`ucvtf`); the cast of the u8 to f32 gives `scvtf`.
PlayerCamera::PlayerCamera(fw::ParamAdapter &param)
    : fw::Camera(static_cast<fw::CAMERA_PRIO>(55)), m_GF_OBJ_HANDLE(unknown020), m_paramAdapter(param), unknownb8(0.0f), m_saveYaw(0.0f), unknownc0(0.0f), m_savePitch(0.0f), unknownc8(0.0f),
      unknowncc(0.0f), unknownd0(0.0f), m_saveDistance(0.0f), unknownd8(0.0f), m_saveHeight(0.0f), unknowne0(0.0f), unknowne4(0.0f), m_saveSide(1), unknownec(0.0f), unknownf0(0.0f), unknownf4(0.0f),
      unknownf8(0.0f), unknown100(mm::Vec3::zero), unknown110(mm::Vec3::zero), m_manual(false), unknown121(false), unknown122(false), unknown123(false), unknown124(false), unknown125(false),
      unknown126(false), unknown127(false), unknown128(0), unknown5180(mm::Vec3::zero), unknown5190(false), unknown51a0(mm::Vec3::zero), unknown51b0(0.0f), unknown52c0(1.0f),
      unknown52c4(RESET_CAMERA_WALL_TIMING_UNKNOWN_1), unknown52c8(false), unknown52cc(0.0f), unknown52d0(0.0f) {
  m_nearClip = 0.4f;
  m_farClip = 80000.0f;
  unknown12c.unknown00 = 9;
  unknown12c.unknown10 = 1;
  unknown12c.unknown04 = 0xfffffff7;
  unknown144.unknown00 = 9;
  unknown144.unknown10 = 1;
  unknown144.unknown04 = 0xfffffff6;
  unknown160.clear();
  unknown007 = false;
  s32 width = ml::DevGraph::getRootWidth();
  s32 height = ml::DevGraph::getRootHeight();
  if (width >= 1 && height >= 1) {
    f32 rootHeight = static_cast<f32>(height);
    unknown52c0 = static_cast<f32>(width) / rootHeight;
  }
  unknown52d0 = tanf(static_cast<const unknown002 *>(m_paramAdapter.unknown00->param)->fov * mm::DEG_TO_RAD * 0.5f) * 0.4f;
  unknown52cc = unknown52d0 * unknown52c0;
  u8 *maxLevel = GfDataBdat::getFP(BDAT_CAM_MAX_LEVEL);
  unknown52d4 = Bdat::getValCheck(maxLevel, "ZoomSpeed", 1, 1);
  unknown52d5 = Bdat::getValCheck(maxLevel, "RotSpeed", 1, 1);
  unknown52d6 = Bdat::getValCheck(maxLevel, "RevReset", 1, 1);
  unknown52d7 = Bdat::getValCheck(maxLevel, "RevAuto", 1, 1);
  u8 *params = GfDataBdat::getFP(BDAT_CAM_PARAMS);
  s32 count = Bdat::getIdCount(params);
  s32 top = Bdat::getIdTop(params);
  unknown52d8.clear();
  for (s32 id = top; id < top + count; id++) {
    unknown001 speed;
    speed.unknown00 = static_cast<u32>(static_cast<u8>(Bdat::getValCheck(params, "ZoomSpeed", id, 1))) * 0.01f;
    speed.unknown04 = static_cast<u32>(static_cast<u8>(Bdat::getValCheck(params, "YawRotSpeed", id, 1))) * mm::DEG_TO_RAD;
    speed.unknown08 = static_cast<u32>(static_cast<u8>(Bdat::getValCheck(params, "PitchRotSpeed", id, 1))) * mm::DEG_TO_RAD;
    speed.unknown0c = static_cast<u32>(static_cast<u8>(Bdat::getValCheck(params, "RevReset", id, 1))) * 0.01f;
    speed.unknown10 = static_cast<u32>(static_cast<u8>(Bdat::getValCheck(params, "RevAuto", id, 1))) * 0.01f;
    unknown52d8.push_back(speed);
  }
}

PlayerCamera::~PlayerCamera() { ; }

void PlayerCamera::updateViewMatrix() {
  updateCollision2(unknown40, unknown50);
  unknownd0 = m_saveDistance;
  Camera::updateViewMatrix();
}

// Inferred helper: distance from the end of a collision ray to its hit, zero without a hit; original name unknown. Evidence: inlined four times in gf::PlayerCamera::updateCollision2 (1.0.0:
// 0x71001d9ba8).
static f32 unknown008(PlayerCamera &camera, const mm::Vec3 &start, const mm::Vec3 &end) {
  mm::Vec3 hit;
  if (!camera.getHitPosition(camera.unknown12c, start, end, hit)) {
    return 0.0f;
  }
  mm::Vec3 delta = end - hit;
  return delta.unknown007();
}

// Form of updateCollision2() (1.0.0: 0x71001d9ba8, 796 instructions) that no other spelling gave: the shift is built from the three components of the normalised axis,
// `mm::Vec3(shiftAxis.x, shiftAxis.y, shiftAxis.z) * shift`, in each arm. The game reads the three components with `fmov s, w` together before the three `fmul`
// (0x71001da258, 0x71001da2b4); `shiftAxis * shift`, `delta = shiftAxis * shift`, a `delta = shiftAxis; delta *= shift` copy (an integer copy) and `Vec3 axis = shiftAxis` all read each
// component right before its product, which is 10 differing lines: the three phi registers of the axis (normalised or `Vec3::zero`) come out as x w10, y w8, z w9 where the game
// has x w9, y w8, z w10 (greedy allocation takes the live ranges by size, and the copies of the three components sit further apart in each arm).
void PlayerCamera::updateCollision2(mm::Vec3 &position, mm::Vec3 &target) {
  const unknown002 *param = m_paramAdapter.get<unknown002>();
  mm::Vec3 direction = position - target;
  f32 distance = direction.unknown007();
  direction.unknown001();
  mm::Vec3 right;
  right.unknown004(direction, mm::Vec3::unitY);
  if (!right.unknown003()) {
    right.unknown001();
  }
  mm::Vec3 up;
  up.unknown004(right, direction);
  if (!up.unknown003()) {
    up.unknown001();
  }
  right *= unknown52cc;
  up *= unknown52d0;
  // `size` is kept: with the member read at its use the function has 794 instructions (first difference at the start).
  f32 size = param->collision_size;
  mm::Vec3 side = right;
  side.unknown001();
  side *= unknown52cc + 0.1f;
  mm::Vec3 start = up + target;
  mm::Vec3 end = side + start;
  f32 rightTop = unknown008(*this, start, end);
  start = target - up;
  end = side + start;
  f32 rightBottom = unknown008(*this, start, end);
  start = up + target;
  end = start - side;
  f32 leftTop = unknown008(*this, start, end);
  start = target - up;
  end = start - side;
  f32 leftBottom = unknown008(*this, start, end);
  f32 hitRight = mm::max(rightTop, rightBottom);
  f32 hitLeft = mm::max(leftTop, leftBottom);
  f32 length = distance + size;
  mm::Vec3 forward = direction * length;
  mm::Vec3 shiftAxis = side;
  shiftAxis.unknown001();
  if (hitRight < hitLeft) {
    f32 shift = hitLeft - hitRight;
    mm::Vec3 delta = mm::Vec3(shiftAxis.x, shiftAxis.y, shiftAxis.z) * shift;
    position += delta;
    target += delta;
  } else {
    f32 shift = hitRight - hitLeft;
    mm::Vec3 delta = mm::Vec3(shiftAxis.x, shiftAxis.y, shiftAxis.z) * shift;
    position -= delta;
    target -= delta;
  }
  unknown5200[0].start = (up + target) - right;
  unknown5200[1].start = right + (up + target);
  unknown5200[2].start = (target - up) - right;
  unknown5200[3].start = right + (target - up);
  unknown5200[0].end = forward + unknown5200[0].start;
  unknown5200[1].end = forward + unknown5200[1].start;
  unknown5200[2].end = forward + unknown5200[2].start;
  unknown5200[3].end = forward + unknown5200[3].start;
  bool isHit = false;
  f32 nearest = 0.0f;
  for (unknown006 *ray = unknown5200; ray != &unknown5200[4]; ray++) {
    mm::Vec3 hit;
    if (getHitPosition(unknown12c, ray->start, ray->end, hit)) {
      mm::Vec3 delta = hit - ray->start;
      f32 rayDistance = delta.unknown007();
      if (!isHit) {
        nearest = rayDistance;
      } else if (rayDistance < nearest) {
        nearest = rayDistance;
      }
      isHit = true;
    }
  }
  if (!isHit) {
    return;
  }
  // `origin` is kept: with `target` read directly the function has 799 instructions.
  const mm::Vec3 origin = target;
  mm::Vec3 back = position - origin;
  back.unknown001();
  mm::Vec3 offset = position + back * param->collision_size - origin;
  f32 ratio = nearest / offset.unknown007();
  mm::Vec3 delta = direction;
  delta *= distance;
  delta *= ratio;
  position = target + delta;
  unknownd0 = distance * ratio;
}

// __LINE__ must be 233 as in the original file: it is the line argument of the allocation.
mm::mtl::IntrusivePtr<fw::Camera> PlayerCamera::create() {
  const fw::ParamList *paramList = fw::ParamManager::get()->unknown408[19].operator->();
  fw::ParamAdapter adapter;
  adapter.unknown00 = paramList->unknown0c > 0 ? &paramList->unknown10[0] : nullptr;
#line 233
  return new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) PlayerCamera(adapter);
}

// Inferred helper: position of the camera on the player target in the frame of the camera, at the default distance and the look height above the camera height; original name unknown.
// The game repeats it inline in resetClimb(), reset() and resetLoad() (1.0.0: 0x71001dc168, 0x71001dd84c, 0x71001ddbb0; no call). Evidence for the forms, measured against the game:
// - `cameraHeight` places the load of camera_height before the load of look_height (0x71001dc1bc: ldp of distance_default and camera_height, then ldr of look_height); with the
//   subtraction written out the order is look_height, camera_height and the ldp pairs the other two (5 differing lines).
// - `+ 0.0f` is the fadd of distance_default with zero (0x71001dc1cc).
// The helper returns the vector and the callers keep `pitchPosition` and `forward`: a helper that also calls getPitch ends its locals before the last call of resetClimb() and
// reset(), which then becomes a tail call (159 instructions against the game's 153 and 212 against 206; resetLoad() matches either way).
static mm::Vec3 unknown003(PlayerCamera *camera) {
  const PlayerCamera::unknown002 *param = static_cast<const PlayerCamera::unknown002 *>(camera->m_paramAdapter.unknown00->param);
  f32 cameraHeight = param->camera_height;
  return mm::Vec3(0.0f, param->look_height - cameraHeight, param->distance_default + 0.0f);
}

// Inferred helper: sets the position of the player target and the previous one, and clears the flag of the changed target, before the tracked position; original name unknown. The game
// repeats these stores inline in resetClimb(), reset() and resetLoad() (1.0.0: 0x71001dc168, 0x71001dd84c, 0x71001ddbb0); resetBattleWarp() (0x71001dde34) has the same without the flag.
static void unknown004(PlayerCamera *camera, PlayerCameraTarget *target) {
  camera->unknown110 = target->m_transform.unknown00;
  camera->unknown100 = camera->unknown110;
  camera->unknown5190 = false;
  camera->unknown51a0 = camera->unknown100;
}

// Forms of onActivate() (1.0.0: 0x71001da8c4, 366 instructions), each measured against the game:
// - the yaw block, `pitchPosition` and `forward` are written as in reset(); the frame of 0x90 bytes needs both in blocks: the two vectors of `position` and `lookTarget` then share the
//   slots of `forward` (sp+0, the second argument of updateCollision2 and setLookAt) and `pitchPosition` (sp+0x10), with `pitchPosition` at function level the frame is 0xb0.
// - `height` is written once and the offset of the camera height inline in the two sums: with a local `offset` the sum of the target (0x71001dac4c) has its operands swapped.
// - `pitch` places the load of unknownc0 before the load of unknownc8 (0x71001dac6c): with `-unknownc8 - unknownc0` in the argument the two registers of the loads and the fsub swap
//   (4 differing lines).
void PlayerCamera::onActivate() {
  if (unknown007) {
    return;
  }
  unknown007 = true;
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  if (target != nullptr) {
    const fw::Transform &transform = target->m_transform;
    const unknown002 *param = m_paramAdapter.get<unknown002>();
    {
      mm::Vec3 direction;
      mm::Vec3 reference = mm::Vec3::unitZ;
      direction = mm::Vec3(-reference.x, -reference.y, -reference.z);
      const mm::Quat targetRotation = target->m_transform.unknown10;
      targetRotation.unknown006(direction, direction);
      unknownb8 = m_saveYaw = getYaw(direction, reference);
    }
    {
      mm::Vec3 pitchPosition = unknown003(this);
      mm::Vec3 forward = mm::Vec3::unitZ;
      unknownc8 = getPitch(pitchPosition, forward);
    }
    unknownc0 = 0.0f;
    m_savePitch = 0.0f;
    unknownd0 = m_saveDistance = GfDataUtil::getPlayerCameraDistance();
    unknownd8 = m_saveHeight = GfDataUtil::getCameraHeight();
    m_saveSide = GfDataUtil::getCameraSide();
    unknowne0 = unknowne4 = param->side_distance[m_saveSide];
    unknown110 = target->m_transform.unknown00;
    unknown100 = unknown110;
    const unknown002 *base = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param);
    f32 height = ((unknownd0 - base->distance_minimum) / (base->distance_maximum - base->distance_minimum)) * base->height_max;
    updateTarget(transform, true);
    unknownb8 = m_saveYaw;
    unknownc0 = m_savePitch;
    unknown5190 = false;
    unknown51a0 = unknown100;
    mm::Quat rotation = unknown169(0.0f, unknownb8, 0.0f);
    unknown5180 = rotation.rotate(mm::Vec3::unitZ * unknownd0);
    unknown5180 += unknown100;
    f32 pitch = unknownc0;
    mm::Quat pitchRotation = unknown169(-unknownc8 - pitch, unknownb8, 0.0f);
    mm::Vec3 position = pitchRotation.rotate(mm::Vec3::unitZ * unknownd0);
    position += unknown100;
    mm::Vec3 lookTarget = unknown100;
    position.y += height + param->look_height + unknownd8;
    lookTarget.y += height + param->look_height + unknownd8;
    if (fabsf(unknowne0) >= 0.01f) {
      updateCollisionSide(position, lookTarget);
    }
    updateCollision2(position, lookTarget);
    unknownd0 = m_saveDistance;
    m_fov = param->fov;
    setLookAt(position, lookTarget, 0.0f);
  }
}

bool PlayerCamera::isResetClimb() {
  f32 yaw = getYaw(PlayerCameraTarget::get()->unknown60, mm::Vec3::unitZ);
  f32 target = unknownb8;
  if (target < 0.0f) {
    target += 6.2831855f;
  }
  f32 diff = fabsf(yaw - target);
  return diff > 1.4835299f && diff < 4.7996554f;
}

void PlayerCamera::updateTracking(bool param1, bool param2) {
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  mm::Vec3 position = unknown100;
  f32 rate;
  if (m_GF_OBJ_HANDLE == unknown020 || !target->unknown45) {
    if (!unknown126 && !unknown5190) {
      unknown51a0.x = position.x;
      unknown51a0.z = position.z;
      rate = 0.2f;
    } else {
      bool &isMoving = unknown5190;
      if (unknown126) {
        isMoving = true;
        unknown126 = false;
      }
      f32 distance = sqrtf((position.x - unknown51a0.x) * (position.x - unknown51a0.x) + (position.z - unknown51a0.z) * (position.z - unknown51a0.z));
      rate = 0.3f;
      if (distance < 0.05f) {
        isMoving = false;
      }
    }
  } else {
    unknown126 = true;
    f32 distance = sqrtf((position.x - unknown51a0.x) * (position.x - unknown51a0.x) + (position.z - unknown51a0.z) * (position.z - unknown51a0.z));
    bool &isMoving = unknown5190;
    if (!isMoving) {
      rate = 0.0f;
      if (distance > 1.5f) {
        isMoving = true;
      }
    } else {
      rate = 0.1f;
      if (distance < 0.05f) {
        isMoving = false;
      }
    }
  }

  if (!param1) {
    if (param2) {
      unknown51a0.y = position.y;
      unknown51b0 = position.y;
    } else if (!target->unknown42) {
      if (unknown125) {
        unknown125 = false;
        unknown51b0 = target->unknown48;
      }
      if (unknown51b0 - target->unknown48 < 1.0f) {
        unknown51b0 = target->unknown48;
      }
      if (position.y < unknown51a0.y) {
        unknown51a0.y = position.y;
      }
      if (target->unknown43) {
        unknown51a0.y = position.y;
      }
      if (!target->unknown44) {
        position.y = unknown100.y;
        unknown51a0.y = position.y;
        unknown51b0 = position.y;
      }
    } else {
      if (!unknown125) {
        unknown125 = true;
        unknown51b0 = unknown51a0.y;
      }
      bool isLimit = target->unknown46;
      f32 limit = target->unknown48;
      f32 tracked = unknown51b0;
      f32 current = unknown100.y;
      position.y = mm::max(tracked, limit);
      if (current < tracked) {
        position.y = isLimit && current < limit ? limit : current;
        unknown51a0.y = position.y;
      }
      if (target->unknown43) {
        unknown51a0.y = position.y;
      }
    }
  } else {
    unknown51b0 = position.y;
  }

  unknown51a0.x += rate * (position.x - unknown51a0.x);
  unknown51a0.y += (position.y - unknown51a0.y) * 0.2f;
  unknown51a0.z += rate * (position.z - unknown51a0.z);
}

// Inferred helper: ease-out of the stick deflection; original name unknown. Evidence: inlined twice in gf::PlayerCamera::updatePadControl (1.0.0: 0x71001dc6e8); the same curve is
// GimmickCamera::fastOut.
static f32 unknown009(f32 t) {
  f32 x = sinf(t * 1.5707964f + 4.712389f) + 1.0f;
  return x + (1.0f - x) * 0.0f;
}

// Ruling 8: the two reset branches (unknown41 and unknown40) repeat the block that turns the camera behind the player. As a helper with its own vectors the function has 495 instructions, with the
// vectors passed 482, against 653: clang leaves the helper out of line.
void PlayerCamera::updatePadControl(const fw::UpdateInfo &info, const fw::Transform &transform) {
  m_cameraPadData.update();
  SDataOption *option = GfDataManager::getDataOption();
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  f32 x = m_cameraPadData.m_ARX;
  f32 y = m_cameraPadData.m_ARY;
  f32 absX;
  f32 absY;
  if (!(unknownf8 > 0.0f)) {
    absX = fabsf(x);
    absY = fabsf(y);
  } else {
    unknownf8 -= 1.0f;
    x = 0.0f;
    y = 0.0f;
    absX = 0.0f;
    absY = 0.0f;
  }
  const unknown002 *param = m_paramAdapter.get<unknown002>();
  if (m_cameraPadData.unknown42) {
    if (absX < absY) {
      u32 index = GfDataManager::getDataOption()->unknown04[6];
      if (unknown52d4 <= index) {
        index = 0;
      }
      m_saveDistance += y * unknown52d8[index].unknown00;
      mm::clampRef(m_saveDistance, param->distance_minimum, param->distance_maximum);
      GfDataUtil::setPlayerCameraDistance(m_saveDistance);
      x = 0.0f;
      y = 0.0f;
      absX = 0.0f;
      absY = 0.0f;
    } else {
      y = 0.0f;
      absY = 0.0f;
    }
  }
  if (m_cameraPadData.unknown43) {
    if (absY < absX) {
      m_saveHeight += x * param->height_speed;
      mm::clampRef(m_saveHeight, param->height_min, 0.0f);
      GfDataUtil::setCameraHeight(m_saveHeight);
      x = 0.0f;
      y = 0.0f;
      absX = 0.0f;
      absY = 0.0f;
    } else {
      x = 0.0f;
      absX = 0.0f;
    }
  }
  s8 side = m_saveSide;
  if (m_cameraPadData.unknown44) {
    side -= 1;
    mm::clampRef<s8>(side, 0, 2);
  } else if (m_cameraPadData.unknown45) {
    side += 1;
    mm::clampRef<s8>(side, 0, 2);
  } else {
    side = m_cameraPadData.unknown46 ? 1 : side;
  }
  if (side != m_saveSide) {
    m_saveSide = side;
    GfDataUtil::setCameraSide(side);
    unknowne4 = param->side_distance[m_saveSide];
  }
  mm::Vec3 direction;
  mm::Vec3 forward;
  if (!m_manual) {
    if (0.0f < absY || 0.0f < absX) {
      m_manual = true;
      unknown121 = false;
      GfDataUtil::setCameraFreeMode(true);
      if (m_GF_OBJ_HANDLE != unknown020 && target->unknown45) {
        SCOM_SET_CAMTYPE::create(0);
      }
    } else if (!unknown121 && !unknown122) {
      mm::Vec3 delta = transform.unknown00 - unknown5180;
      if (!delta.isError() && !delta.unknown003()) {
        delta.unknown001();
        // `delta * unknownd0` gives 26 differing rows (phi registers of the normalisation).
        mm::Vec3 scaled(delta.x * unknownd0, delta.y * unknownd0, delta.z * unknownd0);
        mm::Vec3 look = transform.unknown00 - scaled;
        mm::Vec3 from = look - transform.unknown00;
        mm::Vec3 axis = mm::Vec3::unitZ;
        f32 yaw = getYaw(from, axis);
        if (m_saveYaw != yaw) {
          unknownb8 = m_saveYaw = yaw;
          GfDataUtil::setCameraYaw(yaw);
        }
      }
    }
  }
  if (unknown121) {
    return;
  }
  if (m_cameraPadData.unknown41) {
    m_manual = false;
    unknown121 = true;
    unknownf8 = 5.0f;
    GfDataUtil::setCameraFreeMode(false);
    forward = mm::Vec3::unitZ;
    direction = mm::Vec3(-forward.x, -forward.y, -forward.z);
    {
      const mm::Quat targetRotation = transform.unknown10;
      targetRotation.unknown006(direction, direction);
    }
    m_saveYaw = getYaw(direction, forward);
    direction = unknown003(this);
    forward = mm::Vec3::unitZ;
    unknownc8 = getPitch(direction, forward);
    m_savePitch = 0.0f;
    GfDataUtil::setCameraYaw(m_saveYaw);
    GfDataUtil::setCameraPitch(m_savePitch);
    m_saveSide = 1;
    GfDataUtil::setCameraSide(1);
    unknowne0 = unknowne4 = param->side_distance[m_saveSide];
    m_saveDistance = param->distance_default;
    m_saveHeight = -0.5f;
    GfDataUtil::setPlayerCameraDistance(m_saveDistance);
    GfDataUtil::setCameraHeight(m_saveHeight);
    if (m_GF_OBJ_HANDLE != unknown020 && target->unknown45) {
      SCOM_SET_CAMTYPE::create(1);
    }
    return;
  }
  if (m_cameraPadData.unknown40) {
    m_manual = false;
    unknown121 = true;
    unknownf8 = 5.0f;
    GfDataUtil::setCameraFreeMode(false);
    forward = mm::Vec3::unitZ;
    direction = mm::Vec3(-forward.x, -forward.y, -forward.z);
    {
      const mm::Quat targetRotation = transform.unknown10;
      targetRotation.unknown006(direction, direction);
    }
    m_saveYaw = getYaw(direction, forward);
    direction = unknown003(this);
    forward = mm::Vec3::unitZ;
    unknownc8 = getPitch(direction, forward);
    m_savePitch = 0.0f;
    GfDataUtil::setCameraYaw(m_saveYaw);
    GfDataUtil::setCameraPitch(m_savePitch);
    if (m_GF_OBJ_HANDLE != unknown020 && target->unknown45) {
      SCOM_SET_CAMTYPE::create(1);
    }
    return;
  }
  if (!m_manual) {
    return;
  }
  if (option->unknown04[1]) {
    x = -x;
  }
  if (option->unknown04[0]) {
    y = -y;
  }
  f32 yawRate = unknown009(absX);
  f32 pitchRate = unknown009(absY);
  if (x < 0.0f) {
    yawRate = -yawRate;
  }
  if (y < 0.0f) {
    pitchRate = -pitchRate;
  }
  u32 yawIndex = GfDataManager::getDataOption()->unknown04[5];
  if (unknown52d5 <= yawIndex) {
    yawIndex = 0;
  }
  yawRate *= unknown52d8[yawIndex].unknown04;
  u32 pitchIndex = GfDataManager::getDataOption()->unknown04[5];
  if (unknown52d5 <= pitchIndex) {
    pitchIndex = 0;
  }
  pitchRate *= unknown52d8[pitchIndex].unknown08;
  m_saveYaw = yawRate + unknownb8;
  if (m_saveYaw > 6.2831855f) {
    m_saveYaw += -6.2831855f;
  } else if (m_saveYaw < -6.2831855f) {
    m_saveYaw += 6.2831855f;
  }
  unknownb8 = m_saveYaw;
  m_savePitch = pitchRate + unknownc0;
  f32 lower = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param)->pitch_limit_lower * -mm::DEG_TO_RAD;
  f32 upper = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param)->pitch_limit_upper * mm::DEG_TO_RAD;
  lower -= unknownc8;
  upper -= unknownc8;
  mm::clampRef(m_savePitch, lower, upper);
  unknownc0 = m_savePitch;
  if (yawRate != 0.0f) {
    GfDataUtil::setCameraYaw(m_saveYaw);
  }
  if (pitchRate != 0.0f) {
    GfDataUtil::setCameraPitch(m_savePitch);
  }
}

f32 PlayerCamera::getRotateRevise() {
  const unknown002 *param = m_paramAdapter.get<unknown002>();
  u32 index = GfDataManager::getDataOption()->unknown04[4];
  if (unknown52d7 <= index) {
    index = 0;
  }
  f32 revise = unknown52d8[index].unknown10;
  if (m_manual) {
    revise = param->rotate_revise_at_manual;
  } else if (unknown121) {
    u32 reset = GfDataManager::getDataOption()->unknown04[3];
    if (unknown52d6 <= reset) {
      reset = 0;
    }
    revise = unknown52d8[reset].unknown0c;
  } else if (unknown122) {
    revise = unknownec;
    if (revise > 0.1f) {
      revise = 0.1f;
    }
  }
  return revise;
}

// Inferred helper: applies the camera pitch of the slope; original name unknown.
static void unknown042(PlayerCamera &camera, f32 pitch) {
  if (pitch == 0.0f) {
    if (camera.m_savePitch != 0.0f) {
      camera.m_savePitch = 0.0f;
      GfDataUtil::setCameraPitch(0.0f);
    }
  } else {
    if (camera.m_savePitch != pitch) {
      camera.m_savePitch = pitch;
      f32 lower = static_cast<const PlayerCamera::unknown002 *>(camera.m_paramAdapter.unknown00->param)->pitch_limit_lower * -mm::DEG_TO_RAD;
      f32 upper = static_cast<const PlayerCamera::unknown002 *>(camera.m_paramAdapter.unknown00->param)->pitch_limit_upper * mm::DEG_TO_RAD;
      lower -= camera.unknownc8;
      upper -= camera.unknownc8;
      mm::clampRef(camera.m_savePitch, lower, upper);
      GfDataUtil::setCameraPitch(camera.m_savePitch);
    }
    camera.unknown123 = true;
  }
}

void PlayerCamera::updateSlope(const mm::Vec3 &) {
  unknown123 = false;
  if (m_manual) {
    return;
  }
  if (GfDataManager::getDataOption()->unknown04[7]) {
    PlayerCameraTarget *target = PlayerCameraTarget::get();
    if (target->unknown44 && !(unknown100.y - target->unknown48 > 4.0f)) {
      mm::Vec3 normal = target->unknown50;
      const mm::Vec3 up = mm::Vec3::unitY;
      f32 slope = mm::unknown034(normal, up);
      if (std::abs(slope) <= 0.0f || std::abs(slope) >= 3.1415927f) {
        unknown042(*this, 0.0f);
        return;
      }
      mm::Vec3 side;
      side.unknown004(up, normal);
      side.y = 0.0f;
      mm::Vec3 direction = unknown50 - unknown40;
      direction.y = 0.0f;
      direction.unknown001();
      side.unknown001();
      // Ruling 8: mm::unknown034(direction, side) gives 272 instructions against 272 with the first two terms of the dot product added in the other order.
      f32 sideCosine = direction.unknown005(side);
      mm::clampRef(sideCosine, -1.0f, 1.0f);
      f32 angle = mm::acos(sideCosine);
      if (std::abs(angle) <= 0.0f || std::abs(angle) >= 3.1415927f) {
        unknown042(*this, 0.0f);
        return;
      }
      f32 sign = direction.z * side.x - direction.x * side.z < 0.0f ? -1.0f : 1.0f;
      f32 rate = angle > 1.5707964f ? 1.0f - (angle - 1.5707964f) / 1.5707964f : angle / 1.5707964f;
      unknown042(*this, sign * (slope * rate));
      return;
    }
  }
  unknown042(*this, 0.0f);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The pitch follows at the yaw rate, except on a slope. User: PlayerCamera::update (1.0.0: 0x71001db768). Tried without it, 596 of 609 instructions aligned each: two forms of the
// conditional expression, an if which overwrites the rate, an if with else.
static f32 getPitchRate(bool isFlat, f32 rate, f32 slopeRate) { return isFlat ? rate : slopeRate; }

void PlayerCamera::update(const fw::UpdateInfo &info) {
  if (GfGameManager::isPlayerCameraPause()) {
    return;
  }
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  if (target == nullptr) {
    return;
  }

  if (unknown124) {
    unknownf0 -= info.unknown04;
    if (unknownf0 <= 0.0f) {
      unknown124 = false;
      if (isResetClimb()) {
        resetClimb();
      }
    }
  }

  const unknown002 *param = m_paramAdapter.get<unknown002>();
  const fw::Transform &transform = target->m_transform;
  const bool state = target->unknown45;
  if (unknown52c8 != state) {
    if (state) {
      if (m_manual) {
        SCOM_SET_CAMTYPE::create(0);
      } else {
        SCOM_SET_CAMTYPE::create(1);
      }
      if (param->flags & 0x80) {
        unknown127 = true;
        unknownf4 = 1.0f;
      }
    } else {
      SCOM_SET_CAMTYPE::create(0);
    }
    unknown52c8 = state;
  }

  bool isPause = false;
  if (unknown127) {
    unknownf4 -= info.unknown04;
    if (unknownf4 <= 0.0f) {
      unknown127 = false;
    }
    isPause = true;
  }

  unknown110 = transform.unknown00;
  unknown100 = unknown110;
  updateTracking(target->unknown40, target->unknown41);
  updatePadControl(info, transform);
  updateSlope(transform.unknown00);
  updateTarget(transform, isPause);

  f32 difference = m_saveYaw - unknownb8;
  if (fabsf(difference) > 3.1415927f) {
    if (difference < 0.0f) {
      unknownb8 += -6.2831855f;
    } else {
      unknownb8 += 6.2831855f;
    }
  }
  if (unknown121 && fabsf(difference) < 0.1f) {
    unknown121 = false;
  }

  f32 rate = getRotateRevise();
  f32 pitchRate = getPitchRate(!unknown123, rate, param->rotate_revise_at_slope);
  unknownb8 += (m_saveYaw - unknownb8) * rate;
  unknownc0 += (m_savePitch - unknownc0) * pitchRate;
  unknownd0 += (m_saveDistance - unknownd0) * param->distance_revise;
  unknownd8 += (m_saveHeight - unknownd8) * param->distance_revise;
  unknowne0 += (unknowne4 - unknowne0) * param->distance_revise;

  const unknown002 *base = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param);
  f32 height = ((unknownd0 - base->distance_minimum) / (base->distance_maximum - base->distance_minimum)) * base->height_max;
  f32 offset = unknownd8;
  if (target->unknown46) {
    if (unknown51a0.y < target->unknown4c) {
      f32 eye = offset + (unknown51a0.y + (height + param->look_height));
      f32 limit = target->unknown4c + 0.2f;
      if (eye < limit) {
        offset += limit - eye;
      }
    }
  }
  f32 lift = offset + (height + param->look_height);

  f32 pitch = unknownc0;
  mm::Quat pitchRotation = unknown169(-unknownc8 - pitch, unknownb8, 0.0f);
  mm::Vec3 position = pitchRotation.rotate(mm::Vec3::unitZ * unknownd0);
  position += unknown51a0;
  mm::Vec3 lookTarget = unknown51a0;
  position.y += lift;
  lookTarget.y += lift;
  if (fabsf(unknowne0) >= 0.01f) {
    updateCollisionSide(position, lookTarget);
  }
  if (lift >= 1.0f) {
    mm::Vec3 start(lookTarget.x, unknown51a0.y + 1.0f, lookTarget.z);
    f32 limit = transform.unknown00.y + 1.0f;
    if (start.y < limit) {
      start.y = limit;
    }
    updateCollisionUp(start, position, lookTarget);
  }
  updateCollision2(position, lookTarget);

  mm::Quat rotation = unknown169(0.0f, unknownb8, 0.0f);
  unknown5180 = rotation.rotate(mm::Vec3::unitZ * m_saveDistance);
  unknown5180 += transform.unknown00;
  unknownd0 = m_saveDistance;
  unknownd8 = m_saveHeight;
  m_fov = param->fov;
  setLookAt(position, lookTarget, unknowncc);

  btl::BattleGlobal *battle = btl::BattleGlobal::get();
  if (battle != nullptr) {
    battle->ApplyBattleCameraAdjustment(position, lookTarget);
  }

  unknown60.unknown030(position, lookTarget, unknowncc);
}

// The camera position of resetClimb(), reset() and resetLoad() is the product of unitZ * unknownd0 rotated by the yaw quaternion, stored in unknown5180 and then added to unknown100
// (1.0.0: 0x71001dc364 is the first of the three final fadd of resetClimb(), with the sum in the game's operand order). Measured on resetClimb(): the sum in one expression
// (`unknown5180 = rotation.rotate(...) + unknown100`) gives 17 differing lines, the sum through the member as written here matches. A helper for the three statements keeps the 153
// instructions but swaps the operands of the three final fadd (3 differing lines; with the sum in one expression 17), because a helper is simplified before it is inlined. Ruling 8: the
// block stays written out in resetClimb(), reset() and resetLoad(), the call form being the measured one above.
void PlayerCamera::resetClimb() {
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  if (target != nullptr) {
    unknownb8 = m_saveYaw = getYaw(target->unknown60, mm::Vec3::unitZ);
    mm::Vec3 pitchPosition = unknown003(this);
    mm::Vec3 forward = mm::Vec3::unitZ;
    unknownc8 = getPitch(pitchPosition, forward);
    unknownd0 = m_saveDistance;
    unknownc0 = 0.0f;
    m_savePitch = 0.0f;
    unknownd8 = m_saveHeight;
    unknown004(this, target);
    unknown121 = false;
    unknown122 = false;
    mm::Quat rotation = unknown169(0.0f, unknownb8, 0.0f);
    unknown5180 = rotation.rotate(mm::Vec3::unitZ * unknownd0);
    unknown5180 += unknown100;
    GfDataUtil::setCameraYaw(m_saveYaw);
    GfDataUtil::setCameraPitch(m_savePitch);
  }
}

void PlayerCamera::setTarget(GF_OBJ_HANDLE *target) {
  if (target != unknown020) {
    GfObjAcc acc(target);
    if (acc.getType() != OBJECT_TYPE_ENEMY) {
      return;
    }
  }
  if (m_GF_OBJ_HANDLE != target) {
    if (m_GF_OBJ_HANDLE == unknown020) {
      if (PlayerCameraTarget::get() == nullptr) {
        return;
      }
    } else {
      unknown5190 = true;
    }
    m_GF_OBJ_HANDLE = target;
  }
}

f32 PlayerCamera::getFov() { return static_cast<const unknown002 *>(fw::ParamManager::get()->unknown408[19]->unknown10->param)->fov; }

void PlayerCamera::setOnceOff() { unknown007 = false; }

const mm::mtl::RTTI *PlayerCamera::getRTTI() const { return &m_rtti; }

const char *PlayerCamera::getName() const { return "PlayerCamera"; }

f32 PlayerCamera::getNearClip() { return 0.4f; }

f32 PlayerCamera::getFarClip() { return 80000.0f; }

bool PlayerCamera::isManual() { return m_manual; }

f32 PlayerCamera::getSaveYaw() const { return m_saveYaw; }

f32 PlayerCamera::getSavePitch() const { return m_savePitch; }

f32 PlayerCamera::getSaveDistance() const { return m_saveDistance; }

f32 PlayerCamera::getSaveHeight() const { return m_saveHeight; }

u32 PlayerCamera::getSaveSide() const { return m_saveSide; }

bool PlayerCamera::isSaveFreeMode() const { return m_manual; }

// Forms of reset() (1.0.0: 0x71001dd84c, 206 instructions), each measured against the game:
// - `targetRotation`: the game copies the unit axis (0x71001dd884) before it loads the rotation of the target (0x71001dd8a0); with `target->m_transform.unknown10.unknown006(direction, direction)`
//   the nine products and sums that use the quaternion come out with their operands swapped (9 differing lines, same size). A copy of the quaternion in a local places its loads there.
// - the block holds `direction` and `reference`: their slots are the ones that `forward` (sp+0) and `pitchPosition` (sp+0x10) use afterwards (0x71001dd954 `mov x2, sp`, 0x71001dd950
//   `add x1, sp, #0x10`), and the game's frame is 0x60 bytes. Without the block the frame is 0x80 (19 differing lines, same instruction count), ruling 3.
// The rest is as resetClimb(), see there.
void PlayerCamera::reset() {
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  if (target != nullptr) {
    {
      mm::Vec3 direction;
      mm::Vec3 reference = mm::Vec3::unitZ;
      direction = mm::Vec3(-reference.x, -reference.y, -reference.z);
      const mm::Quat targetRotation = target->m_transform.unknown10;
      targetRotation.unknown006(direction, direction);
      unknownb8 = m_saveYaw = getYaw(direction, reference);
    }
    mm::Vec3 pitchPosition = unknown003(this);
    mm::Vec3 forward = mm::Vec3::unitZ;
    unknownc8 = getPitch(pitchPosition, forward);
    unknownd0 = m_saveDistance;
    unknownc0 = 0.0f;
    m_savePitch = 0.0f;
    unknownd8 = m_saveHeight;
    unknown004(this, target);
    m_manual = false;
    unknown121 = false;
    unknown122 = false;
    mm::Quat rotation = unknown169(0.0f, unknownb8, 0.0f);
    unknown5180 = rotation.rotate(mm::Vec3::unitZ * unknownd0);
    unknown5180 += unknown100;
    GfDataUtil::setCameraYaw(m_saveYaw);
    GfDataUtil::setCameraPitch(m_savePitch);
  }
}

void PlayerCamera::resetClimb(ResetCameraWallTiming timing) {
  unknown124 = true;
  unknown52c4 = timing;
  unknownf0 = timing == RESET_CAMERA_WALL_TIMING_UNKNOWN_0 ? 0.6666667f : 0.23333335f;
}

// Forms of resetLoad() (1.0.0: 0x71001ddbb0, 161 instructions): the game reads the parameter record (0x71001ddbe0-0x71001ddbec, kept in x22) before the call of getCameraYaw
// (0x71001ddbf4), which is what the single-use `side` local places (ruling 2). With `m_paramAdapter.get<unknown002>()->side_distance[m_saveSide]` in the use the function has 158
// instructions and a frame of 0x60 bytes against 0x70 (38 differing lines). The rest is as resetClimb().
void PlayerCamera::resetLoad() {
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  if (target != nullptr) {
    const unknown002 *side = m_paramAdapter.get<unknown002>();
    unknownb8 = m_saveYaw = GfDataUtil::getCameraYaw();
    mm::Vec3 pitchPosition = unknown003(this);
    mm::Vec3 forward = mm::Vec3::unitZ;
    unknownc8 = getPitch(pitchPosition, forward);
    unknownc0 = m_savePitch = GfDataUtil::getCameraPitch();
    unknownd0 = m_saveDistance = GfDataUtil::getPlayerCameraDistance();
    unknownd8 = m_saveHeight = GfDataUtil::getCameraHeight();
    m_saveSide = GfDataUtil::getCameraSide();
    unknowne0 = unknowne4 = side->side_distance[m_saveSide];
    unknown004(this, target);
    m_manual = GfDataUtil::isCameraFreeMode();
    unknown121 = false;
    unknown122 = false;
    mm::Quat rotation = unknown169(0.0f, unknownb8, 0.0f);
    unknown5180 = rotation.rotate(mm::Vec3::unitZ * unknownd0);
    unknown5180 += unknown100;
  }
}

f32 PlayerCamera::getYaw(const mm::Vec3 &position, const mm::Vec3 &target) {
  mm::Vec3 from(position.x, 0.0f, position.z);
  mm::Vec3 to(target.x, 0.0f, target.z);
  if ((fabsf(from.x) <= 0.000001f && fabsf(from.z) <= 0.000001f) || (fabsf(to.x) <= 0.000001f && fabsf(to.z) <= 0.000001f)) {
    return m_saveYaw;
  }
  from.unknown001();
  to.unknown001();
  f32 angle = mm::unknown034(to, from);
  mm::Vec3 axis;
  CameraUtilities::getRotateAxis(from, to, axis);
  return axis.y < 0.0f ? 6.2831855f - angle : angle;
}

f32 PlayerCamera::getPitch(const mm::Vec3 &position, const mm::Vec3 &target) {
  f32 yaw = getYaw(position, target);
  mm::Vec3 from = position;
  mm::Vec3 to = target;
  if ((fabsf(from.x) <= 0.000001f && fabsf(from.y) <= 0.000001f && fabsf(from.z) <= 0.000001f) || (fabsf(to.x) <= 0.000001f && fabsf(to.y) <= 0.000001f && fabsf(to.z) <= 0.000001f)) {
    return m_savePitch;
  }
  mm::Quat rotation;
  rotation.x = 0.0f;
  rotation.y = sinf(yaw * -0.5f);
  rotation.z = 0.0f;
  rotation.w = cosf(yaw * -0.5f);
  from = rotation.rotate(from);
  from.unknown001();
  to.unknown001();
  f32 angle = mm::unknown034(to, from);
  mm::Vec3 axis;
  CameraUtilities::getRotateAxis(from, to, axis);
  return axis.x < 0.0f ? -angle : angle;
}

bool PlayerCamera::getHitPosition(const fw::ColiCheckConfig &config, const mm::Vec3 &start, const mm::Vec3 &end, mm::Vec3 &hitPosition) {
  hitPosition = mm::Vec3::zero;
  unknown160.clear();
  if (!fw::ColiCheck::testLineChara(unknown160, start, end, config)) {
    return false;
  }
  mm::Vec3 position = unknown160.getPosition(0);
  mm::Vec3 normal = unknown160.getNormal(0);
  mm::Vec3 direction = end - start;
  direction.unknown001();
  if (normal.unknown005(direction) < 0.0f) {
    hitPosition = position;
    return true;
  }
  return false;
}

void PlayerCamera::resetBattleWarp() {
  PlayerCameraTarget *target = PlayerCameraTarget::get();
  if (target != nullptr) {
    unknown110 = target->m_transform.unknown00;
    unknown100 = unknown110;
    unknown51a0 = unknown100;
  }
}

void PlayerCamera::updateTarget(const fw::Transform &transform, bool param2) {
  unknown122 = false;
  if (!param2 && m_manual) {
    return;
  }
  if (m_GF_OBJ_HANDLE == unknown020) {
    return;
  }
  if (!PlayerCameraTarget::get()->unknown45) {
    return;
  }
  GfObj *obj = GfObjUtil::getObj(m_GF_OBJ_HANDLE);
  if (obj == nullptr) {
    return;
  }
  GfObjAcc acc(obj);
  if (acc.getType() != OBJECT_TYPE_ENEMY) {
    return;
  }
  const unknown002 *param = m_paramAdapter.get<unknown002>();
  const unknown002 *base = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param);
  f32 height = ((unknownd0 - base->distance_minimum) / (base->distance_maximum - base->distance_minimum)) * base->height_max;
  mm::Vec3 look = acc.getWorldTransform().unknown00;
  if (param->look_bone == 0) {
    look.y = look.y + fminf(height + param->look_height + unknownd8, 2.0f);
  } else {
    CameraUtilities::getCameraLookBonePosition(m_GF_OBJ_HANDLE, look);
  }
  // The game adds look_height and unknownd8 to the height before it loads the position of the target (the two fadd at 0x71001dafa8, before the loads at 0x71001dafb4): the local
  // places that sum first; written inline in the y component (as one sum or as a chain of subtractions) the order of the fadd and the loads differs (measured).
  f32 offset = height + param->look_height + unknownd8;
  mm::Vec3 position(look.x - transform.unknown00.x, look.y - transform.unknown00.y - offset, look.z - transform.unknown00.z);
  mm::Vec3 forward = mm::Vec3::unitZ;
  m_saveYaw = getYaw(mm::Vec3(-position.x, -position.y, -position.z), forward);
  m_savePitch = getPitch(position, forward);
  // The game reads the pitch limits through m_paramAdapter again here (the calls on `this` above force the reload) and computes both products before it loads unknownc8: with the
  // subtraction in the initialisers the load comes between the two products (measured, same size, different order).
  f32 lower = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param)->pitch_limit_lower * -mm::DEG_TO_RAD;
  f32 upper = static_cast<const unknown002 *>(m_paramAdapter.unknown00->param)->pitch_limit_upper * mm::DEG_TO_RAD;
  lower -= unknownc8;
  upper -= unknownc8;
  mm::clampRef(m_savePitch, lower, upper);
  mm::Vec3 screen;
  if (!ml::ScnCamUtil::getScreenPos(screen, unknown20, look)) {
    unknownec = param->rotate_revise_at_reset;
  } else {
    f32 centerX = ml::DevGraph::getRootWidth() * 0.5f;
    s32 rootHeight = ml::DevGraph::getRootHeight();
    // Locals placing member loads and calls (rulings of 2026-11-13): the game calls getRootHeight right after getRootWidth, loads the three target range members before the
    // first sqrt (0x71001db0e0) and computes both distances before it tests them; each of these written at its use gives another order (measured).
    f32 rangeOffsetY = param->target_range_offset_y;
    f32 rangeHeight = param->target_range_height;
    f32 rangeWidth = param->target_range_width * 0.5f;
    f32 lookDistance = sqrtf((look.x - unknown40.x) * (look.x - unknown40.x) + (look.z - unknown40.z) * (look.z - unknown40.z));
    f32 transformDistance = sqrtf((transform.unknown00.x - unknown40.x) * (transform.unknown00.x - unknown40.x) + (transform.unknown00.z - unknown40.z) * (transform.unknown00.z - unknown40.z));
    f32 left = centerX - rangeWidth;
    if (lookDistance - 1.0f <= transformDistance) {
      screen.x = 0.0f;
    }
    unknownec = 0.0f;
    f32 rate = 0.0f;
    if (left > screen.x) {
      f32 diff = left - screen.x;
      if (diff != 0.0f) {
        rate = diff / rangeWidth;
      }
    } else {
      f32 right = centerX + rangeWidth;
      if (right < screen.x) {
        f32 diff = screen.x - right;
        if (diff != 0.0f) {
          rate = diff / rangeWidth;
        }
      } else {
        f32 center = rangeOffsetY + rootHeight * 0.5f;
        f32 half = rangeHeight * 0.5f;
        f32 top = center - half;
        if (top > screen.y) {
          f32 diff = top - screen.y;
          if (diff != 0.0f) {
            rate = diff / half;
          }
        } else {
          f32 bottom = center + half;
          if (bottom < screen.y) {
            f32 diff = screen.y - bottom;
            if (diff != 0.0f) {
              rate = diff / half;
            }
          }
        }
      }
    }
    u32 index = GfDataManager::getDataOption()->unknown04[4];
    if (unknown52d7 <= index) {
      index = 0;
    }
    unknownec = rate * unknown52d8[index].unknown10;
  }
  unknown122 = true;
}

// 1.0.0: 0x71001db280, 314 instructions. The two side rays are walked with a pointer: the second pass is `ray + 1`, a GEP that GVN does not unify with the GEPs of the stores before
// the call, so the loads after the call address `this` again (an index loop or the members written out give 318 to 321 instructions and a frame of 0xb0). `f32 reach` before the first
// store was found by measurement; the `if`/`else` for the distance keeps the game's branches (`||` gives fccmp/fcsel).
void PlayerCamera::updateCollisionSide(mm::Vec3 &position, mm::Vec3 &target) {
  mm::Vec3 forward = position - target;
  forward.unknown001();
  mm::Vec3 side;
  CameraUtilities::getRotateAxis(mm::Vec3::unitY, forward, side);
  mm::Vec3 up;
  CameraUtilities::getRotateAxis(forward, side, up);
  mm::Vec3 offset = up * unknown52d0;
  if (unknowne0 > 0.0f) {
    side = mm::Vec3(-side.x, -side.y, -side.z);
  }
  f32 sideDistance = fabsf(unknowne0);
  f32 reach = sideDistance + unknown52cc + 0.05f;
  unknown5200[4].start = offset + target;
  unknown5200[5].start = target - offset;
  unknown5200[4].end = side * reach + unknown5200[4].start;
  unknown5200[5].end = side * reach + unknown5200[5].start;
  mm::Vec3 hit;
  f32 distance = 0.0f;
  for (unknown006 *ray = &unknown5200[4]; ray != &unknown5200[6]; ray++) {
    if (getHitPosition(unknown12c, ray->start, ray->end, hit)) {
      mm::Vec3 difference = ray->end - hit;
      f32 length = difference.unknown007();
      if (distance <= 0.0f) {
        distance = length;
      } else if (distance < length) {
        distance = length;
      }
    }
  }
  f32 shift = sideDistance - distance;
  if (shift <= 0.0f) {
    return;
  }
  position += side * shift;
  target += side * shift;
}

void PlayerCamera::updateCollision(mm::Vec3 &position, mm::Vec3 &target) {
  const unknown002 *param = m_paramAdapter.get<unknown002>();
  mm::Vec3 direction = position - target;
  f32 distance = direction.unknown007();
  direction.unknown001();
  mm::Vec3 right;
  right.unknown004(direction, mm::Vec3::unitY);
  if (!right.unknown003()) {
    right.unknown001();
  }
  mm::Vec3 up;
  up.unknown004(right, direction);
  if (!up.unknown003()) {
    up.unknown001();
  }
  right *= unknown52cc;
  up *= unknown52d0;
  f32 length = distance + param->collision_size;
  mm::Vec3 forward = direction * length;
  unknown5200[0].start = (up + target) - right;
  unknown5200[1].start = right + (up + target);
  unknown5200[2].start = (target - up) - right;
  unknown5200[3].start = right + (target - up);
  unknown5200[0].end = forward + unknown5200[0].start;
  unknown5200[1].end = forward + unknown5200[1].start;
  unknown5200[2].end = forward + unknown5200[2].start;
  unknown5200[3].end = forward + unknown5200[3].start;
  bool isHit = false;
  f32 nearest = 0.0f;
  for (unknown006 *ray = unknown5200; ray != &unknown5200[4]; ray++) {
    unknown160.clear();
    if (fw::ColiCheck::testLineChara(unknown160, ray->start, ray->end, unknown12c)) {
      mm::Vec3 hit = unknown160.getPosition(0);
      mm::Vec3 normal = unknown160.getNormal(0);
      if (direction.unknown005(normal) < 0.0f) {
        mm::Vec3 delta = hit - ray->start;
        f32 rayDistance = delta.unknown007();
        if (!isHit) {
          nearest = rayDistance;
        } else if (rayDistance < nearest) {
          nearest = rayDistance;
        }
        isHit = true;
      }
    }
  }
  if (!isHit) {
    return;
  }
  const mm::Vec3 origin = target;
  mm::Vec3 back = position - origin;
  back.unknown001();
  mm::Vec3 offset = position + back * param->collision_size - origin;
  f32 ratio = nearest / offset.unknown007();
  mm::Vec3 delta = direction;
  delta *= distance;
  delta *= ratio;
  position = target + delta;
  unknownd0 = distance * ratio;
}

// 1.0.0: 0x71001dd66c, 120 instructions. The product of the direction and the length is a named vector added to the copy of `start`: with `delta * length + from` in one expression (also with `length`
// as a local) the 0.1f literal is loaded (`adrp x12; ldr s3`) before the `fmov s0, w9` of the direction, the game loads it after.
void PlayerCamera::updateCollisionUp(const mm::Vec3 &start, mm::Vec3 &position, mm::Vec3 &target) {
  if (target.y <= start.y) {
    return;
  }
  mm::Vec3 delta = target - start;
  f32 distance = delta.unknown007();
  delta.unknown001();
  mm::Vec3 offset = delta * (distance + unknown52d0 + 0.1f);
  mm::Vec3 from = start;
  mm::Vec3 end = offset + from;
  mm::Vec3 hit;
  if (getHitPosition(unknown144, from, end, hit)) {
    mm::Vec3 difference = end - hit;
    f32 hitLength = difference.unknown007();
    target.y -= hitLength;
    position.y -= hitLength;
  }
}

} // namespace gf

// The game builds the target and the sub view cameras between the player camera and the camera utilities, in one contiguous range with no other unit
// between (PlayerCamera 0x71001d7360 to 0x71001def8c, PlayerCameraTarget 0x71001dfd14 to 0x71001e0344, SubViewCamera 0x71001e03c8 to 0x71001e0518,
// CameraUtilities 0x71001e0574 to 0x71001e0d24). CameraPadData (0x71001defd0 to 0x71001df48c) sits in the same range but cannot join: with it ~PlayerCamera
// inlines a destructor the game calls (21 instructions against 18).
#include "gf/camera/gf_camera_player_target.cpp"
#include "gf/camera/gf_camera_subview.cpp"
#include "gf/camera/gf_camera_utilities.cpp"
