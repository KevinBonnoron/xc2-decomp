#include "ui/input/ui_input_layer.h"

#include "fw/fw_pad.h"
#include "ui/ui_util.h"

namespace ui {

UIInputLayer::UIInputLayer(u32 handle, u32 priority, const InputSetup &setup) : unknown0c(priority), unknown40(handle), unknown44(0), unknown48(-1), unknown4c(true), unknown1d8(nullptr) {
  unknown50 = setup;
}

UIInputLayer::~UIInputLayer() {}

bool UIInputLayer::update() {
  const fw::PadData &pad = UIUtil::getPadData();
  EventData event;
  bool handled = false;
  for (InputAction *it = unknown50.unknown00.begin(); it != unknown50.unknown00.end() && !handled; ++it) {
    u32 button = UIUtil::convUIPadToFWPad(it->unknown00, false);
    if (!it->unknown0d) {
      continue;
    }
    if ((pad.unknown04 & button) == 0 && ((pad.unknown0c & button) == 0 || !it->unknown0c)) {
      continue;
    }

    switch (it->unknown00) {
    case 2:
      event.unknown00 = 5;
      event.unknown0c = 0;
      break;
    case 1:
      event.unknown00 = 4;
      event.unknown0c = 0;
      break;
    default:
      event.unknown00 = 7;
      event.unknown0c = it->unknown00;
      break;
    }
    event.unknown08 = unknown48;
    unknown10 = event;
    if (it->unknown0d) {
      event.unknown00 = 8;
      event.unknown0c = it->unknown02;
      unknown28 = event;
    }
    handled = true;
  }
  return handled || updateImpl();
}

void UIInputLayer::setupSelection(int index, u32 size) {
  int previous = unknown48;
  index = index < static_cast<int>(size) ? index : 0;
  unknown44 = size;
  unknown48 = index;
  unknown10.unknown00 = 6;
  unknown10.unknown10 = 0;
  unknown10.unknown14 = 0;
  unknown10.unknown08 = index;
  unknown10.unknown0c = previous;
}

void UIInputLayer::resetSelection() { unknown48 = -1; }

bool UIInputLayer::changeSelect(int index, u8 cause) {
  int previous = unknown48;
  if (previous == index || !unknown4c) {
    return false;
  }
  unknown10.unknown00 = 6;
  unknown10.unknown10 = cause;
  unknown10.unknown14 = 0;
  unknown10.unknown08 = index;
  unknown10.unknown0c = previous;
  unknown48 = index;
  return true;
}

bool UIInputLayer::isEnableSelect(int index) {
  if (unknown1d8 != nullptr) {
    return unknown1d8->isEnableSelect(unknown40, index);
  }
  return true;
}

void UIInputLayer::setActionEnable(u16 actId, bool enable) {
  for (InputAction *it = unknown50.unknown00.begin(); it != unknown50.unknown00.end(); ++it) {
    if (it->unknown02 == actId) {
      it->unknown0d = enable;
      return;
    }
  }
}

bool UIInputLayer::getActionEnable(u16 actId) {
  for (InputAction *it = unknown50.unknown00.begin(); it != unknown50.unknown00.end(); ++it) {
    if (it->unknown02 == actId) {
      return it->unknown0d;
    }
  }
  return false;
}

bool UIInputLayer::hasEventExt() const { return false; }

void UIInputLayer::clear() {
  unknown10 = EventData();
  unknown28 = EventData();
  clearExt();
}

void UIInputLayer::clearExt() {}

UIInputPad *UIInputLayer::castUIInputPad() { return nullptr; }

UIInputWheel *UIInputLayer::castUIInputWheel() { return nullptr; }

UIInputPointer *UIInputLayer::castUIInputPointer() { return nullptr; }

} // namespace ui
