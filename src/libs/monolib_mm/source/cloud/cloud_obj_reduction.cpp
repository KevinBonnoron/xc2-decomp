#include "cloud/cloud_obj_reduction.h"

#include <stdlib.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_mdl.h"
#include "cloud/cloud_obj_plane.h"
#include "cloud/cloud_shader_man.h"
#include "cloud/cloud_uniform.h"
#include "cloud/cloud_vertex_man.h"
#include "dr/dr_draw_work_info.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_state.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col4.h"

namespace cloud {

namespace {
// Inferred role: clear mask covering every target; original name unknown.
const GrlClaerMask unknown001 = static_cast<GrlClaerMask>(0xf);

// Inferred role: uniform block of the upscale shader; evidence: renderUpScale (0x71007bab20) writes
// the eight floats as this layout through getBuff(), matching the typed uniform layouts of ScreenRenderManager.
struct unknown003 {
  f32 unknown00; // Inferred role: width; original member name unknown.
  f32 unknown04; // Inferred role: height; original member name unknown.
  f32 unknown08; // Inferred role: inverse width; original member name unknown.
  f32 unknown0c; // Inferred role: inverse height; original member name unknown.
  f32 unknown10; // Inferred role: params->unknown3d0 - params->unknown3cc; original member name unknown.
  f32 unknown14; // Inferred role: params->unknown3d0 * params->unknown3cc; original member name unknown.
  f32 unknown18; // Inferred role: params->unknown3d0; original member name unknown.
  f32 unknown1c; // Inferred role: zero word; original member name unknown.
};

} // namespace

CloudObjReduction::CloudObjReduction() {
  unknown00.release();
  unknown00.setup(CloudUniform::s_nUniformBlockSize[CLOUD_UNIFORM_TYPE_UNKNOWN_15]);
  unknown38.release();
  unknown38.setup(CloudUniform::s_nUniformBlockSize[CLOUD_UNIFORM_TYPE_UNKNOWN_16]);
  unknown2b4c = -1;
  unknown2b48 = -1;
  unknown2b54 = false;
}

CloudObjReduction::~CloudObjReduction() {
  unknown2ae8.release();
  unknown2b00.release();
  unknown2b18.release();
  unknown2b30.release();
  unknownf90.release();
  unknown1720.release();
  unknown70.release();
  unknown438.release();
  unknown800.release();
  unknownbc8.release();
  unknown1358.release();
  unknown1ae8.release();
  unknown22e8.release();
  unknown00.release();
  unknown38.release();
  // 0x71007bff10: the four repeated release() calls are the inlined CGLibPixlCounter member destructors; grlib declares no destructor.
  unknown2b30.release();
  unknown2b18.release();
  unknown2b00.release();
  unknown2ae8.release();
}

u32 CloudObjReduction::s_nPixelOfs[8];

u32 CloudObjReduction::getPixelMem(u32 &size, u32 width, u32 height) {
  u32 w = width >> 2;
  u32 h = height >> 1;
  s_nPixelOfs[0] = getDepthSize(size, w, h, GRL_DEPTH_FORMAT_UNKNOWN_2);
  s_nPixelOfs[1] = getDepthSize(size, w, h, GRL_DEPTH_FORMAT_UNKNOWN_2);
  s_nPixelOfs[2] = getImgSize(size, w, h, GRL_SURFACE_FORMAT_RGBA16F, false);
  s_nPixelOfs[3] = getImgSize(size, w, h, GRL_SURFACE_FORMAT_RGBA16F, false);
  s_nPixelOfs[4] = getImgSize(size, w, h, GRL_SURFACE_FORMAT_RG16F, false);
  s_nPixelOfs[5] = getImgSize(size, w, h, GRL_SURFACE_FORMAT_RGBA16F, false);
  s_nPixelOfs[6] = getImgSize(size, w, h, GRL_SURFACE_FORMAT_RG8, false);
  s_nPixelOfs[7] = getImgSize(size, width >> 1, h, GRL_SURFACE_FORMAT_RGBA16F, false);
  return s_nPixelOfs[0];
}

u32 CloudObjReduction::getDepthSize(u32 &size, u32 width, u32 height, GrlDepthFormat format) {
  u32 pixelSize;
  u32 alignment;
  grlib::CGLibTexture::getDepthPixelSize(pixelSize, alignment, width, height, format);
  u32 aligned = (alignment - size % alignment) % alignment + size;
  size = pixelSize + aligned;
  return aligned;
}

u32 CloudObjReduction::getImgSize(u32 &size, u32 width, u32 height, GrlSurfaceFormat format, bool mipmap) {
  u32 pixelSize;
  u32 alignment;
  grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, width, height, mipmap ? grlib::CGLibTexture::getMipMapCnt(width, height) : 0, format);
  u32 aligned = (alignment - size % alignment) % alignment + size;
  size = pixelSize + aligned;
  return aligned;
}

void CloudObjReduction::imgUpdate() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 widthF = static_cast<f32>(params->unknown3b4) * params->unknown410;
  f32 heightF = static_cast<f32>(params->unknown3b8) * params->unknown414;
  s32 width = static_cast<s32>(widthF * params->unknown418);
  s32 height = static_cast<s32>(heightF * params->unknown41c);
  width += (8 - width % 8) % 8;
  height += (8 - height % 8) % 8;
  if (abs(width - unknown2b48) > 0 || abs(height - unknown2b4c) > 0) {
    unknown2b48 = width;
    unknown2b4c = height;
    unknown1ae8.setTextureInfo(width, height, GRL_DEPTH_FORMAT_UNKNOWN_2, true, s_nPixelOfs[0]);
    unknown22e8.setTextureInfo(width, height, GRL_DEPTH_FORMAT_UNKNOWN_2, true, s_nPixelOfs[1]);
    unknownf90.setTextureInfo(width, height, GRL_SURFACE_FORMAT_RGBA16F, true, s_nPixelOfs[2]);
    unknown1358.setTextureInfo(width, height, GRL_SURFACE_FORMAT_RGBA16F, true, s_nPixelOfs[2]);
    unknown70.setTextureInfo(width, height, GRL_SURFACE_FORMAT_RGBA16F, true, s_nPixelOfs[3]);
    unknown438.setTextureInfo(width, height, GRL_SURFACE_FORMAT_RG16F, true, s_nPixelOfs[4]);
    unknown800.setTextureInfo(width, height, GRL_SURFACE_FORMAT_RGBA16F, true, s_nPixelOfs[5]);
    unknownbc8.setTextureInfo(width, height, GRL_SURFACE_FORMAT_RG8, true, s_nPixelOfs[6]);
    unknown1720.setTextureInfo(width * 2, height, GRL_SURFACE_FORMAT_RGBA16F, true, s_nPixelOfs[7]);
  }
}

void CloudObjReduction::update() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *fog = params->unknown00->m_fogTbl;
  f32 *buff = static_cast<f32 *>(unknown00.getBuff());
  grlib::ShdMat44TransposeMat44(buff, params->unknown110);
  grlib::ShdF32SetF32Array(buff + 0x10, fog, 0x18);
  unknown00.grlib::CGLibDblUniformBlock::updateData();
  CloudCalcParams *params2 = CloudMan::get()->unknown50->unknown38;
  u32 redWidth = static_cast<u32>(unknown2b48);
  u32 redHeight = static_cast<u32>(unknown2b4c);
  f32 *buff2 = static_cast<f32 *>(unknown38.getBuff());
  buff2[0] = params2->unknown3d0 - params2->unknown3cc;
  buff2[1] = params2->unknown3d0 * params2->unknown3cc;
  buff2[2] = params2->unknown3d0;
  buff2[3] = 0.0f;
  grlib::CGLibRenderTarget *renderTarget = params2->unknown420;
  f32 widthRatio = static_cast<f32>(renderTarget->unknownbc) / static_cast<f32>(redWidth);
  f32 heightRatio = static_cast<f32>(renderTarget->unknownc0) / static_cast<f32>(redHeight);
  buff2[4] = -(widthRatio * 0.5f / static_cast<f32>(renderTarget->unknownbc));
  buff2[5] = -(heightRatio * 0.5f / static_cast<f32>(renderTarget->unknownc0));
  buff2[6] = 1.0f / static_cast<f32>(redWidth);
  buff2[7] = 1.0f / static_cast<f32>(redHeight);
  f32 zero = 0.0f * (1.0f / static_cast<f32>(redWidth));
  buff2[8] = zero;
  buff2[9] = zero;
  buff2[10] = zero;
  buff2[11] = 1.0f / static_cast<f32>(redWidth);
  buff2[12] = 1.0f / static_cast<f32>(redWidth);
  buff2[13] = zero;
  buff2[14] = 1.0f / static_cast<f32>(redWidth);
  buff2[15] = 1.0f / static_cast<f32>(redWidth);
  unknown2b50 = 1;
  unknown38.grlib::CGLibDblUniformBlock::updateData();
}

void CloudObjReduction::renderUpScale(grlib::CGLibRenderTarget &target) {
  f32 width = static_cast<f32>(target.unknownbc);
  f32 height = static_cast<f32>(target.unknownc0);
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::CGLibEtcUniformBlock block;
  unknown003 *buff = reinterpret_cast<unknown003 *>(block.getBuff());
  buff->unknown00 = width;
  buff->unknown04 = height;
  buff->unknown08 = 1.0f / width;
  buff->unknown0c = 1.0f / height;
  buff->unknown10 = params->unknown3d0 - params->unknown3cc;
  buff->unknown14 = params->unknown3d0 * params->unknown3cc;
  buff->unknown18 = params->unknown3d0;
  buff->unknown1c = 0.0f;
  block.updateData(0x20);
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibPolygon::setCullingOff();
  unknown1720.setRenderTarget();
  CloudMan *man = CloudMan::get();
  CloudShaderMan *shaderMan = man->unknown48;
  CloudVertexMan *vertexMan = man->unknown38;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_15, 1, 1, 1);
  u32 post = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_POST");
  block.setUniformBlock(post);
  u32 depCol = (shader->unknown38 + shader->unknown58)->getTextureLocation("depCol");
  u32 dwnDep = (shader->unknown38 + shader->unknown58)->getTextureLocation("dwnDep");
  u32 orgDep = (shader->unknown38 + shader->unknown58)->getTextureLocation("orgDep");
  shaderMan->setTexture(dwnDep, *unknown22e8.unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(orgDep, *params->unknown430->unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(depCol, *target.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
}

void CloudObjReduction::stencilRender() {
  CloudMan::get()->unknown50->unknown38->unknown428->setRenderTarget();
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthStencilControl(0, 0, GRL_COMPARE_ALWAYS, 1, GRL_COMPARE_ALWAYS, 0, 0x20, 0x20, GRL_STENCIL_REPLACE, GRL_STENCIL_KEEP, GRL_STENCIL_KEEP);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 4, 1, 1);
  u32 count1 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT1");
  u32 count2 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT2");
  u32 count3 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT3");
  u32 count4 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT4");
  unknown2ae8.setUniformBlock(count1);
  unknown2b00.setUniformBlock(count2);
  unknown2b18.setUniformBlock(count3);
  unknown2b30.setUniformBlock(count4);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  grlib::CGLibColorCtl::setColorBufferOn();
}

void CloudObjReduction::depthRender(bool) {
  unknown1ae8.clearDepth(false);
  unknown22e8.clearDepth(false);
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthControl(1, 1, GRL_COMPARE_ALWAYS);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  for (int i = 1; i < 3; i++) {
    if (i == 1) {
      unknown1ae8.setRenderTarget();
    } else {
      unknown22e8.setRenderTarget();
    }
    grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_11, i, 1, 1);
    u32 down = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_DOWN");
    u32 count1 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT1");
    u32 count2 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT2");
    u32 count3 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT3");
    u32 count4 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT4");
    u32 tex = (shader->unknown38 + shader->unknown58)->getTextureLocation("s0");
    if (i == 1) {
      shaderMan->setTexture(tex, *params->unknown428->unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
    } else {
      shaderMan->setTexture(tex, *params->unknown430->unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
    }
    unknown38.setUniformBlock(down);
    unknown2ae8.setUniformBlock(count1);
    unknown2b00.setUniformBlock(count2);
    unknown2b18.setUniformBlock(count3);
    unknown2b30.setUniformBlock(count4);
    vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  }
  grlib::CGLibColorCtl::setColorBufferOn();
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

bool CloudObjReduction::counterRender(bool renderPlane, bool renderMdl) {
  CloudMan *man = CloudMan::get();
  CloudObjMan *objMan = man->unknown50;
  objMan->unknown38->unknown428->setRenderTarget();
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_LEQUAL);
  man = CloudMan::get();
  CloudShaderMan *shaderMan = man->unknown48;
  CloudVertexMan *vertexMan = man->unknown38;
  bool skipPlane = false;
  bool planeCounter = false;
  bool secondCounter = false;
  if (renderPlane) {
    CloudObjPlane *plane = objMan->m_cloudObjPlane;
    if (plane != nullptr) {
      if (objMan->_67) {
        skipPlane = true;
      } else {
        unknown2b00.beginCounter();
        vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
        grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 2, 1, 1);
        u32 uniform = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
        plane->unknown20[0].setUniformBlock(uniform);
        vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
        unknown2b00.endCounter();
        planeCounter = true;
      }
      if (!objMan->unknown69) {
        unknown2b18.beginCounter();
        vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
        grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 2, 1, 1);
        u32 uniform = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
        plane->unknown20[1].setUniformBlock(uniform);
        vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
        unknown2b18.endCounter();
        secondCounter = true;
      }
    }
  }
  if (renderMdl) {
    unknown2b30.beginCounter();
    objMan->m_cloudObjMdl->counterRender();
    unknown2b30.endCounter();
  }
  unknown2ae8.beginCounter();
  if (skipPlane) {
    grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_ALWAYS);
    grlib::CGLibState::setViewport(grlib::LibMainStateViewPort(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f));
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
    shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 3, 1, 1);
    vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
    grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_LEQUAL);
  } else {
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
    shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 1, 1, 1);
    vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  }
  unknown2ae8.endCounter();
  if (!planeCounter) {
    unknown2b00.beginCounter();
    unknown2b00.endCounter();
  }
  if (!secondCounter) {
    unknown2b18.beginCounter();
    unknown2b18.endCounter();
  }
  if (!renderMdl) {
    unknown2b30.beginCounter();
    unknown2b30.endCounter();
  }
  grlib::CGLibColorCtl::setColorBufferOn();
  grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  return planeCounter;
}

void CloudObjReduction::skyBufferClear() { unknownf90.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001); }

void CloudObjReduction::mdlBufferClear() { unknown1358.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001); }

void CloudObjReduction::planeBufferClear() {
  unknown438.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001);
  unknown800.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001);
  unknownbc8.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001);
}

} // namespace cloud
