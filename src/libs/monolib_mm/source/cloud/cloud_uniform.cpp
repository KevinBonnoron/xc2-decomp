#include "cloud/cloud_uniform.h"

#include <math.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "dr/dr_draw_work_info.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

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

// Sky sphere vertex uniform: two matrices (unknown90 and unknownd0, the latter twice), the sky
// colour at 0x30 and unknown3d0 scaled by 0.9.
void CloudUniform::createSkyVertexUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  grlib::ShdMat44TransposeMat44(buff, params->unknown90);
  grlib::ShdMat44TransposeMat44(buff + 0x10, params->unknownd0);
  grlib::ShdMat44TransposeMat44(buff + 0x20, params->unknownd0);
  buff[0x30] = params->unknown150;
  buff[0x31] = params->unknown154;
  buff[0x32] = params->unknown158;
  buff[0x33] = params->unknown3d0 * 0.9f;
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
  buff[0x48] = params->unknown180;
  buff[0x49] = 0.0f;
  buff[0x4a] = params->unknown188;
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

// unknown400..408 used as a light direction (rotated by the view matrix and normalized), then
// unknown3ec..3f4 used as the three light colours.
void CloudUniform::createLightUniform() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  f32 *buff = static_cast<f32 *>(getBuff());
  const mm::Mat44 &mat = params->unknown50;
  mm::Vec3 dir;
  dir.x = params->unknown400 * mat.rows[0][0] + params->unknown404 * mat.rows[1][0] + params->unknown408 * mat.rows[2][0];
  dir.y = params->unknown400 * mat.rows[0][1] + params->unknown404 * mat.rows[1][1] + params->unknown408 * mat.rows[2][1];
  dir.z = params->unknown400 * mat.rows[0][2] + params->unknown404 * mat.rows[1][2] + params->unknown408 * mat.rows[2][2];
  dir.unknown001();
  buff[0] = dir.x;
  buff[1] = dir.y;
  buff[2] = dir.z;
  buff[3] = 1.0f;
  buff[4] = params->unknown3ec;
  buff[5] = params->unknown3f0;
  buff[6] = params->unknown3f4;
  buff[7] = 1.0f;
}

// Two model colours, the sky colour, then three model colours.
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
  f32 sum = 0.0f;
  if (horizontal) {
    f32 step = 1.0f / (params->unknown1a4 * static_cast<f32>(reduction->unknown70.unknownbc));
    for (int i = -2; i <= 2; i++) {
      buff[4 + (i + 2) * 4] = step * static_cast<f32>(i);
      buff[5 + (i + 2) * 4] = 0.0f;
      f32 weight = gaussianDistribution(static_cast<f32>(i), 0.0f, 1.0f);
      buff[6 + (i + 2) * 4] = weight;
      sum += weight;
    }
  } else {
    f32 step = 1.0f / (static_cast<f32>(reduction->unknown70.unknownc0) * params->unknown1a8);
    for (int i = -2; i <= 2; i++) {
      buff[4 + (i + 2) * 4] = 0.0f;
      buff[5 + (i + 2) * 4] = step * static_cast<f32>(i);
      f32 weight = gaussianDistribution(0.0f, static_cast<f32>(i), 1.0f);
      buff[6 + (i + 2) * 4] = weight;
      sum += weight;
    }
  }
  f32 *weight = buff + 6;
  for (int i = 0; i < 5; i++) {
    *weight /= sum;
    weight += 4;
  }
}

} // namespace cloud
