#include "gf/menu/gf_menu_manager.h"

#include <string.h>

#include "bdat.h"
#include "execute/title/title_main.h"
#include "framework/lang_util.h"
#include "framework/resource/common_resource.h"
#include "framework/sound/sound_manager.h"
#include "fw/fw_pad.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_option.h"
#include "gf/data/gf_data_save.h"
#include "gf/data/gf_data_system.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_object_type.h"
#include "gf/event/gf_event.h"
#include "gf/game/gf_game_load.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_pad.h"
#include "gf/game/gf_game_scene.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_task_param.h"
#include "gf/game/salvage/gf_game_salvage.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/gf_mem_manager.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/call/gf_menu_call_manager.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_equip.h"
#include "gf/menu/gf_menu_fade.h"
#include "gf/menu/gf_menu_field_skill.h"
#include "gf/menu/gf_menu_flag.h"
#include "gf/menu/gf_menu_fullscreen.h"
#include "gf/menu/gf_menu_hud.h"
#include "gf/menu/gf_menu_kizunaring.h"
#include "gf/menu/gf_menu_location.h"
#include "gf/menu/gf_menu_main.h"
#include "gf/menu/gf_menu_many_objects.h"
#include "gf/menu/gf_menu_map_info.h"
#include "gf/menu/gf_menu_minimap.h"
#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_order_mgr.h"
#include "gf/menu/gf_menu_precious.h"
#include "gf/menu/gf_menu_quest.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_script_manager.h"
#include "gf/menu/gf_menu_shop.h"
#include "gf/menu/gf_menu_sound_manager.h"
#include "gf/menu/gf_menu_status.h"
#include "gf/menu/object/gf_menu_obj_action_window.h"
#include "gf/menu/object/gf_menu_obj_arts_palette.h"
#include "gf/menu/object/gf_menu_obj_balloon.h"
#include "gf/menu/object/gf_menu_obj_battle_telop.h"
#include "gf/menu/object/gf_menu_obj_bl_equip.h"
#include "gf/menu/object/gf_menu_obj_bl_kizuna_ring.h"
#include "gf/menu/object/gf_menu_obj_bl_weapon2.h"
#include "gf/menu/object/gf_menu_obj_blade_book.h"
#include "gf/menu/object/gf_menu_obj_blade_change.h"
#include "gf/menu/object/gf_menu_obj_blade_create.h"
#include "gf/menu/object/gf_menu_obj_blade_name.h"
#include "gf/menu/object/gf_menu_obj_blade_release.h"
#include "gf/menu/object/gf_menu_obj_blade_set2.h"
#include "gf/menu/object/gf_menu_obj_blade_switch.h"
#include "gf/menu/object/gf_menu_obj_btl_mdl_view.h"
#include "gf/menu/object/gf_menu_obj_button_challenge2.h"
#include "gf/menu/object/gf_menu_obj_chain_attack.h"
#include "gf/menu/object/gf_menu_obj_chain_icon.h"
#include "gf/menu/object/gf_menu_obj_chapter_telop.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_cmn_status.h"
#include "gf/menu/object/gf_menu_obj_combo_route.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_compass.h"
#include "gf/menu/object/gf_menu_obj_cylinderselect.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/menu/object/gf_menu_obj_damage_value.h"
#include "gf/menu/object/gf_menu_obj_dr_arts_set2.h"
#include "gf/menu/object/gf_menu_obj_dr_equip2.h"
#include "gf/menu/object/gf_menu_obj_dr_kizuna_ring.h"
#include "gf/menu/object/gf_menu_obj_drop_item.h"
#include "gf/menu/object/gf_menu_obj_dummy_tutorial.h"
#include "gf/menu/object/gf_menu_obj_element_eff.h"
#include "gf/menu/object/gf_menu_obj_en_book.h"
#include "gf/menu/object/gf_menu_obj_enemy_status.h"
#include "gf/menu/object/gf_menu_obj_environment_info.h"
#include "gf/menu/object/gf_menu_obj_ev_theater.h"
#include "gf/menu/object/gf_menu_obj_event_skip.h"
#include "gf/menu/object/gf_menu_obj_event_subtitle.h"
#include "gf/menu/object/gf_menu_obj_exp_get.h"
#include "gf/menu/object/gf_menu_obj_fade.h"
#include "gf/menu/object/gf_menu_obj_field_icon.h"
#include "gf/menu/object/gf_menu_obj_field_skill.h"
#include "gf/menu/object/gf_menu_obj_hana_custom.h"
#include "gf/menu/object/gf_menu_obj_hana_parts_crystal.h"
#include "gf/menu/object/gf_menu_obj_hana_parts_make.h"
#include "gf/menu/object/gf_menu_obj_hana_submenu.h"
#include "gf/menu/object/gf_menu_obj_help_hud.h"
#include "gf/menu/object/gf_menu_obj_item_list2.h"
#include "gf/menu/object/gf_menu_obj_link_jump.h"
#include "gf/menu/object/gf_menu_obj_location_telop.h"
#include "gf/menu/object/gf_menu_obj_lvup_main.h"
#include "gf/menu/object/gf_menu_obj_lvup_select.h"
#include "gf/menu/object/gf_menu_obj_main_root.h"
#include "gf/menu/object/gf_menu_obj_main_submenu.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2bg.h"
#include "gf/menu/object/gf_menu_obj_mercenary_form.h"
#include "gf/menu/object/gf_menu_obj_mercenary_report.h"
#include "gf/menu/object/gf_menu_obj_mercenary_root.h"
#include "gf/menu/object/gf_menu_obj_mercenary_top.h"
#include "gf/menu/object/gf_menu_obj_mini_game.h"
#include "gf/menu/object/gf_menu_obj_minimap2.h"
#include "gf/menu/object/gf_menu_obj_movie_layer.h"
#include "gf/menu/object/gf_menu_obj_name_select.h"
#include "gf/menu/object/gf_menu_obj_opening_telop.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_option.h"
#include "gf/menu/object/gf_menu_obj_other_cursor.h"
#include "gf/menu/object/gf_menu_obj_party_form3.h"
#include "gf/menu/object/gf_menu_obj_party_gauge.h"
#include "gf/menu/object/gf_menu_obj_party_status.h"
#include "gf/menu/object/gf_menu_obj_party_status2.h"
#include "gf/menu/object/gf_menu_obj_popup.h"
#include "gf/menu/object/gf_menu_obj_pouch2.h"
#include "gf/menu/object/gf_menu_obj_quest_list.h"
#include "gf/menu/object/gf_menu_obj_quest_log.h"
#include "gf/menu/object/gf_menu_obj_quest_reward.h"
#include "gf/menu/object/gf_menu_obj_salvage.h"
#include "gf/menu/object/gf_menu_obj_save_load2.h"
#include "gf/menu/object/gf_menu_obj_shop.h"
#include "gf/menu/object/gf_menu_obj_skip_time.h"
#include "gf/menu/object/gf_menu_obj_sort.h"
#include "gf/menu/object/gf_menu_obj_special_gauge.h"
#include "gf/menu/object/gf_menu_obj_staffroll.h"
#include "gf/menu/object/gf_menu_obj_target_cursor.h"
#include "gf/menu/object/gf_menu_obj_target_info.h"
#include "gf/menu/object/gf_menu_obj_title.h"
#include "gf/menu/object/gf_menu_obj_tutorial.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/menu/object/gf_menu_obj_world_map.h"
#include "gf/menu/object/gf_menu_obj_zone_telop.h"
#include "gf/menu/tag/gf_menu_tag_achievement.h"
#include "gf/menu/tag/gf_menu_tag_dash.h"
#include "gf/menu/tag/gf_menu_tag_enhance.h"
#include "gf/menu/tag/gf_menu_tag_homuri_name.h"
#include "gf/menu/tag/gf_menu_tag_link.h"
#include "gf/menu/tag/gf_menu_tag_number.h"
#include "gf/menu/tag/gf_menu_tag_number_money.h"
#include "gf/menu/tag/gf_menu_tag_percent.h"
#include "gf/menu/tag/gf_menu_tag_pouch.h"
#include "gf/menu/tag/gf_menu_tag_space.h"
#include "gf/menu/tag/gf_menu_tag_town_flag.h"
#include "gf/menu/tag/gf_menu_tag_undisp.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/util/gf_item_util.h"
#include "layer/layer_acc_def_obj.h"
#include "layer/layer_acc_manager.h"
#include "layer/layer_acc_obj_base.h"
#include "layer/layer_base.h"
#include "ml/dev_file_th.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mtl/alloc_handle.h"
#include "scn/scn_render_dr_sys_parm_acc.h"
#include "ui/event/ui_event_data.h"
#include "ui/font/ui_font_manager.h"
#include "ui/input/ui_input_manager.h"
#include "ui/motion/ui_motion_library.h"
#include "ui/plugin/ui_object_number_plugin.h"
#include "ui/text/ui_tag_parser.h"
#include "ui/ui_manager.h"
#include "ui/ui_object.h"
#include "ui/ui_util.h"

namespace fw {
enum LangType : u32;
enum SoundCategory : int;
} // namespace fw

namespace gf {

bool GfMenuManager::isOpenFullScreen() { return GfMenuFullScreen::isOpen(); }

bool GfMenuManager::isSwitchingFullScreen() { return GfMenuFullScreen::isSwitching(); }

void GfMenuManager::changeHUDScene(u32 scene) { GfMenuHUD::changeScene(scene); }

namespace {

// Inferred role: call menu of the chapter telop; original name unknown.
constexpr u32 MENU_UNKNOWN_68 = 68;
// Inferred role: call menu of the zone telop; original name unknown.
constexpr u32 MENU_UNKNOWN_69 = 69;
// Inferred role: call menu of the common text; original name unknown.
constexpr u32 MENU_UNKNOWN_100 = 100;
// Inferred role: call menu of the dummy tutorial; original name unknown.
constexpr u32 MENU_UNKNOWN_121 = 121;

// Inferred role: common text type that shows a precious item; original name unknown.
constexpr u32 COMMON_TEXT_UNKNOWN_11 = 11;
// Inferred role: maximum chapter number of the chapter telop; original name unknown.
constexpr u8 CHAPTER_UNKNOWN_10 = 10;

// Inferred role: UI layer of the battle model view; original name unknown.
constexpr u32 LAYER_UNKNOWN_10 = 10;
// Inferred role: UI layer of the name selection; original name unknown.
constexpr u32 LAYER_UNKNOWN_12 = 12;
// Inferred role: UI layer of the opening telop; original name unknown.
constexpr u32 LAYER_UNKNOWN_13 = 13;
// Inferred role: UI layer of the staff roll; original name unknown.
constexpr u32 LAYER_UNKNOWN_14 = 14;

// Inferred role: full screen of the main root; original name unknown.
constexpr u32 FULL_SCREEN_UNKNOWN_2 = 2;
// Inferred role: open parameter of the main root that shows the blade creation; original name unknown.
constexpr u32 MAIN_ROOT_UNKNOWN_11 = 11;
// Inferred role: open parameter of the main root that shows the save and load; original name unknown.
constexpr u32 MAIN_ROOT_UNKNOWN_53 = 53;
// Inferred role: open parameter of the main menu 2 that shows the map; original name unknown.
constexpr u32 MAINMENU2_UNKNOWN_1 = 1;
// Inferred role: open parameter of the main menu 2 that shows the system menu; original name unknown.
constexpr u32 MAINMENU2_UNKNOWN_6 = 6;
// Inferred role: open parameter of the save and load that selects the save; original name unknown.
constexpr u16 SAVE_LOAD_UNKNOWN_1 = 1;
// Inferred role: sound effect of acceptAccess; original name unknown.
constexpr u32 SE_UNKNOWN_27 = 27;
// Inferred role: language selection step that waits for the language resource to load; original name unknown.
constexpr u32 LANGUAGE_STEP_UNKNOWN_1 = 1;
// Inferred role: language selection step where the player chooses; original name unknown.
constexpr u32 LANGUAGE_STEP_UNKNOWN_2 = 2;
// Inferred role: language selection step that waits for the confirmation resource to load; original name unknown.
constexpr u32 LANGUAGE_STEP_UNKNOWN_3 = 3;
// Inferred role: language selection step where the player confirms; original name unknown.
constexpr u32 LANGUAGE_STEP_UNKNOWN_4 = 4;
// Inferred role: language selection step that releases the resources; original name unknown.
constexpr u32 LANGUAGE_STEP_UNKNOWN_5 = 5;
// Inferred role: language selection step after which the selection is done; original name unknown.
constexpr u32 LANGUAGE_STEP_UNKNOWN_6 = 6;

// Inferred role: trigger bits of the control pad read by the language selection; original names unknown.
constexpr u32 PAD_BUTTON_UNKNOWN_0 = 1 << 0;
constexpr u32 PAD_BUTTON_UNKNOWN_1 = 1 << 1;
constexpr u32 PAD_BUTTON_UNKNOWN_2 = 1 << 2;
constexpr u32 PAD_BUTTON_UNKNOWN_3 = 1 << 3;

// Inferred role: places the layer object of a loaded layout at a position, centered; original name unknown.
void unknown004(layer::LayerBase *layer, f32 x, f32 y) {
  layer::LayerAccDefObj object(layer);
  object.setCenterType(layer::LAYER_CENTER_TYPE_CENTER);
  object.setPos(x, y);
}

bool isOpenCallMenu(GfMenuManager *manager, u32 menu) {
  if (manager->m_menuCallContext == nullptr) {
    return false;
  }
  if (manager->m_menuCallContext->getState() == GfMenuCallContext::STATE_UNKNOWN_0) {
    return false;
  }
  if (manager->m_menuCallContext->isActive()) {
    return manager->m_menuCallContext->unknown10 == menu;
  }
  return false;
}

// Inferred role: refresh the quest locators of the map; original name unknown.
void unknown001() {
  GfMenuLocation::refreshLocator(0);
  GfMenuLocation::refreshLocator(1);
  GfMenuLocation::refreshLocator(3);
}

// Inferred role: close the battle popups (damage, buff, drop, exp); original name unknown.
void unknown002() {
  GfMenuObjDamageValue::closeAll();
  GfMenuObjDamageBuff::closeAll();
  GfMenuObjDropItem::closeAll();
  GfMenuObjExpGet::closeAll();
}

// Inferred role: state of a function-local static of GfMenuManager::update, only constructed; original type name unknown.
struct unknown003 {
  unknown003() : unknown00(false), unknown10(0) {}

  bool unknown00;
  u8 _01[0x10 - 0x01];
  u32 unknown10;
};

} // namespace

void GfMenuManager::qevOrderQuest(const QuestOrderParam &) { unknown001(); }

void GfMenuManager::qevCompleteQuest(const QuestCompleteParam &) {}

void GfMenuManager::qevChangeTaskState(const QuestTaskParam &param) {
  const QuestID &quest = param.m_questID;
  if (quest.unknown00 == 0 && quest.unknown02 == 0) {
    return;
  }

  GfMenuLocation::refreshLocator(0);
  GfMenuLocation::refreshLocator(1);
  if (param.unknown18 == TASK_STATE_UNKNOWN_1) {
    GfMenuObjQuestLog::completeTask(param);
    return;
  }

  if (GfGameScene::get() != nullptr && quest == GfGameScene::get()->getQuestIdForTaskLog()) {
    GfMenuObjQuestLog::updateTask();
  }
}

void GfMenuManager::qevLoadTaskState(u32 count) {
  if (count != 0) {
    unknown001();
  }
}

void GfMenuManager::qevCompleteChildQuest(const QuestCompleteChildParam &param) {
  const QuestID &quest = param.m_questID;
  if (quest.unknown00 == 0 && quest.unknown02 == 0) {
    return;
  }

  unknown001();
}

void GfMenuManager::qevChangeQuestState(const QuestStateParam &) {
  GfMenuLocation::refreshLocator(0);
  GfMenuLocation::refreshLocator(1);
}

void GfMenuManager::qevChangeCurrentQuest(const QuestChangeParam &) { unknown001(); }

void GfMenuManager::beginUpdate(const fw::UpdateInfo &info) { GfMenuAdapterManager::postUpdateAfter(info); }

// The empty statement makes the body non-trivial, which keeps the vtable pointer stores of the original (as GfGameManager::~GfGameManager).
GfMenuManager::~GfMenuManager() { ; }

GfMenuManager::GfMenuManager(const GfSetupParam &param)
    : unknown4090(false), unknown4091(false), unknown4092(false), unknown40b0(false), unknown40b8(unknown020), unknown40c0(unknown020), unknown40c8(false), unknown40c9(false), unknown40ca(false),
      unknown40cc(0), m_menuCallContext(nullptr), unknown40d8(0), m_menuMnagerPadRead(nullptr), unknown40f8(0.0f), unknown40fc(false), unknown40fd(false), unknown40fe(false), unknown40ff(false),
      unknown4100(false), unknown4101(false), unknown4104(REGION_UNKNOWN_0), unknown4108(0), unknown4110(nullptr), unknown4118(nullptr), unknown4120(nullptr), unknown4128(nullptr),
      unknown4130(nullptr), unknown4138(nullptr), unknown4140(nullptr), unknown4148(nullptr), unknown4150(0), unknown4154(0) {
  unknown4104 = ml::DevFileTh::checkValidFileBlock("bdat/jp.bin") ? REGION_UNKNOWN_0 : REGION_UNKNOWN_1;
  initialize(param);
}

void GfMenuManager::initialize(const GfSetupParam &param) {
  GfEvent::addEventCallback(this);
  GfQuestManager::addEvent(this);
  // __LINE__ must be 415 and 419 as in the original file: they are arguments of the allocations (0x71003c0a4c, 0x71003c0a94).
#line 415
  m_menuMnagerPadRead = new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfMenuMnagerPadRead;
  if (ui::UIManager::get() == nullptr) {
#line 419
    new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) ui::UIManager(m_menuMnagerPadRead, GfMemManager::get()->getMemHandle(ALLOCATOR_UNKNOWN_6));
    ui::UIManager::get()->setGameEventLisenter(this);
    ui::UIManager::get()->setUpdateCallback(this);
    ui::UIUtil::setSafeMergin(24, 24);
    if (isRegionJP()) {
      SDataOption option;
      GfGameLoad load(SAVESLOT_UNKNOWN_22);
      option.unknown001();
      load.execOptionLoadWithMicroThread(option);
      if (option.unknown00 == SAVE_UNKNOWN_237915) {
        // The saved language is kept when it is 0, 6 or 11 (bit test 0x841 in the game), else 0.
        u8 lang = option.m_sSoundUiOption._1d;
        switch (lang) {
        case 0:
        case 6:
        case 11:
          break;
        default:
          lang = 0;
          break;
        }
        SCOM_RELOAD_TEXT::create(static_cast<fw::LangType>(lang));
      } else {
        while (!selectLanguage()) {
          GfSleep(1);
        }
      }
    }
    // One loadFontSet call per arm: SimplifyCFG hoists getAllocator() out of the two last arms (the game compares the language after that call);
    // a ternary on the name gives a csel and 411 instructions.
    if (fw::LangUtil::getLangType() == 6) {
      ui::UIFontManager::get()->loadFontSet("MNU_FontSet01_cn", getAllocator(ALLOCATOR_UNKNOWN_5));
    } else if (fw::LangUtil::getLangType() == 11) {
      ui::UIFontManager::get()->loadFontSet("MNU_FontSet01_tw", getAllocator(ALLOCATOR_UNKNOWN_5));
    } else {
      ui::UIFontManager::get()->loadFontSet("MNU_FontSet01", getAllocator(ALLOCATOR_UNKNOWN_5));
    }
    ui::UIMotionLibrary::get()->add("sample");
    ui::UIObjectNumberPlugin::refreshMoneySeparetor();
    // The game builds the twelve converters through an inline helper of ui_tag_parser.h (line 83), see UITagParser::unknown001.
    ui::UITagParser::get()->unknown001<GfMenuTagUndisp>();
    ui::UITagParser::get()->unknown001<GfMenuTagNumber>();
    ui::UITagParser::get()->unknown001<GfMenuTagNumberMoney>();
    ui::UITagParser::get()->unknown001<GfMenuTagPercent>();
    ui::UITagParser::get()->unknown001<GfMenuTagLink>();
    ui::UITagParser::get()->unknown001<GfMenuTagHomuriName>();
    ui::UITagParser::get()->unknown001<GfMenuTagDash>();
    ui::UITagParser::get()->unknown001<GfMenuTagTownFlag>();
    ui::UITagParser::get()->unknown001<GfMenuTagEnhance>();
    ui::UITagParser::get()->unknown001<GfMenuTagAchievement>();
    ui::UITagParser::get()->unknown001<GfMenuTagPouch>();
    ui::UITagParser::get()->unknown001<GfMenuTagSpace>();
  }
  GfMenuBdat::initialize();
  GfMenuReference::build(param);
  GfMenuCallManager::build(param);
  GfMenuAdapterManager::build(param);
  GfMenuFade::build(param);
  GfMenuFullScreen::build(param);
  GfMenuHUD::build(param);
  GfMenuStatus::build(param);
  GfMenuEquip::build(param);
  GfMenuMain::build(param);
  GfMenuShop::build(param);
  GfMenuPrecious::build(param);
  GfMenuKizunaring::build(param);
  GfMenuQuest::build(param);
  GfMenuMinimap::build(param);
  GfMenuScriptManager::build(param);
  GfMenuFieldSkill::build(param);
  GfMenuManyObjects::build(param);
  GfMenuOrderMgr::build(param);
  GfMenuLocation::build(param);
  GfMenuMapInfo::build(param);
  GfMenuSoundManager::build(param);
  ui::UIManager::get()->preloadLayer(15);
  while (ui::UIManager::get()->isLoading()) {
    GfSleep(1);
  }
  unknown4090 = true;
  m_menuCallContext = GfMenuCallContext::create();
}

void GfMenuManager::finalize() {
  unknown4091 = true;
  ui::UIManager::get()->terminate();
  while (!ui::UIManager::get()->isTerminated()) {
    GfSleep(1);
  }
  ui::UITagParser::get()->releaseConverter();
  mm::mtl::safeRelease(m_menuCallContext);
  mm::mtl::IntrusiveList<GfMenuObject>::iterator it = unknown4098.begin();
  while (it != unknown4098.end()) {
    GfMenuObject *object = it.get();
    it = unknown4098.erase(it);
    delete object;
  }
  unknown4098.clear();
  GfMenuMapInfo::destroy();
  GfMenuLocation::destroy();
  GfMenuManyObjects::destroy();
  GfMenuOrderMgr::destroy();
  GfMenuFieldSkill::destroy();
  GfMenuScriptManager::destroy();
  GfMenuMinimap::destroy();
  GfMenuQuest::destroy();
  GfMenuKizunaring::destroy();
  GfMenuPrecious::destroy();
  GfMenuShop::destroy();
  GfMenuMain::destroy();
  GfMenuEquip::destroy();
  GfMenuStatus::destroy();
  GfMenuHUD::destroy();
  GfMenuFullScreen::destroy();
  GfMenuFade::destroy();
  GfMenuAdapterManager::destroy();
  GfMenuCallManager::destroy();
  GfMenuReference::destroy();
  GfMenuSoundManager::destroy();
  if (ui::UIManager::get() != nullptr) {
    delete ui::UIManager::get();
    GfSleep(3);
    ui::UIUtil::destoryAllocator();
  }
  if (m_menuMnagerPadRead != nullptr) {
    delete m_menuMnagerPadRead;
    m_menuMnagerPadRead = nullptr;
  }
  GfQuestManager::removeEvent(this);
  GfEvent::removeEventCallback(this);
  unknown4090 = false;
}

void GfMenuManager::update(const fw::UpdateInfo &) {
  if (get() != nullptr) {
    static unknown003 s_unknown;
  }
}

void GfMenuManager::build(const GfSetupParam &param) {
  // __LINE__ must be 347 as in the original file: it is an argument of the allocation.
#line 347
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfMenuManager(param);
}

void GfMenuManager::destroy() {
  GfMenuManager *manager = get();
  manager->finalize();
  delete manager;
}

bool GfMenuManager::isInitialized() {
  GfMenuManager *manager = get();
  if (manager == nullptr || !manager->unknown4090 || manager->unknown40b0) {
    return false;
  }
  return GfMenuReference::isInitialized() && GfMenuCallManager::isInitialized() && GfMenuAdapterManager::isInitialized() && GfMenuFade::isInitialized() && GfMenuFullScreen::isInitialized() &&
         GfMenuHUD::isInitialized() && GfMenuStatus::isInitialized() && GfMenuEquip::isInitialized() && GfMenuMain::isInitialized() && GfMenuShop::isInitialized() && GfMenuPrecious::isInitialized() &&
         GfMenuKizunaring::isInitialized() && GfMenuQuest::isInitialized() && GfMenuMinimap::isInitialized() && GfMenuScriptManager::isInitialized() && GfMenuFieldSkill::isInitialized() &&
         GfMenuManyObjects::isInitialized() && GfMenuOrderMgr::isInitialized() && GfMenuLocation::isInitialized() && GfMenuMapInfo::isInitialized() && GfMenuSoundManager::isInitialized();
}

bool GfMenuManager::isRegionJP() {
  if (get() != nullptr) {
    return get()->unknown4104 == REGION_UNKNOWN_0;
  }
  return false;
}

bool GfMenuManager::selectLanguage() {
  switch (unknown4108) {
  case 0: {
    mm::mtl::FixStr<128> fileName;
    ui::UIUtil::makeMenuImageFileName(fileName, "mnu001_langage");
    mm::mtl::safeRelease(unknown4110);
    unknown4110 = fw::CommonResource::request(ui::UIUtil::getResourceAllocator(), fileName.c_str(), 10, true);
    ui::UIUtil::makeMenuImageFileName(fileName, "mnu001_langage_caution");
    mm::mtl::safeRelease(unknown4120);
    unknown4120 = fw::CommonResource::request(ui::UIUtil::getResourceAllocator(), fileName.c_str(), 10, true);
    ui::UIUtil::makeMenuImageFileName(fileName, "mnu001_langage_select");
    mm::mtl::safeRelease(unknown4130);
    unknown4130 = fw::CommonResource::request(ui::UIUtil::getResourceAllocator(), fileName.c_str(), 10, true);
    ui::UIUtil::makeMenuImageFileName(fileName, "mnu001_langage_select_cn");
    mm::mtl::safeRelease(unknown4138);
    unknown4138 = fw::CommonResource::request(ui::UIUtil::getResourceAllocator(), fileName.c_str(), 10, true);
    ui::UIUtil::makeMenuImageFileName(fileName, "mnu001_langage_select_tw");
    mm::mtl::safeRelease(unknown4140);
    unknown4140 = fw::CommonResource::request(ui::UIUtil::getResourceAllocator(), fileName.c_str(), 10, true);
    unknown4108 = LANGUAGE_STEP_UNKNOWN_1;
    return false;
  }
  case LANGUAGE_STEP_UNKNOWN_1:
    if (!unknown4110->valid()) {
      return false;
    }
    if (unknown4120->valid()) {
      layer::LayerAccManager layerAcc;
      mm::mtl::safeRelease(unknown4118);
      unknown4118 = layerAcc.createObj(unknown4110->getAssetData());
      unknown004(unknown4118, 640.0f, 300.0f);
      if (fw::LangUtil::getLangType() == 0) {
        mm::mtl::safeRelease(unknown4128);
        unknown4128 = layerAcc.createObj(unknown4120->getAssetData());
        unknown004(unknown4128, 640.0f, 470.0f);
      }
      unknown4108 = LANGUAGE_STEP_UNKNOWN_2;
    }
    return false;
  case LANGUAGE_STEP_UNKNOWN_2: {
    const fw::PadData *pad = &fw::PadManager::getControlPadData(0);
    layer::LayerAccDefObj layout(unknown4118);
    layout.setDisp(true);
    if (unknown4128 != nullptr) {
      layer::LayerAccDefObj caution(unknown4128);
      caution.setDisp(true);
    }
    u32 trigger = pad->unknown04;
    bool isSelected = false;
    if ((trigger & PAD_BUTTON_UNKNOWN_3) != 0) {
      unknown4150 = 0;
      isSelected = true;
    } else if ((trigger & PAD_BUTTON_UNKNOWN_0) != 0) {
      unknown4150 = 1;
      isSelected = true;
    } else if ((trigger & PAD_BUTTON_UNKNOWN_1) != 0) {
      unknown4150 = 2;
      isSelected = true;
    }
    if (isSelected) {
      layout.setDisp(false);
      if (unknown4128 != nullptr) {
        layer::LayerAccDefObj caution(unknown4128);
        caution.setDisp(false);
      }
      unknown4108 = LANGUAGE_STEP_UNKNOWN_3;
      fw::SoundManager::get()->playSe(1, nullptr, 1.0f, static_cast<fw::SoundCategory>(0));
    }
    return false;
  }
  case LANGUAGE_STEP_UNKNOWN_3: {
    fw::CommonResource *confirm = unknown4150 == 1 ? unknown4140 : (unknown4150 == 2 ? unknown4138 : unknown4130);
    if (confirm != nullptr && confirm->valid()) {
      layer::LayerAccManager layerAcc;
      mm::mtl::safeRelease(unknown4148);
      unknown4148 = layerAcc.createObj(confirm->getAssetData());
      unknown004(unknown4148, 640.0f, 360.0f);
      unknown4108 = LANGUAGE_STEP_UNKNOWN_4;
    }
    return false;
  }
  case LANGUAGE_STEP_UNKNOWN_4: {
    const fw::PadData *pad = &fw::PadManager::getControlPadData(0);
    if ((pad->unknown04 & PAD_BUTTON_UNKNOWN_2) == 0) {
      if ((pad->unknown04 & PAD_BUTTON_UNKNOWN_1) == 0) {
        return false;
      }
      layer::LayerAccDefObj layout(unknown4148);
      layout.setDisp(false);
      fw::SoundManager::get()->playSe(2, nullptr, 1.0f, static_cast<fw::SoundCategory>(0));
      unknown4108 = LANGUAGE_STEP_UNKNOWN_2;
      return false;
    }
    switch (unknown4150) {
    case 0:
      SCOM_RELOAD_TEXT::create(static_cast<fw::LangType>(0));
      break;
    case 1:
      SCOM_RELOAD_TEXT::create(static_cast<fw::LangType>(11));
      break;
    case 2:
      SCOM_RELOAD_TEXT::create(static_cast<fw::LangType>(6));
      break;
    }
    fw::SoundManager::get()->playSe(1, nullptr, 1.0f, static_cast<fw::SoundCategory>(0));
    unknown4108 = LANGUAGE_STEP_UNKNOWN_5;
    return false;
  }
  case LANGUAGE_STEP_UNKNOWN_5:
    mm::mtl::safeRelease(unknown4140);
    mm::mtl::safeRelease(unknown4138);
    mm::mtl::safeRelease(unknown4130);
    mm::mtl::safeRelease(unknown4148);
    mm::mtl::safeRelease(unknown4120);
    mm::mtl::safeRelease(unknown4128);
    mm::mtl::safeRelease(unknown4110);
    mm::mtl::safeRelease(unknown4118);
    unknown4108 = LANGUAGE_STEP_UNKNOWN_6;
    return false;
  default:
    return true;
  }
}

// The counter is an int: with a u32 counter GVN applies load PRE and the reloads of the previous state become word loads through phis (the
// shape of the copy inlined into postUpdate), where the game's standalone function reloads it byte by byte (ldrb).
void GfMenuManager::updateBattleState() {
  if (!get()->unknown4091) {
    for (int state = 0; state < 8; state++) {
      bool isEnable = unknown40dc.test(state);
      if (isEnable != unknown40e0.test(state)) {
        changeBattleState(state, isEnable);
      }
    }
    unknown40e0 = unknown40dc;
  }
}

void GfMenuManager::changeBattleState(u32 state, bool isEnable) {
  switch (state) {
  case 0:
    if (isEnable) {
      unknown40e4.set(0);
      unknown40e4.set(2, false);
      unknown40e4.set(3, false);
    } else {
      unknown40e4.set(0, false);
      if (!unknown40dc.test(1) && unknown40ca) {
        unknown40e4.set(2);
        unknown40e4.set(3);
      }
    }
    break;
  case 1:
    if (isEnable) {
      unknown40e4.set(2, false);
      unknown40e4.set(3, false);
    } else if (!unknown40dc.test(0) && unknown40ca) {
      unknown40e4.set(2);
      unknown40e4.set(3);
    }
    break;
  case 3:
    unknown40e4.set(4, isEnable);
    break;
  case 4:
    if (isEnable) {
      GfMenuObjBladeChange::enableAwakening(true);
    } else {
      GfMenuObjBladeChange::enableAwakening(false);
    }
    break;
  case 6:
    if (isEnable) {
      unknown40e4.set(0, false);
    } else if (unknown40dc.test(0)) {
      unknown40e4.set(0);
    }
    break;
  case 7:
    unknown40e4.set(5, isEnable);
    break;
  default:
    break;
  }
}

void GfMenuManager::updateHudState() {
  if (!get()->unknown4091) {
    for (u32 hud = 0; hud < 6; hud++) {
      u32 flags = unknown40e4.unknown001(0);
      u32 mask = 1UL << hud;
      bool isEnable = (flags & mask) != 0;
      if (isEnable != unknown40e8.test(hud)) {
        switch (hud) {
        case 0:
          if (isEnable) {
            GfMenuObjArtsPalette::open();
            GfMenuObjPartyGauge::open();
            if (GfMenuObjUtil::isLeaderBladeEnable()) {
              GfMenuObjBladeChange::open();
              GfMenuObjSpecialGauge::open();
            }
            GfMenuObjPartyStatus::open(true);
          } else {
            GfMenuObjArtsPalette::close();
            if (!unknown40ca || !unknown40dc.test(6)) {
              GfMenuObjPartyGauge::close();
            }
            if (GfMenuObjUtil::isLeaderBladeEnable()) {
              GfMenuObjBladeChange::close();
              GfMenuObjSpecialGauge::close();
            }
            GfMenuObjPartyStatus::close(false);
          }
          break;
        case 1:
          if (isEnable) {
            GfMenuObjPartyStatus::open(false);
            GfMenuObjTargetInfo::disp(true);
            GfMenuObjTargetCursor::disp(true);
            GfMenuObjFieldIcon::dispAll(true);
            GfMenuObjOtherCursor::disp(true);
            GfMenuObjActionWindow::disp(true);
            GfMenuObjEnemyStatus::disp(true);
          } else {
            GfMenuObjPartyStatus::close(true);
            GfMenuObjTargetInfo::disp(false);
            GfMenuObjTargetCursor::disp(false);
            GfMenuObjFieldIcon::dispAll(false);
            GfMenuObjOtherCursor::disp(false);
            GfMenuObjActionWindow::disp(false);
            GfMenuObjEnemyStatus::disp(false);
            GfMenuObjLocationTelop::close();
          }
          break;
        case 2:
          if (isEnable) {
            GfMenuObjCompass::open();
            GfMenuObjMinimap2::open();
            GfMenuObjEnvironmentInfo::open();
            GfMenuObjTargetInfo::dispAllOther(true);
            GfMenuObjTargetInfo::dispAllSymbol(true);
            GfMenuObjFieldIcon::dispAll(true);
            GfMenuObjHelpHud::enable();
          } else {
            GfMenuObjCompass::close();
            GfMenuObjMinimap2::close();
            GfMenuObjEnvironmentInfo::close();
            GfMenuObjTargetInfo::dispAllOther(false);
            GfMenuObjTargetInfo::dispAllSymbol(false);
            GfMenuObjFieldIcon::dispAll(false);
            GfMenuObjHelpHud::disable();
          }
          break;
        case 3:
          if (isEnable) {
            GfMenuObjQuestLog::openLog();
            GfMenuObjBladeSwitch::setActive(true);
            GfMenuObjPopup::continuePickup(0);
          } else {
            GfMenuObjQuestLog::closeLog();
            GfMenuObjBladeSwitch::setActive(false);
            GfMenuObjPopup::pausePickup();
          }
          break;
        case 4:
          if (isEnable) {
            GfMenuObjTargetInfo::disp(false);
            GfMenuObjComboRoute::disp(false);
            GfMenuObjPartyGauge::disp(false);
          } else {
            GfMenuObjTargetInfo::disp(true);
            GfMenuObjComboRoute::disp(true);
            GfMenuObjPartyGauge::disp(true);
          }
          break;
        case 5:
          if (unknown40dc.test(0) || unknown40dc.test(1)) {
            if (isEnable) {
              GfMenuObjEnemyStatus::disp(false);
              GfMenuObjComboRoute::disp(false);
              GfMenuObjPartyStatus2::disp(false);
              GfMenuObjPartyGauge::disp(false);
            } else {
              GfMenuObjEnemyStatus::disp(true);
              GfMenuObjComboRoute::disp(true);
              GfMenuObjPartyStatus2::disp(true);
              GfMenuObjPartyGauge::disp(true);
            }
          } else {
            GfMenuObjEnemyStatus::disp(false);
            GfMenuObjComboRoute::disp(false);
            GfMenuObjPartyStatus2::disp(false);
            GfMenuObjPartyGauge::disp(false);
          }
          break;
        }
      }
    }
    unknown40e8 = unknown40e4;
  }
}

bool GfMenuManager::isFading(u32 fade) {
  if (get() != nullptr && get()->unknown4090) {
    return GfMenuFade::isFading(fade);
  }
  return false;
}

bool GfMenuManager::isFading() {
  // The game tests the manager once before the loop: the first fade's test returns false at once (0x71003c26c4-0x71003c26d0) while a
  // failed test of the second fade goes on to the third (0x71003c26f0).
  if (get() != nullptr && get()->unknown4090) {
    for (u32 i = 0; i < 3; i++) {
      if (isFading(i)) {
        return true;
      }
    }
  }
  return false;
}

void GfMenuManager::getFadeColor(u32 fade, mm::Col4 &color) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && !manager->unknown4091) {
    GfMenuFade::getFadeColor(fade, color);
  }
}

void GfMenuManager::initOptionData(SDataOption &option) { GfMenuObjOption::initOptionData(option); }

void GfMenuManager::applyGammaCorrectValue(f32 value) {
  f32 gamma = value + value + 1.2f;
  layer::LayerAccManager layerAcc;
  layerAcc.setGamma(gamma);
  ml::ScnRenderDrSysParmAcc renderParam;
  renderParam.setGamma(gamma);
}

void GfMenuManager::applyOptionData(const SDataOption &option) { applyGammaCorrectValue(static_cast<f32>(option.m_sSoundUiOption._1a) / unknown005); }

void GfMenuManager::setupGame() {
  if (GfMenuFlag::get1(0x31) == 0) {
    GfMenuFlag::set1(0x28, 1);
    GfMenuFlag::set1(0x29, 1);
    GfMenuFlag::set1(0x2a, 0);
    GfMenuFlag::set1(0x2b, 1);
    GfMenuFlag::set1(0x2c, 1);
    GfMenuFlag::set1(0x2d, 0);
    GfMenuFlag::set1(0x2e, 1);
    GfMenuFlag::set1(0x2f, 1);
    GfMenuFlag::set1(0x30, 1);
    GfMenuFlag::set1(0x31, 1);
  }
  for (int flag = 0x3b; flag < 0x50; flag++) {
    mm::mtl::FixedVector<GfItem, 1024> items;
    GfItemUtil::getInfo(items, static_cast<ItemType::Type>(flag - 0x3a), false);
    if (!items.empty()) {
      GfMenuFlag::set1(flag, 1);
    }
  }
  GfMenuObjPopup::closeAll();
}

f32 GfMenuManager::getUpdateDT() {
  GfMenuManager *manager = get();
  f32 updateDT = 0.0f;
  if (manager != nullptr && manager->unknown4090) {
    updateDT = manager->unknown40f8;
  }
  return updateDT;
}

GF_OBJ_HANDLE *GfMenuManager::getTargetObjHandle() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return unknown020;
  }
  if (manager->unknown4090) {
    return manager->unknown40b8;
  }
  return unknown020;
}

GF_OBJ_HANDLE *GfMenuManager::getAccessObjHandle() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return unknown020;
  }
  if (manager->unknown4090) {
    return manager->unknown40c0;
  }
  return unknown020;
}

bool GfMenuManager::isTargetChanged() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return false;
  }
  if (manager->unknown4090) {
    return manager->unknown40c8;
  }
  return false;
}

bool GfMenuManager::isAccessChanged() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return false;
  }
  if (manager->unknown4090) {
    return manager->unknown40c9;
  }
  return false;
}

u32 GfMenuManager::getCurCameraType() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return 0;
  }
  if (manager->unknown4090) {
    return manager->unknown40cc;
  }
  return 0;
}

// Evidence: 1.0.0 0x71003c35f4 (1632 instructions) and its non-virtual thunk 0x71003c4f70. Event 5 creates the menu object whose layout the UI object
// handle names: a chain of 92 strcmp calls on the object name (the layout names, in the game's order) picks the class. The line argument of each
// allocation is the line of the original new expression, so it is a number (as the literal 227 of gf_field_mapse.cpp, and the #line of build()); the
// original lines are four apart, with gaps for objects the game does not hold. Event 6 finalizes the object with that handle, and clears the open flag of
// the three layers that have one. The loop reads the node through get(): the iterator's operator-> and operator* carry MM_ASSERT(m_node), which the
// game's loop does not show (1643 instructions against 1631 with `it->` and with a range for; 1631 with get(), measured).
void GfMenuManager::reciveEvent(const ui::EventData &event, u32 handle) {
  switch (event.unknown00) {
  case 5: {
    const char *name = ui::UIUtil::getObject(handle)->unknowna0.c_str();
    GfMenuObject *object = nullptr;
    if (strcmp(name, "mnu025_fade") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2047, 8) GfMenuObjFade(handle);
    } else if (strcmp(name, "mnu010_mainroot") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2051, 8) GfMenuObjMainRoot(handle);
    } else if (strcmp(name, "mnu001_title") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2059, 8) GfMenuObjTitle(handle);
    } else if (strcmp(name, "mnu036_eventsubtitle") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2063, 8) GfMenuObjEventSubtitle(handle);
    } else if (strcmp(name, "mnu002_balloon") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2067, 8) GfMenuObjBalloon(handle);
    } else if (strcmp(name, "mnu030_fieldtarget_cursor") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2071, 8) GfMenuObjTargetCursor(handle);
    } else if (strcmp(name, "mnu030_fieldtarget_cursor_other") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2075, 8) GfMenuObjOtherCursor(handle);
    } else if (strcmp(name, "mnu030_actionwindow") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2079, 8) GfMenuObjActionWindow(handle);
    } else if (strcmp(name, "mnu030_fieldtarget_info") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2083, 8) GfMenuObjTargetInfo(handle);
    } else if (strcmp(name, "mnu030_enemystatus") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2087, 8) GfMenuObjEnemyStatus(handle);
    } else if (strcmp(name, "mnu035_locationtelop2") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2107, 8) GfMenuObjLocationTelop(handle);
    } else if (strcmp(name, "mnu040_environmentinfo") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2111, 8) GfMenuObjEnvironmentInfo(handle);
    } else if (strcmp(name, "mnu004_palette") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2115, 8) GfMenuObjArtsPalette(handle);
    } else if (strcmp(name, "mnu004_gauge") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2123, 8) GfMenuObjSpecialGauge(handle);
    } else if (strcmp(name, "mnu003_dropitem") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2127, 8) GfMenuObjDropItem(handle);
    } else if (strcmp(name, "mnu029_fieldskill") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2131, 8) GfMenuObjFieldSkill(handle);
    } else if (strcmp(name, "mnu007_damage") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2139, 8) GfMenuObjDamageValue(handle);
    } else if (strcmp(name, "mnu007_buff") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2143, 8) GfMenuObjDamageBuff(handle);
    } else if (strcmp(name, "mnu055_blade_create") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2147, 8) GfMenuObjBladeCreate(handle);
    } else if (strcmp(name, "mnu055_blade_name") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2151, 8) GfMenuObjBladeName(handle);
    } else if (strcmp(name, "mnu041_eventskip") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2155, 8) GfMenuObjEventSkip(handle);
    } else if (strcmp(name, "mnu037_bladechange") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2159, 8) GfMenuObjBladeChange(handle);
    } else if (strcmp(name, "mnu034_partystatus") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2167, 8) GfMenuObjPartyStatus(handle);
    } else if (strcmp(name, "mnu009_expget") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2179, 8) GfMenuObjExpGet(handle);
    } else if (strcmp(name, "mnu999_chainicon") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2187, 8) GfMenuObjChainIcon(handle);
    } else if (strcmp(name, "mnu030_elem_eff") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2191, 8) GfMenuObjElementEff(handle);
    } else if (strcmp(name, "mnu045_compass") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2195, 8) GfMenuObjCompass(handle);
    } else if (strcmp(name, "mnu050_chapter_telop") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2199, 8) GfMenuObjChapterTelop(handle);
    } else if (strcmp(name, "mnu092_zone_telop") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2203, 8) GfMenuObjZoneTelop(handle);
    } else if (strcmp(name, "mnu064_cylinderselect") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2207, 8) GfMenuObjCylinderSelect(handle);
    } else if (strcmp(name, "mnu051_operation_info") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2211, 8) GfMenuObjOperationInfo(handle);
    } else if (strcmp(name, "mnu052_link_jump") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2219, 8) GfMenuObjLinkJump(handle);
    } else if (strcmp(name, "mnu200_minigame") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2223, 8) GfMenuObjMiniGame(handle);
    } else if (strcmp(name, "mnu032_buttonchallenge") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2231, 8) GfMenuObjButtonChallenge2(handle);
    } else if (strcmp(name, "mnu062_battle_telop") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2239, 8) GfMenuObjBattleTelop(handle);
    } else if (strcmp(name, "mnu066_movie_layer") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2247, 8) GfMenuObjMovieLayer(handle);
    } else if (strcmp(name, "mnu064_salvage") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2251, 8) GfMenuObjSalvage(handle);
    } else if (strcmp(name, "mnu065_chain_attack") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2255, 8) GfMenuObjChainAttack(handle);
    } else if (strcmp(name, "mnu067_party_gauge") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2259, 8) GfMenuObjPartyGauge(handle);
    } else if (strcmp(name, "mnu085_shop") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2271, 8) GfMenuObjShop(handle);
    } else if (strcmp(name, "mnu031_overheadicon") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2275, 8) GfMenuObjFieldIcon(handle);
    } else if (strcmp(name, "mnu034_partystatus2") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2323, 8) GfMenuObjPartyStatus2(handle);
    } else if (strcmp(name, "mnu074_comboroot") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2327, 8) GfMenuObjComboRoute(handle);
    } else if (strcmp(name, "mnu075_main_menu") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2331, 8) GfMenuObjMainMenu2(handle);
    } else if (strcmp(name, "mnu077_main_menu_bg") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2335, 8) GfMenuObjMainMenu2BG(handle);
    } else if (strcmp(name, "mnu076_char_menu") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2339, 8) GfMenuObjCharSelect(handle);
    } else if (strcmp(name, "mnu082_ptform") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2343, 8) GfMenuObjPartyForm3(handle);
    } else if (strcmp(name, "mnu084_dr_equip") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2347, 8) GfMenuObjDrEquip2(handle);
    } else if (strcmp(name, "mnu087_dialog") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2351, 8) GfMenuObjCommonText(handle);
    } else if (strcmp(name, "mnu088_dr_arts_set") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2355, 8) GfMenuObjDrArtsSet2(handle);
    } else if (strcmp(name, "mnu089_dr_kizuna_ring") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2359, 8) GfMenuObjDrKizunaRing(handle);
    } else if (strcmp(name, "mnu086_blade_set") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2363, 8) GfMenuObjBladeSet2(handle);
    } else if (strcmp(name, "mnu081_quest_log") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2367, 8) GfMenuObjQuestLog(handle);
    } else if (strcmp(name, "mnu201_btl_mdl_view") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2371, 8) GfMenuObjBtlMdlView(handle);
      unknown40fd = true;
    } else if (strcmp(name, "mnu083_cmn_status") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2380, 8) GfMenuObjCmnStatus(handle);
    } else if (strcmp(name, "mnu071_blade_weapon") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2384, 8) GfMenuObjBlWeapon2(handle);
    } else if (strcmp(name, "mnu072_blade_orb") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2388, 8) GfMenuObjBlEquip(handle);
    } else if (strcmp(name, "mnu089_bl_kizuna_ring") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2392, 8) GfMenuObjBlKizunaRing(handle);
    } else if (strcmp(name, "mnu018_world_map") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2396, 8) GfMenuObjWorldMap(handle);
    } else if (strcmp(name, "mnu018_skip_time") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2404, 8) GfMenuObjSkipTime(handle);
    } else if (strcmp(name, "mnu048_itemlist_main") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2412, 8) GfMenuObjItemList2(handle);
    } else if (strcmp(name, "mnu070_pouch_main") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2416, 8) GfMenuObjPouch2(handle);
    } else if (strcmp(name, "mnu076_hana_submenu") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2420, 8) GfMenuObjHanaSubmenu(handle);
    } else if (strcmp(name, "mnu091_hana_main2") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2424, 8) GfMenuObjHanaCustom(handle);
    } else if (strcmp(name, "mnu091_parts_make2") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2428, 8) GfMenuObjHanaPartsMake(handle);
    } else if (strcmp(name, "mnu091_parts_recrystal") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2432, 8) GfMenuObjHanaPartsCrystal(handle);
    } else if (strcmp(name, "mnu020_quest_list") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2440, 8) GfMenuObjQuestList(handle);
    } else if (strcmp(name, "mnu020_quest_reward") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2444, 8) GfMenuObjQuestReward(handle);
    } else if (strcmp(name, "mnu090_mercenary_root") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2448, 8) GfMenuObjMercenaryRoot(handle);
    } else if (strcmp(name, "mnu090_mercenary_top") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2452, 8) GfMenuObjMercenaryTop(handle);
    } else if (strcmp(name, "mnu090_mercenary_form") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2456, 8) GfMenuObjMercenaryForm(handle);
    } else if (strcmp(name, "mnu090_mercenary_report") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2460, 8) GfMenuObjMercenaryReport(handle);
    } else if (strcmp(name, "mnu069_tutorial") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2464, 8) GfMenuObjTutorial(handle);
    } else if (strcmp(name, "mnu079_event_theater") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2468, 8) GfMenuObjEvTheater(handle);
    } else if (strcmp(name, "mnu061_inn_main") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2472, 8) GfMenuObjLvupMain(handle);
    } else if (strcmp(name, "mnu061_lv_setup") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2476, 8) GfMenuObjLvupSelect(handle);
    } else if (strcmp(name, "mnu094_submenu_book") == 0 || strcmp(name, "mnu094_submenu_crystal") == 0 || strcmp(name, "mnu094_submenu_system") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2482, 8) GfMenuObjMainSubmenu(handle);
    } else if (strcmp(name, "mnu095_blade_release") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2486, 8) GfMenuObjBladeRelease(handle);
    } else if (strcmp(name, "mnu021_blade_book") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2490, 8) GfMenuObjBladeBook(handle);
    } else if (strcmp(name, "mnu022_en_book") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2494, 8) GfMenuObjEnBook(handle);
    } else if (strcmp(name, "mnu096_blade_switch") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2498, 8) GfMenuObjBladeSwitch(handle);
    } else if (strcmp(name, "mnu093_minimap") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2502, 8) GfMenuObjMinimap2(handle);
    } else if (strcmp(name, "mnu033_save2") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2506, 8) GfMenuObjSaveLoad2(handle);
    } else if (strcmp(name, "mnu046_popup_window") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2510, 8) GfMenuObjPopup(handle);
    } else if (strcmp(name, "mnu080_option") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2514, 8) GfMenuObjOption(handle);
    } else if (strcmp(name, "mnu100_name_select") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2518, 8) GfMenuObjNameSelect(handle);
    } else if (strcmp(name, "mnu101_sort") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2522, 8) GfMenuObjSort(handle);
    } else if (strcmp(name, "mnu101_opening_telop") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2526, 8) GfMenuObjOpeningTelop(handle);
    } else if (strcmp(name, "mnu102_help_hud") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2530, 8) GfMenuObjHelpHud(handle);
    } else if (strcmp(name, "mnu103_staffroll") == 0) {
      object = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, 2534, 8) GfMenuObjStaffroll(handle);
    }
    if (object != nullptr) {
      object->unknown20 = event.unknown0c;
      unknown4098.push_back(object);
      unknown40b0 = true;
    }
    break;
  }
  case 6:
    for (auto it = unknown4098.begin(); it != unknown4098.end(); ++it) {
      GfMenuObject *object = it.get();
      if (object->unknown18 == handle) {
        object->finalize();
        switch (object->unknown20) {
        case LAYER_UNKNOWN_10:
          unknown40fd = false;
          break;
        case LAYER_UNKNOWN_12:
          unknown40fe = false;
          break;
        case LAYER_UNKNOWN_13:
          unknown40ff = false;
          break;
        }
      }
    }
    break;
  }
  GfMenuFade::reciveEvent(event, handle);
  GfMenuFullScreen::reciveUIEvent(event, handle);
  GfMenuHUD::reciveUIEvent(event, handle);
  GfMenuCallManager::reciveUIEvent(event, handle);
}

void GfMenuManager::gevMapjump(GEV, const MapjumpCallbackInfo &) {
  GfMenuObjComboRoute::close();
  GfMenuObjPartyGauge::close();
}

void GfMenuManager::gevAccessTarget(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  if (!acc.isValid()) {
    GfMenuObjActionWindow::close();
    if (unknown40c0 != unknown020) {
      unknown40c9 = true;
    }
    unknown40c0 = unknown020;
  } else {
    GfMenuObjActionWindow::OpenParam param;
    param.unknown00 = handle;
    param.unknown08 = 4;
    GfMenuObjActionWindow::open(param);
    if (unknown40c0 != handle) {
      unknown40c9 = true;
    }
    unknown40c0 = handle;
  }
}

void GfMenuManager::gevChangeTarget(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  if (!acc.isValid() || acc.getType() != OBJECT_TYPE_ENEMY) {
    GfMenuReference::setPartyStatusLock(0, false);
    GfMenuObjPartyStatus::close(false);
    GfMenuObjEnemyStatus::close();
  } else {
    GfMenuObjEnemyStatus::OpenParam param;
    param.m_GF_OBJ_HANDLE = handle;
    GfMenuObjEnemyStatus::open(param);
    GfMenuReference::setPartyStatusLock(0, true);
    GfMenuObjPartyStatus::open(true);
  }

  if (unknown40b8 != handle) {
    unknown40c8 = true;
  }
  unknown40b8 = handle;
}

void GfMenuManager::checkElementCombo() {
  GF_OBJ_HANDLE *handle = getTargetObjHandle();
  if (handle == unknown020) {
    return;
  }
  GfObjAcc acc(handle);
  if (acc.getType() != OBJECT_TYPE_ENEMY) {
    return;
  }
  GfObjProperty *property = GfObjUtil::getProperty(handle);
  if (property == nullptr) {
    return;
  }
  GfObjPropertyEnemy *enemy = property->getEnemy();
  if (enemy == nullptr) {
    return;
  }
  bool isCombo = enemy->unknowndc != 0;
  if (unknown40fc != isCombo) {
    if (isCombo) {
      GfMenuObjComboRoute::open();
    } else {
      GfMenuObjComboRoute::close();
    }
    unknown40fc = isCombo;
  }
}

void GfMenuManager::gevCameraControl(u32 type) { unknown40cc = type; }

void GfMenuManager::gevBattleStart() {
  GfMenuObjEnemyStatus::disp(true);
  GfMenuObjComboRoute::disp(true);
  GfMenuObjPartyGauge::disp(true);
  setBattleState(0, true);
}

void GfMenuManager::gevBattleEnd() {
  unknown40dc.clear();
  GfMenuReference::setChainNum(0);
  GfMenuObjComboRoute::close();
  GfMenuObjPartyGauge::close();
}

void GfMenuManager::gevPlayEvent(GEV event, u32) {
  if (GfMenuFullScreen::isOpen()) {
    return;
  }

  switch (event) {
  case GEV_UNKNOWN_11:
    unknown40dc.clear();
    unknown40ca = false;
    GfMenuObjPartyGauge::close();
    GfMenuObjPartyStatus::close(true);
    GfMenuObjComboRoute::close();
    GfMenuObjChainAttack::closeResult();
    break;
  case GEV_UNKNOWN_12:
    if (ui::UIInputManager::get() != nullptr) {
      ui::UIInputManager::get()->enable();
    }
    break;
  case GEV_UNKNOWN_13:
    unknown002();
    GfMenuObjPartyGauge::close();
    GfMenuObjChainAttack::closeResult();
    // fallthrough
  case GEV_UNKNOWN_9:
    GfMenuObjComboRoute::close();
    GfMenuObjPartyStatus::close(true);
    break;
  default:
    break;
  }
}

void GfMenuManager::gevSalvageStateChange(u32 state) {
  switch (state) {
  case GfGameSalvage::STATE_UNKNOWN_3:
    unknown40e4.set(1, false);
    unknown40e4.set(2, false);
    break;
  case GfGameSalvage::STATE_UNKNOWN_4:
    GfMenuObjEnvironmentInfo::close();
    break;
  case GfGameSalvage::STATE_UNKNOWN_6:
    unknown002();
    break;
  case GfGameSalvage::STATE_UNKNOWN_20:
    unknown40e4.set(1);
    unknown40e4.set(2);
    break;
  default:
    break;
  }
}

void GfMenuManager::gevPlayerControl(GEV event) {
  if (event == GEV_UNKNOWN_15) {
    GfMenuReference::clearPartyStatusLock();
    unknown40e4.set(1, false);
    unknown40e4.set(2, false);
    unknown40e4.set(3, false);
    unknown40ca = false;
  } else if (event == GEV_UNKNOWN_14) {
    GfMenuMapInfo::setCurrentMap(GfGameManager::getMapID());
    unknown40e4.set(1);
    if (!unknown40dc.test(0)) {
      unknown40e4.set(3);
    }

    if (!unknown40dc.test(0) && !unknown40dc.test(1)) {
      unknown40e4.set(2);
    }

    unknown40ca = true;
    GfMenuObjPartyStatus2::disp(true);
    if (ui::UIInputManager::get() != nullptr) {
      ui::UIInputManager::get()->enable();
    }
  }
}

void GfMenuManager::gevItemAdd(u32 item, int count) {
  if (count <= 0) {
    return;
  }

  ItemType::Type type = GfDataItem::getItemType(item);
  if (type >= ItemType::ITEM_TYPE_UNKNOWN_1 && type <= ItemType::ITEM_TYPE_UNKNOWN_20) {
    GfMenuFlag::set1(0x3a + type, 1);
  }
}

bool GfMenuManager::isBattleState(u32 state) {
  GfMenuManager *manager = get();
  if (manager == nullptr || !manager->unknown4090) {
    return false;
  }
  return manager->unknown40dc.test(state);
}

void GfMenuManager::setBattleState(u32 state, bool isEnable) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->unknown40ca) {
    manager->unknown40dc.set(state, isEnable);
  }
}

bool GfMenuManager::isDispHud(int hud) {
  GfMenuManager *manager = get();
  if (manager == nullptr || manager->unknown4091) {
    return false;
  }
  return manager->unknown40e4.test(hud);
}

void GfMenuManager::setDispAll(bool isDisp) {
  GfMenuManager *manager = get();
  if (manager != nullptr && !manager->unknown4091) {
    manager->unknown4100 = !isDisp;
  }
}

void GfMenuManager::openCommonWindow(u16 window) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->m_menuCallContext != nullptr) {
    manager->m_menuCallContext->reset();
    GfMenuObjCommonText::open(manager->m_menuCallContext, window, 0);
    manager->unknown4154 = window;
  }
}

void GfMenuManager::openCommonWindow(const MenuCommonWindowParam &param) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->m_menuCallContext != nullptr) {
    manager->m_menuCallContext->reset();
    GfMenuObjCommonText::open(manager->m_menuCallContext, param);
  }
}

void GfMenuManager::closeCommonWindow() {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->m_menuCallContext != nullptr) {
    GfMenuObjCommonText::close();
  }
}

bool GfMenuManager::isOpenCommonWindow() {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090) {
    return isOpenCallMenu(manager, MENU_UNKNOWN_100);
  }
  return false;
}

int GfMenuManager::getCommonWindowResult() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return 0;
  }
  if (manager->unknown4090) {
    return manager->unknown40d8;
  }
  return 0;
}

u32 GfMenuManager::getLatestCommonWinID() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return 0;
  }
  if (manager->unknown4090) {
    return manager->unknown4154;
  }
  return 0;
}

void GfMenuManager::openPreciousWindow(u16 item) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->m_menuCallContext != nullptr) {
    manager->m_menuCallContext->reset();
    GfMenuObjCommonText::openItem(manager->m_menuCallContext, COMMON_TEXT_UNKNOWN_11, item);
  }
}

bool GfMenuManager::isOpenPreciousWindow() {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090) {
    return isOpenCallMenu(manager, MENU_UNKNOWN_100);
  }
  return false;
}

void GfMenuManager::openChapterTelop(u8 chapter) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && chapter >= 1 && chapter <= CHAPTER_UNKNOWN_10 && manager->m_menuCallContext != nullptr) {
    manager->m_menuCallContext->reset();
    GfMenuObjChapterTelop::openBeginTelop(manager->m_menuCallContext, chapter);
  }
}

void GfMenuManager::openChapterEndTelop(u8 chapter) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && chapter >= 1 && chapter <= CHAPTER_UNKNOWN_10 && manager->m_menuCallContext != nullptr) {
    manager->m_menuCallContext->reset();
    GfMenuObjChapterTelop::openEndTelop(manager->m_menuCallContext, chapter);
  }
}

bool GfMenuManager::isOpenChapterTelop() {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090) {
    return isOpenCallMenu(manager, MENU_UNKNOWN_68);
  }
  return false;
}

// 0x71003c2dc0: the game tests unknown4090 (ldrb) before the zone test. `zone != 0` written before the context test
// gives the zone test ahead of the ldrb (SimplifyCFG folds the argument compare into the unknown4090 branch and
// Reassociate sorts it first); with the context test before it the game's order comes out (24 instructions).
void GfMenuManager::openZoneTelop(u16 zone) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->m_menuCallContext != nullptr && zone != 0) {
    manager->m_menuCallContext->reset();
    GfMenuObjZoneTelop::open(manager->m_menuCallContext, zone);
  }
}

bool GfMenuManager::isOpenZoneTelop() {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090) {
    return isOpenCallMenu(manager, MENU_UNKNOWN_69);
  }
  return false;
}

void GfMenuManager::openDummyTutorial(u8 tutorial) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090 && manager->m_menuCallContext != nullptr) {
    manager->m_menuCallContext->reset();
    GfMenuObjDummyTutorial::OpenParam param;
    param.unknown00 = tutorial;
    GfMenuObjDummyTutorial::open(manager->m_menuCallContext, param);
  }
}

bool GfMenuManager::isOpenDummyTutorial() {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090) {
    return isOpenCallMenu(manager, MENU_UNKNOWN_121);
  }
  return false;
}

u32 GfMenuManager::startTutorial(u32 tutorial) {
  u8 *bdat = GfDataBdat::getFP(0xe4);
  if (bdat != nullptr) {
    int top = Bdat::getIdTop(bdat);
    if (static_cast<int>(tutorial - top) >= 0) {
      int flag = (tutorial - top) + 0xc710;
      if (GfGameFlag::getLocal(1, flag) != 1) {
        GfPlayFactory::createStartTutorial(tutorial, nullptr);
        GfGameFlag::setLocal(1, flag, 1);
        return 1;
      }
    }
  }
  return 0;
}

void GfMenuManager::setEnableQuestOpen(bool isEnable) {
  GfMenuManager *manager = get();
  if (manager != nullptr && manager->unknown4090) {
    manager->unknown4101 = isEnable;
  }
}

bool GfMenuManager::isEnableQuestOpen() {
  GfMenuManager *manager = get();
  if (manager == nullptr) {
    return false;
  }
  if (manager->unknown4090) {
    return manager->unknown4101;
  }
  return false;
}

GfMenuManager::REGION GfMenuManager::getRegion() {
  if (get() != nullptr) {
    return get()->unknown4104;
  }
  return REGION_UNKNOWN_0;
}

bool GfMenuManager::isRegionUS() {
  if (get() != nullptr) {
    return get()->unknown4104 == REGION_UNKNOWN_1;
  }
  return false;
}

bool GfMenuManager::isClearCheck() {
  if (tl::TitleMain::get() != nullptr) {
    return tl::TitleMain::get()->unknown178;
  }
  return false;
}

void GfMenuManager::postUpdate(const fw::UpdateInfo &info) {
  GfMenuManager *manager = get();
  if (manager != nullptr) {
    updateBattleState();
    updateHudState();
    checkElementCombo();
    unknown40f8 = info.unknown04;
    mm::mtl::IntrusiveList<GfMenuObject>::iterator it = unknown4098.begin();
    while (it != unknown4098.end()) {
      GfMenuObject *object = it.get();
      if ((object->unknown1c & GfMenuObject::FLAG_UNKNOWN_0) == 0) {
        object->initialize();
      } else if (!manager->unknown4091 && (object->unknown1c & GfMenuObject::FLAG_UNKNOWN_1) == 0) {
        object->update();
      }
      if ((object->unknown1c & GfMenuObject::FLAG_UNKNOWN_1) != 0) {
        it = unknown4098.erase(it);
        delete object;
      } else {
        ++it;
      }
    }
    unknown40b0 = false;
    GfMenuFieldSkill::postUpdate(info);
    GfMenuReference::postUpdate(info);
    GfMenuAdapterManager::postUpdate(info);
    GfMenuLocation::postUpdate(info);
    GfMenuMapInfo::postUpdate(info);
    if (ui::UIManager::get() != nullptr) {
      fw::UpdateInfo uiInfo;
      uiInfo.unknown00 = info.unknown00;
      uiInfo.unknown04 = info.unknown00;
      uiInfo.unknown08 = 1.0f;
      bool isDisp = !unknown4100;
      ui::UIManager::get()->setDisp(1, isDisp);
      ui::UIManager::get()->setDisp(2, isDisp);
      ui::UIManager::get()->setDisp(3, isDisp);
      ui::UIManager::get()->setDisp(4, isDisp);
      ui::UIManager::get()->update(uiInfo);
    }
    GfMenuCallManager::postUpdate(info);
    GfMenuFullScreen::postUpdate(info);
    GfMenuHUD::postUpdate(info);
    GfMenuScriptManager::postUpdate(info);
    GfMenuStatus::postUpdate(info);
    GfMenuMinimap::postUpdate(info);
    GfMenuEquip::postUpdate(info);
    GfMenuMain::postUpdate(info);
    GfMenuShop::postUpdate(info);
    GfMenuPrecious::postUpdate(info);
    GfMenuKizunaring::postUpdate(info);
    GfMenuQuest::postUpdate(info);
    GfMenuManyObjects::postUpdate(info);
    GfMenuOrderMgr::postUpdate(info);
    GfMenuSoundManager::postUpdate(info);
    if (m_menuCallContext != nullptr && !m_menuCallContext->unknown18.empty()) {
      GfMenuCallContext::GfMenuResult result;
      while (m_menuCallContext->popResult(result)) {
        if (m_menuCallContext->unknown10 == MENU_UNKNOWN_100 && result.unknown00 == 0) {
          unknown40d8 = result.unknown04;
        }
      }
    }
    unknown40c8 = false;
    unknown40c9 = false;
    GfMenuReference::postReset();
  }
}

void GfMenuManager::openFullScreen(u32 screen, bool isFadeOut, bool isFadeIn) { GfMenuFullScreen::open(screen, isFadeOut, isFadeIn); }

void GfMenuManager::openMenu(u32 menu) {
  GfMenuObjMainRoot::OpenParam param;
  param.unknown00 = menu;
  GfMenuObjMainRoot::registOpenParam(param);
  GfMenuFullScreen::open(FULL_SCREEN_UNKNOWN_2, true, true);
}

void GfMenuManager::openBladeCreateFromEvent(u32 event) {
  GfMenuObjMainRoot::OpenParam mainRootParam;
  GfMenuObjBladeCreate::OpenParam bladeCreateParam;
  bladeCreateParam.unknown00 = event;
  GfMenuObjBladeCreate::registOpenParam(bladeCreateParam);
  mainRootParam.unknown00 = MAIN_ROOT_UNKNOWN_11;
  GfMenuObjMainRoot::registOpenParam(mainRootParam);
  GfMenuFullScreen::open(FULL_SCREEN_UNKNOWN_2, true, true);
}

void GfMenuManager::openBtlModelView() {
  if (get() != nullptr) {
    ui::UIManager::get()->createLayer(LAYER_UNKNOWN_10);
  }
}

void GfMenuManager::closeBtlModelView() {
  if (get() != nullptr && get()->unknown40fd) {
    ui::UIManager::get()->terminateLayer(LAYER_UNKNOWN_10, true);
  }
}

bool GfMenuManager::isOpenBtlModelView() {
  if (get() != nullptr) {
    return get()->unknown40fd;
  }
  return false;
}

void GfMenuManager::openNameSelect() {
  GfMenuManager *manager = get();
  if (manager != nullptr) {
    ui::UIManager::get()->createLayer(LAYER_UNKNOWN_12);
    manager->unknown40fe = true;
  }
}

bool GfMenuManager::isOpenNameSelect() {
  if (get() != nullptr) {
    return get()->unknown40fe;
  }
  return false;
}

void GfMenuManager::openOpeningTelop() {
  GfMenuManager *manager = get();
  if (manager != nullptr) {
    ui::UIManager::get()->createLayer(LAYER_UNKNOWN_13);
    manager->unknown40ff = true;
  }
}

void GfMenuManager::closeOpeningTelop() {
  if (get() != nullptr) {
    ui::UIManager::get()->terminateLayer(LAYER_UNKNOWN_13, true);
  }
}

bool GfMenuManager::isOpenOpeningTelop() {
  if (get() != nullptr) {
    return get()->unknown40ff;
  }
  return false;
}

void GfMenuManager::openStaffroll() {
  if (get() != nullptr) {
    ui::UIManager::get()->createLayer(LAYER_UNKNOWN_14);
  }
}

void GfMenuManager::closeStaffroll() {
  if (get() != nullptr) {
    ui::UIManager::get()->terminateLayer(LAYER_UNKNOWN_14, true);
  }
}

void GfMenuManager::setMainmenuOpenMap() {
  GfMenuObjMainMenu2::OpenParam param;
  param.unknown00 = MAINMENU2_UNKNOWN_1;
  GfMenuObjMainMenu2::registOpenParam(param);
}

void GfMenuManager::setMainmenuOpenSystem() {
  GfMenuObjMainMenu2::OpenParam param;
  param.unknown00 = MAINMENU2_UNKNOWN_6;
  GfMenuObjMainMenu2::registOpenParam(param);
}

void GfMenuManager::acceptAccess(GF_OBJ_HANDLE *) { GfMenuObjUtil::playSE(SE_UNKNOWN_27); }

void GfMenuManager::closeFullScreen(bool isFadeOut, bool isFadeIn) { GfMenuFullScreen::close(isFadeOut, isFadeIn); }

void GfMenuManager::execMinimap(bool isExec) {
  if (!isExec) {
    GfMenuMinimap::setDisp(false);
    return;
  }
  if (GfGameManager::getState() == GF_STATE_UNKNOWN_3 && !GfGameManager::isEvent(false)) {
    GfMenuMinimap::setDisp(true);
  }
}

bool GfMenuManager::isFieldHudInputEnable() { return !GfMenuObjTutorial::isWaiting(); }

void GfMenuManager::openSave() {
  GfMenuObjMainRoot::OpenParam mainRootParam;
  GfMenuObjSaveLoad2::OpenParam saveLoadParam;
  saveLoadParam.unknown00 = SAVE_LOAD_UNKNOWN_1;
  GfMenuObjSaveLoad2::registOpenParam(saveLoadParam);
  mainRootParam.unknown00 = MAIN_ROOT_UNKNOWN_53;
  GfMenuObjMainRoot::registOpenParam(mainRootParam);
  GfMenuFullScreen::open(FULL_SCREEN_UNKNOWN_2, true, true);
}

const fw::PadData &GfMenuMnagerPadRead::uiGetControlPad() const { return GfGamePad::getPadPlayer(); }

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfMenuManager>::~PtrSingleton();
