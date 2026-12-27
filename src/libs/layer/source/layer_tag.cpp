#include "layer/layer_tag.h"

#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/vector.h" // IWYU pragma: keep

namespace layer {

LayerStrInfo::LayerStrInfo() {}

void LayerStrInfo::setCol4(const char *name, const mm::Col4 &color) {
  unknown10 = name;
  unknown00.m_col4[0] = color.r;
  unknown00.m_col4[1] = color.g;
  unknown00.m_col4[2] = color.b;
  unknown00.m_col4[3] = color.a;
}

void LayerStrInfo::setCol3(const char *name, const mm::Col3 &color) {
  unknown10 = name;
  unknown00.m_col3[0] = color.r;
  unknown00.m_col3[1] = color.g;
  unknown00.m_col3[2] = color.b;
}

void LayerStrInfo::setFloat(const char *name, f32 value) {
  unknown10 = name;
  unknown00.m_float = value;
}

void LayerStrInfo::setU32(const char *name, u32 value) {
  unknown10 = name;
  unknown00.m_u32 = value;
}

void LayerStrInfo::setS32(const char *name, s32 value) {
  unknown10 = name;
  unknown00.m_s32 = value;
}

void LayerTag::endParseString() {}

void LayerTag::callTagNoUse(const u8 *tag) {}

void LayerTag::calcParseString(const u8 *string) {
  beginParseString();
  calcUTF8ParseString(string);
  endParseString();
}

// 0x71008fa844, 83 instructions: the game keeps the current character in `code` (loaded at both loop
// latches) and reloads `string[index]` for the tag before calcTagString.
void LayerTag::calcUTF8ParseString(const u8 *string) {
  u8 buffer[0x400];
  u8 tag[0x400];
  char *name;
  LayerTagTbl table[16];
  u32 count = 0;
  u32 index = 0;
  bool isEnd;
  u32 length;
  u8 code = string[index];
  bool isTag = true;
  while (code != 0) {
    if (isTag && code == '\\') {
      isTag = false;
    } else if (isTag && code == '[') {
      tag[0] = string[index];
      bool result = calcTagString(&string[index + 1], length, buffer, tag + 1, name, table, count, isEnd);
      index += length;
      if (result) {
        if (isEnd) {
          if (!callTagEnd(name))
            callTagNoUse(tag);
        } else if (!callTagStart(name, table, count)) {
          callTagNoUse(tag);
        }
      } else {
        callTagNoUse(tag);
      }
      code = string[index];
      continue;
    } else {
      isTag = true;
    }
    parseNotTag(string, index);
    code = string[index];
  }
}

void LayerTag::calcParseString(const wchar_t *string) {
  beginParseString();
  calcUTF16ParseString(string);
  endParseString();
}

// 0x71008fa9d4, 83 instructions: the same loop over the UTF-16 character `code`; the tag byte still
// reads `string[index]` before calcTagString.
void LayerTag::calcUTF16ParseString(const wchar_t *string) {
  u8 buffer[0x400];
  u8 tag[0x400];
  char *name;
  LayerTagTbl table[16];
  u32 count = 0;
  u32 index = 0;
  bool isEnd;
  u32 length;
  wchar_t code = string[index];
  bool isTag = true;
  while (code != 0) {
    if (isTag && code == '\\') {
      isTag = false;
    } else if (isTag && code == '[') {
      tag[0] = string[index];
      bool result = calcTagString(&string[index + 1], length, buffer, tag + 1, name, table, count, isEnd);
      index += length;
      if (result) {
        if (isEnd) {
          if (!callTagEnd(name))
            callTagNoUse(tag);
        } else if (!callTagStart(name, table, count)) {
          callTagNoUse(tag);
        }
      } else {
        callTagNoUse(tag);
      }
      code = string[index];
      continue;
    } else {
      isTag = true;
    }
    parseNotTag(string, index);
    code = string[index];
  }
}

u32 LayerTag::calcStringLength(const u8 *string) {
  u32 index = 0;
  u32 length = 0;
  while (string[index] != 0) {
    u8 code = string[index];
    if (static_cast<s8>(code) >= 0) {
      index += 1;
    } else if (code >= 0xc2 && code <= 0xdf) {
      index += 2;
    } else if ((code & 0xf0) == 0xe0) {
      index += 3;
    } else if ((code & 0xf8) == 0xf0) {
      index += 4;
    } else {
      index += 1;
    }
    length++;
  }

  return length;
}

u32 LayerTag::calcStringLength(const wchar_t *string) {
  u32 length = 0;
  u32 index = 0;
  while (string[index] != 0) {
    index += (string[index] & 0xfc00) == 0xd800 ? 2 : 1;
    length++;
  }

  return length;
}

// 0x71008fabc8. The tag text is split into the name (state 0), then pairs of key and value (states 1 and 2) at every '=' or ' ' of the string;
// `]` ends the tag. Measured shape: a `while (true)` with the end test inside gives the game's three loop latches (`for` and `while (string[i] != 0)`:
// 105 instructions, one shared latch); `start = bufferIndex` after the `if` (inside it: 11 differing lines); `]` is tested before its tag store
// (the store is hoisted after the compare, which gives the game's and/cmp/strb order); `index` is stored before the terminator `tag[tagIndex]`;
// the declaration order gives the game's prologue moves (all 720 orders compiled, the matching one is this).
bool LayerTag::calcTagString(const u8 *string, u32 &index, u8 *buffer, u8 *tag, char *&name, LayerTagTbl *table, u32 &count, bool &isEnd) {
  count = 0;
  isEnd = false;
  bool result = false;
  u32 start = 0;
  u32 i = 0;
  u32 bufferIndex = 0;
  u32 state = 0;
  u32 tagIndex = 0;
  while (true) {
    u8 code = string[i];
    if (code == 0) {
      break;
    }
    if (i == 0 && code == '/') {
      tag[tagIndex++] = code;
      isEnd = true;
      i++;
      continue;
    }
    if (code == '=' || code == ' ') {
      tag[tagIndex++] = code;
      if (start != bufferIndex) {
        buffer[bufferIndex++] = 0;
        if (state == 0) {
          name = reinterpret_cast<char *>(buffer + start);
          state = 1;
          result = true;
        } else if (state == 1) {
          table[count].name = reinterpret_cast<char *>(buffer + start);
          state = 2;
        } else if (state == 2) {
          table[count].value = reinterpret_cast<char *>(buffer + start);
          count++;
          state = 1;
        }
      }
      start = bufferIndex;
      i++;
      continue;
    }
    if (code == ']') {
      tag[tagIndex++] = code;
      i++;
      break;
    }
    tag[tagIndex++] = code;
    buffer[bufferIndex++] = string[i];
    i++;
  }
  if (start != bufferIndex) {
    buffer[bufferIndex] = 0;
    if (state == 0) {
      name = reinterpret_cast<char *>(buffer + start);
      result = true;
    } else if (state == 2) {
      table[count].value = reinterpret_cast<char *>(buffer + start);
      count++;
    }
  }
  index = i + 1;
  tag[tagIndex] = 0;
  return result;
}

// 0x71008fada0, same tag parser over UTF-16: a character that is not special is converted to UTF-8 in place at buffer + bufferIndex
// (changeUtf16ToUtf8, 0x71008fafe0, inlined) and the encoded bytes are copied to the tag text.
bool LayerTag::calcTagString(const wchar_t *string, u32 &index, u8 *buffer, u8 *tag, char *&name, LayerTagTbl *table, u32 &count, bool &isEnd) {
  count = 0;
  isEnd = false;
  bool result = false;
  u32 start = 0;
  u32 i = 0;
  u32 bufferIndex = 0;
  u32 state = 0;
  u32 tagIndex = 0;
  while (true) {
    wchar_t code = string[i];
    if (code == 0) {
      break;
    }
    if (i == 0 && code == '/') {
      tag[tagIndex++] = code;
      isEnd = true;
      i++;
      continue;
    }
    if (code == '=' || code == ' ') {
      tag[tagIndex++] = code;
      if (start != bufferIndex) {
        buffer[bufferIndex++] = 0;
        if (state == 0) {
          name = reinterpret_cast<char *>(buffer + start);
          state = 1;
          result = true;
        } else if (state == 1) {
          table[count].name = reinterpret_cast<char *>(buffer + start);
          state = 2;
        } else if (state == 2) {
          table[count].value = reinterpret_cast<char *>(buffer + start);
          count++;
          state = 1;
        }
      }
      start = bufferIndex;
      i++;
      continue;
    }
    if (code == ']') {
      tag[tagIndex++] = code;
      i++;
      break;
    }
    u32 length;
    changeUtf16ToUtf8(buffer + bufferIndex, length, code);
    for (u32 k = 0; k < length; k++) {
      tag[tagIndex++] = buffer[bufferIndex + k];
    }
    bufferIndex += length;
    i++;
  }
  if (start != bufferIndex) {
    buffer[bufferIndex] = 0;
    if (state == 0) {
      name = reinterpret_cast<char *>(buffer + start);
      result = true;
    } else if (state == 2) {
      table[count].value = reinterpret_cast<char *>(buffer + start);
      count++;
    }
  }
  index = i + 1;
  tag[tagIndex] = 0;
  return result;
}

void LayerTag::changeUtf16ToUtf8(u8 *result, u32 &length, u16 code) {
  if (code < 0x80) {
    result[0] = code;
    length = 1;
  } else if (code < 0x800) {
    result[0] = (code >> 6) | 0xc0;
    result[1] = (code & 0x3f) | 0x80;
    length = 2;
  } else {
    result[0] = (code >> 12) | 0xe0;
    result[1] = ((code >> 6) & 0x3f) | 0x80;
    result[2] = (code & 0x3f) | 0x80;
    length = 3;
  }
}

void LayerTag::changeUtf8ToUtf16(u16 &result, const u8 *string, u32 &length) {
  result = 0x20;
  u8 code = string[0];
  if (static_cast<s8>(code) < 0) {
    if (code >= 0xc2 && code <= 0xdf) {
      result = (string[1] & 0x3f) | ((code & 0x1f) << 6);
      length = 2;
      return;
    }
    if ((code & 0xf0) == 0xe0) {
      result = (code << 12) | ((string[1] & 0x3f) << 6) | (string[2] & 0x3f);
      length = 3;
      return;
    }
    if ((code & 0xf8) == 0xf0) {
      length = 4;
      return;
    }
  } else {
    result = code;
  }
  length = 1;
}

LayerTagStr::LayerTagStr() : m_result(nullptr), unknown10(0), unknown14(0) {}

LayerTagStr::~LayerTagStr() {}

void LayerTagStr::setStockTbl(char *table, int size) {
  m_result = table;
  unknown10 = size;
}

void LayerTagStr::stockString(const char *string) {
  for (u32 i = 0; string[i] != 0; i++) {
    m_result[unknown14++] = string[i];
  }
}

void LayerTagStr::beginParseString() { unknown14 = 0; }

void LayerTagStr::endParseString() { m_result[unknown14] = 0; }

void LayerTagStr::parseNotTag(const u8 *string, u32 &index) {
  m_result[unknown14++] = string[index];
  index++;
}

void LayerTagStr::parseNotTag(const wchar_t *string, u32 &index) {
  u32 length;
  changeUtf16ToUtf8(reinterpret_cast<u8 *>(&m_result[unknown14]), length, string[index]);
  unknown14 += length;
  index++;
}

void LayerTagStr::stockString(const wchar_t *string) {
  for (u32 i = 0; string[i] != 0; i++) {
    u32 length;
    changeUtf16ToUtf8(reinterpret_cast<u8 *>(&m_result[unknown14]), length, string[i]);
    unknown14 += length;
  }
}

void LayerTagStr::callTagNoUse(const u8 *tag) {
  for (u32 i = 0; tag[i] != 0; i++) {
    m_result[unknown14++] = tag[i];
  }
}

} // namespace layer

template void mm::mtl::Vector<layer::LayerStrInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<layer::LayerStrInfo>::push_back(layer::LayerStrInfo const &);
