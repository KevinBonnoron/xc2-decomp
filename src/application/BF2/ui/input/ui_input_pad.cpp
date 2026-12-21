#include "ui/input/ui_input_pad.h"

#include "framework/memory/framework_memory.h"
#include "fw/fw_pad.h"

namespace ui {

UIInputPad *UIInputPad::create(u32 handle, u32 priority, const PadSetup &setup, mm::mtl::IAllocator *allocator) {
// __LINE__ is the line argument of the operator new call.
#line 113
  return new (allocator, 16, __FILE__, __LINE__) UIInputPad(handle, priority, setup);
}

UIInputPad::~UIInputPad() {
  if (unknown360 != 0) {
    unknown360 = 0;
  }
}

void UIInputPad::setLineSelectionMax(u32 max) {
  if (unknown380 != 0 && unknown384 != 0) {
    u32 count = unknown44 / max;
    if (unknown44 % max != 0) {
      count++;
    }
    if (count > 1) {
      unknown390 = max;
      unknown394 = count;
    }
  }
}

void UIInputPad::setLineSelectLoop(bool loop) { unknown398 = loop; }

void UIInputPad::setPageSize(u32 size) {
  if (unknown388 != 0 && unknown38c != 0) {
    unknown39c = size;
  }
}

void UIInputPad::setLoop(bool loop) {
  unknown368 = loop;
  unknown398 = loop;
}

void UIInputPad::clearExt() {
  unknown3a8.unknown00 = 0;
  unknown3a8.unknown08 = 0;
  unknown3a8.unknown0c = 0;
  unknown3a8.unknown10 = 0;
  unknown3a8.unknown14 = 0;
}

const EventData *UIInputPad::getInputEventExt() { return &unknown3a8; }

bool UIInputPad::hasEventExt() const { return unknown3a8.unknown00 != 0; }

UIInputPad *UIInputPad::castUIInputPad() { return this; }

int UIInputPad::moveSelect(const fw::PadData &pad, u32 trigger, int index) {
  if ((pad.unknown04 & unknown378) != 0 || (unknown36a != 0 && (pad.unknown0c & unknown378) != 0)) {
    return fixSelectNo(index + trigger, false, (pad.unknown04 & unknown378) != 0);
  }
  if ((pad.unknown04 & unknown37c) != 0 || (unknown36a != 0 && (pad.unknown0c & unknown37c) != 0)) {
    return fixSelectNo(index - trigger, false, (pad.unknown04 & unknown37c) != 0);
  }
  if (unknown390 != 0) {
    if ((pad.unknown04 & unknown380) != 0 || (unknown36a != 0 && (pad.unknown0c & unknown380) != 0)) {
      return fixSelectNo(unknown390 * trigger + index, true, (pad.unknown04 & unknown380) != 0);
    }
    if ((pad.unknown04 & unknown384) != 0 || (unknown36a != 0 && (pad.unknown0c & unknown384) != 0)) {
      return fixSelectNo(index - unknown390 * trigger, true, (pad.unknown04 & unknown384) != 0);
    }
    return index;
  }
  if (unknown39c != 0) {
    if ((pad.unknown04 & unknown388) != 0 || (unknown36a != 0 && (pad.unknown0c & unknown388) != 0)) {
      int next = unknown39c * trigger + index;
      return fixSelectNo(next < static_cast<int>(unknown44) ? next : static_cast<int>(unknown44) - 1, false, (pad.unknown04 & unknown388) != 0);
    }
    if ((pad.unknown04 & unknown38c) != 0 || (unknown36a != 0 && (pad.unknown0c & unknown38c) != 0)) {
      int prev = index - unknown39c * trigger;
      return fixSelectNo(prev < 0 ? 0 : prev, false, (pad.unknown04 & unknown38c) != 0);
    }
    return index;
  }
  return index;
}

int UIInputPad::fixSelectNo(int index, bool up, bool wrap) {
  bool mode2 = unknown36a == 2;
  bool loopEnabled = unknown368;
  bool lineWrap = mode2 || wrap;
  bool loop = loopEnabled && lineWrap;
  if (unknown390 == 0) {
    int result = index;
    if (index < 0) {
      if (loop && unknown398) {
        result = static_cast<int>(unknown44) - 1;
      } else {
        result = 0;
        unknown3a8.unknown00 = 9;
        unknown3a8.unknown08 = 2;
      }
    } else if (index < static_cast<int>(unknown44)) {
      result = index;
    } else if (loop && unknown398) {
      result = 0;
    } else {
      result = static_cast<int>(unknown44) - 1;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 1;
    }
    return result;
  }
  int max = static_cast<int>(unknown390);
  int line = static_cast<int>(static_cast<u32>(index) / unknown390);
  if (index < 0) {
    line = -1;
  }
  if (!up) {
    int currentLine = static_cast<int>(unknown48 / unknown390);
    int result;
    if (line < currentLine) {
      if (unknown398) {
        u32 lineStart = static_cast<u32>(currentLine) * unknown390;
        int next = static_cast<int>(lineStart + unknown390 - 1);
        int last = static_cast<int>(unknown44 - 1);
        result = next < static_cast<int>(unknown44) ? next : last;
      } else {
        result = currentLine * max;
        unknown3a8.unknown00 = 9;
        unknown3a8.unknown08 = 4;
      }
    } else if (line > currentLine) {
      if (!unknown398) {
        result = (currentLine + 1) * max - 1;
        unknown3a8.unknown00 = 9;
        unknown3a8.unknown08 = 3;
      } else {
        result = currentLine * max;
      }
    } else if (index < static_cast<int>(unknown44)) {
      result = index;
    } else if (!unknown398) {
      result = static_cast<int>(unknown44) - 1;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 3;
    } else {
      result = currentLine * max;
    }
    return result;
  }
  int total = static_cast<int>(unknown44);
  int totalLines = static_cast<int>(unknown44 / unknown390);
  int lineCount = static_cast<int>(unknown394);
  int pos;
  if (index < 0) {
    pos = max - static_cast<int>(static_cast<u32>(-index) % unknown390);
  } else {
    pos = static_cast<int>(static_cast<u32>(index) % unknown390);
  }
  if (unknown44 % unknown390 != 0) {
    totalLines++;
  }
  int result;
  if (line < 0) {
    if (loop) {
      result = (totalLines - 1) * max + pos;
      if (result >= total) {
        result -= max;
      }
    } else {
      result = static_cast<u32>(pos) < unknown390 ? pos : pos - max;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 6;
    }
  } else if (line >= lineCount) {
    if (loop) {
      result = pos;
    } else {
      result = (totalLines - 1) * max + pos;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 5;
    }
  } else if (index < total) {
    result = index;
  } else if (loop) {
    result = static_cast<int>(static_cast<u32>(index) % unknown390);
  } else {
    u32 adjusted = static_cast<u32>(index) - unknown390;
    result = static_cast<int>((adjusted / unknown390) * unknown390) + pos;
    unknown3a8.unknown00 = 9;
    unknown3a8.unknown08 = 5;
  }
  return result;
}

} // namespace ui
