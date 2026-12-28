#include "cloud/cloud_obj_mdl.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_parts.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_shader_man.h"
#include "cloud/cloud_texture_man.h"
#include "cloud/cloud_vertex_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_state.h"
#include "grlib/cglib_vtx_fetch.h"

namespace cloud {

CloudObjMdl::CloudObjMdl() {
  unknown30.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_11, 0);
  unknown68.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_12, 0);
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

void CloudObjMdl::renderBaseMdlPoli() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  CloudObjReduction *reduction = objMan->unknown40;
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
  grlib::CGLibColorCtl::setMrtBlend(1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibColorCtl::setMrtBlendControl(
      grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1);
  CloudObjReduction *targetReduction = CloudMan::get()->unknown50->unknown40;
  grlib::LibMainStateViewPort viewPort(0.0f, 0.0f, static_cast<f32>(targetReduction->unknown1358.unknownbc), static_cast<f32>(targetReduction->unknown1358.unknownc0), 0.0f, 1.0f);
  grlib::CGLibState::setViewport(viewPort);
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(targetReduction->unknown1358, grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*targetReduction->unknown22e8.unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
  grlib::CGLibPolygon::setCullingBack();
  CloudMan *man = CloudMan::get();
  CloudTextureMan *textureMan = man->unknown40;
  CloudShaderMan *shaderMan = man->unknown48;
  objMan = man->unknown50;
  bool planeOn = false;
  if (objMan->unknown59 && !objMan->unknown5b) {
    planeOn = !objMan->unknown68;
  }
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_7, 1, 1, 1);
  u32 renderMode = shader->getDeclarationOfs("RENDER_MODE");
  u32 noiseMode = shader->getDeclarationOfs("NOISE_MODE");
  u32 planMode = shader->getDeclarationOfs("PLAN_MODE");
  if (planeOn) {
    shader->setDeclarationIdx(planMode, 2);
  } else {
    shader->setDeclarationIdx(planMode, 1);
  }
  u32 fetch = CloudShaderMan::s_reShdFtxTbl[CLOUD_SHADER_TYPE_UNKNOWN_7];
  u32 colOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COL");
  u32 mdlOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
  u32 fogOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_FOG");
  u32 posOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_POS");
  u32 countOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT");
  u32 t3dLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("t3d");
  u32 texNoiseLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("texNoise");
  u32 defDepLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("defDep");
  shaderMan->setTexture(t3dLoc, *textureMan->unknown00[0], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(texNoiseLoc, *textureMan->unknown00[2], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(defDepLoc, *reduction->unknown22e8.unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  if (planeOn) {
    u32 planeDepthLoc = (shader->unknown38 + shader->unknown58)->getTextureLocation("planeDepth");
    shaderMan->setTexture(planeDepthLoc, *reduction->unknown438.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  }
  unknown30.setUniformBlock(colOfs);
  unknown68.setUniformBlock(posOfs);
  params->unknown460.setUniformBlock(fogOfs);
  reduction->unknown2b30.setUniformBlock(countOfs);
  u32 lastB8 = -1;
  u32 lastB4 = -1;
  for (CloudMdlParts *part = m_cloudMdlListMan.unknown00; part != nullptr; part = part->unknownc0) {
    if (!part->isDisp()) {
      continue;
    }
    u32 b8 = part->unknownb8;
    u32 b4 = part->unknownb4;
    if (b8 != lastB8 || b4 != lastB4) {
      shader->setDeclarationIdx(renderMode, b8);
      shader->setDeclarationIdx(noiseMode, b4);
      grlib::CGLibCtlShader::setShader(*shader, shaderMan->unknown68[fetch]);
      lastB4 = b4;
      lastB8 = b8;
    }
    part->bindVertex();
    part->unknown30.setUniformBlock(mdlOfs);
    part->render();
  }
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
  CloudObjReduction *endReduction = CloudMan::get()->unknown50->unknown40;
  endReduction->unknown70.setRenderTarget(endReduction->unknown1358);
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
  CloudMan *finalMan = CloudMan::get();
  CloudVertexMan *vertexMan = finalMan->unknown38;
  CloudShaderMan *finalShaderMan = finalMan->unknown48;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  grlib::CGLibDecShader *finalShader = finalShaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_11, 3, 1, 1);
  u32 count1Ofs = (finalShader->unknown38 + finalShader->unknown58)->getUniformBlockOfs("U_COUNT1");
  u32 s0Loc = (finalShader->unknown38 + finalShader->unknown58)->getTextureLocation("s0");
  u32 s1Loc = (finalShader->unknown38 + finalShader->unknown58)->getTextureLocation("s1");
  u32 ztexLoc = (finalShader->unknown38 + finalShader->unknown58)->getTextureLocation("ztex");
  u32 chkdLoc = (finalShader->unknown38 + finalShader->unknown58)->getTextureLocation("chkd");
  finalShaderMan->setTexture(s0Loc, *endReduction->unknown70.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  finalShaderMan->setTexture(s1Loc, *endReduction->unknown1358.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  finalShaderMan->setTexture(ztexLoc, *endReduction->unknown22e8.unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  finalShaderMan->setTexture(chkdLoc, *endReduction->unknown438.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  endReduction->unknown2b30.setUniformBlock(count1Ofs);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
  CloudObjReduction *upReduction = CloudMan::get()->unknown50->unknown40;
  upReduction->renderUpScale(upReduction->unknown1358);
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

void CloudObjMdl::renderLastPoli() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  params->beginTile(CLD_TILE_TYPE_UNKNOWN_2);
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  params->unknown420->setRenderTarget(*params->unknown438);
  grlib::CGLibPolygon::setCullingBack();
  grlib::CGLibDepthCtl::setDepthStencilControl(1, 0, GRL_COMPARE_UNKNOWN_3, 1, GRL_COMPARE_UNKNOWN_5, 0x20, 0x20, 0x20, GRL_STENCIL_UNKNOWN_3, GRL_STENCIL_UNKNOWN_1, GRL_STENCIL_UNKNOWN_1);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudObjReduction *reduction = objMan->unknown40;
  grlib::CGLibRenderTarget *target = objMan->unknown67 ? &reduction->unknown1358 : &reduction->unknown1720;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_10, 1, 2, 1);
  u32 mdlOfs = shader->unknown005()->getUniformBlockOfs("U_MDL");
  u32 colOfs = shader->unknown005()->getUniformBlockOfs("U_COL");
  u32 countOfs = shader->unknown005()->getUniformBlockOfs("U_COUNT");
  u32 baseLoc = shader->unknown005()->getTextureLocation("base");
  u32 dwnDepLoc = shader->unknown005()->getTextureLocation("dwnDep");
  u32 orgDepLoc = shader->unknown005()->getTextureLocation("orgDep");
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
