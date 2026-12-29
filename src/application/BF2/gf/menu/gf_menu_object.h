#pragma once
#include <stddef.h>

#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_manager.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/intrusive_list.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/event/ui_object_listener.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"

namespace ui {
class IUIInputSelectionChecker;
class UIListInfoBase;
class UIStr;
} // namespace ui

namespace gf {

class GfMenuCallContext;

namespace GfMenuTypes {
struct Param;
} // namespace GfMenuTypes

class GfMenuObject : public mm::mtl::IntrusiveListNode<GfMenuObject> {
public:
  enum FLAG {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: initialized; original enumerator name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: finalized; original enumerator name unknown.
  };

  GfMenuObject(u32 handle);
  virtual ~GfMenuObject();
  virtual void initialize();
  virtual void finalize();
  virtual void update();
  virtual void reloadParam();
  static void attachExternalCall(u32 call, u32 object);
  static void detachExternalCall(u32 call);
  static bool existAttachedObject(u32 call);
  static u32 getAttachedObject(u32 call);
  static u16 registString(const ui::UIStr &string);
  static void releaseString(u16 id);
  static const ui::UIStr &getString(u16 id);
  static void startCallContext(GfMenuCallContext *context, u32 menu, u32 object);
  static void nextCallContext(GfMenuCallContext *context, u32 menu);
  static void addResultCallContext(u32 handle, u32 type, int value);
  static void termCallContext(u32 handle);
  static void setCallContextEventHandler(GfMenuCallContext *context, u32 handler);
  static void setupInputSelection(u32 handle, int index, u32 size);
  static void resetInputSelection(u32 handle);
  static void setupInputSelectionFromList(u32 handle, const ui::UIListInfoBase &list);
  static void setInputSelectionChecker(u32 handle, ui::IUIInputSelectionChecker *checker);
  static void setupPadLineSelection(u32 handle, u32 line);
  static void setPadLineSelectionLoop(u32 handle, bool loop);
  static void setPadLoopSetting(u32 handle, bool loop);
  static void setupPointerSelection(u32 handle, const ui::UIInputPointer::SelectionSetup &setup);
  static void changePointerPos(u32 handle, const mm::Pnt<s16> &pos);
  static void changePointerPosFromObject(u32 handle, u32 object);
  static void changePointerRegionScale(u32 handle, f32 scale);
  static void changePointerRegionRect(u32 handle, const mm::Rect<s16> &rect);
  static void migrateInput(u32 handle, u32 target);
  static void enableInput(u32 handle);
  static void disableInput(u32 handle);
  static bool setFSInputObject(u32 layer, u32 object);
  static u32 getFSInputObject(u32 layer);
  static void enableFSInput(u32 layer);
  static void disableFSInput();
  static bool isActiveFSInput(u32 layer);
  static void setInputActionEnable(u32 handle, u32 action, bool enable);
  static void setInputSelectEnable(u32 handle, bool enable);
  static void sendEvent(u32 handle, const ui::EventData &event, f32 delay);
  static void sendOpenEvent(u32 handle, int type, f32 delay);
  static void sendCloseEvent(u32 handle, int type, f32 delay);
  static void sendEventToChild(u32 handle, const ui::EventData &event, const char *name, f32 delay);
  static void sendEventToParent(u32 handle, const ui::EventData &event, const char *name, f32 delay);
  static void sendEventToParent(u32 handle, const ui::EventData &event, f32 delay);
  static void addNumberEventCondition(u32 handle, const char *name, u32 event, u32 value, f32 time);
  static void addNumberEventCondition(u32 handle, const char *name, u32 event, u32 value);
  static void addDispEventCondition(u32 handle, const char *name, u32 event, u32 value, bool duplicated);
  static void addPosEventCondition(u32 handle, const char *name, u32 event, u32 value);
  static void hookCtrlEvent(u32 handle, int ctrl);
  static void hookAnimationEvent(u32 handle, u32 object);
  static void changeFSLayer(u32 handle, u16 layer, bool keep);
  static void returnFSLayer(u32 handle);
  static void closeFSLayer(u32 handle, bool fade, bool keep);
  static u32 getMenuLayerID(u32 id);
  static u32 getMenuIconID(u32 id);
  static bool getMenuText(u32 id, u8 *&bdat, u32 &textId);
  static bool getMenuDesc(u32 id, u8 *&bdat, u32 &textId);
  static void changeFSSubLayer(u32 handle, u16 group, u16 layer, bool keep);
  static void returnFSSubLayer(u32 handle, u16 group);
  static void returnFSSubLayer(GfMenuObject *object);
  static void registFSLayerObject(u32 layer, u32 object);
  static void setFSShadowLayer(u32 layer, bool shadow);
  static void registFSLayerParam(u32 layer, const GfMenuTypes::Param &param);
  static bool getFSLayerParam(u32 layer, GfMenuTypes::Param &param);
  static void removeFSLayerParam(u32 layer);
  static void enableFSSwitching();
  static void disableFSSwitching();
  static void overrideFadeOutTime(u32 frame);
  static void clearLayerStatck(u32 handle, u16 group);
  static u32 registTimer(u32 handle, u16 id, f32 time, bool repeat);
  static void releaseTimer(u32 handle);
  static void setTimerSpeedFactor(u32 handle, f32 speedFactor);
  static void setText(u32 handle, u16 id);
  static void setTextWithStyle(u32 handle, u16 id);
  virtual void eventHudSceneChange(u32 scene);

  u32 unknown18; // Inferred role: handle; original member name unknown.
  u32 unknown1c; // Inferred role: flags; original member name unknown.
  u32 unknown20; // Inferred role: layer; original member name unknown.
};

static_assert(offsetof(GfMenuObject, unknown18) == 0x18, "");
static_assert(offsetof(GfMenuObject, unknown1c) == 0x1c, "");
static_assert(offsetof(GfMenuObject, unknown20) == 0x20, "");
static_assert(sizeof(GfMenuObject) == 0x28, "");

// Inferred role: work values every menu listener keeps at 0x0c; original type name unknown.
// Decision 2026-11-14 #36: a listener with other members clears the 16 bytes at 0x0c..0x1c as one unit in its constructor
// body, by assigning a default value, after the other members are built and without merging that clear with theirs
// (stp xzr, xzr, [x22, #0x30] before stur xzr, [x22, #0x14], stur xzr, [x22, #0x0c], str xzr, [x22, #0x20] at 0x71004c65a0
// in GfMenuObjQuestReward::create); the same pattern is in GfMenuObjCommonDetail::open, GfMenuObjBlDetail::create and
// GfMenuObjDrDetail::create. A member initialiser or a memset cannot give that order.
struct unknown142 {
  int unknown00[4]; // Inferred role: work values; original member name unknown.
};

static_assert(sizeof(unknown142) == 0x10, "");

// Inferred helper: requests an event with a parameter on a UI object after a delay; original name unknown.
inline void unknown140(u32 handle, u16 type, u32 param, f32 delay) {
  ui::EventData event;
  event.unknown08 = param;
  event.unknown0c = 0;
  event.unknown00 = type;
  ui::UIManager::get()->requestObjectEvent(handle, event, delay);
}

// Inferred helper: takes a reference of a new listener, registers it on a UI object and drops the reference; original name unknown. Written as a helper because a
// registration is the same three statements in every initialize (ChainAttack: 5 registrations, BladeCreate, CylinderSelect). The accessor is taken, not its handle: the handle is read
// after the reference is taken. Passed as a value it is loaded first and the load keeps the constructor's store of the count alive (ChainAttack::initialize, 442 instructions
// against the game's 437; BladeCreate::initialize 1444 against 1441; CylinderSelect::initialize 212 against 211).
inline void unknown172(const ui::UIObjectAcc &acc, ui::UIObjectListener *listener) {
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(acc.unknown10, listener);
  if (listener != nullptr) {
    listener->release();
  }
}

// Inferred helper: takes a reference of a new listener, registers it on a UI object given by its handle and drops the reference; original name unknown. For the initialize
// functions that look the handle up before they create the listener (DrEquip2: 4 registrations, 293 instructions; CharSelect: 9 registrations, 525 instructions; ExpGet).
inline void unknown173(u32 handle, ui::UIObjectListener *listener) {
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(handle, listener);
  if (listener != nullptr) {
    listener->release();
  }
}

// Inferred helper: takes a reference of a new listener, registers it on a named child of a UI object and drops the reference; original name unknown. The child is searched
// after the reference is taken, so it cannot be an argument of unknown173.
inline void unknown179(ui::UIObjectAcc &parent, const char *name, ui::UIObjectListener *listener) {
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(parent.searchChild(name), listener);
  if (listener != nullptr) {
    listener->release();
  }
}

// Inferred helper: creates a list of selectable objects from the general allocator of the menus; original name unknown.
inline ui::UISelectObjList *unknown185() {
  ui::UISelectObjList::CreateParam param;
  param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  return ui::UISelectObjList::create(param);
}

// Inferred helper: plays the cursor sound when the selection moved from a valid index; original name unknown.
inline void unknown186(u32 previous, u32 index) {
  if (previous != 0xffffffff && index != previous) {
    GfMenuObjUtil::playSECommonCursor();
  }
}

// Inferred helper: whether an event answers the call `call` with its first answer: `flag` is the event's answer word (0), `param` the id it carries; original name
// unknown. The values are arguments, so all three are read before the test and the two compares become one branch (GfMenuObjBlKizunaRing::MainListener::reciveEvent
// 0x7100416078, GfMenuObjWorldMap::PointSelectListener::reciveEvent 0x71004e9dd8).
inline bool unknown194(u32 flag, u32 param, u32 call) { return flag == 0 && call == param; }

// Inferred role: reads the position an event of type 10 carries in its first parameter; original name unknown.
inline void unknown191(const ui::EventData &event, s16 &x, s16 &y) {
  x = event.unknown08_u16;
  y = event.unknown0a;
}

// Inferred helper: scales and moves an image by its parameter; original name unknown.
inline void unknown181(ui::UIObjectAcc &image, const GfMenuObjUtil::ImageParam &param) {
  mm::Vec2 scale;
  image.getScale(scale);
  scale.x = param.unknown04 * scale.x;
  scale.y = param.unknown04 * scale.y;
  image.setScale(scale);
  GfMenuObjUtil::addPos(image.unknown10, param.unknown00, param.unknown02);
}

// Inferred helper: sends an event with two parameters to the object attached to a call; original name unknown.
inline void unknown141(u32 call, u16 type, u32 param0, u32 param1) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = type;
    event.unknown08 = param0;
    event.unknown0c = param1;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Requests an event on the object attached to a call unless it is terminating, after the given assignments to the event
// (event_) have set its parameters; the callers use the wrappers below. Inferred macro names; macros leave no trace in the
// binary. Macros rather than inline functions: the game expands this block in every caller, and as a function its inline
// cost reaches Clang 3.9's threshold once ui::EventData has its 8-aligned 64-bit slot at 0x10.
#define GF_MENU_REQUEST_EVENT_WITH(call, type, assignments)                                                                                                                                            \
  do {                                                                                                                                                                                                 \
    u32 handle_ = ::gf::GfMenuObject::getAttachedObject(call);                                                                                                                                         \
    if (::ui::UIObjectAcc(handle_).isValid()) {                                                                                                                                                        \
      if (!::ui::UIObjectAcc(handle_).isTerm()) {                                                                                                                                                      \
        ::ui::EventData event_;                                                                                                                                                                        \
        event_.unknown00 = type;                                                                                                                                                                       \
        assignments ::ui::UIManager::get()->requestObjectEvent(handle_, event_, 0.0f);                                                                                                                 \
      }                                                                                                                                                                                                \
    }                                                                                                                                                                                                  \
  } while (0)

// The event with only its type, or with its first N parameters set (the others keep the constructor's zero).
#define GF_MENU_REQUEST_EVENT(call, type) GF_MENU_REQUEST_EVENT_WITH(call, type, )
#define GF_MENU_REQUEST_EVENT1(call, type, p0) GF_MENU_REQUEST_EVENT_WITH(call, type, event_.unknown08 = p0;)
#define GF_MENU_REQUEST_EVENT2(call, type, p0, p1) GF_MENU_REQUEST_EVENT_WITH(call, type, event_.unknown08 = p0; event_.unknown0c = p1;)
#define GF_MENU_REQUEST_EVENT3(call, type, p0, p1, p2) GF_MENU_REQUEST_EVENT_WITH(call, type, event_.unknown08 = p0; event_.unknown0c = p1; event_.unknown10 = p2;)
#define GF_MENU_REQUEST_EVENT4(call, type, p0, p1, p2, p3) GF_MENU_REQUEST_EVENT_WITH(call, type, event_.unknown08 = p0; event_.unknown0c = p1; event_.unknown10 = p2; event_.unknown14 = p3;)

// Inferred helper: sends an event to the object attached to a call unless it is terminating, true when sent; original name unknown.
inline bool unknown143(u32 call, u16 type) {
  u32 handle = GfMenuObject::getAttachedObject(call);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      ui::EventData event;
      event.unknown00 = type;
      GfMenuObject::sendEvent(handle, event, 0.0f);
      return true;
    }
  }
  return false;
}

// Inferred helper: sends an event to the object attached to a call; original name unknown.
inline void unknown144(u32 call, u16 type) { unknown141(call, type, 0, 0); }

// Inferred helper: sends an event with only its type to the object attached to a call (parameters left to the event's
// constructor, unlike unknown144); original name unknown.
inline void unknown155(u32 call, u16 type) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = type;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: requests an event on the object attached to a call unless it is terminating; original name unknown.
inline void unknown145(u32 call, u16 type) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown00 = type;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: sends an event to the object attached to a call unless it is terminating; original name unknown.
inline void unknown146(u32 call, u16 type) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown00 = type;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: sends an event to a named child of the object attached to a call; original name unknown.
inline void unknown147(u32 call, const char *name, u16 type) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = type;
    GfMenuObject::sendEvent(acc.searchChild(name), event, 0.0f);
  }
}

// Inferred helper: sends an event to a named child of the object attached to a call through an accessor; original name unknown.
inline void unknown148(u32 call, const char *name, u16 type) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::UIObjectAcc child(acc.searchChild(name));
    ui::EventData event;
    event.unknown00 = type;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
  }
}

// Inferred helper: sends an event with a parameter to the object attached to a call, parameter stored first; original name unknown.
inline void unknown149(u32 call, u16 type, u32 param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown08 = param;
    event.unknown0c = 0;
    event.unknown00 = type;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: sends an event with a flag parameter to the object attached to a call; original name unknown.
inline void unknown150(u32 call, u16 type, bool param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = type;
    event.unknown08 = param;
    event.unknown0c = 0;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: sends an event with a 16-bit parameter to the object attached to a call; original name unknown.
inline void unknown156(u32 call, u16 type, u16 param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown0c = 0;
    event.unknown00 = type;
    event.unknown08_u16 = param;
    event.unknown0a = 0;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: sends an event with its first parameter to the object attached to a call (second parameter left to the
// event's constructor, unlike unknown141); original name unknown.
inline void unknown157(u32 call, u16 type, u32 param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = type;
    event.unknown08 = param;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

// Inferred helper: requests an event with its first parameter on a UI object after a delay (second parameter left to the
// event's constructor, unlike unknown140); original name unknown.
inline void unknown158(u32 handle, u16 type, u32 param, f32 delay) {
  ui::EventData event;
  event.unknown00 = type;
  event.unknown08 = param;
  ui::UIManager::get()->requestObjectEvent(handle, event, delay);
}

// Inferred helper: requests an event with its first parameter on a UI object, the second parameter cleared first (unlike
// unknown158, which leaves it to the event's constructor); original name unknown.
inline void unknown163(u32 handle, u16 type, u32 param) {
  ui::EventData event;
  event.unknown0c = 0;
  event.unknown00 = type;
  event.unknown08 = param;
  ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
}

// Inferred helper: requests an event with its first two parameters on a UI object, the last two cleared; original name unknown.
inline void unknown195(u32 handle, u16 type, u32 param0, u32 param1) {
  ui::EventData event;
  event.unknown10_u64 = 0;
  event.unknown0c = param1;
  event.unknown00 = type;
  event.unknown08 = param0;
  ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
}

// Inferred helper: requests an event with only its type on a UI object (parameters left to the event's constructor); original name unknown.
inline void unknown164(u32 handle, u16 type) {
  ui::EventData event;
  event.unknown00 = type;
  ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
}

// Inferred role: hides an object and takes away the input of a handle, read after the object is hidden; original name unknown.
inline void unknown192(ui::UIObjectAcc &acc, const u32 &handle) {
  acc.setDisp(false);
  GfMenuObject::disableInput(handle);
}

// Inferred helper: requests an event with a parameter on the object attached to a call unless it is terminating; original name unknown.
inline void unknown159(u32 call, u16 type, u32 param) {
  u32 handle = GfMenuObject::getAttachedObject(call);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      unknown140(handle, type, param, 0.0f);
    }
  }
}

// Inferred helper: starts a call context on the object attached to a call, true when the object exists; original name unknown.
inline bool unknown151(GfMenuCallContext *context, u32 call) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid()) {
    GfMenuObject::startCallContext(context, call, acc.unknown10);
    return true;
  }
  return false;
}

// Inferred helper: starts a call context on the object attached to a call unless it is terminating; original name unknown.
inline void unknown152(GfMenuCallContext *context, u32 call) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
  if (acc.isValid() && !acc.isTerm()) {
    GfMenuObject::startCallContext(context, call, acc.unknown10);
  }
}

// Inferred helper: starts a call context on the object attached to a call when the call can start, true when started; original name unknown.
inline bool unknown153(GfMenuCallContext *context, u32 call) {
  if (GfMenuObjUtil::checkCCStart(context) && GfMenuCallManager::get()->canCall(call)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(call));
    if (acc.isValid()) {
      GfMenuObject::startCallContext(context, call, acc.unknown10);
      return true;
    }
  }
  return false;
}

// Inferred helper: shows or hides the object attached to a call unless it is terminating; original name unknown.
static inline void unknown154(u32 call, bool isDisp) {
  u32 handle = GfMenuObject::getAttachedObject(call);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      ui::UIObjectAcc(handle).setDisp(isDisp);
    }
  }
}

} // namespace gf
