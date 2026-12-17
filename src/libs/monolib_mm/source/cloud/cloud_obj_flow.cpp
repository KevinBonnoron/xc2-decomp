#include "cloud/cloud_obj_flow.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "dr/dr_draw_work_info.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_mat44.h"

namespace cloud {

f32 CloudObjFlow::FLOW_CYCLE = 1.0f;
f32 CloudObjFlow::FLOW_HALF_CYCLE = 0.5f;
f32 CloudObjFlow::FLOW_TEX_SIZE = 32.0f;

CloudObjFlow::CloudObjFlow() {
  unknown20.createUniform(UNKNOWN001_UNKNOWN_6, 1);
  unknown58.createUniform(UNKNOWN001_UNKNOWN_7, 1);
}

CloudObjFlow::~CloudObjFlow() {}

void CloudObjFlow::update() {
  calcSamplingPos();
  f32 height = CloudMan::get()->unknown50->unknown38->unknown194;
  f32 *buff = static_cast<f32 *>(unknown20.getBuff());
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::ShdMat44TransposeMat44(buff, params->unknown50);
  grlib::ShdMat44TransposeMat44(buff + 0x10, params->unknown00->m_shadowMatrix[0]);
  grlib::ShdMat44TransposeMat44(buff + 0x20, params->unknown00->m_shadowMatrix[1]);
  grlib::ShdMat44TransposeMat44(buff + 0x30, params->unknown00->m_shadowMatrix[2]);
  buff[0x40] = height;
  buff[0x41] = 0.0f;
  buff[0x42] = 0.0f;
  buff[0x43] = height;
  buff[0x44] = params->unknown198;
  buff[0x45] = 1.0f;
  buff[0x46] = params->unknown198;
  buff[0x47] = 0.0f;
  buff[0x48] = params->unknown180;
  buff[0x49] = 0.0f;
  buff[0x4a] = params->unknown188;
  buff[0x4b] = 0.0f;
  unknown20.updateData();
  f32 *shadowBuff = static_cast<f32 *>(unknown58.getBuff());
  CloudCalcParams *shadowParams = CloudMan::get()->unknown50->unknown38;
  shadowBuff[0] = shadowParams->unknown00->m_shadowOfs[0];
  shadowBuff[1] = shadowParams->unknown00->m_shadowOfs[1];
  shadowBuff[2] = shadowParams->unknown00->m_shadowOfs[2];
  shadowBuff[3] = 0.0f;
  shadowBuff[4] = shadowParams->unknown170;
  shadowBuff[5] = 1.0f - shadowParams->unknown170;
  shadowBuff[6] = 0.0f;
  shadowBuff[7] = 0.0f;
  unknown58.updateData();
}

void CloudObjFlow::alphaRender() {}

void CloudObjFlow::flowRender() {}

} // namespace cloud
