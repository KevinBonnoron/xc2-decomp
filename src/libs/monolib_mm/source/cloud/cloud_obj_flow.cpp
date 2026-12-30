#include "cloud/cloud_obj_flow.h"

#include <math.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_mat44_dbl.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_dbl.h"

namespace cloud {

f32 CloudObjFlow::FLOW_CYCLE = 1.0f;
f32 CloudObjFlow::FLOW_HALF_CYCLE = 0.5f;
f32 CloudObjFlow::FLOW_TEX_SIZE = 128.0f;

CloudObjFlow::CloudObjFlow() {
  unknown20.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_6, 1);
  unknown58.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_7, 1);
}

CloudObjFlow::~CloudObjFlow() {}

void CloudObjFlow::update() {
  calcSamplingPos();
  f32 height = CloudMan::get()->unknown50->unknown38->unknown194;
  unknown20.createFlowMdlUniform(height);
  unknown20.updateData();
  unknown58.createFlowShadow();
  unknown58.updateData();
}

// Inferred role: the point of the cloud plane the view looks at, snapped to the flow texture; a, b and c are the view rays through the bottom, the top and the center. Symbol-named.
// The step that moves a ray to the plane is written out for each of the three rays (ruling 8). As one helper for the whole step it gives 908 instructions too, but with two register pairs swapped.
// Only b and c use translate: with a as well, one register pair is swapped.
void CloudObjFlow::calcSamplingPos() {
  CloudObjMan *manager = CloudMan::get()->unknown50;
  CloudCalcParams *params = manager->unknown38;
  mm::Mat44 matrix(params->unknown50);
  // Clears y and z, then x, which is the store order of the game. A single forward loop gives 906 instructions against 908.
  for (int remaining = mm::Vec3::MAX_NUM; remaining > 0;) {
    int count = remaining > 1 ? 2 : 1;
    remaining -= count;
    for (int i = 0; i < count; ++i) {
      matrix.rows[3][remaining + i] = 0.0f;
    }
  }
  matrix.unknown009(params->unknown50, params->unknownd0);
  mm::Mat44d inverse;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      inverse.values[i * 4 + j] = matrix.rows[i][j];
    }
  }
  inverse.unknown012();

  mm::Vec3d point;
  inverse.unknown017(point, mm::Vec3d(0.0, -1.0, 1.0));
  mm::Vec3 a(point.x, point.y, point.z);
  a.unknown001();
  inverse.unknown017(point, mm::Vec3d(0.0, 1.0, 1.0));
  mm::Vec3 b(point.x, point.y, point.z);
  b.unknown001();
  mm::Vec3 c = params->unknown160;

  f32 height = (params->unknown194 > params->unknown150[1] ? params->unknown150[1] : params->unknown194) + 0.0f;
  auto translate = [](mm::Vec3 &ray, const f32 *pos) {
    ray.x += pos[0];
    ray.y += pos[1];
    ray.z += pos[2];
  };
  f32 t0 = -1.0f;
  if (fabsf(a.y) >= 0.000001f) {
    t0 = -(params->unknown150[1] - height) / a.y;
    if (t0 > 0.0f) {
      a *= t0;
      a.x += params->unknown150[0];
      a.y += params->unknown150[1];
      a.z += params->unknown150[2];
    }
  }
  f32 t1 = -1.0f;
  if (fabsf(b.y) >= 0.000001f) {
    t1 = -(params->unknown150[1] - height) / b.y;
    if (t1 > 0.0f) {
      b *= t1;
      translate(b, params->unknown150);
    }
  }
  f32 t2 = -1.0f;
  if (fabsf(c.y) >= 0.000001f) {
    t2 = -(params->unknown150[1] - height) / c.y;
    if (t2 > 0.0f) {
      c *= t2;
      translate(c, params->unknown150);
    }
  }

  if (t0 < 0.0f && t1 < 0.0f) {
    manager->unknown68 = true;
    manager->unknown5e = false;
  } else {
    manager->unknown68 = false;
    if (t0 > 0.0f) {
      if (t2 > 0.0f) {
        mm::Vec3 delta = c - a;
        f32 t = (delta.unknown005(mm::Vec3(params->unknown150[0], params->unknown150[1], params->unknown150[2]) - a)) / delta.unknown005(delta);
        params->unknown180 = a + delta * t;
      } else {
        params->unknown180 = a;
      }
      if (t1 > 0.0f) {
        manager->unknown5e = true;
      } else {
        manager->unknown5e = false;
      }
    } else {
      if (t1 > 0.0f) {
        if (t2 > 0.0f) {
          mm::Vec3 delta = c - b;
          f32 t = (delta.unknown005(mm::Vec3(params->unknown150[0], params->unknown150[1], params->unknown150[2]) - b)) / delta.unknown005(delta);
          params->unknown180 = b + delta * t;
        } else {
          params->unknown180 = b;
        }
      }
      manager->unknown5e = false;
    }
  }

  f32 step = params->unknown198 * 2.0f / FLOW_TEX_SIZE;
  params->unknown180.x = step * floorf(params->unknown180.x / step);
  params->unknown180.y = step * floorf(params->unknown180.y / step);
  params->unknown180.z = step * floorf(params->unknown180.z / step);
}

void CloudObjFlow::alphaRender() {}

void CloudObjFlow::flowRender() {}

} // namespace cloud
