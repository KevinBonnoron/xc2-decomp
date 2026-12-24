#include "layer/layer_font_tag.h"

#include <string.h>
#include <strings.h>

#include "layer/layer_acc_font_style.h"
#include "layer/layer_font_res_obj.h"
#include "layer/layer_font_style_obj.h"
#include "layer/layer_tag.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"

namespace layer {

const u16 LayerFontTag::FONT_INSTANCE_SIZE = 0x24;
// Entry 0 is the color tag and entry 1 the ruby tag, as used by callTagEnd.
const char *LayerFontTag::s_resTagTbl[4] = {"System:Color", "System:Ruby", "ML:icon", "ML:wide"};
// Entries of s_resTagTbl that count work while the string is only measured.
u8 LayerFontTag::s_resCheckTbl[2] = {1, 2};

LayerFontTag::LayerFontTag(const LayerFontResObj *res, const LayerFontStyleObj *style, const LyrFontStyleData *styleData, const LayerFontIconObj *icon, LayerFontSetting setting)
    : m_layerFontResObj(res), m_layerFontIconObj(icon), m_lyrFontStyleData(styleData), unknown28(false), unknown29(false) {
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
  unknown3c = setting != 0;
  m_layerFontStyleObj = style;
  unknown40 = setting == 0;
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

void LayerFontTag::createWork(const u8 *string) {
  unknown28 = true;
  calcParseString(string);
}

void LayerFontTag::createWork(const wchar_t *string) {
  unknown28 = true;
  calcParseString(string);
}

void LayerFontTag::beginParseString() {
  unknown494[1] = 0;
  unknown49c = 0;
  unknown490 = 0;
  unknown494[0] = 0;
}

void LayerFontTag::calcTagColorEnd() { unknown68 = unknown78; }

void LayerFontTag::calcTagRubyEnd() {
  if (unknown490 != 0) {
    size_t component = unknown38 != 0 ? 3 : 2;
    s32 start = unknown488[unknown3c];
    s32 end = unknown494[unknown3c];
    if (end > start) {
      f32 total = end - start;
      unknown001 *instance = unknown50;
      for (s32 i = 0; i < unknown490; i++) {
        createRubyFontCode(unknown88[i]);
      }
      f32 remaining = total - static_cast<u32>(unknown488[unknown3c] - start);
      if (remaining > 0.0f) {
        f32 step = remaining / (static_cast<f32>(unknown490) + 1.0f);
        for (s32 i = 1; i <= unknown490; i++) {
          instance[i - 1].unknown00[component] += step * i;
        }
      }
    }
  }
  unknown490 = 0;
}

bool LayerFontTag::callTagStart(const char *tag, const LayerTagTbl *table, u32 index) {
  if (unknown28) {
    if (strcasecmp(s_resTagTbl[0], tag) == 0) {
      calcTagColorStart(table, index);
    } else if (strcasecmp(s_resTagTbl[1], tag) == 0) {
      calcTagRubyStart(table, index);
    } else if (strcasecmp(s_resTagTbl[2], tag) == 0) {
      calcTagIconStart(table, index);
    } else if (strcasecmp(s_resTagTbl[3], tag) == 0) {
      calcTagWide();
    }
  } else {
    for (u32 i = 0; i < 2; i++) {
      u32 type = s_resCheckTbl[i];
      if (strcasecmp(s_resTagTbl[type], tag) == 0) {
        switch (type) {
        case 1:
          m_layerTagWork->unknown04 += calcStringLength(reinterpret_cast<const u8 *>(table->value));
          break;
        case 2:
          m_layerTagWork->unknown0c++;
          break;
        }
        break;
      }
    }
  }
  return true;
}

void LayerFontTag::calcTagRubyStart(const LayerTagTbl *table, u32 index) {
  if (index == 0) {
    return;
  }
  if (*table->value == 0) {
    return;
  }
  u32 count = 0;
  u32 position = 0;
  while (table->value[position] != 0) {
    u32 length;
    changeUtf8ToUtf16(unknown88[count], reinterpret_cast<const u8 *>(table->value) + position, length);
    count++;
    position += length;
  }
  if (count == 0) {
    return;
  }
  unknown490 = count;
  if (unknown38 == 2) {
    unknown488[0] = unknown494[0] + static_cast<s32>((m_layerFontResObj->unknown58->unknown08 - m_layerFontResObj->unknown74) * m_lyrFontStyleData->unknown0c);
    unknown488[1] = unknown494[1];
  } else {
    unknown488[0] = unknown494[0];
    unknown488[1] = unknown494[1];
  }
}

bool LayerFontTag::callTagEnd(const char *tag) {
  if (unknown28) {
    if (strcasecmp(s_resTagTbl[0], tag) == 0) {
      calcTagColorEnd();
    }
    if (strcasecmp(s_resTagTbl[1], tag) == 0) {
      calcTagRubyEnd();
    }
  }
  return true;
}

void LayerFontTag::parseNotTag(const u8 *string, u32 &index) {
  u32 position = index;
  s8 code = string[position];
  if (unknown28) {
    if (code == '\n') {
      if (string[position + 1] == '\r') {
        index = position + 2;
      } else {
        index = position + 1;
      }
      createLineBreak();
    } else {
      if (code == '\\') {
        position++;
        index = position;
      }
      u16 result;
      u32 length;
      changeUtf8ToUtf16(result, string + position, length);
      index += length;
      createFontCode(result);
    }
  } else if (code == '\n') {
    if (string[position + 1] == '\r') {
      index = position + 2;
    } else {
      index = position + 1;
    }
    unknown49c++;
  } else {
    if (code < 0) {
      if (static_cast<u32>(code + 0x3e) < 0x1e) {
        position += 2;
      } else if ((code & 0xf0) == 0xe0) {
        position += 3;
      } else if ((code & 0xf8) == 0xf0) {
        position += 4;
      } else {
        position += 1;
      }
    } else {
      position += 1;
    }
    index = position;
    m_layerTagWork->unknown00++;
  }
}

// 0x71009152f0. The game indexes the color list with the const operator[] (asserts at vector.h lines 345 and 346) and reads the three components with one
// lookup each, the saved color is copied before them (0x71009153b8). Names are compared with strcmp, the tags with strcasecmp.
void LayerFontTag::calcTagColorStart(const LayerTagTbl *table, u32 index) {
  if (index == 0) {
    return;
  }
  const mm::mtl::Vector<LayerStrInfo> *colors = m_layerFontStyleObj->m_colorInfo;
  if (colors == nullptr) {
    return;
  }
  for (s32 i = 0; i < static_cast<s32>(colors->size()); i++) {
    if (strcmp(table->value, (*colors)[i].unknown10.c_str()) == 0) {
      unknown78 = unknown68;
      unknown68 = mm::Col4((*colors)[i].unknown00.m_col3[0], (*colors)[i].unknown00.m_col3[1], (*colors)[i].unknown00.m_col3[2], 1.0f);
      return;
    }
  }
}

// 0x710091559c. `code` places the load of the icon value before the virtual function pointer of createFontIcon (0x71009156c0): called with the lookup
// in the argument, the pointer is loaded before the asserts and the function has 91 instructions.
void LayerFontTag::calcTagIconStart(const LayerTagTbl *table, u32 index) {
  if (index == 0) {
    return;
  }
  const mm::mtl::Vector<LayerStrInfo> *icons = m_layerFontStyleObj->m_iconInfo;
  if (icons == nullptr) {
    return;
  }
  for (s32 i = 0; i < static_cast<s32>(icons->size()); i++) {
    if (strcmp(table->value, (*icons)[i].unknown10.c_str()) == 0) {
      u32 code = (*icons)[i].unknown00.m_u32;
      createFontIcon(code);
      return;
    }
  }
}

// 0x710091502c. The flag is read before the code (0x7100915034): with it tested in place the `cmp #10` is repeated in each arm (57 instructions);
// read first, SimplifyCFG hoists the shared compare above the flag test as in the game.
void LayerFontTag::parseNotTag(const wchar_t *string, u32 &index) {
  bool isCreate = unknown28;
  u32 position = index;
  wchar_t code = string[position];
  if (isCreate) {
    if (code == '\n') {
      if (string[position + 1] == '\r') {
        index = position + 2;
      } else {
        index = position + 1;
      }
      createLineBreak();
    } else {
      u16 result = 0x20;
      if ((code & 0xfc00) == 0xd800) {
        index = position + 2;
      } else {
        if (code == '\\') {
          position++;
          index = position;
        }
        result = string[position];
        index = position + 1;
      }
      createFontCode(result);
    }
  } else if (code == '\n') {
    if (string[position + 1] == '\r') {
      index = position + 2;
    } else {
      index = position + 1;
    }
    unknown49c++;
  } else {
    index = position + ((code & 0xfc00) == 0xd800 ? 2 : 1);
    m_layerTagWork->unknown00++;
  }
}

void LayerFontTag::calcTagWide() { unknown29 = true; }

} // namespace layer
