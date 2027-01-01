#include "ml/win_view_frame.h"

#include "ml/cache_draw.h"
#include "ml/dev_graph.h"
#include "ml/event_view.h"
#include "ml/msg_param.h"
#include "ml/win_view.h"
#include "mm_mtl/fixstr.h"

namespace ml {

void WinViewFrame::setInfo(WinView *info) { m_info = info; }

bool WinViewFrame::evtFocusOn() { return true; }

bool WinViewFrame::evtFocusOff() {
  unknown38 = FMOVE_UNKNOWN_8;
  return true;
}

bool WinViewFrame::evtMousePickOff(EventView *event) {
  if (unknown38 == FMOVE_UNKNOWN_8) {
    return false;
  }
  unknown38 = FMOVE_UNKNOWN_8;
  return true;
}

WinViewFrame::WinViewFrame() : m_info(nullptr), unknown38(FMOVE_UNKNOWN_8), unknown3c(0.0f), unknown40(0.0f), unknown44(0.0f), unknown48(0.0f), unknown4c(0.0f), unknown60(4) {
  unknown08 = mm::Col4(0.5f, 0.5f, 0.5f, 1.0f);
  unknown18 = mm::Col4(0.8f, 0.8f, 0.8f, 1.0f);
  unknown28 = mm::Col4(0.4f, 0.5f, 0.6f, 1.0f);
  unknown50 = mm::Pnt<int>(0, 0);
  unknown58 = mm::Pnt<int>(0, 0);
}

mm::Col4 WinViewFrame::getColorTransparency() const {
  mm::Col4 color = unknown08;
  color.a *= m_info->unknown524;
  return color;
}

MCURSOR WinViewFrame::evtMouseSelect(const mm::Pnt<int> &pos) const {
  if (unknown38 == FMOVE_UNKNOWN_8) {
    return getFrameSelect(pos);
  }
  return getMove2MCursor(unknown38);
}

mm::Pnt<int> WinViewFrame::getFrame2ViewSizeOffset() const {
  mm::Pnt<int> offset(0, 0);
  u32 frameFlags = m_info->unknown3bc;
  if ((frameFlags & 1) && unknown851(m_info->unknown3b8)) {
    s16 width = unknown60;
    offset.x = width * 2;
    offset.y = offset.x;
    if (frameFlags & 2) {
      offset.y = width + offset.x + 0x16;
    }
  }
  return offset;
}

MCURSOR WinViewFrame::getMove2MCursor(FMOVE move) const {
  if (move == FMOVE_UNKNOWN_0 || move == FMOVE_UNKNOWN_3) {
    return MCURSOR_UNKNOWN_1;
  }
  if (move == FMOVE_UNKNOWN_1 || move == FMOVE_UNKNOWN_2) {
    return MCURSOR_UNKNOWN_2;
  }
  if (move == FMOVE_UNKNOWN_4 || move == FMOVE_UNKNOWN_5 || move == FMOVE_UNKNOWN_11) {
    return MCURSOR_UNKNOWN_3;
  }
  if (move == FMOVE_UNKNOWN_6 || move == FMOVE_UNKNOWN_7 || move == FMOVE_UNKNOWN_10) {
    return MCURSOR_UNKNOWN_4;
  }
  if (move == FMOVE_UNKNOWN_9) {
    return MCURSOR_UNKNOWN_5;
  }
  return MCURSOR_UNKNOWN_0;
}

MCURSOR WinViewFrame::getFrameSelect(const mm::Pnt<int> &pos) const { return getMove2MCursor(getFramePick(pos)); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: WinViewFrame::getFramePick (0x71007699bc). Bit 0 tested directly, the two state loads are widened with the frame flags (407 instructions against 378); with
// unknown851 for both bits the game's `tst #2` becomes `tst #3` (376); a helper taking the WinView gives 407.
static inline bool isFullScreenState(const u32 &flags) { return (flags & 1) != 0; }

// The 0x100 flag is tested in front of each check: with one enclosing `if` around the nine, the border width and pos.x are read once (345 instructions against 378).
WinViewFrame::FMOVE WinViewFrame::getFramePick(const mm::Pnt<int> &pos) const {
  mm::Rect<int> rect = m_info->getFrameAbsRect(true);
  bool isFrame = (m_info->unknown3bc & 1) && !isFullScreenState(m_info->unknown3b8) && !(m_info->unknown3b8 & 2);
  bool isTitle = (m_info->unknown3bc & 0x80) && !isFullScreenState(m_info->unknown3b8) && !(m_info->unknown3b8 & 2);
  if (isFrame) {
    if (isTitle && checkMFrame(rect, pos)) {
      return FMOVE_UNKNOWN_9;
    }
    if (!(m_info->unknown3bc & 0x100) && checkRTFrame(rect, pos)) {
      return FMOVE_UNKNOWN_0;
    }
    if (!(m_info->unknown3bc & 0x100) && checkLTFrame(rect, pos)) {
      return FMOVE_UNKNOWN_1;
    }
    if (!(m_info->unknown3bc & 0x100) && checkRBFrame(rect, pos)) {
      return FMOVE_UNKNOWN_2;
    }
    if (!(m_info->unknown3bc & 0x100) && checkLBFrame(rect, pos)) {
      return FMOVE_UNKNOWN_3;
    }
    if (!(m_info->unknown3bc & 0x100) && checkLFrame(rect, pos)) {
      return FMOVE_UNKNOWN_4;
    }
    if (!(m_info->unknown3bc & 0x100) && checkRFrame(rect, pos)) {
      return FMOVE_UNKNOWN_5;
    }
    if (!(m_info->unknown3bc & 0x100) && checkTFrame(rect, pos)) {
      return FMOVE_UNKNOWN_6;
    }
    if (!(m_info->unknown3bc & 0x100) && checkBFrame(rect, pos)) {
      return FMOVE_UNKNOWN_7;
    }
    if (!(m_info->unknown3bc & 0x100) && checkMFrame(rect, pos)) {
      return FMOVE_UNKNOWN_9;
    }
    if (checkSHFrame(pos)) {
      return FMOVE_UNKNOWN_10;
    }
  } else {
    if (isTitle && checkMFrame(rect, pos)) {
      return FMOVE_UNKNOWN_9;
    }
    if (checkSHFrame(pos)) {
      return FMOVE_UNKNOWN_10;
    }
  }
  return checkSVFrame(pos) ? FMOVE_UNKNOWN_11 : FMOVE_UNKNOWN_8;
}

bool WinViewFrame::checkLTFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> corner(rect.x, rect.y, unknown60, 0x10);
  mm::Rect<int> edge(rect.x, rect.y, 0x10, unknown60);
  if (corner.unknown001(pos)) {
    return true;
  }
  return edge.unknown001(pos);
}

bool WinViewFrame::checkTFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> frame(static_cast<s16>(rect.x + 0x10), rect.y, static_cast<s16>(rect.width - 0x20), unknown60);
  return frame.unknown001(pos);
}

bool WinViewFrame::checkBFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> frame(static_cast<s16>(rect.x + 0x10), static_cast<s16>(rect.y + rect.height - unknown60), static_cast<s16>(rect.width - 0x20), unknown60);
  return frame.unknown001(pos);
}

bool WinViewFrame::checkRTFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> corner(static_cast<s16>(rect.x + rect.width - unknown60), rect.y, unknown60, 0x10);
  mm::Rect<int> edge(static_cast<s16>(rect.width + rect.x - 0x10), rect.y, 0x10, unknown60);
  if (corner.unknown001(pos)) {
    return true;
  }
  return edge.unknown001(pos);
}

bool WinViewFrame::checkMFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  // 0x7100769fa4: the game reads the border with `ldrh` here, after `ldr w9, [x1]` (rect.x): the member is converted to u16 at each use. A `u16 border`
  // local does not match. The member stays s16 (P1): in this unit the game reads offset 0x60 with `ldrsh` at 36 places (the other frame checks,
  // getFrame2ViewRect, getFrameRect...) and with `ldrh` at 10 (renderSplitFrame, renderTitle, renderFrame, getFramePick and here; renderSplitFrame
  // and getFramePick also read it with `ldrsh`), so the `ldrh` readers convert.
  mm::Rect<int> frame(
      static_cast<s16>(rect.x + static_cast<u16>(unknown60)), static_cast<s16>(rect.y + static_cast<u16>(unknown60)), static_cast<s16>(rect.width - static_cast<u16>(unknown60) * 2), 0x16);
  return frame.unknown001(pos);
}

bool WinViewFrame::checkRBFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> corner(static_cast<s16>(rect.x + rect.width - static_cast<u16>(unknown60)), static_cast<s16>(rect.y + rect.height - 0x10), unknown60, 0x10);
  mm::Rect<int> edge(static_cast<s16>(rect.x + rect.width - 0x10), static_cast<s16>(rect.y + rect.height - static_cast<u16>(unknown60)), 0x10, unknown60);
  if (corner.unknown001(pos)) {
    return true;
  }
  return edge.unknown001(pos);
}

bool WinViewFrame::checkLBFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> corner(rect.x, static_cast<s16>(rect.y + rect.height - 0x10), unknown60, 0x10);
  mm::Rect<int> edge(rect.x, static_cast<s16>(rect.y + rect.height - unknown60), 0x10, unknown60);
  if (corner.unknown001(pos)) {
    return true;
  }
  return edge.unknown001(pos);
}

bool WinViewFrame::checkLFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> frame(rect.x, static_cast<s16>(rect.y + 0x10), unknown60, static_cast<s16>(rect.height - 0x20));
  return frame.unknown001(pos);
}

bool WinViewFrame::checkRFrame(const mm::Rect<int> &rect, const mm::Pnt<int> &pos) const {
  mm::Rect<int> frame(static_cast<s16>(rect.x + rect.width - unknown60), static_cast<s16>(rect.y + 0x10), unknown60, static_cast<s16>(rect.height - 0x20));
  return frame.unknown001(pos);
}

bool WinViewFrame::checkSHFrame(const mm::Pnt<int> &pos) const {
  if (m_info->isSplit(false) && m_info->isSplitHolizon() && (m_info->unknown3b8 & 0x20) == 0) {
    mm::Rect<int> rect = m_info->getSplitView2()->getAbsRect(true);
    mm::Rect<int> frame(rect.x, rect.y - unknown60, rect.width, unknown60);
    return frame.unknown001(pos);
  }
  return false;
}

bool WinViewFrame::checkSVFrame(const mm::Pnt<int> &pos) const {
  if (m_info->isSplit(false) && !m_info->isSplitHolizon() && (m_info->unknown3b8 & 0x20) == 0) {
    mm::Rect<int> rect = m_info->getSplitView2()->getAbsRect(true);
    mm::Rect<int> frame(rect.x - unknown60, rect.y, unknown60, rect.height);
    return frame.unknown001(pos);
  }
  return false;
}

void WinViewFrame::getRectClose(mm::Rect<int> &rect) const {
  mm::Rect<int> frame = m_info->getFrameRect(false);
  s16 border = unknown60;
  rect = mm::Rect<int>(border + static_cast<s16>(frame.width - border * 2) - 0x12, border + 2, 0x10, 0x12);
}

void WinViewFrame::renderTitle(DebDraw *draw) const {
  // Ruling 4: only this declaration order of the color components gives the game's registers (the gray result lands in the register of r, 0x710076918c); with the
  // three declared and initialised together in any order the gray lands in another register. Found by permuting the declarations.
  f32 b;
  f32 g;
  int width = m_info->getFrameRect(false).width;
  s16 border = unknown60;
  // The game truncates the width to 16 bits before the isCurrentChild call of hasCurrent (sxth at 0x710076912c) and keeps it across the draw calls; inline in
  // the `right` computation, after the calls, the sxth moves down and the function has 236 instructions instead of 237.
  int span = static_cast<s16>(width - border * 2);
  f32 r = unknown28.r;
  g = unknown28.g;
  b = unknown28.b;
  if (m_info->hasCurrent()) {
    f32 gray = r * 0.298912f + g * 0.586611f + b * 0.114477f;
    b = gray;
    r = gray;
    g = gray;
  }
  f32 alpha = m_info->unknown524;
  draw->begin(8, 4);
  int right = span + border;
  draw->add(right, border, mm::Col4(r, g, b, alpha));
  draw->add(border, border, mm::Col4(r * 0.5f, g * 0.5f, b * 0.5f, alpha));
  draw->add(right, border + 0x16, mm::Col4(r, g, b, alpha));
  draw->add(border, border + 0x16, mm::Col4(r * 0.5f, g * 0.5f, b * 0.5f, alpha));
  draw->end();
  if (!(m_info->unknown3bc & 0x400)) {
    int closeWidth = m_info->getFrameRect(false).width;
    s16 closeBorder = unknown60;
    int right2 = closeBorder + static_cast<s16>(closeWidth - closeBorder * 2);
    int left = right2 - 0x12;
    int top = closeBorder + 2;
    draw->setCol(mm::Col4::white);
    draw->begin(2, 2);
    draw->add(mm::Pnt<int>(left, top), mm::Pnt<int>(right2 - 2, closeBorder + 0x14));
    draw->add(mm::Pnt<int>(left, closeBorder + 0x14), mm::Pnt<int>(right2 - 2, top));
    draw->end();
  }
  m_info->fontStyle(FONT_STYLE_UNKNOWN_0);
  m_info->fontShadow(false);
  m_info->fontColor(unknown18);
  m_info->fontScale(1.0f, 1.0f);
  s16 textBorder = unknown60;
  m_info->font(textBorder, textBorder + 0xb - m_info->fontGetHeight() / 2, m_info->unknown4d0.c_str());
  m_info->fontFlush(true);
  draw->setZComp(false);
  draw->setZWrite(false);
  renderFrame(draw, mm::Rect<int>(0, 0, width, static_cast<s16>(unknown60 * 2 + 0x16)));
}

// Inline: render (same unit) reloads its rect after renderTitle (0x71007683c0), so no attribute of this function is inferred there.
inline void WinViewFrame::renderFrame(DebDraw *draw, const mm::Rect<int> &rect) const {
  mm::Col4 light = getColorTransparency();
  draw->setCol(mm::Col4(light.r * 1.2f, light.g * 1.2f, light.b * 1.2f, light.a));
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), unknown60, rect.height));
  draw->end();
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(mm::Pnt<int>(rect.x, static_cast<s16>(rect.y + rect.height - unknown60)), rect.width, unknown60));
  draw->end();
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(mm::Pnt<int>(static_cast<s16>(rect.x + rect.width - unknown60), rect.y), unknown60, rect.height));
  draw->end();
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), rect.width, unknown60));
  draw->end();
  mm::Col4 dark = getColorTransparency();
  draw->setCol(mm::Col4(dark.r * 0.8f, dark.g * 0.8f, dark.b * 0.8f, dark.a));
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(
      static_cast<s16>(rect.x + static_cast<u16>(unknown60) - 1), static_cast<s16>(rect.y + static_cast<u16>(unknown60)), 1, static_cast<s16>(rect.height - static_cast<u16>(unknown60) * 2)));
  draw->end();
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(
      static_cast<s16>(rect.x + static_cast<u16>(unknown60)), static_cast<s16>(rect.y + static_cast<u16>(unknown60) - 1), static_cast<s16>(rect.width - static_cast<u16>(unknown60) * 2), 1));
  draw->end();
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(mm::Pnt<int>(static_cast<s16>(rect.x - 1), static_cast<s16>(rect.y + rect.height - 1)), rect.width, 1));
  draw->end();
  draw->begin(9, 1);
  draw->add(mm::Rect<int>(mm::Pnt<int>(static_cast<s16>(rect.x + rect.width - 1), rect.y), 1, rect.height));
  draw->end();
}

// 1.0.0: 0x7100768cec. The colour of each draw is built by an inlined getColorTransparency (the transparency product comes before the three scaled components; written inside
// the Col4 constructor the loads and products are scheduled differently); the two arms repeat the draw sequence as the game does. The second rect of the vertical arm adds the border
// to the rect position with the rect operand first (`rect.x + unknown60 - 1`): the game loads the position before the border, the other operand order gives `add w8, w8, w9`.
void WinViewFrame::renderSplitFrame(DebDraw *draw, const mm::Pnt<int> &pos) const {
  mm::Rect<int> frame = m_info->getFrameRect(false);
  s16 line = m_info->getSplitLine(false);
  if (m_info->isSplitHolizon()) {
    int x = static_cast<s16>(pos.x);
    int top = static_cast<s16>(pos.y + line);
    int width = frame.width;
    u32 frameFlags = m_info->unknown3bc;
    if ((frameFlags & 1) && unknown851(m_info->unknown3b8)) {
      width -= unknown60 * 2;
      x += unknown60;
      top += unknown60;
    }
    if ((frameFlags & 2) && unknown851(m_info->unknown3b8)) {
      top += static_cast<s16>(unknown60 + 0x16);
    }
    mm::Col4 light = getColorTransparency();
    draw->setCol(mm::Col4(light.r * 1.2f, light.g * 1.2f, light.b * 1.2f, light.a));
    draw->begin(9, 1);
    draw->add(mm::Rect<int>(x, top, width, unknown60));
    draw->end();
    mm::Col4 dark = getColorTransparency();
    draw->setCol(mm::Col4(dark.r * 0.8f, dark.g * 0.8f, dark.b * 0.8f, dark.a));
    draw->begin(9, 1);
    draw->add(mm::Rect<int>(x, static_cast<s16>(unknown60 + top - 1), width, 1));
  } else {
    mm::Rect<int> rect(static_cast<s16>(pos.x + line), static_cast<s16>(pos.y), unknown60, frame.height);
    u32 frameFlags = m_info->unknown3bc;
    if ((frameFlags & 1) && unknown851(m_info->unknown3b8)) {
      rect.x += unknown60;
    }
    if ((frameFlags & 2) && unknown851(m_info->unknown3b8)) {
      rect.y += unknown60 + 0x16;
      rect.height += -0x16 - unknown60;
    }
    mm::Col4 light = getColorTransparency();
    draw->setCol(mm::Col4(light.r * 1.2f, light.g * 1.2f, light.b * 1.2f, light.a));
    draw->begin(9, 1);
    draw->add(rect);
    draw->end();
    mm::Col4 dark = getColorTransparency();
    draw->setCol(mm::Col4(dark.r * 0.8f, dark.g * 0.8f, dark.b * 0.8f, dark.a));
    draw->begin(9, 1);
    draw->add(mm::Rect<int>(static_cast<s16>(rect.x + unknown60 - 1), rect.y, 1, rect.height));
  }
  draw->end();
}

// The flag test is repeated in each chain: one enclosing `if` around the four is 332 instructions against 336, because the state is then
// read once. With the offsets of state 9 added to rect.x and rect.y directly, 3 register rows differ.
bool WinViewFrame::evtMouseMove(const mm::Pnt<int> &pos) {
  if (unknown38 == FMOVE_UNKNOWN_8) {
    return false;
  }
  mm::Pnt<int> parentPos = m_info->getParentView()->getFrameAbsPos(true);
  int dx = pos.x - parentPos.x;
  int dy = pos.y - parentPos.y;
  mm::Rect<int> rect = m_info->getFrameRect(true);
  if (!(m_info->unknown3bc & 0x200) && unknown38 == FMOVE_UNKNOWN_9) {
    mm::Pnt<int> move = pos;
    move.x -= unknown50.x;
    move.y -= unknown50.y;
    rect.unknown00 += move;
  }
  if (!(m_info->unknown3bc & 0x100) && (unknown38 == FMOVE_UNKNOWN_1 || unknown38 == FMOVE_UNKNOWN_3 || unknown38 == FMOVE_UNKNOWN_4)) {
    rect.width = rect.x + rect.width - dx + static_cast<int>(unknown40);
    rect.x = static_cast<int>(dx - unknown40);
    if (rect.width < 8) {
      s16 diff = 8 - rect.width;
      rect.width += diff;
      rect.x -= diff;
    }
  }
  if (!(m_info->unknown3bc & 0x100) && (unknown38 == FMOVE_UNKNOWN_0 || unknown38 == FMOVE_UNKNOWN_1 || unknown38 == FMOVE_UNKNOWN_6)) {
    rect.height = rect.y + rect.height - dy + static_cast<int>(unknown44);
    rect.y = static_cast<int>(dy - unknown44);
    if (rect.height < 8) {
      s16 diff = 8 - rect.height;
      rect.height += diff;
      rect.y -= diff;
    }
  }
  if (!(m_info->unknown3bc & 0x100) && (unknown38 == FMOVE_UNKNOWN_0 || unknown38 == FMOVE_UNKNOWN_2 || unknown38 == FMOVE_UNKNOWN_5)) {
    rect.width = dx - rect.x - static_cast<int>(unknown3c);
    if (rect.width < 8) {
      s16 diff = 8 - rect.width;
      rect.width += diff;
    }
  }
  if (!(m_info->unknown3bc & 0x100) && (unknown38 == FMOVE_UNKNOWN_2 || unknown38 == FMOVE_UNKNOWN_3 || unknown38 == FMOVE_UNKNOWN_7)) {
    rect.height = dy - rect.y - static_cast<int>(unknown48);
    if (rect.height < 8) {
      s16 diff = 8 - rect.height;
      rect.height += diff;
    }
  }
  m_info->setFrameRect(rect);
  if (m_info->isSplit(false)) {
    mm::Pnt<int> absPos = m_info->getAbsPos(true);
    int splitX = pos.x - absPos.x;
    int splitY = pos.y - absPos.y;
    if (unknown38 == FMOVE_UNKNOWN_10) {
      m_info->setSplitLine(static_cast<s16>(splitY - unknown4c));
    }
    if (unknown38 == FMOVE_UNKNOWN_11) {
      m_info->setSplitLine(static_cast<s16>(splitX - unknown4c));
    }
  }
  unknown50 = pos;
  return true;
}

// 1.0.0: 0x710076a8e4. The frame is picked at the mouse position and the offsets from the pick to the frame edges are kept for evtMouseMove. The `unknown3c` and `unknown48`
// offsets each read a frame rect of their own (WinView::getFrameRect(true) is inlined twice: its fullscreen test calls DevGraph::getRootWidth/getRootHeight each time).
// Forms measured: the flags test written first (`!(unknown3bc & 0x400) && !isChild`) is what keeps the game's `tbnz` on the child flag and the full word load of
// unknown3bc (the child test first gives `cbnz` and `ldrb`); `isChild` as the `|` of two booleans, each read through the parent again (the game reloads the parent after
// every call), gives the game's cset/orr.
// The position is read through a reference to the Pnt: through the 8-aligned EventView GVN merges the two int loads into one 64-bit load, which the game does not have.
bool WinViewFrame::evtMousePickOn(EventView *event) {
  if (event->unknown20 != 1) {
    return false;
  }
  unknown38 = getFramePick(event->pos);
  mm::Rect<int> frameRect = m_info->getFrameAbsRect(true);
  const mm::Pnt<int> &pos = event->pos;
  int dx = pos.x - frameRect.x;
  int dy = pos.y - frameRect.y;
  unknown40 = static_cast<f32>(dx);
  unknown44 = static_cast<f32>(dy);
  unknown3c = static_cast<f32>(dx - m_info->getFrameRect(true).width);
  unknown48 = static_cast<f32>(dy - m_info->getFrameRect(true).height);
  bool isChild = false;
  if (m_info->getParentView() != nullptr) {
    bool isFirst = m_info->getParentView()->getSplitView1() == m_info;
    bool isSecond = m_info->getParentView()->getSplitView2() == m_info;
    isChild = isFirst || isSecond;
  }
  if (!(m_info->unknown3bc & 0x400) && !isChild) {
    mm::Rect<int> close;
    getRectClose(close);
    if (dx >= close.x && dx < close.x + close.width && dy >= close.y && dy < close.y + close.height) {
      m_info->unknown3c0.add(9);
    }
  }
  if (m_info->isSplit(false)) {
    mm::Pnt<int> absPos = m_info->getAbsPos(true);
    int offset;
    if (m_info->isSplitHolizon()) {
      offset = event->pos.y - absPos.y - m_info->getSplitLine(true);
    } else {
      offset = event->pos.x - absPos.x - m_info->getSplitLine(true);
    }
    unknown4c = static_cast<f32>(offset);
  }
  unknown50 = event->pos;
  return unknown38 < FMOVE_UNKNOWN_8;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Called directly from render, the render rect temporary takes the stack slot below the rect and the split position (4 rows).
static void pushWholeRect(const mm::Rect<int> &rect, bool isFlush) { DevGraph::pushRect(rect, rect, mm::Rect<int>(0, 0, rect.width, rect.height), isFlush); }

// The intersection with the parent frame is written out as in WinView::normalizeAbsRect.
bool WinViewFrame::render(WinView *parent) const {
  if (m_info == nullptr) {
    return false;
  }
  mm::Rect<int> frame = m_info->getFrameRect(false);
  if (frame.width < 1 || frame.height < 1) {
    return false;
  }
  mm::Pnt<int> splitPos(0, 0);
  mm::Rect<int> rect = m_info->getFrameAbsRect(false);
  int right = rect.x + rect.width;
  if (right >= DevGraph::getRootWidth()) {
    rect.width = DevGraph::getRootWidth() - right + rect.width;
  }
  if (rect.width < 0) {
    rect.width = 0;
  }
  int bottom = rect.y + rect.height;
  if (bottom >= DevGraph::getRootHeight()) {
    rect.height = DevGraph::getRootHeight() - bottom + rect.height;
  }
  if (rect.height < 0) {
    rect.height = 0;
  }
  if (parent != nullptr) {
    mm::Rect<int> other = parent->getFrameAbsRect(false);
    int right = rect.x + rect.width;
    int otherRight = other.x + other.width;
    int maxRight = right > otherRight ? right : otherRight;
    int minLeft = rect.x < other.x ? rect.x : other.x;
    mm::Rect<int> result(0, 0, 0, 0);
    if (maxRight - minLeft < rect.width + other.width) {
      int bottom = rect.y + rect.height;
      int otherBottom = other.y + other.height;
      int maxBottom = bottom > otherBottom ? bottom : otherBottom;
      int minTop = rect.y < other.y ? rect.y : other.y;
      if (maxBottom - minTop < rect.height + other.height) {
        int x = rect.x > other.x ? rect.x : other.x;
        int y = rect.y > other.y ? rect.y : other.y;
        int clipRight = right < otherRight ? right : otherRight;
        int clipBottom = bottom < otherBottom ? bottom : otherBottom;
        result.x = x;
        result.y = y;
        result.width = clipRight - x;
        result.height = clipBottom - y;
      }
    }
    rect = result;
  }
  if (rect.width <= 0 || rect.height <= 0) {
    return false;
  }
  pushWholeRect(rect, true);
  mm::Rect<int> size = m_info->getFrameRect(false);
  DebDraw *draw = DebDraw::get(0xffffffff);
  draw->setZComp(false);
  draw->setZWrite(false);
  draw->setCol(getColorTransparency());
  if (m_info->isSplit(false)) {
    renderSplitFrame(draw, splitPos);
  }
  u32 frameFlags = m_info->unknown3bc;
  if ((frameFlags & 1) && unknown851(m_info->unknown3b8)) {
    mm::Rect<int> frameRect(0, 0, size.width, size.height);
    if (frameFlags & 2) {
      renderTitle(draw);
      frameRect.y += unknown60 + 0x16;
      frameRect.height -= unknown60 + 0x16;
    }
    renderFrame(draw, frameRect);
  }
  DevGraph::popRect();
  return true;
}

} // namespace ml
