#include "cloud/cloud_obj_plane.h"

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
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_mat44_dbl.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_dbl.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace cloud {

f32 CloudObjPlane::FLOW_CYCLE = 1.0f;
f32 CloudObjPlane::FLOW_HALF_CYCLE = 0.5f;

CloudObjPlane::CloudObjPlane() {
  unknown100.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_17, 1);
  unknown138.createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_17, 1);
  unknown20[0].createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_0, 1);
  unknown90[0].createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_1, 1);
  unknown170 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown190 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1b0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1d0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown1f0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  for (u32 i = 0; i < 4; i++) {
    unknown224[i][0] = 1.0f;
  }
  unknown20[1].createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_0, 1);
  unknown90[1].createUniform(CLOUD_UNIFORM_TYPE_UNKNOWN_1, 1);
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

// Inferred role: order of the visible sides in both plane passes; original name unknown.
static int unknown004(bool first, bool second, u32 (&index)[2]) {
  int count = 1;
  if (!first) {
    if (!second) {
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
  return count;
}

void CloudObjPlane::alphaRender() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown59 || objMan->unknown5b || (objMan->unknown68 && objMan->unknown69)) {
    return;
  }
  renderPlaneDef();
}

void CloudObjPlane::alphaRenderSec() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown59 || objMan->unknown5b || (objMan->unknown68 && objMan->unknown69)) {
    return;
  }
  u32 index[2];
  int count = unknown004(objMan->unknown68, objMan->unknown69, index);
  for (int i = 0; i < count; i++) {
    renderLastPoli(index[i]);
  }
}

void CloudObjPlane::renderPlanePoli(u32 index) {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  params->beginTile(CLD_TILE_TYPE_UNKNOWN_1);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  CloudTextureMan *textureMan = CloudMan::get()->unknown40;
  CloudObjReduction *reduction = objMan->unknown40;
  const CloudCalcParams::unknown002 &plane = index == 0 ? params->unknown1b8 : params->unknown254;
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  bool side = (objMan->unknown67 && index == 0) || (unknown244 && index == 1);
  if (side) {
    bool depth = unknown21c != 0.0f && index == 0;
    params->setPlnReductionTarget(depth);
    if (depth) {
      grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
    } else {
      grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
    }
    grlib::CGLibPolygon::setCullingOff();
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
  } else {
    params->setPlnReductionTarget(true);
    grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
    grlib::CGLibPolygon::setCullingOff();
  }
  u32 mode = !objMan->unknown69 && index == 0 ? 2 : 1;
  u32 variant = 1;
  if (index == 0) {
    if (plane.unknown78[0] >= 0.1f) {
      variant = 2;
    }
  } else {
    variant = 3;
  }
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_0, plane.unknown98, variant, mode);
  u32 col, mdl, fog, count;
  CloudShaderMan::unknown002(shader, col, mdl, fog, count);
  // TEX_ plus the uppercased shader names in lookup order (0x71007bdc48), splitting camel case.
  enum { TEX_T3D, TEX_NOISETEX, TEX_TEX_NOISE, TEX_Z_BUF_TEX, TEX_DEF_TAR_TEX, TEX_SHW_TEX, TEX_MASK_TEX, TEX_DEF_TAR_ZTEX, TEX_COUNT };
  const char *names[TEX_COUNT] = {"t3d", "noisetex", "texNoise", "zBufTex", "defTarTex", "shwTex", "maskTex", "defTarZtex"};
  u32 locations[TEX_COUNT];
  for (int i = 0; i < TEX_COUNT; i++) {
    locations[i] = shader->unknown005()->getTextureLocation(names[i]);
  }
  shaderMan->setTexture(locations[TEX_T3D], *textureMan->unknown00[0], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(locations[TEX_NOISETEX], *textureMan->unknown00[1], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(locations[TEX_TEX_NOISE], *textureMan->unknown00[2], CLOUD_SAMPLER_TYPE_UNKNOWN_0);
  shaderMan->setTexture(locations[TEX_Z_BUF_TEX], *reduction->unknown1ae8.unknown128, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(locations[TEX_DEF_TAR_TEX], *reduction->unknown70.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(locations[TEX_MASK_TEX], *reduction->unknownbc8.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(locations[TEX_DEF_TAR_ZTEX], *reduction->unknown438.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  shaderMan->setTexture(locations[TEX_SHW_TEX], *static_cast<grlib::CGLibTextureBuffer *>(params->getShadowTex(2)), CLOUD_SAMPLER_TYPE_UNKNOWN_5);
  unknown20[index].setUniformBlock(mdl);
  unknown90[index].setUniformBlock(col);
  params->unknown460.setUniformBlock(fog);
  if (index == 0) {
    if (side) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
    } else {
      objMan->unknown40->unknown2b00.setUniformBlock(count);
    }
  } else {
    if (side) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
    } else {
      objMan->unknown40->unknown2b18.setUniformBlock(count);
    }
  }
  if (side) {
    vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
  } else {
    vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
  }
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
  params->endTile(CLD_TILE_TYPE_UNKNOWN_1);
}

void CloudObjPlane::renderDepth(u32 index) {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (index == 0 && objMan->unknown67) {
    return;
  }
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  grlib::CGLibDepthCtl::setDepthControl(1, 1, GRL_COMPARE_UNKNOWN_3);
  if ((objMan->unknown67 && index == 0) || (unknown244 && index == 1)) {
    grlib::CGLibPolygon::setCullingOff();
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
  } else {
    grlib::CGLibPolygon::setCullingOff();
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_0);
  }
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_14, 1, 1, 1);
  u32 mdl, col, count;
  CloudShaderMan::unknown003(shader, mdl, col, count);
  u32 zmdl = shader->unknown005()->getTextureLocation("zmdl");
  shaderMan->setTexture(zmdl, *reduction->unknown438.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_3);
  unknown20[index].setUniformBlock(mdl);
  unknown90[index].setUniformBlock(col);
  auto draw = [&](grlib::CGLibPixlCounter &counter, CloudVertexType type) {
    counter.setUniformBlock(count);
    CloudMan::get()->unknown50->unknown40->unknown22e8.setRenderTarget();
    vertexMan->renderIndexList(type);
    if (index != 0) {
      CloudMan::get()->unknown50->unknown40->unknown1ae8.setRenderTarget();
      vertexMan->renderIndexList(type);
    }
  };
  if (index == 0) {
    if (objMan->unknown67) {
      draw(objMan->unknown40->unknown2ae8, CLOUD_VERTEX_TYPE_UNKNOWN_3);
    } else {
      draw(objMan->unknown40->unknown2b00, CLOUD_VERTEX_TYPE_UNKNOWN_0);
    }
  } else if (unknown244 && index == 1) {
    draw(objMan->unknown40->unknown2ae8, CLOUD_VERTEX_TYPE_UNKNOWN_3);
  } else {
    draw(objMan->unknown40->unknown2b18, CLOUD_VERTEX_TYPE_UNKNOWN_0);
  }
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

// Inferred role: horizontal and vertical plane blur passes (0x71007be12c, 0x71007be3d8); original name unknown.
template <bool Box> static void unknown008(CloudObjPlane &plane, u32 index) {
  CloudMan *man = CloudMan::get();
  CloudObjMan *objMan = man->unknown50;
  if (!objMan->unknown38->unknown1a0) {
    return;
  }
  CloudShaderMan *shaderMan = man->unknown48;
  CloudVertexMan *vertexMan = man->unknown38;
  CloudObjReduction *reduction = objMan->unknown40;
  if (Box) {
    reduction->unknown800.clearTexture(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f), GRL_CLAER_MASK_UNKNOWN_15);
  }
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  if (Box) {
    grlib::CGLibPolygon::setCullingOff();
    vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_8);
  }
  if (objMan->unknown67) {
    const f32 rotation = plane.unknown21c;
    const bool rotated = index == 0 && rotation != 0.0f;
    if (rotated != Box) {
      grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
    } else {
      grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
    }
    if (!Box) {
      grlib::CGLibPolygon::setCullingOff();
      vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
    }
  } else {
    grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
    if (!Box) {
      grlib::CGLibPolygon::setCullingOff();
      vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_1);
    }
  }
  grlib::CGLibRenderTarget &temp = reduction->unknown800;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_12, 1, 1, 1);
  u32 mdl = shader->unknown005()->getUniformBlockOfs("U_MDL");
  u32 post = shader->unknown005()->getUniformBlockOfs("U_POST");
  u32 count = shader->unknown005()->getUniformBlockOfs("U_COUNT");
  u32 tex = shader->unknown005()->getTextureLocation("tex");
  plane.unknown20[index].setUniformBlock(mdl);
  if (index == 0) {
    if (objMan->unknown67) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
    } else {
      objMan->unknown40->unknown2b00.setUniformBlock(count);
    }
  } else {
    objMan->unknown40->unknown2b18.setUniformBlock(count);
  }
  grlib::CGLibRenderTarget &target = Box ? reduction->unknown438 : reduction->unknown70;
  auto draw = [=](CloudUniform &uniform, grlib::CGLibRenderTarget &output, grlib::CGLibRenderTarget &input) {
    uniform.setUniformBlock(post);
    if (objMan->unknown67) {
      output.setRenderTarget();
    } else {
      output.setRenderTarget(*reduction->unknown1ae8.unknown120);
    }
    shaderMan->setTexture(tex, *input.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
    if (Box) {
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_8);
    } else if (objMan->unknown67) {
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
    } else {
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_1);
    }
    grlib::CGLibCtlShader::setMemoryBarrierBit(Box ? 0x14 : 4);
  };
  draw(plane.unknown100, temp, target);
  draw(plane.unknown138, target, temp);
}

void CloudObjPlane::renderBlur(u32 index) { unknown008<false>(*this, index); }

void CloudObjPlane::renderBoxBlur(u32 index) { unknown008<true>(*this, index); }

void CloudObjPlane::renderFog(u32 index) {
  CloudMan *man = CloudMan::get();
  CloudShaderMan *shaderMan = man->unknown48;
  CloudVertexMan *vertexMan = man->unknown38;
  CloudObjMan *objMan = man->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  CloudObjReduction *reduction = objMan->unknown40;
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
  grlib::CGLibPolygon::setCullingOff();
  vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_8);
  reduction->unknown70.setRenderTarget(*reduction->unknown1ae8.unknown120);
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_9, 1, 1, 1);
  u32 mdl = shader->unknown005()->getUniformBlockOfs("U_MDL");
  u32 fog = shader->unknown005()->getUniformBlockOfs("U_FOG");
  u32 count = shader->unknown005()->getUniformBlockOfs("U_COUNT");
  u32 col = shader->unknown005()->getUniformBlockOfs("U_COL");
  unknown20[index].setUniformBlock(mdl);
  params->unknown460.setUniformBlock(fog);
  if (index == 0) {
    if (objMan->unknown67) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
    } else {
      objMan->unknown40->unknown2b00.setUniformBlock(count);
    }
  } else {
    objMan->unknown40->unknown2b18.setUniformBlock(count);
  }
  unknown90[index].setUniformBlock(col);
  vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_8);
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

void CloudObjPlane::renderLastPoli(u32 index) {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibColorCtl::setColorChannelMask(1, 1, 1, 0);
  CloudShaderMan *shaderMan = CloudMan::get()->unknown48;
  CloudVertexMan *vertexMan = CloudMan::get()->unknown38;
  grlib::CGLibPolygon::setCullingOff();
  // 0x71007be95c: the game keeps both identical setDepthStencilControl calls; one call gives 193 instructions against 210.
  if (index == 0 && objMan->unknown67 && unknown21c == 0.0f) {
    grlib::CGLibDepthCtl::setDepthStencilControl(1, 1, GRL_COMPARE_UNKNOWN_3, 1, GRL_COMPARE_UNKNOWN_5, 0x20, 0x20, 0x20, GRL_STENCIL_UNKNOWN_3, GRL_STENCIL_UNKNOWN_1, GRL_STENCIL_UNKNOWN_1);
  } else {
    grlib::CGLibDepthCtl::setDepthStencilControl(1, 1, GRL_COMPARE_UNKNOWN_3, 1, GRL_COMPARE_UNKNOWN_5, 0x20, 0x20, 0x20, GRL_STENCIL_UNKNOWN_3, GRL_STENCIL_UNKNOWN_1, GRL_STENCIL_UNKNOWN_1);
  }
  if (index == 1) {
    params->unknown420->setRenderTarget(*params->unknown438, *params->unknown440, *params->unknown458);
  } else {
    params->unknown420->setRenderTarget(*params->unknown438, *params->unknown440);
  }
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  grlib::CGLibDecShader *shader = shaderMan->setShader(CLOUD_SHADER_TYPE_UNKNOWN_10, index == 0 ? 2 : 4, 1, 1);
  u32 mdl = shader->unknown005()->getUniformBlockOfs("U_MDL");
  u32 col = shader->unknown005()->getUniformBlockOfs("U_COL");
  u32 count = shader->unknown005()->getUniformBlockOfs("U_COUNT");
  u32 base = shader->unknown005()->getTextureLocation("base");
  u32 dept = shader->unknown005()->getTextureLocation("dept");
  u32 zmdl = shader->unknown005()->getTextureLocation("zmdl");
  u32 maskTex = shader->unknown005()->getTextureLocation("maskTex");
  shaderMan->setTexture(base, *reduction->unknown70.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  shaderMan->setTexture(zmdl, *reduction->unknown438.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  shaderMan->setTexture(maskTex, *reduction->unknownbc8.unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_2);
  shaderMan->setTexture(dept, *params->unknown440->unknown70, CLOUD_SAMPLER_TYPE_UNKNOWN_1);
  unknown20[index].setUniformBlock(mdl);
  unknown90[index].setUniformBlock(col);
  if (index == 0) {
    if (objMan->unknown67) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
      vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
    } else {
      objMan->unknown40->unknown2b00.setUniformBlock(count);
      vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_1);
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_1);
    }
  } else {
    if (unknown244) {
      objMan->unknown40->unknown2ae8.setUniformBlock(count);
      vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_3);
    } else {
      objMan->unknown40->unknown2b18.setUniformBlock(count);
      vertexMan->bindVertexList(CLOUD_VERTEX_TYPE_UNKNOWN_1);
      vertexMan->renderIndexList(CLOUD_VERTEX_TYPE_UNKNOWN_1);
    }
  }
  grlib::CGLibColorCtl::setColorChannelMask(1, 1, 1, 1);
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
}

void CloudObjPlane::renderPlaneDef() {
  CloudMan::get()->unknown50->unknown40->planeBufferClear();
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  u32 index[2];
  int count = unknown004(objMan->unknown68, objMan->unknown69, index);
  for (int i = 0; i < count; i++) {
    u32 side = index[i];
    renderPlanePoli(side);
    renderBlur(side);
    renderDepth(side);
  }
}

// 1.0.0: 0x71007bafe4, 756 instructions. The matrix is copied as in CloudObjFlow::calcSamplingPos: one loop over sixteen values gives 753 instructions.
void CloudObjPlane::updateSide() {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  if (!objMan->unknown5a) {
    return;
  }
  CloudCalcParams *params = objMan->unknown38;
  if (params->unknown2f0[0] - 30.0f >= params->unknown150.z && params->unknown2f0[1] + 30.0f <= params->unknown150.z) {
    return;
  }
  unknown244 = false;
  unknown248 = 0.0f;
  if (params->unknown2f0[0] - 30.0f < params->unknown150.z) {
    unknown248 = params->unknown2f0[0];
    unknown220 = 0;
    if (params->unknown2f0[0] >= params->unknown150.z - 1.0f) {
      unknown248 = params->unknown150.z - 1.0f;
    }
  } else {
    unknown248 = params->unknown2f0[1];
    unknown220 = 1;
    if (params->unknown2f0[1] <= params->unknown150.z + 1.0f) {
      unknown248 = params->unknown150.z + 1.0f;
    }
  }
  mm::Mat44 matrix;
  matrix.unknown009(params->unknown50, params->unknownd0);
  mm::Mat44d inverse;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      inverse.values[i * 4 + j] = matrix.rows[i][j];
    }
  }
  inverse.unknown012();
  mm::Vec3d point;
  // The game tests the side before each projection although both arms are the same: it loads unknown220 twice without using it. Without these tests the
  // function is 757 instructions instead of 756, with only one of them 755 or 758.
  if (unknown220 == 0) {
    inverse.unknown017(point, mm::Vec3d(-1.0, 0.0, 1.0));
  } else {
    inverse.unknown017(point, mm::Vec3d(-1.0, 0.0, 1.0));
  }
  mm::Vec3 left(point.x, point.y, point.z);
  left.unknown001();
  if (unknown220 == 0) {
    inverse.unknown017(point, mm::Vec3d(1.0, 0.0, 1.0));
  } else {
    inverse.unknown017(point, mm::Vec3d(1.0, 0.0, 1.0));
  }
  mm::Vec3 right(point.x, point.y, point.z);
  right.unknown001();
  f32 height = unknown248;
  if (unknown220 != 0) {
    height = -height;
  }
  height += 0.0f;
  const f32 cameraZ = params->unknown150.z;
  const f32 leftDistance = fabsf(left.z) >= 0.000001f ? -(cameraZ - height) / left.z : -1.0f;
  const f32 rightDistance = fabsf(right.z) >= 0.000001f ? -(cameraZ - height) / right.z : -1.0f;
  objMan->unknown69 = leftDistance < 0.0f && rightDistance < 0.0f;
}

// The three color scalars are inferred from the per-side channels: createColorUniform ignores them,
// and its calls at 0x71007bc52c and 0x71007bc584 leave s0..s2 unset.
void CloudObjPlane::updateUniform() {
  unknown20[0].createDefUniform(0, unknown220, unknown21c != 0.0f ? unknown21c : 20000.0f, unknown248);
  unknown20[0].updateData();
  unknown90[0].createColorUniform(unknown170, unknown190, unknown1b0, unknown1d0, unknown1f0, unknown224[0][0], unknown224[1][0], unknown224[2][0], 0, unknown220, unknown248);
  unknown90[0].updateData();
  unknown20[1].createDefUniform(1, unknown220, 20000.0f, unknown248);
  unknown20[1].updateData();
  unknown90[1].createColorUniform(unknown180, unknown1a0, unknown1c0, unknown1e0, unknown200, unknown224[0][1], unknown224[1][1], unknown224[2][1], 1, unknown220, unknown248);
  unknown90[1].updateData();
  unknown100.createBlurUniform(false);
  unknown100.updateData();
  unknown138.createBlurUniform(true);
  unknown138.updateData();
}

} // namespace cloud
