#include "scn/scn_debug_manipu_scale_2d.h"

#include "ml/attr_transform.h"
#include "ml/cache_draw.h"
#include "ml/event_view.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "ml/scn_util.h"
#include "ml/threadval.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace ml {

ScnDebugManipuScale2D::ScnDebugManipuScale2D(Scn *scn, const mm::Mat44 *matrix, const mm::Vec3 *scale) : ScnDebugManipuObj(SCNMANIPU_UNKNOWN_4, scn, matrix, scale) {
  unknown368 = 4;
  ScnObjCam *cam = scn->getCam(-1);
  if (cam != nullptr) {
    mm::Vec3 screen;
    ScnCamUtil::getScreenPos(screen, cam, false, mm::Vec3::zero);
    f32 x = screen.x > 0.0f ? 0.5f : -0.5f;
    screen.x = static_cast<int>(screen.x + x);
    f32 y = screen.y > 0.0f ? 0.5f : -0.5f;
    y = static_cast<int>(screen.y + y);
    mm::Vec3 position(screen.x, y, 0.0f);
    unknownb0.m_front->m_attrTransform.unknown00 = position;
    unknownb0.m_back->m_attrTransform.unknown00 = position;
  }
  unknown360 = 0;
  unknown364 = 0;
}

ScnDebugManipuScale2D::~ScnDebugManipuScale2D() {}

void ScnDebugManipuScale2D::setRadius(f32 radius) {}

int ScnDebugManipuScale2D::getSelectedAxisArrowPick(EventView *event, const mm::Vec3 &position) {
  mm::Rect<int> rect(event->unknown08.x - 5, event->unknown08.y - 5, 10, 10);
  mm::Vec3 axisX = position;
  mm::Vec3 axisY = position;
  axisX.x += 96.0f;
  axisY.y -= 96.0f;
  if (ScnUtil::checkLineRect(axisX, position, rect) && (unknown14 & 1) == 0) {
    return 1;
  }
  if (ScnUtil::checkLineRect(axisY, position, rect)) {
    return (unknown14 & 2) == 0 ? 2 : 0;
  }
  return 0;
}

int ScnDebugManipuScale2D::getSelectedAxisPlanePick(EventView *event, const mm::Vec3 &position) {
  mm::Vec3 first = position;
  first.x -= 12.0f;
  first.y -= 12.0f;
  mm::Vec3 second = position;
  second.x -= 12.0f;
  second.y += 12.0f;
  mm::Vec3 third = position;
  third.x += 12.0f;
  third.y += 12.0f;
  mm::Vec3 fourth = position;
  fourth.x += 12.0f;
  fourth.y -= 12.0f;
  if (ScnUtil::checkPointPos4(first, second, third, fourth, event->unknown08)) {
    return unknown368;
  }
  return 0;
}

bool ScnDebugManipuScale2D::checkMouseButtonDown(EventView *event) {
  if (!unknown20 || (event->unknown28 & 1) != 0) {
    return false;
  }
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10).unknown002();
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
  if (pick == 4) {
    unknown368 = 4;
  }
  return true;
}

bool ScnDebugManipuScale2D::checkMouseButtonUp(EventView *event) {
  if (!unknown20) {
    return false;
  }
  unknown368 = 4;
  if (unknown18 != 0) {
    unknown18 = 0;
    return true;
  }
  return false;
}

bool ScnDebugManipuScale2D::checkMouseMove(EventView *event) {
  if (!unknown20) {
    return false;
  }
  if (unknown18 != 0) {
    unknown360 = event->unknown10.x;
    unknown364 = event->unknown10.y;
    if (unknown18 == 1) {
      unknown364 = 0;
    } else if (unknown18 == 2) {
      unknown360 = 0;
      unknown364 = -unknown364;
    } else if (unknown18 == 4) {
      unknown364 = unknown360;
    }
    // Evidence (1.0.0: 0x710074d96c-0x710074d994): the delta built first and added with `+=` gives the game's clamp through integer registers (`fmov w9, s0; csel w9, w9, wzr, hi`,
    // `stp w9, w10`) with the x chain complete before the y add; `Vec3(...) + scale` does both fadds first (15 differing rows) and per-axis assignments give fcsel clamps (53 instructions).
    // `info` is read after the delta (the game loads the render info between the two divisions, into x8: declared first it gets x10).
    mm::Vec3 scale = mm::Vec3(unknown360 / 96.0f, unknown364 / 96.0f, 0.0f);
    RENDER_INFO *info = unknownb0.m_back;
    scale += info->m_attrTransform.unknown20;
    if (scale.x <= 0.0f) {
      scale.x = 0.0f;
    }
    if (scale.y <= 0.0f) {
      scale.y = 0.0f;
    }
    scale.z = 1.0f;
    info->m_attrTransform.unknown20 = scale;
    unknownb0.m_back->m_attrTransform.update();
    return true;
  }
  return false;
}

void ScnDebugManipuScale2D::update() {}

void ScnDebugManipuScale2D::render(DebDraw *debDraw) {
  if (!unknown20) {
    return;
  }
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10).unknown002();
  mm::Col4 yellow = mm::Col4::yellow;
  debDraw->setOrtho();
  debDraw->setZComp(false);
  s16 x = position.x;
  s16 y = position.y;
  debDraw->setCol(mm::Col3::white, 1.0f);
  // The axis pairs are written out per case (ruling 8): one switch on `unknown18 != 0 ? unknown18 : unknown1c` gives 565 instructions against 572.
  switch (unknown18) {
  case 0:
    switch (unknown1c) {
    case 1:
      renderCubeAxisX(debDraw, x, y, 96, &yellow);
      renderCubeAxisY(debDraw, x, y, 96, nullptr);
      break;
    case 2:
      renderCubeAxisY(debDraw, x, y, 96, &yellow);
      renderCubeAxisX(debDraw, x, y, 96, nullptr);
      break;
    default:
      renderCubeAxisY(debDraw, x, y, 96, nullptr);
      renderCubeAxisX(debDraw, x, y, 96, nullptr);
      break;
    }
    break;
  case 1:
    renderCubeAxisX(debDraw, x, y, 96, &yellow);
    renderCubeAxisY(debDraw, x, y, 96, nullptr);
    break;
  case 2:
    renderCubeAxisY(debDraw, x, y, 96, &yellow);
    renderCubeAxisX(debDraw, x, y, 96, nullptr);
    break;
  case 3:
    renderCubeAxisY(debDraw, x, y, 96, nullptr);
    renderCubeAxisX(debDraw, x, y, 96, nullptr);
    break;
  }
  if (unknown18 == 0 || unknown18 == 4) {
    mm::Vec3 first = position;
    first.x -= 12.0f;
    first.y -= 12.0f;
    mm::Vec3 second = position;
    second.x -= 12.0f;
    second.y += 12.0f;
    mm::Vec3 third = position;
    third.x += 12.0f;
    third.y += 12.0f;
    mm::Vec3 fourth = position;
    fourth.x += 12.0f;
    fourth.y -= 12.0f;
    if (unknown18 != 4) {
      renderCubeAxisY(debDraw, x, y, 96, nullptr);
      renderCubeAxisX(debDraw, x, y, 96, nullptr);
    }
    if (unknown18 == 4) {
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
  }
}

void ScnDebugManipuScale2D::renderCubeAxisX(DebDraw *debDraw, s16 x, s16 y, int size, const mm::Col4 *color) {
  s16 endX = x + size;
  f32 scaledLength = size * 0.16f;
  s16 length = static_cast<int>(scaledLength + (scaledLength > 0.0f ? 0.5f : -0.5f));
  f32 scaledHalf = size * 0.08f;
  s16 half = static_cast<int>(scaledHalf + (scaledHalf > 0.0f ? 0.5f : -0.5f));
  debDraw->setOrtho();
  debDraw->setZComp(false);
  if (color == nullptr) {
    debDraw->setCol(mm::Col3::red, 1.0f);
  } else {
    debDraw->setCol(*color);
  }
  debDraw->renderLine(x, y, endX, y);
  debDraw->begin(6, 4);
  debDraw->add(endX, half + y);
  debDraw->add(endX - length, half + y);
  debDraw->add(endX, y - half);
  debDraw->add(endX - length, y - half);
  debDraw->end();
}

void ScnDebugManipuScale2D::renderCubeAxisY(DebDraw *debDraw, s16 x, s16 y, int size, const mm::Col4 *color) {
  s16 endY = y - size;
  f32 scaledHalf = size * 0.08f;
  s16 half = static_cast<int>(scaledHalf + (scaledHalf > 0.0f ? 0.5f : -0.5f));
  f32 scaledLength = size * 0.16f;
  s16 length = static_cast<int>(scaledLength + (scaledLength > 0.0f ? 0.5f : -0.5f));
  debDraw->setOrtho();
  debDraw->setZComp(false);
  if (color == nullptr) {
    debDraw->setCol(mm::Col3::green, 1.0f);
  } else {
    debDraw->setCol(*color);
  }
  debDraw->renderLine(x, y, x, endY);
  debDraw->begin(6, 4);
  debDraw->add(half + x, endY);
  debDraw->add(x - half, endY);
  debDraw->add(half + x, endY + length);
  debDraw->add(x - half, endY + length);
  debDraw->end();
}

} // namespace ml
