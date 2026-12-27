#include <new>

#include "execute/title/title_main.h"
#include "execute/title/title_menu.h"
#include "execute/title/title_state_debug_save_continue.h"
#include "execute/title/title_state_load.h"
#include "execute/title/title_state_main_screen.h"
#include "execute/title/title_state_play_event.h"
#include "execute/title/title_state_play_game.h"
#include "execute/title/title_state_select_event.h"
#include "execute/title/title_state_select_option.h"
#include "execute/title/title_state_to_title.h"
#include "framework/debug/debug_draw.h"
#include "framework/render/render_param.h"
#include "fw/fw_pad.h"
#include "gf/data/gf_data_event.h"
#include "gf/data/gf_data_game.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_option.h"
#include "gf/data/gf_data_save.h"
#include "gf/data/gf_data_system.h"
#include "gf/data/gf_debug_save.h"
#include "gf/event/gf_event.h"
#include "gf/field/gf_real_time.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_load.h"
#include "gf/game/gf_game_save.h"
#include "gf/game/gf_game_util_save_data.h"
#include "gf/game/sequential_play/gf_sequential_play.h"
#include "gf/gf_info.h"
#include "gf/gf_manager.h"
#include "gf/map/gf_map_manager.h"
#include "gf/menu/object/gf_menu_obj_ev_theater.h"
#include "gf/request/gf_req_manager.h"
#include "gf/scom/gf_scom_fade.h"
#include "ml/time_count.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace ai {
class State;
} // namespace ai
namespace fw {
struct UpdateInfo;
} // namespace fw

namespace tl {

// Inferred role: event played by the title for each chapter; original name unknown.
static const u16 unknown001[12] = {0x2711, 0x2908, 0x2909, 0x290a, 0x290b, 0x290c, 0x290d, 0x290e, 0x290f, 0x2910, 0x2911, 0};

// Inferred role: loads the save data and then the option data of the title buffers from a game file; original name unknown. The game repeats these statements in
// TitleStateMainScreen::checkLoadSlotForDebug (0x7100146fc8), checkLoadFileForDebug (0x71001470f8) and loadSaveDataForTitle (0x7100147218).
static void unknown002(TitleMain *main, gf::GfGameLoad &load) {
  new (main->getSaveBuffer()) gf::SDataSave;
  load.execGameLoadWithMicroThread(*main->getSaveBuffer());
  main->getOptionBuffer()->unknown001();
  load.execOptionLoadWithMicroThread(*main->getOptionBuffer());
}

void TitleStateLoad::update(TitleMain *main, const fw::UpdateInfo &info) {
  m_timeCount.reset();
  main->m_titleMenu.unknown00 = 0;
  reqState(1);
  main->unknowna4 = gf::SAVESLOT_UNKNOWN_FFFFFFFF;
}

void TitleStateMainScreen::gevPlayEvent(gf::GEV event, u32 value) {
  if (event == gf::GEV_UNKNOWN_13) {
    unknown20 = 1;
  }
}

bool TitleStateMainScreen::checkLoadSlotForDebug(TitleMain *main) {
  gf::SAVESLOT slot = main->unknowna4;
  if (slot != gf::SAVESLOT_UNKNOWN_FFFFFFFF) {
    main->unknowna4 = gf::SAVESLOT_UNKNOWN_FFFFFFFF;
    if (gf::GfDebugSave::isExist(slot)) {
      gf::GfGameLoad load(slot);
      unknown002(main, load);
      gf::GfGameUtilSaveData::flushOptionSaveData();
      reqState(5);
      return true;
    }
  }
  return false;
}

bool TitleStateMainScreen::checkLoadFileForDebug(TitleMain *main) {
  if (main->unknowna8.empty()) {
    return false;
  }
  gf::GfGameLoad load(main->unknowna8.c_str());
  unknown002(main, load);
  gf::GfGameUtilSaveData::flushOptionSaveData();
  reqState(5);
  main->unknowna8 = "";
  return true;
}

void TitleStateMainScreen::update(TitleMain *main, const fw::UpdateInfo &info) {
  u32 result = main->m_titleMenu.unknown00;
  main->m_titleMenu.unknown00 = 0;
  main->unknown95 = false;
  if (checkReturnEvent(main)) {
    return;
  }
  loadSaveDataForTitle(main);
  // The title event is skipped on the way back from the options. Two flags: the game computes the second one before it tests the first (0x71001477dc). With one flag, in either sense, or with the
  // compare written at both places, the branch comes before it (50 instructions, 2 blocks differ).
  bool isFromOption = result == 3;
  bool isPlayEvent = !isFromOption;
  if (!isFromOption) {
    playTitleEvent(main);
  }
  if (dispTitleMenu(main, isPlayEvent) || checkMenuResult(main)) {
    return;
  }
  waitTitleMenuDestroy(main);
}

bool TitleStateMainScreen::loadSaveDataForTitle(TitleMain *main) {
  {
    gf::GfGameLoad load(gf::SAVESLOT_UNKNOWN_22);
    unknown002(main, load);
    if (main->getOptionBuffer()->unknown00 != gf::SAVE_UNKNOWN_237915) {
      gf::GfGameUtilSaveData::setupOptionSaveData(*main->getOptionBuffer());
      gf::GfGameSave save(gf::SAVESLOT_UNKNOWN_FFFFFFFF);
      save.execOptionSaveWithMicroThread();
    }
  }
  gf::GfGameUtilSaveData::flushOptionSaveData();
  main->setupTitleOptionToGameOption();
  main->getGameClearFlagFromSaveData();
  return main->getSaveBuffer()->unknown00 != gf::SAVE_UNKNOWN_237915;
}

bool TitleStateMainScreen::checkReturnEvent(TitleMain *main) {
  if (main->unknown140.size() == 0) {
    return false;
  }
  reqState(3);
  return true;
}

void TitleStateMainScreen::playTitleEvent(TitleMain *main) {
  u32 chapter = main->getChapterIdFromSaveData();
  if (chapter > 11) {
    chapter = 11;
  }
  unknown20 = 0;
  gf::SCOM_FADE::create(0, 0, mm::Col4::black);
  gf::SCOM_FADE::create(1, 0, mm::Col4::black);
  gf::SCOM_FADE::create(2, 0, mm::Col4::black);
  main->playTitleEvent(unknown001[chapter]);
  while (unknown20 != 1) {
    TitleMain::sleep(1);
  }
  fw::RenderParam::resetScene();
  gf::SCOM_FADE::create(0, 15, mm::Col4::zero);
  gf::SCOM_FADE::create(1, 15, mm::Col4::zero);
  gf::SCOM_FADE::create(2, 15, mm::Col4::zero);
}

bool TitleStateMainScreen::dispTitleMenu(TitleMain *main, bool isPlayEvent) {
  TitleMenu &menu = main->m_titleMenu;
  main->playTitleBGM();
  menu.openTitle(isPlayEvent);
  while (!menu.isOpenTitle()) {
    if (main->unknown94) {
      reqState(8);
      return true;
    }
    TitleMain::sleep(1);
  }
  menu.setupTitle();
  return false;
}

bool TitleStateMainScreen::checkMenuResult(TitleMain *main) {
  while (!main->m_titleMenu.hasResultSelect()) {
    if (main->unknown95) {
      main->m_titleMenu.closeTitle(true, true);
      main->unknown95 = false;
      reqState(7);
      return true;
    }
    if (main->unknown94) {
      main->m_titleMenu.closeTitle(true, true);
      reqState(8);
      return true;
    }
    TitleMain::sleep(1);
  }
  main->m_titleMenu.unknown00 = main->m_titleMenu.getResult();
  return false;
}

bool TitleStateMainScreen::waitTitleMenuDestroy(TitleMain *main) {
  TitleMenu &menu = main->m_titleMenu;
  u32 result = menu.unknown00;
  // The non-constant value of isFadeIn in the default arm keeps SimplifyCFG from building a lookup table, so the switch stays a bit test (0x7100147640,
  // (1 << result) & 0x2a) that the machine passes turn into ccmp and two csel. Only constants (flags set in the cases, default `true`) give the linear table
  // `(result - 1) & 1`; computing isFadeIn before the switch gives 87 instructions.
  bool isFadeOut;
  bool isFadeIn;
  switch (result) {
  case 1:
  case 3:
  case 5:
    isFadeOut = false;
    isFadeIn = false;
    break;
  default:
    isFadeOut = true;
    isFadeIn = result != 2 && result != 4;
    break;
  }
  menu.closeTitle(isFadeOut, isFadeIn);
  while (!menu.isCloseTitle()) {
    TitleMain::sleep(1);
  }
  switch (menu.unknown00) {
  case 1:
  case 2:
  case 5:
    reqState(5);
    break;
  default:
    reqState(7);
    break;
  case 3:
    reqState(4);
    break;
  case 4:
    reqState(3);
    break;
  }
  return true;
}

void TitleStateMainScreen::enter(TitleMain *main, ai::State *previous) { gf::GfEvent::addEventCallback(this); }

void TitleStateMainScreen::leave(TitleMain *main, ai::State *next) { gf::GfEvent::removeEventCallback(this); }

void TitleStatePlayGame::gevPlayEvent(gf::GEV event, u32 value) {
  if (event == gf::GEV_UNKNOWN_13) {
    unknown20 = 2;
  } else if (event == gf::GEV_UNKNOWN_12) {
    unknown20 = 0;
  }
}

void TitleStatePlayGame::enter(TitleMain *main, ai::State *previous) {
  unknown20 = 0;
  gf::GfEvent::addEventCallback(this);
  main->stopTitleBGM(2.0f);
  u32 result = main->m_titleMenu.unknown00;
  // The game keeps the constant 0 of this edge as its own phi (0x7100147fd8, mov w22, wzr), which is what a menu result turned into 2 by the saved-game test
  // leaves after jump threading; the same test inside the condition of the continue branch folds the phi.
  if (result == 0 && main->getSaveBuffer()->m_game.m_sDataMap.m_skipTravelID != 0) {
    result = 2;
  }
  if (result == 2) {
    gf::SCOM_FADE::create(0, 15, mm::Col4::black);
    gf::SCOM_FADE::create(1, 15, mm::Col4::black);
    gf::SCOM_FADE::create(2, 15, mm::Col4::black);
    TitleMain::sleep(15);
    gf::GfGameEvent::stop();
    gf::GfManager::setupContinueGame(*main->getSaveBuffer(), main->getSaveBuffer()->m_game, *main->getOptionBuffer());
  } else {
    if (main->getPlayTitleEvent() != 10001) {
      gf::SCOM_FADE::create(0, 15, mm::Col4::black);
      gf::SCOM_FADE::create(1, 15, mm::Col4::black);
      gf::SCOM_FADE::create(2, 15, mm::Col4::black);
      TitleMain::sleep(15);
      gf::GfGameEvent::stop();
      while (gf::GfGameEvent::isPlaying()) {
        TitleMain::sleep(1);
      }
      unknown20 = 0;
      main->playTitleEvent(10001);
      while (unknown20 != 2) {
        TitleMain::sleep(1);
      }
    }
    // The game tests 1 (setupNewGame, laid out first) after 5: the arm written first is tested last.
    if (result == 1) {
      gf::GfManager::setupNewGame();
    } else if (result == 5) {
      gf::GfManager::setupPowerNewGame(*main->getSaveBuffer(), main->getSaveBuffer()->m_game, *main->getOptionBuffer());
    }
  }
  main->setMaskVolume(1.0f, 0.5f);
  gf::GfManager::startGame(main->getSaveBuffer()->unknown00 == gf::SAVE_UNKNOWN_237915, main->unknown178);
}

void TitleStatePlayGame::leave(TitleMain *main, ai::State *next) { gf::GfEvent::removeEventCallback(this); }

void TitleStatePlayGame::update(TitleMain *main, const fw::UpdateInfo &info) {
  while (true) {
    if (main->unknown95) {
      main->unknown95 = false;
      reqState(7);
      return;
    }
    if (main->unknown94) {
      reqState(8);
      return;
    }
    TitleMain::sleep(1);
  }
}

// Inferred role: keeps the time of an existing save slot and the newest time seen (the year is zero until a time was kept); original name unknown. The game ends both arms of
// TitleStateDebugSaveContinue::enter (1.0.0: 0x710014783c, 86 instructions) with this code, shared by a jump from the arm that selects the first existing slot. Written once after
// `if (isExist)` and with the selection first in the same `if`, `unknown168 == -1 && isExist` is merged into one `or` before jump threading and the function has the game's
// 86 instructions with five rows of branches (`eor; tbnz` where the game has `tbz`, measured), so the two arms stay separate and the helper is called in both.
static void unknown003(gf::RealTime &slotTime, const gf::RealTime &time, gf::RealTime &best, int &selected, int index) {
  slotTime = time;
  if (best.unknown06_3 == 0) {
    best = time;
  } else if (best.unknown00 < time.unknown00) {
    selected = index;
    best = time;
  }
}

void TitleStateDebugSaveContinue::enter(TitleMain *main, ai::State *previous) {
  unknown168 = -1;
  gf::RealTime best = {};
  for (int i = 0; i < 10; i++) {
    gf::RealTime time = {};
    bool isExist = gf::GfDebugSave::loadSavedTime(time, static_cast<gf::SAVESLOT>(i));
    unknown18[i].unknown08 = isExist;
    if (unknown168 == -1) {
      if (isExist) {
        unknown168 = i;
        unknown003(unknown18[i].m_realTime, time, best, unknown168, i);
      }
    } else if (isExist) {
      unknown003(unknown18[i].m_realTime, time, best, unknown168, i);
    }
  }
  for (int i = 10; i < SLOT_UNKNOWN_21; i++) {
    unknown18[i].unknown08 = gf::GfDebugSave::isExist(static_cast<gf::SAVESLOT>(i));
  }
  unknown16c = 0;
}

bool TitleStateDebugSaveContinue::updateCheck(TitleMain *main) {
  if (!main->unknown95) {
    if (!main->unknown94) {
      return false;
    }
    reqState(8);
  } else {
    main->unknown95 = false;
    reqState(7);
  }
  return true;
}

bool TitleStateDebugSaveContinue::updateButton(TitleMain *main) {
  unknown16c++;
  const fw::PadData *pad = fw::PadManager::getControlPadData(0);
  if ((pad->unknown04 & PAD_BUTTON_UNKNOWN_1) != 0 && unknown16c >= 6) {
    reqState(1);
    return true;
  }

  if ((pad->unknown0c & PAD_BUTTON_UNKNOWN_14) != 0 && unknown168 < SLOT_UNKNOWN_21 - 1) {
    unknown168++;
  }
  if ((pad->unknown0c & PAD_BUTTON_UNKNOWN_12) != 0 && unknown168 > 0) {
    unknown168--;
  }
  if ((pad->unknown04 & PAD_BUTTON_UNKNOWN_2) != 0 && unknown18[unknown168].unknown08 && unknown16c >= 6) {
    gf::GfGameLoad load(static_cast<gf::SAVESLOT>(unknown168));
    new (main->getSaveBuffer()) gf::SDataSave;
    if (load.execGameLoadWithMicroThread(*main->getSaveBuffer())) {
      reqState(5);
    }
    return true;
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Top of the slot list, from the height of the screen. User: TitleStateDebugSaveContinue::renderSelectInfo (0x7100147b8c), which divides in 16 bits (`and w8, w0, #0x8000`,
// `add w8, w0, w8, lsr #15`) and subtracts 220 before the line offset is added. Forms tried without it: a s16 local or a mm::Pnt<s16> member halved in place (32 bit division
// or the line offset kept in the upper half), a helper that only halves with the subtraction outside (179 instructions, 220 folded into the offset; 4 forms).
static s16 getSlotListTop(s16 screenHeight) { return screenHeight / 2 - 220; }

void TitleStateDebugSaveContinue::renderSelectInfo(TitleMain *main) {
  for (u32 i = 0; i < SLOT_UNKNOWN_21; i++) {
    int x = (static_cast<s16>(gf::GfScreenW()) - 190) / 2;
    s16 y = getSlotListTop(gf::GfScreenH()) + i * 25;
    mm::mtl::FixStr<128> str;
    if (i < 10) {
      str.format("Load data %d", i);
      if (unknown18[i].unknown08) {
        fw::debug::drawFontColor(mm::Col4::yellow);
        mm::mtl::FixStr<128> line;
        mm::mtl::FixStr<16> month;
        mm::mtl::FixStr<16> day;
        mm::mtl::FixStr<16> hour;
        mm::mtl::FixStr<16> minute;
        mm::mtl::FixStr<16> second;
        const gf::RealTime &time = unknown18[i].m_realTime;
        if (time.unknown05_7 < 10) {
          month.format("0%d", time.getMonth());
        } else {
          month.format("%d", time.getMonth());
        }
        if (time.unknown04_1 < 10) {
          day.format("0%d", time.getDay());
        } else {
          day.format("%d", time.getDay());
        }
        if (time.unknown03_4 < 10) {
          hour.format("0%d", time.getHour());
        } else {
          hour.format("%d", time.getHour());
        }
        if (time.unknown02_6 < 10) {
          minute.format("0%d", time.getMinute());
        } else {
          minute.format("%d", time.getMinute());
        }
        if (time.unknown02_0 < 10) {
          second.format("0%d", time.getSecond());
        } else {
          second.format("%d", time.getSecond());
        }
        line.format(" [%4d/%s/%s %s:%s:%s]", time.unknown06_3, month.c_str(), day.c_str(), hour.c_str(), minute.c_str(), second.c_str());
        str += line.c_str();
      } else {
        fw::debug::drawFontColor(mm::Col4::gray);
      }
    } else {
      fw::debug::drawFontColor(mm::Col4::yellow);
      str.format("Load Chapter %d", i - 8);
    }
    fw::debug::drawFont(x, y, str.c_str());
    if (i == unknown168) {
      fw::debug::drawFontColor(mm::Col4::white);
      fw::debug::drawFont(x - 20, y, "*");
      fw::debug::drawFontColor(mm::Col4::yellow);
    }
  }
}

void TitleStateDebugSaveContinue::update(TitleMain *main, const fw::UpdateInfo &info) {
  if (!updateCheck(main) && !updateButton(main)) {
    renderSelectInfo(main);
  }
}

void TitleStatePlayEvent::enter(TitleMain *main, ai::State *previous) {
  unknown18 = gf::GfDataEvent::isBladeCreateEvent(main->unknown140[0]);
  main->stopTitleBGM(2.0f);
  gf::GfManager::setupEventTheater();
  gf::SCOM_FADE::create(0, 15, mm::Col4::black);
  gf::SCOM_FADE::create(1, 15, mm::Col4::black);
  gf::SCOM_FADE::create(2, 15, mm::Col4::black);
  TitleMain::sleep(15);
  main->setMaskVolume(1.0f, 0.5f);
  gf::GfManager::startEventTheater(main->unknown140);
  if (unknown18) {
    gf::GfMenuObjEvTheater::dispOffScreen(true);
  }
}

void TitleStatePlayEvent::leave(TitleMain *main, ai::State *next) {
  if (unknown18) {
    gf::GfMenuObjEvTheater::dispOffScreen(false);
  }
}

void TitleStatePlayEvent::update(TitleMain *main, const fw::UpdateInfo &info) {
  while (true) {
    if (main->unknown95) {
      main->unknown95 = false;
      reqState(7);
      return;
    }
    if (main->unknown94) {
      reqState(8);
      return;
    }
    TitleMain::sleep(1);
  }
}

void TitleStateToTitle::update(TitleMain *main, const fw::UpdateInfo &info) {
  gf::GfManager::execToAdvertize();
  main->m_titleMenu.unknown00 = 0;
  while (gf::GfSequentialPlay::isPlay()) {
    TitleMain::sleep(1);
  }
  while (gf::GfReqManager::isExistCommand(nullptr)) {
    TitleMain::sleep(1);
  }
  while (!gf::GfMapManager::isMapReady()) {
    TitleMain::sleep(1);
  }
  gf::GfManager::setupReturnTitle();
  gf::GfManager::setExec(gf::EXEC_STATE_UNKNOWN_2);
  if (!main->unknown94) {
    reqState(1);
  } else {
    reqState(8);
  }
}

void TitleStateSelectEvent::enter(TitleMain *main, ai::State *previous) { gf::GfGameEvent::stop(); }

void TitleStateSelectEvent::update(TitleMain *main, const fw::UpdateInfo &info) {
  if (eventMenuDisp(main)) {
    return;
  }
  if (eventMenuResult(main)) {
    return;
  }
  eventMenuWaitFadeout(main);
}

bool TitleStateSelectEvent::eventMenuDisp(TitleMain *main) {
  main->m_titleMenu.openEventTheater();
  while (!main->m_titleMenu.isOpenEventTheater()) {
    if (main->unknown94) {
      reqState(8);
      return true;
    }
    TitleMain::sleep(1);
  }
  main->m_titleMenu.setupEventTheater();
  return false;
}

bool TitleStateSelectEvent::eventMenuResult(TitleMain *main) {
  while (!main->m_titleMenu.hasResultEventTheater()) {
    if (main->m_titleMenu.isExitEventTheater()) {
      main->m_titleMenu.exitEventTheater();
      main->unknown95 = false;
      reqState(1);
      return true;
    }
    TitleMain::sleep(1);
  }
  if (main->m_titleMenu.getPlayEventID() == 0) {
    return true;
  }
  mm::mtl::FixedVector<u16, 8> events;
  events.push_back(main->m_titleMenu.getPlayEventID());
  main->unknown140 = events;
  return false;
}

bool TitleStateSelectEvent::eventMenuWaitFadeout(TitleMain *main) {
  main->m_titleMenu.fadeoutEventTheater();
  reqState(6);
  return true;
}

void TitleStateSelectOption::enter(TitleMain *main, ai::State *previous) {}

void TitleStateSelectOption::update(TitleMain *main, const fw::UpdateInfo &info) {
  if (optionMenuDisp(main)) {
    return;
  }
  if (optionMenuResult(main)) {
    return;
  }
  optionMenuWaitFadeout(main);
}

bool TitleStateSelectOption::optionMenuDisp(TitleMain *main) {
  main->m_titleMenu.openOption();
  while (!main->m_titleMenu.isOpenOption()) {
    if (main->unknown94) {
      reqState(8);
      return true;
    }
    TitleMain::sleep(1);
  }
  main->m_titleMenu.setupOption();
  return false;
}

bool TitleStateSelectOption::optionMenuResult(TitleMain *main) {
  while (!main->m_titleMenu.isExitOption()) {
    TitleMain::sleep(1);
  }
  main->m_titleMenu.exitOption();
  return false;
}

bool TitleStateSelectOption::optionMenuWaitFadeout(TitleMain *main) {
  while (!main->m_titleMenu.isCloseTitle()) {
    TitleMain::sleep(1);
  }
  main->unknown95 = false;
  reqState(1);
  return true;
}

} // namespace tl
