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
#include "mm_math/mm_vec3.h"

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
  mm::Vec3 position = unknown010(unknown30, unknownb0.m_back->m_attrTransform.unknown10);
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

} // namespace ml
