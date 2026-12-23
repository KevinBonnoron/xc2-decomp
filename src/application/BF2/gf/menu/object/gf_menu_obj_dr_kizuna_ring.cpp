#include "gf/menu/object/gf_menu_obj_dr_kizuna_ring.h"

#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_driver_skill.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/kizunaring/gf_kizunaring_util.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_skill_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/sound/gf_sound.h"
#include "gf/util/gf_item_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_frame.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"

namespace gmo_dr_kizuna_ring {

f32 rateTbl[2] = {1.0f, 0.5f};

} // namespace gmo_dr_kizuna_ring

namespace gf {

GfMenuObjDrKizunaRing::GfMenuObjDrKizunaRing(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(false), unknown3c(0), unknown40(-1), unknown48(nullptr), unknown50(nullptr), unknown60(0), unknown68(this), unknown2f8(0),
      unknown300(nullptr), m_menuItemList(nullptr), unknown310(0) {}

GfMenuObjDrKizunaRing::~GfMenuObjDrKizunaRing() {
  mm::mtl::safeRelease(unknown50);
  mm::mtl::safeRelease(unknown28);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown300);
  mm::mtl::safeRelease(m_menuItemList);
}

void GfMenuObjDrKizunaRing::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 153 as in the original file: it is the line argument of operator new.
#line 153
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  mainListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main, mainListener);
  if (mainListener != nullptr) {
    mainListener->release();
  }
  attachExternalCall(0x66, main);
  u32 ring = acc.searchChild("LAY_dr_main");
// __LINE__ must be 159 as in the original file: it is the line argument of operator new.
#line 159
  RingListener *ringListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) RingListener(this);
  ringListener->addRef();
  ui::UIEventManager::get()->registObjectListener(ring, ringListener);
  if (ringListener != nullptr) {
    ringListener->release();
  }
  u32 scale = acc.searchChild("LAY_scale");
// __LINE__ must be 163 as in the original file: it is the line argument of operator new.
#line 163
  RingPadListener *ringPadListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) RingPadListener(this);
  ringPadListener->addRef();
  ui::UIEventManager::get()->registObjectListener(scale, ringPadListener);
  if (ringPadListener != nullptr) {
    ringPadListener->release();
  }
  u32 skillInfo = acc.searchChild("LAY_skill_info");
// __LINE__ must be 167 as in the original file: it is the line argument of operator new.
#line 167
  SkillDetailListener *skillDetailListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SkillDetailListener(this);
  skillDetailListener->addRef();
  ui::UIEventManager::get()->registObjectListener(skillInfo, skillDetailListener);
  if (skillDetailListener != nullptr) {
    skillDetailListener->release();
  }
  u32 stockSP = acc.searchChild("LAY_dr_stocksp");
// __LINE__ must be 175 as in the original file: it is the line argument of operator new.
#line 175
  DriverStockSPListener *stockSPListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) DriverStockSPListener(this);
  stockSPListener->addRef();
  ui::UIEventManager::get()->registObjectListener(stockSP, stockSPListener);
  if (stockSPListener != nullptr) {
    stockSPListener->release();
  }
  ui::UISelectObjList::CreateParam param;
  param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown28 = ui::UISelectObjList::create(param);
  unknown48 = GfMenuCallContext::create();
  unknown50 = GfMenuCallContext::create();
  unknown300 = GfMenuCallContext::create();
  m_menuItemList = GfMenuItemList::create();
  ui::UIListInfoBase::SetupParam itemParam;
  m_menuItemList->setup(getAllocator(ALLOCATOR_UNKNOWN_0), itemParam);
  disableInput(acc.searchChild("LAY_dr_main"));
  disableInput(acc.searchChild("LAY_scale"));
  GfMenuObject::initialize();
}

void GfMenuObjDrKizunaRing::finalize() { GfMenuObject::finalize(); }

void GfMenuObjDrKizunaRing::update() {
  unknown68.unknown003();
  GfMenuObject::update();
}

u32 GfMenuObjDrKizunaRing::getSkillUnlockLevel(u32 driver) {
  bool isHidden = GfMenuReference::getReferenceNumber(2) != 0;
  u32 level = 0;
  if (GfDataDriverSkill::isSkillLevelUnlock(driver, 1, isHidden)) {
    if (!GfDataDriverSkill::isSkillLevelUnlock(driver, 2, isHidden)) {
      level = 1;
    } else if (!GfDataDriverSkill::isSkillLevelUnlock(driver, 3, isHidden)) {
      level = 2;
    } else {
      level = 3;
    }
  }
  return level;
}

void GfMenuObjDrKizunaRing::movePointer(u32 handle, int index, ui::UISelectObjList *list) {
  setupInputSelection(handle, index, list->getSize());
  mm::Pnt<s16> pos;
  {
    ui::UIObjectAcc acc(list->getContents(index));
    acc.getPosCenter(pos);
  }
  changePointerPos(handle, pos);
}

void GfMenuObjDrKizunaRing::setupMain(ui::UIObjectAcc &acc) { GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_drst_spnum_S24_L1H10"), 26, 0, true); }

void GfMenuObjDrKizunaRing::setupDriverSkillInfo(ui::UIObjectAcc &acc) {
  mm::mtl::FixStr<32> name;
  name.format("TXT_dr_spnum_S20_L1H2@%02d", 1);
  GfMenuSkillAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 8, 0, 0, 1, 2, true);
  name.format("TXT_dr_spnummax_S20_L1H2@%02d", 1);
  GfMenuSkillAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 9, 0, 0, 1, 2, false);
}

void GfMenuObjDrKizunaRing::setupSkillDetail(ui::UIObjectAcc &acc) {
  GfMenuAdapterManager::beginAddAfter();
  GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_skillname_S24_L1C12"), 0, 0, 0, 1, 2, true);
  GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_infotxt_S24_L3C20"), 1, 0, 0, 1, 2, true);
  GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_spnum_S20_L1C10"), 2, 0, 0, 1, 2, true);
  mm::mtl::FixStr<32> name;
  name.format("IMG_skif_icon@%02d", 1);
  GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild(name.c_str()), 3, 0, 0, 1, 2, true);
  name.format("IMG_skif_icon_base@%02d", 1);
  GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild(name.c_str()), 5, 0, 0, 1, 2, true);
  GfMenuSkillAdapter *lock = GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_skillname_lock"), 10, 0, 0, 1, 2, true);
  lock->unknown24 = acc.searchChild("LAY_skif_lock");
  GfMenuAdapterManager::endAddAfter();
}

void GfMenuObjDrKizunaRing::setupRing(ui::UIObjectAcc &acc) {
  mm::mtl::FixStr<32> name;
  GfMenuAdapterManager::beginAddAfter();
  for (u16 level = 1; level <= 3; level++) {
    u16 line = 0;
    for (int node = level; node != level + 15; node += 3) {
      name.format("IMG_node_icon@%02d", node);
      u32 icon = acc.searchChild(name.c_str());
      if (icon != 0) {
        GfMenuSkillAdapter::createFromReferenceDriver(icon, 3, 0, line, level, 2, true);
        name.format("IMG_node_base@%02d", node);
        u32 base = acc.searchChild(name.c_str());
        if (base != 0) {
          GfMenuSkillAdapter::createFromReferenceDriver(base, 5, 0, line, level, 2, true);
        }
      }
      line++;
    }
  }
  {
    ui::UIObjectAcc image(acc.unknown10, "IMG_dr_image");
    GfMenuCharDataAdapter::createFromReferenceDriver(image.unknown10, 3, 0, false);
  }
  for (u16 level = 1; level <= 3; level++) {
    mm::mtl::FixStr<32> lockName;
    lockName.format("IMG_lock_icon@%02d", level);
    GfMenuSkillAdapter::createFromReferenceDriver(acc.searchChild(lockName.c_str()), 7, 0, 0, level, 2, true);
  }
  GfMenuAdapterManager::endAddAfter();
}

void GfMenuObjDrKizunaRing::setupRingList(ui::UIObjectAcc &acc, ui::UISelectObjList *list) {
  mm::mtl::FixStr<32> name;
  list->clear();
  for (int level = 1; level <= 3; level++) {
    name.format("LAY_lock@%02d", level);
    u32 lock = acc.searchChild(name.c_str());
    if (lock != 0) {
      list->addObject(lock);
      for (int row = 0; row < 5; row++) {
        name.format("LAY_skillspot_RL@%02d", level + row * 3);
        u32 spot = acc.searchChild(name.c_str());
        if (spot != 0) {
          list->addObject(spot);
        }
      }
    }
  }
}

void GfMenuObjDrKizunaRing::refreshRing(ui::UIObjectAcc &acc) {
  u32 driver = GfMenuReference::getReferenceDriverID(0);
  bool isHidden = GfMenuReference::getReferenceNumber(2) != 0;
  mm::mtl::FixStr<32> name;
  for (u32 level = 0; level < 3; level++) {
    for (u32 row = 0; row < 5; row++) {
      int node = level + 1 + row * 3;
      name.format("IMG_node_icon@%02d", node);
      ui::UIObjectAcc icon(acc.searchChild(name.c_str()));
      if (icon.isValid()) {
        name.format("IMG_node_base@%02d", node);
        ui::UIObjectAcc base(acc.searchChild(name.c_str()));
        if (base.isValid()) {
          if (!GfDataDriverSkill::isSkillUnlock(driver, row, level + 1, isHidden)) {
            icon.setMulColor("white");
            base.setMulColor("gray");
          } else if (GfDataDriverSkill::getSkill(driver, row, level + 1, isHidden) == 0) {
            icon.setMulColor("black");
            base.setMulColor("gray");
          } else {
            icon.setMulColor("white");
            base.setMulColor("white");
          }
        }
      }
    }
  }
}

bool GfMenuObjDrKizunaRing::isLockPos(int index) { return index % 6 == 0; }

bool GfMenuObjDrKizunaRing::isScreenLR(u32 screen) { return screen < 3; }

void GfMenuObjDrKizunaRing::setupCircle(ui::UIObjectAcc &, u32) {}

void GfMenuObjDrKizunaRing::sendEvent(u32 handle, u32 type, u32 param) { unknown140(handle, type, param, 0.0f); }

int GfMenuObjDrKizunaRing::setFadeIn(u32 handle) {
  int ctrl = GfMenuObjUtil::unknown002(handle);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjDrKizunaRing::setFadeOut(u32 handle) {
  int ctrl = GfMenuObjUtil::unknown003(handle);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

bool GfMenuObjDrKizunaRing::seqWait() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc scale(acc.searchChild("LAY_scale"));
  enableInput(scale.unknown10);
  return true;
}

bool GfMenuObjDrKizunaRing::seqExecSkill() {
  u32 driver = GfMenuReference::getReferenceDriverID(0);
  GfGameUtil::execDriverSkillLevelUp(driver, GfMenuReference::getReferenceNumber(0), GfMenuReference::getReferenceNumber(1), GfMenuReference::getReferenceNumber(2) != 0);
  return true;
}

bool GfMenuObjDrKizunaRing::seqCircleAnime() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
  u32 driver = GfMenuReference::getReferenceDriverID(0);
  u32 level = getSkillUnlockLevel(driver);
  ui::UIObjectAcc effect(main.searchChild("IMG_ring_eff"));
  bool isEnd;
  if (unknown2f8 == 0) {
    effect.startAnimation(level == 1 ? "lineb" : "linec", false);
    GfMenuObjUtil::playSE(16);
    isEnd = false;
    unknown2f8++;
  } else if (!effect.isPlayingAnimation()) {
    isEnd = true;
    unknown2f8 = 0;
  } else {
    isEnd = false;
  }
  return isEnd;
}

// `open` lives in a `{}` block that `return false` leaves and the end of the block falls out of: its destructor then has two exits, JumpThreading copies it
// into both and the game's two `bl ~UIObjectAcc` follow (0x7100459cfc and 0x7100459e8c, 176 instructions; with `open` in the body of the function, or
// both results returned from inside it, a single destructor is sunk below the test and the function has 174). The ring nodes are named by `id += 3` at the
// end of the loop body (`add w23, w20, #3` before the destructor of `node`): `index + i * 3` computes each name after it.
bool GfMenuObjDrKizunaRing::seqOpenAnime() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
  u32 index = getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0)) == 1 ? 2 : 3;
  mm::mtl::FixStr<32> name;
  if (unknown2f8 == 0) {
    u32 id = index;
    for (u32 i = 0; i < 5; i++) {
      name.format("IMG_node_eff@%02d", id);
      ui::UIObjectAcc node(main.searchChild(name.c_str()));
      node.startAnimation("skill_open", false);
      id += 3;
    }
    GfMenuObjUtil::playSE(15);
    unknown2f8++;
    return false;
  }
  {
    name.format("IMG_node_eff@%02d", index);
    ui::UIObjectAcc open(main.searchChild(name.c_str()));
    if (open.isPlayingAnimation()) {
      return false;
    }
    unknown2f8 = 0;
  }
  return true;
}

bool GfMenuObjDrKizunaRing::seqUnlockAnime() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
  ui::UIObjectAcc lock(main.searchChild("IMG_lock_open"));
  bool isEnd;
  if (unknown2f8 == 0) {
    u32 driver = GfMenuReference::getReferenceDriverID(0);
    const char *name = getSkillUnlockLevel(driver) == 1 ? "lock2" : "lock3";
    lock.startAnimation("skill_open", false);
    lock.setDisp(true);
    mm::Rect<s16> rect;
    main.getLayoutRect(name, rect);
    mm::Pnt<s16> center;
    center.x = rect.x + rect.width / 2;
    center.y = rect.y + rect.height / 2;
    lock.setPosCenter(center);
    GfMenuObjUtil::playSE(15);
    isEnd = false;
    unknown2f8++;
  } else if (!lock.isPlayingAnimation()) {
    isEnd = true;
    unknown2f8 = 0;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjDrKizunaRing::seqSkillAnime() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
  ui::UIObjectAcc open(main.searchChild("IMG_skill_open"));
  int index = GfMenuReference::getReferenceNumber(0);
  u32 level = GfMenuReference::getReferenceNumber(1);
  bool isEnd;
  if (unknown2f8 == 0) {
    mm::mtl::FixStr<32> name;
    name.format("skillspot2_R%1dL%1d", index + 1, level);
    mm::Rect<s16> rect;
    main.getLayoutRect(name.c_str(), rect);
    mm::Pnt<s16> center;
    center.x = rect.x + rect.width / 2;
    center.y = rect.y + rect.height / 2;
    open.setPosCenter(center);
    open.startAnimation("skill_learn", false);
    open.setDisp(true);
    GfMenuObjUtil::playSE(15);
    bool isHidden = GfMenuReference::getReferenceNumber(2) != 0;
    u32 driver = GfMenuReference::getReferenceDriverID(0);
    SCOM_FIELD_VOICE::createDriverKizuna(driver);
    bool isUnlock1 = GfDataDriverSkill::isSkillLevelUnlock(driver, 1, isHidden);
    bool isUnlock2 = GfDataDriverSkill::isSkillLevelUnlock(driver, 2, isHidden);
    bool isUnlock3 = GfDataDriverSkill::isSkillLevelUnlock(driver, 3, isHidden);
    u32 column = 1;
    if (isUnlock1) {
      column = 2;
    }
    if (isUnlock2) {
      column = 3;
    }
    if (isUnlock3) {
      column = 4;
    }
    if (GfDataDriverSkill::getSkillLevelUnlockNum(driver, column, isHidden) == 1) {
      unknown68.unknown002(&GfMenuObjDrKizunaRing::seqUnlockAnime);
      unknown68.unknown002(&GfMenuObjDrKizunaRing::seqCircleAnime);
      unknown68.unknown002(&GfMenuObjDrKizunaRing::seqOpenAnime);
    }
    unknown68.unknown002(&GfMenuObjDrKizunaRing::seqExecSkill);
    unknown68.unknown002(&GfMenuObjDrKizunaRing::seqComplete);
    unknown68.unknown002(&GfMenuObjDrKizunaRing::seqEndAnime);
    isEnd = false;
    unknown2f8++;
  } else if (!open.isPlayingAnimation()) {
    unknown2f8 = 0;
    refreshRing(main);
    isEnd = true;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjDrKizunaRing::seqComplete() {
  u32 driver = GfMenuReference::getReferenceDriverID(0);
  bool isSecond = GfMenuReference::getReferenceNumber(2) != 0;
  if (GfDataDriver::isKizunaringComplete(driver, isSecond)) {
    return true;
  }
  if (GfDataDriverSkill::getValidSkillNum(driver, isSecond) < 15) {
    return true;
  }
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc complete(acc.searchChild("LAY_complete"));
  switch (unknown2f8) {
  case 0: {
    complete.setDisp(true);
    ui::UIObjectAcc image(complete.searchChild("IMG_complete"));
    image.startAnimation("fade_in", false);
    ui::UIObjectAcc text(complete.searchChild("TXT_complete"));
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x10000000;
    param.unknown50 = "mnu89_complete_telop";
    param.unknown58 = "fade_in";
    param.unknown14 = 10;
    GfMenuObjUtil::startCtrl(text.unknown10, param, nullptr);
    GfMenuObjUtil::playJingle(0x10);
    unknown2f8++;
    break;
  }
  case 1: {
    ui::UIObjectAcc image(complete.searchChild("IMG_complete"));
    if (!image.isPlayingAnimation()) {
      complete.setDisp(false);
      m_menuItemList->clear();
      GfQuestReward reward;
      if (!GfKizunaringUtil::getCompleteKizunaringRewardForDriver(reward)) {
        return true;
      }
      for (u32 i = 8; i < 12; i++) {
        u16 item = reward.m_param[i].unknown44;
        if (item != 0) {
          MenuItemInfo info;
          info.unknown00 = GfItemUtil::getType(item);
          info.unknown04 = item;
          info.unknown08 = reward.m_param[i].m_developZone;
          m_menuItemList->addContents(info);
        }
      }
      GfQuestUtil::execReward(reward);
      unknown300->reset();
      GfMenuObjCommonText::openGetItem(unknown300, m_menuItemList);
      unknown2f8++;
    }
    break;
  }
  case 2:
    if (unknown300->isTerm()) {
      GfDataDriver::setKizunaringComplete(driver, isSecond);
      unknown2f8 = 0;
      return true;
    }
    break;
  }
  return false;
}

bool GfMenuObjDrKizunaRing::seqEndAnime() {
  getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0));
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
  unknown164(acc.searchChild("LAY_dr_main"), GfMenuTypes::unknown003_258);
  unknown163(acc.searchChild("LAY_skill_info"), GfMenuTypes::unknown003_33, 0);
  ui::UIObjectAcc cursor(acc.searchChild("IMG_pointcursor"));
  cursor.setDisp(true);
  cursor.startAnimation("loop", false);
  GfMenuObjMainMenu2::setCloseKeyEnable(true);
  ui::UIObjectAcc ring(unknown18, "LAY_dr_main");
  GfMenuObjMainMenu2::openCharChange(ring.unknown10, 0, false);
  return true;
}

void GfMenuObjDrKizunaRing::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMain(acc);
    getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0));
    GfMenuReference::setReferenceNumber(0, 0);
    GfMenuReference::setReferenceNumber(1, 1);
    GfMenuReference::setReferenceNumber(2, 0);
    GfMenuObjOperationInfo::add(acc.searchChild("LAY_scale"), acc.searchChild("LAY_dr_main"), 0, 0);
    GfMenuObjOperationInfo::setGuideText(0x10, 0);
    GfMenuObjMainMenu2::setSubIndexText(7);
    GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::unknown002(handle));
    GfMenuObjUtil::setPointSpeedRate(ui::UIObjectAcc(acc.searchChild("LAY_dr_main")), gmo_dr_kizuna_ring::rateTbl[0]);
    break;
  case 3:
    if (event.unknown08 == 1) {
      unknown164(acc.searchChild("LAY_dr_main"), GfMenuTypes::unknown003_258);
      ui::UIObjectAcc cursor(acc.searchChild("IMG_pointcursor"));
      cursor.startAnimation("loop", false);
      cursor.setDisp(true);
    } else if (event.unknown08 == 2) {
      acc.setDisp(false);
      acc.setTerm();
      GfMenuObjUtil::setPointSpeedRate(ui::UIObjectAcc(acc.searchChild("LAY_dr_main")), 1.0f);
      GfMenuObjOperationInfo::remove(acc.searchChild("LAY_scale"), acc.searchChild("LAY_dr_main"), 0, 0);
      GfMenuObjCharSelect::returnSubMenu();
      GfMenuObject::returnFSSubLayer(m_menuObjDrKizunaRing);
    }
    break;
  case 0x21:
    acc.setDisp(true);
    break;
  case 0x22:
    GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::unknown003(handle));
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjDrKizunaRing::DriverStockSPListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrKizunaRing->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupDriverSkillInfo(owner);
    break;
  case 8:
  case 0x105:
  case 0x106:
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjDrKizunaRing::SkillDetailListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrKizunaRing->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupSkillDetail(acc);
    m_menuObjDrKizunaRing->unknown38 = false;
    acc.setDisp(false);
    break;
  case GfMenuTypes::unknown003_33: {
    ui::UIObjectAcc caption(acc.searchChild("LAY_caption"));
    caption.setDisp(true);
    const char *name = isScreenLR(m_menuObjDrKizunaRing->unknown40 % 6) ? "drskillinfo2_2" : "drskillinfo2_1";
    mm::Rect<s16> rect;
    ui::UIObjectAcc main(owner.searchChild("LAY_dr_main"));
    main.getLayoutRect(name, rect);
    mm::Pnt<s16> pos;
    pos.x = rect.x;
    pos.y = rect.y;
    acc.setPos(pos);
    if (m_menuObjDrKizunaRing->unknown3c == 0) {
      ui::UIObjectAcc skill(acc.searchChild("LAY_skif_skill"));
      skill.setDisp(true);
      ui::UIObjectAcc lock(acc.searchChild("LAY_skif_lock"));
      lock.setDisp(false);
    } else {
      ui::UIObjectAcc skill(acc.searchChild("LAY_skif_skill"));
      skill.setDisp(false);
      ui::UIObjectAcc lock(acc.searchChild("LAY_skif_lock"));
      lock.setDisp(true);
    }
    if (!m_menuObjDrKizunaRing->unknown38) {
      setFadeIn(handle);
      m_menuObjDrKizunaRing->unknown38 = true;
    }
    u32 driver = GfMenuReference::getReferenceDriverID(0);
    u32 row = GfMenuReference::getReferenceNumber(0);
    u32 level = GfMenuReference::getReferenceNumber(1);
    int hidden = GfMenuReference::getReferenceNumber(2);
    ui::UIObjectAcc icon(acc.searchChild("IMG_skif_icon@01"));
    ui::UIObjectAcc base(acc.searchChild("IMG_skif_icon_base@01"));
    if (!GfDataDriverSkill::isSkillUnlock(driver, row, level, hidden != 0)) {
      icon.setMulColor("white");
      base.setMulColor("gray");
    } else if (GfDataDriverSkill::getSkill(driver, row, level, hidden != 0) == 0) {
      icon.setMulColor("black");
      base.setMulColor("gray");
    } else {
      icon.setMulColor("white");
      base.setMulColor("white");
    }
    break;
  }
  case GfMenuTypes::unknown003_34:
    if (m_menuObjDrKizunaRing->unknown38) {
      m_menuObjDrKizunaRing->unknown38 = false;
      setFadeOut(handle);
    }
    break;
  case GfMenuTypes::unknown003_257:
    if (!m_menuObjDrKizunaRing->unknown38) {
      setFadeIn(handle);
      m_menuObjDrKizunaRing->unknown38 = true;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjDrKizunaRing::RingListener::reciveEvent(const ui::EventData &event, u32 handle) {
  mm::Pnt<s16> pos;
  ui::UIObjectAcc owner(m_menuObjDrKizunaRing->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    setupRing(owner);
    setupRingList(acc, m_menuObjDrKizunaRing->unknown28);
    refreshRing(acc);
    {
      ui::UIInputPointer::SelectionSetup selection;
      selection.unknown10 = m_menuObjDrKizunaRing->unknown28;
      selection.unknown08 = 0x100010;
      ui::UIObjectAcc(owner.searchChild("IMG_cursor_area")).getRect(selection.unknown00, 2);
      GfMenuObject::setupPointerSelection(handle, selection);
    }
    ui::UISelectObjList *list = m_menuObjDrKizunaRing->unknown28;
    ui::UIObjectAcc(list->getContents(0)).getPosCenter(pos);
    GfMenuObject::changePointerPos(handle, pos);
    unknown0c = 1;
    {
      ui::UICtrlFrame::Setting setting;
      setting.unknown08 = "LAY_bl_icon01";
      setting.unknown00 = "IMG_maskbg";
      setting.unknown10 = "IMG_pointcursor";
      setting.unknown20 = 12;
      setting.unknown38 = m_menuObjDrKizunaRing->unknown28;
      m_menuObjDrKizunaRing->unknown30 = ui::UICtrlFrame::create(handle, setting);
    }
    if (m_menuObjDrKizunaRing->unknown30 != nullptr) {
      m_menuObjDrKizunaRing->unknown30->setupEventHanding(handle, 3);
    }
    ui::UIObjectAcc cursor(acc.searchChild("IMG_pointcursor"));
    cursor.setDisp(false);
    GfMenuObject::setupInputSelection(handle, -1, m_menuObjDrKizunaRing->unknown28->getSize());
    GfMenuObject::disableInput(handle);
    GfMenuObjMainMenu2::openCharChange(acc.unknown10, 0, false);
    break;
  }
  case 10: {
    ui::UIObjectAcc cursor(acc.unknown10, "IMG_pointcursor");
    s16 x = event.unknown08_u16;
    s16 y = event.unknown0a;
    bool isImmediate = event.unknown0c_u16 == 1;
    if (m_menuObjDrKizunaRing->unknown30 != nullptr) {
      m_menuObjDrKizunaRing->unknown30->movePoint(mm::Pnt<s16>(x, y), isImmediate);
    } else {
      pos.x = x;
      pos.y = y;
      cursor.setPosCenter(pos);
    }
    break;
  }
  case 6: {
    int index = event.unknown08;
    u32 driver = GfMenuReference::getReferenceDriverID(0);
    if (index >= 1) {
      u32 line = static_cast<u32>(index) % 6;
      u32 level = static_cast<u32>(index) / 6 + 1;
      if (line == 0) {
        GfMenuReference::setReferenceNumber(0, 5);
        GfMenuReference::setReferenceNumber(1, level);
        if (!GfDataDriverSkill::isSkillLevelUnlock(driver, level, m_menuObjDrKizunaRing->unknown60 != 0)) {
          m_menuObjDrKizunaRing->unknown3c = level;
          unknown163(owner.searchChild("LAY_skill_info"), 0x21, 0);
        } else {
          unknown163(owner.searchChild("LAY_skill_info"), 0x22, 0);
        }
      } else {
        GfMenuReference::setReferenceNumber(0, line - 1);
        GfMenuReference::setReferenceNumber(1, level);
        m_menuObjDrKizunaRing->unknown3c = 0;
        unknown164(owner.searchChild("LAY_skill_info"), 0x21);
      }
      u32 base = owner.searchChild("LAY_scale");
      if (line <= 2) {
        GfMenuObjOperationInfo::changeText(base, 9, false);
        GfMenuObjOperationInfo::changeText(base, 10, false);
      } else {
        GfMenuObjOperationInfo::changeText(base, 9, true);
        GfMenuObjOperationInfo::changeText(base, 10, true);
      }
    } else {
      unknown164(owner.searchChild("LAY_skill_info"), 0x22);
      if (index < 0) {
        break;
      }
    }
    m_menuObjDrKizunaRing->unknown40 = index;
    if (unknown0c == 1) {
      unknown0c = 0;
    } else {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 0x102:
    GfMenuObject::enableInput(handle);
    GfMenuObject::enableInput(owner.searchChild("LAY_scale"));
    unknown164(owner.searchChild("LAY_dr_skillinfo"), 0x103);
    refreshRing(acc);
    break;
  case 0x140: {
    u32 driver = event.unknown08;
    GfMenuReference::setReferenceDriverID(0, driver);
    refreshRing(acc);
    GfMenuReference::getReferenceNumber(0);
    u32 level = GfMenuReference::getReferenceNumber(1);
    int index = m_menuObjDrKizunaRing->unknown40;
    if (index == 0 || (isLockPos(index) && GfDataDriverSkill::isSkillLevelUnlock(driver, level, m_menuObjDrKizunaRing->unknown60 != 0))) {
      unknown163(owner.searchChild("LAY_skill_info"), 0x22, 0);
    } else {
      unknown163(owner.searchChild("LAY_skill_info"), 0x21, 0);
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// The test of the 0x41 event shared by the listeners (see gf_menu_obj_bl_kizuna_ring.cpp). Here the game compares the context id with event.unknown08 in that order, so the values are passed and
// compared the other way round.
static bool isDecideEventOfCall(u32 flag, u32 param, u32 call) { return flag == 0 && param == call; }

void GfMenuObjDrKizunaRing::RingPadListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrKizunaRing->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObjOperationInfo::setActionEnable(handle, 0xd, GfGameManager::isClearGame());
    GfMenuObject::setupInputSelection(handle, 0, 6);
    GfMenuObject::disableInput(handle);
    break;
  case 6:
    break;
  case 8: {
    int next;
    switch (event.unknown0c) {
    case 1: {
      bool isOpen = false;
      if (m_menuObjDrKizunaRing->unknown3c == 0) {
        if (!m_menuObjDrKizunaRing->unknown38) {
          return;
        }
        u32 driver = GfMenuReference::getReferenceDriverID(0);
        u32 row = GfMenuReference::getReferenceNumber(0);
        u32 level = GfMenuReference::getReferenceNumber(1);
        bool hidden = GfMenuReference::getReferenceNumber(2) != 0;
        u32 cost = GfDataDriverSkill::getSkillPointFromBdat(driver, row, level, hidden);
        DataParamAcc param(3, driver, GimmickType());
        if (GfDataDriverSkill::getSkill(driver, row, level, hidden) == 0) {
          if (level > getSkillUnlockLevel(driver)) {
            GfMenuObjCommonText::openError(m_menuObjDrKizunaRing->unknown48, 7, 0);
          } else if (cost > param.getSkillPoint()) {
            GfMenuObjCommonText::openError(m_menuObjDrKizunaRing->unknown48, 6, 0);
          } else if (GfGameUtil::checkDriverSkillLevelUp(driver, row, level, hidden) == 0) {
            GfMenuObjCommonText::open(m_menuObjDrKizunaRing->unknown48, 0x32, 0);
            GfMenuObject::setCallContextEventHandler(m_menuObjDrKizunaRing->unknown48, acc.unknown10);
            unknown140(owner.searchChild("LAY_skill_info"), 0x101, 0, 0.0f);
            isOpen = true;
          } else {
            GfMenuObjCommonText::openError(m_menuObjDrKizunaRing->unknown48, 8, 0);
          }
        }
      }
      if (isOpen) {
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommon(2);
      }
      return;
    }
    case 11:
      if (static_cast<int>(m_menuObjDrKizunaRing->unknown40) < 0 || m_menuObjDrKizunaRing->unknown40 % 6u > 4) {
        return;
      }
      next = m_menuObjDrKizunaRing->unknown40 + 1;
      break;
    case 9: {
      int index = m_menuObjDrKizunaRing->unknown40;
      if (index < 0) {
        return;
      }
      u32 ring = index / 6u;
      u32 pos = index % 6u;
      if (pos < 3) {
        if (ring + 1 > 2) {
          return;
        }
        next = (ring + 1) * 6 + pos;
      } else {
        if (ring == 0) {
          return;
        }
        next = ring * 6 - 6 + pos;
      }
      break;
    }
    case 10: {
      int index = m_menuObjDrKizunaRing->unknown40;
      if (index < 0) {
        return;
      }
      u32 ring = index / 6u;
      u32 pos = index % 6u;
      if (pos < 3) {
        if (ring == 0) {
          return;
        }
        next = ring * 6 - 6 + pos;
      } else {
        if (ring + 1 > 2) {
          return;
        }
        next = (ring + 1) * 6 + pos;
      }
      break;
    }
    case 12: {
      int index = m_menuObjDrKizunaRing->unknown40;
      if (index < 0 || index % 6u == 0) {
        return;
      }
      next = index - 1;
      break;
    }
    case 2:
      unknown140(owner.searchChild("LAY_skill_info"), GfMenuTypes::unknown003_34, 0, 0.0f);
      unknown163(owner.searchChild("LAY_dr_skillinfo"), 0x104, 0);
      unknown163(owner.searchChild("LAY_main"), GfMenuTypes::unknown003_34, 0);
      GfMenuObject::disableInput(handle);
      GfMenuObjMainMenu2::disableCharChange();
      GfMenuObjUtil::playSECommonCancel();
      return;
    case 0xd: {
      u32 hidden = GfMenuReference::getReferenceNumber(2);
      m_menuObjDrKizunaRing->unknown60 = ~hidden & 1;
      GfMenuReference::setReferenceNumber(2, m_menuObjDrKizunaRing->unknown60);
      GfMenuObjOperationInfo::changeText(handle, 0xd, hidden == 0);
      ui::UIObjectAcc map(owner.searchChild("LAY_dr_main"));
      refreshRing(map);
      unknown140(owner.searchChild("LAY_skill_info"), GfMenuTypes::unknown003_33, 0, 0.0f);
      return;
    }
    default:
      return;
    }
    GfMenuObject::changePointerPos(owner.searchChild("LAY_dr_main"), mm::Pnt<s16>(0, 0));
    movePointer(owner.searchChild("LAY_dr_main"), next, m_menuObjDrKizunaRing->unknown28);
    GfMenuObjUtil::playSECommonTab();
    unknown140(handle, 0x107, 0, 0.0f);
    break;
  }
  case 0x41:
    if (isDecideEventOfCall(event.unknown10_u16, m_menuObjDrKizunaRing->unknown48->unknown0c, event.unknown08)) {
      if (m_menuObjDrKizunaRing->unknown3c == 0) {
        m_menuObjDrKizunaRing->unknown2f8 = 0;
        m_menuObjDrKizunaRing->unknown68.unknown005();
        m_menuObjDrKizunaRing->unknown68.unknown002(&GfMenuObjDrKizunaRing::seqSkillAnime);
        GfMenuObject::disableInput(handle);
        GfMenuObject::disableInput(owner.searchChild("LAY_dr_main"));
        GfMenuObjMainMenu2::setCloseKeyEnable(false);
        GfMenuObjMainMenu2::disableCharChange();
        unknown140(owner.searchChild("LAY_dr_skillinfo"), 0x104, 0, 0.0f);
        ui::UIObjectAcc cursor(owner.searchChild("IMG_pointcursor"));
        cursor.setDisp(false);
      }
      unknown140(owner.searchChild("LAY_skill_info"), GfMenuTypes::unknown003_34, 0, 0.0f);
    }
    break;
  case 0x107:
    m_menuObjDrKizunaRing->unknown68.unknown005();
    m_menuObjDrKizunaRing->unknown68.unknown004(1);
    m_menuObjDrKizunaRing->unknown68.unknown002(&GfMenuObjDrKizunaRing::seqWait);
    GfMenuObject::disableInput(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf

template bool gf::GfMenuSequence<gf::GfMenuObjDrKizunaRing, 8>::wait();
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjDrKizunaRing, 8>>(const mm::mtl::Delegate<bool()> *);
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjDrKizunaRing>(const mm::mtl::Delegate<bool()> *);
