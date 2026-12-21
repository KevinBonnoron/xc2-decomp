#include "gf/menu/object/gf_menu_obj_dr_detail.h"

#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_arts_adapter.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/adapter/gf_menu_reference_adapter.h"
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

// Inferred role: call id of the driver detail layout; original name unknown.
constexpr u32 CALL_UNKNOWN_81 = 81;

// Inferred role: layouts of the detail pages; original name unknown.
static const char *const unknown002[] = {
    "LAY_status_b",
    "LAY_status_a",
    "LAY_blade",
    "LAY_arts",
    "LAY_equip",
    "LAY_idea",
    "LAY_favorite",
};

static bool unknown003(GfMenuObjDrDetail::unknown001 &pages, s16 page);

// The helpers of the two controls have their temporaries above the listener's accessor in the frame (0x7100450ed8): written in the cases the function has 1483 instructions
// and a 432-byte frame against 1487 and 384.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
static void startOpenCtrl(GfMenuObjDrDetail::unknown001 &pages, u32 handle) {
  if (pages.m_createParam.unknown1c == 0.0f) {
    ui::UIObjectAcc(handle).setDisp(true);
  }
  GfMenuObjUtil::CtrlParam param;
  switch (pages.m_createParam.unknown20) {
  case 0:
    param.unknown08 = 1;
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
static void startCloseCtrl(GfMenuObjDrDetail::unknown001 &pages, int flag, u32 handle) {
  if (pages.m_createParam.unknown1c == 0.0f) {
    ui::UIObjectAcc(handle).setDisp(false);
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
  param.unknown00 = pages.m_createParam.unknown1c;
  param.unknown04 = flag == 1 ? 3 : 2;
  param.unknown11 = true;
  param.unknown14 = 10;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

// Ruling 8: the lines that add a page and its index mark are written out for each page; as a file-local helper (five parameter forms measured) the function keeps 1487 instructions with 38
// differing lines.
void GfMenuObjDrDetail::DetailListener::reciveEvent(const ui::EventData &event, u32 handle) {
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
  case GfMenuTypes::unknown003_33:
    unknown003(unknown28, 0);
    startOpenCtrl(unknown28, acc.unknown10);
    break;
  case GfMenuTypes::unknown003_34:
    startCloseCtrl(unknown28, event.unknown08, acc.unknown10);
    GfMenuObject::addResultCallContext(acc.unknown10, 0, 0);
    break;
  case GfMenuTypes::unknown003_257: {
    CreateParam *param;
    if (!unknown28.unknown00 && (param = static_cast<CreateParam *>(event.unknown08_ptr)) != nullptr) {
      ui::UIObjectAcc page(0u);
      u32 first = param->unknown04;
      u32 count = event.unknown10;
      mm::mtl::FixStr<32> name;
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
      page = ui::UIObjectAcc(acc.unknown10, "LAY_status_b");
      if (page.isValid()) {
        {
          static const char *const names[] = {
              "TXT_status_text@06", "TXT_status_text@07", "TXT_status_text@08", "TXT_status_text@09", "TXT_status_text@10", "TXT_status_kizuna_num", "TXT_status_kizuna_max"};
          static const u32 types[] = {2, 1, 0, 0x14, 0x13, 0x1f, 0x20};
          for (u32 i = 0; i < 7; i++) {
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(names[i]), types[i], first, true);
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@01"));
        }
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_status_a");
      if (page.isValid()) {
        {
          static const char *const names[] = {"TXT_status_text@01", "TXT_status_text@02", "TXT_status_text@03", "TXT_status_text@04", "TXT_status_text@05"};
          static const u32 types[] = {0xd, 0xe, 0xf, 0x10, 0x11};
          for (u32 i = 0; i < 5; i++) {
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(names[i]), types[i], first, true);
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@02"));
        }
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_blade");
      if (page.isValid()) {
        for (u32 i = 1; i != 4; i++) {
          int slot = i - 1;
          name.format("IMG_blade_face@%02d", i);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.c_str()), 3, first, slot, true);
          if (adapter != nullptr) {
            name.format("LAY_blade@%02d", i);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("TXT_blade_role@%02d", i);
          GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.c_str()), 0x41, first, slot, true);
          name.format("TXT_blade_affinity@%02d", i);
          GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.c_str()), 0x4d, first, slot, true);
        }
        GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_blade_class_index"), 0x24, first, true);
        for (u32 i = 0; i < 4; i++) {
          name.format("TXT_blade_class_buff@%02d", i + 1);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 0x25, first, true);
          if (adapter != nullptr) {
            adapter->unknown80 = i;
            name.format("LAY_blade_class@%02d", i + 1);
            adapter->unknown24 = acc.searchChild(name.c_str());
          }
          name.format("TXT_blade_class_buff_ratio@%02d", i + 1);
          GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 0x26, first, true);
        }
        unknown28.unknown38->addObject(page.unknown10);
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@03"));
        }
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_arts");
      if (page.isValid()) {
        for (u32 i = 1; i != 4; i++) {
          u32 slot = i - 1;
          name.format("TXT_arts_name@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 0, first, slot, true);
          name.format("TXT_arts_lv@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 8, first, slot, true);
          name.format("TXT_arts_info@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 1, first, slot, true);
          name.format("IMG_arts_icon_type@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 2, first, slot, true);
          name.format("IMG_arts_icon_react@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 4, first, slot, true);
          name.format("IMG_arts_icon_enhance@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 3, first, slot, true);
          name.format("IMG_arts_icon_range@%02d", i);
          GfMenuArtsAdapter::createFromReferenceDriverSlot(acc.searchChild(name.c_str()), 5, first, slot, true);
        }
        unknown28.unknown38->addObject(page.unknown10);
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@04"));
        }
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_equip");
      if (page.isValid()) {
        mm::mtl::IntrusivePtr<IGfMenuReferenceItem> reference(unknown175(unknown28.m_createParam.unknown04, 0));
        GfMenuItemAdapter::createFromReference(acc.searchChild("TXT_equip_name"), 0, reference, true);
        GfMenuItemAdapter::createFromReference(acc.searchChild("TXT_equip_info"), 9, reference, true);
        unknown28.unknown38->addObject(page.unknown10);
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@05"));
        }
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_idea");
      if (page.isValid()) {
        {
          ui::UICtrlRadarGraph::Setting graphSetting = {};
          unknown28.unknown50 = ui::UICtrlRadarGraph::create(acc.searchChild("POL_idea"), graphSetting);
        }
        for (u32 i = 0; i != 4; i++) {
          name.format("TXT_idea_lv@%02d", i + 1);
          GfMenuCharDataAdapter *adapter = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 0x22, first, true);
          if (adapter != nullptr) {
            adapter->unknown79 = param->unknown12;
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
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@06"));
        }
      }
      page = ui::UIObjectAcc(acc.unknown10, "LAY_favorite");
      if (page.isValid()) {
        for (u32 i = 0; i != 4; i++) {
          name.format("TXT_favorite_name@%02d", i + 1);
          u32 object = acc.searchChild(name.c_str());
          GfMenuCharDataAdapter *adapter;
          if (i < 2) {
            adapter = GfMenuCharDataAdapter::createFromReferenceDriver(object, 9, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i;
            }
          } else {
            adapter = GfMenuCharDataAdapter::createFromReferenceDriver(object, 0xb, first, true);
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
            adapter = GfMenuCharDataAdapter::createFromReferenceDriver(object, 10, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i;
            }
          } else {
            adapter = GfMenuCharDataAdapter::createFromReferenceDriver(object, 0xc, first, true);
            if (adapter != nullptr) {
              adapter->unknown80 = i - 2;
            }
          }
        }
        unknown28.unknown38->addObject(page.unknown10);
        if (!unknown28.m_createParam.unknown10) {
          unknown28.unknown40->addObject(acc.searchChild("LAY_index@07"));
        }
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
    if (!acc.isDisp()) {
      acc.setDisp(true);
      break;
    }
    if (unknown28.unknown38->getSize() < 2) {
      break;
    }
    if (!unknown003(unknown28, unknown28.unknown28->unknown0c + 1)) {
      ui::EventData closeEvent;
      closeEvent.unknown00 = GfMenuTypes::unknown003_34;
      GfMenuObject::sendEvent(acc.unknown10, closeEvent, 0.0f);
    }
    break;
  case 0x103:
    if (unknown28.unknown38->getSize() == 1) {
      break;
    }
    if (!acc.isDisp()) {
      acc.setDisp(true);
      break;
    }
    if (!unknown003(unknown28, unknown28.unknown28->unknown0c - 1)) {
      ui::EventData closeEvent;
      closeEvent.unknown00 = GfMenuTypes::unknown003_34;
      GfMenuObject::sendEvent(acc.unknown10, closeEvent, 0.0f);
    }
    break;
  case 0x104:
    acc.setDisp(event.unknown08 == 1);
    break;
  case 3:
    switch (event.unknown08) {
    case 0:
      return;
    case 2:
      unknown003(unknown28, 0);
      break;
    case 3:
      acc.setTerm();
      break;
    }
    // fall through
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred role: shows the page, hides the previous one and returns whether it changed; original name unknown.
static bool unknown003(GfMenuObjDrDetail::unknown001 &pages, s16 page) {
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
    if (!pages.m_createParam.unknown10) {
      ui::UIObjectAcc(pages.unknown40->getObject(pages.unknown28->unknown0c)).setDisp(false);
    }
  }
  ui::UIObjectAcc current(pages.unknown38->getObject(page));
  if (!current.isValid()) {
    return false;
  }
  current.setDisp(true);
  if (!pages.m_createParam.unknown10) {
    ui::UIObjectAcc(pages.unknown40->getObject(page)).setDisp(true);
  }
  pages.unknown38->setIndex(page);
  pages.unknown40->setIndex(page);
  pages.unknown28->unknown0c = page;
  return true;
}

GfMenuObjDrDetail::GfMenuObjDrDetail(u32 handle) : GfMenuObject(handle) {}

GfMenuObjDrDetail::~GfMenuObjDrDetail() { ; }

void GfMenuObjDrDetail::create(GfMenuCallContext *context, const CreateParam &param, bool isOpen) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc main(getAttachedObject(CALL_UNKNOWN_81));
    if (main.isValid() && param.unknown00 != 0 && param.unknown08.width != 0 && param.unknown08.height != 0) {
      u32 object;
      if (param.unknown14 == 0) {
        object = main.duplicateChild("LAY_dr_detail");
      } else {
        ui::UIObjectAcc detail(main.unknown10, "LAY_dr_detail");
        object = detail.duplicate(param.unknown14);
      }
      if (object != 0) {
// __LINE__ must be 120 as in the original file: it is the line argument of operator new.
#line 120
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
          for (u32 i = 0; i < 7; i++) {
            if ((param.unknown00 & (1 << i)) != 0) {
              if (!param.unknown10) {
                name.format("LAY_index@%02d", i + 1);
                ui::UIObjectAcc(main.unknown10, name.c_str()).duplicate(object);
              }
              ui::UIObjectAcc(main.unknown10, unknown002[i]).duplicate(object);
              count++;
            }
          }
        }
        if (count > 1) {
          ui::UIObjectAcc(main.unknown10, "LAY_page").duplicate(object);
        }
        ui::EventData event;
// __LINE__ must be 157 as in the original file: it is the line argument of operator new.
#line 157
        CreateParam *copy = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CreateParam();
        *copy = param;
        event.unknown00 = GfMenuTypes::unknown003_257;
        event.unknown08_ptr = copy;
        event.unknown10 = count;
        sendEvent(object, event, 0.0f);
        startCallContext(context, CALL_UNKNOWN_81, object);
        if (isOpen) {
          open(context);
        }
      }
    }
  }
}

void GfMenuObjDrDetail::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
    attachExternalCall(CALL_UNKNOWN_81, main.unknown10);
    GfMenuObject::initialize();
  }
}

void GfMenuObjDrDetail::finalize() { GfMenuObject::finalize(); }

void GfMenuObjDrDetail::update() { GfMenuObject::update(); }

void GfMenuObjDrDetail::open(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_81)) {
    ui::EventData event;
    event.unknown00 = 0x21;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjDrDetail::close(GfMenuCallContext *context, bool flag) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_81)) {
    ui::EventData event;
    event.unknown00 = 0x22;
    event.unknown08 = flag;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjDrDetail::nextPage(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_81)) {
    ui::EventData event;
    event.unknown00 = 0x102;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjDrDetail::prevPage(GfMenuCallContext *context) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_81)) {
    ui::EventData event;
    event.unknown00 = 0x103;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjDrDetail::disp(GfMenuCallContext *context, bool flag) {
  if (context != nullptr && GfMenuObjUtil::checkCCNext(context, CALL_UNKNOWN_81)) {
    ui::EventData event;
    event.unknown00 = 0x104;
    event.unknown08 = flag;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

} // namespace gf
