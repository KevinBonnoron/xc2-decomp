#include "framework/pad/pad_res_event.h"
#include "framework/pad/pad_res_event_manager.h"
#include "fw/fw_pad.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/map.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

PadRelay::PadRelay() : unknown00(-1), unknown04(-1) {}

PadRelay::~PadRelay() {}

void PadRelay::bind(int padNo, int type, mm::mtl::IAllocator *allocator) {
  unknown00 = padNo;
  unknown04 = type;
  unknown08.setAllocator(allocator);
  unknown20.setAllocator(allocator);
}

void PadRelay::unbind() {
  unknown20.clear();
  unknown08.clear();
  unknown20.setAllocator(nullptr);
  unknown08.setAllocator(nullptr);
  unknown00 = -1;
  unknown04 = -1;
}

void PadRelay::update() {
  PadResEventManager *manager = PadResEventManager::get();
  if (manager != nullptr) {
    const PadResEvent *event = manager->unknown08[unknown04].get();
    if (event != nullptr) {
      updateAction(*event);
      updateAxis(*event);
    }
  }
}

void PadRelay::updateAction(const PadResEvent &event) {
  for (u32 i = 0; i < event.unknown20; i++) {
    const ResActionInfo &info = event.m_resActionInfo[i];
    for (u32 j = 0; j < info.unknown10; j++) {
      if (checkAction(info.m_resAction[j])) {
        invokeAction(info);
        break;
      }
    }
  }
}

void PadRelay::updateAxis(const PadResEvent &event) {
  for (u32 i = 0; i < event.unknown30; i++) {
    invokeAxis(event.m_resAxisInfo[i]);
  }
}

void PadRelay::invokeAction(const ResActionInfo &info) {
  mm::mtl::FixStr<32> key(info.unknown00);
  mm::mtl::Map<mm::mtl::FixStr<32>, mm::mtl::Delegate<void()>>::iterator it = unknown08.find(key);
  if (it != unknown08.end() && it->second.isValid()) {
    it->second();
  }
}

void PadRelay::invokeAxis(const ResAxisInfo &info) {
  mm::mtl::FixStr<32> key(info.unknown00);
  mm::mtl::Map<mm::mtl::FixStr<32>, mm::mtl::Delegate<void(float)>>::iterator it = unknown20.find(key);
  if (it != unknown20.end() && it->second.isValid()) {
    const PadData &pad = PadManager::getControlPadData(unknown00);
    f32 value;
    switch (info.unknown08) {
    case 0:
      value = pad.unknown1c;
      break;
    case 1:
      value = pad.unknown20;
      break;
    case 2:
      value = pad.unknown24;
      break;
    case 3:
      value = pad.unknown28;
      break;
    default:
      value = 0.0f;
      break;
    }
    it->second(value * info.unknown0c);
  }
}

bool PadRelay::checkAction(const ResAction &action) {
  if (action.unknown08 == 0) {
    return false;
  }
  const PadData &pad = PadManager::getControlPadData(unknown00);
  for (u32 i = 0; i < action.unknown08; i++) {
    const ResAction::unknown001 &key = action.unknown00[i];
    u32 bit = getPadKey(key.unknown04);
    switch (key.unknown00) {
    case 0:
      if ((pad.unknown00 & bit) == 0) {
        return false;
      }
      break;
    case 1:
      if ((pad.unknown00 & bit) != 0) {
        return false;
      }
      break;
    case 2:
      if ((pad.unknown04 & bit) == 0) {
        return false;
      }
      break;
    case 3:
      if ((pad.unknown08 & bit) == 0) {
        return false;
      }
      break;
    case 4:
      if ((pad.unknown0c & bit) == 0) {
        return false;
      }
      break;
    case 5:
      if ((pad.unknown10 & bit) == 0) {
        return false;
      }
      break;
    case 6:
      if ((pad.unknown18 & bit) == 0) {
        return false;
      }
      break;
    case 7:
      if ((pad.unknown14 & bit) == 0) {
        return false;
      }
      break;
    default:
      return false;
    }
  }
  return true;
}

} // namespace fw
