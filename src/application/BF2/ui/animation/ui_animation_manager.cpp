#include "ui/animation/ui_animation_manager.h"

#include "framework/memory/framework_memory.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UIAnimationManager::UIAnimationManager() {}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: ~UIAnimationManager (0x71006c9754). Erases the element at it, deletes it and returns the next position. Written out in the destructor's loop, the registers of the iterator and the element are
// swapped (74 instructions both ways).
static mm::mtl::IntrusiveList<UIAnimationManager::AnimationInfo>::iterator eraseAndDelete(mm::mtl::IntrusiveList<UIAnimationManager::AnimationInfo> &list,
                                                                                          mm::mtl::IntrusiveList<UIAnimationManager::AnimationInfo>::iterator it) {
  UIAnimationManager::AnimationInfo *element = it.get();
  it = list.erase(it);
  delete element;
  return it;
}

UIAnimationManager::~UIAnimationManager() {
  for (mm::mtl::IntrusiveList<AnimationInfo>::iterator it = unknown08.begin(); it != unknown08.end();) {
    it = eraseAndDelete(unknown08, it);
  }
}

void UIAnimationManager::update(const fw::UpdateInfo &info) {
  for (mm::mtl::IntrusiveList<AnimationInfo>::iterator it = unknown08.begin(); it != unknown08.end();) {
    UIObjectAcc acc(it->unknown10);
    if (acc.isTerm()) {
      AnimationInfo *object = it.get();
      it = unknown08.erase(it);
      delete object;
    } else {
      bool playing = acc.isPlayingAnimation();
      if (it->unknown14 != playing) {
        if (!playing && it->unknown14) {
          UIEventManager::EventInfo event;
          event.unknown00 = it->unknown18;
          event.unknown08.unknown00 = 0xc;
          UIEventManager::get()->pushObjectEvent(event);
        }
        it->unknown14 = playing;
      }
      ++it;
    }
  }
}

bool UIAnimationManager::registObject(u32 object) {
  UIObjectAcc acc(object);
  if (!acc.isImage() || !acc.hasAnimation()) {
    return false;
  }

// __LINE__ is the line argument of the operator new call.
#line 104
  AnimationInfo *info = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) AnimationInfo;
  info->unknown10 = object;
  info->unknown18 = object;
  info->unknown14 = false;
  unknown08.push_back(info);
  return true;
}

void UIAnimationManager::changeEventHandleObject(u32 object, u32 handler) {
  for (mm::mtl::IntrusiveList<AnimationInfo>::iterator it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown10 == object) {
      it->unknown18 = handler;
    }
  }
}

void UIAnimationManager::resetEventHandleObject(u32 object) {
  for (mm::mtl::IntrusiveList<AnimationInfo>::iterator it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown10 == object) {
      it->unknown18 = object;
    }
  }
}

} // namespace ui
