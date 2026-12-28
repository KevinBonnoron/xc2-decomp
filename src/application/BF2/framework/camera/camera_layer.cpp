#include <algorithm>
#include <math.h>

#include "fw/fw_camera.h"
#include "fw/fw_update_info.h"
#include "ml/scn.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace fw {
enum CAMERA_PRIO : int;

CameraLayer::CameraLayer() : unknown38(nullptr), unknownc0(0.0f), unknownc4(1.0f), unknownc8(false) {
  unknown80 = mm::Mat44::identity;
  unknown40 = mm::Mat44::identity;
}

CameraLayer::~CameraLayer() {}

void CameraLayer::setup(ml::Scn *scn, u32 index) { unknown38 = scn->getCam(index); }

void CameraLayer::cleanup() {
  while (!unknown08.empty()) {
    Camera *camera = unknown08.begin().get();
    onPopCamera(*camera);
    unknown08.pop_front();
    camera->release();
  }
  while (!unknown20.empty()) {
    CameraPlugin *plugin = unknown20.begin().get();
    unknown20.pop_front();
    plugin->release();
  }
}

void CameraLayer::onPopCamera(Camera &camera) {
  camera.onPop();
  camera.unknowna0 = false;
}

void CameraLayer::onPushCamera(Camera &camera) {
  camera.onPush();
  camera.unknowna0 = true;
}

// Inferred role: scales the three components of an axis of a matrix to unit length; original name unknown.
static inline void unknown001(f32 (&axis)[4]) {
  f32 length = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
  axis[0] /= length;
  axis[1] /= length;
  axis[2] /= length;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the rotation and the position between the inverses of two view matrices. User: fw::CameraLayer::update (0x7100155d5c, 1245 instructions); written there it has 1247.
static inline void interpolate(mm::Quat &rotation, mm::Vec3 &position, const mm::Mat44 &to, const mm::Mat44 &from, f32 rate) {
  mm::Mat44 start = from;
  mm::Mat44 end = to;
  start.unknown012();
  end.unknown012();
  mm::Quat startRotation = mm::unknown004(start);
  mm::Quat endRotation = mm::unknown004(end);
  rotation = mm::slerp(startRotation, endRotation, rate);
  mm::Vec3 startPosition = start.unknown004();
  position = startPosition + (end.unknown004() - startPosition) * rate;
}

void CameraLayer::update(const UpdateInfo &info) {
  if (unknown08.empty()) {
    return;
  }
  Camera *camera = unknown08.begin().get();
  if (unknownc8) {
    unknownc0 += info.unknown04;
    f32 rate = unknownc0 / unknownc4;
    if (rate >= 1.0f) {
      rate = 1.0f;
      unknownc8 = false;
    }
    mm::Quat rotation;
    mm::Vec3 position;
    interpolate(rotation, position, camera->unknown60, unknown80, rate);
    mm::unknown001(unknown40, rotation);
    unknown40.unknown025(position);
    unknown40.unknown012();
    unknown001(unknown40.rows[0]);
    unknown001(unknown40.rows[1]);
    unknown001(unknown40.rows[2]);
    unknown38->setViewMatrix(unknown40);
  } else {
    camera->update(info);
    if (!unknown20.empty()) {
      unknown20.begin().get()->update(camera);
    }
    f32 fov = camera->m_fov;
    f32 nearClip = camera->m_nearClip;
    f32 farClip = camera->m_farClip;
    unknown40 = camera->unknown60;
    unknown38->setDist((camera->unknown40 - camera->unknown50).unknown007());
    unknown38->unknown004(fov);
    unknown38->unknown005(nearClip, farClip);
    unknown38->setViewMatrix(unknown40);
  }
}

void CameraLayer::push(mm::mtl::IntrusivePtr<Camera> &camera, f32 time) {
  camera->addRef();
  if (unknown08.empty()) {
    unknown08.push_back(camera.get());
    camera->setScnCamera(unknown38);
  } else {
    mm::mtl::IntrusiveList<Camera>::iterator it = std::lower_bound(unknown08.begin(), unknown08.end(), camera->getPrio(), [](const Camera &other, CAMERA_PRIO prio) { return other.unknown28 < prio; });
    bool isFront = unknown08.begin() == it;
    if (time > 0.0f && isFront) {
      unknown80 = it.get()->unknown60;
      unknownc0 = 0.0f;
      unknownc4 = time;
      unknownc8 = true;
    }
    unknown08.insert(it, camera.get());
    camera->setScnCamera(unknown38);
  }
  onPushCamera(*camera);
  Camera *front = unknown08.begin().get();
  if (camera.get() == front) {
    camera->onActivate();
  }
}

void CameraLayer::pop(mm::mtl::IntrusivePtr<Camera> &camera, f32 time) {
  Camera *front = unknown08.begin().get();
  if (camera.get() == front && time > 0.0f) {
    unknown80 = camera->unknown60;
    unknownc0 = 0.0f;
    unknownc4 = time;
    unknownc8 = true;
  }
  camera->onDeactivate();
  onPopCamera(*camera);
  unknown08.erase(camera.get());
  camera->release();
  if (!unknown08.empty()) {
    unknown08.begin().get()->onActivate();
  }
}

void CameraLayer::pushPlugin(mm::mtl::IntrusivePtr<CameraPlugin> &plugin) {
  plugin->addRef();
  unknown20.push_front(plugin.get());
}

void CameraLayer::popPlugin(mm::mtl::IntrusivePtr<CameraPlugin> &plugin) {
  unknown20.erase(plugin.get());
  plugin->release();
}

void CameraLayer::getMtx(mm::Mat44 &matrix) const {
  matrix = unknown40;
  matrix.unknown012();
}

mm::Vec3 CameraLayer::getCameraPosition() const {
  mm::Mat44 matrix = unknown40;
  return matrix.unknown003().unknown004();
}

} // namespace fw

template mm::mtl::IntrusivePtr<fw::CameraPlugin>::~IntrusivePtr();
