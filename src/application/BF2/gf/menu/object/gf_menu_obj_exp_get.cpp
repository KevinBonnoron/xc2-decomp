#include "gf/menu/object/gf_menu_obj_exp_get.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_object_type.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_pos_adapter.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_party_status2.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/object/gf_obj_acc.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/queue.h"
#include "ui/event/ui_event_data.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x2e;

// Inferred role: names and fit margin of the objects the move text of each gain type is fitted to; original type name unknown.
struct unknown002 {
  const char *unknown00; // Inferred role: move layout; original member name unknown.
  const char *unknown08; // Inferred role: background; original member name unknown.
  int unknown10;         // Inferred role: horizontal margin of the fit; original member name unknown.
};

// Inferred role: fit parameters of each gain type (exp, sp, wp); original name unknown.
static const unknown002 unknown003[3] = {
    {"LAY_exp_move", "IMG_exp_bg", 0x1e},
    {"LAY_sp_move", "IMG_sp_bg", 0x1e},
    {"LAY_wp_move", "IMG_wp_bg", 0x1e},
};

GfMenuObjExpGet::GfMenuObjExpGet(u32 handle) : GfMenuObject(handle) {}

GfMenuObjExpGet::~GfMenuObjExpGet() {
  GfMenuManyObjects::destroy<ExpGetInfo>(GfMenuManyObjects::unknown001_4);
  GfMenuManyObjects::destroy<ExpGetInfo>(GfMenuManyObjects::unknown001_5);
}

// The head (accessor, searchChild of LAY_main, attachExternalCall, listener) is written out as in the other pooled objects' initialize (ruling 8, genuine duplication: DropItem, DamageBuff,
// DamageValue, ChainIcon). Measured here (0x7100463f60, 149 instructions): a file-local template helper holding all of it, taking the listener type, has 149 instructions and 16 differing
// lines from 0x7100464070 on (it destroys the accessor before the setTerm, the game keeps it to the end of initialize). The registration of the listener is the shared unknown173.
void GfMenuObjExpGet::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
  if (ui::UIObjectAcc(main).isValid()) {
    attachExternalCall(unknown001, main);
// __LINE__ must be 98 as in the original file: it is the line argument of operator new.
#line 98
    ListListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ListListener(this);
    unknown173(main, listener);
  }
  ui::UIObjectAcc(unknown18).setTerm();
  GfMenuObject::initialize();
  GfMenuManyObjects::unknown002<ExpGetInfo>(GfMenuManyObjects::unknown001_4, 64);
  GfMenuManyObjects::unknown002<ExpGetInfo>(GfMenuManyObjects::unknown001_5, 64);
}

static void unknown004(u32 queueType, u32 handle) {
  if (!GfMenuManyObjects::get()->unknown50[queueType]) {
    mm::mtl::Queue<GfMenuObjExpGet::ExpGetInfo> *queue = static_cast<mm::mtl::Queue<GfMenuObjExpGet::ExpGetInfo> *>(GfMenuManyObjects::get()->unknown10[queueType]);
    if (queue != nullptr && queue->size() != 0) {
      GfMenuObjExpGet::ExpGetInfo info = queue->front();
      GfMenuObjExpGet::sendOpen(handle, info);
    }
  }
}

void GfMenuObjExpGet::ListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    break;
  case 0x21: {
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_main_root", event.unknown10_u16));
    if (!item.isValid()) {
      break;
    }
    int type = event.unknown08;
    ui::UIObjectAcc target(item.unknown10);
    GfMenuObjUtil::CtrlParam ctrl;
    switch (type) {
    case 0:
      ctrl.unknown08 = 1;
      ctrl.unknown00 = 1.0f;
      break;
    case 1:
    case 2:
      ctrl.unknown008("cmn_fade_btresult", "fadein");
      break;
    case 3:
      ctrl.unknown008("cmn_zoomin_a", "fadein");
      break;
    }
    ctrl.unknown04 = (event.unknown10_u16 << 8) | (type << 24) | 1;
    int id = GfMenuObjUtil::startCtrl(target.unknown10, ctrl, nullptr);
    if (id == -1) {
      if (type == 1) {
        removeObject2(item);
      } else {
        removeObject(item);
      }
    } else {
      hookCtrlEvent(acc.unknown10, id);
    }
    break;
  }
  case 0x22: {
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_main_root", event.unknown08_u16));
    if (!item.isValid()) {
      break;
    }
    if (event.unknown0a == 0) {
      removeObject(item);
      unknown004(GfMenuManyObjects::unknown001_4, handle);
    } else {
      removeObject2(item);
      unknown004(GfMenuManyObjects::unknown001_5, handle);
    }
    break;
  }
  case 3: {
    u32 param = event.unknown08;
    if (param == 0) {
      break;
    }
    u16 index = param >> 8;
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_main_root", index));
    if (!item.isValid()) {
      break;
    }
    u32 type = param >> 24;
    u32 kind = param & 0xff;
    if (kind == 1) {
      GfMenuObjUtil::CtrlParam ctrl;
      if (type == 3) {
        ui::UIObjectAcc anim(item.searchChild("IMG_lvup_anim"));
        anim.startAnimation("start", false);
        ctrl.unknown00 = 2.0f;
      } else if (type == 0) {
        ctrl.unknown00 = 2.0f;
      } else {
        ctrl.unknown00 = 0.01f;
      }
      ctrl.unknown04 = (type << 24) | (index << 8) | 2;
      ctrl.unknown08 = 0;
      int id = GfMenuObjUtil::startCtrl(item.unknown10, ctrl, nullptr);
      if (id == -1) {
        removeExpGet(acc, item, type);
      } else {
        hookCtrlEvent(acc.unknown10, id);
      }
    } else if (kind == 2) {
      GfMenuObjUtil::CtrlParam ctrl;
      switch (type) {
      case 3:
        ctrl.unknown008("cmn_zoomin_a", "fadeout");
        break;
      case 0:
        ctrl.unknown08 = 2;
        ctrl.unknown00 = 1.0f;
        break;
      default:
        ctrl.unknown08 = 0;
        ctrl.unknown00 = 0.01f;
        break;
      }
      ctrl.unknown04 = (type << 24) | (index << 8) | 3;
      int id = GfMenuObjUtil::startCtrl(item.unknown10, ctrl, nullptr);
      if (id == -1) {
        removeExpGet(acc, item, type);
      } else {
        hookCtrlEvent(acc.unknown10, id);
      }
    } else if (kind == 3) {
      removeExpGet(acc, item, type);
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjExpGet::finalize() { GfMenuObject::finalize(); }

void GfMenuObjExpGet::close(u32 handle) {
  ui::UIObjectAcc root(getAttachedObject(unknown001));
  if (!root.isValid()) {
    return;
  }
  if (root.isTerm()) {
    return;
  }
  ui::UIObjectAcc acc(handle);
  if (!acc.isValid()) {
    return;
  }
  if (!acc.isDuplicate()) {
    return;
  }
  ui::EventData event;
  event.unknown0c = 0;
  event.unknown00 = GfMenuTypes::unknown003_34;
  event.unknown08_u16 = ui::UIObjectAcc(handle).getDuplicateIndex();
  event.unknown0a = 0;
  sendEvent(root.unknown10, event, 0.0f);
}

void GfMenuObjExpGet::close2(u32 handle) {
  ui::UIObjectAcc root(getAttachedObject(unknown001));
  if (!root.isValid()) {
    return;
  }
  if (root.isTerm()) {
    return;
  }
  ui::UIObjectAcc acc(handle);
  if (!acc.isValid()) {
    return;
  }
  if (!acc.isDuplicate()) {
    return;
  }
  ui::EventData event;
  event.unknown0c = 0;
  event.unknown00 = GfMenuTypes::unknown003_34;
  event.unknown08_u16 = ui::UIObjectAcc(handle).getDuplicateIndex();
  event.unknown0a = 1;
  sendEvent(root.unknown10, event, 0.0f);
}

void GfMenuObjExpGet::closeAll() {
  GfMenuManyObjects::closeAll<ExpGetInfo>(GfMenuManyObjects::unknown001_4, &GfMenuObjExpGet::close);
  GfMenuManyObjects::closeAll<ExpGetInfo>(GfMenuManyObjects::unknown001_5, &GfMenuObjExpGet::close2);
}

void GfMenuObjExpGet::removeObject2(ui::UIObjectAcc acc) {
  GfMenuManyObjects::remove<ExpGetInfo>(GfMenuManyObjects::unknown001_5, acc.unknown10);
  acc.setDisp(false);
  acc.setTerm();
}

void GfMenuObjExpGet::removeObject(ui::UIObjectAcc acc) {
  GfMenuManyObjects::remove<ExpGetInfo>(GfMenuManyObjects::unknown001_4, acc.unknown10);
  acc.setDisp(false);
  acc.setTerm();
}

void GfMenuObjExpGet::removeExpGet(ui::UIObjectAcc acc, ui::UIObjectAcc item, u32 type) {
  using ExpGetQueue = mm::mtl::Queue<ExpGetInfo>;
  if (type == 1) {
    removeObject2(item);
  } else {
    removeObject(item);
    if (type == 2 && !GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_5]) {
      ExpGetQueue *queue = static_cast<ExpGetQueue *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_5]);
      if (queue != nullptr && !queue->empty()) {
        ExpGetInfo info = queue->front();
        sendOpen(acc.unknown10, info);
        GfMenuManyObjects::remove<ExpGetInfo>(GfMenuManyObjects::unknown001_5, info.unknown08);
      }
    }
  }
  const auto queueType = GfMenuManyObjects::unknown001_4;
  size_t i = 0;
  size_t count = 0;
  size_t size = static_cast<ExpGetQueue *>(GfMenuManyObjects::get()->unknown10[queueType])->size();
  for (; i < size; i++) {
    GfMenuManyObjects *pooled = GfMenuManyObjects::get();
    if (!pooled->unknown50[queueType]) {
      ExpGetQueue *queue = static_cast<ExpGetQueue *>(pooled->unknown10[queueType]);
      if (queue != nullptr && !queue->empty()) {
        count += (*queue)[static_cast<u32>(i)].m_openParam.unknown00.unknown00 == 2;
      }
    }
    size = static_cast<ExpGetQueue *>(GfMenuManyObjects::get()->unknown10[queueType])->size();
  }
  if (count == 0 && !static_cast<ExpGetQueue *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_5])->empty()) {
    GfMenuManyObjects::closeAll<ExpGetInfo>(GfMenuManyObjects::unknown001_5, &GfMenuObjExpGet::close2);
  }
}

void GfMenuObjExpGet::sendOpen(u32 handle, const ExpGetInfo &info) {
  ui::EventData event;
  event.unknown00 = GfMenuTypes::unknown003_33;
  event.unknown08 = info.m_openParam.unknown00.unknown00;
  event.unknown0c = info.m_openParam.unknown00.unknown04;
  event.unknown10_u16 = ui::UIObjectAcc(info.unknown08).getDuplicateIndex();
  event.unknown12 = info.m_openParam.unknown18;
  event.unknown14 = info.m_openParam.unknown00.unknown08;
  sendEvent(handle, event, 0.0f);
}

const char *GfMenuObjExpGet::setupScreen(u32 handle, int type, int amount, int, int bonus) {
  ui::UIObjectAcc acc(handle);
  const char *name = nullptr;
  switch (type) {
  case 0:
    GfMenuObjUtil::createNumberPlugin(ui::UIObjectAcc(handle, "TXT_exp_num").unknown10, amount);
    GfMenuObjUtil::setChildDisp(handle, "IMG_exp_bonus", bonus != 0);
    name = "LAY_exp";
    GfMenuObjUtil::setChildDisp(handle, "LAY_exp", true);
    GfMenuObjUtil::setChildDisp(handle, "LAY_sp", false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_wp", false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", false);
    break;
  case 1:
    GfMenuObjUtil::createNumberPlugin(ui::UIObjectAcc(handle, "TXT_sp_num").unknown10, amount);
    GfMenuObjUtil::setChildDisp(handle, "IMG_sp_bonus", bonus != 0);
    GfMenuObjUtil::setChildDisp(handle, "LAY_exp", false);
    name = "LAY_sp";
    GfMenuObjUtil::setChildDisp(handle, "LAY_sp", true);
    GfMenuObjUtil::setChildDisp(handle, "LAY_wp", false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", false);
    break;
  case 2:
    GfMenuObjUtil::createNumberPlugin(ui::UIObjectAcc(handle, "TXT_wp_num").unknown10, amount);
    GfMenuObjUtil::setChildDisp(handle, "IMG_wp_bonus", bonus != 0);
    GfMenuObjUtil::setChildDisp(handle, "LAY_exp", false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_sp", false);
    name = "LAY_wp";
    GfMenuObjUtil::setChildDisp(handle, "LAY_wp", true);
    GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", false);
    break;
  case 3: {
    ui::UIObjectAcc number(handle, "TXT_lvup_num");
    number.setDisp(false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_exp", false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_sp", false);
    GfMenuObjUtil::setChildDisp(handle, "LAY_wp", false);
    name = "LAY_lvup";
    GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", true);
    break;
  }
  }
  return name;
}

void GfMenuObjExpGet::setupPlugin(u32 handle, u32 type) {
  if (type < 3) {
    u32 text = ui::UIUtil::searchChild(handle, unknown003[type].unknown00);
    if (ui::UIUtil::isValid(text)) {
      u32 background = ui::UIUtil::searchChild(handle, unknown003[type].unknown08);
      if (ui::UIUtil::isValid(background)) {
        GfMenuObjUtil::FitOption option;
        // The game clears this offset twice: stur xzr, [sp, #4] at 0x71004651bc, then strh wzr, [sp, #4] at 0x71004651c0.
        option.unknown04.x = 0;
        GfMenuObjUtil::createFitPlugin(background, text, unknown003[type].unknown10, 0, option);
      }
    }
  }
}

void GfMenuObjExpGet::update() { GfMenuObject::update(); }

// Inferred role: queues the gain, closing the oldest one when the queue is full; original name unknown.
static inline void unknown005(u32 type, GfMenuObjExpGet::ExpGetInfo info, void (*callback)(u32)) {
  mm::mtl::Queue<GfMenuObjExpGet::ExpGetInfo> *queue = static_cast<mm::mtl::Queue<GfMenuObjExpGet::ExpGetInfo> *>(GfMenuManyObjects::get()->unknown10[type]);
  if (queue != nullptr) {
    if (queue->full()) {
      GfMenuObjExpGet::ExpGetInfo oldest;
      queue->unknown002(oldest);
      callback(oldest.unknown08);
    }
    queue->push_back(info);
  }
}

u32 GfMenuObjExpGet::open(const OpenParam &param) {
  if (GfMenuObjUtil::isMenuObjectFull()) {
    return 0;
  }
  u32 object = getAttachedObject(unknown001);
  if (!ui::UIObjectAcc(object).isValid()) {
    return 0;
  }
  if (ui::UIObjectAcc(object).isTerm()) {
    return 0;
  }
  if (param.unknown00.unknown04 == 0) {
    return 0;
  }
  GfObjAcc objAcc(param.m_GF_OBJ_HANDLE);
  if (!objAcc.isValid()) {
    return 0;
  }
  if (objAcc.getType() != OBJECT_TYPE_PC) {
    return 0;
  }
  if (param.unknown00.unknown00 == 3) {
    int member = GfDataParty::getDriverPartyID(objAcc.getBdatId());
    if (member == -1) {
      return 0;
    }
    GfMenuObjPartyStatus2::levelup(member);
    return 0;
  }
  u32 handle = ui::UIObjectAcc(object).duplicateChild("LAY_main_root");
  if (!ui::UIObjectAcc(handle).isValid()) {
    return 0;
  }
  int offsetId = Bdat::getVal(GfDataBdat::getFP(BDAT_CHR_DR), "OffsetID", objAcc.getBdatId()).valueU16;
  if (offsetId == 0) {
    offsetId = 1;
  }
  MenuOffset offset;
  GfMenuBdat::getMenuOffset(offsetId, offset);
  switch (param.unknown00.unknown00) {
  case 1:
  case 2:
    offset.unknown00.y += 0.25f;
    break;
  case 3:
    offset.unknown00.y += -0.5f;
    break;
  }
  GfMenuPosAdapter::create(ui::UIObjectAcc(handle).searchChild("LAY_group_root"), param.m_GF_OBJ_HANDLE, &offset);
  setupPlugin(handle, param.unknown00.unknown00);
  setupScreen(handle, param.unknown00.unknown00, param.unknown00.unknown04, 0, param.unknown00.unknown08);
  ui::UIObjectAcc(handle).setDisp(false);
  ExpGetInfo info(handle, param);
  if (info.m_openParam.unknown00.unknown00 == 1) {
    unknown005(GfMenuManyObjects::unknown001_5, info, close2);
    return handle;
  }
  unknown005(GfMenuManyObjects::unknown001_4, info, close);
  sendOpen(object, info);
  return handle;
}

} // namespace gf

template void gf::GfMenuManyObjects::remove<gf::GfMenuObjExpGet::ExpGetInfo>(u32, u32);
template void mm::mtl::Queue<gf::GfMenuObjExpGet::ExpGetInfo>::push_back(const gf::GfMenuObjExpGet::ExpGetInfo &);
template void mm::mtl::Queue<gf::GfMenuObjExpGet::ExpGetInfo>::expand(size_t, size_t);
