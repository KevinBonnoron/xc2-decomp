#include "cloud/cloud_obj_mdl.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_parts.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_shader_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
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
  unknownA0.unknown001();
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
  CloudMan::get()->unknown50->unknown61 = true;
  unknown30.createMdlColUniform();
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

void CloudObjMdl::renderLastPoli() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  params->beginTile(CLD_TILE_TYPE_UNKNOWN_2);
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  params->unknown420->setRenderTarget(*params->unknown438);
  grlib::CGLibPolygon::setCullingBack();
  grlib::CGLibDepthCtl::setDepthStencilControl(1, 0, GRL_COMPARE_LEQUAL, 1, GRL_COMPARE_NOTEQUAL, 0x20, 0x20, 0x20, GRL_STENCIL_REPLACE, GRL_STENCIL_KEEP, GRL_STENCIL_KEEP);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudObjReduction *reduction = objMan->unknown40;
  grlib::CGLibRenderTarget *target = objMan->unknown67 ? &reduction->unknown1358 : &reduction->unknown1720;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_10, 1, 2, 1);
  u32 mdlOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
  u32 colOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COL");
  u32 countOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT");
  u32 baseLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("base");
  u32 dwnDepLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("dwnDep");
  u32 orgDepLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("orgDep");
  shaderMan->setTexture(baseLoc, *target->unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  shaderMan->setTexture(dwnDepLoc, *params->unknown430->unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(orgDepLoc, *params->unknown428->unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  unknown68.setUniformBlock(mdlOfs);
  reduction->unknown2b30.setUniformBlock(countOfs);
  for (CloudMdlParts *part = m_cloudMdlListMan.unknown00; part != nullptr; part = part->unknownc0) {
    if (part->isDisp()) {
      part->unknown30.setUniformBlock(colOfs);
      part->bindVertex();
      part->render();
    }
  }
  params->endTile(CLD_TILE_TYPE_UNKNOWN_2);
}

void CloudObjMdl::renderRedOffPoli() {}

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
