#include "cloud/cloud_obj_plane.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"

namespace cloud {

f32 CloudObjPlane::FLOW_CYCLE = 1.0f;
f32 CloudObjPlane::FLOW_HALF_CYCLE = 0.5f;

CloudObjPlane::~CloudObjPlane() {}

void CloudObjPlane::update() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown59) {
    return;
  }
  updateSide();
  updateParams();
  if (objMan->unknown68 && objMan->unknown69) {
    return;
  }
  updateUniform();
}

void CloudObjPlane::alphaRender() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown59) {
    return;
  }
  if (objMan->unknown5b) {
    return;
  }
  if (objMan->unknown68 && objMan->unknown69) {
    return;
  }
  renderPlaneDef();
}

} // namespace cloud
