#include "ui/input/ui_input_pad.h"

#include "framework/memory/framework_memory.h"
#include "fw/fw_pad.h"
#include "ui/ui_util.h"

namespace ui {

UIInputPad::UIInputPad(u32 handle, u32 priority, const PadSetup &setup)
    : UIInputLayer(handle, priority, setup), unknown1e0(setup.unknown00), unknown368(setup.unknown188), unknown378(0), unknown37c(0), unknown390(0), unknown394(0), unknown39c(0), unknown3a0(0) {
  int next = 0;
  int previous = 0;
  int lineNext = 0;
  int linePrevious = 0;
  int pageNext = 0;
  int pagePrevious = 0;
  switch (setup.unknown188.unknown06) {
  case 1:
    next = 8;
    previous = 7;
    pageNext = 9;
    pagePrevious = 10;
    break;
  case 2:
    next = 9;
    previous = 10;
    break;
  case 3:
    next = 14;
    previous = 11;
    break;
  case 4:
    next = 20;
    previous = 19;
    break;
  case 5:
    next = 21;
    previous = 22;
    break;
  case 6:
    next = 9;
    previous = 10;
    lineNext = 8;
    linePrevious = 7;
    break;
  case 7:
    next = 15;
    previous = 12;
    break;
  case 8:
    next = 24;
    previous = 23;
    break;
  case 9:
    next = 25;
    previous = 26;
    break;
  }
  unknown378 = UIUtil::convUIPadToFWPad(next, true);
  unknown37c = UIUtil::convUIPadToFWPad(previous, true);
  unknown380 = UIUtil::convUIPadToFWPad(lineNext, true);
  unknown384 = UIUtil::convUIPadToFWPad(linePrevious, true);
  unknown388 = UIUtil::convUIPadToFWPad(pageNext, true);
  unknown38c = UIUtil::convUIPadToFWPad(pagePrevious, true);
  unknown398 = setup.unknown188.unknown00;
}

UIInputPad::~UIInputPad() {}

UIInputPad *UIInputPad::create(u32 handle, u32 priority, const PadSetup &setup, mm::mtl::IAllocator *allocator) {
// __LINE__ is the line argument of the operator new call.
#line 113
  return new (allocator, 16, __FILE__, __LINE__) UIInputPad(handle, priority, setup);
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
  unknown368.unknown00 = loop;
  unknown398 = loop;
}

void UIInputPad::clearExt() { unknown3a8 = EventData(); }

const EventData *UIInputPad::getInputEventExt() { return &unknown3a8; }

bool UIInputPad::hasEventExt() const { return unknown3a8.unknown00 != 0; }

UIInputPad *UIInputPad::castUIInputPad() { return this; }

// The same two-sided dash test is written out six times; a shared helper gives 71 instructions against the game's 76 (ruling 8).
int UIInputPad::moveSelect(const fw::PadData &pad, u32 trigger, int index) {
  if ((pad.unknown04 & unknown378) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown378) != 0)) {
    return fixSelectNo(index + trigger, false, (pad.unknown04 & unknown378) != 0);
  }
  if ((pad.unknown04 & unknown37c) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown37c) != 0)) {
    return fixSelectNo(index - trigger, false, (pad.unknown04 & unknown37c) != 0);
  }
  if (unknown390 != 0) {
    if ((pad.unknown04 & unknown380) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown380) != 0)) {
      return fixSelectNo(unknown390 * trigger + index, true, (pad.unknown04 & unknown380) != 0);
    }
    if ((pad.unknown04 & unknown384) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown384) != 0)) {
      return fixSelectNo(index - unknown390 * trigger, true, (pad.unknown04 & unknown384) != 0);
    }
    return index;
  }
  if (unknown39c != 0) {
    if ((pad.unknown04 & unknown388) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown388) != 0)) {
      int next = unknown39c * trigger + index;
      return fixSelectNo(next < unknown44 ? next : unknown44 - 1, false, (pad.unknown04 & unknown388) != 0);
    }
    if ((pad.unknown04 & unknown38c) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown38c) != 0)) {
      int prev = index - unknown39c * trigger;
      return fixSelectNo(prev < 0 ? 0 : prev, false, (pad.unknown04 & unknown38c) != 0);
    }
    return index;
  }
  return index;
}

int UIInputPad::fixSelectNo(int index, bool up, bool wrap) {
  // The chain keeps the loop computation before the unknown390 == 0 test; folding it into `loop = unknown368.unknown00 && (unknown368.unknown02 == 2 || wrap)` gives 143 instructions against 142
  // (ruling 2).
  bool mode2 = unknown368.unknown02 == 2;
  bool loopEnabled = unknown368.unknown00;
  bool lineWrap = mode2 || wrap;
  bool loop = loopEnabled && lineWrap;
  if (unknown390 == 0) {
    int result;
    if (index < 0) {
      if (loop && unknown398) {
        result = unknown44 - 1;
      } else {
        result = 0;
        unknown3a8.unknown00 = 9;
        unknown3a8.unknown08 = 2;
      }
    } else if (index < unknown44) {
      result = index;
    } else if (loop && unknown398) {
      result = 0;
    } else {
      result = unknown44 - 1;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 1;
    }
    return result;
  }
  int line = index / unknown390;
  if (index < 0) {
    line = -1;
  }
  if (!up) {
    int currentLine = unknown48 / unknown390;
    int result;
    if (line < currentLine) {
      if (unknown398) {
        int next = currentLine * unknown390 + unknown390 - 1;
        result = next < unknown44 ? next : unknown44 - 1;
      } else {
        result = currentLine * unknown390;
        unknown3a8.unknown00 = 9;
        unknown3a8.unknown08 = 4;
      }
    } else if (line > currentLine) {
      if (!unknown398) {
        result = (currentLine + 1) * unknown390 - 1;
        unknown3a8.unknown00 = 9;
        unknown3a8.unknown08 = 3;
      } else {
        result = currentLine * unknown390;
      }
    } else if (index < unknown44) {
      result = index;
    } else if (!unknown398) {
      result = unknown44 - 1;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 3;
    } else {
      result = currentLine * unknown390;
    }
    return result;
  }
  int totalLines = unknown44 / unknown390;
  int pos;
  if (index < 0) {
    pos = unknown390 - (-index % unknown390);
  } else {
    pos = index % unknown390;
  }
  if (unknown44 % unknown390 != 0) {
    totalLines++;
  }
  int result;
  if (line < 0) {
    if (loop) {
      result = (totalLines - 1) * unknown390 + pos;
      if (result >= unknown44) {
        result -= unknown390;
      }
    } else {
      result = pos < unknown390 ? pos : pos - unknown390;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 6;
    }
  } else if (line >= unknown394) {
    if (loop) {
      result = pos;
    } else {
      result = (totalLines - 1) * unknown390 + pos;
      unknown3a8.unknown00 = 9;
      unknown3a8.unknown08 = 5;
    }
  } else if (index < unknown44) {
    result = index;
  } else if (loop) {
    result = index % unknown390;
  } else {
    result = ((index - unknown390) / unknown390) * unknown390 + pos;
    unknown3a8.unknown00 = 9;
    unknown3a8.unknown08 = 5;
  }
  return result;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Returns the line selection max, or the select size without one; line gets the line selection max. No game symbol (inlined). Single user: updateImpl (0x71006d979c).
// Forms tried without it: the assignments and the ternary written in both branches (171 instructions against 170), a helper taking the pad by reference (the load of
// unknown44 becomes unconditional).
static u32 getLineSelectSize(const UIInputPad *pad, u32 &line) {
  line = pad->unknown390;
  if (line != 0) {
    return line;
  }
  return pad->unknown44;
}

bool UIInputPad::updateImpl() {
  if (unknown44 == 0) {
    return false;
  }
  const fw::PadData &pad = UIUtil::getPadData();
  const int current = unknown48;
  u8 cause = 0;
  u32 lineMax = 0;
  u32 size = 0;
  // The dash tests are written out as in moveSelect; a shared helper swaps the operands of the game's ands.
  if ((pad.unknown04 & unknown378) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown378) != 0)) {
    cause = 1;
    size = getLineSelectSize(this, lineMax);
  } else if ((pad.unknown04 & unknown37c) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown37c) != 0)) {
    size = getLineSelectSize(this, lineMax);
  } else if (unknown390 != 0) {
    lineMax = unknown390;
    if ((pad.unknown04 & unknown380) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown380) != 0)) {
      size = unknown44 / lineMax;
    } else if ((pad.unknown04 & unknown384) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown384) != 0)) {
      size = unknown44 / lineMax;
    }
  } else if (unknown39c != 0) {
    if ((pad.unknown04 & unknown388) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown388) != 0)) {
      cause = 1;
      size = unknown44 / unknown39c + 1;
    } else if ((pad.unknown04 & unknown38c) != 0 || (unknown368.unknown02 != 0 && (pad.unknown0c & unknown38c) != 0)) {
      size = unknown44 / unknown39c + 1;
    }
  }
  const u32 count = lineMax == 0 ? size : lineMax;

  // The step grows while a direction is held: 1, then 10 after 60 frames, then 100 after 120.
  u32 step = 1;
  if (unknown368.unknown04 && unknown368.unknown02 != 0) {
    if ((pad.unknown00 & unknown378) != 0 || (pad.unknown00 & unknown37c) != 0) {
      if (unknown3a0 > 120) {
        step = 100;
      } else {
        step = unknown3a0++ > 60 ? 10 : 1;
      }
    } else {
      unknown3a0 = 0;
    }
  }

  if (count == 0) {
    return false;
  }
  const u32 amount = step < count ? step : count - 1;
  for (u32 i = amount; i < count;) {
    const int select = moveSelect(pad, i, current);
    const bool enable = isEnableSelect(select);
    i += amount;
    if (enable) {
      return changeSelect(select, cause) || hasEventExt();
    }
  }
  return changeSelect(-1, 0);
}

} // namespace ui
