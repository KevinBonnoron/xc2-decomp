#pragma once
#include "fw/fw_update_info.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_curve.h"
#include "ui/ctrl/ui_ctrl_manager.h"
#include "ui/ui_util.h"

namespace ui {

template <int N> class UICtrlSimple {
public:
  struct Range {
    Range() : from(0.0f), to(0.0f) {}
    Range(const f32 &from, const f32 &to) : from(from), to(to) {}

    f32 from;
    f32 to;
  };

  UICtrlSimple() : values(), curve(nullptr), time(0.0f), duration(0.0f), speedFactor(1.0f), loop(false), pause(false) {
    for (int i = 0; i < N; i++) {
      values[i] = 0.0f;
    }
  }

  void update(f32 deltaTime) {
    if (deltaTime == 0.0f) {
      return;
    }
    if (time == duration || pause) {
      return;
    }

    time += speedFactor * deltaTime;
    if (time >= duration) {
      if (loop) {
        time -= duration;
      } else {
        time = duration;
      }
    }
    f32 rate = curve != nullptr ? curve->calc(time, 0.0f, 1.0f, duration) : time / duration;
    for (int i = 0; i < N; i++) {
      values[i] = ranges[i].from + rate * (ranges[i].to - ranges[i].from);
    }
  }

  // Inferred role: starts the interpolation over the given ranges; original name unknown. No game symbol (inlined). Used by UICtrlFrame::movePoint (0x71006ccc90),
  // UICtrlCursorSelect::setSelIndex (0x71006cbdcc) and UICtrlRevolveSelect::moveCenterOffset (0x71006d07cc). In movePoint (90 instructions) the stores written in the caller give 93, the
  // ranges copied as a whole 92, and the values passed as two arrays instead of ranges 90 with the registers of x and y exchanged.
  void unknown001(const Range (&newRanges)[N], f32 newDuration, CURVE_TYPE curveType) {
    time = 0.0f;
    duration = newDuration;
    speedFactor = 1.0f;
    curve = UIUtil::getCurve(curveType);
    for (int i = 0; i < N; i++) {
      ranges[i].from = newRanges[i].from;
      ranges[i].to = newRanges[i].to;
      values[i] = newRanges[i].from;
    }
    loop = false;
  }

  // Inferred role: sets the range of one value; original name unknown. No game symbol (inlined). Used by unknown002 and startFromValue: in unknown002 the game keeps the start value packed
  // from before the getCurve call and adds the end value after it, which needs the end value to be a parameter of its own here. With the Range assigned directly in unknown002,
  // UICtrlFrame::setScale gets 47 instructions against 45, and in startFromValue UIObjectNumberPlugin::setNumber gets 65 against 62.
  void unknown003(int index, f32 from, f32 to) { ranges[index] = Range(from, to); }

  // Inferred role: starts the interpolation of the first value; original name unknown. No game symbol (inlined). Used by UICtrlFrame::setScale (0x71006ccbdc),
  // UICtrlRevolveSelect::setIndex (0x71006d05c4) and UIObjectDispPlugin::setDisp (0x71006e6104). In setScale (45 instructions) the stores written in the caller give 42 or 43, unknown001 43, and the
  // start value passed by value 45 with the packing after the getCurve call.
  void unknown002(const f32 &from, f32 to, f32 newDuration, CURVE_TYPE curveType) {
    time = 0.0f;
    duration = newDuration;
    speedFactor = 1.0f;
    curve = UIUtil::getCurve(curveType);
    unknown003(0, from, to);
    values[0] = from;
    loop = false;
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // No game symbol (inlined). Used only by UIObjectNumberPlugin::setNumber (0x71006e7434): the game packs the range after the getCurve call there. Through unknown002 the start value is
  // packed before it (65 instructions against 62), and with the start value taken by value in unknown002, UICtrlFrame::setScale packs it after the call (45 instructions, no match).
  void startFromValue(f32 from, f32 to, f32 newDuration, CURVE_TYPE curveType) {
    time = 0.0f;
    duration = newDuration;
    speedFactor = 1.0f;
    curve = UIUtil::getCurve(curveType);
    unknown003(0, from, to);
    values[0] = from;
    loop = false;
  }

  bool isBusy() const { return time != duration; }

  Range ranges[N];
  f32 values[N];
  const UICtrlCurve *curve;
  f32 time;
  f32 duration;
  f32 speedFactor;
  bool loop;
  bool pause;
};

template <typename T> class UICtrlSimpleUpdater : public IUICtrlUpdater {
public:
  UICtrlSimpleUpdater() : ctrl(nullptr) {}

  virtual bool updateCtrl(const fw::UpdateInfo &info) {
    if (ctrl == nullptr) {
      return false;
    }
    ctrl->update(info.unknown04);
    return ctrl->isBusy();
  }

  T *ctrl;
};

} // namespace ui
