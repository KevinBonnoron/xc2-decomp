#include "cloud/cloud_obj_mdl.h"

#include <math.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_parts.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_shader_man.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_shader.h"

namespace cloud {

CloudObjMdl::CloudObjMdl() {
  unknown30.createUniform(UNKNOWN001_UNKNOWN_11, 0);
  unknown68.createUniform(UNKNOWN001_UNKNOWN_12, 0);
  unknownA0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknownB0 = 1.0f;
  unknownB4 = 2.0f;
}

CloudObjMdl::~CloudObjMdl() { m_cloudMdlListMan.releaseAll(); }

void CloudObjMdl::update() {
  updateParams();
  updateUniform();
}

void CloudObjMdl::updateParams() {
  CloudMan *man = CloudMan::get();
  CloudCalcParams *params = man->unknown50->unknown38;
  f32 speed = man->unknown60 * man->_64;
  f32 x = speed * (params->unknown378 * params->unknown190);
  f32 y = speed * (params->unknown190 * params->unknown37c);
  unknownA0 = mm::Vec3(1.0f, 1.0f, 1.0f);
  unknownA0 *= 1.0f / sqrtf(3.0f);
  unknownA0.x *= x;
  unknownA0.y *= y;
  unknownA0.z *= x;
  unknownA0 *= 0.1f;
  m_cloudMdlListMan.update();
  m_cloudMdlListMan.calcZSort();
}

// Hands the model position to every visible part, then fills the model uniform block with the model
// colour, the sky colour and the three light colours; nothing is uploaded when no part is visible.
void CloudObjMdl::updateUniform() {
  bool disp = false;
  for (CloudMdlParts *part = m_cloudMdlListMan.unknown00; part != nullptr; part = part->unknownc0) {
    if (part->isDisp()) {
      part->createUniform(unknownA0);
      disp = true;
    }
  }
  if (!disp) {
    return;
  }
  CloudMan *man = CloudMan::get();
  man->unknown50->unknown61 = true;
  CloudCalcParams *params = man->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(unknown30.getBuff());
  buff[0] = params->unknown360;
  buff[1] = params->unknown364;
  buff[2] = params->unknown368;
  buff[3] = 1.0f;
  buff[4] = params->unknown36c;
  buff[5] = params->unknown370;
  buff[6] = params->unknown374;
  buff[7] = 1.0f;
  buff[8] = params->unknown150;
  buff[9] = params->unknown154;
  buff[0xa] = params->unknown158;
  buff[0xb] = 0.0f;
  buff[0xc] = params->unknown3e0;
  buff[0xd] = params->unknown3e4;
  buff[0xe] = params->unknown3e8;
  buff[0xf] = 0.0f;
  buff[0x10] = params->unknown3ec;
  buff[0x11] = params->unknown3f0;
  buff[0x12] = params->unknown3f4;
  buff[0x13] = 0.0f;
  buff[0x14] = params->unknown400;
  buff[0x15] = params->unknown404;
  buff[0x16] = params->unknown408;
  buff[0x17] = 0.0f;
  unknown30.updateData();
  unknown68.createMdlPosUniform();
  unknown68.updateData();
}

void CloudObjMdl::renderMdl() {
  if (m_cloudMdlListMan.unknown00 == nullptr) {
    return;
  }
  if (CloudMan::get()->unknown50->unknown63) {
    return;
  }
  renderBaseMdlPoli();
  renderLastPoli();
}

void CloudObjMdl::renderRedOffPoli() {}

// Draws the last model pass: the model tile and render state, the last-model shader with its colour and
// two depth textures, then every visible part.

void CloudObjMdl::alphaRender() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown61) {
    return;
  }
  if (objMan->unknown62) {
    return;
  }
  if (m_cloudMdlListMan.unknown00 == nullptr) {
    return;
  }
  objMan->unknown40->mdlBufferClear();
  renderBaseMdlPoli();
}

void CloudObjMdl::alphaRenderSec() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown61) {
    return;
  }
  if (objMan->unknown62) {
    return;
  }
  if (m_cloudMdlListMan.unknown00 == nullptr) {
    return;
  }
  renderLastPoli();
}

void CloudObjMdl::counterRender() {
  grlib::CGLibPolygon::setCullingBack();
  grlib::CGLibDecShader *shader = CloudMan::get()->unknown48->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 5, 1, 1);
  u32 offset = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
  unknown68.setUniformBlock(offset);
  for (CloudMdlParts *part = m_cloudMdlListMan.unknown00; part != nullptr; part = part->unknownc0) {
    if (part->isDisp()) {
      part->bindVertex();
      part->render();
    }
  }
}

} // namespace cloud
