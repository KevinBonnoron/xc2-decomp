#include "scn/scn_debug_manipu_scale.h"

#include <math.h>

#include "ml/attr_transform.h"
#include "ml/cache_draw.h"
#include "ml/event_view.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "ml/scn_util.h"
#include "ml/threadval.h"
#include "ml/win_view.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_line.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace ml {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the matrix with its translation reset. User: ml::ScnDebugManipuScale::render (1.0.0: 0x710074c37c). Written in render (the copy, setTrans and the product): 1037 instructions with 21 differing
// rows.
static mm::Mat44 getWithoutTranslation(const mm::Mat44 &source) {
  mm::Mat44 result(source);
  result.setTrans(mm::Vec3::zero);
  return result;
}

ScnDebugManipuScale::ScnDebugManipuScale(Scn *scn, const mm::Mat44 *matrix, const mm::Vec3 *scale) : ScnDebugManipuObj(SCNMANIPU_UNKNOWN_2, scn, matrix, scale) {
  unknown380.x = 0;
  unknown380.y = 0;
  unknown388 = 7;
  unknown390 = mm::Vec3::zero;
}

ScnDebugManipuScale::~ScnDebugManipuScale() {}

void ScnDebugManipuScale::setRadius(f32 radius) {}

bool ScnDebugManipuScale::checkMouseButtonDown(EventView *event) {
  if (!unknown20 || (event->unknown28 & 1) != 0) {
    return false;
  }
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10).unknown002();
  mm::Vec3 screen;
  ScnCamUtil::getScreenPos(screen, m_scn->getCam(event->unknown18), false, position);
  screen.z = 0.0f;
  int pick = getSelectedAxisPlanePick(event, position);
  if (pick == 0) {
    pick = getSelectedAxisArrowPick(event, position);
    if (pick == 0) {
      unknown18 = 0;
      unknown1c = 0;
      return false;
    }
  }
  if (event->unknown28 != 0) {
    if (pick == 1) {
      pick = 6;
    } else if (pick == 2) {
      pick = 5;
    } else if (pick == 3) {
      pick = 4;
    }
  }
  unknown18 = pick;
  unknown1c = pick;
  if (pick >= 4 && pick <= 7) {
    unknown388 = pick;
  }
  mm::Pnt<int> delta(static_cast<int>(screen.x) - event->unknown08.x, static_cast<int>(screen.y) - event->unknown08.y);
  unknown380.x = delta.x;
  unknown380.y = delta.y;
  unknown390 = mm::Vec3::zero;
  return true;
}

bool ScnDebugManipuScale::checkMouseButtonUp(EventView *event) {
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

void ScnDebugManipuScale::update() {}

int ScnDebugManipuScale::getSelectedAxisArrowPick(EventView *event, const mm::Vec3 &position) {
  mm::Mat44 matrix;
  matrix.unknown009(unknownb0.m_back->m_attrTransform.unknown70, unknown30);
  ScnObjCam *cam = m_scn->getCam(event->unknown18);
  mm::Vec3 origin;
  ScnCamUtil::getScreenPos(origin, cam, false, position);
  mm::Vec3 sideScreen;
  ScnCamUtil::getScreenPos(sideScreen, cam, false, mm::unknown019(cam->unknown70.m_front->unknown00.unknown70, mm::Vec3::unitX) + position);
  origin.z = 0.0f;
  sideScreen.z = 0.0f;
  mm::Vec3 delta = origin - sideScreen;
  f32 scale = 80.0f / delta.unknown007();
  mm::Rect<int> rect(event->unknown08.x - 5, event->unknown08.y - 5, 10, 10);
  mm::Vec3 axisX;
  ScnCamUtil::getScreenPos(axisX, cam, false, matrix.unknown023(mm::Vec3(scale, 0.0f, 0.0f)));
  mm::Vec3 axisY;
  ScnCamUtil::getScreenPos(axisY, cam, false, matrix.unknown023(mm::Vec3(0.0f, scale, 0.0f)));
  mm::Vec3 axisZ;
  ScnCamUtil::getScreenPos(axisZ, cam, false, matrix.unknown023(mm::Vec3(0.0f, 0.0f, scale)));
  int order = (axisX.z > axisY.z) | ((axisX.z > axisZ.z) << 1) | ((axisY.z > axisZ.z) << 2);
  // The arms test the axes from the largest depth to the smallest, as ScnDebugManipuTrans::getSelectedAxisArrowPick does. The last test of each arm is written out six times (ruling 8):
  // `return unknown006(axis, origin, rect, mask) ? n : 0;` gives 654 instructions against the game's 657 (first difference at +0x4ec).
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

int ScnDebugManipuScale::getSelectedAxisPlanePick(EventView *event, const mm::Vec3 &position) {
  mm::Mat44 matrix;
  matrix.unknown009(unknownb0.m_back->m_attrTransform.unknown70, unknown30);
  ScnObjCam *cam = m_scn->getCam(event->unknown18);
  mm::Vec3 origin;
  ScnCamUtil::getScreenPos(origin, cam, false, position);
  mm::Vec3 sideScreen;
  ScnCamUtil::getScreenPos(sideScreen, cam, false, mm::unknown019(cam->unknown70.m_front->unknown00.unknown70, mm::Vec3::unitX) + position);
  origin.z = 0.0f;
  sideScreen.z = 0.0f;
  mm::Vec3 delta = origin - sideScreen;
  f32 scale = 12.0f / delta.unknown007();
  mm::Vec3 first;
  mm::Vec3 second;
  mm::Vec3 third;
  mm::Vec3 fourth;
  // Decision 62: with unknown388 outside 4..7 the game passes the four unwritten corners to checkPointPos4 (b.hi at 0x710074abec to 0x710074b234, after the stores of case 7). 806 instructions;
  // zeroing the corners in their declarations gives 818, in a `default:` arm 819.
  switch (unknown388) {
  case 4:
    ScnCamUtil::getScreenPos(first, cam, false, mm::unknown019(matrix, mm::Vec3(scale, scale, 0.0f)) + position);
    ScnCamUtil::getScreenPos(second, cam, false, mm::unknown019(matrix, mm::Vec3(scale, -scale, 0.0f)) + position);
    ScnCamUtil::getScreenPos(third, cam, false, mm::unknown019(matrix, mm::Vec3(-scale, -scale, 0.0f)) + position);
    ScnCamUtil::getScreenPos(fourth, cam, false, mm::unknown019(matrix, mm::Vec3(-scale, scale, 0.0f)) + position);
    break;
  case 5:
    ScnCamUtil::getScreenPos(first, cam, false, mm::unknown019(matrix, mm::Vec3(scale, 0.0f, scale)) + position);
    ScnCamUtil::getScreenPos(second, cam, false, mm::unknown019(matrix, mm::Vec3(scale, 0.0f, -scale)) + position);
    ScnCamUtil::getScreenPos(third, cam, false, mm::unknown019(matrix, mm::Vec3(-scale, 0.0f, -scale)) + position);
    ScnCamUtil::getScreenPos(fourth, cam, false, mm::unknown019(matrix, mm::Vec3(-scale, 0.0f, scale)) + position);
    break;
  case 6:
    ScnCamUtil::getScreenPos(first, cam, false, mm::unknown019(matrix, mm::Vec3(0.0f, scale, scale)) + position);
    ScnCamUtil::getScreenPos(second, cam, false, mm::unknown019(matrix, mm::Vec3(0.0f, scale, -scale)) + position);
    ScnCamUtil::getScreenPos(third, cam, false, mm::unknown019(matrix, mm::Vec3(0.0f, -scale, -scale)) + position);
    ScnCamUtil::getScreenPos(fourth, cam, false, mm::unknown019(matrix, mm::Vec3(0.0f, -scale, scale)) + position);
    break;
  case 7:
    first = mm::Vec3(origin.x + 12.0f, origin.y + 12.0f, 0.0f);
    second = mm::Vec3(origin.x + 12.0f, origin.y - 12.0f, 0.0f);
    third = mm::Vec3(origin.x - 12.0f, origin.y - 12.0f, 0.0f);
    fourth = mm::Vec3(origin.x - 12.0f, origin.y + 12.0f, 0.0f);
    break;
  }
  if (ScnUtil::checkPointPos4(first, second, third, fourth, event->unknown08)) {
    return unknown388;
  }
  return 0;
}

void ScnDebugManipuScale::render(DebDraw *debDraw) {
  if (!unknown20) {
    return;
  }
  mm::Mat44 matrix = unknown011(unknownb0.m_back->m_attrTransform.unknown10);
  matrix.unknown009(matrix, unknown30);
  mm::Vec3 position = matrix.unknown004();
  matrix.unknown009(getWithoutTranslation(unknownb0.m_back->m_attrTransform.unknown70), matrix);
  debDraw->setZComp(false);
  ScnUtil::setPerspective(m_scn, debDraw, nullptr);
  mm::Col4 yellow(1.0f, 1.0f, 0.0f, 1.0f);
  switch (unknown18) {
  case 0:
    switch (unknown1c) {
    case 1:
      debDraw->renderArrowAxisX(matrix, 80, &yellow, true);
      debDraw->renderArrowAxisY(matrix, 80, nullptr, true);
      debDraw->renderArrowAxisZ(matrix, 80, nullptr, true);
      break;
    case 2:
      debDraw->renderArrowAxisY(matrix, 80, &yellow, true);
      debDraw->renderArrowAxisX(matrix, 80, nullptr, true);
      debDraw->renderArrowAxisZ(matrix, 80, nullptr, true);
      break;
    case 3:
      debDraw->renderArrowAxisZ(matrix, 80, &yellow, true);
      debDraw->renderArrowAxisY(matrix, 80, nullptr, true);
      debDraw->renderArrowAxisX(matrix, 80, nullptr, true);
      break;
    default:
      debDraw->renderArrowAxis(matrix, 80, true);
      break;
    }
    break;
  case 1:
    debDraw->renderArrowAxisX(matrix, 80, &yellow, true);
    debDraw->renderArrowAxisY(matrix, 80, nullptr, true);
    debDraw->renderArrowAxisZ(matrix, 80, nullptr, true);
    break;
  case 2:
    debDraw->renderArrowAxisY(matrix, 80, &yellow, true);
    debDraw->renderArrowAxisX(matrix, 80, nullptr, true);
    debDraw->renderArrowAxisZ(matrix, 80, nullptr, true);
    break;
  case 3:
    debDraw->renderArrowAxisZ(matrix, 80, &yellow, true);
    debDraw->renderArrowAxisX(matrix, 80, nullptr, true);
    debDraw->renderArrowAxisY(matrix, 80, nullptr, true);
    break;
  }
  switch (unknown18) {
  case 0:
  case 4:
  case 5:
  case 6:
  case 7: {
    ScnObjCam *cam = m_scn->getCam(WinView::getView(true));
    mm::Vec3 origin;
    ScnCamUtil::getScreenPos(origin, cam, false, position);
    mm::Vec3 sideScreen;
    ScnCamUtil::getScreenPos(sideScreen, cam, false, mm::unknown019(cam->unknown70.m_front->unknown00.unknown70, mm::Vec3::unitX) + position);
    origin.z = 0.0f;
    sideScreen.z = 0.0f;
    mm::Vec3 delta = origin - sideScreen;
    f32 length = delta.unknown007();
    mm::Vec3 first;
    mm::Vec3 second;
    mm::Vec3 third;
    mm::Vec3 fourth;
    f32 size = 12.0f / length;
    switch (unknown388) {
    case 4:
      ScnCamUtil::getScreenPos(first, cam, false, unknown30.unknown023(mm::Vec3(size, size, 0.0f)) + position);
      ScnCamUtil::getScreenPos(second, cam, false, unknown30.unknown023(mm::Vec3(size, -size, 0.0f)) + position);
      ScnCamUtil::getScreenPos(third, cam, false, unknown30.unknown023(mm::Vec3(-size, -size, 0.0f)) + position);
      ScnCamUtil::getScreenPos(fourth, cam, false, unknown30.unknown023(mm::Vec3(-size, size, 0.0f)) + position);
      break;
    case 5:
      ScnCamUtil::getScreenPos(first, cam, false, unknown30.unknown023(mm::Vec3(size, 0.0f, size)) + position);
      ScnCamUtil::getScreenPos(second, cam, false, unknown30.unknown023(mm::Vec3(size, 0.0f, -size)) + position);
      ScnCamUtil::getScreenPos(third, cam, false, unknown30.unknown023(mm::Vec3(-size, 0.0f, -size)) + position);
      ScnCamUtil::getScreenPos(fourth, cam, false, unknown30.unknown023(mm::Vec3(-size, 0.0f, size)) + position);
      break;
    case 6:
      ScnCamUtil::getScreenPos(first, cam, false, unknown30.unknown023(mm::Vec3(0.0f, size, size)) + position);
      ScnCamUtil::getScreenPos(second, cam, false, unknown30.unknown023(mm::Vec3(0.0f, size, -size)) + position);
      ScnCamUtil::getScreenPos(third, cam, false, unknown30.unknown023(mm::Vec3(0.0f, -size, -size)) + position);
      ScnCamUtil::getScreenPos(fourth, cam, false, unknown30.unknown023(mm::Vec3(0.0f, -size, size)) + position);
      break;
    case 7:
      first = mm::Vec3(origin.x + 12.0f, origin.y + 12.0f, 0.0f);
      second = mm::Vec3(origin.x + 12.0f, origin.y - 12.0f, 0.0f);
      third = mm::Vec3(origin.x - 12.0f, origin.y - 12.0f, 0.0f);
      fourth = mm::Vec3(origin.x - 12.0f, origin.y + 12.0f, 0.0f);
      break;
    }
    switch (unknown18) {
    case 4:
      debDraw->renderArrowAxisX(matrix, 80, nullptr, true);
      debDraw->renderArrowAxisY(matrix, 80, nullptr, true);
      break;
    case 6:
      debDraw->renderArrowAxisY(matrix, 80, nullptr, true);
      debDraw->renderArrowAxisZ(matrix, 80, nullptr, true);
      break;
    case 5:
      debDraw->renderArrowAxisX(matrix, 80, nullptr, true);
      debDraw->renderArrowAxisZ(matrix, 80, nullptr, true);
      break;
    }
    if (unknown18 >= 4 && unknown18 <= 7) {
      debDraw->setCol(1.0f, 1.0f, 0.0f, 1.0f);
    } else {
      debDraw->setCol(0.0f, 0.8f, 0.8f, 1.0f);
    }
    debDraw->setOrtho();
    debDraw->begin(3, 5);
    debDraw->add(first);
    debDraw->add(second);
    debDraw->add(third);
    debDraw->add(fourth);
    debDraw->add(first);
    debDraw->end();
    break;
  }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: scale change of the drag of the whole object, the mouse move times the camera distance / 10000 in every component. User: ScnDebugManipuScale::checkMouseMove (1.0.0:
// 0x710074b964). Written in the case (2 forms, the length by unknown007 or unknown005) the function has 645 instructions with 8 blocks in another order.
static mm::Vec3 getDistanceScaleChange(f32 move, const mm::Vec3 &difference) {
  f32 add = move * (sqrtf(difference.unknown005(difference)) / 10000.0f);
  return mm::Vec3(add, add, add);
}

// Inferred role: adds change to scale and keeps every component at least 0.001; original name unknown.
static void unknown096(mm::Vec3 &scale, const mm::Vec3 &change) {
  scale += change;
  if (scale.x < 0.001f) {
    f32 add = 0.001f - scale.x;
    scale += mm::Vec3(add, add, add);
  }
  if (scale.y < 0.001f) {
    f32 add = 0.001f - scale.y;
    scale += mm::Vec3(add, add, add);
  }
  if (scale.z < 0.001f) {
    f32 add = 0.001f - scale.z;
    scale += mm::Vec3(add, add, add);
  }
}

bool ScnDebugManipuScale::checkMouseMove(EventView *event) {
  if (!unknown20 || unknown18 == 0) {
    return false;
  }
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10).unknown002();
  ScnObjCam *cam = m_scn->getCam(event->unknown18);
  mm::Pnt<int> mouse = event->unknown08;
  mouse += unknown380;
  mm::Line line;
  ScnCamUtil::getScreenPos2Line3D(line, cam, mouse);
  mm::Vec3 axis;
  if (unknown18 != 7) {
    switch (unknown18) {
    case 1:
    case 6:
      mm::unknown029(axis, unknown30, mm::Vec3::unitX);
      break;
    case 2:
    case 5:
      mm::unknown029(axis, unknown30, mm::Vec3::unitY);
      break;
    case 3:
    case 4:
      mm::unknown029(axis, unknown30, mm::Vec3::unitZ);
      break;
    }
    axis = mm::unknown019(unknownb0.m_back->m_attrTransform.unknown70, axis);
    axis.unknown001();
  }
  switch (unknown18) {
  case 1:
  case 2:
  case 3: {
    mm::Line axisLine;
    axisLine.unknown00 = axis;
    axisLine.unknown10 = position;
    mm::Vec3 point;
    mm::Vec3 linePoint;
    mm::Line::unknown001(axisLine, line, point, linePoint);
    mm::Vec3 move = mm::unknown019(unknownb0.m_back->m_attrTransform.unknownb0, mm::unknown019(unknown70, point - position));
    mm::Vec3 add = (move - unknown390) * 0.5f;
    if (unknown18 == 1 || unknown18 == 2) {
      add.z = 0.0f;
    }
    const bool isZeroX = unknown18 == 2 || unknown18 == 3;
    if (isZeroX) {
      add.x = 0.0f;
    }
    const bool isZeroY = unknown18 == 1 || unknown18 == 3;
    if (isZeroY) {
      add.y = 0.0f;
    }
    unknown096(unknownb0.m_back->m_attrTransform.unknown20, add);
    unknown390 = move;
    break;
  }
  case 4:
  case 5:
  case 6: {
    mm::Plane plane;
    plane.set(position, axis);
    mm::Vec3 point;
    plane.unknown003(point, line);
    mm::Vec3 move = mm::unknown019(unknown70, point - position);
    mm::Vec3 difference = move - unknown390;
    f32 add = difference.unknown007() * 0.5f;
    if (move.unknown005(move) < unknown390.unknown005(unknown390)) {
      add = -add;
    }
    if (unknown18 == 4) {
      unknown096(unknownb0.m_back->m_attrTransform.unknown20, mm::Vec3(add, add, 0.0f));
    } else if (unknown18 == 5) {
      unknown096(unknownb0.m_back->m_attrTransform.unknown20, mm::Vec3(add, 0.0f, add));
    } else {
      unknown096(unknownb0.m_back->m_attrTransform.unknown20, mm::Vec3(0.0f, add, add));
    }
    unknown390 = move;
    break;
  }
  case 7: {
    unknown096(unknownb0.m_back->m_attrTransform.unknown20, getDistanceScaleChange(event->unknown10.x, cam->unknown70.m_front->unknown00.unknown10 - position));
    break;
  }
  }
  return true;
}

} // namespace ml
