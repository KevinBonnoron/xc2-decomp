#pragma once
#include "mm_math/mm_col4.h"

namespace event {

class FadeUpdater {
public:
  FadeUpdater();
  void clear();
  void update();
  void setup(int channel);
  void reserve(bool isFadeOut, int frame, const mm::Col4 *color);
  bool isFading() const;

  // Inferred role: reserve with the default color; original name unknown.
  void unknown001(bool isFadeOut, int frame) {
    unknown003(isFadeOut, frame);
    unknown0c = false;
  }

  // Inferred role: reserve with an explicit color; original name unknown.
  void unknown002(bool isFadeOut, int frame, const mm::Col4 &color) {
    unknown003(isFadeOut, frame);
    unknown0c = true;
    unknown10 = color;
  }

private:
  // Inferred role: queue the direction and duration common to both reservations; original name unknown.
  void unknown003(bool isFadeOut, int frame) {
    unknown04 = true;
    unknown05 = isFadeOut;
    unknown08 = frame;
  }
  int unknown00;      // Inferred role: channel; original member name unknown.
  bool unknown04;     // Inferred role: is reserved; original member name unknown.
  bool unknown05;     // Inferred role: is fade out; original member name unknown.
  int unknown08;      // Inferred role: frame; original member name unknown.
  bool unknown0c;     // Inferred role: has color; original member name unknown.
  mm::Col4 unknown10; // Inferred role: color; original member name unknown.
};

static_assert(sizeof(FadeUpdater) == 0x20, "");

} // namespace event
