#include "gf/menu/object/gf_menu_obj_bl_detail.h"

#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/adapter/gf_menu_reference_adapter.h"
#include "gf/menu/adapter/gf_menu_weapon_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_reference_item.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_radar_graph.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: call id of the blade detail layout; original name unknown.
constexpr u32 CALL_UNKNOWN_80 = 80;

// Inferred role: layouts of the detail pages; original name unknown.
static const char *const unknown002[] = {
    "LAY_status_a",
    "LAY_status_b",
    "LAY_status_c",
    "LAY_arts",
    "LAY_sp",
    "LAY_btl_skill",
    "LAY_fld_skill",
    "LAY_orb",
    "LAY_idea",
    "LAY_favorite",
};

static bool unknown003(GfMenuObjBlDetail::unknown001 &pages, s16 page);

// The helpers of the two controls have their temporaries above the listener's accessor in the frame, as in GfMenuObjDrDetail::DetailListener::reciveEvent.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
static void startOpenCtrl(GfMenuObjBlDetail::unknown001 &pages, u32 handle) {
  GfMenuObjUtil::CtrlParam param;
  switch (pages.m_createParam.unknown20) {
  case 0:
    param.unknown005(1, 0.3f);
    break;
  case 2:
    param.unknown004("fade_in_r");
    break;
  case 1:
    param.unknown004("fade_in_l");
    break;
  }
  param.unknown00 = pages.m_createParam.unknown1c;
  param.unknown04 = 1;
  param.unknown11 = true;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
// The display state is a parameter so that the event flag is loaded before it is tested and the handle before the switch (0x7100410a38 + 0x16cc): tested in the case
// with the flag passed to the helper, the listener has 1624 instructions against 1630.
static bool startCloseCtrl(GfMenuObjBlDetail::unknown001 &pages, int flag, bool isDisp, u32 handle) {
  if (!isDisp) {
    return false;
  }
  GfMenuObjUtil::CtrlParam param;
  switch (pages.m_createParam.unknown20) {
  case 0:
    param.unknown005(2, 0.3f);
    break;
  case 2:
    param.unknown004("fade_out_r");
    break;
  case 1:
    param.unknown004("fade_out_l");
    break;
  }
  param.unknown04 = flag == 1 ? 3 : 2;
  param.unknown00 = pages.m_createParam.unknown1c;
  param.unknown11 = true;
  param.unknown14 = 10;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
  return true;
}

// Ruling 8: the two lines that add a page and its index mark are written out for each page; as a file-local helper (five parameter forms measured) the function keeps 1630 instructions with 44
// differing lines.
void GfMenuObjBlDetail::DetailListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    break;
  case 2:
    unknown28.unknown28 = nullptr;
    unknown28.unknown30 = nullptr;
    mm::mtl::safeRelease(unknown28.unknown40);
    mm::mtl::safeRelease(unknown28.unknown38);
    mm::mtl::safeRelease(unknown28.unknown50);
    acc.setTerm();
    break;
  case 3:
    switch (event.unknown08) {
    case 2:
      unknown003(unknown28, 0);
      break;
    case 3:
      acc.setTerm();
      break;
    }
    break;
  case GfMenuTypes::unknown003_33:
    unknown003(unknown28, 0);
    startOpenCtrl(unknown28, acc.unknown10);
    break;
  case GfMenuTypes::unknown003_34:
    if (startCloseCtrl(unknown28, event.unknown08, acc.isDisp(), acc.unknown10)) {
      GfMenuObject::addResultCallContext(acc.unknown10, 0, 0);
    }
    break;
  case GfMenuTypes::unknown003_257: {
    CreateParam *param;
    if (!unknown28.unknown00 && (param = static_cast<CreateParam *>(event.unknown08_ptr)) != nullptr) {
      ui::UIObjectAcc page(0u);
      u32 first = param->unknown04;
      u32 count = event.unknown10;
      unknown28.m_createParam = *param;
      unknown28.unknown28 = unknown160();
      unknown28.unknown30 = unknown160();
      unknown28.unknown30->unknown0c = count;
      {
        ui::UISelectObjList::CreateParam listParam = {};
        ui::UIListInfoBase::SetupParam setup;
        listParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
        unknown28.unknown38 = ui::UISelectObjList::create(listParam);
        unknown28.unknown40 = ui::UISelectObjList::create(listParam);
        setup.unknown08 = count;
        unknown28.unknown38->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
        unknown28.unknown40->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
      }
      acc.setPos(mm::Pnt<s16>(param->unknown08.unknown00));
      {
        ui::UIObjectAcc dummy(acc.unknown10, "IMG_dummy");
        s16 width;
        s16 height;
        dummy.getSize(false, width, height);
        mm::Vec2 scale;
        scale.x = static_cast<f32>(param->unknown08.width) / width;
        scale.y = static_cast<f32>(param->unknown08.height) / height;
        dummy.setScale(scale);
        mm::Pnt<s16> center;
        center.x = param->unknown08.width / 2;
        center.y = param->unknown08.height / 2;
        dummy.setPosCenter(center);
        dummy.setDisp(true);
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_status_a");
      if (page.isValid()) {
        {
          static const char *const names[] = {"TXT_status_text@01", "TXT_status_text@02", "TXT_status_text@03", "TXT_status_text@04", "TXT_status_text@05"};
          static const u32 types[] = {2, 0x12, 0x3d, 0x3f, 0x41};
          for (u32 i = 0; i < 5; i++) {
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(names[i]), types[i], first, true);
          }
        }
        GfMenuWeaponAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_text@06"), 0, first, true);
        GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_recast"), 0x46, first, true);
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@01"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_status_b");
      if (page.isValid()) {
        {
          static const char *const names[] = {"TXT_status_text@08", "TXT_status_acv_num", "TXT_status_acv_max", "TXT_status_correct_index", "TXT_status_correct_ratio", "IMG_status_affinity"};
          static const u32 types[] = {0x37, 0x4e, 0x4f, 0x50, 0x51, 0x4c};
          for (u32 i = 0; i < 6; i++) {
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(names[i]), types[i], first, true);
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@02"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_status_c");
      if (page.isValid()) {
        {
          static const char *const names[] = {"TXT_status_text@12", "TXT_status_text@13", "TXT_status_text@14", "TXT_status_text@15", "TXT_status_text@16"};
          static const u32 types[] = {7, 4, 5, 8, 6};
          for (u32 i = 0; i < 5; i++) {
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(names[i]), types[i], first, true);
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@03"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_arts");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        for (u32 i = 1; i != 4; i++) {
          u32 slot = i - 1;
          name.format("TXT_arts_name@%02d", i);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2d, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
            name.format("LAY_arts@%02d", i);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("TXT_arts_info@%02d", i);
          adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2e, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@04"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_sp");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        for (u32 i = 0; i != 4; i++) {
          name.format("TXT_sp_name@%02d", i + 1);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2b, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = i;
            name.format("LAY_sp@%02d", i + 1);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("TXT_sp_info@%02d", i + 1);
          adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2c, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = i;
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@05"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_btl_skill");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        for (u32 i = 1; i != 4; i++) {
          u32 slot = i - 1;
          name.format("TXT_btl_skill_name@%02d", i);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x32, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
            name.format("LAY_btl_skill@%02d", i);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("TXT_btl_skill_info@%02d", i);
          adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x33, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
          }
          name.format("TXT_btl_skill_lv@%02d", i);
          adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x34, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@06"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_fld_skill");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        for (u32 i = 1; i != 4; i++) {
          u32 slot = i - 1;
          name.format("TXT_fld_skill_name@%02d", i);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x2f, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
            name.format("LAY_fld_skill@%02d", i);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("TXT_fld_skill_info@%02d", i);
          adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x30, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
          }
          name.format("TXT_fld_skill_lv@%02d", i);
          adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x31, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@07"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_orb");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        for (u32 i = 1; i != 4; i++) {
          u32 slot = i - 1;
          mm::mtl::IntrusivePtr<IGfMenuReferenceItem> reference(unknown161(unknown28.m_createParam.unknown04, slot));
          name.format("LAY_orb@%02d", i);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x52, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = slot;
          }
          name.format("TXT_orb_name@%02d", i);
          GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 0, reference, true);
          name.format("TXT_orb_info@%02d", i);
          GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 9, reference, true);
          name.format("TXT_orb_slot@%02d", i);
          ui::UIObjectAcc slotName(acc.unknown10, name.c_str());
          if (slotName.isValid()) {
            slotName.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_ASSISTCORE_SLOT_MS), i));
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@08"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_idea");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        {
          ui::UICtrlRadarGraph::Setting graphSetting = {};
          unknown28.unknown50 = ui::UICtrlRadarGraph::create(acc.searchChild("POL_idea"), graphSetting);
        }
        for (u32 i = 0; i != 4; i++) {
          name.format("TXT_idea_lv@%02d", i + 1);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.c_str()), 0x45, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = i;
          }
          unknown28.unknown50->setNumberPlugin(i, acc.searchChild(name.c_str()));
          name.format("TXT_idea_name@%02d", i + 1);
          ui::UIObjectAcc ideaName(acc.unknown10, name.c_str());
          if (ideaName.isValid()) {
            ideaName.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_IDEACOLLAR_MS), i + 1));
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@09"));
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_favorite");
      if (page.isValid()) {
        mm::mtl::FixStr<32> name;
        for (u32 i = 0; i != 4; i++) {
          name.format("TXT_favorite_name@%02d", i + 1);
          u32 object = acc.searchChild(name.c_str());
          GfMenuCharDataAdapter *adapter;
          if (i < 2) {
            adapter = GfMenuCharDataAdapter::createFromReferenceBlade(object, 9, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i;
            }
          } else {
            adapter = GfMenuCharDataAdapter::createFromReferenceBlade(object, 0xb, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i - 2;
            }
          }
          if (adapter != nullptr) {
            name.format("LAY_favorite@%02d", i + 1);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("IMG_favorite_icon@%02d", i + 1);
          object = acc.searchChild(name.c_str());
          if (i < 2) {
            adapter = GfMenuCharDataAdapter::createFromReferenceBlade(object, 10, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i;
            }
          } else {
            adapter = GfMenuCharDataAdapter::createFromReferenceBlade(object, 0xc, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i - 2;
            }
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        unknown28.unknown40->addObject(acc.searchChild("LAY_index@10"));
      }
      if (count > 1) {
        ui::UIObjectAcc pageIndex(acc.unknown10, "LAY_page");
        pageIndex.setDisp(true);
        GfMenuReferenceAdapter *adapter = GfMenuReferenceAdapter::create(pageIndex.searchChild("TXT_page_num"), unknown28.unknown28, true);
        if (adapter != nullptr) {
          adapter->unknown44 = 1;
        }
        GfMenuReferenceAdapter::create(pageIndex.searchChild("TXT_page_max"), unknown28.unknown30, true);
      }
      unknown003(unknown28, 0);
      unknown28.unknown00 = true;
      delete param;
    }
    break;
  }
  case 0x102:
    if (unknown28.unknown38->getSize() == 1) {
      break;
    }
    if (GfMenuObjUtil::isBusyCtrl(acc.unknown10)) {
      break;
    }
    if (!acc.isDisp()) {
      ui::EventData openEvent;
      openEvent.unknown00 = GfMenuTypes::unknown003_33;
      GfMenuObject::sendEvent(acc.unknown10, openEvent, 0.0f);
      break;
    }
    if (!unknown003(unknown28, unknown28.unknown28->unknown0c + 1)) {
      ui::EventData closeEvent;
      closeEvent.unknown00 = GfMenuTypes::unknown003_34;
      closeEvent.unknown08 = 0;
      GfMenuObject::sendEvent(acc.unknown10, closeEvent, 0.0f);
    }
    break;
  case 0x103:
    if (unknown28.unknown38->getSize() == 1) {
      break;
    }
    if (GfMenuObjUtil::isBusyCtrl(acc.unknown10)) {
      break;
    }
    if (!acc.isDisp()) {
      ui::EventData openEvent;
      openEvent.unknown00 = GfMenuTypes::unknown003_33;
      GfMenuObject::sendEvent(acc.unknown10, openEvent, 0.0f);
      break;
    }
    if (!unknown003(unknown28, unknown28.unknown28->unknown0c - 1)) {
      ui::EventData closeEvent;
      closeEvent.unknown00 = GfMenuTypes::unknown003_34;
      closeEvent.unknown08 = 0;
      GfMenuObject::sendEvent(acc.unknown10, closeEvent, 0.0f);
    }
    break;
  case 0x104:
    acc.setDisp(event.unknown08 == 1);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred role: shows the page, hides the previous one and returns whether it changed; original name unknown.
static bool unknown003(GfMenuObjBlDetail::unknown001 &pages, s16 page) {
  if (page < pages.unknown30->unknown0c) {
    if (page < 0) {
      if (!pages.unknown48) {
        return false;
      }
      page = pages.unknown30->unknown0c - 1;
    }
  } else {
    page = 0;
    if (!pages.unknown48) {
      return false;
    }
  }
  if (pages.unknown28->unknown0c != page) {
    ui::UIObjectAcc previous(pages.unknown38->getObject(pages.unknown28->unknown0c));
    previous.setDisp(false);
    ui::UIObjectAcc(pages.unknown40->getObject(pages.unknown28->unknown0c)).setDisp(false);
  }
  ui::UIObjectAcc current(pages.unknown38->getObject(page));
  if (!current.isValid()) {
    return false;
  }
  current.setDisp(true);
  ui::UIObjectAcc(pages.unknown40->getObject(page)).setDisp(true);
  pages.unknown38->setIndex(page);
  pages.unknown40->setIndex(page);
  pages.unknown28->unknown0c = page;
  return true;
}

GfMenuObjBlDetail::GfMenuObjBlDetail(u32 handle) : GfMenuObject(handle) {}

GfMenuObjBlDetail::~GfMenuObjBlDetail() { ; }

void GfMenuObjBlDetail::create(GfMenuCallContext *context, const CreateParam &param, bool isOpen) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc main(getAttachedObject(CALL_UNKNOWN_80));
    if (main.isValid() && param.unknown00 != 0 && param.unknown08.width != 0 && param.unknown08.height != 0) {
      u32 object;
      if (param.unknown14 == 0) {
        object = main.duplicateChild("LAY_bl_detail");
      } else {
        ui::UIObjectAcc detail(main.unknown10, "LAY_bl_detail");
        object = detail.duplicate(param.unknown14);
      }
      if (object != 0) {
// __LINE__ must be 122 as in the original file: it is the line argument of operator new.
#line 122
        DetailListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) DetailListener();
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(object, listener);
        if (listener != nullptr) {
          listener->release();
        }
        u32 count = 0;
        // Ruling 3: name ends with this block; its stack slot (sp+0x70) is shared with the ui::EventData of the inlined open() (frame 0x110, not 0x120).
        {
          mm::mtl::FixStr<32> name;
          for (u32 i = 0; i < 10; i++) {
            if ((param.unknown00 & (1 << i)) != 0) {
              name.format("LAY_index@%02d", i + 1);
              ui::UIObjectAcc(main.unknown10, name.c_str()).duplicate(object);
              ui::UIObjectAcc(main.unknown10, unknown002[i]).duplicate(object);
              count++;
            }
          }
        }
        if (count > 1) {
          ui::UIObjectAcc(main.unknown10, "LAY_page").duplicate(object);
        }
        ui::EventData event;
// __LINE__ must be 156 as in the original file: it is the line argument of operator new.
#line 156
        CreateParam *copy = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CreateParam();
        *copy = param;
        event.unknown00 = GfMenuTypes::unknown003_257;
        event.unknown08_ptr = copy;
        event.unknown10 = count;
        sendEvent(object, event, 0.0f);
        startCallContext(context, CALL_UNKNOWN_80, object);
        if (isOpen) {
          open(context);
        }
      }
    }
  }
}

void GfMenuObjBlDetail::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
    attachExternalCall(CALL_UNKNOWN_80, main.unknown10);
    GfMenuObject::initialize();
  }
}

void GfMenuObjBlDetail::finalize() { GfMenuObject::finalize(); }

void GfMenuObjBlDetail::update() { GfMenuObject::update(); }

void GfMenuObjBlDetail::open(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_80)) {
    ui::EventData event;
    event.unknown00 = 0x21;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjBlDetail::close(GfMenuCallContext *context, bool flag) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_80)) {
    ui::EventData event;
    event.unknown00 = 0x22;
    event.unknown08 = flag;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjBlDetail::nextPage(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_80)) {
    ui::EventData event;
    event.unknown00 = 0x102;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjBlDetail::prevPage(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_80)) {
    ui::EventData event;
    event.unknown00 = 0x103;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjBlDetail::disp(GfMenuCallContext *context, bool flag) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_80)) {
    ui::EventData event;
    event.unknown00 = 0x104;
    event.unknown08 = flag;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

} // namespace gf
