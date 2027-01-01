#include "cloud/cloud_uniform.h"

#include <math.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"
#include "cloud/cloud_mdl_parts.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "dr/dr_draw_work_info.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"

namespace cloud {

// Uniform block byte size of each CloudUniformType; evidence: createUniform multiplies this value
// by the instance count before setup.
u32 CloudUniform::s_nUniformBlockSize[18] = {0x150, 0x150, 0x70, 0x20, 0xe0, 0x20, 0x3000, 0x20, 0xd0, 0xa0, 0xf0, 0x60, 0xa0, 0xe0, 0x20, 0xa0, 0x140, 0x60};

// Inferred role: left and right rotations of the cloud planes; original name unknown.
f32 CloudUniform::s_fPlaneSideRot[2] = {-1.5707964f, 1.5707964f};

CloudUniform::CloudUniform() {}

CloudUniform::~CloudUniform() { release(); }

void CloudUniform::updateData() { grlib::CGLibDblUniformBlock::updateData(); }

void CloudUniform::releaseUniform() { release(); }

void CloudUniform::createUniform(CloudUniformType type, u32 num) {
  release();
  u32 size = s_nUniformBlockSize[type];
  u32 count = num == 0 ? 1 : num;
  setup(size * count);
}

// 24-entry fog table, height, inverse of unknown380, and unknown384; the cloud shaders read it as
// the per-frame fog block.
void CloudUniform::createFogUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  const f32 *fog = params->unknown00->m_fogTbl;
  f32 *buff = static_cast<f32 *>(getBuff());
  grlib::ShdF32SetF32Array(buff, fog, 0x18);
  buff[0x18] = params->unknown194;
  buff[0x19] = 1.0f / params->unknown380;
  buff[0x1a] = params->unknown384;
  buff[0x1b] = 0.0f;
}

// Transposed global fog matrix followed by the same 24-entry fog table.
void CloudUniform::createGlbFogUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  const f32 *fog = params->unknown00->m_fogTbl;
  f32 *buff = static_cast<f32 *>(getBuff());
  grlib::ShdMat44TransposeMat44(buff, params->unknown110);
  grlib::ShdF32SetF32Array(buff + 0x10, fog, 0x18);
}

// Shadow offsets, cloud density and its complement.
void CloudUniform::createFlowShadow() {
  f32 *buff = static_cast<f32 *>(getBuff());
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  buff[0] = params->unknown00->m_shadowOfs[0];
  buff[1] = params->unknown00->m_shadowOfs[1];
  buff[2] = params->unknown00->m_shadowOfs[2];
  buff[3] = 0.0f;
  buff[4] = params->unknown170;
  buff[5] = 1.0f - params->unknown170;
  buff[6] = 0.0f;
  buff[7] = 0.0f;
}

// Detail colour, its three parameters and the product of unknown60 and _64.
void CloudUniform::createDetailUniform(const mm::Vec3 &detail) {
  CloudMan *man = CloudMan::get();
  CloudCalcParams *params = man->unknown50->unknown38;
  f32 speed = man->unknown60 * man->_64;
  f32 *buff = static_cast<f32 *>(getBuff());
  buff[0] = detail.x;
  buff[1] = detail.y;
  buff[2] = detail.z;
  buff[3] = 0.0f;
  buff[4] = params->unknown334;
  buff[5] = params->unknown330;
  buff[6] = params->unknown32c;
  buff[7] = speed;
}

void CloudUniform::createPartCalcUniform(u32 a, u32 b) {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::CGLibTextureBuffer *texture = params->unknown420->unknown70;
  f32 *buff = static_cast<f32 *>(getBuff());
  grlib::ShdMat44TransposeMat44(buff, params->unknownd0);
  grlib::ShdMat44TransposeMat44(buff + 0x10, params->unknown110);
  buff[0x20] = 0.0f;
  buff[0x21] = 0.0f;
  buff[0x22] = 0.0f;
  reinterpret_cast<u32 *>(buff)[0x23] = a;
  f32 widthScale = static_cast<f32>(texture->getWidth()) * 0.03125f;
  buff[0x24] = widthScale;
  f32 heightScale = static_cast<f32>(texture->getHeight()) * 0.03125f;
  buff[0x25] = heightScale;
  buff[0x26] = static_cast<f32>(texture->getWidth());
  buff[0x27] = static_cast<f32>(texture->getHeight());
  buff[0x28] = -0.5f;
  buff[0x29] = -0.5f;
  buff[0x2a] = 1.0f / static_cast<f32>(texture->getWidth());
  buff[0x2b] = 1.0f / static_cast<f32>(texture->getHeight());
  f32 gridWidth = static_cast<f32>(((texture->getWidth() + (b - 1)) / b) * b);
  f32 gridHeight = static_cast<f32>(((texture->getHeight() + (b - 1)) / b) * b);
  buff[0x2c] = gridWidth;
  buff[0x2d] = gridHeight;
  buff[0x2e] = 1.0f / (gridWidth + gridWidth);
  buff[0x2f] = 1.0f / (gridHeight + gridHeight);
  buff[0x30] = params->unknown1b8.m_planeCol[0].r;
  buff[0x31] = params->unknown1b8.m_planeCol[0].g;
  buff[0x32] = params->unknown1b8.m_planeCol[0].b;
  buff[0x33] = 1.0f;
  buff[0x34] = params->unknown1b8.m_planeCol[1].r;
  buff[0x35] = params->unknown1b8.m_planeCol[1].g;
  buff[0x36] = params->unknown1b8.m_planeCol[1].b;
  buff[0x37] = 1.0f;
}

// Sky sphere vertex uniform: two matrices (unknown90 and unknownd0, the latter twice), the position
// at 0x30 and unknown3d0 scaled by 0.9.
void CloudUniform::createSkyVertexUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  grlib::ShdMat44TransposeMat44(buff, params->unknown90);
  grlib::ShdMat44TransposeMat44(buff + 0x10, params->unknownd0);
  grlib::ShdMat44TransposeMat44(buff + 0x20, params->unknownd0);
  buff[0x30] = params->unknown150.x;
  buff[0x31] = params->unknown150.y;
  buff[0x32] = params->unknown150.z;
  buff[0x33] = params->unknown3d0 * 0.9f;
}

// Inferred role: copies a vector to a uniform with the padding word of its 16 byte storage; original name unknown.
static inline void unknown020(f32 *destination, const mm::Vec3 &source) { grlib::ShdF32SetF32Array(destination, &source.x, 4); }

void CloudUniform::createSkyUniform(const mm::Vec3 &pos) {
  f32 *buff = static_cast<f32 *>(getBuff());
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  buff[0] = params->unknown2fc;
  buff[1] = params->unknown300;
  buff[2] = params->unknown304;
  buff[3] = 1.0f;
  buff[4] = params->unknown308;
  buff[5] = params->unknown30c;
  buff[6] = params->unknown310;
  buff[7] = 1.0f;
  unknown020(buff + 8, params->unknown150);
  f32 scaleY = params->unknown344 * 10.0f;
  f32 scaleX = params->unknown340 * 10.0f;
  buff[0xc] = scaleX;
  buff[0xd] = scaleY;
  buff[0xe] = params->unknown348;
  buff[0xf] = params->unknown34c;
  buff[0x10] = params->unknown180.x;
  buff[0x11] = 0.0f;
  buff[0x12] = params->unknown180.z;
  buff[0x13] = 0.0f;
  buff[0x14] = pos.x;
  buff[0x15] = pos.y;
  buff[0x16] = pos.z;
  buff[0x17] = 0.0f;
  buff[0x18] = 0.0f;
  buff[0x19] = params->unknown318;
  buff[0x1a] = 0.0f;
  buff[0x1b] = 1.0f;
  f32 heightSq = params->unknown318 * params->unknown318;
  f32 radius = params->unknown318 + params->unknown31c;
  f32 distance = sqrtf(radius * radius - heightSq);
  mm::Vec3 dir(distance, params->unknown318, 0.0f);
  dir.unknown001();
  f32 horizontal = dir.x;
  buff[0x1c] = params->unknown318 + params->unknown31c;
  buff[0x1d] = params->unknown318 + 1.0f;
  buff[0x1e] = 1.0f / horizontal;
  buff[0x1f] = 1.0f / distance;
  buff[0x20] = params->unknown3ec.r;
  buff[0x21] = params->unknown3ec.g;
  buff[0x22] = params->unknown3ec.b;
  buff[0x23] = 1.0f;
  buff[0x24] = params->unknown400.x;
  buff[0x25] = params->unknown400.y;
  buff[0x26] = params->unknown400.z;
  buff[0x27] = 1.0f;
}

// Flow model vertex uniform: view projection, the three shadow matrices, the flow speed and the
// height/cloud parameters.
void CloudUniform::createFlowMdlUniform(f32 speed) {
  f32 *buff = static_cast<f32 *>(getBuff());
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::ShdMat44TransposeMat44(buff, params->unknown50);
  grlib::ShdMat44TransposeMat44(buff + 0x10, params->unknown00->m_shadowMatrix[0]);
  grlib::ShdMat44TransposeMat44(buff + 0x20, params->unknown00->m_shadowMatrix[1]);
  grlib::ShdMat44TransposeMat44(buff + 0x30, params->unknown00->m_shadowMatrix[2]);
  buff[0x40] = speed;
  buff[0x41] = 0.0f;
  buff[0x42] = 0.0f;
  buff[0x43] = speed;
  buff[0x44] = params->unknown198;
  buff[0x45] = 1.0f;
  buff[0x46] = params->unknown198;
  buff[0x47] = 0.0f;
  buff[0x48] = params->unknown180.x;
  buff[0x49] = 0.0f;
  buff[0x4a] = params->unknown180.z;
  buff[0x4b] = 0.0f;
}

bool CloudUniform::createDownDepthUniform(u32 width, u32 height) {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  buff[0] = params->unknown3d0 - params->unknown3cc;
  buff[1] = params->unknown3d0 * params->unknown3cc;
  buff[2] = params->unknown3d0;
  buff[3] = 0.0f;
  grlib::CGLibRenderTarget *renderTarget = params->unknown420;
  f32 widthRatio = static_cast<f32>(renderTarget->unknownbc) / static_cast<f32>(width);
  f32 heightRatio = static_cast<f32>(renderTarget->unknownc0) / static_cast<f32>(height);
  buff[4] = -(widthRatio * 0.5f / static_cast<f32>(renderTarget->unknownbc));
  buff[5] = -(heightRatio * 0.5f / static_cast<f32>(renderTarget->unknownc0));
  buff[6] = 1.0f / static_cast<f32>(width);
  buff[7] = 1.0f / static_cast<f32>(height);
  f32 zero = 0.0f * (1.0f / static_cast<f32>(width));
  buff[8] = zero;
  buff[9] = zero;
  buff[10] = zero;
  buff[11] = 1.0f / static_cast<f32>(width);
  buff[12] = 1.0f / static_cast<f32>(width);
  buff[13] = zero;
  buff[14] = 1.0f / static_cast<f32>(width);
  buff[15] = 1.0f / static_cast<f32>(width);
  return true;
}

// Gaussian weight used by the blur kernels: exp((x^2 + y^2) / (-2 sigma^2)) / sqrt(2 pi sigma^2).
f32 CloudUniform::gaussianDistribution(f32 x, f32 y, f32 sigma) {
  f32 g = 1.0f / sqrtf(sigma * 6.2831855f * sigma);
  g *= expf((x * x + y * y) / (sigma * -2.0f * sigma));
  return g;
}

// Transforms each particle position by unknown50 and writes the 8-word particle uniform:
// xyz, unknown3b0, then particle unknown30 and unknown20.xyz.
void CloudUniform::createParticlesUniform(const CloudWrkParticles *particles, u32 count) {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  const mm::Mat44 &mat = params->unknown50;
  f32 *buff = static_cast<f32 *>(getBuff());
  for (u32 i = 0; i < count; i++) {
    const CloudWrkParticles &particle = particles[i];
    mm::Vec3 pos = mat.unknown023(particle.unknown00);
    buff[0] = pos.x;
    buff[1] = pos.y;
    buff[2] = pos.z;
    buff[3] = params->unknown3b0;
    buff[4] = particle.unknown30;
    buff[5] = particle.unknown20.x;
    buff[6] = particle.unknown20.y;
    buff[7] = particle.unknown20.z;
    buff += 8;
  }
}

// 1.0.0: 0x71007bc5cc, 806 instructions. Each arm of the first test copies its own view matrix: one call after the test gives 10 differing rows. The two arms on side repeat the same point on
// purpose (the game has both, tail merged): with the point computed once before or after a test on side the function does not match.
void CloudUniform::createDefUniform(u32 index, u32 side, f32 radius, f32 sideHeight) {
  f32 *buff = static_cast<f32 *>(getBuff());
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  mm::Mat44 matrix;
  mm::Vec3 pos;
  if (index == 1) {
    mm::Mat44 rotation;
    rotation.unknown016(s_fPlaneSideRot[side]);
    matrix.unknown009(rotation, params->unknown90);
    rotation.unknown031(pos, params->unknown150);
    grlib::ShdMat44TransposeMat44(buff, matrix);
  } else {
    pos = params->unknown150;
    grlib::ShdMat44TransposeMat44(buff, params->unknown90);
  }
  grlib::ShdMat44TransposeMat44(buff + 0x10, params->unknownd0);
  mm::Vec3 point;
  f32 height;
  if (index != 0) {
    if (side != 0) {
      height = -sideHeight;
      point = params->unknown90.unknown023(mm::Vec3(0.0f, 0.0f, sideHeight - params->unknown150.z));
    } else {
      height = sideHeight;
      point = params->unknown90.unknown023(mm::Vec3(0.0f, 0.0f, sideHeight - params->unknown150.z));
    }
  } else {
    height = params->unknown194;
    point = params->unknown90.unknown023(mm::Vec3(0.0f, height - params->unknown150.y, 0.0f));
  }
  buff[0x20] = point.x;
  buff[0x21] = point.y;
  buff[0x22] = point.z;
  buff[0x23] = height;
  buff[0x24] = params->unknownd0.rows[2][2];
  buff[0x25] = params->unknownd0.rows[3][2];
  buff[0x26] = radius;
  buff[0x27] = 0.0f;
  unknown020(buff + 0x28, pos);
  unknown020(buff + 0x2c, mm::Vec3(0.0f, height - pos.y, 0.0f));
  f32 *dst = buff + 0x30;
  if (index == 1) {
    f32 scale[4] = {1.0f, 1.0f, -1.0f, 1.0f};
    grlib::ShdF32SetF32Array(dst, scale, 4);
  } else {
    f32 scale[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    grlib::ShdF32SetF32Array(dst, scale, 4);
  }
  buff[0x34] = params->unknown3d0 - params->unknown3cc;
  buff[0x35] = params->unknown3d0 * params->unknown3cc;
  buff[0x36] = params->unknown3d0;
  buff[0x37] = params->unknown3cc + 0.2f;
  mm::Mat44 shadow;
  grlib::ShdMat44TransposeMat44(buff + 0x38, shadow.unknown009(params->unknown50, params->unknown00->m_shadowMatrix[2]));
  buff[0x48] = params->unknown00->m_shadowOfs[2];
  buff[0x49] = params->unknown170;
  buff[0x4a] = 1.0f - params->unknown170;
  buff[0x4b] = 0.0f;
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  f32 width = static_cast<f32>(reduction->unknown1720.unknownbc);
  f32 textureHeight = static_cast<f32>(reduction->unknown1720.unknownc0);
  buff[0x4c] = width;
  buff[0x4d] = textureHeight;
  buff[0x4e] = 1.0f / width;
  buff[0x4f] = 1.0f / textureHeight;
  f32 sign;
  f32 distance;
  if (index == 1) {
    if (side != 0) {
      sign = -1.0f;
      distance = params->unknown194 - 100.0f;
    } else {
      sign = 1.0f;
      distance = params->unknown194 + 100.0f;
    }
  } else {
    sign = side == 0 ? 1.0f : -1.0f;
    distance = sideHeight;
  }
  f32 w = -(sign * distance + 0.0f);
  buff[0x50] = 0.0f;
  buff[0x51] = 0.0f;
  buff[0x52] = sign;
  buff[0x53] = w;
}

// 1.0.0: 0x71007bd264, 355 instructions. Ruling 8: the five setVector calls stay written out, a loop over the five vectors gives 378 instructions. The three floats f, g and h are not used:
// updateUniform (0x71007bc4bc) leaves s0 to s2 unset before both calls.
void CloudUniform::createColorUniform(const mm::Vec3 &a, const mm::Vec3 &b, const mm::Vec3 &c, const mm::Vec3 &d, const mm::Vec3 &e, f32 f, f32 g, f32 h, u32 index, u32 side, f32 sideHeight) {
  f32 *buff = static_cast<f32 *>(getBuff());
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  const CloudCalcParams::unknown002 *plane = !index ? &params->unknown1b8 : &params->unknown254;
  f32 scale = plane->unknown24;
  f32 invScale = 1.0f / scale;
  f32 frequency = plane->unknown28[1] * 0.1f * invScale;
  f32 size = plane->unknown28[1] * plane->unknown28[0] * 0.1f * scale;
  f32 strength = plane->unknown28[5] * invScale;
  f32 start = plane->unknown28[13] * scale;
  f32 end = plane->unknown28[14] * scale;
  mm::Mat44 rotation;
  mm::Vec3 pos;
  mm::Vec3 light;
  f32 height = params->unknown194;
  bool positive = false;
  if (index == 1) {
    positive = side != 0;
    height = sideHeight;
    rotation.unknown016(s_fPlaneSideRot[side]);
    rotation.unknown031(pos, params->unknown150);
  } else {
    pos = params->unknown150;
  }
  f32 rate = (pos.y - height - 3.0f) * 0.1f;
  if (plane->unknown78[0] > 0.0f) {
    mm::Vec3 center(plane->unknown78[1], height, plane->unknown78[2]);
    mm::Vec3 offset = center - pos;
    f32 radius = plane->unknown78[0] + 3.0f;
    f32 distSq = offset.unknown005(offset);
    if (radius * radius >= distSq) {
      if (plane->unknown78[0] * plane->unknown78[0] >= distSq) {
        rate = 1.0f;
      } else {
        f32 t = (sqrtf(distSq) - plane->unknown78[0]) / 3.0f;
        rate = t + rate * (1.0f - t);
      }
    }
  }
  rate = mm::unknown033(rate);
  f32 range = end - start;
  f32 nearDist = end + range * 2.4f * rate;
  f32 farDist = nearDist + range * 2.0f * (rate + 0.5f);
  buff[0] = plane->m_planeCol[0].r;
  buff[1] = plane->m_planeCol[0].g;
  buff[2] = plane->m_planeCol[0].b;
  buff[3] = 1.0f;
  buff[4] = plane->m_planeCol[1].r;
  buff[5] = plane->m_planeCol[1].g;
  buff[6] = plane->m_planeCol[1].b;
  buff[7] = 1.0f;
  buff[8] = size;
  buff[9] = frequency;
  buff[0xa] = plane->unknown28[2];
  buff[0xb] = plane->unknown28[3];
  buff[0xc] = plane->unknown28[6];
  buff[0xd] = size * plane->unknown28[7];
  buff[0xe] = strength * 20.0f;
  buff[0xf] = plane->unknown28[0];
  buff[0x10] = plane->unknown28[15];
  buff[0x11] = plane->unknown28[16];
  buff[0x12] = strength * plane->unknown28[17] * 2.0f;
  buff[0x13] = 0.0f;
  buff[0x14] = 1.0f / plane->unknown28[10];
  buff[0x15] = plane->unknown28[11];
  buff[0x16] = plane->unknown28[12];
  buff[0x17] = 0.0f;
  buff[0x18] = start;
  buff[0x19] = end;
  buff[0x1a] = 1.0f / range;
  buff[0x1b] = nearDist;
  buff[0x1c] = params->unknown180.x;
  buff[0x1d] = 0.0f;
  buff[0x1e] = params->unknown180.z;
  buff[0x1f] = 0.0f;
  buff[0x20] = 1.0f / plane->unknown28[8];
  buff[0x21] = plane->unknown28[9];
  buff[0x22] = farDist;
  buff[0x23] = 1.0f / (farDist - nearDist);
  buff[0x24] = 1.0f / params->unknown198;
  buff[0x25] = plane->unknown28[4];
  buff[0x26] = 0.0f;
  buff[0x27] = 0.0f;
  auto setVector = [buff, positive](int offset, const mm::Vec3 &v) {
    buff[offset] = v.x;
    buff[offset + 1] = v.y;
    buff[offset + 2] = positive ? v.z : -v.z;
    buff[offset + 3] = 0.0f;
  };
  setVector(0x28, a);
  setVector(0x2c, b);
  setVector(0x30, c);
  setVector(0x34, d);
  setVector(0x38, e);
  buff[0x3c] = params->unknown3ec.r;
  buff[0x3d] = params->unknown3ec.g;
  buff[0x3e] = params->unknown3ec.b;
  buff[0x3f] = 1.0f;
  if (index == 1) {
    rotation.unknown031(light, params->unknown400);
  } else {
    light = params->unknown400;
  }
  buff[0x40] = light.x;
  buff[0x41] = light.y;
  buff[0x42] = light.z;
  buff[0x43] = 1.0f;
  // At 0x71007bd70c the game takes the address of the block for the zero fill alone; four assignments to buff give 354 instructions.
  f32 *fadeParam = buff + 0x44;
  if (index == 1) {
    f32 fade = params->unknown2f0[2] * 0.75f;
    fadeParam[0] = fade;
    fadeParam[1] = 1.0f / (params->unknown2f0[2] - fade);
    fadeParam[2] = 0.0f;
    fadeParam[3] = 0.0f;
  } else {
    for (int i = 0; i < 4; i++) {
      fadeParam[i] = 0.0f;
    }
  }
  buff[0x48] = plane->unknown78[1];
  buff[0x49] = height;
  buff[0x4a] = plane->unknown78[2];
  buff[0x4b] = plane->unknown78[0];
  buff[0x4c] = plane->unknown78[3];
  buff[0x4d] = plane->unknown78[4];
  buff[0x4e] = plane->unknown78[5];
  buff[0x4f] = 0.0f;
  buff[0x50] = plane->unknown78[6];
  buff[0x51] = 1.0f / plane->unknown78[7];
  buff[0x52] = 0.0f;
  buff[0x53] = 0.0f;
}

// The light direction is rotated into view space before normalization.
void CloudUniform::createLightUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  const mm::Mat44 &mat = params->unknown50;
  mm::Vec3 dir;
  dir.x = params->unknown400.x * mat.rows[0][0] + params->unknown400.y * mat.rows[1][0] + params->unknown400.z * mat.rows[2][0];
  dir.y = params->unknown400.x * mat.rows[0][1] + params->unknown400.y * mat.rows[1][1] + params->unknown400.z * mat.rows[2][1];
  dir.z = params->unknown400.x * mat.rows[0][2] + params->unknown400.y * mat.rows[1][2] + params->unknown400.z * mat.rows[2][2];
  dir.unknown001();
  buff[0] = dir.x;
  buff[1] = dir.y;
  buff[2] = dir.z;
  buff[3] = 1.0f;
  buff[4] = params->unknown3ec.r;
  buff[5] = params->unknown3ec.g;
  buff[6] = params->unknown3ec.b;
  buff[7] = 1.0f;
}

// The two vectors are transformed by the three rows copied at 0x1c.
void CloudUniform::createMdlPolyUniform(const CloudMdlParts *parts, const mm::Vec3 &a, const mm::Vec3 &b, const CMLObjData *data) {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 scale = parts->unknown80 * 0.05f;
  f32 factor = parts->unknown7c * 20.0f;
  f32 strength = parts->unknown94 * 6.0f;
  f32 *buff = static_cast<f32 *>(getBuff());
  buff[0] = parts->unknownb0;
  buff[1] = 1.0f / parts->unknownb0;
  buff[2] = 0.0f;
  buff[3] = 0.0f;
  f32 depthRange = params->unknown3d0 - params->unknown3cc;
  buff[4] = depthRange;
  f32 depthProduct = params->unknown3d0 * params->unknown3cc;
  buff[5] = depthProduct;
  buff[6] = params->unknown3d0;
  buff[7] = 0.0f;
  buff[8] = parts->unknown9c;
  buff[9] = parts->unknowna0;
  buff[0xa] = parts->unknowna4;
  buff[0xb] = strength;
  buff[0xc] = factor;
  buff[0xd] = scale;
  f32 range = parts->unknown8c * 8.0f;
  buff[0xe] = range;
  buff[0xf] = -parts->unknown90;
  f32 invX = 1.0f / parts->unknown84;
  f32 invY = 1.0f / parts->unknown88;
  f32 scaleX = invX * 0.05f;
  f32 scaleY = invY * 0.05f;
  buff[0x10] = scaleX;
  buff[0x11] = scaleY;
  buff[0x12] = parts->unknown98;
  buff[0x13] = 0.0f;
  buff[0x14] = a.x;
  buff[0x15] = a.y;
  buff[0x16] = a.z;
  buff[0x17] = params->unknown194;
  buff[0x18] = b.x;
  buff[0x19] = b.y;
  buff[0x1a] = b.z;
  buff[0x1b] = 0.0f;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      buff[0x1c + i * 4 + j] = data->unknown00[i][j];
    }
  }
  buff[0x28] = parts->unknown00.x;
  buff[0x29] = parts->unknown00.y;
  buff[0x2a] = parts->unknown00.z;
  buff[0x2b] = parts->unknown78;
  mm::Vec3 offset(params->unknown150.x - data->unknown50.x, params->unknown150.y - data->unknown50.y, params->unknown150.z - data->unknown50.z);
  mm::Vec3 offsetLocal;
  offsetLocal.x = offset.x * data->unknown00[0][0] + offset.y * data->unknown00[0][1] + offset.z * data->unknown00[0][2];
  offsetLocal.y = offset.x * data->unknown00[1][0] + offset.y * data->unknown00[1][1] + offset.z * data->unknown00[1][2];
  offsetLocal.z = offset.x * data->unknown00[2][0] + offset.y * data->unknown00[2][1] + offset.z * data->unknown00[2][2];
  buff[0x2c] = offsetLocal.x;
  buff[0x2d] = offsetLocal.y;
  buff[0x2e] = offsetLocal.z;
  buff[0x2f] = 0.0f;
  mm::Vec3 lightLocal;
  lightLocal.x = data->unknown00[0][0] * params->unknown400.x + data->unknown00[0][1] * params->unknown400.y + data->unknown00[0][2] * params->unknown400.z;
  lightLocal.y = params->unknown400.x * data->unknown00[1][0] + params->unknown400.y * data->unknown00[1][1] + params->unknown400.z * data->unknown00[1][2];
  lightLocal.z = params->unknown400.x * data->unknown00[2][0] + params->unknown400.y * data->unknown00[2][1] + params->unknown400.z * data->unknown00[2][2];
  buff[0x30] = lightLocal.x;
  buff[0x31] = lightLocal.y;
  buff[0x32] = lightLocal.z;
  buff[0x33] = 0.0f;
  // A loop changes the register of the third product at 0x71007c1350.
  auto setScaled = [scale, buff, data](int i) {
    f32 scaled = scale * data->unknown60[i];
    buff[0x34 + i] = scaled;
  };
  setScaled(0);
  setScaled(1);
  setScaled(2);
  setScaled(3);
  buff[0x38] = data->unknown60[0];
  buff[0x39] = data->unknown60[2];
  buff[0x3a] = data->unknown60[1];
  buff[0x3b] = data->unknown60[3];
}

// Two model colours, the position, then three model colours.
void CloudUniform::createMdlColUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  buff[0] = params->unknown360;
  buff[1] = params->unknown364;
  buff[2] = params->unknown368;
  buff[3] = 1.0f;
  buff[4] = params->unknown36c;
  buff[5] = params->unknown370;
  buff[6] = params->unknown374;
  buff[7] = 1.0f;
  buff[8] = params->unknown150.x;
  buff[9] = params->unknown150.y;
  buff[0xa] = params->unknown150.z;
  buff[0xb] = 0.0f;
  buff[0xc] = params->unknown3e0.r;
  buff[0xd] = params->unknown3e0.g;
  buff[0xe] = params->unknown3e0.b;
  buff[0xf] = 0.0f;
  buff[0x10] = params->unknown3ec.r;
  buff[0x11] = params->unknown3ec.g;
  buff[0x12] = params->unknown3ec.b;
  buff[0x13] = 0.0f;
  buff[0x14] = params->unknown400.x;
  buff[0x15] = params->unknown400.y;
  buff[0x16] = params->unknown400.z;
  buff[0x17] = 0.0f;
}

// 0x71007b9bb0. Model position uniform: view projection, the product of view projection and the
// sky matrix, the depth range and the main reduction target size with its reciprocals.
// The matrix product calls unknown009 directly so the aliasing check compares the model matrix
// first, as in the game; the transpose call takes the returned reference without a copy.
void CloudUniform::createMdlPosUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  grlib::ShdMat44TransposeMat44(buff, params->unknown50);
  mm::Mat44 matrix;
  grlib::ShdMat44TransposeMat44(buff + 0x10, matrix.unknown009(params->unknown50, params->unknownd0));
  buff[0x20] = params->unknown3d0 - params->unknown3cc;
  buff[0x21] = params->unknown3d0 * params->unknown3cc;
  buff[0x22] = params->unknown3d0;
  buff[0x23] = 0.0f;
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  f32 width = static_cast<f32>(reduction->unknown1720.unknownbc);
  f32 height = static_cast<f32>(reduction->unknown1720.unknownc0);
  buff[0x24] = width;
  buff[0x25] = height;
  buff[0x26] = 1.0f / width;
  buff[0x27] = 1.0f / height;
}

// Inferred Gaussian weight, original name unknown. Both kernels (0x71007c141c, 0x71007c1558) negate the numerator and double rho with fadd, unlike gaussianDistribution (0x71007c13a0).
static f32 unknown004(f32 x, f32 y, f32 rho) {
  f32 g = 1.0f / sqrtf(rho * 6.2831855f * rho);
  g *= expf(-(x * x + y * y) / (2.0f * rho * rho));
  return g;
}

// Inferred role: fill the offsets and unnormalized weights; original name unknown.
template <bool Horizontal> static int unknown005(f32 texel, int count, f32 *offsets, f32 rho, f32 &sum) {
  sum = 0.0f;
  int taps = 0;
  int index = 0;
  for (int i = -count; i <= count; i++) {
    offsets[index] = Horizontal ? texel * static_cast<f32>(i) : 0.0f;
    offsets[index + 1] = Horizontal ? 0.0f : texel * static_cast<f32>(i);
    f32 &weight = offsets[index + 2];
    weight = unknown004(static_cast<f32>(i), 0.0f, rho);
    sum += weight;
    index += 4;
    taps++;
  }
  return taps;
}

// The kernels take count in w1 and offsets in x2 (x0 is this), and form the weight address before sqrtf.
void CloudUniform::getSampleOffsets_GaussBlur_Horizontally(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho) {
  f32 sum;
  int taps = unknown005<true>(1.0f / width, count, offsets, rho, sum);
  for (int i = 0; i < taps; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / sum * multiplier;
  }
}

void CloudUniform::getSampleOffsets_GaussBlur_Verticaly(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho) {
  f32 sum;
  int taps = unknown005<false>(1.0f / height, count, offsets, rho, sum);
  for (int i = 0; i < taps; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / sum * multiplier;
  }
}

// Five-tap Gaussian blur kernel: per-tap offsets scaled by the horizontal or vertical
// CloudCalcParams scale, and unit-sigma weights normalized by their sum.
void CloudUniform::createBlurUniform(bool horizontal) {
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  CloudCalcParams *params = objMan->unknown38;
  CloudObjReduction *reduction = objMan->unknown40;
  f32 *buff = static_cast<f32 *>(getBuff());
  buff[0] = 1.0f / static_cast<f32>(reduction->unknown70.unknownbc);
  buff[1] = 1.0f / static_cast<f32>(reduction->unknown70.unknownc0);
  buff[2] = 0.0f;
  buff[3] = 0.0f;
  if (horizontal) {
    getSampleOffsets_GaussBlur_Horizontally(params->unknown1a4 * static_cast<f32>(reduction->unknown70.unknownbc), static_cast<f32>(reduction->unknown70.unknownc0), 2, buff + 4, 1.0f, 1.0f);
  } else {
    getSampleOffsets_GaussBlur_Verticaly(static_cast<f32>(reduction->unknown70.unknownbc), static_cast<f32>(reduction->unknown70.unknownc0) * params->unknown1a8, 2, buff + 4, 1.0f, 1.0f);
  }
}

} // namespace cloud
