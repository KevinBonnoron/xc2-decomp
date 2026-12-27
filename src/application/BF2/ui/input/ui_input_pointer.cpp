#include "ui/input/ui_input_pointer.h"

#include "framework/memory/framework_memory.h"
#include "mm_mtl/reference_object.h"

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

void UIInputPointer::clearExt() {
  unknown228.unknown00 = 0;
  unknown228.unknown08 = 0;
  unknown228.unknown0c = 0;
  unknown228.unknown10 = 0;
  unknown228.unknown14 = 0;
}

const EventData *UIInputPointer::getInputEventExt() { return &unknown228; }

bool UIInputPointer::hasEventExt() const { return unknown228.unknown00 != 0; }

UIInputPointer *UIInputPointer::castUIInputPointer() { return this; }

} // namespace ui
