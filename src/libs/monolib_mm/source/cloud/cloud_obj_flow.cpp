#include "cloud/cloud_obj_flow.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"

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

void CloudObjFlow::alphaRender() {}

void CloudObjFlow::flowRender() {}

} // namespace cloud
