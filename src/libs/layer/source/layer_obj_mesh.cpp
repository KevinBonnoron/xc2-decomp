#include "layer/layer_obj_mesh.h"

#include <math.h>
#include <stdio.h>

#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_vtx_instans.h"
#include "layer/layer_acc_def_obj.h"
#include "layer/layer_manager.h"
#include "layer/layer_obj.h"
#include "layer/layer_obj_draw.h"
#include "layer/layer_obj_util.h"
#include "layer/layer_res_node.h"
#include "layer/layer_shd_manager.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"

namespace layer {

// Inferred layout of a number character instance (stride 0x24 in LayerObjMesh::call_uniform_number); original type and member names unknown.
struct unknown022 {
  f32 unknown00[2]; // Inferred role: size; original member name unknown.
  f32 unknown08;    // Inferred role: x offset; original member name unknown.
  f32 unknown0c;    // Inferred role: y offset; original member name unknown.
  f32 unknown10[4]; // Inferred role: uv rect; original member name unknown.
  u32 unknown20;    // Inferred role: color; original member name unknown.
};

static_assert(sizeof(unknown022) == 0x24, "");

// Inferred layout of the window data of call_uniform_win; original type and member names unknown.
struct unknown027 {
  u16 unknown00; // Inferred role: border width; original member name unknown.
  u16 unknown02; // Inferred role: border height; original member name unknown.
  u16 unknown04; // Inferred role: image width; original member name unknown.
  u16 unknown06; // Inferred role: image height; original member name unknown.
};

LayerObjMesh::LayerObjMesh() {}

// The mul colour locals are the debug-value case of decision 57 (0x7100902e38, 0x7100902e68): the game keeps s0 for all four products; with
// and without the locals the IR and every machine pass up to "A57 FP Anti-dependency breaker" are identical (-mllvm -print-after-all, DBG_VALUE,
// debug locations and vreg numbers stripped), and only the breaker gives s1 to the second and fourth product without them.
void LayerObjMesh::updateMeshUniformBlock(LayerArgMdlRenInf &info) {
  if (info.m_layerResNode->unknown36 & 0x1) {
    *info.unknown00 &= ~0x1;
    return;
  }
  *info.unknown00 |= 0x1;
  info.unknown30 = static_cast<f32 *>(info.unknown08->getBuff());
  (this->*s_pCallUniform[info.m_lyrMeshData->unknown03])(info);
  f32 *uniform = info.unknown30;
  f32 mulR = info.m_layerResNode->unknown18[0] * info.m_layerResColor->m_mulCol.r;
  uniform[0] = mulR;
  f32 mulG = info.m_layerResNode->unknown18[1] * info.m_layerResColor->m_mulCol.g;
  uniform[1] = mulG;
  f32 mulB = info.m_layerResNode->unknown18[2] * info.m_layerResColor->m_mulCol.b;
  uniform[2] = mulB;
  f32 mulA = info.m_layerResNode->unknown18[3] * info.m_layerResColor->m_mulCol.a;
  uniform[3] = mulA;
  uniform[4] = info.m_layerResNode->unknown28[0] + info.m_layerResColor->m_addCol.r;
  uniform[5] = info.m_layerResNode->unknown28[1] + info.m_layerResColor->m_addCol.g;
  uniform[6] = info.m_layerResNode->unknown28[2] + info.m_layerResColor->m_addCol.b;
  uniform[7] = 0.0f;
  info.unknown30 += 8;
  if (info.m_lyrMeshData->unknown00 & 0x20) {
    f32 *gauge = info.unknown30;
    if (unknown2a8 != LAYER_GAUGE_NONE) {
      for (s32 i = 0; i < 8; i++) {
        gauge[i] = 0.0f;
      }
      switch (unknown2a8) {
      case LAYER_GAUGE_UNKNOWN_1:
        gauge[0] = unknown2a0;
        gauge[2] = -1.0f;
        gauge[4] = 1.0f;
        break;
      case LAYER_GAUGE_UNKNOWN_2:
        gauge[1] = unknown2a0;
        gauge[3] = -1.0f;
        gauge[5] = 1.0f;
        break;
      case LAYER_GAUGE_UNKNOWN_3:
        gauge[0] = unknown2a0;
        gauge[2] = 1.0f;
        break;
      case LAYER_GAUGE_UNKNOWN_4:
        gauge[1] = unknown2a0;
        gauge[3] = 1.0f;
        break;
      }
    }
    info.unknown30 += 8;
  }
  info.unknown08->updateData();
}

f32 LayerObjMesh::getWinSclW(const LayerResMatrix &matrix) const { return sqrtf(matrix.unknown08 * matrix.unknown08 + matrix.unknown10 * matrix.unknown10); }

f32 LayerObjMesh::getWinSclH(const LayerResMatrix &matrix) const { return sqrtf(matrix.unknown0c * matrix.unknown0c + matrix.unknown14 * matrix.unknown14); }

void LayerObjMesh::call_uniform_def(LayerArgMdlRenInf &info) {
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  LayerObjUtil::updateUvCalcUniformBlock(info.unknown30, m_layerResUvParam, unknowna8);
  info.unknown30 += 8;
}

void LayerObjMesh::call_uniform_win(LayerArgMdlRenInf &info) {
  LayerResMatrix matrix;
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, matrix, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  const unknown027 *window = reinterpret_cast<const unknown027 *>(unknown298->unknown30 + info.m_lyrMeshData->unknown04);
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  f32 scaleW = 1.0f / getWinSclW(matrix) * shader->unknown56c;
  f32 scaleH = 1.0f / getWinSclH(matrix) * shader->unknown570;
  f32 borderW = window->unknown00;
  f32 borderH = window->unknown02;
  f32 inverse = 1.0f / (shader->unknown564 * 0.5f);
  f32 width = inverse * ((m_layerResDispInfo.unknown00 - m_layerResDispInfo.unknown08.x) * shader->m_screenWidth) - window->unknown00 * 2;
  f32 height = inverse * ((m_layerResDispInfo.unknown04 - m_layerResDispInfo.unknown08.y) * shader->m_screenHeight) - window->unknown02 * 2;
  if (width < 0.0f) {
    borderW += width * 0.5f;
  }
  if (height < 0.0f) {
    borderH += height * 0.5f;
  }
  f32 innerWidth = mm::max(width, 0.0f);
  f32 innerHeight = mm::max(height, 0.0f);
  borderW *= scaleW;
  borderH *= scaleH;
  f32 edgeW = scaleW * innerWidth;
  f32 edgeH = scaleH * innerHeight;
  f32 *uniform = info.unknown30;
  uniform[0] = borderW;
  uniform[1] = borderH;
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  uniform[4] = borderW;
  uniform[5] = edgeH;
  uniform[6] = 0.0f;
  uniform[7] = borderH;
  uniform[8] = borderW;
  uniform[9] = borderH;
  uniform[10] = 0.0f;
  uniform[11] = edgeH + borderH;
  uniform[12] = edgeW;
  uniform[13] = borderH;
  uniform[14] = borderW;
  uniform[15] = 0.0f;
  uniform[16] = edgeW;
  uniform[17] = borderH;
  uniform[18] = borderW;
  uniform[19] = edgeH + borderH;
  uniform[20] = borderW;
  uniform[21] = borderH;
  uniform[22] = edgeW + borderW;
  uniform[23] = 0.0f;
  uniform[24] = borderW;
  uniform[25] = edgeH;
  uniform[26] = edgeW + borderW;
  uniform[27] = borderH;
  uniform[28] = borderW;
  uniform[29] = borderH;
  uniform[30] = edgeW + borderW;
  uniform[31] = edgeH + borderH;
  uniform[32] = edgeW;
  uniform[33] = edgeH;
  uniform[34] = borderW;
  uniform[35] = borderH;
  uniform += 36;
  for (s32 i = 0; i < 8; i++, uniform += 4) {
    uniform[0] = 1.0f;
    uniform[1] = 1.0f;
    uniform[2] = 0.0f;
    uniform[3] = 0.0f;
  }
  f32 ratioW = innerWidth / window->unknown04;
  f32 ratioH = innerHeight / window->unknown06;
  uniform[0] = ratioW;
  uniform[1] = ratioH;
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  info.unknown30 += 72;
}

// Inferred layout of the window data of setUniformWinGaX and setUniformWinGaY; original type and member names unknown.
struct unknown030 {
  u16 unknown00; // Inferred role: left border width; original member name unknown.
  u16 unknown02; // Inferred role: image height; original member name unknown.
  u16 unknown04; // Inferred role: right border width; original member name unknown.
  u16 unknown06; // Inferred role: bottom border height in setUniformWinGaY; original member name unknown.
  u16 unknown08; // Inferred role: image width; original member name unknown.
  u16 unknown0a; // Inferred role: image height in setUniformWinGaY; original member name unknown.
};

static_assert(offsetof(unknown030, unknown06) == 0x6, "");
static_assert(offsetof(unknown030, unknown0a) == 0xa, "");
static_assert(sizeof(unknown030) == 0xc, "");

void LayerObjMesh::setUniformWinGaX(LayerArgMdlRenInf &info, bool isScale) {
  LayerResMatrix matrix;
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, matrix, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  const unknown030 *window = reinterpret_cast<const unknown030 *>(unknown298->unknown30 + info.m_lyrMeshData->unknown04);
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  f32 scaleW = 1.0f / getWinSclW(matrix) * shader->unknown56c;
  f32 scaleH = 1.0f / getWinSclH(matrix) * shader->unknown570;
  f32 inverse = 1.0f / (shader->unknown564 * 0.5f);
  f32 borderL = window->unknown00;
  f32 height = inverse * ((m_layerResDispInfo.unknown04 - m_layerResDispInfo.unknown08.y) * shader->m_screenHeight);
  f32 ratio = height / window->unknown02;
  f32 innerHeight = mm::max(height, 0.0f);
  f32 edgeH = scaleH * innerHeight;
  borderL *= ratio;
  f32 borderR = window->unknown04 * ratio;
  f32 width = inverse * ((m_layerResDispInfo.unknown00 - m_layerResDispInfo.unknown08.x) * shader->m_screenWidth);
  width -= borderL + borderR;
  if (width < 0.0f) {
    borderL += width * 0.5f;
  }
  f32 innerWidth = mm::max(width, 0.0f);
  borderL *= scaleW;
  borderR *= scaleW;
  f32 edgeW = scaleW * innerWidth;
  f32 *uniform = info.unknown30;
  uniform[0] = borderL;
  uniform[1] = edgeH;
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  uniform[4] = borderR;
  uniform[5] = edgeH;
  uniform[6] = edgeW + borderL;
  uniform[7] = 0.0f;
  uniform[8] = edgeW;
  uniform[9] = edgeH;
  uniform[10] = borderL;
  uniform[11] = 0.0f;
  uniform += 36;
  for (s32 i = 0; i < 2; i++, uniform += 4) {
    uniform[0] = 1.0f;
    uniform[1] = 1.0f;
    uniform[2] = 0.0f;
    uniform[3] = 0.0f;
  }
  f32 ratioW = 1.0f;
  if (!isScale) {
    ratioW = innerWidth / window->unknown08;
  }
  uniform[0] = ratioW;
  uniform[1] = 1.0f;
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  info.unknown30 += 72;
}

void LayerObjMesh::setUniformWinGaY(LayerArgMdlRenInf &info, bool isScale) {
  LayerResMatrix matrix;
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, matrix, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  const unknown030 *window = reinterpret_cast<const unknown030 *>(unknown298->unknown30 + info.m_lyrMeshData->unknown04);
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  f32 scaleW = 1.0f / getWinSclW(matrix) * shader->unknown56c;
  f32 scaleH = 1.0f / getWinSclH(matrix) * shader->unknown570;
  f32 inverse = 1.0f / (shader->unknown564 * 0.5f);
  f32 borderT = window->unknown02;
  f32 borderB = window->unknown06;
  f32 width = inverse * ((m_layerResDispInfo.unknown00 - m_layerResDispInfo.unknown08.x) * shader->m_screenWidth);
  f32 height = inverse * ((m_layerResDispInfo.unknown04 - m_layerResDispInfo.unknown08.y) * shader->m_screenHeight);
  f32 ratio = width / window->unknown00;
  borderT *= ratio;
  borderB *= ratio;
  height -= borderT + borderB;
  f32 innerWidth = mm::max(width, 0.0f);
  f32 edgeW = scaleW * innerWidth;
  f32 scaledBorderB = borderB * scaleH;
  if (height < 0.0f) {
    borderT += height * 0.5f;
  }
  f32 innerHeight = mm::max(height, 0.0f);
  borderT *= scaleH;
  f32 edgeH = scaleH * innerHeight;
  f32 *uniform = info.unknown30;
  uniform[0] = edgeW;
  uniform[1] = borderT;
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  uniform[4] = edgeW;
  uniform[5] = scaledBorderB;
  uniform[6] = 0.0f;
  uniform[7] = edgeH + borderT;
  uniform[8] = edgeW;
  uniform[9] = edgeH;
  uniform[10] = 0.0f;
  uniform[11] = borderT;
  uniform += 36;
  for (s32 i = 0; i < 2; i++, uniform += 4) {
    uniform[0] = 1.0f;
    uniform[1] = 1.0f;
    uniform[2] = 0.0f;
    uniform[3] = 0.0f;
  }
  f32 ratioH = 1.0f;
  if (!isScale) {
    ratioH = innerHeight / window->unknown0a;
  }
  uniform[0] = 1.0f;
  uniform[1] = ratioH;
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  info.unknown30 += 72;
}

void LayerObjMesh::call_uniform_icon(LayerArgMdlRenInf &info) {
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  if (unknown2a4 >= unknown2a6) {
    unknown2a4 = unknown2a6 - 1;
  }
  f32 *uniform = info.unknown30;
  const unknown018 *icon = reinterpret_cast<const unknown018 *>(static_cast<const u8 *>(m_resData) + static_cast<const unknown013 *>(m_resData)->unknown2c);
  const unknown021 *uv = reinterpret_cast<const unknown021 *>(reinterpret_cast<const u8 *>(icon) + icon->unknown18) + unknown2a4;
  uniform[0] = uv->unknown00[0];
  uniform[1] = uv->unknown00[1];
  uniform[2] = 0.0f;
  uniform[3] = 0.0f;
  uniform[4] = uv->unknown08[0];
  uniform[5] = uv->unknown08[1];
  uniform[6] = uv->unknown08[2];
  uniform[7] = uv->unknown08[3];
  info.unknown30 += 8;
}

void LayerObjMesh::call_uniform_number(LayerArgMdlRenInf &info) {
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  unknown298->unknown78->unknown08 = 0;
  const unknown018 *icon = reinterpret_cast<const unknown018 *>(static_cast<const u8 *>(m_resData) + static_cast<const unknown013 *>(m_resData)->unknown2c);
  const unknown021 *uvs = reinterpret_cast<const unknown021 *>(reinterpret_cast<const u8 *>(icon) + icon->unknown18);
  char text[32];
  snprintf(text, sizeof(text), "%.2f", unknown2a0);
  unknown298->unknown78->unknown00->beginInstansBuff();
  unknown022 *instances = static_cast<unknown022 *>(unknown298->unknown78->unknown00->getNextInstansBuff());
  f32 width = 0.0f;
  u32 size = 0;
  for (s32 i = 0; i < 32; i++) {
    s32 index;
    if (text[i] == '.') {
      index = 11;
    } else if (text[i] >= '0' && text[i] <= '9') {
      index = text[i] - '0';
    } else {
      break;
    }
    const unknown021 *uv = &uvs[index];
    unknown022 *instance = &instances[i];
    width += uv->unknown00[0];
    instance->unknown00[0] = uv->unknown00[0];
    instance->unknown00[1] = uv->unknown00[1];
    instance->unknown08 = i * uv->unknown00[0];
    instance->unknown0c = 0.0f;
    instance->unknown10[0] = uv->unknown08[0];
    instance->unknown10[1] = uv->unknown08[1];
    instance->unknown10[2] = uv->unknown08[2];
    instance->unknown10[3] = uv->unknown08[3];
    instance->unknown20 = 0xffffffff;
    size += sizeof(unknown022);
    unknown298->unknown78->unknown08++;
  }
  unknown022 *instance = instances;
  for (u32 i = 0; i < unknown298->unknown78->unknown08; i++, instance++) {
    instance->unknown08 -= width;
  }
  unknown298->unknown78->unknown00->unknown08 += size;
  unknown298->unknown78->unknown00->updateInstansBuff();
}

void LayerObjMesh::call_uniform_uvscl(LayerArgMdlRenInf &info) {
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  LayerObjUtil::updateUvCalcUniformBlock(info.unknown30, m_layerResUvParam, unknowna8);
  info.unknown30 += 8;
}

void LayerObjMesh::call_uniform_noImage(LayerArgMdlRenInf &info) {
  // The game passes the mesh node itself where updatePosMatrixUniformBlock expects a matrix.
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
}

void LayerObjMesh::call_uniform_win_ga_X(LayerArgMdlRenInf &info) { setUniformWinGaX(info, false); }

void LayerObjMesh::call_uniform_win_ga_Y(LayerArgMdlRenInf &info) { setUniformWinGaY(info, false); }

void LayerObjMesh::call_uniform_win_height(LayerArgMdlRenInf &info) { setUniformWinHeight(info, false); }

void LayerObjMesh::call_uniform_win_sclga_X(LayerArgMdlRenInf &info) { setUniformWinGaX(info, true); }

void LayerObjMesh::call_uniform_win_sclga_Y(LayerArgMdlRenInf &info) { setUniformWinGaY(info, true); }

void LayerObjMesh::call_uniform_win_sclheight(LayerArgMdlRenInf &info) { setUniformWinHeight(info, true); }

void LayerObjMesh::call_uniform_hdr(LayerArgMdlRenInf &info) {
  LayerObjUtil::updatePosMatrixUniformBlock(info.unknown30, reinterpret_cast<const LayerResMatrix *>(info.m_layerResNode), *info.m_layerResMatrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  info.unknown30 += 8;
  LayerObjUtil::updateUvCalcUniformBlock(info.unknown30, m_layerResUvParam, unknowna8);
  info.unknown30 += 8;
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  f32 width = shader->unknown368.getWidth();
  f32 *uniform = info.unknown30;
  uniform[0] = (width - 1.0f) / width;
  uniform[1] = 1.0f / (width + width);
  uniform[2] = 0.0f;
  uniform[3] = 1.0f / shader->m_gamma;
  info.unknown30 += 4;
}

} // namespace layer
