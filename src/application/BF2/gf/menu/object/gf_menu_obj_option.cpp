#include "gf/menu/object/gf_menu_obj_option.h"

#include <string.h>

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_util_save_data.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_fade.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_manager.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x86;

GfMenuObjOption::GfMenuObjOption(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(0), unknown4c(0), m_menuCallContext(nullptr), unknown128(this), unknown3b8(false),
      unknown3bc(-1), unknown3c0(false), unknown3c1(false), unknown3c2(-1) {
  m_menuCallContext = GfMenuCallContext::create();
}

GfMenuObjOption::~GfMenuObjOption() {
  mm::mtl::safeRelease(m_menuCallContext);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown28);
}

void GfMenuObjOption::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
// __LINE__ must be 96 as in the original file: it is the line argument of operator new.
#line 96
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  mainListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main.unknown10, mainListener);
  if (mainListener != nullptr) {
    mainListener->release();
  }
  attachExternalCall(unknown001, main.unknown10);
  {
    ui::UIObjectAcc submenu(main.unknown10, "LAY_submenu");
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown28 = ui::UISelectObjList::create(param);
    unknown28->pickupObject(submenu.unknown10, "LAY_submenu_item@%02d", 1);
// __LINE__ must be 112 as in the original file: it is the line argument of operator new.
#line 112
    SubMenuListener *subMenuListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SubMenuListener(this);
    subMenuListener->addRef();
    ui::UIEventManager::get()->registObjectListener(submenu.unknown10, subMenuListener);
    if (subMenuListener != nullptr) {
      subMenuListener->release();
    }
    sendOpenEvent(submenu.unknown10, 0, 0.0f);
  }
  u8 *optionName = GfDataBdat::getFP(BDAT_MENU_OPTION_NAME_MS);
  mm::mtl::FixStr<32> name;
  {
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown30 = ui::UISelectObjList::create(param);
  }
  {
    ui::UIObjectAcc cam(main.unknown10, "LAY_cam");
    u32 camCount = cam.countChild("LAY_cam_item@%02d", 1);
    u8 *camOption = GfDataBdat::getFP(BDAT_MNU_OPTION_CAMERA);
    if (camOption != nullptr) {
      for (u32 i = 0; i < camCount; i++) {
        if (i < static_cast<u32>(Bdat::getIdCount(camOption))) {
          u32 nameId = Bdat::getVal(camOption, "name_id", i + 1).valueU16;
          if (nameId != 0) {
            name.format("TXT_cam_item_name@%02d", i + 1);
            ui::UIObjectAcc text(cam.unknown10, name.c_str());
            text.setText(ui::UIStr(optionName, nameId));
          }
        } else {
          name.format("LAY_cam_item@%02d", i + 1);
          cam.setDispChild(false, name.c_str());
        }
      }
    }
// __LINE__ must be 157 as in the original file: it is the line argument of operator new.
#line 157
    ItemListListener *camListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemListListener(this);
    camListListener->addRef();
    ui::UIEventManager::get()->registObjectListener(cam.unknown10, camListListener);
    if (camListListener != nullptr) {
      camListListener->release();
    }
// __LINE__ must be 158 as in the original file: it is the line argument of operator new.
#line 158
    ItemSettingListener *camSettingListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemSettingListener(this);
    camSettingListener->addRef();
    ui::UIEventManager::get()->registObjectListener(cam.searchSibiling("LAY_cam_setting"), camSettingListener);
    if (camSettingListener != nullptr) {
      camSettingListener->release();
    }
  }
  {
    ui::UIObjectAcc snd(main.unknown10, "LAY_snd");
    u32 sndCount = snd.countChild("LAY_snd_item@%02d", 1);
    u8 *sndOption = GfDataBdat::getFP(BDAT_MNU_OPTION_SOUND);
    if (sndOption != nullptr) {
      for (u32 i = 0; i < sndCount; i++) {
        u32 nameId = Bdat::getVal(sndOption, "name_id", i + 1).valueU16;
        if (nameId != 0) {
          name.format("TXT_snd_item_name@%02d", i + 1);
          ui::UIObjectAcc text(snd.unknown10, name.c_str());
          text.setText(ui::UIStr(optionName, nameId));
        }
      }
    }
// __LINE__ must be 186 as in the original file: it is the line argument of operator new.
#line 186
    ItemListListener *sndListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemListListener(this);
    sndListListener->addRef();
    ui::UIEventManager::get()->registObjectListener(snd.unknown10, sndListListener);
    if (sndListListener != nullptr) {
      sndListListener->release();
    }
// __LINE__ must be 187 as in the original file: it is the line argument of operator new.
#line 187
    ItemSettingListener *sndSettingListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemSettingListener(this);
    sndSettingListener->addRef();
    ui::UIEventManager::get()->registObjectListener(snd.searchSibiling("LAY_snd_setting"), sndSettingListener);
    if (sndSettingListener != nullptr) {
      sndSettingListener->release();
    }
  }
  {
    ui::UIObjectAcc dis(main.unknown10, "LAY_dis");
// __LINE__ must be 197 as in the original file: it is the line argument of operator new.
#line 197
    ItemListListener *disListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemListListener(this);
    disListListener->addRef();
    ui::UIEventManager::get()->registObjectListener(dis.unknown10, disListListener);
    if (disListListener != nullptr) {
      disListListener->release();
    }
// __LINE__ must be 198 as in the original file: it is the line argument of operator new.
#line 198
    ItemSettingListener *disSettingListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemSettingListener(this);
    disSettingListener->addRef();
    ui::UIEventManager::get()->registObjectListener(dis.searchSibiling("LAY_dis_setting"), disSettingListener);
    if (disSettingListener != nullptr) {
      disSettingListener->release();
    }
  }
  m_option = GfGameUtilSaveData::getValidOptionData();
  unknown3c0 = GfManager::isExecModeAdvertize();
  if (!unknown3c0) {
    GfMenuObjMainMenu2::setSubIndexText(0x18);
    unknown3c1 = false;
  } else {
    GfMenuObjOperationInfo::open(0, 0, 0, 0);
    unknown3c1 = true;
  }
  GfMenuObject::initialize();
}

void GfMenuObjOption::finalize() { GfMenuObject::finalize(); }

void GfMenuObjOption::update() {
  unknown128.unknown003();
  GfMenuObject::update();
}

int GfMenuObjOption::getVolumeValue(u8 level, u8 levelMax) {
  f32 volume = (1.0f / levelMax) * level;
  if (volume > 1.0f) {
    volume = 1.0f;
  }
  return static_cast<int>(volume * 255.0f);
}

u32 GfMenuObjOption::getGammaValue(u8 level, u8 levelMax) {
  u32 value = 0xff;
  if (level != levelMax) {
    u32 scaled = static_cast<int>((static_cast<f32>(level) / levelMax) * 256.0f);
    if (scaled < 0x100) {
      value = scaled;
    }
  }
  return value;
}

u8 GfMenuObjOption::getVolumeLevel(u8 value, u8 levelMax) {
  u8 level = levelMax;
  if (value != 0xff) {
    f32 step = 255.0f / levelMax;
    f32 volume = value / step;
    level = static_cast<int>(volume + (volume > 0.0f ? 0.5f : -0.5f));
  }
  return level;
}

u8 GfMenuObjOption::getGammaLevel(u16 value, u8 levelMax) {
  u8 level = levelMax;
  if (value != 0xff) {
    f32 ratio = value / 255.0f;
    f32 gamma = levelMax * ratio;
    level = static_cast<int>(gamma + (gamma > 0.0f ? 0.5f : -0.5f));
  }
  return level;
}

bool GfMenuObjOption::attach(GfMenuCallContext *context) { return unknown151(context, unknown001); }

bool GfMenuObjOption::seqSave() {
  ui::UIObjectAcc acc(unknown18, "LAY_submenu");
  GfMenuObject::disableInput(acc.unknown10);
  GfMenuObjMainMenu2::setCloseKeyEnable(false);
  unknown3bc = GfReqCommand::reqSaveOption();
  GfMenuObjFade::dispSaving(true, 0);
  return true;
}

bool GfMenuObjOption::seqSaveWait() {
  if (!GfReqManager::isValid(unknown3bc)) {
    GfMenuObjFade::dispSaving(false, 0);
    unknown3bc = -1;
    ui::UIObjectAcc main(unknown18, "LAY_main");
    GfMenuObject::termCallContext(main.unknown10);
    main.setTerm();
    GfMenuObjMainMenu2::setCloseKeyEnable(true);
    ui::UIObjectAcc submenu(unknown18, "LAY_submenu");
    GfMenuObject::enableInput(submenu.unknown10);
    return true;
  }
  return false;
}

void GfMenuObjOption::updateInfo(u32 index) {
  ui::UIObjectAcc acc(unknown48);
  if (acc.isValid()) {
    u8 *menuMs = GfDataBdat::getFP(BDAT_MENU_OPTION_CAP_MS);
    u32 id = Bdat::getVal(unknown40, "cap_id", index + 1).valueU16;
    acc.setText(ui::UIStr(menuMs, id));
  }
}

void GfMenuObjOption::dispItemBase(u32 type, u32 index, bool isDisp) {
  mm::mtl::FixStr<32> name;
  if (type == 0) {
    name.format("IMG_cam_item_base@%02d", index + 1);
  } else if (type == 1) {
    name.format("IMG_snd_item_base@%02d", index + 1);
  } else if (type == 2) {
    name.format("IMG_dis_item_base@%02d", index + 1);
  }
  ui::UIObjectAcc acc(unknown18, name.c_str());
  acc.setAlpha(isDisp ? 1.0f : 0.0f);
}

void GfMenuObjOption::initOptionData(SDataOption &option) {
  mm::mtl::FixedVector<Level, 32> levels;
  option.unknown001();
  getDefaultLevel(0, levels);
  convLevelListToOptionData(0, levels, option);
  getDefaultLevel(1, levels);
  convLevelListToOptionData(1, levels, option);
  getDefaultLevel(2, levels);
  u8 *disp = GfDataBdat::getFP(BDAT_MNU_OPTION_DISP);
  u32 index = 1 - Bdat::getIdTop(disp);
  option.m_sSoundUiOption._1a = getGammaValue(levels[index].unknown00, levels[index].unknown01);
}

void GfMenuObjOption::ItemSettingListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    GfMenuObject::enableInput(acc.unknown10);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    break;
  case GfMenuTypes::unknown003_34:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred helper: appends the default and maximum level of each row of a sound or display option table; original name unknown.
static void unknown002(mm::mtl::FixedVector<GfMenuObjOption::Level, 32> &levels, u8 *bdat) {
  u32 count = Bdat::getIdCount(bdat);
  for (u32 i = 0; i < count; i++) {
    u32 id = i + 1;
    GfMenuObjOption::Level level;
    level.unknown00 = Bdat::getVal(bdat, "default_level", id).valueU16;
    level.unknown01 = Bdat::getVal(bdat, "max_level", id).valueU16;
    levels.push_back(level);
    if (levels.size() == 32) {
      break;
    }
  }
}

void GfMenuObjOption::getDefaultLevel(u32 type, mm::mtl::FixedVector<Level, 32> &levels) {
  levels.clear();
  if (type == 0) {
    u8 *camera = GfDataBdat::getFP(BDAT_MNU_OPTION_CAMERA);
    u8 *maxLevel = GfDataBdat::getFP(BDAT_CAM_MAX_LEVEL);
    u32 count = Bdat::getIdCount(camera);
    for (u32 i = 0; i < count; i++) {
      u32 id = i + 1;
      Level level;
      level.unknown00 = Bdat::getVal(camera, "default_level", id).valueU16;
      const char *name = Bdat::getVal(camera, "setting_name", id).valueString;
      if (name != nullptr && Bdat::getMember(maxLevel, name) != nullptr) {
        level.unknown01 = Bdat::getVal(maxLevel, name, 1).valueU16;
      } else {
        level.unknown01 = 2;
      }
      levels.push_back(level);
      if (levels.size() == 32) {
        break;
      }
    }
  } else if (type == 1) {
    unknown002(levels, GfDataBdat::getFP(BDAT_MNU_OPTION_SOUND));
  } else if (type == 2) {
    unknown002(levels, GfDataBdat::getFP(BDAT_MNU_OPTION_DISP));
  }
}

void GfMenuObjOption::convLevelListToOptionData(u32 type, const mm::mtl::FixedVector<Level, 32> &levels, SDataOption &option) {
  if (type == 0) {
    u8 *camera = GfDataBdat::getFP(BDAT_MNU_OPTION_CAMERA);
    u32 top = Bdat::getIdTop(camera);
    option.unknown04[0] = levels[1 - top].unknown00 == 1;
    option.unknown04[1] = levels[2 - top].unknown00 == 1;
    u8 level = levels[3 - top].unknown00;
    option.unknown04[4] = level != 0 ? level - 1 : 0;
    level = levels[4 - top].unknown00;
    option.unknown04[3] = level != 0 ? level - 1 : 0;
    level = levels[5 - top].unknown00;
    option.unknown04[5] = level != 0 ? level - 1 : 0;
    level = levels[6 - top].unknown00;
    option.unknown04[6] = level != 0 ? level - 1 : 0;
    option.unknown04[7] = levels[7 - top].unknown00 == 1;
  } else if (type == 1) {
    u8 *sound = GfDataBdat::getFP(BDAT_MNU_OPTION_SOUND);
    u32 top = Bdat::getIdTop(sound);
    option.m_sSoundUiOption._1c = levels[1 - top].unknown00 == 1;
    option.m_sSoundUiOption.unknown02 = getVolumeValue(levels[2 - top].unknown00, levels[2 - top].unknown01);
    option.m_sSoundUiOption.unknown04 = getVolumeValue(levels[3 - top].unknown00, levels[3 - top].unknown01);
    option.m_sSoundUiOption.unknown0e = getVolumeValue(levels[4 - top].unknown00, levels[4 - top].unknown01);
    option.m_sSoundUiOption.unknown10 = getVolumeValue(levels[5 - top].unknown00, levels[5 - top].unknown01);
    option.m_sSoundUiOption.unknown14 = getVolumeValue(levels[6 - top].unknown00, levels[6 - top].unknown01);
    option.m_sSoundUiOption.unknown0a = getVolumeValue(levels[7 - top].unknown00, levels[7 - top].unknown01);
    option.m_sSoundUiOption.unknown16 = getVolumeValue(levels[8 - top].unknown00, levels[8 - top].unknown01);
  } else if (type == 2) {
    u8 *disp = GfDataBdat::getFP(BDAT_MNU_OPTION_DISP);
    u32 index = 1 - Bdat::getIdTop(disp);
    option.m_sSoundUiOption._1a = getGammaValue(levels[index].unknown00, levels[index].unknown01);
  }
}

void GfMenuObjOption::convOptionDataToLevelList(u32 type, const SDataOption &option) {
  unknown50.clear();
  getDefaultLevel(type, unknown50);
  if (type == 0) {
    u8 *camera = GfDataBdat::getFP(BDAT_MNU_OPTION_CAMERA);
    u32 top = Bdat::getIdTop(camera);
    unknown50[1 - top].unknown00 = option.unknown04[0] ? 1 : 2;
    unknown50[2 - top].unknown00 = option.unknown04[1] ? 1 : 2;
    unknown50[3 - top].unknown00 = option.unknown04[4] + 1;
    unknown50[4 - top].unknown00 = option.unknown04[3] + 1;
    unknown50[5 - top].unknown00 = option.unknown04[5] + 1;
    unknown50[6 - top].unknown00 = option.unknown04[6] + 1;
    unknown50[7 - top].unknown00 = option.unknown04[7] ? 1 : 2;
  } else if (type == 1) {
    u8 *sound = GfDataBdat::getFP(BDAT_MNU_OPTION_SOUND);
    u32 top = Bdat::getIdTop(sound);
    unknown50[1 - top].unknown00 = option.m_sSoundUiOption._1c ? 1 : 2;
    unknown50[2 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown02, unknown50[2 - top].unknown01);
    unknown50[3 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown04, unknown50[3 - top].unknown01);
    unknown50[4 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown0e, unknown50[4 - top].unknown01);
    unknown50[5 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown10, unknown50[5 - top].unknown01);
    unknown50[6 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown14, unknown50[6 - top].unknown01);
    unknown50[7 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown0a, unknown50[7 - top].unknown01);
    unknown50[8 - top].unknown00 = getVolumeLevel(option.m_sSoundUiOption.unknown16, unknown50[8 - top].unknown01);
  } else if (type == 2) {
    u8 *disp = GfDataBdat::getFP(BDAT_MNU_OPTION_DISP);
    u32 top = Bdat::getIdTop(disp);
    unknown50[1 - top].unknown00 = getGammaLevel(option.m_sSoundUiOption._1a, unknown50[1 - top].unknown01);
  }
}

void GfMenuObjOption::refreshLevel(u32 type) {
  mm::mtl::FixStr<32> name;
  const char *typeName = nullptr;
  switch (type) {
  case 0:
    typeName = "cam";
    break;
  case 1:
    typeName = "snd";
    break;
  case 2:
    typeName = "dis";
    break;
  }
  for (u32 i = 0; i < unknown50.size(); i++) {
    if (unknown50[i].unknown01 == 2) {
      name.format("TXT_%s_item_param_on@%02d", typeName, i + 1);
      ui::UIObjectAcc on(unknown18, name.c_str());
      name.format("TXT_%s_item_param_off@%02d", typeName, i + 1);
      ui::UIObjectAcc off(unknown18, name.c_str());
      on.setDisp(unknown50[i].unknown00 == 1);
      off.setDisp(unknown50[i].unknown00 == 2);
    } else {
      name.format("IMG_%s_item_param_base@%02d", typeName, i + 1);
      ui::UIObjectAcc base(unknown18, name.c_str());
      name.format("IMG_%s_item_param_point@%02d", typeName, i + 1);
      ui::UIObjectAcc point(unknown18, name.c_str());
      if (base.isValid() && point.isValid()) {
        f32 ratio = mm::clamp(static_cast<f32>(unknown50[i].unknown00 - 1) / static_cast<f32>(unknown50[i].unknown01 - 1), 0.0f, 1.0f);
        GfMenuObjUtil::placeObjectHRatio(base.unknown10, point.unknown10, ratio, -4);
        if (type == 2 && i + 1 == 1) {
          GfMenuManager::applyGammaCorrectValue(ratio);
        }
      }
    }
  }
}

void GfMenuObjOption::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 2: {
    SDataOption &saved = GfGameUtilSaveData::getValidOptionData();
    if (m_menuObjOption->unknown3c2 != -1) {
      convLevelListToOptionData(m_menuObjOption->unknown3c2, m_menuObjOption->unknown50, m_menuObjOption->m_option);
    }
    m_menuObjOption->m_option.m_sSoundUiOption.unknown00 = static_cast<int>(m_menuObjOption->m_option.m_sSoundUiOption.unknown02 * 0.875f);
    m_menuObjOption->m_option.m_sSoundUiOption.unknown06 = m_menuObjOption->m_option.m_sSoundUiOption.unknown00;
    m_menuObjOption->m_option.m_sSoundUiOption.unknown08 = m_menuObjOption->m_option.m_sSoundUiOption.unknown04;
    m_menuObjOption->m_option.m_sSoundUiOption.unknown12 = m_menuObjOption->m_option.m_sSoundUiOption.unknown10;
    m_menuObjOption->m_option.m_sSoundUiOption.unknown0c = m_menuObjOption->m_option.m_sSoundUiOption.unknown0a;
    m_menuObjOption->m_option.m_sSoundUiOption.unknown18 = m_menuObjOption->m_option.m_sSoundUiOption.unknown16;
    bool isSame = true;
    for (u32 i = 0; i < sizeof(saved.unknown04); i++) {
      if (saved.unknown04[i] != m_menuObjOption->m_option.unknown04[i]) {
        isSame = false;
        break;
      }
    }
    u32 fade;
    if (isSame && !saved.m_sSoundUiOption.isDirty(m_menuObjOption->m_option.m_sSoundUiOption)) {
      fade = 2;
    } else {
      saved = m_menuObjOption->m_option;
      GfGameUtilSaveData::flushOptionSaveData();
      m_menuObjOption->unknown128.unknown005();
      m_menuObjOption->unknown128.unknown002(&GfMenuObjOption::seqSave);
      m_menuObjOption->unknown128.unknown002(&GfMenuObjOption::seqSaveWait);
      fade = 0;
    }
    GfMenuObjUtil::setCommonFadeOut(acc.unknown10, fade, 0);
    break;
  }
  case 3:
    if (event.unknown08 == 2) {
      GfMenuObject::termCallContext(acc.unknown10);
      acc.setTerm();
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred helper: takes the text table, description text and setting layout of one option type; original name unknown.
static void unknown009(GfMenuObjOption::ItemListListener &listener, ui::UIObjectAcc &acc, u32 table, const char *info, const char *setting) {
  listener.m_menuObjOption->unknown40 = GfDataBdat::getFP(table);
  listener.m_menuObjOption->unknown48 = acc.searchChild(info);
  listener.m_menuObjOption->unknown4c = acc.searchSibiling(setting);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: GfMenuObjOption::ItemListListener::reciveEvent (0x71004a4544). Same helper and argument order as in GfMenuObjBlKizunaRing, where the forms tried are listed. Here, written in the
// listener, `event == id` swaps the compare and `id == event` reads the id before the event word (0x71004a48b4); so does a helper taking the context.
static bool isDecideEventOfCall(u32 flag, u32 param, u32 call) { return flag == 0 && call == param; }

void GfMenuObjOption::ItemListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    if (strcmp(acc.getName(), "LAY_cam") == 0) {
      unknown0c = 0;
    } else if (strcmp(acc.getName(), "LAY_snd") == 0) {
      unknown0c = 1;
    } else if (strcmp(acc.getName(), "LAY_dis") == 0) {
      unknown0c = 2;
    }
    break;
  case 3:
    switch (event.unknown08) {
    case 0:
      break;
    case 1:
      if (m_menuObjOption->unknown38 != nullptr) {
        GfMenuObject::resetInputSelection(acc.unknown10);
        GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjOption->unknown30);
        m_menuObjOption->unknown38->setDisp(true);
      }
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      GfMenuObject::sendOpenEvent(m_menuObjOption->unknown4c, 0, 0.0f);
      break;
    default:
      acc.setDisp(false);
      break;
    }
    break;
  case GfMenuTypes::unknown003_34:
    if (m_menuObjOption->unknown38 != nullptr) {
      m_menuObjOption->dispItemBase(unknown0c, m_menuObjOption->unknown30->getIndex(false), true);
      m_menuObjOption->unknown38->setDisp(false);
      if (m_menuObjOption->unknown38 != nullptr) {
        m_menuObjOption->unknown38->release();
        m_menuObjOption->unknown38 = nullptr;
      }
    }
    GfMenuObjUtil::setCommonFadeOut(acc.unknown10, 2, 2);
    if (unknown0c == 2) {
      ui::UIObjectAcc preview(m_menuObjOption->unknown18, "LAY_disp_preview");
      GfMenuObjUtil::setCommonFadeOut(preview.unknown10, 0, 0);
    }
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    if (unknown0c == 2) {
      m_menuObjOption->updateInfo(index);
    } else if (index != -1 && m_menuObjOption->unknown30->getSize() != 0) {
      m_menuObjOption->unknown30->setIndex(index);
      if (previous != -1) {
        m_menuObjOption->dispItemBase(unknown0c, previous, true);
      }
      m_menuObjOption->dispItemBase(unknown0c, index, false);
      m_menuObjOption->updateInfo(index);
      if (previous != -1 && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    if (previous != -1 && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 8: {
    u64 params = event.unknown08_u64;
    switch (params >> 32) {
    case 2:
      convLevelListToOptionData(unknown0c, m_menuObjOption->unknown50, m_menuObjOption->m_option);
      m_menuObjOption->unknown3c2 = -1;
      GfMenuObject::sendCloseEvent(acc.unknown10, 0, 0.0f);
      GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_submenu"), 0, 0.0f);
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      GfMenuObject::sendCloseEvent(m_menuObjOption->unknown4c, 0, 0.0f);
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 9: {
      int index = params;
      if (index >= 0 && index < m_menuObjOption->unknown50.size()) {
        Level &level = m_menuObjOption->unknown50[index];
        int value = level.unknown00 + 1;
        if (value > level.unknown01) {
          if (level.unknown01 == 2) {
            value = 1;
          } else {
            level.unknown00 = level.unknown01;
            m_menuObjOption->refreshLevel(unknown0c);
            GfMenuObjUtil::playSECommon(2);
            break;
          }
        }
        level.unknown00 = value;
        m_menuObjOption->refreshLevel(unknown0c);
        GfMenuObjUtil::playSE(0x19);
      }
      break;
    }
    case 10: {
      int index = params;
      if (index >= 0 && index < m_menuObjOption->unknown50.size()) {
        Level &level = m_menuObjOption->unknown50[index];
        int value = level.unknown00 - 1;
        if (value < 1) {
          if (level.unknown01 == 2) {
            value = 2;
          } else {
            level.unknown00 = 1;
            m_menuObjOption->refreshLevel(unknown0c);
            GfMenuObjUtil::playSECommon(2);
            break;
          }
        }
        level.unknown00 = value;
        m_menuObjOption->refreshLevel(unknown0c);
        GfMenuObjUtil::playSE(0x19);
      }
      break;
    }
    case 11:
      m_menuObjOption->m_menuCallContext->reset();
      GfMenuObjCommonText::open(m_menuObjOption->m_menuCallContext, 0xa8, 0);
      GfMenuObject::setCallContextEventHandler(m_menuObjOption->m_menuCallContext, acc.unknown10);
      break;
    }
    break;
  }
  case GfMenuTypes::unknown003_33: {
    GfMenuObjUtil::setCommonFadeIn(acc.unknown10, 1, 2);
    if (unknown0c == 2) {
      ui::UIObjectAcc preview(m_menuObjOption->unknown18, "LAY_disp_preview");
      GfMenuObjUtil::setCommonFadeIn(preview.unknown10, 0, 0);
    }
    if (m_menuObjOption->unknown38 != nullptr) {
      m_menuObjOption->unknown38->release();
      m_menuObjOption->unknown38 = nullptr;
    }
    m_menuObjOption->convOptionDataToLevelList(unknown0c, m_menuObjOption->m_option);
    u32 cursor = 0;
    switch (unknown0c) {
    case 0:
      GfMenuObjOperationInfo::setGuideText(0x2c, m_menuObjOption->unknown3c1);
      cursor = acc.searchChild("LAY_cam_item_cursor");
      m_menuObjOption->unknown30->clear();
      m_menuObjOption->unknown30->pickupObject(acc.unknown10, "LAY_cam_item@%02d", 1);
      unknown009(*this, acc, BDAT_MNU_OPTION_CAMERA, "TXT_cam_info", "LAY_cam_setting");
      break;
    case 2:
      GfMenuObjOperationInfo::setGuideText(0x2e, m_menuObjOption->unknown3c1);
      unknown009(*this, acc, BDAT_MNU_OPTION_DISP, "TXT_dis_info", "LAY_dis_setting");
      break;
    case 1:
      GfMenuObjOperationInfo::setGuideText(0x2d, m_menuObjOption->unknown3c1);
      cursor = acc.searchChild("LAY_snd_item_cursor");
      m_menuObjOption->unknown30->clear();
      m_menuObjOption->unknown30->pickupObject(acc.unknown10, "LAY_snd_item@%02d", 1);
      unknown009(*this, acc, BDAT_MNU_OPTION_SOUND, "TXT_snd_info", "LAY_snd_setting");
      break;
    }
    if (cursor != 0) {
      ui::UICtrlCursorSelect::CursorSetting setting;
      setting.setType(0);
      setting.unknown18 = 0;
      m_menuObjOption->unknown38 = ui::UICtrlCursorSelect::create(cursor, setting, m_menuObjOption->unknown30);
    } else {
      GfMenuObject::setupInputSelection(acc.unknown10, 0, 1);
    }
    if (m_menuObjOption->unknown40 != nullptr && m_menuObjOption->unknown48 != 0) {
      m_menuObjOption->updateInfo(0);
    }
    m_menuObjOption->refreshLevel(unknown0c);
    m_menuObjOption->unknown3c2 = unknown0c;
    break;
  }
  case 0x41:
    if (isDecideEventOfCall(event.unknown10 | event.unknown14, event.unknown08, m_menuObjOption->m_menuCallContext->unknown0c)) {
      getDefaultLevel(unknown0c, m_menuObjOption->unknown50);
      m_menuObjOption->refreshLevel(unknown0c);
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjOption::SubMenuListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    unknown0c = 0;
    break;
  case 3:
    if (event.unknown08 != 0) {
      if (event.unknown08 == 1) {
        GfMenuObject::enableInput(acc.unknown10);
      } else {
        acc.setDisp(false);
        if (unknown0c == 1) {
          acc.setTerm();
        }
      }
    }
    break;
  case 6: {
    u32 index = event.unknown08;
    if (index == -1) {
      break;
    }
    u32 previous = event.unknown0c;
    mm::mtl::FixStr<32> name;
    if (previous != -1) {
      name.format("IMG_submenu_item_sel@%02d", previous + 1);
      acc.setDispChild(false, name.c_str());
    }
    name.format("IMG_submenu_item_sel@%02d", index + 1);
    acc.setDispChild(true, name.c_str());
    m_menuObjOption->unknown28->setIndex(index);
    {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 0x10000000;
      param.unknown50 = "cmn_fade_emotion";
      param.unknown58 = "fade_in_select";
      param.unknown11 = true;
      GfMenuObjUtil::startCtrl(m_menuObjOption->unknown28->getSelectObject(), param, nullptr);
    }
    {
      ui::UIObjectAcc owner(m_menuObjOption->unknown18);
      ui::UIObjectAcc indexText(acc.unknown10, "TXT_submenu_index");
      ui::UIObjectAcc infoText(acc.unknown10, "TXT_submenu_info");
      // The game reads `text` unset when the index is not 0 to 2 (0x71004a4264: the default path jumps to 0x71004a43d8, over the
      // searchChild calls, and the UIObjectAcc constructor at 0x71004a43e0 takes w8, which that path has not written).
      u32 text;
      u16 msgId;
      switch (index) {
      case 0:
        text = owner.searchChild("TXT_cam_index");
        msgId = 0x12;
        break;
      case 2:
        text = owner.searchChild("TXT_dis_index");
        msgId = 0x14;
        break;
      case 1:
        text = owner.searchChild("TXT_snd_index");
        msgId = 0x13;
        break;
      default:
        msgId = 0;
        break;
      }
      if (text != 0) {
        ui::UIObjectAcc source(text);
        ui::UIStr str;
        source.getText(str);
        indexText.setText(str);
      }
      if (msgId != 0) {
        u16 id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_MSG_MENU_DESCRIPTION, msgId);
        infoText.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_SUB_CONTENTS_MS), id));
      }
    }
    if (previous != -1 && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      int index = event.unknown08;
      if (index >= 0 && index < static_cast<int>(m_menuObjOption->unknown28->getSize())) {
        u32 target;
        switch (index) {
        case 0:
          target = acc.searchSibiling("LAY_cam");
          break;
        case 2:
          target = acc.searchSibiling("LAY_dis");
          break;
        case 1:
          target = acc.searchSibiling("LAY_snd");
          break;
        default:
          return;
        }
        if (target != 0) {
          GfMenuObject::sendCloseEvent(acc.unknown10, 0, 0.0f);
          GfMenuObject::sendOpenEvent(target, 0, 0.0f);
          GfMenuObject::disableInput(acc.unknown10);
          GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
          GfMenuObjUtil::playSECommonDecide();
        }
      }
      break;
    }
    case 2:
      if (!m_menuObjOption->unknown3c0) {
        GfMenuObject::returnFSSubLayer(m_menuObjOption);
      } else {
        GfMenuObjOperationInfo::close();
        GfMenuObject::closeFSLayer(acc.unknown10, false, false);
      }
      GfMenuObject::disableInput(acc.unknown10);
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    }
    break;
  case GfMenuTypes::unknown003_33:
    GfMenuObjUtil::setCommonFadeIn(acc.searchChild("LAY_submenu_base"), 0, 0);
    {
      int ctrl = GfMenuObjUtil::setCommonFadeIn(acc.searchChild("LAY_submenu_main"), 1, 2);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    }
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjOption->unknown28);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    GfMenuObjOperationInfo::setGuideText(0x2b, m_menuObjOption->unknown3c1);
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObjUtil::setCommonFadeOut(acc.searchChild("LAY_submenu_base"), 0, 0);
    {
      int ctrl = GfMenuObjUtil::setCommonFadeOut(acc.searchChild("LAY_submenu_main"), 2, 2);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    }
    GfMenuObject::disableInput(acc.unknown10);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}
} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjOption>(const mm::mtl::Delegate<bool()> *);
