#include "event/shaker_updater.h"

#include <math.h>

#include "event/cam_interface.h"
#include "event/cam_manager.h"
#include "event/cmd_param.h"
#include "event/cmd_variable.h"
#include "mm_math/mm_mat34.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace event {

ShakerUpdater::ShakerUpdater() {}

void ShakerUpdater::clear() { unknown08.clear(); }

void ShakerUpdater::update() { unknown08.update(); }

void ShakerUpdater::reserve(const mm::Vec3 &pos, const mm::Vec3 &rot) {
  CmdParam param;
  param.val(0).setF32(pos.x);
  param.val(1).setF32(pos.y);
  param.val(2).setF32(pos.z);
  param.val(3).setF32(rot.x);
  param.val(4).setF32(rot.y);
  param.val(5).setF32(rot.z);
  unknown08.push_back(&m_update, param);
}

// 0x71000ec7f4, 382 instructions.
ICmd::RESULT ShakerUpdater::Update::update(const Param &param) {
  if (!mm::mtl::Singleton<CamManager>::getPtr()->isFreeCam()) {
    CamInterface *cam = mm::mtl::Singleton<CamManager>::getPtr()->unknown001(0);
    mm::Vec3 position = cam->unknown40;
    mm::Vec3 target = cam->unknown50;
    mm::Vec3 direction = target - position;
    f32 yaw = -atan2f(direction.x, -direction.z);
    f32 pitch = atan2f(direction.y, sqrtf(direction.x * direction.x + direction.z * direction.z));
    f32 distance = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    f32 roll = cam->unknown001();
    mm::Mat34 pitchMatrix;
    pitchMatrix.unknown001(pitch);
    mm::Mat34 yawMatrix;
    yawMatrix.unknown002(yaw);
    mm::Mat34 camMatrix = pitchMatrix * yawMatrix;
    camMatrix.rows[0][3] += position.x;
    camMatrix.rows[1][3] += position.y;
    camMatrix.rows[2][3] += position.z;
    mm::Vec3 shakePos(param.val(0).getF32(), param.val(1).getF32(), param.val(2).getF32());
    mm::Vec3 shakeRot(param.val(3).getF32(), param.val(4).getF32(), param.val(5).getF32());
    mm::Mat34 shakeX;
    shakeX.unknown001(shakeRot.x);
    mm::Mat34 shakeY;
    shakeY.unknown002(shakeRot.y);
    mm::Mat34 shakeMatrix = shakeX * shakeY;
    cam->setTargetPos(camMatrix.unknown003(shakePos), camMatrix.unknown003(shakeMatrix.unknown003(mm::Vec3(0.0f, 0.0f, -distance))), roll + shakeRot.z);
  }
  return RESULT_UNKNOWN_1;
}

} // namespace event
