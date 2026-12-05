#include "gf/menu/object/gf_menu_obj_cylinderselect.h"

#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_item.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/list/gf_menu_sort_type.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/util/gf_item_util.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x46;
// Inferred role: active adapter category; original name unknown.
constexpr u32 unknown002 = 2;
// Inferred role: common text window opened when the list is empty; original name unknown.
constexpr u32 unknown003 = 0x47;

GfMenuObjCylinderSelect::GfMenuObjCylinderSelect(u32 handle) : GfMenuObject(handle), m_menuItemList(nullptr), unknown30(nullptr), unknown38(nullptr), m_menuCallContext(nullptr) {
  m_menuCallContext = GfMenuCallContext::create();
}

GfMenuObjCylinderSelect::~GfMenuObjCylinderSelect() {
  mm::mtl::safeRelease(m_menuCallContext);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(m_menuItemList);
}

// Game 0x7100442568, 211 instructions. The registration of the listener is the shared unknown172 (unknown173, which takes the handle by value, gives 212 instructions, measured).
void GfMenuObjCylinderSelect::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  mm::mtl::FixStr<32> name;
  m_menuItemList = GfMenuItemList::create();
  {
    // The game shares one stack slot (sp + 8) between the create parameter, the cursor setting and the item accessor of the loop.
    ui::UISelectObjList::CreateParam createParam;
    createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown30 = ui::UISelectObjList::create(createParam);
  }
  unknown30->pickupObject(main.unknown10, "LAY_item_base@%02d", 1);
  {
    ui::UICtrlCursorSelect::CursorSetting setting;
    setting.setType(0);
    setting.unknown18 = 0;
    unknown38 = ui::UICtrlCursorSelect::create(main.searchChild("IMG_item_cursor"), setting, unknown30);
  }
  GfMenuAdapterManager::beginCategory(unknown002);
  for (u32 i = 0; i < unknown30->getSize(); i++) {
    name.format("LAY_item@%02d", i + 1);
    ui::UIObjectAcc item(main.unknown10, name.c_str());
    if (item.isValid()) {
      name.format("TXT_item_name@%02d", i + 1);
      GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, m_menuItemList, i, false);
      adapter->unknown24 = item.unknown10;
      name.format("IMG_item_rarelity@%02d", i + 1);
      GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 7, m_menuItemList, i, false);
      name.format("TXT_item_num@%02d", i + 1);
      GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, m_menuItemList, i, true);
      name.format("TXT_item_max@%02d", i + 1);
      GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 4, m_menuItemList, i, false);
    }
  }
  GfMenuObjUtil::createVScrollBarPlugin(main.searchChild("IMG_item_scroll_point"), m_menuItemList, "IMG_item_scroll_base", true);
  GfMenuItemAdapter::createFromList(main.searchChild("TXT_info"), 9, m_menuItemList, -1, false);
  GfMenuAdapterManager::endCategory();
// __LINE__ must be 160 as in the original file: it is the line argument of operator new.
#line 160
  MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  unknown172(main, listener);
  attachExternalCall(unknown001, main.unknown10);
  main.setSuspend(true);
  GfMenuObject::initialize();
}

void GfMenuObjCylinderSelect::finalize() { GfMenuObject::finalize(); }

void GfMenuObjCylinderSelect::update() { GfMenuObject::update(); }

void GfMenuObjCylinderSelect::open(GfMenuCallContext *context, u32 cylinder) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCStart(context)) {
    ui::EventData event;
    event.unknown08 = cylinder;
    event.unknown0c = 0;
    event.unknown00 = GfMenuTypes::unknown003_33;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
    GfMenuObject::startCallContext(context, unknown001, acc.unknown10);
    acc.setSuspend(false);
    GfMenuAdapterManager::addActiveCategory(unknown002);
  }
}

void GfMenuObjCylinderSelect::close(GfMenuCallContext *context) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (!GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_34;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
    GfMenuAdapterManager::delActiveCategory(unknown002);
  }
}

void GfMenuObjCylinderSelect::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    acc.setDisp(false);
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjCylinderSelect->m_menuItemList);
      GfMenuObject::enableInput(acc.unknown10);
    } else if (event.unknown08 == 2) {
      GfMenuObject::termCallContext(acc.unknown10);
      acc.setSuspend(true);
    }
    return;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      m_menuObjCylinderSelect->m_menuItemList->setIndex(index);
      m_menuObjCylinderSelect->unknown30->setIndex(index);
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
      m_menuObjCylinderSelect->unknown38->setDisp(true);
    }
    return;
  }
  case 8: {
    if (event.unknown0c == 1) {
      GfMenuObject::addResultCallContext(acc.unknown10, m_menuObjCylinderSelect->m_menuItemList->getContents(m_menuObjCylinderSelect->m_menuItemList->getIndex(false)).unknown04, 0);
      GfMenuObjUtil::playSECommonDecide();
    } else if (event.unknown0c == 2) {
      GfMenuObject::addResultCallContext(acc.unknown10, 0, 1);
      GfMenuObjUtil::playSECommonCancel();
    } else {
      return;
    }
    GfMenuObjUtil::PresetCtrlParam param;
    param.unknown04 = 1;
    param.unknown00 = 6;
    param.unknown10 = 2;
    GfMenuObjUtil::startPresetCtrl(acc.unknown10, param);
    GfMenuObject::disableInput(acc.unknown10);
    return;
  }
  case GfMenuTypes::unknown003_33: {
    u32 item = event.unknown08;
    GfMenuItemList::ItemBoxSetup setup;
    GfDataBdat::getFP(BDAT_ITM_SALVAGE_LIST);
    setup.m_setupParam.unknown08 = 10;
    setup.m_setupParam.unknown10 = true;
    setup.unknown14 = ItemType::ITEM_TYPE_UNKNOWN_5;
    m_menuObjCylinderSelect->m_menuItemList->setupFromBox(setup);
    if (m_menuObjCylinderSelect->m_menuItemList->getSize() == 0) {
      m_menuObjCylinderSelect->m_menuCallContext->reset();
      GfMenuObjCommonText::open(m_menuObjCylinderSelect->m_menuCallContext, unknown003, 0);
      GfMenuObject::setCallContextEventHandler(m_menuObjCylinderSelect->m_menuCallContext, acc.unknown10);
    } else {
      u32 i = 0;
      while (i < m_menuObjCylinderSelect->m_menuItemList->getSize()) {
        MenuItemInfo info = m_menuObjCylinderSelect->m_menuItemList->getContents(i);
        ItemProperty property;
        GfItemUtil::getProperty(property, info.unknown04, 0);
        if (property.unknown00.test(ItemProperty::FLAG_UNKNOWN_4) && info.unknown04 != item) {
          m_menuObjCylinderSelect->m_menuItemList->decItem(info, false);
        } else {
          i++;
        }
      }
      m_menuObjCylinderSelect->m_menuItemList->sort(unknown093_13, true);
      GfMenuObjUtil::unknown002(acc.unknown10);
    }
    m_menuObjCylinderSelect->unknown38->setDisp(false);
    break;
  }
  case 0x42:
    GfMenuObject::addResultCallContext(acc.unknown10, 0, 1);
    GfMenuObject::termCallContext(acc.unknown10);
    acc.setSuspend(true);
    return;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

} // namespace gf
