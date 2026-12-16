#include "layer/layer_obj_font.h"

#include <math.h>

#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_vtx_one_instans.h"
#include "layer/layer_acc_font_obj.h"
#include "layer/layer_font_draw_buffer.h"
#include "layer/layer_font_icon_obj.h"
#include "layer/layer_font_style_obj.h"
#include "layer/layer_manager.h"
#include "layer/layer_obj_util.h"
#include "layer/layer_render_view.h"
#include "mm_math/mm_mat33.h"
#include "mtl/mem_manager.h"

namespace layer {

LayerObjFont::LayerObjFont() {
  unknown250 = nullptr;
  unknown258[0] = nullptr;
  unknown258[1] = nullptr;
  unknown268 = nullptr;
  m_layerResViewPortInfo = nullptr;
  m_layerFontResObj = nullptr;
  m_layerFontStyleObj = nullptr;
  unknown288 = nullptr;
  m_colorMap = nullptr;
  unknown298 = 0;
  unknown29c = 0;
  m_fontPixelX = 0;
  m_fontPixelY = 0;
  m_fontPixelWidth = 0;
  m_fontPixelHeight = 0;
  m_horizontal = 0;
  m_vertical = 0;
  m_displayArea = 0;
  m_dispSetting = 0;
  m_slopeRot = 0.0f;
  unknown2bc = 0;
  m_borderWeight = 0.0f;
  unknown2c4[0] = 0.0f;
  unknown2c4[1] = 0.0f;
}

void LayerObjFont::workPartsRelease(LayerResFontInfo *&info) {
  info->unknown60->~CGLibVtxOneInstans();
  info->unknown68->~CGLibDblUniformBlock();
  if (info != nullptr) {
    mtl::MemManager::deallocate(info, 0, false);
    info = nullptr;
  }
}

void LayerObjFont::workRelease() {
  if (unknown250 != nullptr) {
    workPartsRelease(unknown250);
  }
  if (unknown258[0] != nullptr) {
    workPartsRelease(unknown258[0]);
  }
  if (unknown258[1] != nullptr) {
    workPartsRelease(unknown258[1]);
  }
  if (unknown268 != nullptr) {
    workPartsRelease(unknown268);
  }
}

void LayerObjFont::setMsg(const u8 *text, const LayerFontResObj *res, const LayerFontStyleObj *style, const LayerFontIconObj *icon, u32 flags) {
  if (unknown258[LayerManager::s_nStkIdx] != nullptr) {
    workPartsRelease(unknown258[LayerManager::s_nStkIdx]);
  }
  m_layerFontResObj = res;
  m_layerFontStyleObj = style;
  unknown298 = flags;
  unknown288 = icon;
  LayerFontDrawBuffer buffer(res, style, style->getStyleData(flags), unknown288, static_cast<LayerFontSetting>(m_dispSetting), this);
  buffer.unknown4a0 = m_horizontal;
  buffer.unknown4a4 = m_vertical;
  unknown258[LayerManager::s_nStkIdx] = buffer.createChar(text);
}

void LayerObjFont::setMsg(const wchar_t *text, const LayerFontResObj *res, const LayerFontStyleObj *style, const LayerFontIconObj *icon, u32 flags) {
  if (unknown258[LayerManager::s_nStkIdx] != nullptr) {
    workPartsRelease(unknown258[LayerManager::s_nStkIdx]);
  }
  m_layerFontResObj = res;
  m_layerFontStyleObj = style;
  unknown298 = flags;
  unknown288 = icon;
  LayerFontDrawBuffer buffer(res, style, style->getStyleData(flags), unknown288, static_cast<LayerFontSetting>(m_dispSetting), this);
  buffer.unknown4a0 = m_horizontal;
  buffer.unknown4a4 = m_vertical;
  unknown258[LayerManager::s_nStkIdx] = buffer.createChar(text);
}

bool LayerObjFont::isMsg(const LayerResFontInfo *info, const u8 *msg) const {
  u32 length = info->unknown18;
  u32 i = 0;
  while (i < length && msg[i] != 0) {
    if (info->unknown10[i] != msg[i]) {
      return false;
    }
    i++;
  }
  return i >= length && msg[i] == 0;
}

bool LayerObjFont::isMsg(const LayerResFontInfo *info, const wchar_t *msg) const {
  u32 length = info->unknown18;
  u32 i = 0;
  while (i < length && msg[i] != 0) {
    if (info->unknown10[i] != reinterpret_cast<const u8 *>(msg)[i]) {
      return false;
    }
    i++;
  }
  return i >= length && msg[i] == 0;
}

void LayerObjFont::updateAddDel() {
  if (unknown268 != nullptr) {
    workPartsRelease(unknown268);
  }
  s32 index = LayerManager::s_nDebIdx;
  if (unknown258[index] != nullptr) {
    unknown268 = unknown250;
    unknown250 = unknown258[index];
    unknown258[index] = nullptr;
  }
}

void LayerObjFont::setColorMap(const LayerFontIconObj *colorMap, u32 index) {
  m_colorMap = colorMap;
  unknown29c = index;
}

void LayerObjFont::setBorderWeight(f32 weight) {
  s32 index = LayerManager::s_nStkIdx;
  unknown2c4[index] = weight;
  unknown2bc |= 1 << index;
}

f32 LayerObjFont::getBorderWeight() const {
  if (unknown2bc & (1 << LayerManager::s_nStkIdx)) {
    return unknown2c4[LayerManager::s_nStkIdx];
  }
  if (unknown2bc & (1 << LayerManager::s_nDebIdx)) {
    return unknown2c4[LayerManager::s_nDebIdx];
  }
  return m_borderWeight;
}

void LayerObjFont::setSlopeRot(f32 rot) { m_slopeRot = rot; }

f32 LayerObjFont::getSlopeRot() const { return m_slopeRot; }

// 0x7100900c88 (164 instructions). Ruling 8: the first four statements are the prologue of the applyParams of the other Top objects (TopFilter, TopMem, TopPoly and TopTex on
// main); the view port member is declared by each class (0x250, 0x270), so no member of LayerObj can hold the block. A static helper taking the view port by reference (and
// the flags) was measured in all five users and matches in none: TopFilter 63 instructions against 61, TopMem, TopPoly and TopTex 39 with 9 differing lines, this function
// 105 against 164 (2026-12-05).
void LayerObjFont::updateShaderParms(const LayerRenderView *view, const LayerResMatrix &matrix, const LayerResColor &color) {
  m_layerResViewPortInfo = view->m_layerResViewPortInfo;
  m_layerResDispInfo.unknown001();
  LayerObjUtil::calcDispInfo(m_layerResDispInfo, matrix, m_layerResRenderInfo);
  if (unknowna8 & 0x90000) {
    return;
  }
  if (unknown250 == nullptr) {
    return;
  }
  if (unknown250->unknown00 & 1) {
    unknown250->unknown00 &= ~1u;
    unknown250->unknown60->beginInstansBuff();
    // 0x7100900d24 loads the vertex before the buffer size; `+=` on the member chain loads the right side first, and the sum then swaps its operands.
    grlib::CGLibVtxOneInstans *vertex = unknown250->unknown60;
    vertex->unknown04 += unknown250->unknown04;
    unknown250->unknown60->updateInstansBuff();
  }
  f32 *uniform = static_cast<f32 *>(unknown250->unknown68->getBuff());
  LayerObjUtil::updatePosMatrixUniformBlock(uniform, matrix, unknown1fc, (unknowna8 >> 11) & 0x1);
  LayerObjUtil::updateColorUniformBlock(uniform + 8, color);
  uniform[16] = -0.1f;
  uniform[17] = 0.1f;
  uniform[18] = m_borderWeight;
  mm::Mat33 skew = mm::Mat33::identity;
  for (s32 i = 20; i < 28; i++) {
    uniform[i] = 0.0f;
  }
  skew.rows[0][1] = tanf(-m_slopeRot);
  // Ruling 8: the six copies of the two skew rows are written out; a loop over the rows and columns (the form the quality gate suggests) measured 166
  // instructions with 40 differing rows against the game's 164 (LayerObjFont::updateShaderParms).
  uniform[20] = skew.rows[0][0];
  uniform[21] = skew.rows[0][1];
  uniform[22] = skew.rows[0][2];
  uniform[24] = skew.rows[1][0];
  uniform[25] = skew.rows[1][1];
  uniform[26] = skew.rows[1][2];
  if (m_colorMap != nullptr) {
    f32 uv[4];
    m_colorMap->getFontUvOnlyParms(uv, unknown29c);
    uniform[28] = uv[0];
    uniform[29] = uv[1];
    uniform[30] = uv[2];
    uniform[31] = uv[3];
  }
  unknown250->unknown68->updateData();
}

} // namespace layer
