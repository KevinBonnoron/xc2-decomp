#include "cloud/cloud_uniform.h"

#include <math.h>

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_parts.h"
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

// Inferred layout of the particle-calculation uniform block; original type name unknown.
struct unknown003 {
  f32 unknown00[0x10]; // Inferred role: transpose of unknownd0; original member name unknown.
  f32 unknown40[0x10]; // Inferred role: transpose of unknown110; original member name unknown.
  f32 unknown80;       // Inferred role: zeroed word; original member name unknown.
  f32 unknown84;       // Inferred role: zeroed word; original member name unknown.
  u32 unknown88;       // Inferred role: zeroed word; original member name unknown.
  u32 unknown8c;       // Inferred role: width argument; original member name unknown.
  f32 unknown90;       // Inferred role: texture width scaled by 1/32; original member name unknown.
  f32 unknown94;       // Inferred role: texture height scaled by 1/32; original member name unknown.
  f32 unknown98;       // Inferred role: texture width; original member name unknown.
  f32 unknown9c;       // Inferred role: texture height; original member name unknown.
  f32 unknowna0;       // Inferred role: -0.5 constant; original member name unknown.
  f32 unknowna4;       // Inferred role: -0.5 constant; original member name unknown.
  f32 unknowna8;       // Inferred role: reciprocal texture width; original member name unknown.
  f32 unknownac;       // Inferred role: reciprocal texture height; original member name unknown.
  f32 unknownb0;       // Inferred role: tile-rounded width; original member name unknown.
  f32 unknownb4;       // Inferred role: tile-rounded height; original member name unknown.
  f32 unknownb8;       // Inferred role: reciprocal twice the tile-rounded width; original member name unknown.
  f32 unknownbc;       // Inferred role: reciprocal twice the tile-rounded height; original member name unknown.
  f32 unknownc0;       // Inferred role: first plane colour red; original member name unknown.
  f32 unknownc4;       // Inferred role: first plane colour green; original member name unknown.
  f32 unknownc8;       // Inferred role: first plane colour blue; original member name unknown.
  f32 unknowncc;       // Inferred role: 1.0 constant; original member name unknown.
  f32 unknownd0;       // Inferred role: second plane colour red; original member name unknown.
  f32 unknownd4;       // Inferred role: second plane colour green; original member name unknown.
  f32 unknownd8;       // Inferred role: second plane colour blue; original member name unknown.
  f32 unknowndc;       // Inferred role: 1.0 constant; original member name unknown.
};

static_assert(offsetof(unknown003, unknown40) == 0x40, "");
static_assert(offsetof(unknown003, unknown80) == 0x80, "");
static_assert(offsetof(unknown003, unknown8c) == 0x8c, "");
static_assert(offsetof(unknown003, unknowndc) == 0xdc, "");
static_assert(sizeof(unknown003) == 0xe0, "");

// Inferred layout of the model part source record consumed by createMdlPolyUniform; original type
// name and member names unknown. Evidence: createMdlPolyUniform 0x71007c1088 reads the three
// 0x10-byte vectors at 0x00/0x10/0x20 (dot products at 0xb0..0xc8), a vector at 0x50, and four
// floats at 0x60..0x6c (scaled and reordered at 0xd0..0xec).
struct CMLObjData {
  mm::Vec3 unknown00;
  mm::Vec3 unknown10;
  mm::Vec3 unknown20;
  u8 _30[0x50 - 0x30];
  mm::Vec3 unknown50;
  f32 unknown60;
  f32 unknown64;
  f32 unknown68;
  f32 unknown6c;
};

static_assert(offsetof(CMLObjData, unknown10) == 0x10, "");
static_assert(offsetof(CMLObjData, unknown20) == 0x20, "");
static_assert(offsetof(CMLObjData, unknown50) == 0x50, "");
static_assert(offsetof(CMLObjData, unknown60) == 0x60, "");
static_assert(offsetof(CMLObjData, unknown6c) == 0x6c, "");
static_assert(sizeof(CMLObjData) == 0x70, "");

// Inferred view of CloudMdlParts fields read as f32 by createMdlPolyUniform; the header fields
// are still typed u32 because setMdl copies raw words. Offsets are checked against CloudMdlParts.
struct unknown007 {
  f32 unknown00;
  f32 unknown04;
  f32 unknown08;
  u8 _0c[0x78 - 0x0c];
  f32 unknown78;
  f32 unknown7c;
  f32 unknown80;
  f32 unknown84;
  f32 unknown88;
  f32 unknown8c;
  f32 unknown90;
  f32 unknown94;
  f32 unknown98;
  f32 unknown9c;
  f32 unknowna0;
  f32 unknowna4;
  u8 _a8[0xb0 - 0xa8];
  f32 unknownb0;
};

static_assert(offsetof(unknown007, unknown00) == offsetof(CloudMdlParts, unknown00), "");
static_assert(offsetof(unknown007, unknown78) == offsetof(CloudMdlParts, unknown78), "");
static_assert(offsetof(unknown007, unknown7c) == offsetof(CloudMdlParts, unknown7c), "");
static_assert(offsetof(unknown007, unknown80) == offsetof(CloudMdlParts, unknown80), "");
static_assert(offsetof(unknown007, unknown94) == offsetof(CloudMdlParts, unknown94), "");
static_assert(offsetof(unknown007, unknownb0) == offsetof(CloudMdlParts, unknownb0), "");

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

// 0x71007bf61c. Sky uniform.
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
  grlib::ShdF32SetF32Array(buff + 8, &params->unknown150, 4);
  f32 scaleY = params->unknown344 * 10.0f;
  f32 scaleX = params->unknown340 * 10.0f;
  buff[0xc] = scaleX;
  buff[0xd] = scaleY;
  buff[0xe] = params->unknown348;
  buff[0xf] = params->unknown34c;
  buff[0x10] = params->unknown180;
  buff[0x11] = 0.0f;
  buff[0x12] = params->unknown188;
  buff[0x13] = 0.0f;
  buff[0x14] = pos.x;
  buff[0x15] = pos.y;
  buff[0x16] = pos.z;
  buff[0x17] = 0.0f;
  buff[0x18] = 0.0f;
  buff[0x19] = params->unknown318;
  buff[0x1a] = 0.0f;
  buff[0x1b] = 1.0f;
  f32 height = params->unknown318;
  f32 heightSq = height * height;
  f32 range = params->unknown31c;
  f32 radius = sqrtf((height + range) * (height + range) - heightSq);
  mm::Vec3 dir(radius, params->unknown318, 0.0f);
  dir.unknown001();
  f32 dirX = dir.x;
  buff[0x1c] = params->unknown318 + params->unknown31c;
  buff[0x1d] = params->unknown318 + 1.0f;
  buff[0x1e] = 1.0f / dirX;
  buff[0x1f] = 1.0f / radius;
  buff[0x20] = params->unknown3ec;
  buff[0x21] = params->unknown3f0;
  buff[0x22] = params->unknown3f4;
  buff[0x23] = 1.0f;
  buff[0x24] = params->unknown400;
  buff[0x25] = params->unknown404;
  buff[0x26] = params->unknown408;
  buff[0x27] = 1.0f;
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

// Gaussian weight used by the blur kernels: exp((x^2 + y^2) / (-2 sigma^2)) / sqrt(2 pi sigma^2).
f32 CloudUniform::gaussianDistribution(f32 x, f32 y, f32 sigma) {
  f32 g = 1.0f / sqrtf(sigma * 6.2831855f * sigma);
  g *= expf((x * x + y * y) / (sigma * -2.0f * sigma));
  return g;
}

// Inferred role: gaussian weight of the blur kernels, inlined into the two functions below; original name unknown.
// It cannot call gaussianDistribution because that body multiplies sigma by -2.0f while the game's blur code adds sigma + sigma.
static f32 unknown002(f32 x, f32 y, f32 rho) {
  f32 g = 1.0f / sqrtf(rho * 6.2831855f * rho);
  g *= expf(-(x * x + y * y) / (2.0f * rho * rho));
  return g;
}

// 0x71007c141c. The weight is bound by reference because the game computes the address `index | 2` before calling sqrtf/expf
// and keeps it in x24 (writing offsets[index + 2] directly, or a value local, fails to match).
void CloudUniform::getSampleOffsets_GaussBlur_Horizontally(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho) {
  f32 sum = 0.0f;
  int taps = 0;
  int index = 0;
  for (int i = -count; i <= count; i++) {
    offsets[index] = 1.0f / width * static_cast<f32>(i);
    offsets[index + 1] = 0.0f;
    f32 &weight = offsets[index + 2];
    weight = unknown002(static_cast<f32>(i), 0.0f, rho);
    sum += weight;
    index += 4;
    taps++;
  }
  for (int i = 0; i < taps; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / sum * multiplier;
  }
}

// 0x71007c1558. Same as getSampleOffsets_GaussBlur_Horizontally with the size and offset axis swapped.
void CloudUniform::getSampleOffsets_GaussBlur_Verticaly(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho) {
  f32 sum = 0.0f;
  int taps = 0;
  int index = 0;
  for (int i = -count; i <= count; i++) {
    offsets[index] = 0.0f;
    offsets[index + 1] = 1.0f / height * static_cast<f32>(i);
    f32 &weight = offsets[index + 2];
    weight = unknown002(static_cast<f32>(i), 0.0f, rho);
    sum += weight;
    index += 4;
    taps++;
  }
  for (int i = 0; i < taps; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / sum * multiplier;
  }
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

// Packed particle-calculation parameters: two transposed matrices, screen extents derived from the
// main render target texture, two rounded tile sizes and two colours.
void CloudUniform::createPartCalcUniform(u32 width, u32 height) {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  grlib::CGLibTextureBuffer *texture = params->unknown420->unknown70;
  unknown003 *buff = static_cast<unknown003 *>(getBuff());
  grlib::ShdMat44TransposeMat44(buff->unknown00, params->unknownd0);
  grlib::ShdMat44TransposeMat44(buff->unknown40, params->unknown110);
  buff->unknown80 = 0.0f;
  buff->unknown84 = 0.0f;
  buff->unknown88 = 0;
  buff->unknown8c = width;
  f32 texSize = texture->getWidth() * 0.03125f;
  buff->unknown90 = texSize;
  texSize = texture->getHeight() * 0.03125f;
  buff->unknown94 = texSize;
  buff->unknown98 = texture->getWidth();
  buff->unknown9c = texture->getHeight();
  buff->unknowna0 = -0.5f;
  buff->unknowna4 = -0.5f;
  buff->unknowna8 = 1.0f / texture->getWidth();
  buff->unknownac = 1.0f / texture->getHeight();
  f32 tileW = static_cast<f32>((texture->getWidth() + height - 1) / height * height);
  f32 tileH = static_cast<f32>((texture->getHeight() + height - 1) / height * height);
  buff->unknownb0 = tileW;
  buff->unknownb4 = tileH;
  buff->unknownb8 = 1.0f / (tileW * 2.0f);
  buff->unknownbc = 1.0f / (tileH * 2.0f);
  buff->unknownc0 = params->unknown1b8[0].r;
  buff->unknownc4 = params->unknown1b8[0].g;
  buff->unknownc8 = params->unknown1b8[0].b;
  buff->unknowncc = 1.0f;
  buff->unknownd0 = params->unknown1b8[1].r;
  buff->unknownd4 = params->unknown1b8[1].g;
  buff->unknownd8 = params->unknown1b8[1].b;
  buff->unknowndc = 1.0f;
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

// 0x71007c1088. Model polygon uniform: part transforms, the model matrices, both endpoints of the
// segment, the part record, the part colour and source matrix colours, and the scaled source
// transform. The six single-product locals (product, factor, scaled0..3) are the debug-value case
// of decisions 44 and 57: with and without them the IR is identical, but under -g their DBG_VALUEs
// between each fmul and its store make the A57 FP anti-dependency breaker keep the game's
// registers (without them the depth product is s3, the factor s3, the third scaled product s1,
// and the first colour row uses s4 with its last load after the fadd).
void CloudUniform::createMdlPolyUniform(const CloudMdlParts *parts, const mm::Vec3 &a, const mm::Vec3 &b, const CMLObjData *data) {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  const unknown007 *view = reinterpret_cast<const unknown007 *>(parts);
  f32 scale = view->unknown80 * 0.05f;
  f32 angle = view->unknown7c * 20.0f;
  f32 width = view->unknown94 * 6.0f;
  f32 *buff = static_cast<f32 *>(getBuff());
  buff[0x00] = view->unknownb0;
  buff[0x01] = 1.0f / view->unknownb0;
  buff[0x02] = 0.0f;
  buff[0x03] = 0.0f;
  buff[0x04] = params->unknown3d0 - params->unknown3cc;
  f32 product = params->unknown3d0 * params->unknown3cc;
  buff[0x05] = product;
  buff[0x06] = params->unknown3d0;
  buff[0x07] = 0.0f;
  buff[0x08] = view->unknown9c;
  buff[0x09] = view->unknowna0;
  buff[0x0a] = view->unknowna4;
  buff[0x0b] = width;
  buff[0x0c] = angle;
  buff[0x0d] = scale;
  f32 factor = view->unknown8c * 8.0f;
  buff[0x0e] = factor;
  buff[0x0f] = -view->unknown90;
  f32 inv84 = 1.0f / view->unknown84 * 0.05f;
  f32 inv88 = 1.0f / view->unknown88 * 0.05f;
  buff[0x10] = inv84;
  buff[0x11] = inv88;
  buff[0x12] = view->unknown98;
  buff[0x13] = 0.0f;
  buff[0x14] = a.x;
  buff[0x15] = a.y;
  buff[0x16] = a.z;
  buff[0x17] = params->unknown194;
  buff[0x18] = b.x;
  buff[0x19] = b.y;
  buff[0x1a] = b.z;
  buff[0x1b] = 0.0f;
  for (u32 i = 0; i < 12; i++) {
    buff[0x1c + i] = reinterpret_cast<const f32 *>(&data->unknown00)[i];
  }
  buff[0x28] = view->unknown00;
  buff[0x29] = view->unknown04;
  buff[0x2a] = view->unknown08;
  buff[0x2b] = view->unknown78;
  mm::Vec3 color(params->unknown150 - data->unknown50.x, params->unknown154 - data->unknown50.y, params->unknown158 - data->unknown50.z);
  mm::Vec3 colorResult(color.unknown005(data->unknown00), color.unknown005(data->unknown10), color.unknown005(data->unknown20));
  buff[0x2c] = colorResult.x;
  buff[0x2d] = colorResult.y;
  buff[0x2e] = colorResult.z;
  buff[0x2f] = 0.0f;
  f32 l0 = data->unknown00.x * params->unknown400 + data->unknown00.y * params->unknown404 + data->unknown00.z * params->unknown408;
  f32 l1 = data->unknown10.x * params->unknown400 + data->unknown10.y * params->unknown404 + data->unknown10.z * params->unknown408;
  f32 l2 = data->unknown20.x * params->unknown400 + data->unknown20.y * params->unknown404 + data->unknown20.z * params->unknown408;
  buff[0x30] = l0;
  buff[0x31] = l1;
  buff[0x32] = l2;
  buff[0x33] = 0.0f;
  f32 scaled0 = scale * data->unknown60;
  buff[0x34] = scaled0;
  f32 scaled1 = scale * data->unknown64;
  buff[0x35] = scaled1;
  f32 scaled2 = scale * data->unknown68;
  buff[0x36] = scaled2;
  f32 scaled3 = scale * data->unknown6c;
  buff[0x37] = scaled3;
  buff[0x38] = data->unknown60;
  buff[0x39] = data->unknown68;
  buff[0x3a] = data->unknown64;
  buff[0x3b] = data->unknown6c;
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
