#include "layer/layer_font_draw_buffer.h"

#include <new>
#include <string.h>

#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_vtx_one_instans.h"
#include "layer/layer_acc_font_style.h"
#include "layer/layer_font_icon_obj.h"
#include "layer/layer_font_res_obj.h"
#include "layer/layer_font_style_obj.h"
#include "layer/layer_manager.h"
#include "layer/layer_obj_font.h"
#include "layer/layer_obj_sort_font.h"
#include "layer/layer_obj_util.h"
#include "mm_math/mm_col4.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace layer {
class LayerSortObj;

LayerFontDrawBuffer::LayerFontDrawBuffer(const LayerFontResObj *res, const LayerFontStyleObj *style, const LyrFontStyleData *styleData, const LayerFontIconObj *icon, LayerFontSetting setting,
                                         LayerObjFont *font)
    : LayerFontTag(res, style, styleData, icon, setting), m_layerObjFont(font), unknown4c0() {
  // Set here and not in the initialiser list: the game stores it after unknown4c0 (0x71009122e4).
  m_layerResFontInfo = nullptr;
  reset();
}

// The constructor, getWorkSize and createWork of LayerFontTag stand between the functions of LayerFontDrawBuffer in the game (0x7100912330 to 0x7100912cb8), so they belong to this file:
// the constructor of LayerFontDrawBuffer inlines this one.
LayerFontTag::LayerFontTag(const LayerFontResObj *res, const LayerFontStyleObj *style, const LyrFontStyleData *styleData, const LayerFontIconObj *icon, LayerFontSetting setting)
    : m_layerFontStyleObj(style), m_layerFontResObj(res), m_layerFontIconObj(icon), m_lyrFontStyleData(styleData), unknown28(false), unknown29(false) {
  unknown68 = mm::Col4(1.0f, 1.0f, 1.0f, 0.0f);
  unknown78 = mm::Col4(1.0f, 1.0f, 1.0f, 0.0f);
  unknown494[0] = 0;
  unknown494[1] = 0;
  unknown49c = 0;
  unknown48 = nullptr;
  unknown50 = nullptr;
  unknown58 = nullptr;
  unknown60 = nullptr;
  unknown38 = setting;
  if (setting == 0) {
    unknown3c = 0;
    unknown40 = 1;
  } else {
    unknown3c = 1;
    unknown40 = 0;
  }
}

void LayerFontDrawBuffer::reset() {
  unknown68 = mm::Col4(1.0f, 1.0f, 1.0f, 0.0f);
  unknown78 = mm::Col4(1.0f, 1.0f, 1.0f, 0.0f);
  unknown4b8 = 0;
  unknown4bc = 0;
  unknown494[0] = -(m_layerFontResObj->unknown70 * m_lyrFontStyleData->unknown0c);
  unknown494[1] = -(m_layerFontResObj->unknown70 * m_lyrFontStyleData->unknown10);
  unknown49c = 0;
  unknown4c0[0] = 0;
  unknown4c0[1] = 0;
}

LayerResFontInfo *LayerFontDrawBuffer::createChar(const u8 *text) {
  LayerTagWork work = {};
  getWorkSize(work, text);
  createWorkBuffer(work, text);
  createWork(text);
  endWorkSetup();
  return m_layerResFontInfo;
}

void LayerFontTag::getWorkSize(LayerTagWork &work, const u8 *string) {
  unknown28 = false;
  m_layerTagWork = &work;
  calcParseString(string);
  u32 length = 0;
  while (length < 10000 && string[length] != 0) {
    length++;
  }
  work.unknown10 = length;
  work.unknown14 = length;
}

void LayerFontDrawBuffer::createWorkBuffer(const LayerTagWork &work, const u8 *text) {
  u32 size = sizeof(LayerResFontInfo) + sizeof(LayerObjSortFont) + sizeof(grlib::CGLibVtxOneInstans) + sizeof(grlib::CGLibDblUniformBlock) + work.unknown08 * sizeof(u32) +
             (unknown49c + 1) * sizeof(unknown026) + work.unknown14;
  u8 *buffer = static_cast<u8 *>(mtl::MemManager::allocate(LayerManager::get()->unknown2c, size, 0x10, false, "no name", 0));
  m_layerResFontInfo = reinterpret_cast<LayerResFontInfo *>(buffer);
  memset(m_layerResFontInfo, 0, sizeof(LayerResFontInfo));
  m_layerResFontInfo->m_layerFontResObj = m_layerFontResObj;
  u32 offset = sizeof(LayerResFontInfo);
  m_layerResFontInfo->m_layerSortObj = reinterpret_cast<LayerSortObj *>(buffer + offset);
  new (m_layerResFontInfo->m_layerSortObj) LayerObjSortFont(m_layerObjFont);
  offset += sizeof(LayerObjSortFont);
  m_layerResFontInfo->unknown60 = reinterpret_cast<grlib::CGLibVtxOneInstans *>(buffer + offset);
  offset += sizeof(grlib::CGLibVtxOneInstans);
  m_layerResFontInfo->unknown68 = reinterpret_cast<grlib::CGLibDblUniformBlock *>(buffer + offset);
  offset += sizeof(grlib::CGLibDblUniformBlock);
  m_layerResFontInfo->unknown20 = reinterpret_cast<u32 *>(buffer + offset);
  m_layerResFontInfo->unknown28 = work.unknown08;
  offset += work.unknown08 * sizeof(u32);
  m_layerResFontInfo->unknown30 = work.unknown0c;
  m_layerResFontInfo->unknown48 = reinterpret_cast<unknown026 *>(buffer + offset);
  m_layerResFontInfo->unknown50 = unknown49c;
  offset += (unknown49c + 1) * sizeof(unknown026);
  m_layerResFontInfo->unknown10 = buffer + offset;
  m_layerResFontInfo->unknown18 = work.unknown14;
  m_layerResFontInfo->unknown40 = work.unknown00 + work.unknown04;
  m_layerResFontInfo->unknown04 = (work.unknown00 + work.unknown04 + work.unknown0c) * sizeof(unknown001);
  m_layerResFontInfo->unknown2c = (work.unknown00 + work.unknown04) * sizeof(unknown001);
  m_layerResFontInfo->unknown58 = 0;
  new (m_layerResFontInfo->unknown60) grlib::CGLibVtxOneInstans();
  new (m_layerResFontInfo->unknown68) grlib::CGLibDblUniformBlock();
  m_layerResFontInfo->unknown68->setup(LayerObjUtil::getUniformBlockSizeAlOff(LAYER_UNI_TYPE_UNKNOWN_5));
  m_layerResFontInfo->unknown60->createInstansBuffer(m_layerResFontInfo->unknown04);
  m_layerResFontInfo->unknown00 |= 1;
  m_layerResFontInfo->unknown48[0].unknown00 = 0;
  m_layerResFontInfo->unknown48[0].unknown04 = -1;
  m_layerResFontInfo->unknown48[0].unknown06 = 0;
  m_layerResFontInfo->unknown48[0].unknown0c = -1;
  m_layerResFontInfo->unknown48[0].unknown0e = 0;
  unknown001 *instances = static_cast<unknown001 *>(m_layerResFontInfo->unknown60->getBuff());
  unknown48 = instances;
  unknown50 = instances;
  unknown001 *icons = reinterpret_cast<unknown001 *>(reinterpret_cast<u8 *>(instances) + m_layerResFontInfo->unknown2c);
  unknown58 = icons;
  unknown60 = icons;
  for (u32 i = 0; i < m_layerResFontInfo->unknown18; i++) {
    m_layerResFontInfo->unknown10[i] = text[i];
  }
}

void LayerFontTag::createWork(const u8 *string) {
  unknown28 = true;
  calcParseString(string);
}

void LayerFontDrawBuffer::endWorkSetup() {
  const LayerFontResObj::unknown002 *texture = m_layerFontResObj->unknown58;
  const unknown026 *lines = m_layerResFontInfo->unknown48;
  u32 count = 0;
  for (u32 i = 0; i <= unknown49c; i++) {
    if (lines[i].unknown00 != 0) {
      count++;
    }
  }
  f32 pitch = unknown38 != 0 ? (static_cast<f32>(texture->unknown08) - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown10
                             : (static_cast<f32>(texture->unknown0c) - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown10;
  f32 size[2];
  size[unknown3c] = m_lyrFontStyleData->unknown18;
  size[unknown40] = pitch * m_lyrFontStyleData->unknown1a + static_cast<f32>((m_lyrFontStyleData->unknown1a - 1) * m_lyrFontStyleData->unknown1c);
  u16 pos[2] = {0, 0};
  if (unknown4a0 != 0 || unknown4a4 != 0) {
    f32 offset[2] = {0.0f, 0.0f};
    if (unknown4a4 != 0) {
      f32 total = count * pitch + static_cast<f32>(m_lyrFontStyleData->unknown1c * (count - 1));
      if (unknown4a4 == 1) {
        offset[unknown40] = (size[unknown40] - total) * 0.5f;
      } else if (unknown4a4 == 2) {
        offset[unknown40] = size[unknown40] - total;
      }
    }
    pos[unknown40] = static_cast<s32>(offset[unknown40]);
    bool isFirst = true;
    for (u32 i = 0; i <= unknown49c; i++) {
      const unknown026 *line = &m_layerResFontInfo->unknown48[i];
      if (line->unknown00 == 0) {
        continue;
      }
      offset[unknown3c] = size[unknown3c] - line->unknown00;
      if (unknown4a0 != 2) {
        if (unknown4a0 == 1) {
          offset[unknown3c] *= 0.5f;
        } else {
          offset[unknown3c] = 0.0f;
        }
      }
      if (offset[unknown3c] > 0.0f || offset[unknown40] > 0.0f) {
        if (isFirst) {
          pos[unknown3c] = static_cast<s32>(offset[unknown3c]);
        } else if (pos[unknown3c] > static_cast<u32>(static_cast<s32>(offset[unknown3c]))) {
          pos[unknown3c] = static_cast<s32>(offset[unknown3c]);
        }
        if (line->unknown04 >= 0) {
          s32 j = line->unknown04;
          unknown001 *instance = &unknown48[line->unknown04];
          for (; j <= line->unknown06; j++, instance++) {
            instance->unknown00[2] += offset[0];
            instance->unknown00[3] += offset[1];
          }
        }
        if (line->unknown0c >= 0) {
          s32 j = line->unknown0c;
          unknown001 *instance = &unknown58[line->unknown0c];
          for (; j <= line->unknown0e; j++, instance++) {
            instance->unknown00[2] += offset[0];
            instance->unknown00[3] += offset[1];
          }
        }
      } else {
        pos[unknown3c] = 0;
      }
      isFirst = false;
    }
  }
  u16 pixelX = 0;
  u16 pixelY = 0;
  if (m_layerObjFont->m_displayArea == 1) {
    size[0] = unknown4c0[0];
    size[1] = unknown4c0[1];
    pixelX = pos[0];
    pixelY = pos[1];
  }
  f32 inverseWidth = 1.0f / size[0];
  f32 inverseHeight = 1.0f / size[1];
  unknown001 *instance = unknown48;
  for (u32 i = 0; i < unknown4b8; i++, instance++) {
    instance->unknown00[0] *= inverseWidth;
    instance->unknown00[1] *= inverseHeight;
    instance->unknown00[2] *= inverseWidth;
    instance->unknown00[3] *= inverseHeight;
  }
  unknown001 *icon = unknown58;
  for (u32 i = 0; i < unknown4bc; i++, icon++) {
    icon->unknown00[0] *= inverseWidth;
    icon->unknown00[1] *= inverseHeight;
    icon->unknown00[2] *= inverseWidth;
    icon->unknown00[3] *= inverseHeight;
  }
  f32 width = size[0] * LayerManager::get()->getScreenDivWidth();
  f32 height = size[1] * LayerManager::get()->getScreenDivWidth();
  m_layerResFontInfo->unknown40 = unknown4b8;
  m_layerResFontInfo->unknown30 = unknown4bc;
  LayerObjFont *font = m_layerObjFont;
  font->m_fontPixelX = pos[0];
  font->m_fontPixelY = pos[1];
  font->m_fontPixelWidth = unknown4c0[0];
  font->m_fontPixelHeight = unknown4c0[1];
  m_layerObjFont->m_layerResRenderInfo.unknown002(width, height, pixelX, pixelY, static_cast<u32>(size[0]), static_cast<u32>(size[1]));
}

LayerResFontInfo *LayerFontDrawBuffer::createChar(const wchar_t *text) {
  LayerTagWork work = {};
  getWorkSize(work, text);
  createWorkBuffer(work, reinterpret_cast<const u8 *>(text));
  createWork(text);
  endWorkSetup();
  return m_layerResFontInfo;
}

void LayerFontTag::getWorkSize(LayerTagWork &work, const wchar_t *string) {
  unknown28 = false;
  m_layerTagWork = &work;
  calcParseString(string);
  u32 length = 0;
  while (length < 10000 && string[length] != 0) {
    length++;
  }
  work.unknown10 = length;
  work.unknown14 = length << 2;
}

void LayerFontTag::createWork(const wchar_t *string) {
  unknown28 = true;
  calcParseString(string);
}

void LayerFontDrawBuffer::createFontCode(u16 code) {
  if (unknown49c >= m_lyrFontStyleData->unknown1a) {
    return;
  }
  u16 index;
  const LyrFontInfoData *info = m_layerFontResObj->getFontInfo(index, code);
  const LayerFontResObj::unknown002 *texture = m_layerFontResObj->unknown58;
  unknown001 *instance = unknown50;
  f32 cellWidth = static_cast<f32>(texture->unknown08);
  f32 cellHeight = static_cast<f32>(texture->unknown0c);
  f32 width = (m_lyrFontStyleData->unknown00 & 2) ? cellWidth : static_cast<f32>(info->unknown03);
  f32 advance[2];
  if (unknown38 == 1 || unknown38 == 2) {
    advance[0] = cellWidth - m_layerFontResObj->unknown74;
    advance[1] = cellWidth - m_layerFontResObj->unknown74;
  } else {
    advance[0] = width - m_layerFontResObj->unknown74;
    advance[1] = cellHeight - m_layerFontResObj->unknown74;
  }
  f32 height = cellHeight * m_lyrFontStyleData->unknown10;
  width = width * m_lyrFontStyleData->unknown0c;
  advance[0] = m_lyrFontStyleData->unknown0c * advance[0];
  advance[1] = m_lyrFontStyleData->unknown10 * advance[1];
  if (unknown29) {
    if (unknown38 == 0) {
      width += width;
      advance[0] += advance[0];
    } else {
      height += height;
      advance[1] += advance[1];
    }
    unknown29 = false;
  }
  instance->unknown00[0] = width;
  instance->unknown00[1] = height;
  instance->unknown00[2] = unknown494[0];
  instance->unknown00[3] = unknown494[1];
  const LyrFontStyleData *style = m_lyrFontStyleData;
  const LayerFontResObj *res = m_layerFontResObj;
  u32 row = index / res->unknown58->unknown10;
  u32 col = index % res->unknown58->unknown10;
  u32 spacing = res->unknown58->unknown08;
  u32 u = col + spacing * col + 1;
  bool fixed = (style->unknown00 & 2) != 0;
  // Repeats LayerFontResObj::getFontUvParms instead of calling it: its two overloads inlined give 220 instructions against the game's 218 and move the shared row/column calculation into both
  // branches.
  if (!fixed) {
    instance->unknown00[6] = static_cast<f32>(info->unknown02 + u) / static_cast<f32>(res->unknown58->unknown00);
    instance->unknown00[7] = static_cast<f32>(row + res->unknown58->unknown0c * row + 1) / static_cast<f32>(res->unknown58->unknown04);
    instance->unknown00[4] = static_cast<f32>(info->unknown03) / static_cast<f32>(res->unknown58->unknown00);
  } else {
    instance->unknown00[6] = static_cast<f32>(u) / static_cast<f32>(res->unknown58->unknown00);
    instance->unknown00[7] = static_cast<f32>(row + res->unknown58->unknown0c * row + 1) / static_cast<f32>(res->unknown58->unknown04);
    instance->unknown00[4] = res->unknown68;
  }
  instance->unknown00[5] = res->unknown6c;
  unknown002(unknown50);
  u32 axis = unknown3c;
  if (m_lyrFontStyleData->unknown18 >= unknown494[axis] + static_cast<s32>(advance[axis])) {
    unknown494[axis] += static_cast<s32>(advance[axis]) + m_lyrFontStyleData->unknown1e;
    if (unknown4c0[axis] < unknown494[axis]) {
      unknown4c0[axis] = unknown494[axis];
    }
    s32 other = unknown494[unknown40] + static_cast<s32>(advance[unknown40]) + m_lyrFontStyleData->unknown1c;
    if (unknown4c0[unknown40] < other) {
      unknown4c0[unknown40] = other;
    }
    m_layerResFontInfo->unknown48[unknown49c].unknown00 = unknown494[axis];
    fontCnt();
    unknown50++;
  }
}

void LayerFontDrawBuffer::fontCnt() {
  unknown026 *line = &m_layerResFontInfo->unknown48[unknown49c];
  if (line->unknown04 == -1) {
    line->unknown04 = unknown4b8;
  }
  m_layerResFontInfo->unknown48[unknown49c].unknown06 = unknown4b8;
  unknown4b8++;
}

void LayerFontDrawBuffer::createRubyFontCode(u16 code) {
  u16 index;
  m_layerFontResObj->getFontInfo(index, code);
  const LayerFontResObj::unknown002 *texture = m_layerFontResObj->unknown58;
  unknown001 *instance = unknown50;
  f32 cellWidth = static_cast<f32>(texture->unknown08);
  f32 cellHeight = static_cast<f32>(texture->unknown0c);
  f32 advance[2];
  advance[0] = cellWidth - m_layerFontResObj->unknown74;
  advance[1] = cellHeight - m_layerFontResObj->unknown74;
  f32 width = cellWidth * (m_lyrFontStyleData->unknown0c * m_layerFontStyleObj->m_rubyScale);
  f32 height = cellHeight * (m_layerFontStyleObj->m_rubyScale * m_lyrFontStyleData->unknown10);
  advance[0] = advance[0] * (m_lyrFontStyleData->unknown0c * m_layerFontStyleObj->m_rubyScale);
  advance[1] = advance[1] * (m_layerFontStyleObj->m_rubyScale * m_lyrFontStyleData->unknown10);
  instance->unknown00[0] = width;
  instance->unknown00[1] = height;
  if (unknown38 == 0) {
    instance->unknown00[2] = static_cast<f32>(unknown488[0]);
    instance->unknown00[3] = static_cast<f32>(unknown488[1]) - height + m_layerFontResObj->unknown74 * m_lyrFontStyleData->unknown10;
  } else if (unknown38 == 1) {
    instance->unknown00[2] = static_cast<f32>(unknown488[0]) - width + m_layerFontResObj->unknown74 * m_lyrFontStyleData->unknown0c;
    instance->unknown00[3] = static_cast<f32>(unknown488[1]);
  } else {
    instance->unknown00[2] = static_cast<f32>(unknown488[0]);
    instance->unknown00[3] = static_cast<f32>(unknown488[1]);
  }
  m_layerFontResObj->getFontUvParms(instance->unknown00[6], instance->unknown00[7], instance->unknown00[4], instance->unknown00[5], index);
  unknown002(unknown50);
  u32 axis = unknown3c;
  unknown488[axis] += static_cast<s32>(advance[axis]);
  fontCnt();
  unknown50++;
}

void LayerFontDrawBuffer::createFontIcon(u16 code) {
  if (m_layerFontIconObj != nullptr && unknown49c < m_lyrFontStyleData->unknown1a) {
    const LayerFontResObj::unknown002 *texture = m_layerFontResObj->unknown58;
    f32 uv[6];
    m_layerFontIconObj->getFontUvParms(uv, code);
    unknown001 *instance = unknown60;
    f32 size[2];
    size[0] = uv[0] * m_lyrFontStyleData->unknown10;
    size[1] = uv[1] * m_lyrFontStyleData->unknown10;
    instance->unknown00[0] = size[0];
    instance->unknown00[1] = size[1];
    instance->unknown00[2] = unknown494[0];
    instance->unknown00[3] = unknown494[1];
    if (unknown38 == 0) {
      instance->unknown00[3] += ((static_cast<f32>(texture->unknown0c) - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown10 - uv[1]) * 0.5f;
    } else {
      instance->unknown00[2] += ((static_cast<f32>(texture->unknown08) - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown10 - uv[0]) * 0.5f;
    }
    instance->unknown00[4] = uv[2];
    instance->unknown00[5] = uv[3];
    instance->unknown00[6] = uv[4];
    instance->unknown00[7] = uv[5];
    unknown002(unknown60);
    u32 axis = unknown3c;
    if (m_lyrFontStyleData->unknown18 >= unknown494[axis] + static_cast<s32>(size[axis])) {
      unknown494[axis] += static_cast<s32>(size[axis]) + m_lyrFontStyleData->unknown1e;
      if (unknown4c0[axis] < unknown494[axis]) {
        unknown4c0[axis] = unknown494[axis];
      }
      s32 other = unknown494[unknown40] + static_cast<s32>(size[unknown40]) + m_lyrFontStyleData->unknown1c;
      if (unknown4c0[unknown40] < other) {
        unknown4c0[unknown40] = other;
      }
      m_layerResFontInfo->unknown48[unknown49c].unknown00 = unknown494[axis];
      unknown026 *line = &m_layerResFontInfo->unknown48[unknown49c];
      if (line->unknown0c == -1) {
        line->unknown0c = unknown4bc;
      }
      m_layerResFontInfo->unknown48[unknown49c].unknown0e = unknown4bc;
      unknown60++;
      unknown4bc++;
    }
  }
}

void LayerFontDrawBuffer::createLineBreak() {
  const LayerFontResObj::unknown002 *texture = m_layerFontResObj->unknown58;
  if (unknown38 == 0) {
    unknown494[0] = 0;
    unknown494[1] += static_cast<s32>((static_cast<f32>(texture->unknown0c) - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown0c) + m_lyrFontStyleData->unknown1c;
  } else {
    unknown494[1] = 0;
    s32 width = static_cast<s32>((static_cast<f32>(texture->unknown08) - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown10);
    if (unknown38 == LAYER_FONT_SETTING_VERTICAL) {
      unknown494[0] -= m_lyrFontStyleData->unknown1c + width;
    } else {
      unknown494[0] += m_lyrFontStyleData->unknown1c + width;
    }
  }
  unknown49c++;
  m_layerResFontInfo->unknown48[unknown49c].unknown00 = 0;
  m_layerResFontInfo->unknown48[unknown49c].unknown04 = -1;
  m_layerResFontInfo->unknown48[unknown49c].unknown06 = 0;
  m_layerResFontInfo->unknown48[unknown49c].unknown0c = -1;
  m_layerResFontInfo->unknown48[unknown49c].unknown0e = 0;
}

} // namespace layer
