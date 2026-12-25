#include "dr/dr_mdo_sampler_man.h"

#include "dr/dr_man.h"
#include "dr/dr_pixl_mdl_sampler.h"
#include "dr/dr_res_list_head.h"
#include "dr/dr_res_mdo_sampler.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrMdoSamplerMan::DrMdoSamplerMan(DrMan *drMan) : unknown00(), m_drMan(drMan) {}

DrMdoSamplerMan::~DrMdoSamplerMan() { unknown00.unknown005(); }

void DrMdoSamplerMan::begin() {
  if (DrMan::get()->m_drPixlMdlSampler->update()) {
    for (DrResMdoSampler *sampler = unknown00.unknown00; sampler != nullptr; sampler = sampler->unknown08) {
      sampler->setup();
    }
  }
}

DrResMdoSampler *DrMdoSamplerMan::createSamplerObj(const u8 *data) {
  DrResMdoSampler *sampler = unknown103(unknown00.unknown00, data);
  if (sampler != nullptr) {
    return sampler;
  }
  sampler = new (m_drMan->unknown10) DrResMdoSampler(data);
  if (sampler != nullptr) {
    unknown00.unknown004(sampler);
  }
  return sampler;
}

DrResMdoSampler *DrMdoSamplerMan::createSamplerSeamObj(const u8 *data) {
  DrResMdoSampler *sampler = new (m_drMan->unknown10) DrResMdoSampler(data);
  if (sampler != nullptr) {
    unknown00.unknown004(sampler);
  }
  return sampler;
}

void DrMdoSamplerMan::releaseSamplerObj(DrResMdoSampler *sampler) {
  int count = sampler->unknown18 - 1;
  if (sampler->unknown18 < 1) {
    count = 0;
  }
  sampler->unknown18 = count;
  if (count > 0) {
    return;
  }
  unknown00.unknown001(sampler);
  delete sampler;
}

void DrMdoSamplerMan::releaseSamplerSeamObj(DrResMdoSampler *sampler) {
  unknown00.unknown001(sampler);
  delete sampler;
}

} // namespace ml
