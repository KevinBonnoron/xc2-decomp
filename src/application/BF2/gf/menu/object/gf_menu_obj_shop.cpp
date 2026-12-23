#include "gf/menu/object/gf_menu_obj_shop.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_item_handle.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/gf_game_util_shop.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_task.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/game/sequential_play/gf_sequential_play.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_exc_task_adapter.h"
#include "gf/menu/adapter/gf_menu_game_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/adapter/gf_menu_reference_adapter.h"
#include "gf/menu/adapter/gf_menu_shop_adapter.h"
#include "gf/menu/adapter/gf_menu_zone_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_fade.h"
#include "gf/menu/gf_menu_flag.h"
#include "gf/menu/gf_menu_item_util.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_reference_number.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_id_list.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/object/gf_menu_obj_bl_weapon2.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_sort.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gf/util/gf_item_util.h"
#include "gf/util/gf_shop_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x77;
// Inferred role: active adapter category; original name unknown.
constexpr u32 unknown002 = 1;
// Inferred role: common window shown for orb error 1; original name unknown.
constexpr u16 unknown003 = 0xaf;
// Inferred role: common window shown for orb error 2; original name unknown.
constexpr u16 unknown004 = 0xb0;
// Inferred role: pause bits requested while sleeping at the inn; original name unknown.
constexpr u32 unknown005 = 0x59;
// Inferred role: achievement statistics id counting inn stays; original name unknown.
constexpr u32 unknown006 = 0x23;
// Inferred role: common window asking to create the selected orb; original name unknown.
constexpr u16 unknown007 = 0xa3;
// Inferred role: item type of each sell filter, 0 for every type; original name unknown.
static const ItemType::Type unknown008[13] = {
    ItemType::ITEM_TYPE_UNKNOWN_0,
    ItemType::ITEM_TYPE_UNKNOWN_12,
    ItemType::ITEM_TYPE_UNKNOWN_7,
    ItemType::ITEM_TYPE_UNKNOWN_11,
    ItemType::ITEM_TYPE_UNKNOWN_10,
    ItemType::ITEM_TYPE_UNKNOWN_14,
    ItemType::ITEM_TYPE_UNKNOWN_9,
    ItemType::ITEM_TYPE_UNKNOWN_3,
    ItemType::ITEM_TYPE_UNKNOWN_2,
    ItemType::ITEM_TYPE_UNKNOWN_1,
    ItemType::ITEM_TYPE_UNKNOWN_6,
    ItemType::ITEM_TYPE_UNKNOWN_5,
    ItemType::ITEM_TYPE_UNKNOWN_8,
};
// Inferred role: sort category of each sell filter; original name unknown.
static const u32 unknown010[13] = {11, 3, 4, 5, 6, 7, 8, 9, 2, 10, 11, 12, 13};

GfMenuObjShop::GfMenuObjShop(u32 handle)
    : GfMenuObject(handle), unknown24(0), unknown34(0), unknown38(0), unknown40(nullptr), unknown48(nullptr), unknown50(nullptr), unknown58(false), unknown59(false), unknown60(), unknownc0(0),
      unknownc8(nullptr), unknownd0(0), unknownd8(nullptr), unknowne0(nullptr), unknowne8(nullptr), m_recipeInfo(), unknown130(), unknown148(0), unknown14c(0), unknown168(), unknown238(),
      unknown248(this), unknown4dc(false), unknown4f0(nullptr), unknown504(-1), m_questTaskParam(QuestID(), 0, 0, TASK_STATE_UNKNOWN_0), unknown568(0), unknown570(nullptr), unknown578(nullptr) {
  unknown130.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  for (u32 i = 0; i < 8; i++) {
    unknown508[i] = nullptr;
  }
  unknown578 = GfMenuCallContext::create();
}

GfMenuObjShop::~GfMenuObjShop() {
  unknown238 = nullptr;
  for (u32 i = 0; i < 26; i++) {
    unknown168[i] = nullptr;
  }
  mm::mtl::safeRelease(m_menuIDList);
  mm::mtl::safeRelease(unknown158);
  mm::mtl::safeRelease(unknown160);
  mm::mtl::safeRelease(unknownf0);
  mm::mtl::safeRelease(unknowne8);
  mm::mtl::safeRelease(unknowne0);
  mm::mtl::safeRelease(unknownd8);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(unknownc8);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown50);
  mm::mtl::safeRelease(unknown4e8);
  mm::mtl::safeRelease(unknown4f0);
  for (u32 i = 0; i < 8; i++) {
    mm::mtl::safeRelease(unknown508[i]);
  }
  mm::mtl::safeRelease(unknown570);
  mm::mtl::safeRelease(unknown578);
}

void GfMenuObjShop::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
    mm::mtl::FixStr<32> name;
    attachExternalCall(unknown001, main.unknown10);
    main.setSuspend(true);
// __LINE__ must be 254 as in the original file: it is the line argument of operator new.
#line 254
    MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
    mainListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.unknown10, mainListener);
    if (mainListener != nullptr) {
      mainListener->release();
    }
// __LINE__ must be 257 as in the original file: it is the line argument of operator new.
#line 257
    SubListener *storeSubListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SubListener(this);
    storeSubListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_store"), storeSubListener);
    if (storeSubListener != nullptr) {
      storeSubListener->release();
    }
// __LINE__ must be 258 as in the original file: it is the line argument of operator new.
#line 258
    SubListener *innSubListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SubListener(this);
    innSubListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_inn"), innSubListener);
    if (innSubListener != nullptr) {
      innSubListener->release();
    }
// __LINE__ must be 259 as in the original file: it is the line argument of operator new.
#line 259
    SubListener *orbSubListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SubListener(this);
    orbSubListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_orb"), orbSubListener);
    if (orbSubListener != nullptr) {
      orbSubListener->release();
    }
// __LINE__ must be 260 as in the original file: it is the line argument of operator new.
#line 260
    SubListener *exchangeSubListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SubListener(this);
    exchangeSubListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_exchange"), exchangeSubListener);
    if (exchangeSubListener != nullptr) {
      exchangeSubListener->release();
    }
    for (u32 i = 0; i < 26; i++) {
      unknown168[i] = gf::unknown160();
    }
    unknown238 = GfMenuReferenceItem::unknown001();
    GfMenuAdapterManager::beginCategory(unknown002);
    {
      ui::UIObjectAcc common(main.unknown10, "LAY_common");
// __LINE__ must be 279 as in the original file: it is the line argument of operator new.
#line 279
      CommonListener *commonListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CommonListener(this);
      commonListener->addRef();
      ui::UIEventManager::get()->registObjectListener(common.unknown10, commonListener);
      if (commonListener != nullptr) {
        commonListener->release();
      }
      GfMenuShopAdapter::createFromReference(common.searchChild("TXT_shop_name"), 0, unknown168[0], false);
      GfMenuShopAdapter::createFromReference(common.searchChild("TXT_shop_name_quest"), 0, unknown168[0], false);
      GfMenuShopAdapter::createFromReference(common.searchChild("TXT_index"), 1, unknown168[0], false);
      GfMenuShopAdapter::createFromReference(common.searchChild("IMG_index_icon"), 2, unknown168[0], false);
      GfMenuShopAdapter::createFromReference(common.searchChild("IMG_index_category"), 3, unknown168[0], false);
      GfMenuGameAdapter::create(common.searchChild("TXT_index_money"), 1, true);
      GfMenuZoneAdapter::createFromReference(common.searchChild("TXT_location_name"), 0, unknown168[1], true);
      GfMenuZoneAdapter::createFromReference(common.searchChild("IMG_location_icon"), 2, unknown168[1], true);
      GfMenuZoneAdapter::createFromReference(common.searchChild("IMG_location_lv_icon"), 3, unknown168[1], true);
    }
    {
      // Braced scope (ruling 3 of 2026-11-13): the game keeps this parameter at frame offset x29-168, the slot it later
      // reuses for the UIObjectAcc of the store layer, so its lifetime ends before that object. The game zeroes the slot
      // (stur xzr, [x29, #-168] at 0x71004cafac, before the getAllocator call) and then stores the allocator over it: the
      // `= {}` is written (P3 of 2026-11-14), without it the function has one instruction less.
      ui::UISelectObjList::CreateParam createParam = {};
      createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
      unknown48 = GfMenuItemList::create();
      unknowne8 = GfMenuItemList::create();
      unknownf0 = GfMenuItemList::create();
      unknown158 = GfMenuItemList::create();
      unknown160 = GfMenuItemList::create();
      m_menuIDList = GfMenuIDList::create();
      unknown40 = ui::UISelectObjList::create(createParam);
      unknown50 = ui::UISelectObjList::create(createParam);
      unknownd8 = ui::UISelectObjList::create(createParam);
      unknown4e8 = ui::UISelectObjList::create(createParam);
    }
    {
      ui::UIObjectAcc store(main.searchChild("LAY_store"));
      GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(store.searchChild("TXT_store_item_info_nrm"), 9, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown24 = store.searchChild("LAY_store_item_info_nrm2");
      }
      adapter = GfMenuItemAdapter::createFromList(store.searchChild("TXT_sell_item_info_nrm"), 9, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown24 = store.searchChild("LAY_store_sell_info_txt");
      }
      unknown50->pickupObject(store.unknown10, "LAY_store_item@%02d", 1);
      for (u32 i = 0; i < unknown50->getSize(); i++) {
        ui::UIObjectAcc item(unknown50->getObject(i));
        name.format("IMG_store_item_icon@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 2, unknown48, i, false);
        name.format("TXT_store_item_name@%02d", i + 1);
        adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, unknown48, i, false);
        if (adapter != nullptr) {
          name.format("LAY_store_item_contents@%02d", i + 1);
          adapter->unknown24 = item.searchChild(name.c_str());
        }
        name.format("IMG_store_item_rare@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 7, unknown48, i, false);
        name.format("TXT_store_item_price@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 5, unknown48, i, true);
        name.format("TXT_store_item_num@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknown48, i, true);
        name.format("TXT_store_item_max@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 4, unknown48, i, true);
      }
      unknown50->clear();
      unknown50->pickupObject(store.unknown10, "LAY_store_sell_item@%02d", 1);
      for (u32 i = 0; i < unknown50->getSize(); i++) {
        ui::UIObjectAcc item(unknown50->getObject(i));
        name.format("IMG_sell_item_icon@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 2, unknown48, i, false);
        name.format("TXT_sell_item_name@%02d", i + 1);
        adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, unknown48, i, false);
        if (adapter != nullptr) {
          name.format("LAY_store_sell_item_contents@%02d", i + 1);
          adapter->unknown24 = item.searchChild(name.c_str());
        }
        name.format("IMG_sell_item_rare@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 7, unknown48, i, false);
        name.format("TXT_sell_item_price@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 6, unknown48, i, true);
        name.format("TXT_sell_item_num@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknown48, i, true);
        name.format("TXT_sell_item_max@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 4, unknown48, i, true);
      }
      unknown50->clear();
      GfMenuObjUtil::createVScrollBarPlugin(main.searchChild("IMG_store_scroll_bar"), unknown48, "IMG_store_scroll_base", true);
      GfMenuObjUtil::createVScrollBarPlugin(main.searchChild("IMG_store_sell_scroll_bar"), unknown48, "IMG_store_sell_scroll_base", true);
      name.format("TXT_store_sell_getarea@%02d", 1);
      adapter = GfMenuItemAdapter::createFromList(main.searchChild(name.c_str()), 0xb, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown24 = main.searchChild("LAY_store_sell_getinfo");
      }
      adapter->unknown70 = 0;
      name.format("TXT_store_sell_getarea@%02d", 2);
      adapter = GfMenuItemAdapter::createFromList(main.searchChild(name.c_str()), 0xb, unknown48, -1, false);
      adapter->unknown70 = 1;
      name.format("TXT_store_item_info_fav_eff@%02d", 1);
      adapter = GfMenuItemAdapter::createFromList(store.searchChild(name.c_str()), 0xe, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown70 = 0;
      }
      name.format("TXT_sell_item_info_fav_eff@%02d", 1);
      adapter = GfMenuItemAdapter::createFromList(store.searchChild(name.c_str()), 0xe, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown70 = 0;
      }
      name.format("TXT_store_item_info_fav_eff@%02d", 2);
      adapter = GfMenuItemAdapter::createFromList(store.searchChild(name.c_str()), 0xe, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown70 = 1;
      }
      name.format("TXT_sell_item_info_fav_eff@%02d", 2);
      adapter = GfMenuItemAdapter::createFromList(store.searchChild(name.c_str()), 0xe, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown70 = 1;
      }
      name.format("TXT_store_item_info_fav_eff@%02d", 3);
      adapter = GfMenuItemAdapter::createFromList(store.searchChild(name.c_str()), 0xe, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown70 = 2;
      }
      name.format("TXT_sell_item_info_fav_eff@%02d", 3);
      adapter = GfMenuItemAdapter::createFromList(store.searchChild(name.c_str()), 0xe, unknown48, -1, false);
      if (adapter != nullptr) {
        adapter->unknown70 = 2;
      }
      GfMenuItemAdapter::createFromList(store.searchChild("TXT_store_item_info_fav_time"), 0xd, unknown48, -1, false);
      GfMenuItemAdapter::createFromList(store.searchChild("TXT_sell_item_info_fav_time"), 0xd, unknown48, -1, false);
// __LINE__ must be 507 as in the original file: it is the line argument of operator new.
#line 507
      StoreActListener *actListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) StoreActListener(this);
      actListener->addRef();
      ui::UIEventManager::get()->registObjectListener(store.searchChild("LAY_store_action"), actListener);
      if (actListener != nullptr) {
        actListener->release();
      }
// __LINE__ must be 508 as in the original file: it is the line argument of operator new.
#line 508
      StoreListListener *listListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) StoreListListener(this);
      listListener->addRef();
      ui::UIEventManager::get()->registObjectListener(store.searchChild("LAY_store_list"), listListener);
      if (listListener != nullptr) {
        listListener->release();
      }
// __LINE__ must be 509 as in the original file: it is the line argument of operator new.
#line 509
      SellListListener *sellListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SellListListener(this);
      sellListListener->addRef();
      ui::UIEventManager::get()->registObjectListener(store.searchChild("LAY_store_sell"), sellListListener);
      if (sellListListener != nullptr) {
        sellListListener->release();
      }
// __LINE__ must be 510 as in the original file: it is the line argument of operator new.
#line 510
      SellFilterListener *sellFilterListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SellFilterListener(this);
      sellFilterListener->addRef();
      ui::UIEventManager::get()->registObjectListener(store.searchChild("LAY_store_sell_filter"), sellFilterListener);
      if (sellFilterListener != nullptr) {
        sellFilterListener->release();
      }
    }
    {
      ui::UIObjectAcc inn(main.searchChild("LAY_inn"));
// __LINE__ must be 520 as in the original file: it is the line argument of operator new.
#line 520
      InnActListener *innActListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) InnActListener(this);
      innActListener->addRef();
      ui::UIEventManager::get()->registObjectListener(inn.searchChild("LAY_inn_action"), innActListener);
      if (innActListener != nullptr) {
        innActListener->release();
      }
      GfMenuReferenceAdapter::create(inn.searchChild("TXT_inn_action_money@01"), unknown168[3], true);
      GfMenuReferenceAdapter::create(inn.searchChild("TXT_inn_action_money@02"), unknown168[4], true);
      GfMenuObjUtil::createSyncPlugin(inn.searchSibiling("IMG_inn_action_cursor_base"), inn.searchSibiling("LAY_inn_action_cursor"), 0x22);
      GfMenuObjUtil::FitOption option;
      option.unknown00 = true;
      option.unknown01 = true;
      GfMenuObjUtil::createFitPlugin(inn.searchChild("IMG_inn_bg"), inn.searchChild("LAY_inn_action"), 0, 0, option);
    }
    {
      ui::UIObjectAcc orb(main.searchChild("LAY_orb"));
      unknown50->pickupObject(orb.unknown10, "LAY_orb_item@%02d", 1);
      for (u32 i = 0; i < unknown50->getSize(); i++) {
        ui::UIObjectAcc item(unknown50->getObject(i));
        name.format("TXT_orb_item_name@%02d", i + 1);
        GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, unknowne8, i, false);
        if (adapter != nullptr) {
          name.format("LAY_orb_item_contents@%02d", i + 1);
          adapter->unknown24 = item.searchChild(name.c_str());
        }
        name.format("IMG_orb_item_icon@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 2, unknowne8, i, false);
        name.format("IMG_orb_item_rare@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 7, unknowne8, i, false);
        name.format("TXT_orb_item_num@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknowne8, i, false);
        name.format("TXT_orb_item_max@%02d", i + 1);
        GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 4, unknowne8, i, false);
      }
      GfMenuObjUtil::createVScrollBarPlugin(orb.searchChild("IMG_orb_item_scroll_bar"), unknowne8, "IMG_orb_item_scroll_base", true);
      unknown50->clear();
      {
        ui::UIObjectAcc itemList(orb.unknown10, "LAY_orb_item_list");
        GfMenuItemAdapter::createFromList(itemList.searchChild("TXT_orb_item_info"), 9, unknowne8, -1, false);
      }
      {
        ui::UIObjectAcc recipe(orb.unknown10, "LAY_orb_rcp");
        unknown50->pickupObject(recipe.unknown10, "LAY_orb_rcp_item@%02d", 1);
        for (u32 i = 0; i < unknown50->getSize(); i++) {
          ui::UIObjectAcc item(unknown50->getObject(i));
          name.format("TXT_orb_rcp_item_name@%02d", i + 1);
          GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, unknownf0, i, false);
          if (adapter != nullptr) {
            name.format("LAY_orb_rcp_item_contents@%02d", i + 1);
            adapter->unknown24 = item.searchChild(name.c_str());
          }
          name.format("IMG_orb_rcp_item_icon@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 2, unknownf0, i, false);
          name.format("IMG_orb_rcp_item_rare@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 7, unknownf0, i, false);
          name.format("TXT_orb_rcp_item_set_stock@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknownf0, i, false);
          name.format("TXT_orb_rcp_item_set_num@%02d", i + 1);
          GfMenuReferenceAdapter::create(item.searchChild(name.c_str()), unknown168[i + 8], false);
          name.format("TXT_orb_rcp_item_id_num@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknownf0, i, false);
          name.format("TXT_orb_rcp_item_id_max@%02d", i + 1);
          GfMenuReferenceAdapter::create(item.searchChild(name.c_str()), unknown168[i + 8], false);
        }
        GfMenuObjUtil::createVScrollBarPlugin(orb.searchChild("IMG_orb_rcp_scroll_bar"), unknownf0, "IMG_orb_rcp_scroll_base", true);
        GfMenuReferenceAdapter::create(orb.searchChild("TXT_orb_rcp_rest_num"), unknown168[6], true);
        {
          ui::UIObjectAcc gauge(orb.unknown10, "IMG_orb_rcp_rest_gauge");
          GfMenuReferenceAdapter::create(gauge.unknown10, unknown168[6], false);
          gauge.setExtType(1);
        }
        GfMenuReferenceAdapter::create(orb.searchChild("TXT_orb_rcp_rest_max"), unknown168[7], false);
        unknown50->clear();
      }
// __LINE__ must be 666 as in the original file: it is the line argument of operator new.
#line 666
      OrbListListener *orbListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) OrbListListener(this);
      orbListListener->addRef();
      ui::UIEventManager::get()->registObjectListener(orb.searchChild("LAY_orb_item_list"), orbListListener);
      if (orbListListener != nullptr) {
        orbListListener->release();
      }
// __LINE__ must be 667 as in the original file: it is the line argument of operator new.
#line 667
      OrbRecipeListener *orbRecipeListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) OrbRecipeListener(this);
      orbRecipeListener->addRef();
      ui::UIEventManager::get()->registObjectListener(orb.searchChild("LAY_orb_rcp"), orbRecipeListener);
      if (orbRecipeListener != nullptr) {
        orbRecipeListener->release();
      }
    }
    {
      ui::UIObjectAcc exchange(main.searchChild("LAY_exchange"));
      unknown50->pickupObject(exchange.unknown10, "LAY_exc_task@%02d", 1);
      for (u32 i = 0; i < unknown50->getSize(); i++) {
        ui::UIObjectAcc item(unknown50->getObject(i));
        name.format("TXT_exc_task_name@%02d", i + 1);
        GfMenuExcTaskAdapter *adapter = GfMenuExcTaskAdapter::createFromList(item.searchChild(name.c_str()), 0, m_menuIDList, i, false);
        if (adapter != nullptr) {
          name.format("LAY_exc_task_contents@%02d", i + 1);
          adapter->unknown24 = item.searchChild(name.c_str());
        }
      }
      GfMenuObjUtil::createVScrollBarPlugin(exchange.searchChild("IMG_exc_task_scroll_bar"), m_menuIDList, "IMG_exc_task_scroll_base", true);
      unknown50->clear();
      {
        ui::UIObjectAcc objective(exchange.unknown10, "LAY_exc_objective");
        unknown50->pickupObject(objective.unknown10, "LAY_exc_obj_item@%02d", 1);
        for (u32 i = 0; i < unknown50->getSize(); i++) {
          ui::UIObjectAcc item(unknown50->getObject(i));
          name.format("TXT_exc_obj_item_name@%02d", i + 1);
          GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, unknown158, i, false);
          if (adapter != nullptr) {
            name.format("LAY_exc_obj_item_contents@%02d", i + 1);
            adapter->unknown24 = item.searchChild(name.c_str());
          }
          name.format("IMG_exc_obj_item_icon@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 2, unknown158, i, false);
          name.format("TXT_exc_obj_item_stock@%02d", i + 1);
          GfMenuReferenceAdapter::create(item.searchChild(name.c_str()), unknown168[i + 0x11], false);
          name.format("TXT_exc_obj_item_cost@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknown158, i, false);
          name.format("IMG_exc_obj_item_rare@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 7, unknown158, i, false);
        }
        unknown50->clear();
      }
      {
        ui::UIObjectAcc reward(exchange.unknown10, "LAY_exc_reward");
        unknown168[23]->unknown162(0);
        unknown168[23]->unknown165(0);
        unknown168[23]->unknown166(999999999);
        GfMenuReferenceAdapter::create(reward.searchChild("TXT_exc_reward_money_num"), unknown168[23], false);
        unknown50->pickupObject(reward.unknown10, "LAY_exc_reward_item@%02d", 1);
        for (u32 i = 0; i < unknown50->getSize(); i++) {
          ui::UIObjectAcc item(unknown50->getObject(i));
          name.format("TXT_exc_reward_item_name@%02d", i + 1);
          // The game loads the item handle after createFromList (0x71004ccfe0: ldr w8, [sp, #152]; str w8, [x0, #36]); the single-use local gives that order (P2).
          GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 0, unknown160, i, false);
          adapter->unknown24 = item.unknown10;
          name.format("TXT_exc_reward_item_num@%02d", i + 1);
          GfMenuItemAdapter::createFromList(item.searchChild(name.c_str()), 3, unknown160, i, false);
        }
      }
      GfMenuReferenceAdapter::create(exchange.searchChild("TXT_exc_obj_rest_num"), unknown168[6], true);
      {
        ui::UIObjectAcc gauge(exchange.unknown10, "IMG_exc_obj_rest_gauge");
        GfMenuReferenceAdapter::create(gauge.unknown10, unknown168[6], false);
        gauge.setExtType(1);
      }
      GfMenuReferenceAdapter::create(exchange.searchChild("TXT_exc_obj_rest_max"), unknown168[7], false);
      {
        ui::UIObjectAcc questGauge(exchange.unknown10, "IMG_exc_reward_quest_gauge");
        GfMenuAdapter *adapter = GfMenuReferenceAdapter::create(questGauge.unknown10, unknown168[24], false);
        if (adapter != nullptr) {
          adapter->setNumberInterpolateMode(0.2f);
        }
        questGauge.setExtType(1);
        adapter = GfMenuReferenceAdapter::create(exchange.searchChild("TXT_exc_reward_quest_num"), unknown168[24], false);
        if (adapter != nullptr) {
          adapter->setNumberInterpolateMode(0.2f);
        }
        adapter = GfMenuReferenceAdapter::create(exchange.searchChild("TXT_exc_reward_quest_max"), unknown168[25], false);
        if (adapter != nullptr) {
          adapter->setNumberInterpolateMode(0.2f);
        }
      }
// __LINE__ must be 804 as in the original file: it is the line argument of operator new.
#line 804
      ExcTaskListListener *excTaskListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ExcTaskListListener(this);
      excTaskListListener->addRef();
      ui::UIEventManager::get()->registObjectListener(exchange.searchChild("LAY_exc_task_list"), excTaskListListener);
      if (excTaskListListener != nullptr) {
        excTaskListListener->release();
      }
    }
    {
      ui::UIObjectAcc numSelect(main.searchChild("LAY_num_select"));
      GfMenuReferenceAdapter::create(numSelect.searchChild("TXT_num_select_value"), unknown168[2], true);
      GfMenuReferenceAdapter::create(numSelect.searchChild("TXT_num_select_total_price"), unknown168[3], true);
// __LINE__ must be 820 as in the original file: it is the line argument of operator new.
#line 820
      NumSelectListener *numSelectListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) NumSelectListener(this);
      numSelectListener->addRef();
      ui::UIEventManager::get()->registObjectListener(numSelect.unknown10, numSelectListener);
      if (numSelectListener != nullptr) {
        numSelectListener->release();
      }
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(main.searchChild("IMG_char_bl"), 0x36, 0, false);
    GfMenuAdapterManager::endCategory();
    unknown570 = GfMenuCallContext::create();
    GfMenuObject::initialize();
  }
}

u32 GfMenuObjShop::getSellItemTypeMax() { return 0xd; }

void GfMenuObjShop::open(GfMenuCallContext *context, const OpenParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCStart(context)) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    event.unknown08_u16 = param.unknown00;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
    GfMenuObject::startCallContext(context, unknown001, acc.unknown10);
    GfMenuAdapterManager::addActiveCategory(unknown002);
  }
}

void GfMenuObjShop::close(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::UIObjectAcc acc(context->unknown14);
    if (acc.isValid()) {
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_34;
      GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
      GfMenuAdapterManager::delActiveCategory(unknown002);
    }
  }
}

void GfMenuObjShop::dispBlade(bool isDisp) { gf::unknown150(unknown001, 0x46, isDisp); }

void GfMenuObjShop::openOrbError(u32 error) {
  switch (error) {
  case 1:
    GfMenuManager::openCommonWindow(unknown003);
    break;
  case 2:
    GfMenuManager::openCommonWindow(unknown004);
    break;
  }
}

bool GfMenuObjShop::seqWaitFSClose() { return !GfMenuManager::isOpenFullScreen(); }

void GfMenuObjShop::sendEnableEvent(u32 handle) {
  if (handle == 0) {
    handle = ui::UIObjectAcc(unknown18, "LAY_main").unknown10;
  }
  ui::EventData event;
  event.unknown00 = 0x40;
  GfMenuObject::sendEvent(handle, event, 0.0f);
}

void GfMenuObjShop::sendExitEvent(u32 handle) {
  if (handle == 0) {
    handle = ui::UIObjectAcc(unknown18, "LAY_main").unknown10;
  }
  ui::EventData event;
  event.unknown00 = 0x41;
  GfMenuObject::sendEvent(handle, event, 0.0f);
}

void GfMenuObjShop::sendCloseEvent(u32 handle) {
  if (handle == 0) {
    handle = ui::UIObjectAcc(unknown18, "LAY_main").unknown10;
  }
  ui::EventData event;
  event.unknown00 = 0x22;
  GfMenuObject::sendEvent(handle, event, 0.0f);
}

void GfMenuObjShop::sendOpenEvent(u32 handle, int value) {
  if (handle == 0) {
    handle = ui::UIObjectAcc(unknown18, "LAY_main").unknown10;
  }
  ui::EventData event;
  event.unknown08 = value;
  event.unknown0c = 0;
  event.unknown00 = GfMenuTypes::unknown003_33;
  GfMenuObject::sendEvent(handle, event, 0.0f);
}

void GfMenuObjShop::sendReturnEvent(u32 handle, int value) {
  if (handle != 0) {
    ui::EventData event;
    event.unknown08 = value;
    event.unknown0c = 0;
    event.unknown00 = 0x42;
    GfMenuObject::sendEvent(handle, event, 0.0f);
  }
}

void GfMenuObjShop::addCallContextResult(u32 type, u32 value) {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  GfMenuObject::addResultCallContext(main.unknown10, type, value);
}

void GfMenuObjShop::reqRefreshItemList() { unknown59 = true; }

void GfMenuObjShop::finalize() {
  for (u32 i = 0; i < 26; i++) {
    unknown168[i] = nullptr;
  }
  GfMenuObject::finalize();
}

void GfMenuObjShop::update() {
  unknown248.unknown003();
  if (unknown59) {
    refreshItemList();
    unknown59 = false;
  }
  GfMenuObject::update();
}

bool GfMenuObjShop::seqEndDialog() {
  if (unknown4f8 != 0) {
    ui::EventData event;
    event.unknown00 = 0x42;
    GfMenuObject::sendEvent(unknown4f8, event, 0.0f);
  }
  return true;
}

bool GfMenuObjShop::seqIntervalSleep() {
  if (unknown4d8 == 0) {
    unknown4d8 = 1;
  }
  return --unknown4d8 == 0;
}

bool GfMenuObjShop::seqWaitLoadBlWeapon() {
  unknown570->reset();
  if (GfMenuObjBlWeapon2::attach(unknown570)) {
    unknown248.unknown002(&GfMenuObjShop::seqWaitEndBlWeapon);
    return true;
  }
  return false;
}

bool GfMenuObjShop::seqWaitEndBlWeapon() {
  if (!unknown570->isTerm()) {
    return false;
  }
  ui::UIObjectAcc main(unknown18, "LAY_main");
  sendEnableEvent(main.searchChild("LAY_store_action"));
  return true;
}

u32 GfMenuObjShop::getShopSubLayer(u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (unknown28) {
  case 0:
    return acc.searchChild("LAY_store");
  case 1:
    return acc.searchChild("LAY_exchange");
  case 2:
    return acc.searchChild("LAY_inn");
  case 3:
    return acc.searchChild("LAY_orb");
  }
  return 0;
}

u32 GfMenuObjShop::getShopSubActLayer(u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (unknown28) {
  case 0:
    return acc.searchChild("LAY_store_action");
  case 1:
    return acc.searchChild("LAY_exc_task_list");
  case 2:
    return acc.searchChild("LAY_inn_action");
  case 3:
    return acc.searchChild("LAY_orb_item_list");
  }
  return 0;
}

int GfMenuObjShop::getSpecialShop(u32 shop) {
  if (shop != 0) {
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SPECIAL_SHOP);
    if (bdat != nullptr) {
      u16 scenarioFlag = GfDataUtil::getScenarioFlag();
      int top = Bdat::getIdTop(bdat);
      for (int i = 0; i < Bdat::getIdCount(bdat); i++) {
        int id = top + i;
        u16 flag = Bdat::getVal(bdat, "scenario_flag", id).valueU16;
        if (flag == 0 || scenarioFlag == flag) {
          u16 shopId = Bdat::getVal(bdat, "shop_id", id).valueU16;
          if (shopId != 0 && shopId == shop) {
            return id;
          }
        }
      }
    }
  }
  return 0;
}

bool GfMenuObjShop::isShopWeapon(u32 shop) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SHOP_LIST);
  if (Bdat::getVal(bdat, "ShopType", shop).valueS8 == 0 && Bdat::getVal(bdat, "ShopIcon", shop).valueU16 == 0x1ae) {
    return true;
  }
  return false;
}

bool GfMenuObjShop::seqStartSleepFade() {
  GfSequentialPlay::pauseOn(unknown005);
  SCOM_ACHIEV_INC::addTotalCount(unknown006, 1);
  SCOM_ACHIEV_INC::create(unknown006, 1, 0);
  SCOM_FIELD_VOICE::createExitInn();
  SCOM_RANDOM_INN::setRandom();
  unknown248.unknown002(&GfMenuObjShop::seqWaitSleepFade);
  unknown248.unknown002(&GfMenuObjShop::seqIntervalSleep);
  unknown248.unknown002(&GfMenuObjShop::seqStartLevelUp);
  unknown4d8 = 0;
  unknown4dc = false;
  return true;
}

bool GfMenuObjShop::seqWaitSleepFade() {
  if (!unknown4dc) {
    GfMenuFade::setFade(2, 30, mm::Col4::black);
    unknown4dc = true;
    return false;
  }
  return !GfMenuManager::isFading();
}

void GfMenuObjShop::openNumSelect(u32 owner, u32 value, bool isFlag) {
  ui::UIObjectAcc acc(unknown18, "LAY_num_select");
  unknownd0 = owner;
  ui::EventData event(0x21);
  event.unknown08 = value;
  event.unknown0c = 0x280;
  event.unknown10 = 0x1e0;
  event.unknown14 = isFlag;
  GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
}

bool GfMenuObjShop::seqStartLevelUp() {
  if (unknown240) {
    GfGameUtilCloudSea::setInnCloudSea(static_cast<CLOUD_SEA>(GfGameUtilCloudSea::getCloudSea() == 0));
    unknown240 = false;
  }
  GfMenuManager::openFullScreen(5, true, true);
  unknown248.unknown002(&GfMenuObjShop::seqWaitFSClose);
  unknown248.unknown002(&GfMenuObjShop::seqEnd);
  return true;
}

// One loop per list, written out (ruling 8): the game has four (0x71004cd1d4); sell and store as one loop testing unknown58 inside give 486 instructions against 562.
void GfMenuObjShop::refreshItemList() {
  mm::mtl::FixStr<32> name;
  if (unknown48 == nullptr || unknown24 == 0) {
    return;
  }
  switch (unknown28) {
  case 0: {
    u32 selected = unknown48->getIndex(true);
    u32 type = unknown48->getContents(unknown48->getIndex(false)).unknown00;
    if (!unknown58) {
      for (u32 i = 0; i < unknown50->getSize(); i++) {
        ui::UIObjectAcc item(unknown50->getObject(i));
        if (item.isValid()) {
          name.format("TXT_store_item_name@%02d", i + 1);
          ui::UIObjectAcc text(unknown50->getObject(i), name.c_str());
          if (text.isValid()) {
            if (GfMenuItemUtil::canBuyItem(unknown48->getContents(unknown48->getPageIndex(i)).unknown04, unknown24)) {
              text.loadDefColor();
            } else {
              GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
            }
            name.format("IMG_store_item_select@%02d", i + 1);
            item.setDispChild(i == selected, name.c_str());
          }
        }
      }
    } else {
      for (u32 i = 0; i < unknown50->getSize(); i++) {
        ui::UIObjectAcc item(unknown50->getObject(i));
        if (item.isValid()) {
          name.format("TXT_sell_item_name@%02d", i + 1);
          ui::UIObjectAcc text(unknown50->getObject(i), name.c_str());
          if (text.isValid()) {
            const MenuItemInfo &info = unknown48->getContents(unknown48->getPageIndex(i));
            if (GfMenuItemUtil::canSellItem(info.unknown04, unknown24)) {
              text.loadDefColor();
            } else {
              GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
            }
            name.format("IMG_sell_item_select@%02d", i + 1);
            item.setDispChild(i == selected, name.c_str());
            name.format("LAY_sell_item_text_stock@%02d", i + 1);
            item.setDispChild(GfMenuItemUtil::canCountStack(info.unknown00), name.c_str());
          }
        }
      }
    }
    {
      ui::UIObjectAcc store(unknown18, "LAY_store");
      int isNormal;
      if (unknown48->getSize() != 0 && type != 0) {
        isNormal = type != ItemType::ITEM_TYPE_UNKNOWN_10;
      } else if (unknown60.size() != 0) {
        isNormal = unknown60[unknownc0] != 4;
      } else {
        isNormal = true;
      }
      store.setDispChild(isNormal, "LAY_store_item_info_nrm");
      store.setDispChild(!isNormal, "LAY_store_item_info_fav");
      store.setDispChild(isNormal, "LAY_store_sell_item_info_nrm");
      store.setDispChild(!isNormal, "LAY_store_sell_item_info_fav");
      bool isOwned = true;
      if (type == ItemType::ITEM_TYPE_UNKNOWN_14 && isNormal) {
        isOwned = GfMenuItemUtil::getItemNum(ItemType::ITEM_TYPE_UNKNOWN_14, unknown48->getContents(unknown48->getIndex(false)).unknown04) != 0;
      }
      ui::UIObjectAcc(store.searchChild("TXT_store_item_info_nrm")).setAlpha(isOwned ? 1.0f : 0.0f);
      ui::UIObjectAcc(store.searchChild("TXT_store_item_info_nrm_info")).setAlpha(isOwned ? 0.0f : 1.0f);
    }
    unknown48->updateCount();
    break;
  }
  case 3: {
    u32 selected = unknowne8->getIndex(true);
    for (u32 i = 0; i < unknown50->getSize(); i++) {
      ui::UIObjectAcc item(unknown50->getObject(i));
      if (item.isValid()) {
        name.format("TXT_orb_item_name@%02d", i + 1);
        ui::UIObjectAcc text(item.unknown10, name.c_str());
        if (text.isValid()) {
          if (GfMenuItemUtil::canCreateOrb(unknowne8->getContents(unknowne8->getPageIndex(i)).unknown04)) {
            GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
          } else {
            GfMenuObjUtil::setColDefault(text.unknown10);
          }
          name.format("IMG_orb_item_select@%02d", i + 1);
          item.setDispChild(i == selected, name.c_str());
        }
      }
    }
    break;
  }
  case 1: {
    u32 selected = m_menuIDList->getIndex(true);
    for (u32 i = 0; i < unknown50->getSize(); i++) {
      ui::UIObjectAcc item(unknown50->getObject(i));
      if (item.isValid()) {
        name.format("TXT_exc_task_name@%02d", i + 1);
        ui::UIObjectAcc text(unknown18, name.c_str());
        if (text.isValid()) {
          u32 task = m_menuIDList->getContents(m_menuIDList->getPageIndex(i)).unknown00;
          if (task != 0 && GfGameUtilShop::hasChangeItem(task) && canGetExcTaskReward(task)) {
            text.loadDefColor();
          } else {
            GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
          }
          name.format("IMG_exc_task_select@%02d", i + 1);
          item.setDispChild(i == selected, name.c_str());
        }
      }
    }
    break;
  }
  }
}

void GfMenuObjShop::refreshFilterIcon() {
  ui::UIObjectAcc filter(unknown18, "LAY_store_sell_filter");
  mm::mtl::FixStr<32> name;
  if (unknown60.size() != 0) {
    u32 i = 0;
    do {
      u32 selected = unknownc0;
      name.format("IMG_store_sell_filter_icon@%02d", i + 1);
      ui::UIObjectAcc icon(filter.searchChild(name.c_str()));
      if (i == selected) {
        icon.setMulColor("sys_select");
      } else {
        icon.loadDefColor();
      }
      i++;
    } while (i < unknown60.size());
  }
}

bool GfMenuObjShop::seqEnd() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  GfSequentialPlay::pauseOff();
  if (unknown4e0 != 0) {
    addCallContextResult(unknown4e0, unknown4e4);
  }
  GfMenuObject::termCallContext(main.unknown10);
  return true;
}

bool GfMenuObjShop::getExcTaskQuestAdditionalValue(u32 id, u32 &value) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SHOP_CHANGE_TASK);
  if (bdat != nullptr && GfMenuBdat::isValidBdatID(bdat, id)) {
    value = Bdat::getVal(bdat, "AddFlagValue", id).valueU8;
    return true;
  }
  return false;
}

void GfMenuObjShop::setupSellItemList() {
  GfMenuItemList::ItemBoxSetup setup;
  u32 filter = unknown60[unknownc0];
  setFilterIndex();
  setup.m_setupParam.unknown08 = unknown50->getSize();
  setup.m_setupParam.unknown10 = true;
  setup.unknown28 = false;
  setup.unknown29 = false;
  setup.unknown2a = true;
  setup.unknown2b = true;
  if (filter != 0) {
    setup.unknown14 = unknown008[filter];
    unknown48->setupFromBox(setup);
  } else {
    ui::UIListInfoBase::SetupParam param;
    // Assigned, not copy-constructed: the game copies the 17 data bytes (0x71004d1ac4), a copy construction 20.
    param = setup.m_setupParam;
    unknown48->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
    for (u32 i = 1; i < 13; i++) {
      setup.unknown14 = unknown008[i];
      unknown48->addListFromBox(setup);
    }
  }
}

void GfMenuObjShop::setFilterIndex() {
  u32 filter = unknown60[unknownc0];
  ui::UIObjectAcc acc(unknown18, "TXT_store_sell_index");
  if (acc.isValid()) {
    u8 *bdat = GfDataBdat::getFP(BDAT_MENU_FILTER_CATEGORY);
    ui::UIStr text(bdat, GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_MSG_ITEM_LIST_FILTER, filter + 1));
    acc.setText(text);
  }
}

bool GfMenuObjShop::seqEndRecipeIndexOpen() {
  ui::UIObjectAcc acc(unknown18, "LAY_orb_rcp");
  switch (m_recipeInfo.unknown04) {
  case 0:
    acc.setDispChild(true, "TXT_orb_rcp_type_rare_index");
    break;
  case 1:
    acc.setDispChild(true, "TXT_orb_rcp_type_cate_index");
    break;
  default:
    acc.setDispChild(false, "TXT_orb_rcp_type_rare_index");
    acc.setDispChild(false, "TXT_orb_rcp_type_cate_index");
    break;
  }
  return true;
}

void GfMenuObjShop::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case GfMenuTypes::unknown003_33: {
    m_menuObjShop->unknown24 = event.unknown08;
    m_menuObjShop->unknown34 = getSpecialShop(m_menuObjShop->unknown24);
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SHOP_LIST);
    if (bdat == nullptr) {
      return;
    }
    m_menuObjShop->unknown28 = Bdat::getVal(bdat, "ShopType", m_menuObjShop->unknown24).valueU8;
    m_menuObjShop->unknown30 = Bdat::getVal(bdat, "TableID", m_menuObjShop->unknown24).valueU16;
    m_menuObjShop->unknown2c = Bdat::getVal(bdat, "ShopIcon", m_menuObjShop->unknown24).valueU16;
    GfMenuReference::setReferenceShopID(m_menuObjShop->unknown24);
    if (m_menuObjShop->unknown28 == 1 || m_menuObjShop->unknown28 == 3) {
      GfMenuObjUtil::setChildDisp(handle, "LAY_location", false);
      GfMenuObjUtil::setChildDisp(handle, "LAY_index_money", false);
    } else {
      GfMenuObjUtil::setChildDisp(handle, "LAY_location", true);
      GfMenuObjUtil::setChildDisp(handle, "LAY_index_money", true);
    }
    m_menuObjShop->unknown4e0 = 0;
    m_menuObjShop->unknown4e4 = 0;
    acc.setDispChild(false, "TXT_common_guide");
    m_menuObjShop->unknown38 = 0;
    int isQuest = 0;
    if (m_menuObjShop->unknown28 == 2) {
      u32 price = GfGameUtilShop::getNeedMoneyForInn(m_menuObjShop->unknown24);
      if (price != 0) {
        m_menuObjShop->unknown168[3]->unknown162(price);
        m_menuObjShop->unknown168[4]->unknown162(price * 2);
        u32 money = GfDataUtil::getMoney();
        u32 need = m_menuObjShop->unknown168[3]->unknown0c;
        u32 text = acc.searchChild("TXT_inn_action@01");
        if (money < need) {
          GfMenuObjUtil::setColMulandAdd(text, "txt_disable");
        } else {
          GfMenuObjUtil::setColDefault(text);
        }
        money = GfDataUtil::getMoney();
        need = m_menuObjShop->unknown168[4]->unknown0c;
        text = acc.searchChild("TXT_inn_action@02");
        if (money < need) {
          GfMenuObjUtil::setColMulandAdd(text, "txt_disable");
        } else {
          GfMenuObjUtil::setColDefault(text);
        }
      } else {
        m_menuObjShop->unknown248.unknown005();
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqStartSleepFade);
        m_menuObjShop->unknown4e0 = 1;
        m_menuObjShop->unknown4e4 = 0;
        acc.setSuspend(false);
        break;
      }
    } else if (m_menuObjShop->unknown28 == 3) {
      GfMenuObjSort::setSortLabelText(GfMenuObjSort::getSortID(8, 0), acc.searchChild("TXT_orb_item_sort_label"));
      m_menuObjShop->unknown14c = 0;
    } else if (m_menuObjShop->unknown28 == 1) {
      ui::UIListInfoBase::SetupParam param;
      param.unknown08 = 8;
      param.unknown10 = true;
      acc.setDispChild(false, "TXT_exc_task_index");
      acc.setDispChild(false, "TXT_exc_task_index_quest");
      acc.setDispChild(false, "TXT_exc_task_index_cook");
      acc.setDispChild(false, "TXT_exc_task_index_craft");
      m_menuObjShop->m_menuIDList->setupExcTaskListFromShop(param, m_menuObjShop->unknown24);
      m_menuObjShop->m_menuIDList->setIndex(0);
      int taskType;
      if (m_menuObjShop->m_menuIDList->getSize() != 0) {
        u8 *changeBdat = GfDataBdat::getFP(BDAT_MNU_SHOP_CHANGE);
        if (changeBdat == nullptr) {
          return;
        }
        u32 purpose = Bdat::getVal(changeBdat, "LinkQuestTask", m_menuObjShop->unknown30).valueU16;
        if (purpose != 0) {
          u32 taskIndex = Bdat::getVal(changeBdat, "LinkQuestTaskID", m_menuObjShop->unknown30).valueU16;
          u8 *logBdat = nullptr;
          u32 logId = 0;
          GfQuestInfo::getTaskLog(logBdat, logId, purpose, taskIndex);
          if (logBdat != nullptr && logId != 0) {
            ui::UIObjectAcc(acc.unknown10, "TXT_exc_reward_quest_task").setText(ui::UIStr(logBdat, logId));
          }
          QuestID quest = GfQuestManager::getOrderQuestId(purpose);
          m_menuObjShop->m_questTaskParam = QuestTaskParam(quest, taskIndex, purpose, TASK_STATE_UNKNOWN_0);
          isQuest = 1;
          acc.setDispChild(true, "TXT_exc_task_index_quest");
          taskType = 1;
        }
      }
      if (!isQuest) {
        taskType = 0;
        if (m_menuObjShop->unknown2c == 0x1aa) {
          acc.setDispChild(true, "TXT_exc_task_index_cook");
          taskType = 2;
        } else if (m_menuObjShop->unknown2c == 0x1ab) {
          acc.setDispChild(true, "TXT_exc_task_index_craft");
          taskType = 3;
        } else if (m_menuObjShop->unknown2c == 0x1a4) {
          acc.setDispChild(true, "TXT_exc_task_index_quest");
          taskType = 1;
        }
      }
      m_menuObjShop->unknown168[24]->unknown10 = 0;
      m_menuObjShop->unknown168[24]->unknown14 = 999;
      m_menuObjShop->unknown168[25]->unknown10 = 0;
      m_menuObjShop->unknown168[25]->unknown14 = 999;
      m_menuObjShop->unknown568 = taskType;
      if (m_menuObjShop->unknown568 == 0) {
        acc.setDispChild(true, "TXT_exc_task_index");
      }
      m_menuObjShop->setupExcItem();
    }
    GfMenuObjOperationInfo::open(0, 0, 0, 0);
    GfMenuObjOperationInfo::setGuideDisp(false);
    m_menuObjShop->unknown168[0]->unknown162(m_menuObjShop->unknown24);
    m_menuObjShop->unknown168[1]->unknown162(GfGameManager::getMapZoneID());
    GfMenuObject::sendOpenEvent(acc.searchChild("LAY_common"), 0, 0.06666667f);
    GfMenuObject::sendOpenEvent(m_menuObjShop->getShopSubLayer(acc.unknown10), 0, 0.06666667f);
    ui::UIObjectAcc(acc.unknown10, "LAY_index_normal").setDisp(!isQuest);
    ui::UIObjectAcc(acc.unknown10, "LAY_index_quest").setDisp(isQuest);
    acc.setSuspend(false);
    break;
  }
  case GfMenuTypes::unknown003_34:
    m_menuObjShop->sendCloseEvent(acc.searchChild("LAY_common"));
    m_menuObjShop->sendCloseEvent(m_menuObjShop->getShopSubLayer(acc.unknown10));
    GfMenuObjOperationInfo::close();
    break;
  case 0x41:
    GfMenuReference::setReferenceShopID(0);
    if (m_menuObjShop->unknown4e0 != 0) {
      m_menuObjShop->addCallContextResult(m_menuObjShop->unknown4e0, m_menuObjShop->unknown4e4);
    }
    if (m_menuObjShop->unknown248.unknown00.empty()) {
      GfMenuObject::termCallContext(acc.unknown10);
      acc.setSuspend(true);
    }
    break;
  case 0x46: {
    u32 isFadeIn = event.unknown08;
    ui::UIObjectAcc layer(acc.searchChild("LAY_char"));
    if (isFadeIn == 0) {
      GfMenuObjUtil::setCommonFadeOut(layer.unknown10, 2, false);
    } else {
      GfMenuObjUtil::setCommonFadeIn(layer.unknown10, 2, false);
    }
    return;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::CommonListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    unknown0c = -1;
    break;
  case 3:
    if (event.unknown08 == 2) {
      m_menuObjShop->sendExitEvent(0);
      acc.setDisp(false);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    acc.setDisp(true);
    {
      ui::UIObjectAcc bg(acc.unknown10, "IMG_common_bg");
      bg.startAnimation("fade_in", false);
    }
    acc.setDispChild(true, "LAY_index");
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x10000000;
    param.unknown50 = "cmn_fade_motion_up_down";
    param.unknown58 = "fade_in_up";
    param.unknown11 = true;
    param.unknown14 = 8;
    param.unknown04 = 1;
    int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_index");
    GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    unknown0c = ctrl;
    break;
  }
  case GfMenuTypes::unknown003_34: {
    {
      ui::UIObjectAcc bg(acc.unknown10, "IMG_common_bg");
      bg.startAnimation("fade_out", false);
    }
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x10000000;
    param.unknown50 = "cmn_fade_motion_up_down";
    param.unknown58 = "fade_out_up";
    param.unknown11 = true;
    param.unknown14 = 10;
    param.unknown04 = 2;
    int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_index");
    GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    unknown0c = ctrl;
    break;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::OrbListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      m_menuObjShop->unknowne8->setIndex(index);
      u32 page = m_menuObjShop->unknowne8->getIndex(true);
      m_menuObjShop->unknown50->setIndex(page);
      u32 orb = GfRecipeOrbUtil::getEquipOrb(m_menuObjShop->unknowne8->getContents(m_menuObjShop->unknowne8->getIndex(false)).unknown04);
      MenuItemInfo &item = m_menuObjShop->unknown238->m_menuItemInfo;
      item.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_3;
      item.unknown04 = orb;
      item.unknown08 = 1;
      item.m_itemHandle = GfItemHandle(0);
      m_menuObjShop->updateOrbRecipe();
      m_menuObjShop->unknown59 = true;
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    return;
  }
  case 8: {
    int type = event.unknown0c;
    bool isClose;
    if (type == 1) {
      u32 error = GfMenuItemUtil::canCreateOrb(m_menuObjShop->unknowne8->getContents(m_menuObjShop->unknowne8->getIndex(false)).unknown04);
      if (error != 0) {
        GfMenuObjUtil::playSECommon(2);
        if (error == 1) {
          GfMenuManager::openCommonWindow(unknown003);
        } else if (error == 2) {
          GfMenuManager::openCommonWindow(unknown004);
        }
        return;
      }
      switch (m_menuObjShop->m_recipeInfo.unknown04) {
      case 0: {
        u32 recipe = acc.searchSibiling("LAY_orb_rcp");
        GfMenuObjUtil::playSECommonDecide();
        if (recipe != 0) {
          if (m_menuObjShop->unknownf0->getSize() != 0) {
            m_menuObjShop->unknownf0->setIndex(0);
          }
          m_menuObjShop->sendEnableEvent(recipe);
        }
        break;
      }
      case 1: {
        u32 recipe = acc.searchSibiling("LAY_orb_rcp");
        GfMenuObjUtil::playSECommonDecide();
        if (recipe != 0) {
          if (m_menuObjShop->unknownf0->getSize() != 0) {
            m_menuObjShop->unknownf0->setIndex(0);
          }
          m_menuObjShop->sendEnableEvent(recipe);
        }
        break;
      }
      case 2:
        GfMenuManager::openCommonWindow(unknown007);
        m_menuObjShop->unknown4f8 = acc.unknown10;
        m_menuObjShop->unknown248.unknown005();
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqWaitOrbCreate);
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqItemGet);
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqEndDialog);
        GfMenuObjUtil::playSECommonDecide();
        break;
      default:
        GfMenuObjUtil::playSECommonDecide();
        return;
      }
      isClose = false;
    } else if (type == 2) {
      if (m_menuObjShop->unknown34 == 2) {
        return;
      }
      GfMenuObjUtil::playSECommonCancel();
      isClose = true;
    } else if (type == 0x11) {
      GfMenuObjSort::open(acc.unknown10, acc.searchChild("TXT_orb_item_sort_label"), 8, m_menuObjShop->unknown14c);
      isClose = false;
    } else {
      return;
    }
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
    if (m_menuObjShop->unknownc8 != nullptr) {
      m_menuObjShop->unknownc8->release();
      m_menuObjShop->unknownc8 = nullptr;
    }
    acc.setDispChild(false, "IMG_orb_item_cursor");
    if (isClose) {
      m_menuObjShop->sendCloseEvent(0);
    }
    return;
  }
  case 0x40: {
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    m_menuObjShop->setGuideText(0x3f);
    m_menuObjShop->updateOrbRecipe();
    m_menuObjShop->unknown59 = true;
    m_menuObjShop->sendOpenEvent(acc.searchSibiling("LAY_orb_rcp"), 0);
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 2, m_menuObjShop->unknown34 != 2);
    break;
  }
  case 0x42:
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 2, m_menuObjShop->unknown34 != 2);
    return;
  case 0x148:
    GfMenuObject::enableInput(handle);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    if (m_menuObjShop->unknown14c != event.unknown08) {
      u16 sort = GfMenuObjSort::getSortID(8, event.unknown08);
      m_menuObjShop->unknowne8->sort(sort, false);
      m_menuObjShop->unknown14c = event.unknown08;
    }
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknowne8);
    return;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::ExcTaskListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      mm::mtl::FixStr<32> name;
      if (previous != 0xffffffff) {
        name.format("IMG_exc_task_select@%02d", m_menuObjShop->m_menuIDList->getIndex(true) + 1);
        acc.setDispChild(false, name.c_str());
      }
      m_menuObjShop->m_menuIDList->setIndex(index);
      name.format("IMG_exc_task_select@%02d", m_menuObjShop->m_menuIDList->getIndex(true) + 1);
      acc.setDispChild(true, name.c_str());
      m_menuObjShop->unknown50->setIndex(m_menuObjShop->m_menuIDList->getIndex(true));
      m_menuObjShop->refreshExcReward();
      m_menuObjShop->setupExcItem();
      m_menuObjShop->unknown59 = true;
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    return;
  }
  case 8: {
    int type = event.unknown0c;
    if (type == 1) {
      if (event.unknown08 == 0xffffffff) {
        return;
      }
      u32 task = m_menuObjShop->m_menuIDList->getContents(m_menuObjShop->m_menuIDList->getIndex(false)).unknown00;
      u16 window;
      if (!GfGameUtilShop::hasChangeItem(task)) {
        window = 0xb2;
      } else if (m_menuObjShop->canGetExcTaskReward(task)) {
        switch (m_menuObjShop->unknown568) {
        case 1:
          window = 0xb5;
          break;
        case 2:
          window = 0xb3;
          break;
        case 3:
          window = 0xb4;
          break;
        default:
          window = 0xa4;
          break;
        }
        GfMenuManager::openCommonWindow(window);
        m_menuObjShop->unknown4f8 = acc.unknown10;
        m_menuObjShop->unknown248.unknown005();
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqWaitExchange);
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqItemGet);
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqEndDialog);
        GfMenuObject::disableInput(acc.unknown10);
        GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
        return;
      } else {
        switch (m_menuObjShop->unknown568) {
        case 1:
          window = 0xcc;
          break;
        case 2:
          window = 0xca;
          break;
        case 3:
          window = 0xcb;
          break;
        default:
          window = 0xc9;
          break;
        }
      }
      GfMenuManager::openCommonWindow(window);
      GfMenuObjUtil::playSECommon(2);
    } else if (type == 2) {
      acc.setDispChild(false, "IMG_exc_task_cursor");
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      m_menuObjShop->sendCloseEvent(0);
      GfMenuObjUtil::playSECommonCancel();
    }
    return;
  }
  case 0x22: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown00 = 0.165f;
    param.unknown04 = 2;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
    return;
  }
  case 0x40:
    if (m_menuObjShop->m_menuIDList->getSize() != 0) {
      m_menuObjShop->unknown50->clear();
      m_menuObjShop->unknown50->pickupObject(acc.unknown10, "LAY_exc_task@%02d", 1);
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->m_menuIDList);
    } else {
      GfMenuObject::setupInputSelection(acc.unknown10, -1, 0);
    }
    m_menuObjShop->unknown168[6]->unknown10 = 0;
    m_menuObjShop->unknown168[6]->unknown14 = 999;
    m_menuObjShop->unknown168[7]->unknown10 = 0;
    m_menuObjShop->unknown168[7]->unknown14 = 999;
    GfMenuObject::enableInput(acc.unknown10);
    m_menuObjShop->unknown59 = true;
    m_menuObjShop->setupExcItem();
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0x11, false);
    m_menuObjShop->setGuideText(m_menuObjShop->unknown568 >= 1 && m_menuObjShop->unknown568 <= 3 ? m_menuObjShop->unknown568 + 0x41 : 0x40);
    return;
  case 0x42:
    if (m_menuObjShop->m_questTaskParam.m_questID.empty()) {
      if (m_menuObjShop->unknown500 == 1 && (m_menuObjShop->unknown568 == 2 || m_menuObjShop->unknown568 == 3)) {
        ui::UIObjectAcc main(m_menuObjShop->unknown18, "LAY_main");
        GfMenuObject::sendCloseEvent(main.unknown10, 0, 0.2f);
        return;
      }
    } else {
      // One operator-> for both reads: the game asserts the pointer once.
      const GfMenuReferenceNumber *number = m_menuObjShop->unknown168[24].operator->();
      if (number->unknown0c == number->unknown14 || m_menuObjShop->unknown34 != 0) {
        ui::UIObjectAcc main(m_menuObjShop->unknown18, "LAY_main");
        GfMenuObject::sendCloseEvent(main.unknown10, 0, 0.2f);
        return;
      }
    }
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0x11, false);
    return;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::SubListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = -1;
    break;
  case 3: {
    u32 type = event.unknown08;
    GfMenuObjShop *shop = m_menuObjShop;
    u32 layer = shop->getShopSubActLayer(acc.unknown10);
    if (type == 1) {
      shop->sendEnableEvent(layer);
    } else {
      shop->sendExitEvent(layer);
      if (m_menuObjShop->unknownc8 != nullptr) {
        m_menuObjShop->unknownc8->release();
        m_menuObjShop->unknownc8 = nullptr;
      }
    }
    return;
  }
  case GfMenuTypes::unknown003_33: {
    acc.setDisp(true);
    GfMenuObjUtil::CtrlParam param;
    if (m_menuObjShop->unknown28 == 0 || m_menuObjShop->unknown28 == 2) {
      param.unknown08 = 1;
      param.unknown0c = 1;
      param.unknown00 = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_in_l");
    } else {
      param.unknown004("fade_in_l");
      param.unknown11 = true;
      param.unknown14 = 8;
    }
    param.unknown04 = 1;
    int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    mm::mtl::FixStr<32> name;
    switch (m_menuObjShop->unknown28) {
    case 0:
      acc.setDispChild(true, "LAY_store_action");
      acc.setDispChild(false, "LAY_store_list");
      acc.setDispChild(false, "LAY_store_action_cursor");
      GfMenuObjUtil::setColDefault(acc.searchChild("TXT_store_action_buy"));
      GfMenuObjUtil::setColDefault(acc.searchChild("TXT_store_action_sell"));
      m_menuObjShop->unknownc0 = 0;
      m_menuObjShop->setGuideText(0x1e);
      break;
    case 1:
      m_menuObjShop->unknown50->clear();
      m_menuObjShop->unknown50->pickupObject(acc.unknown10, "LAY_exc_task@%02d", 1);
      for (u32 i = 0; i < m_menuObjShop->unknown50->getSize(); i++) {
        name.format("IMG_exc_task_select@%02d", i + 1);
        acc.setDispChild(false, name.c_str());
      }
      m_menuObjShop->refreshExcReward();
      break;
    case 2: {
      {
        ui::UIObjectAcc back(acc.unknown10, "LAY_inn_select_item_back");
        m_menuObjShop->unknown40->clear();
        m_menuObjShop->unknown40->addObject(acc.searchChild("LAY_inn_select_item@01"));
        bool isEnableChange = GfGameUtilCloudSea::isEnableChangeInn();
        {
          ui::UIObjectAcc second(acc.unknown10, "LAY_inn_select_item@02");
          second.setDisp(isEnableChange);
          if (isEnableChange) {
            acc.setLayout(back.unknown10, "inn_tag3");
            m_menuObjShop->unknown40->addObject(second.unknown10);
          } else {
            acc.setLayout(back.unknown10, "inn_tag2");
          }
        }
        m_menuObjShop->unknown40->addObject(back.unknown10);
        m_menuObjShop->unknown40->setIndex(m_menuObjShop->unknown40->getSize() - 1);
      }
      acc.setDispChild(false, "LAY_inn_action_cursor");
      break;
    }
    case 3: {
      m_menuObjShop->unknown50->clear();
      m_menuObjShop->unknown50->pickupObject(acc.unknown10, "LAY_orb_item@%02d", 1);
      // Ruling 3: the game passes the setup at sp+0x8 to setupFromBox (0x71004cf6a0) and builds the `list` accessor of the next block in the same slot (0x71004cf800).
      {
        GfMenuItemList::ItemBoxSetup setup;
        setup.m_setupParam.unknown08 = m_menuObjShop->unknown50->getSize();
        setup.m_setupParam.unknown10 = true;
        setup.unknown14 = ItemType::ITEM_TYPE_UNKNOWN_9;
        m_menuObjShop->unknowne8->setupFromBox(setup);
      }
      m_menuObjShop->unknowne8->setIndex(0);
      for (u32 i = 0; i < m_menuObjShop->unknown50->getPageRowSize(); i++) {
        name.format("IMG_orb_item_select@%02d", i + 1);
        acc.setDispChild(false, name.c_str());
      }
      m_menuObjShop->unknown168[6]->unknown165(0);
      m_menuObjShop->unknown168[6]->unknown166(999);
      for (u32 i = 8; i < 15; i++) {
        m_menuObjShop->unknown168[i]->unknown162(0);
        m_menuObjShop->unknown168[i]->unknown165(0);
        m_menuObjShop->unknown168[i]->unknown166(999);
      }
      ui::UIObjectAcc list(acc.unknown10, "LAY_orb_item_list");
      if (m_menuObjShop->unknowne8->getSize() == 0) {
        GfMenuObject::setupInputSelection(list.unknown10, -1, 0);
      } else {
        m_menuObjShop->unknown50->clear();
        m_menuObjShop->unknown50->pickupObject(acc.unknown10, "LAY_orb_item@%02d", 1);
        if (m_menuObjShop->unknownc8 != nullptr) {
          m_menuObjShop->unknownc8->release();
          m_menuObjShop->unknownc8 = nullptr;
        }
        GfMenuObject::resetInputSelection(list.unknown10);
        GfMenuObject::setupInputSelectionFromList(list.unknown10, *m_menuObjShop->unknowne8);
      }
      m_menuObjShop->updateOrbRecipe();
      break;
    }
    }
    m_menuObjShop->unknown59 = true;
    unknown0c = ctrl;
    break;
  }
  case GfMenuTypes::unknown003_34: {
    GfMenuObjUtil::CtrlParam param;
    if (m_menuObjShop->unknown28 == 0 || m_menuObjShop->unknown28 == 2) {
      param.unknown08 = 2;
      param.unknown0c = 1;
      param.unknown00 = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_out_l");
    } else {
      param.unknown004("fade_out_l");
      param.unknown11 = true;
      param.unknown14 = 10;
    }
    // Game 0x71004cf0e8: unknown14 is stored in the second arm and again at the join (10, and the loaded value or 2 in the first arm). The `|= 2` after the join gives both stores;
    // `|= 2` inside the first arm with 10 in the second makes SimplifyCFG sink the two stores into one.
    param.unknown14 |= 2;
    param.unknown04 = 2;
    int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    if (m_menuObjShop->unknown28 == 0) {
      acc.setDispChild(false, "LAY_store_action_cursor");
    } else if (m_menuObjShop->unknown28 == 2) {
      acc.setDispChild(false, "LAY_inn_action_cursor");
    }
    unknown0c = ctrl;
    break;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::SellFilterListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    if (m_menuObjShop->unknownc0 != index) {
      m_menuObjShop->unknownc0 = index;
      ui::EventData notify;
      notify.unknown00 = 0x45;
      GfMenuObject::sendEvent(acc.getParentHandle(), notify, 0.0f);
    }
    m_menuObjShop->refreshFilterIcon();
    if (previous != 0xffffffff && index != previous) {
      GfMenuObjUtil::playSECommonTab();
    }
    break;
  }
  case 0x21:
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelection(acc.unknown10, m_menuObjShop->unknownc0, m_menuObjShop->unknown60.size());
    GfMenuObject::enableInput(acc.unknown10);
    break;
  case 0x22:
    // Measured (clang 3.9.1): with `case 1: case 0x22:` as grouped labels the default arm is laid out after case 0x21 (game: before it);
    // two separate bodies leave the game's order. The game's case 1 and case 0x22 are one block (0x71004d1c54): the tail merge joins them.
    GfMenuObject::disableInput(acc.unknown10);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjShop::setGuideText(u32 id) {
  if (unknown38 != id) {
    ui::UIObjectAcc acc(unknown18, "TXT_common_guide");
    {
      u32 name = Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_MSG_OPERATION_GUIDE), "name", id).valueU16;
      ui::UIStr text(GfDataBdat::getFP(BDAT_MENU_OPERATION_GUIDE), name);
      acc.setText(text);
    }
    acc.setDisp(true);
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_in_l");
    param.unknown14 = 8;
    param.unknown11 = true;
    param.unknown00 = 0.2f;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    unknown38 = id;
  }
}

void GfMenuObjShop::StoreActListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    unknown0c = 0;
    unknown10 = 1;
    break;
  case 3:
    if (event.unknown08 == 1) {
      m_menuObjShop->sendEnableEvent(acc.unknown10);
    } else if (event.unknown08 == 2) {
      unknown10 = 1;
      acc.setDisp(false);
      acc.setAlpha(1.0f);
    }
    break;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      if (previous != 0xffffffff) {
        ui::UIObjectAcc item(m_menuObjShop->unknown40->getContents(m_menuObjShop->unknown40->getIndex(false)));
        item.loadDefColor();
      }
      m_menuObjShop->unknown40->setIndex(index);
      {
        ui::UIObjectAcc item(m_menuObjShop->unknown40->getContents(m_menuObjShop->unknown40->getIndex(false)));
        GfMenuObjUtil::setColMulandAdd(item.unknown10, "txt_normal");
        GfMenuObjUtil::setDockPos(acc.searchChild("IMG_store_action_cursor_l"), item.unknown10, 1, true);
        GfMenuObjUtil::addPos(acc.searchChild("IMG_store_action_cursor_l"), -10, 0);
        GfMenuObjUtil::setDockPos(acc.searchChild("IMG_store_action_cursor_r"), item.unknown10, 2, true);
        GfMenuObjUtil::addPos(acc.searchChild("IMG_store_action_cursor_r"), 10, 0);
        acc.setDispChild(true, "LAY_store_action_cursor");
      }
      unknown0c = index;
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    break;
  }
  case 0x40:
    if (unknown10 == 1) {
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      m_menuObjShop->unknown40->clear();
      m_menuObjShop->unknown40->addObject(acc.searchChild("TXT_store_action_buy"));
      m_menuObjShop->unknown40->addObject(acc.searchChild("TXT_store_action_sell"));
      m_menuObjShop->unknown40->setIndex(unknown0c);
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknown40);
      m_menuObjShop->setGuideText(0x1e);
    } else {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 1;
      param.unknown0c = 1;
      param.unknown00 = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_in_l");
      param.unknown04 = 1;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown10 = 1;
      m_menuObjShop->setGuideText(0x1e);
    }
    break;
  case 8: {
    int type = event.unknown0c;
    if (type == 1) {
      // The game loads the owner in each arm and merges the common tails (BranchFolding), so each arm calls sendEnableEvent itself; one call after the arms (layer chosen first)
      // loads the owner after the join (557 instructions, measured). The list arm is written first: that gives the game's block order (`cmp #1; b.eq`, `cbnz`, list arm
      // falling through), the sell arm first gives `cbz` and the sell arm falling through. The filter objects end before the call: its event temporary shares their slot.
      if (event.unknown08 == 0) {
        m_menuObjShop->sendEnableEvent(acc.searchSibiling("LAY_store_list"));
        GfMenuObjUtil::playSECommonDecide();
      } else if (event.unknown08 == 1) {
        m_menuObjShop->unknownc0 = 0;
        m_menuObjShop->refreshFilterIcon();
        {
          ui::UIObjectAcc sell(acc.searchSibiling("LAY_store_sell"));
          ui::UIObjectAcc filter(sell.unknown10, "LAY_store_sell_filter_select");
          mm::mtl::FixStr<32> name;
          m_menuObjShop->unknown60.clear();
          for (u32 i = 0; i < 13; i++) {
            ItemType::Type itemType = unknown008[i];
            if (i == 0 || (GfMenuItemUtil::canSellItemType(itemType) && GfMenuFlag::get1(itemType + 0x3a) == 1)) {
              u32 icon = 0;
              name.format("IMG_store_sell_filter_icon@%02d", m_menuObjShop->unknown60.size() + 1);
              ui::UIObjectAcc image(filter.unknown10, name.c_str());
              m_menuObjShop->unknown60.push_back(i);
              if (i == 0) {
                icon = 0xe;
              } else {
                GfMenuItemUtil::getIconNumber(itemType, 0, icon, true);
              }
              image.setImageIndex(icon);
              image.setDisp(true);
            }
          }
          u32 count = filter.countChild("IMG_store_sell_filter_icon@%02d", 1);
          for (u32 i = m_menuObjShop->unknown60.size(); i < count; i++) {
            name.format("IMG_store_sell_filter_icon@%02d", i + 1);
            ui::UIObjectAcc image(filter.unknown10, name.c_str());
            image.setDisp(false);
          }
          mm::Rect<s16> all;
          mm::Rect<s16> range;
          filter.getLayoutRect("all_item", all);
          filter.getLayoutRect("all_item_range", range);
          GfMenuObjUtil::placeObjectH(
              filter.unknown10, "IMG_store_sell_filter_icon@%02d", m_menuObjShop->unknown60.size(), mm::Pnt<s16>(all.x + all.width / 2, all.y + all.height / 2), range.x - all.x);
        }
        m_menuObjShop->sendEnableEvent(acc.searchSibiling("LAY_store_sell"));
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommonDecide();
        break;
      }
    } else if (type == 2) {
      m_menuObjShop->sendCloseEvent(0);
      GfMenuObjUtil::playSECommonCancel();
    } else {
      break;
    }
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown0c = 1;
    param.unknown00 = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_out_l");
    param.unknown04 = type == 2 ? 2 : 0;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    unknown10 = 0;
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
    if (m_menuObjShop->unknownc8 != nullptr) {
      m_menuObjShop->unknownc8->release();
      m_menuObjShop->unknownc8 = nullptr;
    }
    break;
  }
  case 0x41:
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
    unknown0c = 0;
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Without it the closing code is written in both arms and the cancel arm does not share it (393 instructions, also with a void helper for the closing code).
// User: GfMenuObjShop::NumSelectListener::reciveEvent 0x71004d2138.
static bool confirmNumSelect(GfMenuObjShop::NumSelectListener &listener, u32 result) {
  switch (result) {
  case 1:
    if (listener.unknown0c > 0) {
      if (listener.unknown14 != 0) {
        GfShopUtil::execSell(listener.unknown18, listener.unknown0c, listener.m_menuObjShop->unknown24);
        MenuItemInfo info;
        info.unknown04 = listener.unknown18;
        info.unknown00 = GfItemUtil::getType(listener.unknown18);
        info.unknown08 = listener.unknown0c;
        listener.m_menuObjShop->unknown48->decItem(info, false);
        GfMenuObjUtil::playSE(0x18);
      } else {
        listener.m_menuObjShop->unknown4e0 = 1;
        listener.m_menuObjShop->unknown4e4 = 0;
        GfMenuObjUtil::playSE(0x18);
        GfShopUtil::execBuy(listener.unknown18, listener.unknown0c, listener.m_menuObjShop->unknown24);
        MenuItemInfo info;
        info.unknown04 = listener.unknown18;
        info.unknown00 = GfItemUtil::getType(listener.unknown18);
        info.unknown08 = listener.unknown0c;
        listener.m_menuObjShop->unknown48->addItem(info, false);
      }
      listener.m_menuObjShop->unknown59 = true;
      return true;
    }
    break;
  case 2:
    listener.unknown0c = 0;
    GfMenuObjUtil::playSECommonCancel();
    return true;
  }
  return false;
}

void GfMenuObjShop::NumSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 3:
    switch (event.unknown08) {
    case 1:
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      acc.setDispChild(true, "IMG_num_select_cursor");
      break;
    case 2:
      if (m_menuObjShop->unknown34 == 1 && unknown0c > 0) {
        ui::UIObjectAcc main(m_menuObjShop->unknown18, "LAY_main");
        GfMenuObject::sendCloseEvent(main.unknown10, 0, 0.0f);
      } else if (m_menuObjShop->unknownd0 != 0) {
        ui::EventData closed;
        closed.unknown00 = 0x42;
        GfMenuObject::sendEvent(m_menuObjShop->unknownd0, closed, 0.0f);
      }
      break;
    }
    break;
  case 6: {
    u32 count = event.unknown08;
    ItemPrice price;
    price.clear();
    GfItemUtil::getPrice(price, unknown18, m_menuObjShop->unknown24);
    m_menuObjShop->unknown168[2]->unknown162(count);
    if (unknown14 == 0) {
      m_menuObjShop->unknown168[3]->unknown162(price.unknown04 * count);
    } else {
      m_menuObjShop->unknown168[3]->unknown162(price.unknown08 * count);
    }
    GfMenuObjUtil::playSE(0x19);
    unknown0c = count;
    break;
  }
  case 8:
    if (confirmNumSelect(*this, event.unknown0c)) {
      GfMenuObjUtil::PresetCtrlParam param;
      param.unknown00 = 6;
      param.unknown04 = 1;
      param.unknown10 = 2;
      int ctrl = GfMenuObjUtil::startPresetCtrl(acc.searchChild("LAY_num_select_main"), param);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      acc.setDispChild(false, "IMG_num_select_cursor");
    }
    break;
  case GfMenuTypes::unknown003_33: {
    u32 item = event.unknown08;
    unknown18 = item;
    unknown0c = 0;
    unknown14 = event.unknown14;
    acc.setDisp(true);
    {
      ui::UIObjectAcc select(acc.searchChild("LAY_num_select_main"));
      GfMenuObjUtil::PresetCtrlParam param;
      param.unknown00 = 6;
      param.unknown04 = 0;
      param.unknown10 = 1;
      int ctrl = GfMenuObjUtil::startPresetCtrl(select.unknown10, param);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    }
    {
      mm::mtl::FixStr<32> name;
      name.format("TXT_num_select_index@%02d", 1);
      acc.setDispChild(unknown14 == 0, name.c_str());
      name.format("TXT_num_select_index@%02d", 2);
      acc.setDispChild(unknown14 == 1, name.c_str());
    }
    ItemPrice price;
    price.clear();
    GfItemUtil::getPrice(price, item, m_menuObjShop->unknown24);
    u32 count;
    if (unknown14 != 0) {
      if (GfMenuItemUtil::canCountStack(GfItemUtil::getType(item))) {
        count = GfItemUtil::getItemBoxCount(item);
        if (GfDataUtil::getMoney() + price.unknown08 * count > 999999999) {
          u32 rest = 999999999 - GfDataUtil::getMoney();
          count = rest / price.unknown08;
          if (rest % price.unknown08 != 0) {
            count++;
          }
        }
      } else {
        count = 1;
      }
    } else if (m_menuObjShop->unknown34 == 1) {
      count = 1;
    } else {
      u32 stock = GfItemUtil::getEnableStock(item);
      u32 boxCount = GfItemUtil::getItemBoxCount(item);
      if (GfDataItem::getItemType(item) == ItemType::ITEM_TYPE_UNKNOWN_2) {
        count = GfItemUtil::getEnableStock(item) - GfItemUtil::getCountByType(ItemType::ITEM_TYPE_UNKNOWN_2);
      } else {
        count = stock - boxCount;
      }
      if (GfDataUtil::getMoney() < price.unknown04 * count) {
        count = GfDataUtil::getMoney() / price.unknown04;
      }
    }
    unknown10 = count;
    GfMenuObject::resetInputSelection(handle);
    GfMenuObject::setupInputSelection(handle, 0, count + 1);
    m_menuObjShop->unknown168[2]->unknown0c = 0;
    m_menuObjShop->unknown168[3]->unknown0c = 0;
    m_menuObjShop->unknown168[3]->unknown14 = 999999999;
    m_menuObjShop->unknownd8->setIndex(0);
    m_menuObjShop->setGuideText(0x3e);
    break;
  }
  }
  UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::InnActListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    m_menuObjShop->unknown40->setIndex(index);
    if (previous != 0xffffffff && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    return;
  }
  case 0x40:
    if (m_menuObjShop->unknown40 != nullptr && m_menuObjShop->unknown40->getSize() != 0) {
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknown40);
      ui::UICtrlCursorSelect::CursorSetting setting;
      setting.setType(0);
      setting.unknown18 = 0;
      m_menuObjShop->unknownc8 = ui::UICtrlCursorSelect::create(acc.searchChild("LAY_inn_action_cursor"), setting, m_menuObjShop->unknown40);
      if (m_menuObjShop->unknownc8 != nullptr) {
        m_menuObjShop->unknownc8->setDisp(true);
      }
    }
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    m_menuObjShop->setGuideText(0x1f);
    m_menuObjShop->unknown240 = false;
    return;
  case 8: {
    int index = event.unknown08;
    int type = event.unknown0c;
    if (type == 1) {
      if (index == m_menuObjShop->unknown40->getSize() - 1) {
        GfMenuObjUtil::playSECommonDecide();
      } else {
        if (GfDataUtil::getMoney() < m_menuObjShop->unknown168[index + 3]->unknown0c) {
          GfMenuObjUtil::playSECommon(2);
          break;
        }
        m_menuObjShop->unknown4e0 = 1;
        m_menuObjShop->unknown4e4 = 0;
        GfMenuObjUtil::playSE(0x18);
        GfGameUtilShop::execPayInn(m_menuObjShop->unknown24, m_menuObjShop->unknown168[index + 3]->unknown0c, index > 0);
        if (index > 0) {
          m_menuObjShop->unknown240 = true;
        }
        m_menuObjShop->unknown248.unknown005();
        m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqStartSleepFade);
        GfMenuObjUtil::playSECommonDecide();
      }
    } else if (type == 2) {
      GfMenuObjUtil::playSECommonCancel();
    } else {
      break;
    }
    m_menuObjShop->sendCloseEvent(0);
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
    if (m_menuObjShop->unknownc8 != nullptr) {
      m_menuObjShop->unknownc8->release();
      m_menuObjShop->unknownc8 = nullptr;
    }
    ui::UIObjectAcc(acc.searchSibiling("LAY_inn_action_cursor")).setDisp(false);
    break;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

// Inferred role: hides the selection frames of a page and asks the listener to refresh the recipe; original name unknown.
static inline void unknown009(GfMenuObjShop::OrbRecipeListener &listener, ui::UIObjectAcc &acc) {
  {
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < listener.m_menuObjShop->unknownf0->getPageRowSize(); i++) {
      name.format("IMG_orb_rcp_item_select@%02d", i + 1);
      acc.setDispChild(false, name.c_str());
    }
  }
  ui::EventData event;
  event.unknown00 = 0x43;
  GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Written in the listener it gives 1802 instructions.
// User: GfMenuObjShop::OrbRecipeListener::reciveEvent 0x71004d347c.
static void setupOrbRecipeItems(GfMenuObjShop::OrbRecipeListener &listener, ui::UIObjectAcc &acc, u32 type) {
  mm::mtl::FixStr<32> name;
  u32 count = listener.m_menuObjShop->unknown50->getSize();
  // Set in two steps: `type != 2` is replaced by a constant in the unswitched copies of the loop. The count is read before it and again after each turn:
  // with the call in the loop condition the flag is set before the first call (1802 instructions).
  bool isDispSet = true;
  if (type == 2) {
    isDispSet = false;
  }
  for (u32 i = 0; i < count && i < 8; i++) {
    name.format("IMG_orb_rcp_item_select@%02d", i + 1);
    acc.setDispChild(false, name.c_str());
    name.format("LAY_orb_rcp_item_set@%02d", i + 1);
    acc.setDispChild(isDispSet, name.c_str());
    const MenuItemInfo &info = listener.m_menuObjShop->unknownf0->getContents(i);
    s16 have = info.unknown08;
    int need = listener.m_menuObjShop->unknown168[8 + i]->unknown0c;
    name.format("LAY_orb_rcp_item_id@%02d", i + 1);
    acc.setDispChild(type == 2, name.c_str());
    name.format("TXT_orb_rcp_item_name@%02d", i + 1);
    u32 text = acc.searchChild(name.c_str());
    // Nested: `type == 2 && have < need` with one setColDefault call leaves 4 differing rows (x8/x9 in the other unswitched loop).
    if (type == 2) {
      if (have < need) {
        GfMenuObjUtil::setColMulandAdd(text, "txt_disable");
      } else {
        GfMenuObjUtil::setColDefault(text);
      }
    } else {
      GfMenuObjUtil::setColDefault(text);
    }
    count = listener.m_menuObjShop->unknown50->getSize();
  }
  acc.setDispChild(isDispSet, "LAY_orb_rcp_index_info");
}

void GfMenuObjShop::OrbRecipeListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(true);
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 3:
    return;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      mm::mtl::FixStr<32> name;
      if (previous != 0xffffffff) {
        name.format("IMG_orb_rcp_item_select@%02d", m_menuObjShop->unknownf0->getIndex(true) + 1);
        acc.setDispChild(false, name.c_str());
      }
      m_menuObjShop->unknownf0->setIndex(index);
      name.format("IMG_orb_rcp_item_select@%02d", m_menuObjShop->unknownf0->getIndex(true) + 1);
      acc.setDispChild(true, name.c_str());
      u32 offset = m_menuObjShop->unknownf0->getRowOffset();
      for (u32 i = 0; i < 8; i++) {
        u32 row = offset + i;
        if (row < m_menuObjShop->unknown130.size()) {
          m_menuObjShop->unknown168[8 + i]->unknown0c = m_menuObjShop->unknown130[row];
        }
      }
      m_menuObjShop->refreshOrbRecipeOperation();
      // In this order the game keeps `previous != -1` as a value; the index compare first gives 1803 instructions.
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    break;
  }
  case 8: {
    int index = event.unknown08;
    switch (event.unknown0c) {
    case 1:
      if (index != -1) {
        if (m_menuObjShop->unknown168[6]->unknown0c == m_menuObjShop->unknown168[7]->unknown0c) {
          GfMenuManager::openCommonWindow(unknown007);
          m_menuObjShop->unknown4f8 = acc.unknown10;
          m_menuObjShop->unknown248.unknown005();
          m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqWaitOrbCreate);
          m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqItemGet);
          m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqEndDialog);
          GfMenuObject::disableInput(acc.unknown10);
          GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
          GfMenuObjUtil::playSECommonDecide();
        } else {
          GfMenuObjUtil::playSECommon(2);
        }
      }
      break;
    case 2:
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      m_menuObjShop->sendCloseEvent(acc.unknown10);
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 9:
      if (index != -1) {
        int have = GfMenuItemUtil::getItemNum(7, m_menuObjShop->unknownf0->getContents(index).unknown04);
        u32 count = m_menuObjShop->unknown130[index];
        int total = m_menuObjShop->unknown168[6]->unknown0c;
        u32 page = m_menuObjShop->unknownf0->getIndex(true);
        int next = count + 1;
        if (next <= have && total < m_menuObjShop->unknown168[7]->unknown0c) {
          total++;
        } else {
          total -= count;
          next = 0;
        }
        m_menuObjShop->unknown130[index] = next;
        m_menuObjShop->unknown168[8 + page]->unknown162(m_menuObjShop->unknown130[index]);
        m_menuObjShop->unknown168[6]->unknown162(total);
        m_menuObjShop->refreshOrbRecipeOperation();
        GfMenuObjUtil::playSE(0x19);
      }
      break;
    case 10:
      if (index != -1) {
        u32 have = GfMenuItemUtil::getItemNum(7, m_menuObjShop->unknownf0->getContents(index).unknown04);
        u32 count = m_menuObjShop->unknown130[index];
        int total = m_menuObjShop->unknown168[6]->unknown0c;
        u32 page = m_menuObjShop->unknownf0->getIndex(true);
        int diff;
        if (count == 0) {
          u32 rest = m_menuObjShop->unknown168[7]->unknown0c - total;
          count = have > rest ? rest : have;
          diff = count;
        } else {
          count--;
          diff = -1;
        }
        m_menuObjShop->unknown130[index] = count;
        m_menuObjShop->unknown168[8 + page]->unknown162(m_menuObjShop->unknown130[index]);
        m_menuObjShop->unknown168[6]->unknown0c = total + diff;
        m_menuObjShop->refreshOrbRecipeOperation();
        GfMenuObjUtil::playSE(0x19);
      }
      break;
    }
    return;
  }
  case 0x21:
    unknown009(*this, acc);
    break;
  case 0x22:
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjUtil::setChildDisp(m_menuObjShop->unknown18, "TXT_orb_item_index", true);
    GfMenuObjUtil::setChildDisp(m_menuObjShop->unknown18, "TXT_orb_item_select", false);
    m_menuObjShop->sendEnableEvent(acc.searchSibiling("LAY_orb_item_list"));
    return;
  case 0x40:
    unknown009(*this, acc);
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknownf0);
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 1, false);
    m_menuObjShop->setGuideText(0x41);
    return;
  case 0x42:
    if (m_menuObjShop->unknown500 == 2) {
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    } else if (m_menuObjShop->unknown34 == 2) {
      ui::UIObjectAcc main(m_menuObjShop->unknown18, "LAY_main");
      GfMenuObject::sendCloseEvent(main.unknown10, 0, 0.0f);
    } else {
      m_menuObjShop->sendCloseEvent(acc.unknown10);
    }
    return;
  case 0x43: {
    RecipeInfo recipe = m_menuObjShop->m_recipeInfo;
    if (m_menuObjShop->unknowne8->getSize() == 0) {
      m_menuObjShop->unknownf0->clear();
      acc.setDispChild(false, "LAY_orb_rcp_index_info");
      acc.setDispChild(false, "LAY_orb_rcp_rest_info");
    } else {
      acc.setDispChild(true, "LAY_orb_rcp_rest_info");
      // The flag makes the first switch skip the display switch for other recipe types: without it the default jumps to the second compare.
      bool isKnownType = true;
      switch (recipe.unknown04) {
      case 0: {
        GfMenuItemList::ItemBoxSetup setup;
        GfMenuItemList::FiltertInfo filter;
        filter.unknown00 = 1;
        filter.unknown04 = recipe.getResultRarity()->unknown00;
        setup.m_setupParam.unknown08 = 8;
        setup.unknown14 = ItemType::ITEM_TYPE_UNKNOWN_7;
        setup.m_setupParam.unknown10 = true;
        setup.m_filtertInfo = &filter;
        m_menuObjShop->unknownf0->setupFromBox(setup);
        m_menuObjShop->unknown168[6]->unknown162(0);
        m_menuObjShop->unknown168[6]->unknown166(recipe.getResultRarity()->unknown02);
        m_menuObjShop->unknown168[7]->unknown162(recipe.getResultRarity()->unknown02);
        m_menuObjShop->unknown168[5]->unknown162(recipe.getResultRarity()->unknown00 + 1);
        for (u32 i = 8; i < 16; i++) {
          m_menuObjShop->unknown168[i]->unknown162(0);
        }
        break;
      }
      case 2: {
        const mm::mtl::FixedVector<OrbRecipe, 8> *items = recipe.getResultItems();
        m_menuObjShop->unknownf0->clear();
        {
          ui::UIListInfoBase::SetupParam param;
          param.unknown08 = 8;
          m_menuObjShop->unknownf0->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
        }
        u32 have = 0;
        for (u32 i = 0; i < items->size(); i++) {
          MenuItemInfo info;
          info.unknown04 = (*items)[i].unknown00;
          info.unknown00 = GfItemUtil::getType(info.unknown04);
          info.unknown08 = GfItemUtil::getItemBoxCount(info.unknown04);
          have += info.unknown08 > (*items)[i].unknown02 ? (*items)[i].unknown02 : info.unknown08;
          m_menuObjShop->unknownf0->addContents(info);
        }
        u32 max = 0;
        for (u32 i = 0; i < items->size(); i++) {
          m_menuObjShop->unknown168[8 + i]->unknown162((*items)[i].unknown02);
          max += (*items)[i].unknown02;
          m_menuObjShop->unknown168[8 + i]->unknown165(0);
          m_menuObjShop->unknown168[8 + i]->unknown166(999);
        }
        u32 count = have > max ? max : have;
        m_menuObjShop->unknown168[6]->unknown166(max);
        m_menuObjShop->unknown168[6]->unknown162(count);
        m_menuObjShop->unknown168[7]->unknown162(max);
        break;
      }
      case 1: {
        GfMenuItemList::ItemBoxSetup setup;
        GfMenuItemList::FiltertInfo filter;
        filter.unknown00 = 4;
        filter.unknown05 = recipe.getResultColleCategory()->unknown00;
        setup.m_setupParam.unknown08 = 8;
        setup.unknown14 = ItemType::ITEM_TYPE_UNKNOWN_7;
        setup.m_setupParam.unknown10 = true;
        setup.m_filtertInfo = &filter;
        m_menuObjShop->unknownf0->setupFromBox(setup);
        m_menuObjShop->unknown168[6]->unknown162(0);
        m_menuObjShop->unknown168[6]->unknown166(recipe.getResultColleCategory()->unknown02);
        m_menuObjShop->unknown168[7]->unknown162(recipe.getResultColleCategory()->unknown02);
        m_menuObjShop->unknown168[5]->unknown162(recipe.getResultColleCategory()->unknown00);
        for (u32 i = 8; i < 16; i++) {
          m_menuObjShop->unknown168[i]->unknown162(0);
        }
        acc.setDispChild(false, "LAY_orb_rcp_index_rare");
        acc.setDispChild(true, "LAY_orb_rcp_index_cate");
        break;
      }
      default:
        isKnownType = false;
        break;
      }
      if (isKnownType) {
        switch (recipe.unknown04) {
        case 0: {
          m_menuObjShop->unknown168[6]->unknown162(0);
          m_menuObjShop->unknown168[5]->unknown162(recipe.getResultRarity()->unknown00 + 1);
          u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MSG_RARELITY);
          if (bdat != nullptr) {
            u16 name = Bdat::getVal(bdat, "name", recipe.getResultRarity()->unknown00 + 1).valueU16;
            if (name != 0) {
              ui::UIObjectAcc text(acc.unknown10, "TXT_orb_rcp_type_rare_name");
              ui::UIStr str(GfDataBdat::getFP(BDAT_MENU_RARITY), name);
              text.setText(str);
            }
          }
          acc.setDispChild(true, "LAY_orb_rcp_index_rare");
          acc.setDispChild(false, "LAY_orb_rcp_index_cate");
          break;
        }
        case 1: {
          int category = recipe.getResultColleCategory()->unknown00;
          if (category - 4 >= 0) {
            m_menuObjShop->unknown168[6]->unknown162(0);
            m_menuObjShop->unknown168[5]->unknown162(category - 4);
            u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MSG_COLLECTION_ITEM);
            if (bdat != nullptr) {
              u16 name = Bdat::getVal(bdat, "name", category - 3).valueU16;
              if (name != 0) {
                ui::UIObjectAcc text(acc.unknown10, "TXT_orb_rcp_type_cate_name");
                ui::UIStr str(GfDataBdat::getFP(BDAT_MENU_COLLECTIONITEMTYPE), name);
                text.setText(str);
              }
            }
            for (u32 i = 8; i < 15; i++) {
              m_menuObjShop->unknown168[i]->unknown162(0);
              m_menuObjShop->unknown168[i]->unknown165(0);
              m_menuObjShop->unknown168[i]->unknown166(999);
            }
          }
          acc.setDispChild(false, "LAY_orb_rcp_index_rare");
          acc.setDispChild(true, "LAY_orb_rcp_index_cate");
          break;
        }
        }
      }
      m_menuObjShop->unknown504 = recipe.unknown04;
      if (m_menuObjShop->unknownf0->getSize() != 0) {
        if (m_menuObjShop->unknown130.size() != 0) {
          m_menuObjShop->unknown130.destroy();
          m_menuObjShop->unknown130.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
        }
        m_menuObjShop->unknown130.reserve(m_menuObjShop->unknownf0->getSize());
        for (u32 i = 0; i < m_menuObjShop->unknown130.size(); i++) {
          m_menuObjShop->unknown130[i] = 0;
        }
        setupOrbRecipeItems(*this, acc, recipe.unknown04);
        m_menuObjShop->refreshOrbRecipeOperation();
      }
    }
    return;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::setupExcItem() {
  ui::UIObjectAcc acc(unknown18, "LAY_exc_objective");
  mm::mtl::FixStr<32> name;
  GfMenuItemList::ItemShopExcSetup setup;
  setup.unknown14 = m_menuIDList->getContents(m_menuIDList->getIndex(false)).unknown00;
  setup.m_setupParam.unknown08 = 5;
  unknown158->clear();
  unknown158->setupFromShopExcTask(setup);
  u32 have = 0;
  u32 total = 0;
  for (u32 i = 0; i < unknown158->getSize(); i++) {
    MenuItemInfo &info = unknown158->getContents(i);
    unknown168[17 + i]->unknown162(GfMenuItemUtil::getItemNum(info.unknown00, info.unknown04));
    unknown168[17 + i]->unknown10 = 0;
    unknown168[17 + i]->unknown14 = 999;
    int number = unknown168[17 + i]->unknown0c;
    s16 need = info.unknown08;
    number = number < need ? number : need;
    total += need;
    have += number;
    name.format("TXT_exc_obj_item_cost@%02d", i + 1);
    ui::UIObjectAcc cost(acc.unknown10, name.c_str());
    if (cost.isValid()) {
      if (unknown168[17 + i]->unknown0c < info.unknown08) {
        GfMenuObjUtil::setColMulandAdd(cost.unknown10, "txt_warning");
      } else {
        GfMenuObjUtil::setColDefault(cost.unknown10);
      }
    }
  }
  u32 remain = total;
  if (have <= total) {
    remain = have;
  }
  unknown168[6]->unknown14 = total;
  unknown168[6]->unknown0c = remain;
  unknown168[7]->unknown0c = total;
}

void GfMenuObjShop::refreshExcReward() {
  if (m_menuIDList != nullptr) {
    ui::UIObjectAcc item(unknown18, "LAY_exc_reward_item");
    ui::UIObjectAcc quest(unknown18, "LAY_exc_reward_quest");
    u32 task = m_menuIDList->getContents(m_menuIDList->getIndex(false)).unknown00;
    u32 value;
    bool isHide = false;
    if (!getExcTaskReward(task, value, unknown160, isHide)) {
      if (!getExcTaskQuestAdditionalValue(task, value)) {
        item.setDisp(false);
        quest.setDisp(false);
      } else {
        item.setDisp(false);
        quest.setDisp(!isHide);
        u32 limit;
        u32 count;
        u32 questItem;
        u32 category;
        if (!m_questTaskParam.m_questID.empty() && GfQuestTask::getTaskCount(m_questTaskParam, limit, count, questItem, category)) {
          unknown168[24]->unknown166(limit);
          unknown168[24]->unknown162(count);
          unknown168[25]->unknown162(limit);
        }
      }
    } else {
      unknown168[23]->unknown162(value);
      item.setDisp(!isHide);
      quest.setDisp(false);
    }
    ui::UIObjectAcc(unknown18, "TXT_exc_reward_quest_index").setDisp(quest.isDisp());
    ui::UIObjectAcc(unknown18, "TXT_exc_reward_item_index").setDisp(item.isDisp());
    ui::UIObjectAcc(unknown18, "LAY_exc_reward_secret").setDisp(isHide);
  }
}

bool GfMenuObjShop::seqWaitExchange() {
  if (GfMenuManager::isOpenCommonWindow()) {
    return false;
  }
  s16 result = GfMenuManager::getCommonWindowResult();
  if (result == 0) {
    unknown4e0 = 1;
    unknown4e4 = 0;
    GfGameUtilShop::execChangeItem(m_menuIDList->getContents(m_menuIDList->getIndex(false)).unknown00, unknown30);
    setupExcItem();
    unknown59 = true;
    refreshExcReward();
    unknown500 = 1;
  } else {
    unknown500 = 2;
  }
  unknown4dc = false;
  return true;
}

bool GfMenuObjShop::seqStartRecipeIndexOpen() {
  ui::UIObjectAcc acc(unknown18, "LAY_orb_rcp");
  acc.setDispChild(false, "LAY_orb_rcp_index_rare");
  acc.setDispChild(false, "LAY_orb_rcp_index_cate");
  switch (m_recipeInfo.unknown04) {
  case 0:
    acc.setDispChild(true, "LAY_orb_rcp_index_rare");
    acc.setDispChild(false, "TXT_orb_rcp_type_rare_index");
    break;
  case 1:
    acc.setDispChild(true, "LAY_orb_rcp_index_cate");
    acc.setDispChild(false, "TXT_orb_rcp_type_cate_index");
    break;
  }
  unknown248.addAnimJob(acc.searchChild("IMG_orb_rcp_index_base"), "fadein");
  unknown248.unknown002(&GfMenuObjShop::seqEndRecipeIndexOpen);
  return true;
}

bool GfMenuObjShop::seqItemGet() {
  if (unknown500 != 1) {
    return true;
  }
  if (!unknown4dc) {
    unknown578->reset();
    switch (unknown28) {
    case 3:
      if (unknown148 != 0) {
        ui::UIListInfoBase::SetupParam param;
        unknown160->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
        MenuItemInfo info;
        info.unknown04 = unknown148;
        info.unknown00 = GfItemUtil::getType(info.unknown04);
        info.unknown08 = 1;
        unknown160->addItem(info, false);
        unknown578->reset();
        GfMenuObjCommonText::openGetItem(unknown578, unknown160);
        unknown148 = 0;
      }
      break;
    case 1:
      if (unknown160->getSize() != 0) {
        unknown578->reset();
        GfMenuObjCommonText::openGetItem(unknown578, unknown160);
      }
      break;
    }
    if (!unknown578->isActive()) {
      unknown4dc = false;
      return true;
    }
    GfMenuObjUtil::playSE(10);
    unknown4dc = true;
  }
  if (!unknown578->isTerm()) {
    return false;
  }
  unknown4dc = false;
  return true;
}

bool GfMenuObjShop::canGetExcTaskReward(u32 id) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SHOP_CHANGE_TASK);
  if (bdat == nullptr || !GfMenuBdat::isValidBdatID(bdat, id)) {
    return false;
  }
  u16 rewardSet = Bdat::getVal(bdat, "Reward", id).valueU16;
  if (!rewardSet) {
    return true;
  }
  GfQuestReward reward;
  if (!GfQuestUtil::getReward(reward, rewardSet, false)) {
    return true;
  }
  for (u32 i = QUEST_REWARD_UNKNOWN_8; i < sizeof(reward.m_param) / sizeof(reward.m_param[0]); i++) {
    if (reward.m_param[i].unknown44 != 0 && !GfItemUtil::isEnableAddItemBox(reward.m_param[i].unknown44, reward.m_param[i].m_developZone)) {
      return false;
    }
  }
  return true;
}

bool GfMenuObjShop::getExcTaskReward(u32 id, u32 &value, GfMenuItemList *list, bool &isHide) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SHOP_CHANGE_TASK);
  if (bdat != nullptr && GfMenuBdat::isValidBdatID(bdat, id)) {
    isHide = Bdat::getVal(bdat, "HideReward", id).valueS16 != 0;
    list->clear();
    u16 rewardSet = Bdat::getVal(bdat, "Reward", id).valueU16;
    if (rewardSet) {
      {
        GfMenuItemList::QuestRewardSetup setup;
        setup.m_setupParam.unknown08 = 4;
        setup.unknown14 = rewardSet;
        list->setupFromQuestReward(setup);
      }
      GfQuestReward reward;
      if (GfQuestUtil::getReward(reward, rewardSet, false)) {
        value = reward.m_param[QUEST_REWARD_UNKNOWN_0].unknown44_u32;
        if (value != 0) {
          return true;
        }
        return list->getSize() != 0;
      }
    }
  }
  return false;
}

void GfMenuObjShop::setupIndex(u32 handle, const char *name, u32 count) {
  ui::UIObjectAcc acc(handle);
  if (acc.isValid()) {
    mm::mtl::FixStr<32> path;
    for (u32 i = 0; i < count; i++) {
      path.format("TXT_%s_index@%02d", name, i + 1);
      u32 text = acc.searchChild(path.c_str());
      if (text == 0) {
        break;
      }
      path.format("IMG_%s_index_l@%02d", name, i + 1);
      {
        ui::UIObjectAcc left(handle, path.c_str());
        if (!left.isValid()) {
          break;
        }
        GfMenuObjUtil::setDockPos(left.unknown10, text, 1, false);
        GfMenuObjUtil::addPos(left.unknown10, -8, 0);
      }
      path.format("IMG_%s_index_r@%02d", name, i + 1);
      ui::UIObjectAcc right(handle, path.c_str());
      if (!right.isValid()) {
        break;
      }
      GfMenuObjUtil::setDockPos(right.unknown10, text, 2, false);
      GfMenuObjUtil::addPos(right.unknown10, 8, 0);
    }
  }
}

bool GfMenuObjShop::seqWaitOrbCreate() {
  if (GfMenuManager::isOpenCommonWindow()) {
    return false;
  }
  s16 result = GfMenuManager::getCommonWindowResult();
  if (result != 0) {
    unknown500 = 2;
  } else {
    u32 item = unknowne8->getContents(unknowne8->getIndex(false)).unknown04;
    mm::mtl::FixedVector<OrbRecipe, 128> items;
    bool canCreate;
    if (m_recipeInfo.unknown04 == 2) {
      canCreate = GfRecipeOrbUtil::isEnableRecipe(m_recipeInfo.unknown00);
      if (canCreate) {
        const mm::mtl::FixedVector<OrbRecipe, 8> *results = m_recipeInfo.getResultItems();
        for (u32 i = 0; i < results->size(); i++) {
          OrbRecipe recipe;
          recipe.unknown00 = (*results)[i].unknown00;
          recipe.unknown02 = (*results)[i].unknown02;
          items.push_back(recipe);
        }
      }
    } else {
      for (u32 i = 0; i < unknownf0->getSize(); i++) {
        if (unknown130[i] != 0) {
          OrbRecipe recipe;
          recipe.unknown00 = unknownf0->getContents(i).unknown04;
          recipe.unknown02 = unknown130[i];
          items.push_back(recipe);
        }
      }
      canCreate = GfRecipeOrbUtil::isEnabaleOrbRecipe(m_recipeInfo.unknown00, items);
    }
    if (canCreate) {
      GfRecipeOrbUtil::execOrbRecipe(item, &items);
      MenuItemInfo info = unknowne8->getContents(unknowne8->getIndex(false));
      info.unknown08 = 1;
      unknown148 = GfRecipeOrbUtil::getEquipOrb(info.unknown04);
      unknowne8->decItem(info, false);
      {
        ui::UIObjectAcc acc(unknown18, "LAY_orb_item_list");
        GfMenuObject::resetInputSelection(acc.unknown10);
        GfMenuObject::setupInputSelectionFromList(acc.unknown10, *unknowne8);
      }
      unknown4e0 = 1;
      unknown4e4 = 0;
      GfMenuObjUtil::playSE(0x1a);
    }
    unknown500 = 1;
  }
  unknown4dc = false;
  return true;
}

void GfMenuObjShop::updateOrbRecipe() {
  ui::UIObjectAcc acc(unknown18, "LAY_orb");
  m_recipeInfo.unknown001();
  if (unknowne8->getSize() != 0) {
    u32 recipe = GfRecipeOrbUtil::getRecipeID(unknowne8->getContents(unknowne8->getIndex(false)).unknown04);
    if (recipe != 0) {
      RecipeInfo info;
      if (GfRecipeOrbUtil::getRecipeInfo(info, recipe)) {
        m_recipeInfo = info;
      }
    }
  }
  ui::EventData event;
  event.unknown00 = 0x43;
  GfMenuObject::sendEvent(acc.searchSibiling("LAY_orb_rcp"), event, 0.0f);
}

void GfMenuObjShop::refreshOrbRecipeOperation() {
  ui::UIObjectAcc acc(unknown18, "LAY_orb_rcp");
  if (acc.isValid()) {
    unknownf0->getIndex(false);
    if (unknown130.size() != 0) {
      u32 max = unknown168[7]->unknown0c;
      u32 rest = unknown168[6]->unknown0c;
      s16 owned = unknown130[unknownf0->getIndex(false)];
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 1, rest == max);
      bool canAdd = rest < max;
      bool canIncrease = canAdd && owned < unknownf0->getContents(unknownf0->getIndex(false)).unknown08;
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 9, canIncrease);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 10, owned > 0);
      mm::mtl::FixStr<32> name;
      for (u32 i = 0; i < 8; i++) {
        if (i >= unknownf0->getSize()) {
          break;
        }
        s16 have = unknown130[unknownf0->getPageIndex(i)];
        s16 limit = unknownf0->getContents(unknownf0->getPageIndex(i)).unknown08;
        bool enable = canAdd && have < limit;
        name.format("IMG_orb_rcp_item_set_r@%02d", i + 1);
        {
          ui::UIObjectAcc right(acc.unknown10, name.c_str());
          right.setAlpha(enable ? 1.0f : 0.5f);
        }
        enable = have > 0;
        name.format("IMG_orb_rcp_item_set_l@%02d", i + 1);
        {
          ui::UIObjectAcc left(acc.unknown10, name.c_str());
          left.setAlpha(enable ? 1.0f : 0.5f);
        }
      }
    }
  }
}

void GfMenuObjShop::StoreListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjShop->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    unknown0c = -1;
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    }
    return;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      m_menuObjShop->unknown48->setIndex(index);
      u32 row = m_menuObjShop->unknown48->getIndex(true);
      m_menuObjShop->unknown50->setIndex(row);
      m_menuObjShop->unknown59 = true;
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    return;
  }
  case 8:
    if (event.unknown0c == 1) {
      u32 index = m_menuObjShop->unknown48->getIndex(false);
      if (GfMenuItemUtil::canBuyItem(m_menuObjShop->unknown48->getContents(index).unknown04, m_menuObjShop->unknown24)) {
        m_menuObjShop->openNumSelect(acc.unknown10, m_menuObjShop->unknown48->getContents(index).unknown04, false);
        GfMenuObject::disableInput(acc.unknown10);
        GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommon(2);
      }
    } else if (event.unknown0c == 2) {
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown11 = true;
      param.unknown14 = 10;
      param.unknown04 = 2;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      if (m_menuObjShop->unknownc8 != nullptr) {
        m_menuObjShop->unknownc8->release();
        m_menuObjShop->unknownc8 = nullptr;
      }
      m_menuObjShop->sendEnableEvent(acc.searchSibiling("LAY_store_action"));
      GfMenuObjUtil::playSECommonCancel();
    }
    return;
  case 0x40: {
    m_menuObjShop->unknown58 = false;
    u32 shop = m_menuObjShop->unknown24;
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_SHOP_LIST);
    if (Bdat::getVal(bdat, "ShopType", shop).valueU8 == 0 && Bdat::getVal(bdat, "ShopIcon", shop).valueU16 == 0x1ae) {
      GfMenuObjBlWeapon2::openForShop(m_menuObjShop->unknown24);
      GfMenuObjBlWeapon2::attach(m_menuObjShop->unknown570);
      m_menuObjShop->unknown248.unknown005();
      m_menuObjShop->unknown248.unknown002(&GfMenuObjShop::seqWaitLoadBlWeapon);
    } else {
      acc.setDisp(true);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown11 = true;
      param.unknown14 = 8;
      param.unknown04 = 1;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      m_menuObjShop->unknown50->clear();
      m_menuObjShop->unknown50->pickupObject(acc.unknown10, "LAY_store_item@%02d", 1);
      GfMenuItemList::ItemShopSetup setup;
      setup.m_setupParam.unknown08 = m_menuObjShop->unknown50->getSize();
      setup.m_setupParam.unknown10 = true;
      setup.unknown14 = m_menuObjShop->unknown24;
      m_menuObjShop->unknown48->setupFromShop(setup);
      m_menuObjShop->unknown48->setIndex(0);
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknown48);
      m_menuObjShop->unknown59 = true;
    }
    m_menuObjShop->setGuideText(0x3c);
    break;
  }
  case 0x42:
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    m_menuObjShop->setGuideText(0x3c);
    return;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjShop::SellListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    unknown0c = -1;
    return;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      GfMenuObject::sendOpenEvent(acc.searchChild("LAY_store_sell_filter"), 0, 0.0f);
    }
    return;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      m_menuObjShop->unknown48->setIndex(index);
      u32 row = m_menuObjShop->unknown48->getIndex(true);
      m_menuObjShop->unknown50->setIndex(row);
      m_menuObjShop->unknown59 = true;
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    return;
  }
  case 8: {
    u32 selected = event.unknown08;
    u32 type = event.unknown0c;
    if (type == 1) {
      u32 index = m_menuObjShop->unknown48->getIndex(false);
      if (!GfMenuItemUtil::canSellItem(m_menuObjShop->unknown48->getContents(index).unknown04, m_menuObjShop->unknown24)) {
        GfMenuObjUtil::playSECommon(2);
      } else {
        m_menuObjShop->openNumSelect(acc.unknown10, m_menuObjShop->unknown48->getContents(selected).unknown04, true);
        GfMenuObject::disableInput(acc.unknown10);
        GfMenuObject::sendCloseEvent(acc.searchChild("LAY_store_sell_filter"), 0, 0.0f);
        GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
        GfMenuObjUtil::playSECommonDecide();
      }
    } else if (type == 2) {
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      GfMenuObject::sendCloseEvent(acc.searchChild("LAY_store_sell_filter"), 0, 0.0f);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown11 = true;
      param.unknown14 = 10;
      param.unknown04 = 2;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      if (m_menuObjShop->unknownc8 != nullptr) {
        m_menuObjShop->unknownc8->release();
        m_menuObjShop->unknownc8 = nullptr;
      }
      m_menuObjShop->sendEnableEvent(acc.searchSibiling("LAY_store_action"));
      GfMenuObjUtil::playSECommonCancel();
    } else if (type == 0x11) {
      u32 filter = m_menuObjShop->unknown60[m_menuObjShop->unknownc0];
      GfMenuObjSort::open(acc.unknown10, acc.searchChild("TXT_store_sell_sort"), unknown010[filter], unknown10);
      GfMenuObject::disableInput(handle);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      GfMenuObject::sendCloseEvent(acc.searchChild("LAY_store_sell_filter"), 0, 0.0f);
    }
    return;
  }
  case 0x40: {
    m_menuObjShop->unknown58 = true;
    acc.setDisp(true);
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_in_l");
    param.unknown11 = true;
    param.unknown14 = 8;
    param.unknown04 = 1;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    m_menuObjShop->unknown50->clear();
    m_menuObjShop->unknown50->pickupObject(acc.unknown10, "LAY_store_sell_item@%02d", 1);
    mm::mtl::FixStr<32> name;
    if (m_menuObjShop->unknown50->getSize() != 0) {
      u32 i = 0;
      do {
        i++;
        name.format("IMG_store_sell_item_select@%02d", i);
        acc.setDispChild(false, name.c_str());
      } while (i < m_menuObjShop->unknown50->getSize());
    }
    m_menuObjShop->setupSellItemList();
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknown48);
    u16 sort = GfMenuObjSort::getSortID(11, 0);
    GfMenuObjSort::setSortLabelText(sort, acc.searchChild("TXT_store_sell_sort"));
    unknown10 = 0;
    m_menuObjShop->unknown48->sort(sort, false);
    m_menuObjShop->unknown59 = true;
    m_menuObjShop->setGuideText(0x3d);
    break;
  }
  case 0x42:
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    m_menuObjShop->setGuideText(0x3d);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknown48);
    GfMenuObject::sendOpenEvent(acc.searchChild("LAY_store_sell_filter"), 0, 0.0f);
    return;
  case 0x45: {
    m_menuObjShop->setupSellItemList();
    m_menuObjShop->unknown48->setIndex(0);
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjShop->unknown48);
    m_menuObjShop->unknown59 = true;
    u16 sort = GfMenuObjSort::getSortID(unknown010[m_menuObjShop->unknown60[m_menuObjShop->unknownc0]], 0);
    GfMenuObjSort::setSortLabelText(sort, acc.searchChild("TXT_store_sell_sort"));
    m_menuObjShop->unknown48->sort(sort, false);
    unknown10 = 0;
    return;
  }
  case 0x148:
    GfMenuObject::enableInput(handle);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuObject::sendOpenEvent(acc.searchChild("LAY_store_sell_filter"), 0, 0.0f);
    if (unknown10 != event.unknown08) {
      u16 sort = GfMenuObjSort::getSortID(unknown010[m_menuObjShop->unknown60[m_menuObjShop->unknownc0]], event.unknown08);
      m_menuObjShop->unknown48->sort(sort, false);
      unknown10 = event.unknown08;
      m_menuObjShop->unknown59 = true;
    }
    return;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjShop, 8>>(const mm::mtl::Delegate<bool()> *);
