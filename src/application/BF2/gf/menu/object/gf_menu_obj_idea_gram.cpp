#include "gf/menu/object/gf_menu_obj_idea_gram.h"

#include "gf/data/gf_data_idea.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixstr.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: call id of the idea gram layout; original name unknown.
constexpr u32 CALL_UNKNOWN_57 = 57;

// Inferred role: call id the idea gram moves to when it closes; original name unknown.
constexpr u32 CALL_UNKNOWN_58 = 58;

GfMenuObjIdeaGram::GfMenuObjIdeaGram(u32 handle) : GfMenuObject(handle) {}

GfMenuObjIdeaGram::~GfMenuObjIdeaGram() { ; }

void GfMenuObjIdeaGram::initialize() {
  ui::UIObjectAcc root(unknown18);
  attachExternalCall(CALL_UNKNOWN_57, ui::UIObjectAcc(unknown18, "LAY_driver").unknown10);
  GfMenuObject::initialize();
}

void GfMenuObjIdeaGram::finalize() { GfMenuObject::finalize(); }

void GfMenuObjIdeaGram::update() { GfMenuObject::update(); }

void GfMenuObjIdeaGram::open(GfMenuCallContext *context, const OpenParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(CALL_UNKNOWN_57));
  if (acc.isValid() && !acc.isTerm() && GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc main(acc.duplicateChild("LAY_main"));
    if (main.isValid()) {
      ui::UIObjectAcc layout(param.unknown00);
      if (layout.isValid()) {
        layout.setLayout(main.unknown10, param.unknown08);
      }
// __LINE__ must be 397 as in the original file: it is the line argument of operator new.
#line 397
      MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener();
      listener->addRef();
      ui::UIEventManager::get()->registObjectListener(main.unknown10, listener);
      if (listener != nullptr) {
        listener->release();
      }
      ui::EventData event;
      event.unknown0c = 0;
      event.unknown00 = 0x21;
      event.unknown08 = param.unknown10;
      ui::UIManager::get()->requestObjectEvent(main.unknown10, event, 0.0f);
      startCallContext(context, CALL_UNKNOWN_57, main.unknown10);
    }
  }
}

void GfMenuObjIdeaGram::close(GfMenuCallContext *context, f32 time) {
  if (GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_57)) {
    ui::EventData event;
    event.unknown0c = 0;
    event.unknown00 = 0x22;
    event.unknown08_f32 = time;
    ui::UIManager::get()->requestObjectEvent(context->unknown14, event, 0.0f);
    nextCallContext(context, CALL_UNKNOWN_58);
  }
}

void GfMenuObjIdeaGram::setIdeaPoint(GfMenuCallContext *context, u8 type, u32 point) {
  if (context != nullptr && context->unknown10 == CALL_UNKNOWN_57) {
    ui::EventData event;
    event.unknown08 = 0;
    event.unknown00 = 0x100;
    event.unknown0c = point;
    event.unknown08_u16 = type;
    ui::UIManager::get()->requestObjectEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjIdeaGram::setIdeaPointFromDriver(GfMenuCallContext *context, u32 driver) {
  SDataIdea data = {};
  GfMenuObjUtil::getIdeagramDriver(driver, data);
  setIdeaPointFromData(context, data);
}

void GfMenuObjIdeaGram::setIdeaPointFromData(GfMenuCallContext *context, const SDataIdea &data) {
  for (u32 i = 0; i < SDataIdea::IDEA_UNKNOWN_4; i++) {
    setIdeaPoint(context, i, data.unknown00[i].unknown00);
  }
}

void GfMenuObjIdeaGram::setIdeaPointFromBlade(GfMenuCallContext *context, u32 blade) {
  SDataIdea data = {};
  GfMenuObjUtil::getIdeagramBlade(blade, data);
  setIdeaPointFromData(context, data);
}

void GfMenuObjIdeaGram::addIdeaPoint(GfMenuCallContext *context, u8 type, int value, bool flag) {
  if (context != nullptr && context->unknown10 == CALL_UNKNOWN_57) {
    ui::EventData event;
    event.unknown00 = 0x101;
    event.unknown08_u16 = type;
    event.unknown0a = flag;
    event.unknown0c = value;
    ui::UIManager::get()->requestObjectEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjIdeaGram::addIdeaLevel(GfMenuCallContext *context, u8 type, int value, bool flag) {
  if (context != nullptr && context->unknown10 == CALL_UNKNOWN_57) {
    ui::EventData event;
    event.unknown00 = 0x102;
    event.unknown08_u16 = type;
    event.unknown0a = flag;
    event.unknown0c = value;
    ui::UIManager::get()->requestObjectEvent(context->unknown14, event, 0.0f);
  }
}

// Inferred role: add color and rotation of the image of an idea; original type name unknown.
struct unknown001 {
  const char *unknown00; // Inferred role: add color name; original member name unknown.
  f32 unknown08;         // Inferred role: rotation in degrees; original member name unknown.
};

// Inferred role: add color and rotation of the image of each idea; original name unknown.
static const unknown001 unknown007[] = {{"blue", 0.0f}, {"red", 270.0f}, {"select", 180.0f}, {"black", 90.0f}};

// Inferred role: names of the add images of the ideas; original name unknown.
static const char *unknown004[] = {"IMG_blue_add", "IMG_red_add", "IMG_white_add", "IMG_black_add"};

// Inferred role: names of the images of the ideas; original name unknown.
static const char *unknown005[] = {"IMG_blue", "IMG_red", "IMG_white", "IMG_black"};

// Inferred role: finds the image or the add image of an idea; original name unknown.
static u32 unknown003(u32 handle, u8 idea, bool isAdd) {
  if (isAdd) {
    if (idea < 4) {
      ui::UIObjectAcc acc(handle);
      return acc.searchChild(unknown004[idea]);
    }
  } else {
    if (idea < 4) {
      ui::UIObjectAcc acc(handle);
      return acc.searchChild(unknown005[idea]);
    }
  }
  return 0;
}

// Inferred role: shows the gauge animation of the level of an idea, or hides the image; original name unknown.
static void unknown006(u32 handle, u8 idea, u8 level, bool isAdd) {
  ui::UIObjectAcc acc(unknown003(handle, idea, isAdd));
  if (acc.isValid()) {
    if (level != 0) {
      mm::mtl::FixStr<16> name;
      name.format("gauge%d", level);
      acc.startAnimation(name.c_str(), false);
      acc.setAlpha(1.0f);
    } else {
      acc.setAlpha(0.0f);
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: idea named by the first parameter of an event. User: GfMenuObjIdeaGram::MainListener::reciveEvent (0x71004768c8), case 0x100. Tried: `u8 idea = event.unknown08;`, the unknown08_u16 view and
// the array view, 438 instructions each against 436 (clang widens the load to both parameters).
static inline u8 getIdeaParam(const u32 &param) { return param; }

void GfMenuObjIdeaGram::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(true);
    unknown28 = SDataIdea();
    unknown48 = SDataIdea();
    for (s16 i = 0; i != SDataIdea::IDEA_UNKNOWN_4; i++) {
      ui::UIObjectAcc(unknown003(acc.unknown10, i, false)).setAddColor(unknown007[i].unknown00);
      ui::UIObjectAcc(unknown003(acc.unknown10, i, true)).setAddColor("cyan");
      ui::UIObjectAcc(unknown003(acc.unknown10, i, false)).setRot(unknown007[i].unknown08 * 0.017453292f);
      ui::UIObjectAcc(unknown003(acc.unknown10, i, true)).setRot(unknown007[i].unknown08 * 0.017453292f);
      unknown006(acc.unknown10, i, unknown28.unknown00[i].unknown04, false);
      unknown006(acc.unknown10, i, unknown28.unknown00[i].unknown04, true);
    }
    unknown0c = 0;
    break;
  case 0x21:
    if (event.unknown08_f32 != 0.0f) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 1;
      param.unknown00 = event.unknown08_f32;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    }
    break;
  case 0x22:
    if (event.unknown08_f32 != 0.0f) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 2;
      param.unknown14 = 1;
      param.unknown00 = event.unknown08_f32;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 1;
    } else {
      acc.setTerm();
    }
    break;
  case 0x100: {
    u8 idea = getIdeaParam(event.unknown08);
    if (idea < SDataIdea::IDEA_UNKNOWN_4) {
      int value = event.unknown0c;
      u32 delta = unknown48.unknown00[idea].unknown00 - unknown28.unknown00[idea].unknown00;
      u32 point = mm::min<u32>(20000, mm::max<int>(value, 0));
      unknown28.setPoint(idea, point);
      unknown48.setPoint(idea, delta + point);
      for (u32 i = 0; i < SDataIdea::IDEA_UNKNOWN_4; i++) {
        unknown006(acc.unknown10, i, unknown28.unknown00[i].unknown04, false);
      }
    }
    break;
  }
  case 0x101: {
    u32 param = event.unknown08;
    if (param > 0xffff) {
      unknown48 = unknown28;
    }
    u32 idea = param & 0xff;
    if (idea < SDataIdea::IDEA_UNKNOWN_4) {
      u32 point = mm::min<u32>(20000, mm::max<int>(unknown48.unknown00[idea].unknown00 + event.unknown0c, 0));
      unknown48.setPoint(idea, point);
      for (u32 i = 0; i < SDataIdea::IDEA_UNKNOWN_4; i++) {
        if (unknown48.unknown00[i].unknown04 < unknown28.unknown00[i].unknown04) {
          unknown006(acc.unknown10, i, unknown48.unknown00[i].unknown04, false);
          unknown006(acc.unknown10, i, unknown28.unknown00[i].unknown04, true);
        } else {
          unknown006(acc.unknown10, i, unknown48.unknown00[i].unknown04, true);
        }
      }
    }
    break;
  }
  case 0x102: {
    u32 param = event.unknown08;
    if (param > 0xffff) {
      unknown48 = unknown28;
    }
    u32 idea = param & 0xff;
    if (idea < SDataIdea::IDEA_UNKNOWN_4) {
      u32 level = mm::max<int>(unknown48.unknown00[idea].unknown04 + event.unknown0c, 0);
      if (level > 5) {
        level = 20000;
      }
      unknown48.setLevel(idea, level);
      for (int i = 0; i != SDataIdea::IDEA_UNKNOWN_4; i++) {
        if (unknown48.unknown00[i].unknown04 < unknown28.unknown00[i].unknown04) {
          unknown006(acc.unknown10, i, unknown28.unknown00[i].unknown04, true);
          unknown006(acc.unknown10, i, unknown48.unknown00[i].unknown04, false);
          ui::UIObjectAcc(unknown003(acc.unknown10, i, true)).setAddColor("gray");
        } else {
          unknown006(acc.unknown10, i, unknown28.unknown00[i].unknown04, false);
          unknown006(acc.unknown10, i, unknown48.unknown00[i].unknown04, true);
          ui::UIObjectAcc(unknown003(acc.unknown10, i, true)).setAddColor("cyan");
        }
      }
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
