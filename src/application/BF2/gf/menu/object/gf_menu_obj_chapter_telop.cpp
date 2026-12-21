#include "gf/menu/object/gf_menu_obj_chapter_telop.h"

#include "bdat.h"
#include "framework/lang_util.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "layer/layer_acc_font_obj.h"
#include "mm_math/mm_rect.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/text/ui_tag_parser.h"
#include "ui/ui_object.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: call id passed to attachExternalCall in initialize(); taken from the game disassembly, original name unknown.
constexpr u32 unknown001 = 0x44;

GfMenuObjChapterTelop::GfMenuObjChapterTelop(u32 handle) : GfMenuObject(handle), unknown28(this) {}

GfMenuObjChapterTelop::~GfMenuObjChapterTelop() {}

void GfMenuObjChapterTelop::initialize() {
  ui::UIObjectAcc root(unknown18);
  ui::UIObjectAcc main(root.unknown10, "LAY_main");
  if (main.isValid()) {
// __LINE__ must be 92 as in the original file: it is the line argument of operator new.
#line 92
    ListListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ListListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.unknown10, listener);
    if (listener != nullptr) {
      listener->release();
    }
    attachExternalCall(unknown001, main.unknown10);
    hookAnimationEvent(main.unknown10, main.searchChild("IMG_begin_track"));
    hookAnimationEvent(main.unknown10, main.searchChild("IMG_begin_title"));
    hookAnimationEvent(main.unknown10, main.searchChild("IMG_end_telop"));
  }
  GfMenuObject::initialize();
}

void GfMenuObjChapterTelop::finalize() { GfMenuObject::finalize(); }

void GfMenuObjChapterTelop::openBeginTelop(GfMenuCallContext *context, int chapter) {
  u32 handle = getAttachedObject(unknown001);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      startCallContext(context, unknown001, handle);
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_33;
      event.unknown08 = (chapter >= 1 && chapter <= 10) ? chapter : 1;
      event.unknown0c = 0;
      sendEvent(handle, event, 0.0f);
    }
  }
}

void GfMenuObjChapterTelop::openEndTelop(GfMenuCallContext *context, int chapter) {
  u32 handle = getAttachedObject(unknown001);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      startCallContext(context, unknown001, handle);
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_33;
      event.unknown08 = (chapter >= 1 && chapter <= 10) ? chapter : 1;
      event.unknown0c = 1;
      sendEvent(handle, event, 0.0f);
    }
  }
}

void GfMenuObjChapterTelop::openAvanTitle(GfMenuCallContext *context, int title) {
  u32 handle = getAttachedObject(unknown001);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      startCallContext(context, unknown001, handle);
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_33;
      event.unknown08 = (title >= 1 && title <= 10) ? title : 1;
      event.unknown0c = 2;
      sendEvent(handle, event, 0.0f);
    }
  }
}

void GfMenuObjChapterTelop::close(u16 unknown00) {
  u32 handle = getAttachedObject(unknown001);
  // The game destroys each temporary before the next check; a named local moves the destructor after sendEvent.
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_34;
      event.unknown08_u16 = unknown00;
      sendEvent(handle, event, 0.0f);
    }
  }
}

void GfMenuObjChapterTelop::update() {
  unknown28.unknown003();
  GfMenuObject::update();
}

bool GfMenuObjChapterTelop::seqWaitStreamBegin() {
  ui::UIObjectAcc track(unknown18, "IMG_begin_track");
  ui::UIObjectAcc title(unknown18, "IMG_begin_title");
  if (track.isStreamImage() && track.isStreaming()) {
    return false;
  }
  if (title.isStreamImage() && title.isStreaming()) {
    return false;
  }
  track.setDisp(true);
  track.startAnimation("start", false);
  title.setDisp(true);
  title.startAnimation("start", false);
  return true;
}

bool GfMenuObjChapterTelop::seqOutChapterEnd() {
  ui::UIObjectAcc acc(unknown18, "LAY_end_telop");
  GfMenuObjUtil::CtrlParam param;
  param.unknown08 = 2;
  param.unknown00 = 1.0f;
  param.unknown14 = 10;
  GfMenuObjUtil::startCtrl(unknown18, param, "LAY_end_telop");
  unknown28.unknown002(&GfMenuObjChapterTelop::seqWaitChapterEnd);
  return true;
}

bool GfMenuObjChapterTelop::seqWaitStreamEnd() {
  ui::UIObjectAcc acc(unknown18, "IMG_end_telop");
  if (acc.isStreamImage() && acc.isStreaming()) {
    return false;
  }
  acc.startAnimation("start", false);
  return true;
}

bool GfMenuObjChapterTelop::seqWaitChapterEnd() {
  ui::UIObjectAcc acc(unknown18, "LAY_end_telop");
  if (GfMenuObjUtil::isBusyCtrl(GfMenuObjUtil::getCtrlID(acc.unknown10))) {
    return false;
  }
  ui::UIObjectAcc main(unknown18, "LAY_main");
  termCallContext(main.unknown10);
  return true;
}

void GfMenuObjChapterTelop::ListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    unknown10 = 0;
    break;
  case 2:
    GfMenuObject::termCallContext(handle);
    acc.setTerm();
    break;
  case 3:
    if (unknown10 == 0) {
      acc.setDisp(false);
      GfMenuObject::termCallContext(handle);
    }
    break;
  case 0x21: {
    u32 number = event.unknown08;
    int type = event.unknown0c;
    acc.setDisp(true);
    unknown0c = number;
    ui::UIObjectAcc(acc.unknown10, "LAY_begin_telop").setDisp(type == 0);
    ui::UIObjectAcc(acc.unknown10, "LAY_end_telop").setDisp(type == 1);
    ui::UIObjectAcc(acc.unknown10, "LAY_avan_title").setDisp(type == 2);
    if (type == 0) {
      ui::UIObjectAcc(acc.unknown10, "IMG_begin_track").setImageIndex(event.unknown08);
      ui::UIObjectAcc(acc.unknown10, "IMG_begin_title").setImageIndex(event.unknown08);
      m_menuObjChapterTelop->unknown28.unknown002(&GfMenuObjChapterTelop::seqWaitStreamBegin);
      unknown10 = 0;
    } else if (type == 1) {
      u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MSG_CHAPTER_END);
      if (bdat == nullptr) {
        break;
      }
      bool isVertical;
      {
        ui::UIObjectAcc index(acc.unknown10, "TXT_end_index");
        if (!index.isValid()) {
          break;
        }
        u32 id = Bdat::getVal(bdat, "index", number).valueU16;
        if (id == 0) {
          break;
        }
        ui::UIStr text(GfDataBdat::getFP(BDAT_MENU_CHAPTER_END_MS), id);
        isVertical = ui::UITagParser::get()->parseTag(text.c_str(), "ML:Vertical");
        if (isVertical) {
          layer::LayerAccFontObj font(ui::UIUtil::getObject(index.unknown10)->unknownc8);
          font.setDispSetting(layer::LAYER_FONT_SETTING_VERTICAL);
        }
        if (fw::LangUtil::getLangType() != 0 && fw::LangUtil::getLangType() != 6 && fw::LangUtil::getLangType() != 11) {
          index.setTextAlignH(1);
        }
        index.setSlopeRot(-12.0f);
        index.setText(text);
      }
      {
        ui::UIObjectAcc title(acc.unknown10, "TXT_end_title");
        if (!title.isValid()) {
          break;
        }
        u32 id = Bdat::getVal(bdat, "title", number).valueU16;
        if (id == 0) {
          break;
        }
        if (isVertical) {
          layer::LayerAccFontObj font(ui::UIUtil::getObject(title.unknown10)->unknownc8);
          font.setDispSetting(layer::LAYER_FONT_SETTING_VERTICAL);
        }
        title.setSlopeRot(-12.0f);
        title.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_CHAPTER_END_MS), id));
      }
      if (fw::LangUtil::getLangType() == 0 || fw::LangUtil::getLangType() == 6 || fw::LangUtil::getLangType() == 11) {
        ui::UIObjectAcc index(acc.unknown10, "TXT_end_index");
        if (!index.isValid()) {
          return;
        }
        ui::UIObjectAcc title(acc.unknown10, "TXT_end_title");
        if (!title.isValid()) {
          return;
        }
        GfMenuObjUtil::setDockPos(title.unknown10, index.unknown10, 4, true);
        GfMenuObjUtil::addPos(title.unknown10, 0, 16);
        mm::Rect<s16> indexRect;
        index.getRect(indexRect, 2);
        mm::Rect<s16> titleRect;
        title.getRect(titleRect, 2);
        s16 offset = 360 - (indexRect.y + (indexRect.height + titleRect.height + 16) / 2);
        GfMenuObjUtil::addPos(index.unknown10, 0, offset);
        GfMenuObjUtil::addPos(title.unknown10, 0, offset);
      }
      m_menuObjChapterTelop->unknown28.unknown005();
      m_menuObjChapterTelop->unknown28.unknown004(225);
      m_menuObjChapterTelop->unknown28.unknown002(&GfMenuObjChapterTelop::seqOutChapterEnd);
    } else if (type == 2) {
      u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MSG_CHAPTER_END);
      if (bdat == nullptr) {
        break;
      }
      ui::UIObjectAcc index(acc.unknown10, "TXT_avan_title_index");
      if (!index.isValid()) {
        break;
      }
      ui::UIObjectAcc name(acc.unknown10, "TXT_avan_title_name");
      if (!name.isValid()) {
        break;
      }
      if (number == 10) {
        number = 11;
      }
      u32 id = Bdat::getVal(bdat, "index", number).valueU16;
      if (id == 0) {
        break;
      }
      {
        ui::UIStr text(GfDataBdat::getFP(BDAT_MENU_CHAPTER_END_MS), id);
        index.setSlopeRot(-12.0f);
        index.setText(text);
      }
      id = Bdat::getVal(bdat, "title", number).valueU16;
      if (id == 0) {
        break;
      }
      name.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_CHAPTER_END_MS), id));
      name.setSlopeRot(-12.0f);
      GfMenuObjUtil::setDockPos(name.unknown10, index.unknown10, 2, true);
      GfMenuObjUtil::addPos(name.unknown10, 32, 0);
    }
    break;
  }
  case 0xc:
    switch (unknown10) {
    case 0:
      acc.setDisp(false);
      GfMenuObject::termCallContext(handle);
      break;
    case 1: {
      ui::UIObjectAcc end(acc.unknown10, "IMG_end_telop");
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 2;
      param.unknown00 = 1.0f;
      param.unknown14 = 10;
      int ctrl = GfMenuObjUtil::startCtrl(end.unknown10, param, nullptr);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      unknown10 = 0;
    } break;
    }
    break;
  case 0x22: {
    u16 frames = event.unknown08_u16;
    if (frames != 0) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 2;
      param.unknown00 = frames * (1.0f / 30.0f);
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    } else {
      acc.setDisp(false);
    }
    GfMenuObject::termCallContext(handle);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf

template bool gf::GfMenuSequence<gf::GfMenuObjChapterTelop, 4>::wait();
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjChapterTelop, 4>>(const mm::mtl::Delegate<bool()> *);
