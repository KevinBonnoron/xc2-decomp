#pragma once
#include "dr/dr_res_list_head.h"
#include "types.h"

namespace ml {

class DrCalcStmListObj;
class DrShdMdoDecShdObj;
struct MdsMatTechnique;

class DrShdMdoMan {
public:
  DrShdMdoMan();
  ~DrShdMdoMan();
  void update();
  DrShdMdoDecShdObj *createShaderObj(const u8 *data, const u8 *vertexData, const MdsMatTechnique *technique);
  DrShdMdoDecShdObj *createShaderObj(DrCalcStmListObj *list, const u8 *vertexData, const MdsMatTechnique *technique);
  void releaseShaderObj(DrShdMdoDecShdObj *obj);

  unknown198<DrShdMdoDecShdObj> unknown00; // Inferred role: shader objects; original member name unknown.
};

} // namespace ml
