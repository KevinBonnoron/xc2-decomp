#include "framework/debug/debug_input_keyboard.h"

#include <string.h>

#include "framework/debug/debug_draw.h"
#include "ml/dev_keyboard.h"
#include "ml/scn.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_rect.h"

namespace fw {
namespace debug {

DebugInputKeyboard::DebugInputKeyboard() : unknown08(false), unknown09(false), unknown220(0), unknown224(0) {}

DebugInputKeyboard::~DebugInputKeyboard() {}

// 0x7100161b8c, 389 instructions.
void DebugInputKeyboard::updateImpl(InputCallback *callback) {
  if (!unknown08) {
    if (!ml::DevKeyboard::isCharDown(',')) {
      return;
    }
    unknown08 = true;
    unknown220 = 0;
    unknown18.clear();
    unknown228 = 0;
    ml::Scn::get()->enableScnDebug(false);
    if (callback != nullptr) {
      callback->onEnter();
    }
    return;
  }
  if (ml::DevKeyboard::isVkDown(0x20)) {
    unknown08 = false;
    unknown09 = false;
    ml::Scn::get()->enableScnDebug(true);
    if (unknown18.empty()) {
      return;
    }
    mm::mtl::FixStr<256> *it = unknown230.begin();
    while (it != unknown230.end() && strcmp(it->c_str(), unknown18.c_str()) != 0) {
      it++;
    }
    if (it != unknown230.end()) {
      unknown230.erase(it);
    } else if (unknown230.size() == HISTORY_UNKNOWN_32) {
      unknown230.pop_back();
    }
    unknown230.insert(unknown230.begin(), unknown18);
    if (callback != nullptr) {
      callback->onDecide(unknown18.c_str());
      callback->onLeave();
    }
    return;
  }
  u32 keys = ml::DevKeyboard::getVkDown();
  if (keys & (1 << 3)) {
    if (unknown220 < unknown18.length()) {
      unknown18.erase(unknown220, 1);
      if (unknown220 > 0 && unknown220 >= unknown18.length()) {
        unknown220--;
      }
    }
  } else if (keys & (1 << 23)) {
    size_t size = unknown230.size();
    if (size != 0) {
      if (!unknown09) {
        unknown09 = true;
        unknown10 = 0;
        unknown11c = unknown18;
        unknown224 = unknown220;
      } else {
        unknown10 = (unknown10 + 1) % size;
      }
      unknown18 = unknown230[unknown10];
      unknown220 = unknown18.length();
    }
  } else if (keys & (1 << 25)) {
    size_t size = unknown230.size();
    if (size != 0 && unknown09) {
      if (unknown10 == 0) {
        unknown10 = size - 1;
      } else {
        unknown10 = (unknown10 - 1) % size;
      }
      unknown18 = unknown230[unknown10];
      unknown220 = unknown18.length();
    }
  }
  int count = ml::DevKeyboard::getCharDownNum();
  for (u32 i = 0; i < count; i++) {
    char code = ml::DevKeyboard::getCharDown(i);
    switch (code) {
    case 8:
      if (unknown220 > 0 && unknown220 <= unknown18.length()) {
        unknown220--;
        unknown18.erase(unknown220, 1);
      }
      break;
    case 0x1b:
      if (unknown09) {
        unknown09 = false;
        unknown18 = unknown11c;
        unknown220 = unknown224;
      } else if (unknown08) {
        unknown08 = false;
        unknown09 = false;
        ml::Scn::get()->enableScnDebug(true);
        if (callback != nullptr) {
          callback->onLeave();
        }
        return;
      }
      break;
    case 0x25:
      if (unknown220 > 0) {
        unknown220--;
      }
      break;
    case 0x27:
      if (unknown220 < unknown18.length()) {
        unknown220++;
      }
      break;
    default: {
      // The two letter ranges must stand next to each other: clang folds them into one masked range (`and w8, w23, #0xffffffdf` at 0x7100161fc4). A `code & ~0x20` written out shrinks the
      // mask to 0xdf or keeps a sign extension (389 instructions, 3 differing words).
      bool isInput = (code >= 'a' && code <= 'z') || (code >= 'A' && code <= 'Z') || (code >= '0' && code <= '9');
      if (!isInput) {
        static mm::mtl::FixStr<128> symbols(",./\\~-#$![]+_ ");
        isInput = symbols.unknown005(code) != -1;
      }
      if (isInput && static_cast<u32>(unknown18.length()) < 253) {
        if (unknown220 == unknown18.length()) {
          char text[2] = {code, 0};
          unknown18 += text;
        } else {
          unknown18.insert(unknown220, 1, code);
        }
        unknown220++;
      }
      break;
    }
    }
  }
}

void DebugInputKeyboard::renderImpl(const mm::Rect<int> &rect) {
  if (unknown08) {
    drawSquare2D(rect, mm::Col4(0.2f, 0.2f, 0.2f, 0.4f));
    drawLineSquare2D(rect.unknown00, rect.unknown08, mm::Col4::white);
    drawLineSquare2D(rect.unknown00, rect.unknown08, mm::Col4::white);
    drawFont(rect.x + 4, rect.y + 1, mm::Col4::white, "%s", unknown18.c_str());
    unknown228++;
    if (unknown228 & 0x10) {
      int cursor = unknown220;
      mm::mtl::FixStr<256> text;
      if (!unknown18.empty()) {
        int length = unknown18.length();
        if (cursor != -1) {
          length = cursor;
        }
        unknown18.unknown001(text, 0, length);
      }
      int width = drawFontGetWidth(text.c_str());
      drawFont(rect.x + width, rect.y + 1, mm::Col4::white, "%s", "|");
    }
  }
}

} // namespace debug
} // namespace fw
