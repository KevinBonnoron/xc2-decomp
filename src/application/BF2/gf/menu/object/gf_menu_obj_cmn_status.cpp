#include "gf/menu/object/gf_menu_obj_cmn_status.h"

#include <string.h>

#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_diff_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/adapter/gf_menu_weapon_adapter.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_radar_graph.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x52;

bool GfMenuObjCmnStatus::s_DispFlag[2];

GfMenuObjCmnStatus::GfMenuObjCmnStatus(u32 handle) : GfMenuObject(handle), unknown28(), unknown38(nullptr) {
  ui::UISelectObjList::CreateParam param;
  param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown28[0] = ui::UISelectObjList::create(param);
  param = ui::UISelectObjList::CreateParam();
  param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown28[1] = ui::UISelectObjList::create(param);
}

GfMenuObjCmnStatus::~GfMenuObjCmnStatus() {
  mm::mtl::safeRelease(unknown28[0]);
  mm::mtl::safeRelease(unknown28[1]);
  mm::mtl::safeRelease(unknown38);
}

bool GfMenuObjCmnStatus::isOpenDrStatus() { return s_DispFlag[0]; }

bool GfMenuObjCmnStatus::isOpenBlStatus() { return s_DispFlag[1]; }

void GfMenuObjCmnStatus::finalize() {
  GfMenuReference::resetDriverVirtual();
  GfMenuReference::resetBladeVirtual();
  GfMenuObject::finalize();
}

void GfMenuObjCmnStatus::update() { GfMenuObject::update(); }

void GfMenuObjCmnStatus::setInputDisable() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    GfMenuObject::disableInput(acc.unknown10);
  }
}

void GfMenuObjCmnStatus::setInputEnable() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    GfMenuObject::enableInput(acc.unknown10);
  }
}

void GfMenuObjCmnStatus::openDrStatus(u32 driver, int page) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    event.unknown08 = driver;
    event.unknown0c = page;
    GfMenuObject::sendEvent(acc.searchChild("LAY_status_dr"), event, 0.0f);
    s_DispFlag[0] = true;
  }
}

void GfMenuObjCmnStatus::closeDrStatus() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_34;
    GfMenuObject::sendEvent(acc.searchChild("LAY_status_dr"), event, 0.0f);
    s_DispFlag[0] = false;
  }
}

bool GfMenuObjCmnStatus::swapDrStatus() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::UIObjectAcc status(acc.unknown10, "LAY_status_dr");
    ui::EventData event;
    event.unknown00 = 0x102;
    GfMenuObject::sendEvent(status.unknown10, event, 0.0f);
    s_DispFlag[0] = !s_DispFlag[0];
    return s_DispFlag[0];
  }
  return false;
}

void GfMenuObjCmnStatus::openBlStatus(u32 blade, int page) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    event.unknown08 = blade;
    event.unknown0c = page;
    GfMenuObject::sendEvent(acc.searchChild("LAY_status_bl"), event, 0.0f);
    s_DispFlag[1] = true;
  }
}

void GfMenuObjCmnStatus::closeBlStatus() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_34;
    GfMenuObject::sendEvent(acc.searchChild("LAY_status_bl"), event, 0.0f);
    s_DispFlag[1] = false;
  }
}

bool GfMenuObjCmnStatus::swapBlStatus() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::UIObjectAcc status(acc.unknown10, "LAY_status_bl");
    ui::EventData event;
    event.unknown00 = 0x102;
    GfMenuObject::sendEvent(status.unknown10, event, 0.0f);
    s_DispFlag[1] = !s_DispFlag[1];
    return s_DispFlag[1];
  }
  return false;
}

void GfMenuObjCmnStatus::updateBladeBase(u32 page) {
  u32 type = page - 2;
  bool isSkill = type < 5;
  ui::UIObjectAcc index(unknown18, "LAY_status_bl_index");
  ui::UIObjectAcc indexSkill(unknown18, "LAY_status_bl_index_sk");
  ui::UIObjectAcc base(unknown18, "IMG_status_bl_base");
  ui::UIObjectAcc baseSkill(unknown18, "IMG_status_bl_base_sk");
  index.setDisp(!isSkill);
  base.setDisp(!isSkill);
  indexSkill.setDisp(isSkill);
  baseSkill.setDisp(isSkill);
}

void GfMenuObjCmnStatus::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  attachExternalCall(unknown001, main.unknown10);
// __LINE__ must be 224 as in the original file: it is the line argument of operator new.
#line 224
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  mainListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main.unknown10, mainListener);
  if (mainListener != nullptr) {
    mainListener->release();
  }
// __LINE__ must be 227 as in the original file: it is the line argument of operator new.
#line 227
  CharStatusListener *driverListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CharStatusListener(this);
  driverListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_status_dr"), driverListener);
  if (driverListener != nullptr) {
    driverListener->release();
  }
// __LINE__ must be 230 as in the original file: it is the line argument of operator new.
#line 230
  CharStatusListener *bladeListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CharStatusListener(this);
  bladeListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_status_bl"), bladeListener);
  if (bladeListener != nullptr) {
    bladeListener->release();
  }
  GfMenuObject::initialize();
}

// The six value blocks (hp, str, eth, dex, agl, lck) stay written out (ruling 8): a file-local helper taking the type and the five names gives 272 instructions against the game's 532 (the helper
// stays out of line), a loop over a static table of the types and names 253.
void GfMenuObjCmnStatus::setDrPageParam(u32 handle) {
  ui::UIObjectAcc acc(handle);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_hp"), 0, 0, true);
  GfMenuCharDataAdapter *right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_hp"), 0, 0, true);
  GfMenuCharDataAdapter *left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_hp"), 0, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_hp"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_hp"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_hp"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_str"), 0xd, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_str"), 0xd, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_str"), 0xd, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_str"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_str"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_str"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_eth"), 0xe, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_eth"), 0xe, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_eth"), 0xe, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_eth"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_eth"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_eth"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_dex"), 0xf, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_dex"), 0xf, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_dex"), 0xf, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_dex"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_dex"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_dex"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_agl"), 0x10, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_agl"), 0x10, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_agl"), 0x10, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_agl"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_agl"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_agl"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_lck"), 0x11, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_lck"), 0x11, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_lck"), 0x11, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_lck"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_lck"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_lck"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_exp"), 0x13, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_exp_n"), 0x14, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_exp_n"), 0x23, 0, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_exp_n"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_diff_exp_n"), right, left, 4, true);
  {
    mm::mtl::FixStr<32> name;
    for (u32 i = 1; i != 4; i++) {
      int slot = i - 1;
      name.format("TXT_status_dr_param_bl_name@%02d", i);
      GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.c_str()), 2, 0, slot, true);
      if (adapter != nullptr) {
        name.format("LAY_status_dr_param_bl@%02d", i);
        adapter->unknown24 = acc.searchChild(name.c_str());
      }
      name.format("TXT_status_dr_param_bl_comp@%02d", i);
      GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.c_str()), 0x4d, 0, slot, true);
      name.format("TXT_status_dr_param_bl_role@%02d", i);
      GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.c_str()), 0x41, 0, slot, true);
    }
  }
  mm::mtl::FixStr<32> name;
  {
    ui::UICtrlRadarGraph::Setting graphSetting = {};
    unknown38 = ui::UICtrlRadarGraph::create(acc.searchChild("POL_status_dr_idea_graph"), graphSetting);
  }
  for (u32 i = 0; i != 4; i++) {
    name.format("TXT_status_dr_idea_lv@%02d", i + 1);
    GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 0x22, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = i;
    }
    if (unknown38 != nullptr) {
      unknown38->setNumberPlugin(i, acc.searchChild(name.c_str()));
    }
    name.format("TXT_status_dr_idea_lv_index@%02d", i + 1);
    ui::UIObjectAcc category(acc.unknown10, name.c_str());
    if (category.isValid()) {
      category.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_IDEACOLLAR_MS), i + 1));
    }
  }
}

void GfMenuObjCmnStatus::setBlPageParam(u32 handle) {
  ui::UIObjectAcc acc(handle);
  mm::mtl::FixStr<32> name;
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_role"), 0x41, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_atk"), 7, 0, true);
  GfMenuCharDataAdapter *right = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_atk"), 7, 0, true);
  GfMenuCharDataAdapter *left = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_atk"), 7, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_atk"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_atk"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_atk"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_pdef"), 4, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_pdef"), 4, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_pdef"), 4, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_pdef"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_pdef"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_pdef"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_edef"), 5, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_edef"), 5, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_edef"), 5, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_edef"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_edef"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_edef"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_cri"), 8, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_cri"), 8, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_cri"), 8, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_cri"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_cri"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_cri"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_grd"), 6, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_grd"), 6, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_grd"), 6, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_grd"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_grd"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_grd"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_power"), 0x37, 0, true);
  right = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_power"), 0x37, 0, true);
  left = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_power"), 0x37, 0, true);
  if (left != nullptr) {
    left->unknown79 = 1;
  }
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_power"), right, left, 3, true);
  GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_power"), right, left, 4, true);
  GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_power"), right, left, 1, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_param_rank"), 0x54, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_param_rarity"), 0x55, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_owner"), 0x3d, 0, true);
  GfMenuWeaponAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_wpn"), 0, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_txt_kzn_l"), 0x4e, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_txt_kzn_r"), 0x4f, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_ct"), 0x46, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_aff"), 0x4d, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_idx_buff"), 0x50, 0, true);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_buff"), 0x51, 0, true);
  for (u32 i = 0; i != 4; i++) {
    name.format("TXT_status_bl_param_sp_name@%02d", i + 1);
    GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2b, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = i;
      name.format("LAY_status_bl_param_sp@%02d", i + 1);
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("TXT_status_bl_param_sp_cap@%02d", i + 1);
    adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2c, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = i;
    }
    name.format("IMG_status_bl_param_sp_icon@%02d", i + 1);
    ui::UIObjectAcc icon(acc.unknown10, name.c_str());
    icon.setImageIndex(i + 1);
  }
  for (u32 i = 0; i < 3; i++) {
    name.format("TXT_status_bl_param_bs_name@%02d", i + 1);
    GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2d, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = i;
      name.format("LAY_status_bl_param_bs@%02d", i + 1);
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("TXT_status_bl_param_bs_cap@%02d", i + 1);
    adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2e, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = i;
    }
  }
  for (u32 i = 1; i != 4; i++) {
    int slot = i - 1;
    name.format("TXT_status_bl_param_btl_name@%02d", i);
    GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x32, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = slot;
      name.format("LAY_status_bl_param_btl@%02d", i);
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("TXT_status_bl_param_btl_cap@%02d", i);
    adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x33, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = slot;
    }
    name.format("TXT_status_bl_param_btl_lv@%02d", i);
    adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x34, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = slot;
    }
  }
  for (u32 i = 1; i != 4; i++) {
    int slot = i - 1;
    name.format("TXT_status_bl_param_fs_name@%02d", i);
    GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2f, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = slot;
      name.format("LAY_status_bl_param_fs@%02d", i);
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("TXT_status_bl_param_fs_cap@%02d", i);
    adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x30, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = slot;
    }
    name.format("TXT_status_bl_param_fs_lv@%02d", i);
    adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x31, 0, true);
    if (adapter != nullptr) {
      adapter->unknown80 = slot;
    }
  }
  for (u32 i = 1; i != 4; i++) {
    u32 slot = i - 1;
    name.format("TXT_status_bl_param_asc_name@%02d", i);
    GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.c_str()), 0, 0, slot, true);
    if (adapter != nullptr) {
      adapter->unknown70 = slot;
      name.format("LAY_status_bl_param_asc@%02d", i);
      adapter->unknown24 = acc.searchChild(name.c_str());
      name.format("TXT_status_bl_param_asc_cap@%02d", i);
      GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.c_str()), 9, 0, slot, true);
      adapter->unknown70 = slot;
    } else {
      name.format("TXT_status_bl_param_asc_cap@%02d", i);
      GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.c_str()), 9, 0, slot, true);
    }
  }
}

void GfMenuObjCmnStatus::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case GfMenuTypes::unknown003_257: {
    u32 target = event.unknown08;
    u32 size = event.unknown0c;
    int mode = event.unknown10;
    if (target != 0) {
      GfMenuObject::enableInput(acc.unknown10);
      if (mode == 1) {
        GfMenuObject::setupInputSelection(acc.unknown10, 0, size);
      }
    } else {
      GfMenuObject::disableInput(acc.unknown10);
    }
    GfMenuObject::migrateInput(acc.unknown10, target);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred helper: fades a status page in from the left or the right; original name unknown.
static void unknown002(u32 handle, int right) {
  GfMenuObjUtil::CtrlParam param;
  if (right == 0) {
    param.unknown007("fade_in_l", 8);
  } else {
    param.unknown007("fade_in_r", 8);
  }
  param.unknown11 = true;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

// Inferred helper: fades a status page out to the left or the right; original name unknown.
static void unknown003(u32 handle, u8 right) {
  GfMenuObjUtil::CtrlParam param;
  if (right == 0) {
    param.unknown007("fade_out_l", 10);
  } else {
    param.unknown007("fade_out_r", 10);
  }
  param.unknown11 = true;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

// Inferred role: status objects of a status type; original name unknown.
static inline ui::UISelectObjList *unknown020(GfMenuObjCmnStatus *menu, const int &type) { return menu->unknown28[type]; }

// Inferred role: shows a status page and fades it in; original name unknown.
static void unknown022(u32 handle, u8 right) {
  ui::UIObjectAcc(handle).setDisp(true);
  unknown002(handle, right);
}

// Inferred role: sets up the status of the driver or of the blade; original name unknown.
static void unknown010(GfMenuObjCmnStatus::CharStatusListener &listener, ui::UIObjectAcc &acc) {
  if (strcmp(acc.getName(), "LAY_status_dr") == 0) {
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_name"), 2, 0, false);
    GfMenuCharDataAdapter *level = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_lv"), 1, 0, true);
    GfMenuCharDataAdapter *levelDiff = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_lv_dif"), 1, 0, true);
    if (levelDiff != nullptr) {
      levelDiff->unknown79 = 1;
    }
    GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_index_lv"), level, levelDiff, 3, true);
    GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_index_lv_dif"), level, levelDiff, 4, true);
    GfMenuCharDataAdapter *classAdapter = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_class"), 0x24, 0, true);
    if (classAdapter != nullptr) {
      classAdapter->unknown79 = 1;
    }
    listener.m_menuObjCmnStatus->setDrPageParam(acc.unknown10);
    listener.m_menuObjCmnStatus->unknown28[0]->pickupObject(acc.unknown10, "LAY_status_dr_param@%02d", 1);
    listener.unknown10 = 0;
  } else {
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_index_name"), 2, 0, false);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_index_name_sk"), 2, 0, false);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_index_wpn_icon"), 0x29, 0, false);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_index_wpn_icon_sk"), 0x29, 0, false);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_index_elm_icon"), 0x2a, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_index_elm_icon_sk"), 0x2a, 0, true);
    listener.m_menuObjCmnStatus->setBlPageParam(acc.unknown10);
    listener.m_menuObjCmnStatus->unknown28[1]->pickupObject(acc.unknown10, "LAY_status_bl_param@%02d", 1);
    listener.unknown10 = 1;
  }
  listener.unknown0c = 0;
  listener.unknown14 = mm::Pnt<int>(-1, 0);
}

// Inferred role: moves the status to the selected page; original name unknown.
static void unknown011(GfMenuObjCmnStatus::CharStatusListener &listener, const ui::EventData &event) {
  u32 page = event.unknown08;
  if (page != 0xffffffff) {
    ui::UISelectObjList *list = unknown020(listener.m_menuObjCmnStatus, listener.unknown10);
    if (event.unknown0c != 0xffffffff) {
      u32 previous = list->getObject(event.unknown0c);
      unknown003(previous, listener.unknown14.x);
    }
    u32 object = list->getObject(page);
    u8 right = listener.unknown14.x;
    unknown022(object, right);
    if (listener.unknown10 == 1) {
      listener.m_menuObjCmnStatus->updateBladeBase(page);
    }
    list->setIndex(page);
    if (listener.unknown14.y == 0) {
      GfMenuObjUtil::playSE(0xd);
    }
  }
}

// Inferred role: opens the status on the given side and page; original name unknown. The event is taken by value: the game loads its two parameters with one 64-bit load.
static void unknown012(GfMenuObjCmnStatus::CharStatusListener &listener, ui::UIObjectAcc &acc, ui::UIObjectAcc &owner, ui::EventData event) {
  u8 side = event.unknown08;
  u32 pageParam = event.unknown0c;
  ui::UISelectObjList *list = unknown020(listener.m_menuObjCmnStatus, listener.unknown10);
  u32 page = pageParam == 0xffffffff ? 0 : pageParam;
  if (listener.unknown0c == 0 || listener.unknown14.x != side) {
    int ctrl = GfMenuObjUtil::getCtrlID(acc.unknown10);
    if (ctrl != -1) {
      GfMenuObjUtil::stopCtrl(ctrl);
    }
    {
      mm::Rect<s16> rect;
      switch (side) {
      case 0:
        acc.getLayoutRect("lay_status_L", rect);
        break;
      case 1:
        acc.getLayoutRect("lay_status_R", rect);
        break;
      case 2:
        acc.getLayoutRect("lay_status_C", rect);
        break;
      default:
        return;
      }
      mm::Pnt<s16> pos;
      pos.x = rect.x;
      pos.y = rect.y;
      acc.setPos(pos);
    }
    acc.setDisp(true);
    unknown002(acc.unknown10, side);
    for (u32 i = 0; i < unknown020(listener.m_menuObjCmnStatus, listener.unknown10)->getSize(); i++) {
      ui::UIObjectAcc item(list->getObject(i));
      if (page == i) {
        item.setDisp(true);
        list->setIndex(page);
      } else {
        item.setDisp(false);
      }
    }
  } else if (page != list->getIndex(false)) {
    u32 selected = list->getSelectObject();
    unknown003(selected, listener.unknown14.x);
    list->setIndex(page);
    selected = list->getSelectObject();
    u8 right = listener.unknown14.x;
    unknown022(selected, right);
  }
  if (listener.unknown10 == 1) {
    listener.m_menuObjCmnStatus->updateBladeBase(page);
  }
  {
    ui::UIObjectAcc input(acc.unknown10, listener.unknown10 == 0 ? "LAY_status_dr_input" : "LAY_status_bl_input");
    ui::EventData inputEvent;
    inputEvent.unknown00 = 0x101;
    if (pageParam == 0xffffffff) {
      inputEvent.unknown08 = acc.unknown10;
      inputEvent.unknown0c = unknown020(listener.m_menuObjCmnStatus, listener.unknown10)->getSize();
      inputEvent.unknown10 = 1;
      input.setDisp(list->getSize() > 1);
    } else {
      inputEvent.unknown08 = 0;
      input.setDisp(false);
    }
    GfMenuObject::sendEvent(owner.searchChild("LAY_main"), inputEvent, 0.0f);
  }
  listener.unknown0c = 1;
  listener.unknown14.set(mm::Pnt<int>(side, pageParam != 0xffffffff));
}

// Inferred role: closes the status; original name unknown.
static void unknown013(GfMenuObjCmnStatus::CharStatusListener &listener, ui::UIObjectAcc &acc, ui::UIObjectAcc &owner) {
  if (listener.unknown0c == 1) {
    ui::EventData inputEvent;
    inputEvent.unknown00 = 0x101;
    GfMenuObject::sendEvent(owner.searchChild("LAY_main"), inputEvent, 0.0f);
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x10000000;
    param.unknown50 = "cmn_fade_motion_lr";
    param.unknown58 = listener.unknown14.x == 0 ? "fade_out_l" : "fade_out_r";
    param.unknown14 = 10;
    param.unknown11 = true;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    listener.unknown0c = 0;
  }
}

// Inferred role: toggles the status; original name unknown.
static void unknown014(GfMenuObjCmnStatus::CharStatusListener &listener, ui::UIObjectAcc &acc, ui::UIObjectAcc &owner) {
  if (listener.unknown0c != 0) {
    ui::EventData closeEvent;
    closeEvent.unknown00 = GfMenuTypes::unknown003_34;
    GfMenuObject::sendEvent(acc.unknown10, closeEvent, 0.0f);
    GfMenuObjUtil::playSE(0xe);
  } else {
    acc.setDisp(true);
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x10000000;
    param.unknown50 = "cmn_fade_motion_lr";
    param.unknown58 = listener.unknown14.x == 0 ? "fade_in_l" : "fade_in_r";
    param.unknown14 = 8;
    param.unknown11 = true;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    GfMenuObjUtil::playSE(0xc);
    if (listener.unknown14.y == 0) {
      ui::EventData inputEvent;
      inputEvent.unknown00 = 0x101;
      inputEvent.unknown08 = acc.unknown10;
      inputEvent.unknown0c = unknown020(listener.m_menuObjCmnStatus, listener.unknown10)->getSize();
      inputEvent.unknown10 = 0;
      GfMenuObject::sendEvent(owner.searchChild("LAY_main"), inputEvent, 0.0f);
    }
    listener.unknown0c = 1;
  }
}

void GfMenuObjCmnStatus::CharStatusListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  ui::UIObjectAcc owner(m_menuObjCmnStatus->unknown18);
  switch (event.unknown00) {
  case 1:
    unknown010(*this, acc);
    break;
  case 6:
    unknown011(*this, event);
    break;
  case GfMenuTypes::unknown003_33:
    unknown012(*this, acc, owner, event);
    break;
  case GfMenuTypes::unknown003_34:
    unknown013(*this, acc, owner);
    break;
  case 0x102:
    unknown014(*this, acc, owner);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
