#include "fw/fw_camera.h"

#include <math.h>

#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h" // IWYU pragma: keep
#include "mm_mtl/vector.h"        // IWYU pragma: keep
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace fw {
enum CAMERA_PRIO : int;
struct UpdateInfo;

const mm::mtl::RTTI *Camera::getRTTI() const { return &m_rtti; }

const char *Camera::getName() const { return "Camera"; }

void Camera::onPush() {}

void Camera::onPop() {}

void Camera::onActivate() {}

void Camera::onDeactivate() {}

void Camera::update(const UpdateInfo &info) {}

Camera::Camera(CAMERA_PRIO prio)
    : unknown20(nullptr), unknown28(prio), m_fov(40.0f), m_nearClip(0.01f), m_farClip(40000.0f), unknown40(mm::Vec3::zero), unknown50(mm::Vec3::unitZ), unknowna0(false), unknowna4(0.0f) {
  unknown60 = mm::Mat44::identity;
}

void Camera::updateViewMatrix() { unknown60.unknown030(unknown40, unknown50, unknowna4); }

// The body of mm::Mat44::unknown030 is written out with another store order in the vertical view case: calling it here gives 206 of 207 instructions, 4 rows differ (ruling 8).
void Camera::setLookAt(const mm::Vec3 &position, const mm::Vec3 &target, f32 roll) {
  unknown40 = position;
  unknown50 = target;
  unknowna4 = roll;
  mm::Mat44 &matrix = unknown60;

  mm::Vec3 direction = position - target;
  if (!(fabsf(direction.x) <= 0.000001f) || !(fabsf(direction.z) <= 0.000001f)) {
    mm::Vec3 front = direction;
    front.unknown001();
    mm::Vec3 right(direction.z, 0.0f, -direction.x);
    right.unknown001();
    mm::Vec3 up;
    up.unknown004(front, right);
    f32 sin = sinf(roll);
    f32 cos = cosf(roll);
    const mm::Vec3 side(up.x * sin + right.x * cos, up.y * sin, up.z * sin + right.z * cos);
    up = mm::Vec3(up.x * cos - right.x * sin, up.y * cos, cos * up.z - sin * right.z);
    matrix.rows[0][0] = side.x;
    matrix.rows[1][0] = side.y;
    matrix.rows[2][0] = side.z;
    matrix.rows[3][0] = -(matrix.rows[0][0] * position.x + matrix.rows[1][0] * position.y + matrix.rows[2][0] * position.z);
    matrix.rows[0][1] = up.x;
    matrix.rows[1][1] = up.y;
    matrix.rows[2][1] = up.z;
    matrix.rows[3][1] = -(matrix.rows[0][1] * position.x + matrix.rows[1][1] * position.y + matrix.rows[2][1] * position.z);
    matrix.rows[0][2] = front.x;
    matrix.rows[1][2] = front.y;
    matrix.rows[2][2] = front.z;
    matrix.rows[3][2] = -(matrix.rows[0][2] * position.x + matrix.rows[1][2] * position.y + matrix.rows[2][2] * position.z);
  } else {
    matrix.rows[0][0] = 1.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[3][0] = -position.x;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[1][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[2][2] = 0.0f;
    if (!(direction.y <= 0.0f)) {
      matrix.rows[2][1] = -1.0f;
      matrix.rows[3][1] = position.z;
      matrix.rows[1][2] = 1.0f;
      matrix.rows[3][2] = -position.y;
    } else {
      matrix.rows[2][1] = 1.0f;
      matrix.rows[3][1] = -position.z;
      matrix.rows[1][2] = -1.0f;
      matrix.rows[3][2] = position.y;
    }
  }
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][3] = 0.0f;
  matrix.rows[3][3] = 1.0f;
}

} // namespace fw

template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::Camera>>::destroy();
template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::Camera>>::expand(size_t, size_t);
template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::Camera>>::push_back(const mm::mtl::IntrusivePtr<fw::Camera> &);
