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
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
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
#include "mm_math/mm_col4.h"

namespace cloud {

namespace {
// Inferred role: clear mask covering every target; original name unknown.
const GrlClaerMask unknown001 = static_cast<GrlClaerMask>(0xf);

// Layout view of the CloudCalcParams members hidden by opaque padding in cloud_calc_params.h.
// Offsets come from CloudCalcParams::apply (0x71007b6e3c-0x71007b6e48), CloudObjReduction::imgUpdate
// (0x71007b9150-0x71007b916c) and CloudObjReduction::depthRender (0x71007b0a68-0x71007b0a78).
struct unknown004 {
  u8 _00[0x3b4];
  u32 unknown3b4;
  u32 unknown3b8;
  u8 _3bc[0x410 - 0x3bc];
  f32 unknown410;
  f32 unknown414;
  f32 unknown418;
  f32 unknown41c;
  u8 _420[0x428 - 0x420];
  grlib::CGLibDepthTarget *unknown428;
  grlib::CGLibDepthTarget *unknown430;
};

static_assert(offsetof(unknown004, unknown3b4) == 0x3b4, "");
static_assert(offsetof(unknown004, unknown3b8) == 0x3b8, "");
static_assert(offsetof(unknown004, unknown410) == 0x410, "");
static_assert(offsetof(unknown004, unknown414) == 0x414, "");
static_assert(offsetof(unknown004, unknown418) == 0x418, "");
static_assert(offsetof(unknown004, unknown41c) == 0x41c, "");
static_assert(offsetof(unknown004, unknown428) == 0x428, "");
static_assert(offsetof(unknown004, unknown430) == 0x430, "");

inline unknown004 *unknown005(CloudCalcParams *params) { return reinterpret_cast<unknown004 *>(params); }
} // namespace

CloudObjReduction::CloudObjReduction() {
  unknown00.release();
  unknown00.setup(CloudUniform::s_nUniformBlockSize[UNKNOWN001_UNKNOWN_15]);
  unknown38.release();
  unknown38.setup(CloudUniform::s_nUniformBlockSize[UNKNOWN001_UNKNOWN_16]);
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
  unknown2b30.release();
  unknown2b18.release();
  unknown2b00.release();
  unknown2ae8.release();
}

u32 CloudObjReduction::s_nPixelOfs[8];

// The game unrolls the eight allocation-size updates; keep the exact expansion to preserve codegen.
#define ADD_ALIGNED_PIXEL_SIZE(index)                                                                                                                                                                  \
  do {                                                                                                                                                                                                 \
    u32 padding = (alignment - size % alignment) % alignment;                                                                                                                                          \
    u32 aligned = padding + size;                                                                                                                                                                      \
    size = pixelSize + aligned;                                                                                                                                                                        \
    s_nPixelOfs[index] = aligned;                                                                                                                                                                      \
  } while (0)
#define FILL_PIXEL_OFS()                                                                                                                                                                               \
  do {                                                                                                                                                                                                 \
    grlib::CGLibTexture::getDepthPixelSize(pixelSize, alignment, w, h, GRL_DEPTH_FORMAT_UNKNOWN_2);                                                                                                    \
    ADD_ALIGNED_PIXEL_SIZE(0);                                                                                                                                                                         \
    grlib::CGLibTexture::getDepthPixelSize(pixelSize, alignment, w, h, GRL_DEPTH_FORMAT_UNKNOWN_2);                                                                                                    \
    ADD_ALIGNED_PIXEL_SIZE(1);                                                                                                                                                                         \
    grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, w, h, 0, GRL_SURFACE_FORMAT_RGBA16F);                                                                                                   \
    ADD_ALIGNED_PIXEL_SIZE(2);                                                                                                                                                                         \
    grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, w, h, 0, GRL_SURFACE_FORMAT_RGBA16F);                                                                                                   \
    ADD_ALIGNED_PIXEL_SIZE(3);                                                                                                                                                                         \
    grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, w, h, 0, GRL_SURFACE_FORMAT_RG16F);                                                                                                     \
    ADD_ALIGNED_PIXEL_SIZE(4);                                                                                                                                                                         \
    grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, w, h, 0, GRL_SURFACE_FORMAT_RGBA16F);                                                                                                   \
    ADD_ALIGNED_PIXEL_SIZE(5);                                                                                                                                                                         \
    grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, w, h, 0, GRL_SURFACE_FORMAT_RG8);                                                                                                       \
    ADD_ALIGNED_PIXEL_SIZE(6);                                                                                                                                                                         \
    grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, width >> 1, h, 0, GRL_SURFACE_FORMAT_RGBA16F);                                                                                          \
    ADD_ALIGNED_PIXEL_SIZE(7);                                                                                                                                                                         \
  } while (0)

u32 CloudObjReduction::getPixelMem(u32 &size, u32 width, u32 height) {
  u32 w = width >> 2;
  u32 h = height >> 1;
  u32 pixelSize;
  u32 alignment;
  FILL_PIXEL_OFS();
  return s_nPixelOfs[0];
}

u32 CloudObjReduction::getDepthSize(u32 &size, u32 width, u32 height, GrlDepthFormat format) {
  u32 pixelSize;
  u32 alignment;
  grlib::CGLibTexture::getDepthPixelSize(pixelSize, alignment, width, height, format);
  u32 padding = (alignment - size % alignment) % alignment;
  u32 aligned = padding + size;
  size = pixelSize + aligned;
  return aligned;
}

u32 CloudObjReduction::getImgSize(u32 &size, u32 width, u32 height, GrlSurfaceFormat format, bool mipmap) {
  u32 mipmapCount = mipmap ? grlib::CGLibTexture::getMipMapCnt(width, height) : 0;
  u32 pixelSize;
  u32 alignment;
  grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, width, height, mipmapCount, format);
  u32 padding = (alignment - size % alignment) % alignment;
  u32 aligned = padding + size;
  size = pixelSize + aligned;
  return aligned;
}

void CloudObjReduction::imgUpdate() {
  unknown004 *params = unknown005(CloudMan::get()->unknown50->unknown38);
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

void CloudObjReduction::renderUpScale(grlib::CGLibRenderTarget &target) {
  f32 width = static_cast<f32>(target.unknownbc);
  f32 height = static_cast<f32>(target.unknownc0);
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::CGLibEtcUniformBlock block;
  f32 *buff = reinterpret_cast<f32 *>(block.getBuff());
  buff[0] = width;
  buff[1] = height;
  buff[2] = 1.0f / width;
  buff[3] = 1.0f / height;
  buff[4] = params->unknown3d0 - params->unknown3cc;
  buff[5] = params->unknown3d0 * params->unknown3cc;
  buff[6] = params->unknown3d0;
  buff[7] = 0.0f;
  block.updateData(0x20);
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibPolygon::setCullingOff();
  unknown1720.setRenderTarget();
  CloudMan *man = CloudMan::get();
  CloudShaderMan *shaderMan = man->unknown48;
  CloudVertexMan *vertexMan = man->unknown38;
  grlib::CGLibDecShader *shader = shaderMan->setShader(static_cast<CloudShaderType>(15), 1, 1, 1);
  u32 post = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_POST");
  block.setUniformBlock(post);
  u32 depCol = (shader->unknown38 + shader->unknown58)->getTextureLocation("depCol");
  u32 dwnDep = (shader->unknown58 + shader->unknown38)->getTextureLocation("dwnDep");
  u32 orgDep = (shader->unknown38 + shader->unknown58)->getTextureLocation("orgDep");
  shaderMan->setTexture(dwnDep, *unknown22e8.unknown128, static_cast<CloudSamplerType>(1));
  shaderMan->setTexture(orgDep, *unknown005(params)->unknown430->unknown128, static_cast<CloudSamplerType>(1));
  shaderMan->setTexture(depCol, *target.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
}

void CloudObjReduction::stencilRender() {
  CloudMan *man = CloudMan::get();
  CloudObjMan *objMan = man->unknown50;
  unknown005(objMan->unknown38)->unknown428->setRenderTarget();
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthStencilControl(0, 0, GRL_COMPARE_ALWAYS, 1, GRL_COMPARE_ALWAYS, 0, 0x20, 0x20, GRL_STENCIL_REPLACE, GRL_STENCIL_KEEP, GRL_STENCIL_KEEP);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_2);
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 4, 1, 1);
  u32 count1 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT1");
  u32 count2 = (shader->unknown58 + shader->unknown38)->getUniformBlockOfs("U_COUNT2");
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
  CloudMan *man = CloudMan::get();
  CloudObjMan *objMan = man->unknown50;
  CloudCalcParams *params = objMan->unknown38;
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
    grlib::CGLibDecShader *shader = shaderMan->setShader(static_cast<CloudShaderType>(11), i, 1, 1);
    u32 down = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_DOWN");
    u32 count1 = (shader->unknown58 + shader->unknown38)->getUniformBlockOfs("U_COUNT1");
    u32 count2 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT2");
    u32 count3 = (shader->unknown58 + shader->unknown38)->getUniformBlockOfs("U_COUNT3");
    u32 count4 = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_COUNT4");
    u32 tex = (shader->unknown38 + shader->unknown58)->getTextureLocation("s0");
    if (i == 1) {
      shaderMan->setTexture(tex, *unknown005(params)->unknown428->unknown128, static_cast<CloudSamplerType>(1));
    } else {
      shaderMan->setTexture(tex, *unknown005(params)->unknown430->unknown128, static_cast<CloudSamplerType>(1));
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
  CloudCalcParams *params = objMan->unknown38;
  unknown005(params)->unknown428->setRenderTarget();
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
    CloudObjPlane *plane = objMan->unknown50;
    if (plane != nullptr) {
      if (objMan->_67) {
        skipPlane = true;
      } else {
        unknown2b00.beginCounter();
        vertexMan->bindVertexList(static_cast<CloudVertexType>(0));
        grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 2, 1, 1);
        u32 uniform = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
        plane->unknown20[0].setUniformBlock(uniform);
        vertexMan->renderIndexList(static_cast<CloudVertexType>(0));
        unknown2b00.endCounter();
        planeCounter = true;
      }
      if (!objMan->unknown69) {
        unknown2b18.beginCounter();
        vertexMan->bindVertexList(static_cast<CloudVertexType>(0));
        grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_13, 2, 1, 1);
        u32 uniform = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
        plane->unknown20[1].setUniformBlock(uniform);
        vertexMan->renderIndexList(static_cast<CloudVertexType>(0));
        unknown2b18.endCounter();
        secondCounter = true;
      }
    }
  }
  if (renderMdl) {
    unknown2b30.beginCounter();
    objMan->unknown48->counterRender();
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
