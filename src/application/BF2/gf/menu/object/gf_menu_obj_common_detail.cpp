#include "gf/menu/object/gf_menu_obj_common_detail.h"

#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_blade_data_adapter.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_diff_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: call id of the common detail layout; original name unknown.
constexpr u32 CALL_UNKNOWN_79 = 79;

// Inferred role: layouts of the driver detail ids; original name unknown.
static const char *const unknown001[] = {
    "LAY_dr_index",     "LAY_dr_name",      "LAY_dr_lv",     "LAY_dr_hp",   "LAY_dr_equip",    "LAY_dr_st_atk", "LAY_dr_st_def", "LAY_dr_st_prob", "LAY_dr_st_base", "LAY_dr_arts_index",
    "LAY_dr_arts_text", "LAY_dr_arts_icon", "LAY_dr_kizuna", "LAY_dr_idea", "LAY_dr_bl_index", "LAY_dr_bl_aff", "LAY_dr_bl_set", "LAY_dr_bl_idea", "LAY_dr_idea2",   "LAY_dr_exp",
};

// Inferred role: layouts of the blade detail ids; original name unknown.
static const char *const unknown002[] = {
    "LAY_bl_index",      "LAY_bl_name", "LAY_bl_attr", "LAY_bl_cate",  "LAY_bl_power",  "LAY_bl_role",     "LAY_bl_wep_type", "LAY_bl_equip_wep", "LAY_bl_orb_slot",  "LAY_bl_fs",
    "LAY_bl_arts_index", "LAY_bl_arts", "LAY_bl_idea", "LAY_bl_skill", "LAY_bl_recast", "LAY_bl_favorite", "LAY_bl_kizuna",   "LAY_bl_owner_dr",  "LAY_bl_create_dr",
};

GfMenuObjCommonDetail::GfMenuObjCommonDetail(u32 handle) : GfMenuObject(handle) {}

GfMenuObjCommonDetail::~GfMenuObjCommonDetail() { ; }

void GfMenuObjCommonDetail::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
    attachExternalCall(CALL_UNKNOWN_79, main.unknown10);
    GfMenuObject::initialize();
  }
}

void GfMenuObjCommonDetail::finalize() { GfMenuObject::finalize(); }

void GfMenuObjCommonDetail::update() { GfMenuObject::update(); }

void GfMenuObjCommonDetail::open(GfMenuCallContext *context, const OpenParam &param) {
  ui::UIObjectAcc main(getAttachedObject(CALL_UNKNOWN_79));
  if (main.isValid() && param.unknown00.size() != 0) {
    u32 parent = main.unknown10;
    if (param.unknown2c != 0) {
      parent = param.unknown2c;
    }
    u32 object = 0;
    switch (param.unknown1c) {
    case 0:
      object = ui::UIObjectAcc(main.unknown10, "LAY_dr_root").duplicate(parent);
      break;
    case 1:
      object = ui::UIObjectAcc(main.unknown10, "LAY_bl_root").duplicate(parent);
      break;
    }
    if (object != 0) {
// __LINE__ must be 82 as in the original file: it is the line argument of operator new.
#line 82
      DetailListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) DetailListener();
      listener->addRef();
      ui::UIEventManager::get()->registObjectListener(object, listener);
      if (listener != nullptr) {
        listener->release();
      }
// __LINE__ must be 85 as in the original file: it is the line argument of operator new.
#line 85
      OpenParam *copy = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) OpenParam();
      *copy = param;
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_33;
      event.unknown08_ptr = copy;
      sendEvent(object, event, 0.0f);
      if (context != nullptr && GfMenuObjUtil::checkCCStart(context)) {
        startCallContext(context, CALL_UNKNOWN_79, object);
      }
    }
  }
}

void GfMenuObjCommonDetail::close(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_79)) {
    ui::EventData event;
    event.unknown00 = 0x22;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

// The item accessor and its name strings are above the page's temporaries in the frame: written in setupDetail the listener has 1477 instructions against 1475.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
// The number and difference pairs are written out (11 copies): as a helper the listener keeps 1475 instructions with the two cached parameters in swapped registers
// (270 differing lines), and the five base stat pairs as a loop over name tables give 1445 instructions.
static void setupDriverItem(u32 layout, u32 i, u32 driver, const GfMenuObjCommonDetail::OpenParam &openParam) {
  ui::UIObjectAcc item(layout);
  if (item.isValid()) {
    int other = openParam.unknown30;
    bool isVirtual = openParam.unknown28;
    item.setDisp(true);
    switch (i) {
    case 1:
      GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_name"), 2, driver, true);
      break;
    case 2:
      GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_lv"), 1, driver, true)->unknown79 = isVirtual;
      break;
    case 3: {
      GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_hp_num"), 0, driver, true);
      adapter->unknown79 = isVirtual;
      if (other != -1) {
        GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_hp_num"), 0, other, true);
        GfMenuDiffAdapter::create(item.searchChild("IMG_dr_hp_dif"), adapter2, adapter, 0, true);
      }
      break;
    }
    case 4:
      GfMenuItemAdapter::createFromReferenceDriverEquip(item.searchChild("dr_equip_acc_name"), 0, driver, 0, true);
      break;
    case 5: {
      GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_atk_num@01"), 7, driver, true);
      adapter->unknown79 = isVirtual;
      if (other != -1) {
        GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_atk_num@01"), 7, other, true);
        GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_atk_dif@01"), adapter2, adapter, 0, true);
      }
      break;
    }
    case 6: {
      GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_def_num@01"), 4, driver, true);
      adapter->unknown79 = isVirtual;
      if (other != -1) {
        GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_def_num@01"), 4, other, true);
        GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_def_dif@01"), adapter2, adapter, 0, true);
      }
    }
      {
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_def_num@02"), 5, driver, true);
        adapter->unknown79 = isVirtual;
        if (other != -1) {
          GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_def_num@02"), 5, other, true);
          GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_def_dif@01"), adapter2, adapter, 0, true);
        }
      }
      break;
    case 7: {
      GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_prob_num@01"), 8, driver, true);
      adapter->unknown79 = isVirtual;
      if (other != -1) {
        GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_prob_num@01"), 8, other, true);
        GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_prob_dif@01"), adapter2, adapter, 0, true);
      }
    }
      {
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_prob_num@02"), 6, driver, true);
        adapter->unknown79 = isVirtual;
        if (other != -1) {
          GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_prob_num@02"), 6, other, true);
          GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_prob_dif@02"), adapter2, adapter, 0, true);
        }
      }
      break;
    case 8: {
      GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@01"), 0xd, driver, true);
      adapter->unknown79 = isVirtual;
      if (other != -1) {
        GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@01"), 0xd, other, true);
        GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_base_dif@01"), adapter2, adapter, 0, true);
      }
    }
      {
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@02"), 0xe, driver, true);
        adapter->unknown79 = isVirtual;
        if (other != -1) {
          GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@02"), 0xe, other, true);
          GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_base_dif@02"), adapter2, adapter, 0, true);
        }
      }
      {
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@03"), 0xf, driver, true);
        adapter->unknown79 = isVirtual;
        if (other != -1) {
          GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@03"), 0xf, other, true);
          GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_base_dif@03"), adapter2, adapter, 0, true);
        }
      }
      {
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@04"), 0x10, driver, true);
        adapter->unknown79 = isVirtual;
        if (other != -1) {
          GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@04"), 0x10, other, true);
          GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_base_dif@04"), adapter2, adapter, 0, true);
        }
      }
      {
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@05"), 0x11, driver, true);
        adapter->unknown79 = isVirtual;
        if (other != -1) {
          GfMenuCharDataAdapter *adapter2 = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_st_base_num@05"), 0x11, other, true);
          GfMenuDiffAdapter::create(item.searchChild("IMG_dr_st_base_dif@05"), adapter2, adapter, 0, true);
        }
      }
      break;
    case 10:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("TXT_dr_arts_name@%02d", j + 1);
        GfMenuBladeDataAdapter *adapter = GfMenuBladeDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 0, driver, -1, true);
        if (adapter != nullptr) {
          adapter->unknown68 = j;
        }
        name.format("TXT_dr_arts_lv@%02d", j + 1);
        adapter = GfMenuBladeDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 2, driver, -1, true);
        if (adapter != nullptr) {
          adapter->unknown68 = j;
        }
      }
      break;
    case 11:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("IMG_dr_arts_icon@%02d", j + 1);
        GfMenuBladeDataAdapter *adapter = GfMenuBladeDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 1, driver, -1, true);
        if (adapter != nullptr) {
          adapter->unknown68 = j;
        }
      }
      break;
    case 12:
      GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_kizuna_num"), 0x1f, driver, true);
      GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild("TXT_dr_kizuna_max"), 0x20, driver, true);
      break;
    case 15:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("IMG_dr_bl_aff@%02d", j + 1);
        GfMenuBladeDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 3, driver, j, true);
      }
      break;
    case 16:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("IMG_dr_bl_face@%02d", j + 1);
        GfMenuCharDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 3, driver, j, true);
        name.format("IMG_dr_bl_wpn@%02d", j + 1);
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 0x29, driver, j, true);
        name.format("IMG_dr_bl_wpn_bg@%02d", j + 1);
        adapter->unknown24 = item.searchChild(name.c_str());
        name.format("IMG_dr_bl_base@%02d", j + 1);
        GfMenuCharDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 0x2a, driver, j, true);
        name.format("IMG_dr_bl_elem@%02d", j + 1);
        GfMenuCharDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 0x2a, driver, j, true);
        name.format("IMG_dr_bl_role@%02d", j + 1);
        GfMenuCharDataAdapter::createFromReferenceBladeSet(item.searchChild(name.c_str()), 0x42, driver, j, true);
      }
      break;
    case 18:
      if (GfMenuObjUtil::isValidBlade(GfMenuObjUtil::getBladeIDFromDriverSlot(GfMenuReference::getReferenceDriverID(driver), -1))) {
        for (u32 j = 0; j != 4; j++) {
          mm::mtl::FixStr<32> name;
          name.format("TXT_dr_idea2_lv_dr@%02d", j + 1);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(item.searchChild(name.c_str()), 0x22, driver, true);
          if (adapter != nullptr) {
            adapter->unknown80 = j;
          }
          name.format("TXT_dr_idea2_lv_bl@%02d", j + 1);
          adapter = GfMenuCharDataAdapter::createFromBladeSet(item.searchChild(name.c_str()), 0x45, driver, -1, true);
          if (adapter != nullptr) {
            adapter->unknown80 = j;
          }
          // The game asks for the driver again and drops the answer.
          GfMenuReference::getReferenceDriverID(driver);
        }
      } else {
        item.setDisp(false);
      }
      break;
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
static void setupBladeItem(u32 layout, u32 i, u32 blade) {
  ui::UIObjectAcc item(layout);
  if (item.isValid()) {
    item.setDisp(true);
    switch (i) {
    case 1:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_name"), 2, blade, true);
      break;
    case 2:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_attr"), 0x12, blade, true);
      break;
    case 3:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_cate"), 0x40, blade, true);
      break;
    case 4:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_power_num"), 0x37, blade, true);
      break;
    case 5:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_role"), 0x41, blade, true);
      break;
    case 6:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_wep_type"), 0x3f, blade, true);
      break;
    case 9:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("TXT_bl_fs_name@%02d", j + 1);
        GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild(name.c_str()), 0x2f, blade, true)->unknown80 = j;
        name.format("TXT_bl_fs_lv@%02d", j + 1);
        GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild(name.c_str()), 0x31, blade, true)->unknown80 = j;
      }
      break;
    case 11:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("IMG_bl_arts_icon@%02d", j + 1);
      }
      break;
    case 13:
      for (u32 j = 0; j != 3; j++) {
        mm::mtl::FixStr<32> name;
        name.format("IMG_bl_skill_icon@%02d", j + 1);
        GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild(name.c_str()), 0x47, blade, true);
        if (adapter != nullptr) {
          adapter->unknown80 = j;
        }
      }
      break;
    case 14:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("IMG_bl_recast"), 0x46, blade, true);
      break;
    case 16:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_kizuna_num"), 0x1f, blade, true);
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_kizuna_max"), 0x20, blade, true);
      break;
    case 17:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_owner_dr_face"), 0x3e, blade, true);
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_owner_dr_name"), 0x3d, blade, true);
      break;
    case 18:
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_create_dr_face"), 0x3e, blade, true);
      GfMenuCharDataAdapter::createFromReferenceBlade(item.searchChild("TXT_bl_create_dr_name"), 0x3d, blade, true);
      break;
    }
  }
}

// The page's temporaries are above the listener's accessor in the frame: written in the case the listener has 1477 instructions against 1475.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
static void setupDetail(GfMenuObjCommonDetail::DetailListener &listener, u32 handle) {
  ui::UIObjectAcc page(handle);
  if (page.isValid()) {
    u32 parent = listener.m_openParam.unknown2c;
    u32 margin = parent == 0 ? 16 : 0;
    switch (listener.m_openParam.unknown1c) {
    case 0: {
      ui::UIObjectAcc(page.unknown10, "LAY_dr").setPos(mm::Pnt<s16>(listener.m_openParam.unknown20.x + margin, listener.m_openParam.unknown20.y + margin));
      {
        ui::UIObjectAcc dummy(page.unknown10, "IMG_dr_dummy");
        s16 width;
        s16 height;
        dummy.getSize(false, width, height);
        mm::Vec2 scale;
        scale.x = static_cast<f32>(listener.m_openParam.unknown20.width - margin * 2) / width;
        scale.y = static_cast<f32>(listener.m_openParam.unknown20.height - margin * 2) / height;
        dummy.setScale(scale);
        mm::Pnt<s16> center;
        center.x = (listener.m_openParam.unknown20.width - margin * 2) / 2;
        center.y = (listener.m_openParam.unknown20.height - margin * 2) / 2;
        dummy.setPosCenter(center);
        dummy.setDisp(true);
      }
      if (parent == 0) {
        GfMenuObjUtil::createFitPlugin(page.searchChild("IMG_dr_win"), page.searchChild("LAY_dr"), margin, margin, GfMenuObjUtil::FitOption());
      }
      ui::UIObjectAcc(page.unknown10, "IMG_dr_win").setDisp(parent == 0);
      u32 previous = 0;
      for (u32 i = 0; i != 20; i++) {
        if (listener.m_openParam.unknown00[listener.unknown60] & (1 << i)) {
          u32 layout = page.searchChild(unknown001[i]);
          setupDriverItem(layout, i, listener.m_openParam.unknown18, listener.m_openParam);
          if (previous != 0) {
            GfMenuObjUtil::createDockPlugin(layout, previous, 3, mm::Pnt<s16>(0, 8), 3);
          }
          previous = layout;
        }
      }
      break;
    }
    case 1: {
      ui::UIObjectAcc(page.unknown10, "LAY_bl").setPos(mm::Pnt<s16>(listener.m_openParam.unknown20.x + margin, listener.m_openParam.unknown20.y + margin));
      {
        ui::UIObjectAcc dummy(page.unknown10, "IMG_bl_dummy");
        s16 width;
        s16 height;
        dummy.getSize(false, width, height);
        mm::Vec2 scale;
        scale.x = static_cast<f32>(listener.m_openParam.unknown20.width - margin * 2) / width;
        scale.y = static_cast<f32>(listener.m_openParam.unknown20.height - margin * 2) / height;
        dummy.setScale(scale);
        mm::Pnt<s16> center;
        center.x = (listener.m_openParam.unknown20.width - margin * 2) / 2;
        center.y = (listener.m_openParam.unknown20.height - margin * 2) / 2;
        dummy.setPosCenter(center);
        dummy.setDisp(true);
      }
      if (parent == 0) {
        GfMenuObjUtil::createFitPlugin(page.searchChild("IMG_bl_win"), page.searchChild("LAY_bl"), margin, margin, GfMenuObjUtil::FitOption());
      }
      ui::UIObjectAcc(page.unknown10, "IMG_bl_win").setDisp(parent == 0);
      u32 previous = 0;
      for (u32 i = 0; i != 19; i++) {
        if (listener.m_openParam.unknown00[listener.unknown60] & (1 << i)) {
          u32 layout = page.searchChild(unknown002[i]);
          setupBladeItem(layout, i, listener.m_openParam.unknown18);
          if (previous != 0) {
            GfMenuObjUtil::createDockPlugin(layout, previous, 3, mm::Pnt<s16>(0, 8), 3);
          }
          previous = layout;
        }
      }
      break;
    }
    }
  }
}

void GfMenuObjCommonDetail::DetailListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    for (u32 i = 0; i < 7; i++) {
      unknown68[i] = nullptr;
    }
    acc.setDisp(false);
    break;
  case 2:
    for (u32 i = 0; i < 7; i++) {
      mm::mtl::safeRelease(unknown68[i]);
    }
    acc.setTerm();
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::termCallContext(acc.unknown10);
      for (u32 i = 0; i < 7; i++) {
        mm::mtl::safeRelease(unknown68[i]);
      }
      acc.setTerm();
    }
    break;
  case GfMenuTypes::unknown003_33: {
    OpenParam *param = static_cast<OpenParam *>(event.unknown08_ptr);
    unknown60 = 0;
    for (u32 i = 0; i < 7; i++) {
      unknown68[i] = nullptr;
    }
    m_openParam = *param;
    delete param;
    setupDetail(*this, acc.unknown10);
    if (m_openParam.unknown2c == 0) {
      GfMenuObjUtil::PresetCtrlParam ctrl;
      ctrl.unknown10 = 0;
      ctrl.unknown00 = 5;
      ctrl.unknown04 = 0;
      GfMenuObjUtil::startPresetCtrl(acc.unknown10, ctrl);
    }
    acc.setDisp(true);
    break;
  }
  case GfMenuTypes::unknown003_34:
    if (m_openParam.unknown2c == 0) {
      GfMenuObjUtil::PresetCtrlParam ctrl;
      ctrl.unknown00 = 5;
      ctrl.unknown04 = 1;
      ctrl.unknown10 = 1;
      GfMenuObjUtil::startPresetCtrl(acc.unknown10, ctrl);
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
