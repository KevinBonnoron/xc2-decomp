#pragma once
#include <stddef.h>

#include "fw/fw_camera.h"
#include "fw/fw_coli_check.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace fw {
struct Transform;
enum CAMERA_PRIO : int;
} // namespace fw
namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace gf {
struct GF_OBJ_HANDLE;

class ChainAttackCameraEntity : public fw::Camera {
public:
  static mm::mtl::RTTI m_rtti;

  static mm::mtl::IntrusivePtr<fw::Camera> create();

  // Inferred role: camera prio chain attack; original name unknown.
  static constexpr fw::CAMERA_PRIO CAMERA_PRIO_UNKNOWN_55 = static_cast<fw::CAMERA_PRIO>(55);

  // The game has the constructor out of line (1.0.0: 0x71001d1fd0, 49 instructions) and inlined in create() (0x71001d209c). As an out-of-line definition it matches neither
  // (the game merges the 45.0f and 0.4f stores of fov and near into one 64-bit constant store: every member initialiser and body split tried gives another store order), while
  // the copy inlined in create() matches with these stores: position and target pairs, the play time, the move type, then fov, near clip, far clip and the collision config in the order
  // 00, 10, 08, 0c, 14, 15, 04. Defined inline here, as GfBladeCreateInfo (0619f7e8b), so that no out-of-line copy is emitted.
  ChainAttackCameraEntity()
      : fw::Camera(CAMERA_PRIO_UNKNOWN_55), unknownb0(mm::Vec3::zero), unknownc0(mm::Vec3::zero), unknownd0(mm::Vec3::zero), unknowne0(mm::Vec3::zero), unknownf0(mm::Vec3::zero),
        unknown100(mm::Vec3::zero), unknown110(0.0f), unknown114(0.0f), m_moveType(-1), unknown11c(0.0f) {
    m_fov = 45.0f;
    m_nearClip = 0.4f;
    m_farClip = 80000.0f;
    m_coliCheckConfig.unknown00 = 9;
    m_coliCheckConfig.unknown10 = 1;
    m_coliCheckConfig.unknown08 = 0.0f;
    m_coliCheckConfig.unknown0c = 0.0f;
    m_coliCheckConfig.unknown14 = false;
    m_coliCheckConfig.unknown15 = false;
    m_coliCheckConfig.unknown04 = -9;
  }
  ~ChainAttackCameraEntity() override;
  void onActivate() override;
  void update(const fw::UpdateInfo &info) override;
  void setPoint(const mm::Vec3 &startPosition, const mm::Vec3 &startTarget, const mm::Vec3 &endPosition, const mm::Vec3 &endTarget);
  void calcSpeedTypeLinearSpacing();
  void calcSpeedTypeFastOut();
  void calcSpeedTypeSlowOut();
  void calcSpeedTypeSlowInSlowOut();
  void setPlayTimeRate(f32 rate);
  void setPlayTimeDuration(f32 duration);
  void setMoveType(int moveType);
  static f32 curve(f32 a, f32 b, f32 t);
  static f32 slowOut(f32 t);
  static f32 fastOut(f32 t);
  static f32 fastInFastOut(f32 t);
  static f32 slowInSlowOut(f32 t);
  void calcSpeedTypeFastInFastOut();
  const mm::mtl::RTTI *getRTTI() const override;
  const char *getName() const override;

  mm::Vec3 unknownb0;                    // Inferred role: start position; original member name unknown.
  mm::Vec3 unknownc0;                    // Inferred role: start target; original member name unknown.
  mm::Vec3 unknownd0;                    // Inferred role: end position; original member name unknown.
  mm::Vec3 unknowne0;                    // Inferred role: end target; original member name unknown.
  mm::Vec3 unknownf0;                    // Inferred role: current position; original member name unknown.
  mm::Vec3 unknown100;                   // Inferred role: current target; original member name unknown.
  f32 unknown110;                        // Inferred role: play time rate; original member name unknown.
  f32 unknown114;                        // Inferred role: play time duration; original member name unknown.
  s32 m_moveType;                        // Inferred role: move type; named after the game accessor gf::ChainAttackCameraEntity::setMoveType.
  f32 unknown11c;                        // Inferred role: elapsed play time; original member name unknown.
  fw::ColiCheckConfig m_coliCheckConfig; // Inferred role: collision check; original member name unknown.
  u8 _138[0x140 - 0x138];
};

static_assert(offsetof(ChainAttackCameraEntity, unknownb0) == 0xb0, "");
static_assert(offsetof(ChainAttackCameraEntity, unknownc0) == 0xc0, "");
static_assert(offsetof(ChainAttackCameraEntity, unknownd0) == 0xd0, "");
static_assert(offsetof(ChainAttackCameraEntity, unknowne0) == 0xe0, "");
static_assert(offsetof(ChainAttackCameraEntity, unknownf0) == 0xf0, "");
static_assert(offsetof(ChainAttackCameraEntity, unknown100) == 0x100, "");
static_assert(offsetof(ChainAttackCameraEntity, unknown110) == 0x110, "");
static_assert(offsetof(ChainAttackCameraEntity, unknown114) == 0x114, "");
static_assert(offsetof(ChainAttackCameraEntity, m_moveType) == 0x118, "");
static_assert(offsetof(ChainAttackCameraEntity, unknown11c) == 0x11c, "");
static_assert(offsetof(ChainAttackCameraEntity, m_coliCheckConfig) == 0x120, "");
static_assert(sizeof(ChainAttackCameraEntity) == 0x140, "");

class ChainAttackCamera {
public:
  // Layout evidence: getParam (0x71001d3a24) fills it from the bdat columns named in the member comments.
  struct Param {
    u8 unknown00;       // Inferred role: speed type ("SpeedType"); original member name unknown.
    f32 unknown04;      // Inferred role: speed ("SpeedNum"); original member name unknown.
    u8 unknown08;       // Inferred role: move type ("MoveType"); original member name unknown.
    u8 unknown09;       // Inferred role: start look position type ("S_LookPosType"); original member name unknown.
    mm::Vec3 unknown10; // Inferred role: start position ("S_PosX" to "S_PosZ"); original member name unknown.
    mm::Vec3 unknown20; // Inferred role: start target ("S_LookX" to "S_LookZ"); original member name unknown.
    u8 unknown30;       // Inferred role: end look position type ("E_LookPosType"); original member name unknown.
    mm::Vec3 unknown40; // Inferred role: end position ("E_PosX" to "E_PosZ"); original member name unknown.
    mm::Vec3 unknown50; // Inferred role: end target ("E_LookX" to "E_LookZ"); original member name unknown.
  };

  ChainAttackCamera();
  virtual ~ChainAttackCamera();
  void start();
  void end();
  void setup(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target);
  void change(GF_OBJ_HANDLE *handle);
  void getParam(int id, Param &param);
  void updateParam(Param &param, const fw::Transform &transform, const mm::Vec3 &position, const mm::Vec3 &target);
  void setCameraParam(const Param &param);
  void destroyCamera(mm::mtl::IntrusivePtr<fw::Camera> *camera, f32 time);
  u32 lottery(u8 camType);

  mm::mtl::IntrusivePtr<fw::Camera> unknown08; // Inferred role: camera; original member name unknown.
  Param m_param;                               // Inferred role: current parameters; original member name unknown.
  s8 unknown70;                                // Inferred role: enemy size mask; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE;              // Inferred role: target object; original member name unknown.
  fw::ColiCheckConfig m_coliCheckConfig;       // Inferred role: collision check; original member name unknown.
};

static_assert(offsetof(ChainAttackCamera::Param, unknown04) == 0x04, "");
static_assert(offsetof(ChainAttackCamera::Param, unknown10) == 0x10, "");
static_assert(offsetof(ChainAttackCamera::Param, unknown30) == 0x30, "");
static_assert(offsetof(ChainAttackCamera::Param, unknown50) == 0x50, "");
static_assert(sizeof(ChainAttackCamera::Param) == 0x60, "");
static_assert(offsetof(ChainAttackCamera, unknown08) == 0x08, "");
static_assert(offsetof(ChainAttackCamera, m_param) == 0x10, "");
static_assert(offsetof(ChainAttackCamera, unknown70) == 0x70, "");
static_assert(offsetof(ChainAttackCamera, m_GF_OBJ_HANDLE) == 0x78, "");
static_assert(offsetof(ChainAttackCamera, m_coliCheckConfig) == 0x80, "");

} // namespace gf
