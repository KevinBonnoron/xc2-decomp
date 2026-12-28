#include "scn/scn_debug_manipu_rot.h"

#include <math.h>

#include "ml/attr_transform.h"
#include "ml/cache_draw.h"
#include "ml/event_view.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "ml/scn_util.h"
#include "ml/threadval.h"
#include "ml/win_view.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_line.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_sphere.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace ml {

// Inferred role: the position of a point of a segment as a fraction of its length; original name unknown.
static f32 unknown093(const mm::Vec3 &start, const mm::Vec3 &end, const mm::Vec3 &point) {
  f32 distance = 0.0f;
  if (!(fabsf(start.x - point.x) <= 0.000001f && fabsf(start.y - point.y) <= 0.000001f && fabsf(start.z - point.z) <= 0.000001f)) {
    mm::Vec3 difference = point - start;
    distance = sqrtf(difference.unknown005(difference));
  }
  mm::Vec3 segment = end - start;
  return distance / sqrtf(segment.unknown005(segment));
}

// Inferred role: the first point where a line meets a sphere, false when it misses; original name unknown.
static bool unknown094(mm::Vec3 &point, const mm::Line &line, const mm::Sphere &sphere) {
  mm::Vec3 toCenter = sphere.getPos() - line.unknown10;
  f32 projection = line.unknown00.unknown005(toCenter);
  f32 distance = sqrtf(toCenter.unknown005(toCenter));
  if (distance - projection < 0.000001f) {
    return false;
  }
  f32 height = sqrtf(distance * distance - projection * projection);
  if (sphere.scale.x - height < 0.000001f) {
    return false;
  }
  point = line.unknown10 + line.unknown00 * (projection - sqrtf(sphere.scale.x * sphere.scale.x - height * height));
  return true;
}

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

bool ScnDebugManipuRot::checkMouseButtonDown(EventView *event) {
  if (!unknown20 || (event->unknown28 & 1) != 0) {
    return false;
  }
  unknownb0.m_back->m_attrTransform.update();
  mm::Mat44 matrix;
  matrix.unknown009(unknownb0.m_back->m_attrTransform.unknown70, unknown30);
  mm::Vec3 position = matrix.unknown004();
  ScnObjCam *cam = m_scn->getCam(event->unknown18);
  const mm::Pnt<int> &pos = event->unknown08;
  mm::Vec3 mouse(pos.x, pos.y, 0.0f);
  mm::Vec3 center;
  ScnCamUtil::getScreenPos(center, cam, false, position);
  mm::Vec3 sideScreen;
  ScnCamUtil::getScreenPos(sideScreen, cam, false, mm::unknown019(cam->unknown70.m_front->unknown00.unknown70, mm::Vec3::unitX) + position);
  center.z = 0.0f;
  sideScreen.z = 0.0f;
  f32 scale = unknown990 / (mm::Vec3(center) -= sideScreen).unknown007();
  mm::Vec3 offset = mouse - center;
  f32 mouseDistance = sqrtf(offset.unknown005(offset));
  int pick;
  if (mouseDistance < unknown994 + 9.0f && mouseDistance > unknown994 - 9.0f) {
    unknown970 = atan2f(mouse.x - center.x, mouse.y - center.y);
    const mm::Quat &base = unknownb0.m_back->m_attrTransform._120;
    mm::Quat rotation;
    mm::unknown004(rotation, unknown30);
    unknown960.unknown008(base, mm::Quat(rotation));
    unknown960.unknown013();
    pick = 7;
  } else {
    pick = 0;
    bool isFound = false;
    f32 nearest = 100000.0f;
    for (u32 axis = 0; axis < 3; axis++) {
      s16 farthest = -1;
      f32 farthestDepth = 0.0f;
      for (s16 i = 0; i < 32; i++) {
        f32 angle = i * 6.2831855f * 0.03125f;
        f32 cosine = scale * cosf(angle);
        f32 sine = scale * sinf(angle);
        mm::Vec3 point;
        if (axis == 0) {
          matrix.unknown031(point, mm::Vec3(0.0f, cosine, sine));
        } else if (axis == 1) {
          matrix.unknown031(point, mm::Vec3(sine, 0.0f, cosine));
        } else if (axis == 2) {
          matrix.unknown031(point, mm::Vec3(cosine, sine, 0.0f));
        }
        f32 depth = cam->unknown70.m_front->unknown00.unknownb0.unknown023(point).z;
        ScnCamUtil::getScreenPos(unknown360[axis][i], cam, false, point);
        if (farthest < 0 || farthestDepth < depth) {
          farthest = i;
          farthestDepth = depth;
        }
      }
      f32 nearestDistance = 100000.0f;
      s16 nearestIndex = -1;
      f32 ratio = 0.0f;
      for (int k = 0; k < 16; k++) {
        s16 index = farthest - 8 + k;
        if (index < 0) {
          index += 32;
        }
        if (index > 31) {
          index -= 32;
        }
        s16 next = index + 1;
        if (next > 31) {
          next = 0;
        }
        mm::Vec3 point;
        if (ScnUtil::getLine2Point(unknown360[axis][index], unknown360[axis][next], center, mouse, point)) {
          mm::Vec3 difference = point - mouse;
          f32 distance = sqrtf(difference.unknown005(difference));
          if (distance < 9.0f && (nearestIndex < 0 || distance < nearestDistance)) {
            ratio = unknown093(unknown360[axis][index], unknown360[axis][next], point);
            nearestIndex = index;
            nearestDistance = distance;
          }
        }
      }
      if (nearest > nearestDistance && nearestIndex >= 0) {
        unknown970 = (nearestIndex + ratio) * 6.2831855f * 0.03125f;
        unknown980 = mm::Vec3(0.0f, 0.0f, 0.0f);
        unknown980[axis] = 1.0f;
        isFound = true;
        if ((unknown14 & (1 << axis)) == 0) {
          nearest = nearestDistance;
          pick = axis + 1;
        }
      }
    }
    unknown960 = unknownb0.m_back->m_attrTransform._120;
    unknown960.unknown013();
    if (!(isFound || pick != 0)) {
      mm::Sphere sphere;
      mm::Vec3 origin = matrix.unknown004();
      mm::Line line;
      ScnCamUtil::getScreenPos2Line3D(line, cam, pos);
      ScnCamUtil::getSphereScreenRadius(sphere, cam, origin, unknown990);
      if (unknown094(unknown9a0, line, sphere)) {
        pick = 8;
      } else {
        pick = 0;
      }
    }
  }
  unknown18 = pick;
  unknown1c = pick;
  return pick != 0;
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
