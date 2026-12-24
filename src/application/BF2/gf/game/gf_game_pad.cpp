#include "gf/game/gf_game_pad.h"

#include "gf/data/gf_bdat_quest.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_util.h"
#include "mm_mtl/delegate.h" // IWYU pragma: keep

namespace gf {

constexpr u32 EMERGENCY_ESCAPE_UNKNOWN_16632 = 0x40f8; // Inferred role: emergency escape buttons; original name unknown.
constexpr u32 EMERGENCY_ESCAPE_UNKNOWN_150 = 150;      // Inferred role: emergency escape frame; original name unknown.
constexpr u32 COND_UNKNOWN_2654 = 2654;                // Inferred role: cond disable emergency escape; original name unknown.
constexpr u32 SE_UNKNOWN_3 = 3;                        // Inferred role: se open menu; original name unknown.
constexpr u32 SE_UNKNOWN_7 = 7;                        // Inferred role: se disable; original name unknown.
constexpr u32 TYPE_UNKNOWN_1 = 1;                      // Inferred role: open menu type; original name unknown.

// Inferred role: DWPAD to PadActKey table (15 entries, 0x7100f674d4) read by updateInterruptPadOnForDebug; original name unknown.
static const fw::PadActKey unknown001[15] = {fw::PAD_ACT_KEY_UNKNOWN_0,
                                             fw::PAD_ACT_KEY_UNKNOWN_14,
                                             fw::PAD_ACT_KEY_UNKNOWN_5,
                                             fw::PAD_ACT_KEY_UNKNOWN_6,
                                             fw::PAD_ACT_KEY_UNKNOWN_0,
                                             fw::PAD_ACT_KEY_UNKNOWN_2,
                                             fw::PAD_ACT_KEY_UNKNOWN_1,
                                             fw::PAD_ACT_KEY_UNKNOWN_3,
                                             fw::PAD_ACT_KEY_UNKNOWN_0,
                                             fw::PAD_ACT_KEY_UNKNOWN_9,
                                             fw::PAD_ACT_KEY_UNKNOWN_2,
                                             fw::PAD_ACT_KEY_UNKNOWN_4,
                                             fw::PAD_ACT_KEY_UNKNOWN_7,
                                             fw::PAD_ACT_KEY_UNKNOWN_11,
                                             fw::PAD_ACT_KEY_UNKNOWN_3};

void GfGamePad::initialize(const GfSetupParam &) {
  GfEvent::addEventCallback(this);
  unknown10 = true;
  changePadInputMode();
}

GfGamePad::GfGamePad(const GfSetupParam &param) : unknown10(false), unknown11(false) { initialize(param); }

GfGamePad::~GfGamePad() {}

void GfGamePad::clear() {}

#line 67
void GfGamePad::build(const GfSetupParam &param) { new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGamePad(param); }

void GfGamePad::destroy() {
  GfGamePad *pad = get();
  pad->finalize();
  delete pad;
}

void GfGamePad::finalize() {
  m_padRelay.unbind();
  GfEvent::removeEventCallback(this);
  unknown10 = false;
}

void GfGamePad::changePadInputMode() {
  m_padRelay.unbind();
  m_padRelay.bind(0, 4, getAllocator(ALLOCATOR_UNKNOWN_0));
  if (GfManager::isExecModeDebug() || GfManager::isExecModeScenarioGame()) {
    if (GfGameManager::isEvent(false) || GfGameManager::isTalking()) {
      m_padRelay.bindAction("pause_event", this, &GfGamePad::eventInGameEventPause);
    } else if (GfGameManager::isEnableOpenMainMenuSequence()) {
      m_padRelay.bindAction("boot_mainmenu", this, &GfGamePad::eventInGameOpenMainMenu);
      m_padRelay.bindAction("call_system", this, &GfGamePad::eventInGameOpenSystemMenu);
      m_padRelay.bindAction("call_skiptravel", this, &GfGamePad::eventInGameOpenSkipTravelMenu);
    }
  } else if (GfManager::isExecModeThater()) {
    if (GfGameManager::isEvent(false) || GfGameManager::isTalking()) {
      m_padRelay.bindAction("pause_event", this, &GfGamePad::eventInGameEventPause);
    }
  }
}

bool GfGamePad::isInitialized() {
  GfGamePad *pad = get();
  if (pad == nullptr) {
    return false;
  }

  return pad->unknown10;
}

void GfGamePad::update(const fw::UpdateInfo &) {
  GfGamePad *pad = get();
  pad->unknown11 = false;
  pad->changePadInputMode();
  pad->m_padRelay.update();
  pad->m_padData = *fw::PadManager::getControlPadData(0);
  pad->checkEmergencyEscape();
  pad->updateInterruptPadOnForDebug();
  // The game keeps the address of the pad data in a register of its own across the call of isEnableBattouWithHoodHomura
  // (0x7100326788: ldrb [x20]); reading m_padData through pad in the condition gives 108 instructions against the game's 105 (P2).
  const fw::PadData &data = pad->m_padData;
  if (GfGameManager::isEnableBattouWithHoodHomura(true) && (data.unknown00 & fw::getPadKey(fw::PAD_ACT_KEY_UNKNOWN_8)) == 0 && (data.unknown04 & fw::getPadKey(fw::PAD_ACT_KEY_UNKNOWN_5)) != 0) {
    GfPlayFactory::createHoodHomuraBattou();
  }
}

void GfGamePad::clearUniqParams() { unknown11 = false; }

u32 GfGamePad::getPlayerPadId() { return 0; }

void GfGamePad::checkEmergencyEscape() {
  if ((m_padData.unknown00 & EMERGENCY_ESCAPE_UNKNOWN_16632) != EMERGENCY_ESCAPE_UNKNOWN_16632) {
    unknown1a0 = 0;
    return;
  }

  if (++unknown1a0 > EMERGENCY_ESCAPE_UNKNOWN_150) {
    unknown1a0 = 0;
    if (!GfGameCond::isGameCond(COND_UNKNOWN_2654)) {
      GfObj *obj = GfObjUtil::getObj(GfGameManager::getPartyLeader());
      MsgObjectDead message(DEAD_TYPE_UNKNOWN_4);
      obj->sendMessage(obj, message);
    }
  }
}

void GfGamePad::updateInterruptPadOnForDebug() {
  for (DWPAD pad : unknown98) {
    u32 key = fw::getPadKey(unknown001[pad]);
    m_padData.unknown04 |= key;
    m_padData.unknown0c |= key;
    if (pad == DWPAD_UNKNOWN_1 && (GfManager::isExecModeDebug() || GfManager::isExecModeScenarioGame()) && (GfGameManager::isEvent(false) || GfGameManager::isTalking())) {
      unknown11 = true;
    }
  }
  unknown98.clear();
}

const fw::PadData *GfGamePad::getPadPlayer() {
  GfGamePad *pad = get();
  if (pad != nullptr) {
    return &pad->m_padData;
  }

  return fw::PadManager::getControlPadData(0);
}

bool GfGamePad::isEventPause() {
  GfGamePad *pad = get();
  if (pad == nullptr) {
    return false;
  }

  return pad->unknown11;
}

void GfGamePad::setInterruptPadOnForDebug(DWPAD dwpad) {
  GfGamePad *pad = get();
  if (pad == nullptr) {
    return;
  }

  if (pad->unknown98.size() != pad->unknown98.capacity()) {
    pad->unknown98.push_back(dwpad);
  }
}

void GfGamePad::eventInGameEventPause() { unknown11 = true; }

void GfGamePad::eventInGameOpenMainMenu() {
  if (GfGameManager::isEnableOpenMainMenu() && GfGameManager::isEnableOpenMainMenuSequence()) {
    GfMenuObjUtil::playSE(SE_UNKNOWN_3);
    GfPlayFactory::createOpenMenu2(TYPE_UNKNOWN_1, MAINMENU_UNKNOWN_0, nullptr);
  } else {
    GfMenuObjUtil::playSE(SE_UNKNOWN_7);
  }
}

void GfGamePad::eventInGameOpenSystemMenu() {
  if (GfGameManager::isEnableOpenMainMenu() && GfGameManager::isEnableOpenMainMenuSequence()) {
    GfMenuObjUtil::playSE(SE_UNKNOWN_3);
    GfPlayFactory::createOpenMenu2(TYPE_UNKNOWN_1, MAINMENU_UNKNOWN_1, nullptr);
  } else {
    GfMenuObjUtil::playSE(SE_UNKNOWN_7);
  }
}

void GfGamePad::eventInGameOpenSkipTravelMenu() {
  if (GfGameManager::isEnableOpenMainMenu() && GfGameManager::isEnableOpenMainMenuSequence()) {
    GfMenuObjUtil::playSE(SE_UNKNOWN_3);
    GfPlayFactory::createOpenMenu2(TYPE_UNKNOWN_1, MAINMENU_UNKNOWN_2, nullptr);
  } else {
    GfMenuObjUtil::playSE(SE_UNKNOWN_7);
  }
}

void GfGamePad::gevExecState(EXEC_STATE) {}

void GfGamePad::gevGameState(GF_STATE, GF_STATE) {}

void GfGamePad::eventInGameOpenQuestListMenu() {
  if (GfGameManager::isControlFree() && !GfGameManager::isBattle() && !GfGameManager::isControlMoverBattle() && !GfGameManager::isStopMainMenuOpenForGimmick() &&
      GfQuestInfo::isDispUI(GfQuestManager::getCurrentQuest(QTYPE_UNKNOWN_0))) {
    GfPlayFactory::createMenuQuestList();
  }
}

} // namespace gf

template void mm::mtl::Delegate<void()>::memberFuncInvoker<gf::GfGamePad>(const mm::mtl::Delegate<void()> *);
