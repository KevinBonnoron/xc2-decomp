#include "scn/scn_debug_manipu_rot.h"

#include <math.h>

#include "ml/attr_transform.h"
#include "ml/cache_draw.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "ml/scn_util.h"
#include "ml/threadval.h"
#include "ml/win_view.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace ml {

ScnDebugManipuRot::ScnDebugManipuRot(Scn *scn, const mm::Mat44 *matrix, const mm::Vec3 *scale) : ScnDebugManipuObj(SCNMANIPU_UNKNOWN_1, scn, matrix, scale) {
  unknown970 = 0;
  unknown990 = 70.0f;
  unknown994 = 80.0f;
}

ScnDebugManipuRot::~ScnDebugManipuRot() {}

void ScnDebugManipuRot::setRadius(f32 radius) {
  if (radius > 0.0f) {
    unknown990 = radius;
    unknown994 = radius + 10.0f;
  } else {
    unknown990 = 70.0f;
    unknown994 = 80.0f;
  }
}

bool ScnDebugManipuRot::checkMouseButtonUp(EventView *event) {
  if (!unknown20) {
    return false;
  }
  if (unknown18 != 0) {
    unknown18 = 0;
    return true;
  }
  return false;
}

void ScnDebugManipuRot::update() {}

void ScnDebugManipuRot::render(DebDraw *debDraw) {
  if (!unknown20) {
    return;
  }
  debDraw->setLineWidth(2);
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10).unknown002();
  debDraw->setZComp(false);
  mm::Vec3 screen;
  ScnCamUtil::getScreenPos(screen, m_scn->getCam(WinView::getView(true)), false, position);
  screen.z = 0.0f;
  debDraw->setOrtho();
  debDraw->setCol(0.0f, 0.4f, 0.4f, 1.0f);
  debDraw->begin(3, 33);
  for (s16 i = 0; i < 33; ++i) {
    debDraw->add(screen + mm::Vec3(unknown990 * cosf(i * 6.2831855f / 32), unknown990 * sinf(i * 6.2831855f / 32), 0.0f));
  }
  debDraw->end();
  if (unknown1c == 7) {
    debDraw->setCol(1.0f, 1.0f, 0.0f, 1.0f);
  } else {
    debDraw->setCol(0.0f, 0.8f, 0.8f, 1.0f);
  }
  debDraw->begin(3, 33);
  for (s16 i = 0; i < 33; ++i) {
    debDraw->add(screen + mm::Vec3(unknown994 * cosf(i * 6.2831855f / 32), unknown994 * sinf(i * 6.2831855f / 32), 0.0f));
  }
  debDraw->end();
  ScnUtil::setPerspective(m_scn, debDraw, nullptr);
  renderHalfCircle(debDraw, 1, mm::Col3::red);
  renderHalfCircle(debDraw, 2, mm::Col3::green);
  renderHalfCircle(debDraw, 3, mm::Col3::blue);
  debDraw->setLineWidth(1);
}

void ScnDebugManipuRot::renderHalfCircle(DebDraw *debDraw, int axis, const mm::Col3 &color) {
  Scn *scn = m_scn;
  WinView *view = WinView::getView(true);
  ScnObjCam *cam = scn->getCam(view);
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10).unknown002();
  mm::Mat44 matrix;
  matrix.unknown009(unknownb0.m_back->m_attrTransform.unknown70, unknown30);
  mm::Vec3 origin;
  ScnCamUtil::getScreenPos(origin, cam, false, position);
  mm::Vec3 sideScreen;
  ScnCamUtil::getScreenPos(sideScreen, cam, false, mm::unknown019(cam->unknown70.m_front->unknown00.unknown70, mm::Vec3::unitX) + position);
  origin.z = 0.0f;
  sideScreen.z = 0.0f;
  mm::Vec3 delta = origin - sideScreen;
  if (delta.unknown007() < 0.000001f) {
    return;
  }
  f32 scale = unknown990 / delta.unknown007();
  mm::Vec3 points[32];
  f32 maxDepth = 0.0f;
  s16 nearest = -1;
  for (s16 i = 0; i < 32; i++) {
    f32 angle = i * 6.2831855f * 0.03125f;
    if (axis == 1) {
      matrix.unknown031(points[i], mm::Vec3(0.0f, scale * cosf(angle), scale * sinf(angle)));
    } else if (axis == 2) {
      matrix.unknown031(points[i], mm::Vec3(scale * cosf(angle), 0.0f, scale * sinf(angle)));
    } else {
      matrix.unknown031(points[i], mm::Vec3(scale * cosf(angle), scale * sinf(angle), 0.0f));
    }
    f32 depth = cam->unknown70.m_front->unknown00.unknownb0.unknown023(points[i]).z;
    if (nearest < 0 || maxDepth < depth) {
      maxDepth = depth;
      nearest = i;
    }
  }
  if (unknown1c == axis) {
    debDraw->setCol(1.0f, 1.0f, 0.0f, 1.0f);
  } else {
    debDraw->setCol(color, 1.0f);
  }
  debDraw->begin(3, 0x11);
  for (int j = 0; j < 0x11; j++) {
    s16 index = nearest - 8 + j;
    if (index < 0) {
      index += 32;
    }
    if (index > 31) {
      index -= 32;
    }
    debDraw->add(points[index]);
  }
  debDraw->end();
}

} // namespace ml
