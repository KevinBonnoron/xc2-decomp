#include "ui/object/ui_layout_object.h"

#include "framework/memory/framework_memory.h"
#include "layer/layer_acc_layout_obj.h"
#include "layer/layer_acc_manager.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/rtti.h"
#include "ui/layout/ui_layout_data.h"
#include "ui/ui_displayinfo.h"
#include "ui/ui_object_base.h"
#include "ui/ui_object_list.h"
#include "ui/ui_transform.h"
#include "ui/ui_util.h"

namespace layer {
class LayerBase;
} // namespace layer

namespace ui {

namespace {

// Inferred role: visits each layout child of the list and stops early when fn returns false; original helper name unknown.
template <typename Fn>
void unknown001(UIObjectList *list, Fn fn) {
  mm::mtl::IntrusiveList<UIObject>::iterator it = list->unknown08.begin();
  mm::mtl::IntrusiveList<UIObject>::iterator end = list->unknown08.end();
  for (; it != end; ++it) {
    UIObject *object = it.get();
    if (object->unknownd8 != UI_OBJECT_TYPE_LAYOUT) {
      continue;
    }
    UILayoutObject *child = object->getRTTI()->isKindOf(&UILayoutObject::m_rtti) ? static_cast<UILayoutObject *>(object) : nullptr;
    if (!fn(child)) {
      return;
    }
  }
}

} // namespace

UILayoutObject::UILayoutObject(layer::LayerBase *layer, const mm::mtl::FixStr<32> &name) : UIObject(layer, name, UI_OBJECT_TYPE_LAYOUT) {
  unknown118.x = 0;
  unknown118.y = 0;
  // The null store to unknown108 is what fuses with unknown110 into the game's single stp at 0x108.
  unknown108 = nullptr;
  unknown110 = nullptr;
  // __LINE__ must be 41 as in the original file: the game passes 0x29 to operator new.
#line 41
  unknown108 = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectList();
}

u32 UILayoutObject::duplicateImpl(u32 parent) {
  UILayoutObject *layoutObject = UIUtil::getLayoutObject(parent);
  if (layoutObject == nullptr) {
    return 0;
  }
  UILayoutObject *copy = create(layoutObject, unknowna0.c_str(), true, UIUtil::getProgAllocator());
  if (copy == nullptr) {
    return 0;
  }
  copy->setLayoutData(this);
  copy->addRef();
  u32 handle = layoutObject->unknown108->regist(copy, copy->unknowna0.c_str());
  if (handle != 0) {
    copy->setParent(parent);
    UIObjectList *list = unknown108;
    for (mm::mtl::IntrusiveList<UIObject>::iterator it = list->unknown08.begin(); it != list->unknown08.end(); ++it) {
      if (!it.get()->duplicate(handle)) {
        layoutObject->unknown108->release(copy);
        handle = 0;
        break;
      }
    }
  }
  copy->release();
  return handle;
}

UILayoutObject *UILayoutObject::create(UILayoutObject *parent, const mm::mtl::FixStr<32> &name, bool flag, mm::mtl::IAllocator *allocator) {
  layer::LayerBase *layer;
  if (parent != nullptr) {
    layer::LayerAccLayoutObj layoutAcc(parent->unknownc8);
    layer = layoutAcc.createLayoutObj();
  } else {
    layer::LayerAccManager managerAcc;
    layer = managerAcc.createLayoutObj();
  }
  if (layer == nullptr) {
    return nullptr;
  }
  layer::LayerAccLayoutObj acc(layer);
  if (flag) {
    acc.createPriorityTbl(0x20);
  }
  acc.setAutoAnchorMode(layer::LAYER_ANCHOR_UNKNOWN_2);
  // __LINE__ must be 93 as in the original file: the game passes 0x5d to operator new.
#line 93
  return new (allocator, 16, __FILE__, __LINE__) UILayoutObject(layer, name.c_str());
}

UILayoutObject::~UILayoutObject() {
  if (unknown110 != nullptr) {
    unknown110->release();
    unknown110 = nullptr;
  }
  if (unknown108 != nullptr) {
    delete unknown108;
    unknown108 = nullptr;
  }
}

void UILayoutObject::update() {
  // The game reads the flag word once and reuses it after the parent lookup.
  u32 flags = unknown98.unknown001(0);
  bool term;
  if ((flags & (1 << UI_OBJECT_FLAG_DUPLICATE)) != 0 && getParentPtr() != nullptr) {
    term = getParentPtr()->unknown98.test(UI_OBJECT_FLAG_TERM);
  } else {
    term = (flags & (1 << UI_OBJECT_FLAG_TERM)) != 0;
  }
  if (!term && unknown98.test(UI_OBJECT_FLAG_SUSPEND)) {
    return;
  }
  UIObject::update();
  if (unknown108 == nullptr || unknown108->unknown20) {
    return;
  }
  unknown108->update();
  if (unknowndc == 0) {
    return;
  }
  if (unknown20.unknown24 || unknown108->unknown21) {
    updateSize();
  }
}

const mm::mtl::RTTI *UILayoutObject::getRTTI() const { return &m_rtti; }

void UILayoutObject::setLayoutData(UILayoutData *layoutData) {
  unknown110 = layoutData;
  layoutData->addRef();
}

void UILayoutObject::setLayoutData(UILayoutObject *layoutObject) {
  unknown110 = layoutObject->unknown110;
  unknown110->addRef();
}

bool UILayoutObject::isTermWithChild() const {
  if (unknown108 == nullptr) {
    return isTerm();
  }
  if (!isTerm()) {
    return false;
  }
  return unknown108->unknown20;
}

void UILayoutObject::reloadText() {
  if (unknown108 != nullptr) {
    unknown108->reloadText();
  }
}

u32 UILayoutObject::addChild(u32 parent, UIObject *child) {
  u32 handle = unknown108->regist(child, child->unknowna0.c_str());
  if (handle != 0) {
    child->setParent(parent);
  }
  return handle;
}

void UILayoutObject::setInitialize() {
  UIObjectBase::setInitialize();
  if (unknown108 != nullptr) {
    unknown108->unknown20 = false;
  }
}

void UILayoutObject::getDisplayOffset(u16 mode, mm::Pnt<s16> &offset) const {
  offset = unknown118;
  if (mode == UI_DISPLAY_MODE_CENTER) {
    offset.x += static_cast<s16>(static_cast<s32>(static_cast<f32>(unknown50.unknown2c) * unknown20.unknown10.x * 0.5f));
    offset.y += static_cast<s16>(static_cast<s32>(static_cast<f32>(unknown50.unknown2e) * unknown20.unknown10.y * 0.5f));
  }
}

u32 UILayoutObject::countChild(const char *name, u32 length) const {
  u32 count = 0;
  UIObjectList *list = unknown108;
  if (name == nullptr) {
    return count;
  }
  if (list == nullptr) {
    return count;
  }
  count = list->count(name, length);
  unknown001(unknown108, [&](UILayoutObject *child) {
    count += child->countChild(name, length);
    return true;
  });
  return count;
}

u32 UILayoutObject::searchChild(const char *name) const {
  u32 handle = 0;
  UIObjectList *list = unknown108;
  if (name == nullptr) {
    return handle;
  }
  if (list == nullptr) {
    return handle;
  }
  handle = list->search(name);
  if (handle != 0) {
    return handle;
  }
  unknown001(unknown108, [&](UILayoutObject *child) {
    handle = child->searchChild(name);
    return handle == 0;
  });
  return handle;
}

u32 UILayoutObject::searchDuplicatedChild(const char *name, u16 index) const {
  u32 handle = 0;
  UIObjectList *list = unknown108;
  if (name == nullptr) {
    return handle;
  }
  if (list == nullptr) {
    return handle;
  }
  handle = list->searchDuplicate(name, index);
  if (handle != 0) {
    return handle;
  }
  unknown001(unknown108, [&](UILayoutObject *child) {
    handle = child->searchDuplicatedChild(name, index);
    return handle == 0;
  });
  return handle;
}

u32 UILayoutObject::countActiveChild() const {
  if (unknown108 == nullptr || unknown98.test(UI_OBJECT_FLAG_SUSPEND)) {
    return 0;
  }
  u32 count = unknown108->countActive();
  UIObjectList *list = unknown108;
  for (UIObject *it = list->unknown08.begin().get(); it != list->unknown08.end().get(); it = static_cast<UIObject *>(it->unknown00)) {
    if (it->unknownd8 != UI_OBJECT_TYPE_LAYOUT) {
      continue;
    }
    UILayoutObject *child = it->getRTTI()->isKindOf(&UILayoutObject::m_rtti) ? static_cast<UILayoutObject *>(it) : nullptr;
    count += child->countActiveChild();
  }
  return count;
}

void UILayoutObject::apply() {
  UIObject::apply();
  if (unknown98.test(UI_OBJECT_FLAG_SUSPEND)) {
    return;
  }
  UIObjectList *list = unknown108;
  if (list == nullptr) {
    return;
  }
  for (mm::mtl::IntrusiveList<UIObject>::iterator it = list->unknown08.begin(); it != list->unknown08.end(); ++it) {
    UIObject &object = *it;
    object.apply();
    object.resetDirty();
  }
}

void UILayoutObject::setViewport(const mm::Rect<s16> &viewport) {
  layer::LayerAccLayoutObj acc(unknownc8);
  layer::LayerAccManager manager;
  acc.setViewPort(static_cast<f32>(viewport.x), static_cast<f32>(viewport.y), static_cast<f32>(viewport.width), static_cast<f32>(viewport.height));
  acc.setViewPortMode(true);
}

} // namespace ui
