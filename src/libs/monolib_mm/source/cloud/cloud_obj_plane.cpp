#include "cloud/cloud_obj_plane.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_shader_man.h"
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
#include "mm_math/mm_col4.h"

namespace cloud {

f32 CloudObjPlane::FLOW_CYCLE = 1.0f;
f32 CloudObjPlane::FLOW_HALF_CYCLE = 0.5f;

CloudObjPlane::CloudObjPlane() {
  // The CloudUniformType enumerators for block types 0, 1 and 17 are not named in cloud_uniform.h.
  unknown100.createUniform(static_cast<CloudUniformType>(17), 1);
  unknown138.createUniform(static_cast<CloudUniformType>(17), 1);
  unknown20[0].createUniform(static_cast<CloudUniformType>(0), 1);
  unknown90[0].createUniform(static_cast<CloudUniformType>(1), 1);
  unknown170 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown190 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1b0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1d0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1f0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  for (u32 i = 0; i < 4; i++) {
    unknown224[i][0] = 1.0f;
  }
  unknown20[1].createUniform(static_cast<CloudUniformType>(0), 1);
  unknown90[1].createUniform(static_cast<CloudUniformType>(1), 1);
  unknown180 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1a0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1c0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1e0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown200 = mm::Vec3(0.0f, 0.0f, 0.0f);
  for (u32 i = 0; i < 4; i++) {
    unknown224[i][1] = 1.0f;
  }
  unknown210 = 0.0f;
  unknown214 = 0.5f;
  unknown220 = 0;
  unknown21c = 0.0f;
  unknown248 = 0.0f;
  unknown218 = true;
}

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

void CloudObjPlane::renderFog(u32 index) {
  CloudMan *man = CloudMan::get();
  CloudShaderMan *shaderMan = man->unknown48;
  CloudVertexMan *vertexMan = man->unknown38;
  CloudObjMan *objMan = man->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  CloudObjReduction *reduction = objMan->unknown40;
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_LEQUAL);
  grlib::CGLibPolygon::setCullingOff();
  vertexMan->bindVertexList(static_cast<CloudVertexType>(8));
  reduction->unknown70.setRenderTarget(*reduction->unknown1ae8.unknown120);
  grlib::CGLibDecShader *shader = shaderMan->setShader(static_cast<CloudShaderType>(9), 1, 1, 1);
  u32 mdl = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
  u32 fog = (shader->unknown58 + shader->unknown38)->getUniformBlockOfs("U_FOG");
  u32 count = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT");
  u32 col = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COL");
  unknown20[index].setUniformBlock(mdl);
  params->unknown460.setUniformBlock(fog);
  if (index == 0) {
    if (objMan->_67) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
    } else {
      objMan->unknown40->unknown2b00.setUniformBlock(count);
    }
  } else {
    objMan->unknown40->unknown2b18.setUniformBlock(count);
  }
  unknown90[index].setUniformBlock(col);
  vertexMan->renderIndexList(static_cast<CloudVertexType>(8));
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

void CloudObjPlane::renderLastPoli(u32 index) {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  grlib::CGLibColorCtl::setColorChannelMask(1, 1, 1, 0);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  grlib::CGLibPolygon::setCullingOff();
  if (index == 0 && objMan->_67 && unknown21c == 0.0f) {
    grlib::CGLibDepthCtl::setDepthStencilControl(1, 1, GRL_COMPARE_LEQUAL, 1, GRL_COMPARE_NOTEQUAL, 0x20, 0x20, 0x20, GRL_STENCIL_REPLACE, GRL_STENCIL_KEEP, GRL_STENCIL_KEEP);
  } else {
    grlib::CGLibDepthCtl::setDepthStencilControl(1, 1, GRL_COMPARE_LEQUAL, 1, GRL_COMPARE_NOTEQUAL, 0x20, 0x20, 0x20, GRL_STENCIL_REPLACE, GRL_STENCIL_KEEP, GRL_STENCIL_KEEP);
  }
  if (index == 1) {
    params->unknown420->setRenderTarget(*params->unknown438, *params->unknown440, *params->unknown458);
  } else {
    params->unknown420->setRenderTarget(*params->unknown438, *params->unknown440);
  }
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  grlib::CGLibDecShader *shader = shaderMan->setShader(static_cast<CloudShaderType>(10), index == 0 ? 2 : 4, 1, 1);
  u32 mdl = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
  u32 col = (shader->unknown58 + shader->unknown38)->getUniformBlockOfs("U_COL");
  u32 count = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT");
  u32 base = (shader->unknown58 + shader->unknown38)->getTextureLocation("base");
  u32 dept = (shader->unknown38 + shader->unknown58)->getTextureLocation("dept");
  u32 zmdl = (shader->unknown58 + shader->unknown38)->getTextureLocation("zmdl");
  u32 maskTex = (shader->unknown38 + shader->unknown58)->getTextureLocation("maskTex");
  shaderMan->setTexture(base, *reduction->unknown70.unknown70, static_cast<CloudSamplerType>(2));
  shaderMan->setTexture(zmdl, *reduction->unknown438.unknown70, static_cast<CloudSamplerType>(2));
  shaderMan->setTexture(maskTex, *reduction->unknownbc8.unknown70, static_cast<CloudSamplerType>(2));
  shaderMan->setTexture(dept, *params->unknown440->unknown70, static_cast<CloudSamplerType>(1));
  unknown20[index].setUniformBlock(mdl);
  unknown90[index].setUniformBlock(col);
  if (index == 0) {
    if (objMan->_67) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
      vertexMan->bindVertexList(static_cast<CloudVertexType>(3));
      vertexMan->renderIndexList(static_cast<CloudVertexType>(3));
    } else {
      objMan->unknown40->unknown2b00.setUniformBlock(count);
      vertexMan->bindVertexList(static_cast<CloudVertexType>(1));
      vertexMan->renderIndexList(static_cast<CloudVertexType>(1));
    }
  } else {
    if (unknown244) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
      vertexMan->bindVertexList(static_cast<CloudVertexType>(3));
      vertexMan->renderIndexList(static_cast<CloudVertexType>(3));
    } else {
      objMan->unknown40->unknown2b18.setUniformBlock(count);
      vertexMan->bindVertexList(static_cast<CloudVertexType>(1));
      vertexMan->renderIndexList(static_cast<CloudVertexType>(1));
    }
  }
  grlib::CGLibColorCtl::setColorChannelMask(1, 1, 1, 1);
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

void CloudObjPlane::renderPlaneDef() {
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  reduction->unknown438.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  reduction->unknown800.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  reduction->unknownbc8.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  u32 index[2];
  int count = 1;
  if (!objMan->unknown68) {
    if (!objMan->unknown69) {
      index[0] = 1;
      index[1] = 0;
      count = 2;
    } else {
      index[0] = 0;
      index[1] = 1;
    }
  } else {
    index[0] = 1;
    index[1] = 0;
  }
  for (int i = 0; i < count; i++) {
    u32 side = index[i];
    renderPlanePoli(side);
    renderBlur(side);
    renderDepth(side);
  }
}

} // namespace cloud
