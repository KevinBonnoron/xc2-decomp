#include "cloud/cloud_obj_sky.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_shader_man.h"
#include "cloud/cloud_texture_man.h"
#include "cloud/cloud_vertex_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"

namespace cloud {

CloudObjSky::CloudObjSky() {
  unknown4b5 = true;
  unknown20.createUniform(UNKNOWN001_UNKNOWN_8, 0);
  unknown58.createUniform(UNKNOWN001_UNKNOWN_9, 0);
  unknown90.createUniform(UNKNOWN001_UNKNOWN_14, 0);
  unknown4b8 = CloudMan::get()->unknown50->unknown38->unknown358;
  m_cGLibRenderTarget.setTextureInfo(unknown4b8, unknown4b8, GRL_SURFACE_FORMAT_R8, false, 0);
  unknown490 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown4a0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown4b0 = 1.0f;
  unknown4b4 = true;
}

CloudObjSky::~CloudObjSky() {}

void CloudObjSky::update() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown5c) {
    return;
  }
  updateParams();
  updateUniform();
}

void CloudObjSky::updateUniform() {
  unknown20.createSkyVertexUniform();
  unknown20.updateData();
  unknown58.createSkyUniform(unknown490);
  unknown58.updateData();
  unknown90.createDetailUniform(unknown4a0);
  unknown90.updateData();
}

void CloudObjSky::alphaRender() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown5c || objMan->unknown5d || objMan->unknown5e) {
    return;
  }
  renderDetailPoli();
  CloudObjMan *man = CloudMan::get()->unknown50;
  man->unknown40->unknownf90.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  renderSkyPoli();
  renderLastPoli();
}

void CloudObjSky::renderDetailPoli() {
  if (unknown4b5) {
    unknown4b5 = false;
    m_cGLibRenderTarget.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
  m_cGLibRenderTarget.setRenderTarget();
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  grlib::CGLibColorCtl::setColorBufferOn();
  grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_ALWAYS);
  CloudMan *man = CloudMan::get();
  CloudShaderMan *shaderMan = man->unknown48;
  CloudTextureMan *textureMan = man->unknown40;
  CloudVertexMan *vertexMan = man->unknown38;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_8, 0, 1, 1);
  u32 uniform = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_DET");
  u32 t3d = (shader->unknown38 + shader->unknown58)->getTextureLocation("t3d");
  u32 texNoise = (shader->unknown38 + shader->unknown58)->getTextureLocation("texNoise");
  shaderMan->setTexture(t3d, *textureMan->unknown00[1], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(texNoise, *textureMan->unknown00[2], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  unknown90.setUniformBlock(uniform);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
}

void CloudObjSky::renderLastPoli() {
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  params->unknown420->setRenderTarget(*params->unknown438);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_LEQUAL);
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  CloudMan *man = CloudMan::get();
  CloudVertexMan *vertexMan = man->unknown38;
  CloudShaderMan *shaderMan = man->unknown48;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_5);
  CloudObjReduction *reduction = objMan->unknown40;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_10, 3, 2, 1);
  u32 mdl = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
  u32 count = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT");
  u32 base = (shader->unknown38 + shader->unknown58)->getTextureLocation("base");
  shaderMan->setTexture(base, *reduction->unknownf90.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  unknown20.setUniformBlock(mdl);
  objMan->unknown40->unknown2ae8.setUniformBlock(count);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_5);
}

} // namespace cloud
