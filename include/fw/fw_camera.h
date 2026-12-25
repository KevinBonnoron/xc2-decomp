#pragma once
#include <stddef.h>

#include "framework/manager_object.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace ml {
class Scn;
class ScnObjCam;
} // namespace ml

namespace fw {

struct UpdateInfo;

enum CAMERA_PRIO : int;
enum CAMERA_TYPE : unsigned int;

class Camera;

class CameraPlugin : public mm::mtl::ReferenceObject, public mm::mtl::IntrusiveListNode<CameraPlugin> {
public:
  virtual void update(Camera *camera) = 0;
};

class Camera : public mm::mtl::ReferenceObject, public mm::mtl::IntrusiveListNode<Camera> {
public:
  static mm::mtl::RTTI m_rtti;

  Camera(CAMERA_PRIO prio);
  virtual const mm::mtl::RTTI *getRTTI() const;
  virtual const char *getName() const;
  virtual void onPush();
  virtual void onPop();
  virtual void onActivate();
  virtual void onDeactivate();
  virtual void update(const UpdateInfo &info);
  virtual void updateViewMatrix();
  void setLookAt(const mm::Vec3 &position, const mm::Vec3 &target, f32 roll);
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: sets the scn camera. User: CameraLayer::push (0x71001570d0, 226 instructions), which checks the camera pointer before it reads the layer's scn camera; the plain assignment reads the right
  // side first.
  void setScnCamera(ml::ScnObjCam *camera) { unknown20 = camera; }
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: gets the priority. User: CameraLayer::push (0x71001570d0, 226 instructions), which reads it by value between the begin() and end() of the list and std::lower_bound; a local reads it before
  // begin().
  CAMERA_PRIO getPrio() const { return unknown28; }

  ml::ScnObjCam *unknown20; // Inferred role: scn camera, copied from CameraLayer::unknown38 by CameraLayer::push; original member name unknown.
  CAMERA_PRIO unknown28;    // Inferred role: prio; original member name unknown.
  f32 m_fov;
  f32 m_nearClip;      // Inferred role: near clip; named after the game accessor gf::GimmickCamera::setNearClip.
  f32 m_farClip;       // Inferred role: far clip; named after the game accessor gf::GimmickCamera::setFarClip.
  mm::Vec3 unknown40;  // Inferred role: position; original member name unknown.
  mm::Vec3 unknown50;  // Inferred role: target; original member name unknown.
  mm::Mat44 unknown60; // Inferred role: view matrix; original member name unknown.
  bool unknowna0;      // Inferred role: active; original member name unknown.
  f32 unknowna4;       // Inferred role: roll; original member name unknown.
};

static_assert(offsetof(Camera, unknown20) == 0x20, "");
static_assert(offsetof(Camera, unknown40) == 0x40, "");
static_assert(offsetof(Camera, unknown60) == 0x60, "");
static_assert(offsetof(Camera, unknowna0) == 0xa0, "");
static_assert(offsetof(Camera, unknowna4) == 0xa4, "");

class CameraTarget : public mm::mtl::ReferenceObject {
public:
  static mm::mtl::RTTI m_rtti;

  virtual const mm::mtl::RTTI *getRTTI() const;
  virtual void update(const UpdateInfo &info) = 0;
  virtual void requestResetCamera();
};

class CameraLayer {
public:
  CameraLayer();
  ~CameraLayer();
  void setup(ml::Scn *scn, u32 index);
  void cleanup();
  void onPopCamera(Camera &camera);
  virtual void update(const UpdateInfo &info);
  void push(mm::mtl::IntrusivePtr<Camera> &camera, f32 time);
  void onPushCamera(Camera &camera);
  void pop(mm::mtl::IntrusivePtr<Camera> &camera, f32 time);
  void pushPlugin(mm::mtl::IntrusivePtr<CameraPlugin> &plugin);
  void popPlugin(mm::mtl::IntrusivePtr<CameraPlugin> &plugin);
  void getMtx(mm::Mat44 &matrix) const;
  mm::Vec3 getCameraPosition() const;

  mm::mtl::IntrusiveList<Camera> unknown08;       // Inferred role: cameras; original member name unknown.
  mm::mtl::IntrusiveList<CameraPlugin> unknown20; // Inferred role: plugins; original member name unknown.
  ml::ScnObjCam *unknown38;                       // Inferred role: scn camera; original member name unknown.
  mm::Mat44 unknown40;                            // Inferred role: matrix; original member name unknown.
  mm::Mat44 unknown80;                            // Inferred role: previous matrix; original member name unknown.
  f32 unknownc0;                                  // Inferred role: blend time; original member name unknown.
  f32 unknownc4;                                  // Inferred role: blend rate; original member name unknown.
  bool unknownc8;                                 // Inferred role: blending; original member name unknown.
};

static_assert(offsetof(CameraLayer, unknown38) == 0x38, "");
static_assert(offsetof(CameraLayer, unknownc0) == 0xc0, "");
static_assert(sizeof(CameraLayer) == 0xd0, "");

class CameraManager : public ManagerObject, public mm::mtl::PtrSingleton<CameraManager> {
public:
  static constexpr u32 LAYER_UNKNOWN_4 = 4; // Inferred role: number of camera layers; original name unknown.

  class Listener {
  public:
    virtual void onWkStandbyLogout();

    CameraManager *m_cameraManager; // Inferred role: owner; original member name unknown.
  };

  CameraManager(ml::Scn *scn) : unknown368(nullptr) {
    m_listener.m_cameraManager = this;
    for (u32 i = 0; i < LAYER_UNKNOWN_4; i++) {
      unknown20[i].setup(scn, i);
    }
  }

  ~CameraManager() override {
    for (u32 i = 0; i < LAYER_UNKNOWN_4; i++) {
      unknown20[i].cleanup();
    }
  }

  virtual void update(const UpdateInfo &info);

  // Inlined in this game; Xenoblade Chronicles: Definitive Edition has both out of line with the same bodies (umaddl of the type by 0xd0, then the layer's call):
  // _ZN2fw13CameraManager4pushENS_11CAMERA_TYPEERN2mm3mtl12IntrusivePtrINS_6CameraEEEf and
  // _ZN2fw13CameraManager3popENS_11CAMERA_TYPEERN2mm3mtl12IntrusivePtrINS_6CameraEEEf.
  void push(CAMERA_TYPE type, mm::mtl::IntrusivePtr<Camera> &camera, f32 time) { unknown20[type].push(camera, time); }
  void pop(CAMERA_TYPE type, mm::mtl::IntrusivePtr<Camera> &camera, f32 time) { unknown20[type].pop(camera, time); }

  u8 _18[0x20 - 0x18];
  CameraLayer unknown20[LAYER_UNKNOWN_4];         // Inferred role: layers; original member name unknown.
  mm::mtl::IntrusivePtr<CameraTarget> unknown360; // Inferred role: target; original member name unknown.
  void *unknown368;                               // Inferred role: reset target; original member name unknown.
  Listener m_listener;                            // Inferred role: standby listener; original member name unknown.
};

static_assert(offsetof(CameraManager, unknown20) == 0x20, "");
static_assert(offsetof(CameraManager, unknown360) == 0x360, "");
static_assert(offsetof(CameraManager, unknown368) == 0x368, "");
static_assert(offsetof(CameraManager, m_listener) == 0x370, "");
static_assert(sizeof(CameraManager) == 0x380, "");

} // namespace fw
