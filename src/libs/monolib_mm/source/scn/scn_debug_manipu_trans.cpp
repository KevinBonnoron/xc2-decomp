#include "scn/scn_debug_manipu_trans.h"

#include <math.h>

#include "ml/attr_transform.h"
#include "ml/event_view.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "ml/scn_util.h"
#include "ml/threadval.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"

namespace ml {

ScnDebugManipuTrans::ScnDebugManipuTrans(Scn *scn, const mm::Mat44 *matrix, const mm::Vec3 *scale) : ScnDebugManipuObj(SCNMANIPU_UNKNOWN_0, scn, matrix, scale) {
  unknown380 = 0;
  unknown388 = 7;
}

ScnDebugManipuTrans::~ScnDebugManipuTrans() {}

void ScnDebugManipuTrans::setRadius(f32 radius) {}

bool ScnDebugManipuTrans::checkMouseButtonUp(EventView *event) {
  if (!unknown20) {
    return false;
  }
  unknown388 = 7;
  if (unknown18 != 0) {
    unknown18 = 0;
    return true;
  }
  return false;
}

void ScnDebugManipuTrans::update() {}

int ScnDebugManipuTrans::getSelectedAxisArrowPick(EventView *event, const mm::Vec3 &position) {
  ScnObjCam *cam = m_scn->getCam(event->unknown18);
  mm::Vec3 origin;
  bool isOriginVisible = ScnCamUtil::getScreenPos(origin, cam, false, position);
  mm::Vec3 sideScreen;
  bool isSideVisible = ScnCamUtil::getScreenPos(sideScreen, cam, false, unknown005(cam->unknown70.m_front->unknown00.unknown70, mm::Vec3::unitX) + position);
  if (!isOriginVisible || !isSideVisible) {
    return 0;
  }
  origin.z = 0.0f;
  sideScreen.z = 0.0f;
  mm::Vec3 delta = origin - sideScreen;
  f32 scale = 80.0f / sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
  mm::Rect<int> rect(event->unknown08.x - 5, event->unknown08.y - 5, 10, 10);
  mm::Vec3 axisX;
  ScnCamUtil::getScreenPos(axisX, cam, false, unknown005(unknown30, mm::Vec3(scale, 0.0f, 0.0f)) + position);
  mm::Vec3 axisY;
  ScnCamUtil::getScreenPos(axisY, cam, false, unknown005(unknown30, mm::Vec3(0.0f, scale, 0.0f)) + position);
  mm::Vec3 axisZ;
  ScnCamUtil::getScreenPos(axisZ, cam, false, unknown005(unknown30, mm::Vec3(0.0f, 0.0f, scale)) + position);
  int order = (axisX.z > axisY.z) | ((axisX.z > axisZ.z) << 1) | ((axisY.z > axisZ.z) << 2);
  // The arms test the axes from the largest depth to the smallest. The last test of each arm is written out six times (ruling 8): `return unknown006(axis, origin, rect, mask) ? n : 0;` has the
  // same 354 instructions, but the X and Y tests end in `ldrb; tst; cset` where the game has `ldr; mvn; and` (the Z test matches either way).
  switch (order) {
  case 0:
    if (unknown006(axisZ, origin, rect, 4)) {
      return 3;
    }
    if (unknown006(axisY, origin, rect, 2)) {
      return 2;
    }
    if (ScnUtil::checkLineRect(axisX, origin, rect)) {
      return (unknown14 & 1) == 0 ? 1 : 0;
    }
    return 0;
  case 1:
    if (unknown006(axisZ, origin, rect, 4)) {
      return 3;
    }
    if (unknown006(axisX, origin, rect, 1)) {
      return 1;
    }
    if (ScnUtil::checkLineRect(axisY, origin, rect)) {
      return (unknown14 & 2) == 0 ? 2 : 0;
    }
    return 0;
  case 3:
    if (unknown006(axisX, origin, rect, 1)) {
      return 1;
    }
    if (unknown006(axisZ, origin, rect, 4)) {
      return 3;
    }
    if (ScnUtil::checkLineRect(axisY, origin, rect)) {
      return (unknown14 & 2) == 0 ? 2 : 0;
    }
    return 0;
  case 4:
    if (unknown006(axisY, origin, rect, 2)) {
      return 2;
    }
    if (unknown006(axisZ, origin, rect, 4)) {
      return 3;
    }
    if (ScnUtil::checkLineRect(axisX, origin, rect)) {
      return (unknown14 & 1) == 0 ? 1 : 0;
    }
    return 0;
  case 6:
    if (unknown006(axisY, origin, rect, 2)) {
      return 2;
    }
    if (unknown006(axisX, origin, rect, 1)) {
      return 1;
    }
    if (ScnUtil::checkLineRect(axisZ, origin, rect)) {
      return (unknown14 & 4) == 0 ? 3 : 0;
    }
    return 0;
  case 7:
    if (unknown006(axisX, origin, rect, 1)) {
      return 1;
    }
    if (unknown006(axisY, origin, rect, 2)) {
      return 2;
    }
    if (ScnUtil::checkLineRect(axisZ, origin, rect)) {
      return (unknown14 & 4) == 0 ? 3 : 0;
    }
    return 0;
  }
  return 0;
}

} // namespace ml
