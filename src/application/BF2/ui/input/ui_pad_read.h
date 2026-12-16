#pragma once

namespace fw {
struct PadData;
}

namespace ui {

class UIPadRead {
public:
  virtual ~UIPadRead() {}
  virtual const fw::PadData *uiGetControlPad() const = 0;
};

} // namespace ui
