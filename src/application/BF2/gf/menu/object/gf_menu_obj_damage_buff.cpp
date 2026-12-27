#include "gf/menu/object/gf_menu_obj_damage_buff.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_field_pos_adapter.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/queue.h"
#include "ui/event/ui_event_data.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: call id passed to getAttachedObject in close(); taken from the game disassembly, original name unknown.
constexpr u32 unknown001 = 0x2d;

// Inferred role: message ids of the resistance names, indexed by the resistance type minus one; original name unknown.
static const u32 unknown002[] = {1, 2};

// Inferred role: add color names of the screen, indexed by the buff kind; original name unknown.
static const char *const unknown003[] = {"dmg_buff", "dmg_debuff", "dmg_combo"};

GfMenuObjDamageBuff::GfMenuObjDamageBuff(u32 handle) : GfMenuObject(handle) {}

GfMenuObjDamageBuff::~GfMenuObjDamageBuff() { GfMenuManyObjects::destroy<DamageInfo>(GfMenuManyObjects::unknown001_1); }

void GfMenuObjDamageBuff::finalize() { GfMenuObject::finalize(); }

void GfMenuObjDamageBuff::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
  if (ui::UIObjectAcc(main).isValid()) {
    attachExternalCall(unknown001, main);
// __LINE__ must be 99 as in the original file: it is the line argument of operator new.
#line 99
    ListListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ListListener(this);
    unknown173(main, listener);
  }
  ui::UIObjectAcc(unknown18).setTerm();
  GfMenuObject::initialize();
  GfMenuManyObjects::unknown002<DamageInfo>(GfMenuManyObjects::unknown001_1, 32);
}

u32 GfMenuObjDamageBuff::open(const OpenParam &param) {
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
  u32 handle = ui::UIObjectAcc(object).duplicateChild("LAY_buff_root");
  if (!ui::UIObjectAcc(handle).isValid()) {
    return 0;
  }
  setupPlugin(handle);
  GfMenuFieldPosAdapter::create(ui::UIObjectAcc(handle).searchChild("LAY_buff"), param.unknown20);
  u16 text;
  if (param.unknown10 != nullptr && param.unknown18 != 0) {
    text = registString(ui::UIStr(param.unknown10, param.unknown18));
  } else {
    if (param.unknown08 == nullptr) {
      return 0;
    }
    text = registString(ui::UIStr(param.unknown08, true));
  }
  ui::EventData event;
  event.unknown00 = GfMenuTypes::unknown003_33;
  event.unknown08 = param.unknown00;
  event.unknown0c_u16 = param.unknown04;
  if (param.unknown05 != 0) {
    event.unknown0c_u16 = 2;
  }
  event.unknown0e = ui::UIObjectAcc(handle).getDuplicateIndex();
  event.unknown10 = text;
  event.unknown14 = param.unknown1c;
  sendEvent(object, event, 0.0f);
  DamageInfo info(handle);
  mm::mtl::Queue<DamageInfo> *queue = static_cast<mm::mtl::Queue<DamageInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_1]);
  if (queue != nullptr) {
    if (queue->full()) {
      DamageInfo oldest;
      queue->unknown002(oldest);
      close(oldest.unknown08);
    }
    queue->push_back(info);
  }
  return handle;
}

u32 GfMenuObjDamageBuff::openUniteCombo(const OpenUniteParam &param) {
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
  u32 handle = ui::UIObjectAcc(object).duplicateChild("LAY_unite_root");
  ui::UIObjectAcc root(handle);
  if (!root.isValid()) {
    return 0;
  }
  GfMenuObjUtil::createFitPlugin(root.searchChild("IMG_dr_combo_bg"), root.searchChild("TXT_dr_combo_name"), 0x18, 8, GfMenuObjUtil::FitOption());
  GfMenuObjUtil::createFitPlugin(root.searchChild("IMG_bl_combo_bg"), root.searchChild("TXT_bl_combo_name"), 0x18, 8, GfMenuObjUtil::FitOption());
  GfMenuFieldPosAdapter::create(root.searchChild("LAY_unite_combo"), param.unknown10);
  ui::EventData event;
  event.unknown00 = GfMenuTypes::unknown003_256;
  event.unknown0e = ui::UIObjectAcc(handle).getDuplicateIndex();
  event.unknown10 = param.unknown00;
  event.unknown14 = param.unknown04;
  sendEvent(object, event, 0.0f);
  DamageInfo info(handle);
  mm::mtl::Queue<DamageInfo> *queue = static_cast<mm::mtl::Queue<DamageInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_1]);
  if (queue != nullptr) {
    if (queue->full()) {
      DamageInfo oldest;
      queue->unknown002(oldest);
      closeUniteCombo(oldest.unknown08);
    }
    queue->push_back(info);
  }
  return handle;
}

void GfMenuObjDamageBuff::close(u32 handle) {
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
  // The game builds a third temporary here and destroys it before sendEvent; using acc moves the destructor after the call.
  ui::EventData event;
  event.unknown00 = GfMenuTypes::unknown003_34;
  event.unknown08_u16 = ui::UIObjectAcc(handle).getDuplicateIndex();
  sendEvent(root.unknown10, event, 0.0f);
}

void GfMenuObjDamageBuff::closeUniteCombo(u32 handle) {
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
  event.unknown00 = GfMenuTypes::unknown003_257;
  event.unknown08_u16 = ui::UIObjectAcc(handle).getDuplicateIndex();
  sendEvent(root.unknown10, event, 0.0f);
}

void GfMenuObjDamageBuff::removeObject(ui::UIObjectAcc acc) {
  GfMenuManyObjects::remove<DamageInfo>(GfMenuManyObjects::unknown001_1, acc.unknown10);
  acc.setDisp(false);
  acc.setTerm();
}

void GfMenuObjDamageBuff::closeAll() {
  u32 handle = getAttachedObject(unknown001);
  if (ui::UIObjectAcc(handle).isValid()) {
    if (!ui::UIObjectAcc(handle).isTerm()) {
      GfMenuManyObjects::closeAll<DamageInfo>(GfMenuManyObjects::unknown001_1, &GfMenuObjDamageBuff::close);
    }
  }
}

void GfMenuObjDamageBuff::setupPlugin(u32 handle) {
  u32 item = ui::UIUtil::searchChild(handle, "LAY_buff_item");
  if (ui::UIUtil::isValid(item)) {
    u32 background = ui::UIUtil::searchChild(handle, "IMG_bg");
    if (ui::UIUtil::isValid(background)) {
      GfMenuObjUtil::FitOption option;
      GfMenuObjUtil::createFitPlugin(background, item, 0x18, 8, option);
    }
  }
}

void GfMenuObjDamageBuff::setupScreen(u32 handle, int color, int resist, int name, int) {
  GfMenuObjUtil::setChildText(handle, "TXT_name", name);
  if (resist != 0) {
    u8 *damageBuff = GfDataBdat::getFP(BDAT_MNU_MSG_DAMAGE_BUFF);
    int index = unknown002[resist - 1];
    u8 *menuMs = GfDataBdat::getFP(BDAT_MENU_MS);
    u32 id = Bdat::getVal(damageBuff, "name", index).valueU16;
    ui::UIObjectAcc acc(handle, "TXT_resist");
    acc.setText(ui::UIStr(menuMs, id));
  }
  GfMenuObjUtil::setChildDisp(handle, "TXT_resist", resist != 0);
  const char *addColor;
  if (static_cast<u32>(color) < 3) {
    addColor = unknown003[color];
  } else {
    addColor = "white";
  }
  GfMenuObjUtil::setChildAddColor(handle, "IMG_bg", addColor);
}

void GfMenuObjDamageBuff::ListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    break;
  case 0x21: {
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_buff_root", event.unknown0e));
    if (item.isValid()) {
      acc.setDisp(true);
      item.setDisp(true);
      setupScreen(item.unknown10, event.unknown08, event.unknown0c_u16, event.unknown10, event.unknown14);
      bool isDebuff = event.unknown08 != 0;
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 1.0f;
      param.unknown08 = isDebuff ? 0x40 : 0x20;
      param.unknown20 = 0x3c;
      param.unknown04 = isDebuff | (event.unknown0e << 16) | 0x100;
      int ctrl = GfMenuObjUtil::startCtrl(item.unknown10, param, nullptr);
      if (ctrl != -1) {
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      } else {
        removeObject(item);
      }
    }
    break;
  }
  case 0x22: {
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_buff_root", event.unknown08_u16));
    if (item.isValid()) {
      removeObject(item);
    }
    break;
  }
  case 0x100: {
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_unite_root", event.unknown0e));
    if (item.isValid()) {
      acc.setDisp(true);
      item.setDisp(true);
      {
        u16 msg = event.unknown10;
        ui::UIObjectAcc name(item.unknown10, "TXT_dr_combo_name");
        u32 id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_MSG_REACTION, msg);
        name.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_ENEMY_REACTION), id));
      }
      {
        u32 combo = event.unknown14;
        ui::UIObjectAcc name(item.unknown10, "TXT_bl_combo_name");
        name.setText(GfMenuObjUtil::getElementComboName(combo));
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 1.0f;
      param.unknown08 = 0x20;
      param.unknown20 = 0x3c;
      param.unknown04 = (event.unknown0e << 16) | 0x1100;
      int ctrl = GfMenuObjUtil::startCtrl(item.unknown10, param, nullptr);
      if (ctrl != -1) {
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      } else {
        removeObject(item);
      }
    }
    break;
  }
  case 0x101: {
    ui::UIObjectAcc item(acc.searchDuplicatedChild("LAY_unite_root", event.unknown08_u16));
    if (item.isValid()) {
      removeObject(item);
    }
    break;
  }
  case 3: {
    u32 value = event.unknown08;
    u16 index = value >> 16;
    u32 kind = (value >> 12) & 0xf;
    if (value != 0) {
      ui::UIObjectAcc item(kind == 0 ? acc.searchDuplicatedChild("LAY_buff_root", index) : acc.searchDuplicatedChild("LAY_unite_root", index));
      if (item.isValid()) {
        switch ((value >> 8) & 0xf) {
        case 1: {
          GfMenuObjUtil::CtrlParam param;
          param.unknown00 = 0.25f;
          param.unknown3c = 0.0f;
          param.unknown20 = 0xf;
          param.unknown08 = (value & 0xff) == 0 ? 0x22 : 0x42;
          param.unknown04 = (value & 0xff) | (index << 16) | (kind << 12) | 0x200;
          int ctrl = GfMenuObjUtil::startCtrl(item.unknown10, param, nullptr);
          if (ctrl != -1) {
            GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
          } else {
            removeObject(item);
          }
          break;
        }
        case 2:
          removeObject(item);
          break;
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

void GfMenuObjDamageBuff::update() { GfMenuObject::update(); }

} // namespace gf

template void gf::GfMenuManyObjects::remove<gf::GfMenuObjDamageBuff::DamageInfo>(u32, u32);
template void mm::mtl::Queue<gf::GfMenuObjDamageBuff::DamageInfo>::push_back(const gf::GfMenuObjDamageBuff::DamageInfo &);
template void mm::mtl::Queue<gf::GfMenuObjDamageBuff::DamageInfo>::expand(size_t, size_t);
