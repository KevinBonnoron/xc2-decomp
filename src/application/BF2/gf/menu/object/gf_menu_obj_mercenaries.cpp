#include "gf/menu/object/gf_menu_obj_mercenaries.h"

#include "gf/data/gf_data_mercenaries.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/mercenaries/gf_game_mercenaries.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_game_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/adapter/gf_menu_mercenaries_adapter.h"
#include "gf/menu/adapter/gf_menu_mission_adapter.h"
#include "gf/menu/adapter/gf_menu_reference_adapter.h"
#include "gf/menu/adapter/gf_menu_zone_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_fade.h"
#include "gf/menu/gf_menu_fullscreen.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_reference_number.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_blade_list.h"
#include "gf/menu/list/gf_menu_field_skill_list.h"
#include "gf/menu/list/gf_menu_mission_list.h"
#include "gf/menu/list/gf_menu_team_list.h"
#include "gf/menu/object/gf_menu_obj_blade_set.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/ctrl/ui_ctrl_curve.h"
#include "ui/ctrl/ui_ctrl_revolve_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/plugin/ui_object_dock_plugin.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: mission adapter type of each condition type; original name unknown.
static const u32 unknown001[4] = {21, 19, 21, 21};

// Inferred role: sends an event, the open or the close one, to a layer of a screen; original name unknown.
static void unknown002(u32 handle, const char *layer, u16 type) {
  ui::UIObjectAcc root(handle);
  unknown164(root.searchChild(layer), type);
}

GfMenuObjMercenaries::GfMenuObjMercenaries(u32 handle)
    : GfMenuObject(handle), m_menuCallContext(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(nullptr), unknown50(nullptr), unknown58(nullptr), unknown60(nullptr),
      m_menuMissionList(nullptr), m_menuTeamList(nullptr), unknown78(nullptr), unknown80(nullptr), unknown88(nullptr), unknown90(nullptr), unknown98(0), unknown9c(1), unknown9e(0), unknowna0(0),
      unknown0a8(nullptr), unknown0b0(nullptr), unknown0b8(nullptr), unknown0e8(this), unknown388(0) {
  unknown0c0 = nullptr;
  unknown0c8 = nullptr;
  for (u32 i = 0; i < 8; i++) {
    unknown0d0[i] = 0;
  }
  unknown0e0 = 0;
}

GfMenuObjMercenaries::~GfMenuObjMercenaries() {
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown50);
  mm::mtl::safeRelease(unknown60);
  mm::mtl::safeRelease(unknown58);
  mm::mtl::safeRelease(m_menuMissionList);
  mm::mtl::safeRelease(m_menuTeamList);
  mm::mtl::safeRelease(unknown78);
  mm::mtl::safeRelease(unknown80);
  mm::mtl::safeRelease(unknown88);
  mm::mtl::safeRelease(unknown90);
  mm::mtl::safeRelease(unknown0a8);
  mm::mtl::safeRelease(unknown0b0);
  mm::mtl::safeRelease(m_menuCallContext);
  mm::mtl::safeRelease(unknown0b8);
  mm::mtl::safeRelease(unknown0c0);
  mm::mtl::safeRelease(unknown0c8);
  unknown380 = nullptr;
}

void GfMenuObjMercenaries::finalize() { GfMenuObject::finalize(); }

void GfMenuObjMercenaries::update() {
  unknown0e8.unknown003();
  GfMenuObject::update();
}

bool GfMenuObjMercenaries::isInvokeFieldSkill(u32 mission, u32 team) {
  if (GfDataMercenaries::getTeamMission(team) == 0 && GfGameMercenaries::orderMission(team, mission)) {
    for (u32 index = 0; index < 3; index++) {
      u32 fieldSkill = GfDataMercenaries::getFieldSkill(mission, index);
      if (fieldSkill != 0) {
        unknown120 *members = GfDataMercenaries::getTeamMember(team);
        for (u16 *member = members->unknown00; member != members->unknown00 + 6; member++) {
          if (*member != 0) {
            DataParamAcc acc(OBJECT_TYPE_BLADE, *member, GIMMICK_TYPE_UNKNOWN_0);
            for (u32 slot = 0; slot < 3; slot++) {
              // Ruling 5 (P3): the game (0x710048bcfc) calls getFieldSkill(slot, false) twice for each slot and drops
              // the first result; the original expression cannot be checked.
              acc.getFieldSkill(slot, false);
              if (fieldSkill == acc.getFieldSkill(slot, false)) {
                return true;
              }
            }
          }
        }
      }
    }
  }

  return false;
}

void GfMenuObjMercenaries::sendEvent(u32 handle, u32 type, u32 param) { unknown140(handle, type, param, 0.0f); }

void GfMenuObjMercenaries::changeScreen(u32 handle, u32 screen, bool isOpen, u32 layer) {
  ui::UIObjectAcc acc(handle);
  u16 type = isOpen ? GfMenuTypes::unknown003_33 : GfMenuTypes::unknown003_34;
  switch (screen) {
  case 0:
    unknown164(acc.searchChild("LAY_reward"), type);
    break;
  case 1:
    unknown164(acc.searchChild("LAY_location"), type);
    break;
  case 2:
    unknown164(acc.searchChild("LAY_loc_select"), type);
    break;
  case 3:
    unknown164(acc.searchChild("LAY_mission"), type);
    break;
  case 4:
    unknown164(acc.searchChild("LAY_mis_list"), type);
    break;
  case 5:
    unknown164(acc.searchChild("LAY_mis_detail"), type);
    break;
  case 6: {
    GfMenuObjBladeSet::OpenParam openParam = {2, static_cast<int>(GfMenuReference::getReferenceMissionID())};
    GfMenuObjBladeSet::registOpenParam(openParam);
    GfMenuObject::changeFSSubLayer(acc.unknown10, 1, 6, true);
    GfMenuTypes::Param param;
    param.set(GfMenuReference::getReferenceMissionID());
    GfMenuFullScreen::registLayerParam(layer, param);
    break;
  }
  case 7:
    unknown164(acc.searchChild("LAY_fs_activate"), type);
    break;
  case 8:
    unknown164(acc.searchChild("LAY_form"), type);
    break;
  }
}

int GfMenuObjMercenaries::setFadeIn(u32 handle) {
  int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 5, 0);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjMercenaries::setFadeOut(u32 handle) {
  int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 6, 0);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjMercenaries::setupLocationSelect(ui::UIObjectAcc &acc) { GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("TXT_loc_select_name"), 0, false); }

void GfMenuObjMercenaries::setupLocationZone(ui::UIObjectAcc &acc, u16 zone) {
  GfMenuZoneAdapter::create(acc.searchChild("IMG_loc_flag_logo"), 2, zone, false);
  GfMenuZoneAdapter::create(acc.searchChild("IMG_loc_flag_dev_lv"), 3, zone, false);
  GfMenuZoneAdapter::create(acc.searchChild("LAY_loc_flag_notice"), 5, zone, false);
}

void GfMenuObjMercenaries::setupMission(ui::UIObjectAcc &acc) {
  GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("TXT_mis_location"), 0, false);
  GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("IMG_mis_flag_logo"), 2, false);
  GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("IMG_mis_flag_dev_lv"), 3, false);
}

void GfMenuObjMercenaries::setupLocation(ui::UIObjectAcc &acc) {
  mm::mtl::FixStr<32> name;
  for (int i = 1; i <= 10; i++) {
    name.format("IMG_loc_unit_state_icon@%02d", i);
    GfMenuZoneAdapter *adapter = GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild(name.c_str()), 4, true);
    adapter->unknown5c = i;
  }
  GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("IMG_loc_info_notice_icon"), 5, false);
  GfMenuZoneAdapter *adapter = GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("TXT_loc_info_notice_txt@01"), 6, false);
  adapter->unknown5c = 1;
  adapter->unknown24 = acc.searchChild("LAY_loc_info_notice@01");
  adapter = GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("TXT_loc_info_notice_txt@02"), 6, false);
  adapter->unknown5c = 2;
  adapter->unknown24 = acc.searchChild("LAY_loc_info_notice@02");
}

void GfMenuObjMercenaries::setupMissionList(ui::UIObjectAcc &acc, GfMenuMissionList *list) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 6; i++) {
    name.format("IMG_mis_win@%02d", i + 1);
    GfMenuMissionAdapter *adapter = GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 7, list, i, false);
    adapter->unknown70 = 1;
    name.format("IMG_mis_status_bg@%02d", i + 1);
    adapter = GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 7, list, i, false);
    adapter->unknown70 = 0;
    name.format("IMG_mis_unit_symbol@%02d", i + 1);
    adapter = GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 7, list, i, false);
    adapter->unknown70 = 2;
    name.format("TXT_mis_status@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 6, list, i, false);
    name.format("IMG_mis_unit_symbol@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 0x1a, list, i, false);
    name.format("IMG_mis_party_symbol@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 0x1b, list, i, false);
    name.format("IMG_mis_type_icon@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 2, list, i, false);
    name.format("TXT_mis_title@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 0, list, i, false);
    name.format("TXT_mis_rest_time@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 4, list, i, false);
    name.format("TXT_mis_new@%02d", i + 1);
    GfMenuMissionAdapter::createFromMissionList(acc.searchChild(name.c_str()), 0x1d, list, i, false);
  }
}

void GfMenuObjMercenaries::setupMissionFieldSkill(ui::UIObjectAcc &acc, const GfMenuBladeList *blades) {
  mm::mtl::FixStr<32> name;
  GfMenuMercenariesAdapter::createFromReferenceTeam(acc.searchChild("TXT_fs_act_unit_name"), 0, false);
  GfMenuMercenariesAdapter::createFromReferenceTeam(acc.searchChild("IMG_fs_act_unit_symbol"), 2, false);
  for (u32 i = 0; i < 3; i++) {
    name.format("TXT_fs_act_name@%02d", i + 1);
    GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x10, i, false);
    name.format("IMG_fs_act_name_bg@%02d", i + 1);
    GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x20, i, false);
    name.format("LAY_fs_act@%02d", i + 1);
    GfMenuMissionAdapter *adapter = GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x1f, i, false);
    name.format("IMG_fs_act_bg@%02d", i + 1);
    adapter->unknown24 = acc.searchChild(name.c_str());
    for (int j = 0; j < 6; j++) {
      name.format("IMG_fs_act_blade_face@%02d%02d", j + 1, i + 1);
      GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 3, blades, j, false);
      adapter = GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x22, i, false);
      adapter->unknown60 = j;
      name.format("TXT_fs_act_blade_fs_lv@%02d%02d", j + 1, i + 1);
      adapter = GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x21, i, false);
      adapter->unknown60 = j;
    }
  }
  name.format("TXT_fs_act_time@%02d", 1);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x23, 0, false);
  name.format("TXT_fs_act_time@%02d", 2);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x24, 0, false);
}

void GfMenuObjMercenaries::setupFormBladeSelect(ui::UIObjectAcc &acc, const GfMenuBladeList *blades) {
  for (int i = 0; i < 6; i++) {
    mm::mtl::FixStr<32> name;
    name.format("LAY_form_bl_name@%02d", i + 1);
    ui::UIObjectAcc bladeName(acc.searchChild(name.c_str()));
    name.format("TXT_form_bl_name_sel@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(bladeName.searchChild(name.c_str()), 2, blades, i, false);
    name.format("TXT_form_bl_name_def@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(bladeName.searchChild(name.c_str()), 2, blades, i, false);
    name.format("LAY_form_bl_plate@%02d", i + 1);
    ui::UIObjectAcc plate(acc.searchChild(name.c_str()));
    mm::Rect<s16> rect;
    bladeName.getRect(rect, 2);
    ui::UIObjectDockPlugin *plugin = ui::UIObjectDockPlugin::create(bladeName.unknown10, 0, rect.height, plate.unknown10);
    plugin->unknown24 = 2;
    mm::mtl::safeRelease(plugin);
    name.format("IMG_form_bl_elem@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(plate.searchChild(name.c_str()), 0x38, blades, i, false);
    name.format("IMG_form_bl_bustup@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(plate.searchChild(name.c_str()), 0x36, blades, i, false);
    name.format("IMG_form_bl_st_wpn@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(plate.searchChild(name.c_str()), 0x29, blades, i, false);
    name.format("TXT_form_bl_st_pow_num@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(plate.searchChild(name.c_str()), 0x37, blades, i, false);
    name.format("IMG_form_bl_st_gen@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(plate.searchChild(name.c_str()), 0x3b, blades, i, false);
  }
}

void GfMenuObjMercenaries::setupReward(ui::UIObjectAcc &acc, const GfMenuBladeList *blades) {
  mm::mtl::FixStr<32> name;
  GfMenuMercenariesAdapter::createFromReferenceTeam(acc.searchChild("TXT_reward_unit_info_name"), 0, false);
  GfMenuMercenariesAdapter::createFromReferenceTeam(acc.searchChild("IMG_reward_unit_info_symbol"), 2, false);
  for (int i = 0; i < 6; i++) {
    name.format("IMG_reward_bl@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 3, blades, i, false);
  }
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_reward_notice_location"), 0xb, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_reward_notice_mis_title"), 0, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_rwd_money_num"), 8, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_rwd_money_bonus_num"), 9, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_rwd_exp_num"), 10, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_rwd_dev_location"), 0xb, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_rwd_dev_point_num"), 0xc, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_rwd_dev_bonus_num"), 0xd, 0, false);
  for (u32 i = 0; i < 4; i++) {
    name.format("TXT_rwd_item_name@%02d", i + 1);
    GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0, i, false);
    name.format("LAY_rwd_item@%02d", i + 1);
    adapter->unknown24 = acc.searchChild(name.c_str());
    name.format("TXT_rwd_item_num@%02d", i + 1);
    GfMenuItemAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 3, i, false);
  }
}

void GfMenuObjMercenaries::setupMissionDetail(ui::UIObjectAcc &acc, GfMenuBladeList *blades, mm::mtl::IntrusivePtr<GfMenuReferenceNumber> number) {
  mm::mtl::FixStr<32> name;
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_mis_detail_index_title"), 0, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("IMG_mis_detail_index_icon"), 2, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_mis_detail_body"), 1, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_mis_detail_time"), 0x23, 0, false);
  for (u32 i = 0; i < 3; i++) {
    name.format("TXT_mis_detail_fs@%02d", i + 1);
    GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x10, i, false);
  }
  for (u32 i = 0; i < 3; i++) {
    name.format("TXT_mis_detail_cond@%02d", i + 1);
    GfMenuMissionAdapter *adapter = GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x11, i, false);
    name.format("LAY_mis_detail_cond@%02d", i + 1);
    adapter->unknown24 = acc.searchChild(name.c_str());
    name.format("IMG_mis_detail_cond_type@%02d", i + 1);
    GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x12, i, false);
    name.format("IMG_mis_detail_cond_check@%02d", i + 1);
    adapter = GfMenuMissionAdapter::createFromReferenceMissionBladeList(acc.searchChild(name.c_str()), 0x18, i, blades, true);
    adapter->unknown70 = i;
    name.format("TXT_mis_detail_cond_num@%02d", i + 1);
    adapter = GfMenuMissionAdapter::createFromReferenceMissionBladeList(acc.searchChild(name.c_str()), 0x17, i, blades, true);
    adapter->unknown70 = i;
    name.format("TXT_mis_detail_cond_max@%02d", i + 1);
    GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0x16, i, false);
    setupMercenariesCondParam(acc, i, 1, "IMG_mer_detail_cond_wpn@%02d", "LAY_mer_detail_cond_wpn@%02d");
    setupMercenariesCondParam(acc, i, 2, "TXT_mer_detail_cond_pow@%02d", "LAY_mer_detail_cond_pow@%02d");
    setupMercenariesCondParam(acc, i, 3, "IMG_mer_detail_cond_type@%02d", "LAY_mer_detail_cond_type@%02d");
    setupMercenariesCondParam(acc, i, 4, "IMG_mer_detail_cond_gen@%02d", "LAY_mer_detail_cond_gen@%02d");
    setupMercenariesCondParam(acc, i, 5, "TXT_mer_detail_cond_arts_lv@%02d", "LAY_mer_detail_cond_arts@%02d");
    setupMercenariesCondParam(acc, i, 6, "TXT_mer_detail_cond_arts_lv@%02d", "LAY_mer_detail_cond_arts@%02d");
  }
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_mis_detail_reward_money"), 8, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_mis_detail_reward_dev"), 0xc, 0, false);
  GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild("TXT_mis_detail_reward_exp"), 10, 0, false);
  for (u32 i = 0; i < 4; i++) {
    name.format("TXT_mis_detail_reward_item@%02d", i + 1);
    GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 0, i, false);
    name.format("LAY_mis_detail_reward_item@%02d", i + 1);
    adapter->unknown24 = acc.searchChild(name.c_str());
    name.format("IMG_mis_detail_reward_item_i@%02d", i + 1);
    GfMenuItemAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 1, i, false);
    name.format("TXT_mis_detail_reward_item_n@%02d", i + 1);
    GfMenuItemAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), 3, i, false);
  }
  GfMenuReferenceAdapter::create(acc.searchChild("IMG_mis_detail_btn"), number, false);
}

void GfMenuObjMercenaries::setupMercenaries(ui::UIObjectAcc &acc) {
  GfMenuGameAdapter::create(acc.searchChild("TXT_root_mer_lv_num"), 0xb, false);
  ui::UIObjectAcc exp(acc.searchChild("IMG_root_mer_exp"));
  exp.setExtType(1);
  GfMenuGameAdapter::create(exp.unknown10, 0xc, false);
  GfMenuMercenariesAdapter::createFromReferenceTeam(acc.searchChild("TXT_root_select_unit_name"), 0, false);
  GfMenuMercenariesAdapter::createFromReferenceTeam(acc.searchChild("IMG_root_select_unit_symbol"), 2, false);
}

void GfMenuObjMercenaries::updateTeamList(GfMenuTeamList *list) {
  GfMenuTeamList::TeamSetup setup;
  setup.param.unknown08 = 3;
  list->clear();
  list->setupFromMercenaries(setup);
}

void GfMenuObjMercenaries::updateMissionList(GfMenuMissionList *list, u16 zone) {
  GfMenuMissionList::MissionSetup setup;
  setup.m_setupParam.unknown08 = 6;
  setup.unknown14 = zone;
  list->clear();
  list->setupFromZone(setup);
}

void GfMenuObjMercenaries::updateBladeListReserver(GfMenuBladeList *list) {
  GfMenuBladeList::TeamSetup setup;
  setup.unknown14 = 3;
  setup.m_setupParam.unknown08 = 3;
  list->clear();
  list->setupFromTeam(setup);
}

void GfMenuObjMercenaries::updateBladeList(GfMenuBladeList *list, u32 team) {
  GfMenuBladeList::TeamSetup setup;
  setup.m_setupParam.unknown08 = 6;
  setup.unknown18 = team;
  if (list != nullptr) {
    list->clear();
    list->setupFromTeam(setup);
  }
}

void GfMenuObjMercenaries::updateFieldSkillList(GfMenuFieldSkillList *list, const GfMenuBladeList *blades) {
  if (list != nullptr && blades != nullptr) {
    list->clear();
    list->addFieldSkillFromBladeList(blades);
  }
}

// The CtrlParam fields are assigned in the order that gives the game's two `stp` pairs and its late `bfi`/`stur` of the layout offset (0x710048e9a4 to
// 0x710048e9d8, 87 instructions): method flags (0x08), layout offset (0x26), curve (0x0c), time (0x00), direction (0x04). The sorted or ascending order gives 89
// instructions (the offset is stored before the pairs), and of the 120 orders of the first arm only this one matches. The control is hooked with `ctrl` in a local:
// `hookCtrlEvent(acc.unknown10, startCtrl(...))` loads the handle before the call and keeps it in a callee-saved register (93 instructions, one more save).
void GfMenuObjMercenaries::moveFieldSkillStart(ui::UIObjectAcc &acc, u32 mission, u32 index) {
  mm::mtl::FixStr<32> name;
  GfMenuObjUtil::CtrlParam param;
  if (GfDataMercenaries::getFieldSkill(mission, index) != 0) {
    name.format("LAY_fs_act@%02d", index + 1);
    ui::UIObjectAcc layer(acc.searchChild(name.c_str()));
    mm::Pnt<s16> pos;
    layer.getPos(pos);
    param.unknown08 = 0x80;
    param.unknown26 = mm::Pnt<s16>(0xa0, pos.y);
    param.unknown0c = 1;
    param.unknown00 = 0.4f;
    param.unknown04 = index + 10;
    int ctrl = GfMenuObjUtil::startCtrl(layer.unknown10, param, nullptr);
    GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
  }
  if (index <= 1) {
    name.format("LAY_fs_act@%02d", index + 2);
    ui::UIObjectAcc next(acc.searchChild(name.c_str()));
    param.unknown08 = 0;
    param.unknown00 = 0.2f;
    param.unknown04 = index + 8;
    int ctrl = GfMenuObjUtil::startCtrl(next.unknown10, param, nullptr);
    GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
  }
}

bool GfMenuObjMercenaries::isExistFieldSkill(u32 mission, u32 index) {
  u32 skill = GfDataMercenaries::getFieldSkill(mission, index);
  if (skill == 0) {
    return false;
  }

  unknown120 *member = GfDataMercenaries::getTeamMember(GfMenuReference::getReferenceTeamID());
  if (member == nullptr) {
    return false;
  }

  for (u32 i = 0; i != 6; i++) {
    if (member->unknown00[i] == 0) {
      continue;
    }

    DataParamAcc acc(OBJECT_TYPE_BLADE, member->unknown00[i], GIMMICK_TYPE_UNKNOWN_0);
    for (u32 slot = 0; slot < 3; slot++) {
      if (acc.getFieldSkill(slot, false) == skill) {
        return true;
      }
    }
  }

  return false;
}

void GfMenuObjMercenaries::moveFieldSkillEnd(ui::UIObjectAcc &acc, u32 mission, u32 index) {
  mm::mtl::FixStr<32> name;
  GfMenuObjUtil::CtrlParam param;
  if (isExistFieldSkill(mission, index)) {
    name.format("IMG_fs_act_bg@%02d", index + 1);
    ui::UIObjectAcc background(acc.searchChild(name.c_str()));
    param.unknown08 = 1;
    param.unknown00 = 0.2f;
    GfMenuObjUtil::startCtrl(background.unknown10, param, nullptr);
  }
  if (index > 1 || GfDataMercenaries::getFieldSkill(mission, index + 1) == 0) {
    ui::UIObjectAcc fieldSkillIndex(acc.searchChild("LAY_fs_act_index"));
    param.unknown08 = 0x200001;
    param.unknown00 = 0.2f;
    GfMenuObjUtil::startCtrl(fieldSkillIndex.unknown10, param, nullptr);
  }
}

void GfMenuObjMercenaries::setupMercenariesCondParam(ui::UIObjectAcc &acc, int index, u32 type, const char *adapterFormat, const char *iconFormat) {
  mm::mtl::FixStr<32> name;
  u32 adapterType = 0x13;
  int slot = type - 1;
  if (slot >= 0 && slot < 4) {
    adapterType = unknown001[slot];
  }
  name.format(adapterFormat, index + 1);
  GfMenuMissionAdapter *adapter = GfMenuMissionAdapter::createFromReferenceMission(acc.searchChild(name.c_str()), adapterType, 0, false);
  adapter->unknown70 = index;
  adapter->unknown64 = type;
  name.format(iconFormat, index + 1);
  adapter->unknown24 = acc.searchChild(name.c_str());
}

bool GfMenuObjMercenaries::seqRewardStart() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  u32 handle = reward.unknown10;
  GfMenuObjUtil::setChildDisp(handle, "LAY_reward_complete", false);
  GfMenuObjUtil::setChildDisp(handle, "LAY_reward_result", false);
  GfMenuObjUtil::setChildDisp(handle, "LAY_reward_notice", false);
  GfMenuFade::setFade(2, 30, mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
  return true;
}

bool GfMenuObjMercenaries::seqRewardStart2() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  u32 handle = reward.unknown10;
  bool isEnd;
  if (GfMenuFade::isFading(2)) {
    isEnd = false;
  } else {
    reward.setDisp(true);
    reward.setAlpha(1.0f);
    GfMenuObjUtil::setChildDisp(handle, "LAY_reward_notice", true);
    ui::UIObjectAcc notice(handle, "LAY_reward_notice");
    notice.setAlpha(1.0f);
    GfMenuFade::setFade(2, 20, mm::Col4(0.0f, 0.0f, 0.0f, 0.0f));
    isEnd = true;
  }
  return isEnd;
}

bool GfMenuObjMercenaries::seqRewardStart3() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  u32 handle = reward.unknown10;
  bool isEnd;
  if (GfMenuFade::isFading(2)) {
    isEnd = false;
  } else {
    GfMenuObjOperationInfo::open(handle, 0, 0, 0);
    enableInput(handle);
    isEnd = true;
  }
  return isEnd;
}

bool GfMenuObjMercenaries::seqRewardComp() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  u32 handle = reward.unknown10;
  GfMenuObjUtil::setChildDisp(handle, "LAY_reward_complete", true);
  GfMenuObjUtil::setChildDisp(handle, "LAY_reward_result", false);
  ui::UIObjectAcc complete(unknown18, "LAY_reward_complete");
  complete.setScale(mm::Vec2(2.0f, 2.0f));
  GfMenuObjUtil::CtrlParam param;
  param.unknown08 = 0;
  param.unknown00 = 0.5f;
  unknown378 = GfMenuObjUtil::startCtrl(complete.unknown10, param, nullptr);
  disableInput(handle);
  return true;
}

bool GfMenuObjMercenaries::seqRewardComp2() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  bool isEnd;
  if (GfMenuObjUtil::isBusyCtrl(unknown378)) {
    isEnd = false;
  } else {
    GfMenuObjUtil::CtrlParam param;
    ui::UIObjectAcc complete(unknown18, "LAY_reward_complete");
    param.unknown08 = 0x80000;
    param.unknown0c = 1;
    param.unknown00 = 0.4f;
    param.unknown2c = 1.0f;
    unknown378 = GfMenuObjUtil::startCtrl(complete.unknown10, param, nullptr);
    isEnd = true;
  }
  return isEnd;
}

bool GfMenuObjMercenaries::seqRewardComp3() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  bool isEnd;
  if (GfMenuObjUtil::isBusyCtrl(unknown378)) {
    isEnd = false;
  } else {
    ui::UIObjectAcc complete(unknown18, "LAY_reward_complete");
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0;
    param.unknown00 = 0.5f;
    unknown378 = GfMenuObjUtil::startCtrl(complete.unknown10, param, nullptr);
    isEnd = true;
  }
  return isEnd;
}

bool GfMenuObjMercenaries::seqRewardComp4() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  u32 handle = reward.unknown10;
  bool isEnd;
  if (GfMenuObjUtil::isBusyCtrl(unknown378)) {
    isEnd = false;
  } else {
    GfMenuObjUtil::CtrlParam param;
    ui::UIObjectAcc notice(unknown18, "LAY_reward_notice");
    param.unknown08 = 2;
    param.unknown00 = 0.5f;
    GfMenuObjUtil::startCtrl(notice.unknown10, param, nullptr);
    GfMenuObjUtil::setChildDisp(handle, "LAY_reward_result", true);
    ui::UIObjectAcc result(unknown18, "LAY_reward_result");
    param.unknown08 = 1;
    param.unknown00 = 0.5f;
    unknown378 = GfMenuObjUtil::startCtrl(result.unknown10, param, nullptr);
    isEnd = true;
  }
  return isEnd;
}

bool GfMenuObjMercenaries::seqRewardComp5() {
  ui::UIObjectAcc reward(unknown18, "LAY_reward");
  u32 handle = reward.unknown10;
  bool isEnd;
  if (GfMenuObjUtil::isBusyCtrl(unknown378)) {
    isEnd = false;
  } else {
    enableInput(handle);
    isEnd = true;
  }
  return isEnd;
}

void GfMenuObjMercenaries::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    GfMenuTypes::Param param;
    u32 mission;
    if (!GfMenuObject::getFSLayerParam(m_menuObjMercenaries->unknown20, param)) {
      m_menuObjMercenaries->unknowna0 = 0;
      GfMenuReference::setReferenceTeamID(1);
      mission = 0;
    } else {
      mission = param.get<u32>();
      m_menuObjMercenaries->unknowna0 = 1;
      GfMenuObject::removeFSLayerParam(m_menuObjMercenaries->unknown20);
    }
    if (m_menuObjMercenaries->unknowna0 != 1) {
      unknown164(handle, GfMenuTypes::unknown003_260);
      break;
    }
    u32 team = GfMenuReference::getReferenceTeamID();
    GfMenuReference::setReferenceMissionID(mission);
    if (GfMenuReference::getReferenceTeamID() == 0) {
      unknown002(handle, "LAY_mission", GfMenuTypes::unknown003_33);
    } else if (!isInvokeFieldSkill(mission, team)) {
      unknown002(handle, "LAY_form", GfMenuTypes::unknown003_33);
    } else {
      unknown002(handle, "LAY_fs_activate", GfMenuTypes::unknown003_33);
    }
    break;
  }
  case 2:
    GfMenuObject::termCallContext(handle);
    GfMenuObjOperationInfo::close();
    acc.setDisp(false);
    acc.setTerm();
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObject::returnFSSubLayer(handle, 1);
    break;
  case GfMenuTypes::unknown003_260: {
    u32 team = GfMenuReference::getReferenceTeamID();
    while (true) {
      if (team > GfDataMercenaries::getTeamNum()) {
        updateTeamList(m_menuObjMercenaries->m_menuTeamList);
        unknown002(m_menuObjMercenaries->unknown18, "LAY_location", GfMenuTypes::unknown003_33);
        break;
      }
      if (GfDataMercenaries::isTeamStateReward(team)) {
        GfMenuReference::setReferenceMissionID(GfDataMercenaries::getTeamMission(team));
        GfMenuReference::setReferenceTeamID(team);
        unknown002(m_menuObjMercenaries->unknown18, "LAY_reward", GfMenuTypes::unknown003_33);
        break;
      }
      team++;
    }
    break;
  }
  default:
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjMercenaries::LocationListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  ui::UIObjectAcc main(m_menuObjMercenaries->unknown18);
  switch (event.unknown00) {
  case 1: {
    ui::UIObjectAcc info(main.searchChild("LAY_mer_info"));
    info.setDisp(true);
    setupMercenaries(info);
    for (u32 i = 1; i < 9; i++) {
      ui::UIObjectAcc flag(acc.duplicateChild("LAY_loc_flag"));
      if (!flag.isValid()) {
        return;
      }
      flag.setDisp(true);
      setupLocationZone(flag, i);
    }
    setupLocation(acc);
    ui::UICtrlRevolveSelect::RevolveSetting setting;
    setting.unknown00 = 360;
    setting.unknown02 = 2;
    setting.unknown10 = 0.5f;
    setting.unknown20 = 0;
    setting.unknown0c = 300;
    setting.unknown08 = mm::Pnt<s16>(400, 450);
    setting.unknown04 = 0.5f;
    setting.unknown28 = ui::CURVE_TYPE_SIN90;
    setting.unknown18 = 0.8f;
    setting.unknown1c = 0;
    setting.unknown24 = ui::CURVE_TYPE_SIN90;
    m_menuObjMercenaries->unknown48 = ui::UICtrlRevolveSelect::create(handle, setting, m_menuObjMercenaries->unknown40);
    GfMenuObject::disableInput(handle);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 8:
    if (event.unknown0c == 1) {
      unknown002(m_menuObjMercenaries->unknown18, "LAY_location", GfMenuTypes::unknown003_34);
      ui::UIObjectAcc owner(m_menuObjMercenaries->unknown18);
      unknown163(owner.searchChild("LAY_mission"), GfMenuTypes::unknown003_33, 0);
    } else if (event.unknown0c == 2) {
      unknown164(handle, GfMenuTypes::unknown003_34);
      unknown163(main.searchChild("LAY_main"), GfMenuTypes::unknown003_34, 0);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    for (u32 i = 0; i < 8; i++) {
      m_menuObjMercenaries->unknown0d0[i] = i + 1;
    }
    for (u32 i = 0; i < 8; i++) {
      u32 flag = acc.searchDuplicatedChild("LAY_loc_flag", i);
      if (m_menuObjMercenaries->unknown0d0[i] == 0) {
        ui::UIObjectAcc(flag).setDisp(false);
      } else {
        m_menuObjMercenaries->unknown40->addObject(flag);
      }
    }
    GfMenuObject::enableInput(handle);
    acc.setDisp(true);
    unknown002(m_menuObjMercenaries->unknown18, "LAY_loc_select", GfMenuTypes::unknown003_33);
    setFadeIn(handle);
    GfMenuObjOperationInfo::open(handle, acc.searchChild("LAY_mis_select"), 0, 0);
    break;
  }
  case GfMenuTypes::unknown003_34: {
    unknown002(m_menuObjMercenaries->unknown18, "LAY_loc_select", GfMenuTypes::unknown003_34);
    GfMenuObject::disableInput(handle);
    setFadeOut(handle);
    break;
  }
  }
}

void GfMenuObjMercenaries::LocationSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuReference::setReferenceZoneID(1);
    GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("TXT_loc_select_name"), 0, false);
    GfMenuObject::migrateInput(acc.searchChild("LAY_loc_select_input"), handle);
    GfMenuObject::disableInput(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 6:
    m_menuObjMercenaries->unknown40->setIndex(event.unknown08);
    GfMenuReference::setReferenceZoneID(event.unknown08 + 1);
    break;
  case GfMenuTypes::unknown003_33:
    GfMenuObject::setupInputSelectionFromList(handle, *m_menuObjMercenaries->unknown40);
    GfMenuObject::enableInput(handle);
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObject::disableInput(handle);
    acc.setDisp(false);
    break;
  }
}

void GfMenuObjMercenaries::MissionFieldSkillListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMissionFieldSkill(acc, m_menuObjMercenaries->unknown50);
  case GfMenuTypes::unknown003_34:
    GfMenuObject::disableInput(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 3: {
    int type = event.unknown08;
    if (type != 0) {
      u32 mission = GfMenuReference::getReferenceMissionID();
      switch (type) {
      case 7:
        moveFieldSkillStart(acc, mission, 0);
        break;
      case 8:
        moveFieldSkillStart(acc, mission, 1);
        break;
      case 9:
        moveFieldSkillStart(acc, mission, 2);
        break;
      case 10:
        moveFieldSkillEnd(acc, mission, 0);
        break;
      case 11:
        moveFieldSkillEnd(acc, mission, 1);
        break;
      case 12:
        moveFieldSkillEnd(acc, mission, 2);
        break;
      }
    }
    break;
  }
  case 8:
    if (event.unknown0c == 1) {
      ui::UIObjectAcc owner(m_menuObjMercenaries->unknown18);
      ui::UIObjectAcc mission(owner.searchChild("LAY_mission"));
      mission.setAlpha(0.0f);
      unknown002(m_menuObjMercenaries->unknown18, "LAY_form", GfMenuTypes::unknown003_33);
      int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 6, 0);
      GfMenuObject::hookCtrlEvent(handle, ctrl);
      GfMenuObject::disableInput(handle);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    updateBladeList(m_menuObjMercenaries->unknown50, GfMenuReference::getReferenceTeamID());
    GfMenuObject::enableInput(handle);
    acc.setDisp(true);
    for (u32 i = 1; i <= 3; i++) {
      mm::mtl::FixStr<32> name;
      name.format("LAY_fs_act@%02d", i);
      ui::UIObjectAcc fieldSkill(acc.searchChild(name.c_str()));
      mm::Pnt<s16> pos;
      fieldSkill.getPos(pos);
      fieldSkill.setPos(mm::Pnt<s16>(0x500, pos.y));
      name.format("IMG_fs_act_bg@%02d", i);
      ui::UIObjectAcc background(acc.searchChild(name.c_str()));
      background.setAlpha(0.0f);
    }
    unknown140(handle, 3, 7, 0.0f);
    int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 5, 0);
    GfMenuObject::hookCtrlEvent(handle, ctrl);
    GfMenuObjOperationInfo::open(handle, 0, 0, 0);
    break;
  }
  }
}

void GfMenuObjMercenaries::MissionListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("TXT_mis_location"), 0, false);
    GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("IMG_mis_flag_logo"), 2, false);
    GfMenuZoneAdapter::createFromReferenceZone(acc.searchChild("IMG_mis_flag_dev_lv"), 3, false);
    break;
  case GfMenuTypes::unknown003_33: {
    acc.setDisp(true);
    unknown002(m_menuObjMercenaries->unknown18, "LAY_mis_list", GfMenuTypes::unknown003_33);
    unknown163(acc.searchChild("LAY_mis_select"), GfMenuTypes::unknown003_33, 0);
    int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 5, 0);
    GfMenuObject::hookCtrlEvent(handle, ctrl);
    break;
  }
  case GfMenuTypes::unknown003_34: {
    unknown002(m_menuObjMercenaries->unknown18, "LAY_mis_list", GfMenuTypes::unknown003_34);
    unknown163(acc.searchChild("LAY_mis_select"), GfMenuTypes::unknown003_34, 0);
    int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 6, 0);
    GfMenuObject::hookCtrlEvent(handle, ctrl);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: opens the blade set screen (mode 2) for the reference mission from the mission detail, and registers the mission as the layer parameter of the owner.
// Its user is MissionDetailListener::reciveEvent case 8 (0x710048d4e0, 376 instructions). Forms tried without the helper, written in the case (measured with check on the unit): the block in a
// `{}` with `u32 layer = m_menuObjMercenaries->unknown20;` first gives 377 instructions (38 lines differ), the same with the load at the registLayerParam call 376 (29 lines differ), both from
// +0x20 (0x710048d500): the accessor, the owner accessor and the IntrusivePtr copy sit 8 bytes lower and the 8 byte OpenParam below them (the game has it at x29-64, above them); without the
// `{}` 385 and 386 instructions. With the helper the OpenParam alloca of the inlined copy comes first and every slot is the game's. The `layer` local places the load before the accessor (without it,
// 375 instructions).
static void openMissionBladeSet(GfMenuObjMercenaries *owner, u32 handle) {
  u32 layer = owner->unknown20;
  ui::UIObjectAcc main(handle);
  GfMenuObjBladeSet::OpenParam openParam;
  openParam.unknown00 = 2;
  openParam.unknown04 = GfMenuReference::getReferenceMissionID();
  GfMenuObjBladeSet::registOpenParam(openParam);
  GfMenuObject::changeFSSubLayer(main.unknown10, 1, 6, true);
  GfMenuTypes::Param layerParam;
  layerParam.set(GfMenuReference::getReferenceMissionID());
  GfMenuFullScreen::registLayerParam(layer, layerParam);
}

void GfMenuObjMercenaries::MissionDetailListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  ui::UIObjectAcc owner(m_menuObjMercenaries->unknown18);
  switch (event.unknown00) {
  case 1:
    setupMissionDetail(acc, m_menuObjMercenaries->unknown60, m_menuObjMercenaries->unknown380);
    break;
  case 3:
    if (event.unknown08 == 0xd) {
      GfMenuObject::enableInput(handle);
    }
    return;
  case 8:
    if (event.unknown0c == 1) {
      if (GfDataMercenaries::isMissionOrderTeam(GfMenuReference::getReferenceMissionID())) {
        m_menuObjMercenaries->m_menuCallContext->reset();
        m_menuObjMercenaries->unknown388 = 0x22;
      } else if (m_menuObjMercenaries->unknown380->unknown0c == 3) {
        openMissionBladeSet(m_menuObjMercenaries, handle);
        unknown002(handle, "LAY_mission", GfMenuTypes::unknown003_34);
        setFadeOut(handle);
        break;
      } else {
        m_menuObjMercenaries->m_menuCallContext->reset();
        m_menuObjMercenaries->unknown388 = 0x24;
      }
      GfMenuObjCommonText::open(m_menuObjMercenaries->m_menuCallContext, m_menuObjMercenaries->unknown388, 0);
      GfMenuObject::setCallContextEventHandler(m_menuObjMercenaries->m_menuCallContext, handle);
    } else if (event.unknown0c == 2) {
      unknown164(owner.searchChild("LAY_mis_list"), GfMenuTypes::unknown003_257);
      setFadeOut(handle);
    } else {
      return;
    }
    break;
  case GfMenuTypes::unknown003_33: {
    updateBladeListReserver(m_menuObjMercenaries->unknown60);
    // The `{}` is the game's stack slot reuse (ruling 3): without it the accessor and the parameter keep their slots (376 instructions, 72 lines differ from +0x20).
    {
      ui::UIObjectAcc button(acc.searchChild("LAY_mis_detail_btn"));
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 0x100;
      param.unknown0c = 1;
      param.unknown00 = 0.4f;
      param.unknown04 = 0xd;
      int ctrl = GfMenuObjUtil::startCtrl(button.unknown10, param, nullptr);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    }
    bool isEnough = true;
    for (u32 condition = 0; condition < 3; condition++) {
      GfRequestBladeData request = {};
      if (GfDataMercenaries::getRequestCondition(request, GfMenuReference::getReferenceMissionID(), condition)) {
        // The count local places the call before the load of request.unknown0c (the call inside the compare gives 375 instructions, 53 lines differ from +0x70).
        u32 count = GfMenuObjUtil::getMissionCondBladeCount(request, m_menuObjMercenaries->unknown60);
        if (count < (request.unknown0c == 0 ? 1 : request.unknown0c)) {
          isEnough = false;
          break;
        }
      }
    }
    u32 team = 0;
    for (u32 index = 1; index <= GfDataMercenaries::getTeamNum(); index++) {
      if (GfDataMercenaries::isTeamMemberEmpty(index)) {
        team = index;
        break;
      }
    }
    // The game forms the flag before the IntrusivePtr assert of unknown380 (0x710048d89c, `and w21, w22, w8` ahead of the `_ptr != 0` test at 0x710048d8a4).
    bool isReady = isEnough && team != 0;
    m_menuObjMercenaries->unknown380->unknown162(isReady ? 3 : 2);
    acc.setDisp(true);
    setFadeIn(handle);
    GfMenuObjOperationInfo::open(handle, 0, 0, 0);
    return;
  }
  case GfMenuTypes::unknown003_34:
    break;
  case 0x41:
    if (m_menuObjMercenaries->m_menuCallContext == nullptr || m_menuObjMercenaries->m_menuCallContext->unknown0c != event.unknown08) {
      return;
    }
    {
      // The game loads the result (ldrh) and the reference mission before the compare of unknown388 (0x710048d5d8); the cases are written in ascending order because the compares come out in the
      // reverse of the source order (the game tests 0x24, 0x23, 0x22).
      u16 result = event.unknown10_u16;
      u32 mission = GfMenuReference::getReferenceMissionID();
      switch (m_menuObjMercenaries->unknown388) {
      case 0x22: {
        if (result != 0) {
          GfMenuObject::enableInput(handle);
          return;
        }
        // The local places the team lookup before cancelMission (inlined into the clearTeamMember call 374 instructions, 57 lines differ from +0x4c).
        u32 team = GfDataMercenaries::getTeamIDByMissionID(mission);
        GfGameMercenaries::cancelMission(mission);
        GfGameMercenaries::clearTeamMember(team);
        m_menuObjMercenaries->m_menuCallContext->reset();
        m_menuObjMercenaries->unknown388 = 0x23;
        GfMenuObjCommonText::open(m_menuObjMercenaries->m_menuCallContext, m_menuObjMercenaries->unknown388, 0);
        GfMenuObject::setCallContextEventHandler(m_menuObjMercenaries->m_menuCallContext, handle);
        return;
      }
      case 0x23:
        unknown164(owner.searchChild("LAY_mis_list"), GfMenuTypes::unknown003_257);
        setFadeOut(handle);
        break;
      case 0x24:
        GfMenuObject::enableInput(handle);
        return;
      default:
        return;
      }
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    return;
  }
  GfMenuObject::disableInput(handle);
}

void GfMenuObjMercenaries::MissionRewardListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupReward(acc, m_menuObjMercenaries->unknown50);
    GfMenuObject::disableInput(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 3:
    if (event.unknown08 != 0) {
      if (event.unknown08 == 6) {
        ui::UIObjectAcc main(m_menuObjMercenaries->unknown18);
        unknown164(main.searchChild("LAY_main"), GfMenuTypes::unknown003_260);
        u32 team = GfMenuReference::getReferenceTeamID();
        u32 mission = GfDataMercenaries::getTeamMission(team);
        GfGameMercenaries::execMissionRewardByTeamID(team);
        if (GfDataMercenaries::isEnableOrder(mission)) {
          GfGameMercenaries::setMissionFlag(mission, 1);
        }
        GfMenuReference::setReferenceTeamID(team + 1);
      }
      ui::UIObjectListener::reciveEvent(event, handle);
    }
    break;
  case 8:
    if (event.unknown0c == 1) {
      if (m_menuObjMercenaries->unknown9e == 0) {
        m_menuObjMercenaries->unknown9e = 1;
        m_menuObjMercenaries->unknown0e8.unknown005();
        m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardComp);
        m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardComp2);
        m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardComp3);
        m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardComp4);
        m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardComp5);
      } else {
        int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 6, 0);
        GfMenuObject::hookCtrlEvent(handle, ctrl);
        GfMenuObject::disableInput(handle);
      }
    }
    break;
  case GfMenuTypes::unknown003_33: {
    u32 team = GfMenuReference::getReferenceTeamID();
    updateBladeList(m_menuObjMercenaries->unknown50, team);
    m_menuObjMercenaries->unknown9e = 0;
    m_menuObjMercenaries->unknown0e8.unknown005();
    m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardStart);
    m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardStart2);
    m_menuObjMercenaries->unknown0e8.unknown002(&GfMenuObjMercenaries::seqRewardStart3);
    break;
  }
  case GfMenuTypes::unknown003_34:
    GfMenuObject::disableInput(handle);
    acc.setDisp(false);
    break;
  }
}

void GfMenuObjMercenaries::MissionListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    setupMissionList(acc, m_menuObjMercenaries->m_menuMissionList);
    GfMenuObjUtil::CursorParam param;
    param.unknown00 = ui::UIObjectAcc(handle).getParentHandle();
    param.unknown04 = acc.searchSibiling("IMG_mis_list_cursor");
    param.m_cursorSetting.unknown18 = 5;
    param.unknown1a = 1;
    param.unknown08 = "LAY_mis@%02d";
    m_menuObjMercenaries->unknown90 = GfMenuObjUtil::createCursor(param);
    ui::UIObjectAcc bar(m_menuObjMercenaries->unknown18, "IMG_mis_scroll_bar");
    if (bar.isValid()) {
      GfMenuObjUtil::createVScrollBarPlugin(bar.unknown10, m_menuObjMercenaries->m_menuMissionList, "IMG_mis_scroll_base", true);
      bar.setDisp(true);
      bar.setAddColor("gray");
    }
    GfMenuObject::disableInput(handle);
    break;
  }
  case 6: {
    u32 index = event.unknown08;
    m_menuObjMercenaries->m_menuMissionList->setIndex(index);
    u32 selected = m_menuObjMercenaries->m_menuMissionList->getIndex(true);
    m_menuObjMercenaries->unknown90->inputChange(selected);
    GfMenuReference::setReferenceMissionID(m_menuObjMercenaries->m_menuMissionList->getContents(m_menuObjMercenaries->m_menuMissionList->getIndex(false)).unknown00);
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
  case GfMenuTypes::unknown003_33: {
    updateMissionList(m_menuObjMercenaries->m_menuMissionList, GfMenuReference::getReferenceZoneID());
    GfMenuReference::setReferenceMissionID(0);
    m_menuObjMercenaries->unknown90->open(0);
    GfMenuObject::setupInputSelectionFromList(handle, *m_menuObjMercenaries->m_menuMissionList);
    GfMenuObject::enableInput(handle);
    acc.setDisp(true);
    ui::UIObjectAcc owner(m_menuObjMercenaries->unknown18);
    GfMenuObjOperationInfo::open(handle, owner.searchChild("LAY_mis_select"), 0, 0);
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1:
      if (m_menuObjMercenaries->m_menuMissionList->getSize() != 0) {
        unknown002(m_menuObjMercenaries->unknown18, "LAY_mis_detail", GfMenuTypes::unknown003_33);
        GfDataMercenaries::clearNewMission(GfMenuReference::getReferenceMissionID());
        GfMenuObject::disableInput(handle);
      }
      break;
    case 2: {
      unknown002(m_menuObjMercenaries->unknown18, "LAY_mission", GfMenuTypes::unknown003_34);
      {
        ui::UIObjectAcc owner(m_menuObjMercenaries->unknown18);
        unknown163(owner.searchChild("LAY_location"), GfMenuTypes::unknown003_33, 0);
      }
      GfMenuObject::disableInput(handle);
      break;
    }
    }
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObject::disableInput(handle);
    break;
  case GfMenuTypes::unknown003_257: {
    GfMenuObject::enableInput(handle);
    ui::UIObjectAcc owner(m_menuObjMercenaries->unknown18);
    GfMenuObjOperationInfo::open(handle, owner.searchChild("LAY_mis_select"), 0, 0);
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjMercenaries::LaunchListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupFormBladeSelect(acc, m_menuObjMercenaries->unknown50);
    GfMenuObject::migrateInput(acc.searchChild("LAY_form_bl"), handle);
    GfMenuObject::disableInput(handle);
    break;
  case 3:
    if (event.unknown08 == 5) {
      for (u32 i = 1; i <= 6; i++) {
        mm::mtl::FixStr<32> name;
        name.format("LAY_form_bl_plate@%02d", i);
        u32 plateHandle = acc.searchChild(name.c_str());
        ui::UIObjectAcc plate(plateHandle);
        name.format("blade_default_position%02d", i);
        mm::Rect<s16> rect;
        acc.getLayoutRect(name.c_str(), rect);
        GfMenuObjUtil::CtrlParam param;
        plate.getPos(param.unknown26);
        param.unknown26.x = rect.x;
        param.unknown26.y = rect.y;
        param.unknown08 = 0x80;
        param.unknown0c = 1;
        param.unknown00 = 0.2f;
        GfMenuObjUtil::startCtrl(plateHandle, param, nullptr);
      }
    }
    return;
  case 8:
    if (event.unknown0c == 1) {
      m_menuObjMercenaries->m_menuCallContext->reset();
      m_menuObjMercenaries->unknown388 = 0x25;
      GfMenuObjCommonText::open(m_menuObjMercenaries->m_menuCallContext, m_menuObjMercenaries->unknown388, 0);
      GfMenuObject::setCallContextEventHandler(m_menuObjMercenaries->m_menuCallContext, handle);
      GfMenuObject::disableInput(handle);
    }
    return;
  case GfMenuTypes::unknown003_33: {
    u32 team = GfMenuReference::getReferenceTeamID();
    updateBladeList(m_menuObjMercenaries->unknown50, team);
    ui::UIObjectAcc blades(acc.searchChild("LAY_form_bl"));
    blades.setDisp(true);
    for (u32 i = 0; i < 6; i++) {
      mm::mtl::FixStr<32> name;
      name.format("LAY_form_bl_plate@%02d", i + 1);
      ui::UIObjectAcc plate(acc.searchChild(name.c_str()));
      mm::Pnt<s16> pos;
      plate.getPos(pos);
      pos.x = 0;
      plate.setPos(pos);
      name.format("LAY_form_bl_name_def@%02d", i + 1);
      u32 nameHandle = acc.searchChild(name.c_str());
      f32 alpha = m_menuObjMercenaries->unknown50->getContents(i).unknown00 == 0 ? 0.0f : 1.0f;
      ui::UIObjectAcc(nameHandle).setAlpha(alpha);
    }
    int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 5, 0);
    GfMenuObject::hookCtrlEvent(handle, ctrl);
    acc.setDisp(true);
    GfMenuObject::enableInput(handle);
    GfMenuObjOperationInfo::open(handle, 0, 0, 0);
    return;
  }
  case GfMenuTypes::unknown003_34:
    acc.setDisp(false);
    GfMenuObject::disableInput(handle);
    return;
  case 0x41:
    if (m_menuObjMercenaries->m_menuCallContext != nullptr && m_menuObjMercenaries->m_menuCallContext->unknown0c == event.unknown08) {
      u16 result = event.unknown10_u16;
      GfMenuReference::getReferenceMissionID();
      if (result == 0 && m_menuObjMercenaries->unknown388 == 0x25) {
        unknown002(m_menuObjMercenaries->unknown18, "LAY_mission", GfMenuTypes::unknown003_33);
        int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 6, 0);
        GfMenuObject::hookCtrlEvent(handle, ctrl);
        GfMenuObject::disableInput(handle);
      }
    }
    return;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

// Ruling 8 (P4): the nine listener blocks (look up the layout, new at its own line of the original file, register, attach call 0x4c) are written out. A template helper taking the
// listener type matches the code (579 of 579 instructions) but has one operator new line where the game has nine (215, 262, 267, 272, 277, 282, 287, 292, 297).
void GfMenuObjMercenaries::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 215 as in the original file: it is the line argument of operator new.
#line 215
  unknown173(main, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this));
  attachExternalCall(0x4c, main);
  u32 location = acc.searchChild("LAY_location");
// __LINE__ must be 262 as in the original file: it is the line argument of operator new.
#line 262
  unknown173(location, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) LocationListener(this));
  attachExternalCall(0x4c, location);
  u32 locationSelect = acc.searchChild("LAY_loc_select");
// __LINE__ must be 267 as in the original file: it is the line argument of operator new.
#line 267
  unknown173(locationSelect, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) LocationSelectListener(this));
  attachExternalCall(0x4c, locationSelect);
  u32 mission = acc.searchChild("LAY_mission");
// __LINE__ must be 272 as in the original file: it is the line argument of operator new.
#line 272
  unknown173(mission, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MissionListener(this));
  attachExternalCall(0x4c, mission);
  u32 missionList = acc.searchChild("LAY_mis_list");
// __LINE__ must be 277 as in the original file: it is the line argument of operator new.
#line 277
  unknown173(missionList, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MissionListListener(this));
  attachExternalCall(0x4c, missionList);
  u32 missionDetail = acc.searchChild("LAY_mis_detail");
// __LINE__ must be 282 as in the original file: it is the line argument of operator new.
#line 282
  unknown173(missionDetail, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MissionDetailListener(this));
  attachExternalCall(0x4c, missionDetail);
  u32 fieldSkill = acc.searchChild("LAY_fs_activate");
// __LINE__ must be 287 as in the original file: it is the line argument of operator new.
#line 287
  unknown173(fieldSkill, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MissionFieldSkillListener(this));
  attachExternalCall(0x4c, fieldSkill);
  u32 reward = acc.searchChild("LAY_reward");
// __LINE__ must be 292 as in the original file: it is the line argument of operator new.
#line 292
  unknown173(reward, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MissionRewardListener(this));
  attachExternalCall(0x4c, reward);
  u32 form = acc.searchChild("LAY_form");
// __LINE__ must be 297 as in the original file: it is the line argument of operator new.
#line 297
  unknown173(form, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) LaunchListener(this));
  attachExternalCall(0x4c, form);
  ui::UISelectObjList::CreateParam createParam;
  createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown30 = ui::UISelectObjList::create(createParam);
  createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown40 = ui::UISelectObjList::create(createParam);
  unknown0b8 = GfMenuBladeList::create();
  unknown0b8->setIndex(0);
  unknown0c0 = GfMenuBladeList::create();
  unknown0c0->setIndex(0);
  unknown0c8 = GfMenuBladeList::create();
  unknown0c8->setIndex(0);
  unknown50 = GfMenuBladeList::create();
  unknown50->setIndex(0);
  unknown58 = GfMenuFieldSkillList::create();
  ui::UIListInfoBase::SetupParam fieldSkillParam;
  fieldSkillParam.unknown08 = 1;
  unknown58->setup(getAllocator(ALLOCATOR_UNKNOWN_0), fieldSkillParam);
  unknown60 = GfMenuBladeList::create();
  unknown60->setIndex(0);
  unknown0a8 = GfMenuBladeList::create();
  unknown0b0 = GfMenuFieldSkillList::create();
  unknown0b0->setup(getAllocator(ALLOCATOR_UNKNOWN_0), fieldSkillParam);
  m_menuMissionList = GfMenuMissionList::create();
  m_menuMissionList->setIndex(0);
  m_menuTeamList = GfMenuTeamList::create();
  m_menuTeamList->setIndex(0);
  unknown380 = unknown160();
  unknown380->unknown162(1);
  m_menuCallContext = GfMenuCallContext::create();
  GfMenuObject::initialize();
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjMercenaries>(const mm::mtl::Delegate<bool()> *);
