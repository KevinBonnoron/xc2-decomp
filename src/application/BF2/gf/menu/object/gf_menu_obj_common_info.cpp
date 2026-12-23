#include "gf/menu/object/gf_menu_obj_common_info.h"

#include "gf/gf_allocator.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/queue.h"
#include "ui/event/ui_event_data.h"

namespace gf {

GfMenuObjCommonInfo::ParamBase *GfMenuObjCommonInfo::createParamAchivement(u32 param0, u32 param1, u32 param2) {
#line 53
  ParamAchivement *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ParamAchivement();
  if (param != nullptr) {
    param->addRef();
    param->unknown0c = param0;
    param->unknown10 = param1;
    param->unknown14 = param2;
  }
  return param;
}

ui::UIStr GfMenuObjCommonInfo::ParamAchivement::getTitleString() const { return ui::UIStr("Title", false); }

ui::UIStr GfMenuObjCommonInfo::ParamAchivement::getContentsString() const { return ui::UIStr("Contents", false); }

GfMenuObjCommonInfo::GfMenuObjCommonInfo(u32 handle) : GfMenuObject(handle) {}

GfMenuObjCommonInfo::~GfMenuObjCommonInfo() { GfMenuManyObjects::destroy<CommonInfo>(GfMenuManyObjects::unknown001_6); }

void GfMenuObjCommonInfo::initialize() {}

void GfMenuObjCommonInfo::finalize() {}

void GfMenuObjCommonInfo::update() {}

void GfMenuObjCommonInfo::removeObject(ui::UIObjectAcc acc) {
  GfMenuManyObjects::remove<CommonInfo>(GfMenuManyObjects::unknown001_6, acc.unknown10);
  acc.setDisp(false);
}

void GfMenuObjCommonInfo::sendOpen(u32 handle, const CommonInfo &info) {
  ui::EventData event;
  event.unknown00 = 0x21;
  event.unknown08 = registString(info.m_paramBase->getTitleString());
  event.unknown0c = registString(info.m_paramBase->getContentsString());
  sendEvent(handle, event, 0.0f);
}

u32 GfMenuObjCommonInfo::open(GfMenuCallContext *context, ParamBase *param) {
  delete param;
  return 0;
}

void GfMenuObjCommonInfo::close(u32) {}

void GfMenuObjCommonInfo::closeAll() {}

void GfMenuObjCommonInfo::pausePickup() {}

void GfMenuObjCommonInfo::continuePickup() {}

// Inferred role: sends the first queued popup unless one is being opened; original name unknown.
static void unknown001(u32 handle) {
  mm::mtl::Queue<GfMenuObjCommonInfo::CommonInfo> *queue = static_cast<mm::mtl::Queue<GfMenuObjCommonInfo::CommonInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_6]);
  if (queue != nullptr && !GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_6] && !queue->empty()) {
    // The game keeps the parameter of the popup in a register over both text calls: the entry is copied.
    GfMenuObjCommonInfo::sendOpen(handle, GfMenuObjCommonInfo::CommonInfo(queue->front()));
  }
}

void GfMenuObjCommonInfo::ListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    ui::UIObjectAcc(acc.searchChild("LAY_info_main")).setDisp(true);
    return;
  case 0x102:
    if (GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_6]) {
      GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_6] = false;
      unknown001(handle);
    }
    break;
  case 2:
    GfMenuObject::termCallContext(handle);
    acc.setDisp(false);
    acc.setTerm();
    return;
  case 0x21: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown00 = 0.5f;
    param.unknown04 = 1;
    param.unknown08 = 0x101;
    int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    GfMenuObjUtil::setChildText(acc.unknown10, "TXT_title", event.unknown08);
    GfMenuObjUtil::setChildText(acc.unknown10, "TXT_contents01", event.unknown0c);
    acc.setDisp(true);
    return;
  }
  case 0x22:
    removeObject(acc);
    break;
  case 0x101:
    GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_6] = true;
    break;
  case 3: {
    u32 kind = event.unknown08;
    if (kind == 0 || !acc.isDisp()) {
      return;
    }
    switch (kind) {
    case 1: {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 2.0f;
      param.unknown04 = 2;
      param.unknown08 = 0;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      break;
    }
    case 2: {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 0.5f;
      param.unknown04 = 3;
      param.unknown08 = 2;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      break;
    }
    case 3: {
      removeObject(acc);
      if (static_cast<mm::mtl::Queue<CommonInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_6])->empty()) {
        GfMenuObject::termCallContext(handle);
      } else {
        unknown001(handle);
      }
      break;
    }
    }
    break;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

} // namespace gf

template void gf::GfMenuManyObjects::remove<gf::GfMenuObjCommonInfo::CommonInfo>(u32, u32);
