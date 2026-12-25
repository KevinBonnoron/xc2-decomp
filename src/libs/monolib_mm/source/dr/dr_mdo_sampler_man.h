#pragma once
#include <stddef.h>

#include "dr/dr_res_list_head.h"
#include "types.h"

namespace ml {

class DrMan;
class DrResMdoSampler;

class DrMdoSamplerMan {
public:
  DrMdoSamplerMan(DrMan *drMan);
  ~DrMdoSamplerMan();
  void begin();
  DrResMdoSampler *createSamplerObj(const u8 *data);
  DrResMdoSampler *createSamplerSeamObj(const u8 *data);
  void releaseSamplerObj(DrResMdoSampler *sampler);
  void releaseSamplerSeamObj(DrResMdoSampler *sampler);

  unknown198<DrResMdoSampler> unknown00; // Inferred role: samplers; original member name unknown.
  DrMan *m_drMan;                        // Inferred role: dr man; original member name unknown.
};
static_assert(offsetof(DrMdoSamplerMan, m_drMan) == 0x10, "");

} // namespace ml
