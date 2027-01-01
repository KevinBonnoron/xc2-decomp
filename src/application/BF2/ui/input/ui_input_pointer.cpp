#include "ui/input/ui_input_pointer.h"

#include <math.h>

#include "framework/memory/framework_memory.h"
#include "fw/fw_pad.h"
#include "mm_mtl/reference_object.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UIInputPointer::UIInputPointer(u32 handle, u32 priority, const PointerSetup &setup)
    : UIInputLayer(handle, priority, setup), unknown1e0(setup.unknown188), unknown1e2(setup.unknown18a), unknown200(setup.unknown18c), unknown202(setup.unknown18e), unknown204(0, 0), unknown210(0.0f),
      unknown214(0.0f), unknown220(false), unknown224(1.0f), unknown240(false), unknown246(false), unknown248(1.0f), unknown24c(false), unknown258(1.0f) {}

UIInputPointer *UIInputPointer::create(u32 handle, u32 priority, const PointerSetup &setup, mm::mtl::IAllocator *allocator) {
// __LINE__ is the line argument of the operator new call.
#line 56
  return new (allocator, 16, __FILE__, __LINE__) UIInputPointer(handle, priority, setup);
}

UIInputPointer::~UIInputPointer() {
  if (unknown1e8.unknown10 != nullptr) {
    unknown1e8.unknown10->release();
    unknown1e8.unknown10 = nullptr;
  }
}

void UIInputPointer::setupPointerSelection(const SelectionSetup &setup) {
  if (unknown1e8.unknown10 != nullptr) {
    unknown1e8.unknown10->release();
    unknown1e8.unknown10 = nullptr;
  }
  unknown1e8 = setup;
  if (unknown1e8.unknown10 != nullptr) {
    unknown1e8.unknown10->addRef();
  }
  unknown224 = 1.0f;
  unknown204 = mm::Pnt<s16>(0, 0);
}

void UIInputPointer::changePointerPos(const mm::Pnt<s16> &pos) {
  if (unknown204.x != pos.x || unknown204.y != pos.y) {
    unknown242 = pos;
    unknown240 = true;
  }
}

void UIInputPointer::changeRegionScale(f32 scale) {
  if (unknown248 != scale) {
    unknown248 = scale;
    unknown246 = true;
  }
}

void UIInputPointer::changeRegionRect(const mm::Rect<s16> &rect) {
  unknown24e = rect;
  unknown24c = true;
}

void UIInputPointer::clearExt() { unknown228 = EventData(); }

const EventData *UIInputPointer::getInputEventExt() { return &unknown228; }

bool UIInputPointer::hasEventExt() const { return unknown228.unknown00 != 0; }

UIInputPointer *UIInputPointer::castUIInputPointer() { return this; }

bool UIInputPointer::updateImpl() {
  const fw::PadData &pad = UIUtil::getPadData();
  f32 stickX = pad.unknown24;
  f32 stickY = pad.unknown28;
  mm::Pnt<s16> pos = unknown204;
  if (unknown24c) {
    unknown1e8.unknown00 = unknown24e;
    unknown24c = false;
  }

  bool result = false;
  if (unknown240) {
    result = setPointerPos(unknown242, false, true);
    unknown240 = false;
  } else if (unknown246) {
    const f32 scale = unknown248 / unknown224;
    mm::Pnt<s16> scaled;
    scaled.x = scale * (pos.x - unknown1e8.unknown00.x);
    scaled.x += unknown1e8.unknown00.x;
    scaled.y = scale * (pos.y - unknown1e8.unknown00.y);
    scaled.y += unknown1e8.unknown00.y;
    unknown224 = unknown248;
    result = setPointerPos(scaled, false, false);
    unknown246 = false;
  } else if (sqrtf(stickX * stickX + stickY * stickY) == 0.0f) {
    if (unknown1e8.unknown10 != nullptr && unknown1e2 != 0 && !unknown220 && unknown48 != -1 && sqrtf(unknown210 * unknown210 + unknown214 * unknown214) != 0.0f) {
      UIObjectAcc acc(static_cast<UISelectObjList *>(unknown1e8.unknown10)->getContents(unknown48));
      if (acc.isValid() && acc.isDisp()) {
        mm::Rect<s16> rect;
        acc.getRect(rect, UIObjectAcc::RECT_SCALED);
        pos.x = rect.x + rect.width / 2;
        pos.y = rect.y + rect.height / 2;
        result = setPointerPos(pos, true, true);
        unknown220 = true;
      }
    }
  } else {
    const f32 speed = unknown1e0 * unknown258 < 1.0f ? 1.0f : unknown1e0 * unknown258;
    const f32 invLength = 1.0f / sqrtf(stickX * stickX + stickY * stickY);
    stickX *= invLength;
    stickY *= invLength;
    pos.x += static_cast<int>(speed * stickX);
    pos.y += static_cast<int>(-stickY * speed);
    result = setPointerPos(pos, false, true);
  }
  return result;
}

} // namespace ui
