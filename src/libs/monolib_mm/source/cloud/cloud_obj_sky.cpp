#include "cloud/cloud_obj_sky.h"

#include <math.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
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
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace cloud {

CloudObjSky::CloudObjSky() {
  unknown4b5 = true;
  unknown20.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_8, 0);
  unknown58.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_9, 0);
  unknown90.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_14, 0);
  unknown4b8 = CloudMan::get()->unknown50->unknown38->unknown358;
  m_cGLibRenderTarget.setTextureInfo(unknown4b8, unknown4b8, GRL_SURFACE_FORMAT_UNKNOWN_1, false, 0);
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

void CloudObjSky::updateParams() {
  CloudMan *man = CloudMan::get();
  CloudCalcParams *params = man->unknown50->unknown38;
  f32 speed = man->unknown60 * man->_64;
  f32 x = speed * (params->unknown338 * params->unknown190);
  f32 y = speed * (params->unknown190 * params->unknown33c);
  f32 diagonal = sqrtf(2.0f);
  mm::Vec3 dir(cosf(params->unknown314 * mm::DEG_TO_RAD) * diagonal, 1.0f, sinf(params->unknown314 * mm::DEG_TO_RAD) * diagonal);
  dir.unknown001();
  unknown490 += mm::Vec3(x * dir.x, y * dir.y, x * dir.z) * (params->unknown344 * params->unknown344);
  f32 offset = speed * (params->unknown190 * 0.5f) * 0.01f;
  unknown4a0.x += params->unknown320 * offset;
  unknown4a0.y += params->unknown324 * offset;
  unknown4a0.z += params->unknown328 * offset;
  if (unknown4b4) {
    unknown4b0 = params->unknown334;
    unknown4b4 = false;
  } else if (unknown4b0 != params->unknown334) {
    f32 delta = (unknown4b0 - params->unknown334) * 0.5f;
    unknown4a0.x += delta;
    unknown4a0.y += delta;
    unknown4b0 = params->unknown334;
  }
  unknown4a0.x = fmodf(unknown4a0.x, 256.0f);
  unknown4a0.y = fmodf(unknown4a0.y, 256.0f);
  if (unknown4a0.z >= 4352.0f) {
    unknown4a0.z -= 4352.0f;
  } else if (unknown4a0.z <= -4352.0f) {
    unknown4a0.z += 4352.0f;
  }
  unknown490.x = fmodf(unknown490.x, 256.0f);
  unknown490.y = fmodf(unknown490.y, 256.0f);
  if (unknown490.z >= 4352.0f) {
    unknown490.z -= 4352.0f;
  } else if (unknown490.z <= -4352.0f) {
    unknown490.z += 4352.0f;
  }
  s32 size = params->unknown358;
  if (size != unknown4b8) {
    unknown4b8 = size;
    m_cGLibRenderTarget.setTextureInfo(size, size, GRL_SURFACE_FORMAT_UNKNOWN_1, false, 0);
    unknown4b5 = true;
  }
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
  man->unknown40->skyBufferClear();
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
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibColorCtl::setColorBufferOn();
  grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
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

void CloudObjSky::renderSkyPoli() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
  params->setSkyReductionTarget();
  grlib::CGLibPolygon::setCullingOff();
  CloudMan *man = CloudMan::get();
  CloudVertexMan *vertexMan = man->unknown38;
  CloudShaderMan *shaderMan = man->unknown48;
  CloudTextureMan *textureMan = man->unknown40;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_5);
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_6, params->unknown35c, 2, 1);
  u32 col, mdl, fog, count;
  CloudShaderMan::unknown002(shader, col, mdl, fog, count);
  u32 noiseTex = shader->unknown005()->getTextureLocation("noisetex");
  u32 texNoise = shader->unknown005()->getTextureLocation("texNoise");
  u32 detail = shader->unknown005()->getTextureLocation("detail");
  shaderMan->setTexture(noiseTex, *textureMan->unknown00[1], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(texNoise, *textureMan->unknown00[2], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(detail, *m_cGLibRenderTarget.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  unknown20.setUniformBlock(mdl);
  unknown58.setUniformBlock(col);
  params->unknown460.setUniformBlock(fog);
  CloudMan::get()->unknown50->unknown40->unknown2ae8.setUniformBlock(count);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_5);
}

void CloudObjSky::renderLastPoli() {
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  params->unknown420->setRenderTarget(*params->unknown438);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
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
