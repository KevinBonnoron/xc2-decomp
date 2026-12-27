#pragma once

#include <stddef.h>

#include "mm_math/mm_pnt.h"

namespace mm {

template <typename T> struct Rect {
  Rect() {}
  Rect(T x, T y, T width, T height) : x(x), y(y), width(width), height(height) {}
  Rect(const Pnt<T> &pos, const Pnt<T> &size) : x(pos.x), y(pos.y), width(size.x), height(size.y) {}
  Rect(const Pnt<T> &pos, const T &width, const T &height) : x(pos.x), y(pos.y), width(width), height(height) {}
  Rect(const Rect &other) : x(other.x), y(other.y), width(other.width), height(other.height) {}

  static const Rect &zero() {
    static Rect r(0, 0, 0, 0);
    return r;
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
  // existence only the match proves; rename if a sibling build gives a symbol.
  // BouRect::isInside at 0x7100105b0c uses separate 32-bit loads; accessing the fields through
  // BouRect widens the x/y loads. A returned && chain puts the y bound add before the comparison
  // (27 instructions, 12 differing lines), unlike the separate tests at 0x7100105b5c.
  bool isInsidePoint(const Pnt<T> &point) const {
    T left = x + (width < 0 ? width : 0);
    T absWidth = width < 0 ? -width : width;
    T top = y + (height < 0 ? height : 0);
    T absHeight = height < 0 ? -height : height;
    if (point.x < left || point.x >= left + absWidth) {
      return false;
    }
    if (point.y < top || point.y >= top + absHeight) {
      return false;
    }
    return true;
  }

  // Inferred role: whether the point lies in [x, x + width) x [y, y + height); original name unknown. Used by
  // ml::DesktopIcon::startEvent (0x710075fe40) and selectEvent (0x710075fed8). Written out on the members of the icon,
  // the two functions do not match (startEvent: one 64-bit load of width and height, 40 instructions; selectEvent: the
  // rect y loaded before the event y); as a member of the base Rect the loads stay separate and both match (38 and 24).
  bool unknown001(const Pnt<T> &point) const {
    if (point.x < x) {
      return false;
    }
    if (point.x >= x + width) {
      return false;
    }
    if (point.y < y) {
      return false;
    }
    return point.y < y + height;
  }

  // The game reads the position and the size as one mm::Pnt<T> each (a single 64-bit load for T = int, see
  // ml::WinView::updateViewPort, and fw::debug::DebugInputKeyboard::renderImpl passing the rect and its size to
  // fw::debug::drawLineSquare2D(Pnt, Pnt)). The Pnt views have no game symbol: unknown00 is the position and unknown08
  // the size for T = int; original member names unknown.
  union {
    struct {
      T x;
      T y;
    };
    Pnt<T> unknown00;
  };
  union {
    struct {
      T width;
      T height;
    };
    Pnt<T> unknown08;
  };
};

static_assert(offsetof(Rect<int>, unknown08) == 0x08, "");
static_assert(sizeof(Rect<int>) == 0x10, "");
static_assert(offsetof(Rect<short>, unknown08) == 0x04, "");
static_assert(sizeof(Rect<short>) == 0x08, "");

} // namespace mm
