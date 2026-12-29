#include "gf/game/sequential_play/gf_play_command.h"

#include <string.h>

#include "battle/utility_battle.h"
#include "bdat.h"
#include "execute/title/title_main.h"
#include "fw/fw_camera.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_event.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_save.h"
#include "gf/data/gf_data_util.h"
#include "gf/field/gf_field_collect.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_field_manager.h"
#include "gf/field/gf_field_map_gimmick.h"
#include "gf/field/gf_field_tbox.h"
#include "gf/field/gf_field_weather.h"
#include "gf/field/gf_fobj_manager.h"
#include "gf/game/achiev/gf_achiev_manager.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_arts_movie.h"
#include "gf/game/gf_game_chain_attack.h"
#include "gf/game/gf_game_dead_camera.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_scene.h"
#include "gf/game/gf_game_speed.h"
#include "gf/game/gf_game_state.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/gf_game_util_skip_travel.h"
#include "gf/game/gf_game_voice.h"
#include "gf/game/quest/gf_quest_event.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_task.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/game/salvage/gf_game_salvage.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/game/sequential_play/gf_sequential_play.h"
#include "gf/gf_allocator.h"
#include "gf/gf_info.h"
#include "gf/gf_pause.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_fade.h"
#include "gf/menu/gf_menu_kizunaring.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/object/gf_menu_obj_popup.h"
#include "gf/menu/object/gf_menu_obj_quest_log.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_manager.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_fade.h"
#include "gf/scom/gf_scom_script.h"
#include "gf/script/gf_script_manager.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_tbox.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/reference_object.h"

namespace gf {

const mm::mtl::RTTI *GfPlayCom::getRTTI() const { return &m_rtti; }

void GfPlayCom::start() {}

void GfPlayComEventFade::start() {
  unknown14 = GfGameEvent::getFadeInWaitSec();
  unknown18 = GfGameEvent::getFadeInSec();
  unknown1c = 10.0f;
}

void GfPlayComEventFade::end() {
  if (unknown10 > 0) {
    if (GfGameScene::get() != nullptr) {
      GfGameScene::get()->setPlayerTalkForce(false);
    }
    GfFieldGimmick::get()->unknownf4ac.unknown00 = false;
  }
}

bool GfPlayComEventFade::update(const fw::UpdateInfo &info, bool) {
  switch (unknown10) {
  case 0:
    if (GfSequentialPlay::hasCommand(PCOMTYPE_UNKNOWN_36, this)) {
      return true;
    }
    if (!GfSequentialPlay::hasCommand(PCOMTYPE_UNKNOWN_16, this)) {
      if (GfSequentialPlay::hasCommand(PCOMTYPE_UNKNOWN_9, this)) {
        return true;
      }
      if (!GfPause::isPause(PAUSE_BIT_UNKNOWN_0)) {
        if (GfGameManager::isFadeClear()) {
          return true;
        }
        if (GfGameManager::isEvent(false) && GfGameEvent::isStop()) {
          return true;
        }
        GfMenuFade::setFade(1, 0, mm::Col4::black);
        unknown10 = 1;
        if (GfGameScene::get() != nullptr) {
          GfGameScene::get()->setPlayerTalkForce(true);
        }
        // The same four stores, in the same order, as event::EnvManager::startGimmickPopWait (0x71000ac6f4); the game does not call it here (no bl, no EnvManager flag), so the stores are
        // written out (GfFieldGimmick lists this class as a friend for them).
        GfFieldGimmick *gimmick = GfFieldGimmick::get();
        gimmick->unknownf4ac.unknown00 = true;
        gimmick->unknownf4ac.unknown02 = false;
        gimmick->unknownf4ac.unknown01 = false;
        gimmick->unknownf4ac.unknown04 = 0.0f;
        return false;
      }
    }
    break;
  case 1:
    if (GfFieldGimmick::get()->unknownf4ac.unknown02) {
      unknown14 = GfGameEvent::getFadeInWaitSec();
      unknown18 = GfGameEvent::getFadeInSec();
      unknown10 = 2;
    }
    return false;
  case 2:
    unknown14 -= info.unknown04;
    if (unknown14 > 0.0f) {
      return false;
    }
    break;
  }
  if (!GfGameParty::isReadyObj()) {
    unknown1c -= info.unknown04;
    if (unknown1c > 0.0f) {
      return false;
    }
  }
  u32 frame = unknown18 / GfInfo::m_fSecPerFrame;
  SCOM_FADE::create(0, frame, mm::Col4::zero);
  SCOM_FADE::create(1, frame, mm::Col4::zero);
  SCOM_FADE::create(2, frame, mm::Col4::zero);
  return true;
}

GfPlayComEventFade *GfPlayComEventFade::create() {
  // __LINE__ must be 211 as in the original file: its value changes the instruction order.
#line 211
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComEventFade();
}

void GfPlayComPause::start() {
  if (unknown10 != 0) {
    GfSequentialPlay::pauseOn(unknown10);
  } else {
    GfSequentialPlay::pauseOff();
  }
}

void GfPlayComPause::end() {}

bool GfPlayComPause::update(const fw::UpdateInfo &, bool) { return true; }

GfPlayComPause *GfPlayComPause::create(u32 pauseBits) {
  // __LINE__ must be 243 as in the original file: its value changes the instruction order.
#line 243
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComPause(pauseBits);
}

void GfPlayComState::start() {
  if (unknown10 != 0) {
    GfSequentialPlay::execPushState(unknown10);
  } else {
    GfSequentialPlay::execPopState();
  }
}

void GfPlayComState::end() {}

bool GfPlayComState::update(const fw::UpdateInfo &, bool) { return true; }

GfPlayComState *GfPlayComState::create(GF_STATE state, bool isSequence) {
  // __LINE__ must be 285 as in the original file: its value changes the instruction order.
#line 285
  GfPlayComState *command = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComState(state, isSequence);
  if (!isSequence || GfGameState::getStateReserve() == GF_STATE_UNKNOWN_3) {
    GfGameState::setStateReserve(state);
  }
  return command;
}

void GfPlayComWait::start() {}

void GfPlayComWait::end() {}

bool GfPlayComWait::update(const fw::UpdateInfo &info, bool isCancel) {
  if (isCancel) {
    return true;
  }
  unknown10 -= info.unknown00;
  return unknown10 <= 0.0f;
}

GfPlayComWait *GfPlayComWait::create(f32 time) {
  // __LINE__ must be 327 as in the original file: its value changes the instruction order.
#line 327
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComWait(time);
}

void GfPlayComWaitEvent::start() { unknown20 = GfReqCommand::reqWaitEvent(unknown10, m_GF_OBJ_HANDLE); }

void GfPlayComWaitEvent::end() {
  GfFobjManager::get()->unknown907c = 0.0f;
  GfFobjManager::get()->unknown9080 = false;
}

bool GfPlayComWaitEvent::update(const fw::UpdateInfo &, bool isCancel) {
  for (u32 partyId = 0; partyId < 3; partyId++) {
    DataParamAcc acc(GfGameParty::getHandleDriver(partyId));
    if (acc.isValid() && acc.getHp() == 0) {
      GfGameUtil::setHp(acc.m_GF_OBJ_HANDLE, 1);
    }
  }
  return !GfReqManager::isValid(unknown20);
}

GfPlayComWaitEvent *GfPlayComWaitEvent::create(f32 time, GF_OBJ_HANDLE *handle) {
  // __LINE__ must be 385 as in the original file: its value changes the instruction order.
#line 385
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComWaitEvent(time, handle);
}

int GfPlayComWaitBattleEnd::s_activate;

void GfPlayComWaitBattleEnd::start() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setForceStopBattle(true);
  }
  unknown14 = 0.0f;
  s_activate++;
}

void GfPlayComWaitBattleEnd::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setForceStopBattle(false);
  }
  s_activate--;
}

// 0x710037fca8, 53 instructions: the game keeps every `return true` as its own block (orr w0, 1; b), which the early-return form (47
// instructions) merges into one. The single exit through `isEnd` gives the game's blocks, and the timeout is tested as `> 15.0f` (b.le).
bool GfPlayComWaitBattleEnd::update(const fw::UpdateInfo &info, bool isCancel) {
  bool isEnd = true;
  if (!isCancel) {
    if (tl::TitleMain::get() == nullptr || !tl::TitleMain::isReturnTitle()) {
      if (!btl::Utility::IsEnableEventStart()) {
        isEnd = false;
      } else if (!GfGameManager::isExistBossEnemyWithHp() && unknown18 != 0) {
        unknown14 += info.unknown04;
        if (unknown14 > 15.0f) {
          isEnd = true;
        } else if (GfDataEvent::getEventType(unknown18) - 1U < 3) {
          GfGameScene *scene = GfGameScene::get();
          if (scene != nullptr) {
            if (scene->isNeedResetBladeForBattleEndForBattleEnd() || scene->isResetBladePlay()) {
              isEnd = false;
            }
          }
        }
      }
    }
  }
  return isEnd;
}

GfPlayComWaitBattleEnd *GfPlayComWaitBattleEnd::create(u32 battle) {
  // __LINE__ must be 518 as in the original file: its value changes the instruction order.
#line 518
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComWaitBattleEnd(battle);
}

int GfPlayComEvent::m_activate;

GfPlayComEvent::GfPlayComEvent(u32 event, u32 param0, u32 param1, bool isEndFadeOut)
    : GfPlayCom(PCOMTYPE_UNKNOWN_9, false), unknown18(event), unknown1c(param0), unknown20(param1), unknown24(isEndFadeOut), unknown25(false), unknown26(false) {
  m_activate++;
  GfObjAcc leaderAcc(GfGameManager::getPartyLeaderDriver());
  unknown26 = leaderAcc.isBattle();
  if (!unknown26) {
    unknown26 = GfGameManager::isExistBossEnemy();
  }
  if (unknown26 && GfGameScene::get() != nullptr) {
    GfGameScene::get()->unknown648 = true;
  }
}

GfPlayComEvent::~GfPlayComEvent() { m_activate--; }

void GfPlayComEvent::start() {
  GfEvent::addEventCallback(this);
  GfGameEvent::setAfterEventStartID(0);
  GfGameEvent::play(unknown18, unknown1c, unknown20, unknown24);
}

void GfPlayComEvent::end() { GfEvent::removeEventCallback(this); }

bool GfPlayComEvent::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    return true;
  }
  if (GfGameEvent::isPlaying()) {
    if (GfPlayComPlayerDead::get() != nullptr) {
      GfPlayComPlayerDead::get()->unknown3a = true;
    }
    return false;
  }
  return true;
}

void GfPlayComEvent::gevPlayEvent(GEV event, u32) {
  if (event == GEV_UNKNOWN_9) {
    unknown25 = true;
  }
}

GfPlayComEvent *GfPlayComEvent::create(u32 event, u32 param0, u32 param1, bool isEndFadeOut) {
  // __LINE__ must be 752 as in the original file: its value changes the instruction order.
#line 752
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComEvent(event, param0, param1, isEndFadeOut);
}

GfPlayComEvent *GfPlayComEvent::create(const char *name, u32 param0, u32 param1, bool isEndFadeOut) { return create(GfDataEvent::getEventID(name), param0, param1, isEndFadeOut); }

GfPlayComEventPlayerStop::GfPlayComEventPlayerStop(bool isStop) : GfPlayCom(PCOMTYPE_UNKNOWN_6, true), unknown10(isStop) {
  if (unknown10 && GfGameScene::get() != nullptr) {
    GfGameScene::get()->setEventPlayerStop(true);
  }
}

void GfPlayComEventPlayerStop::start() {
  if (!unknown10 && GfGameScene::get() != nullptr) {
    GfGameScene::get()->setEventPlayerStop(false);
  }
}

GfPlayComEventPlayerStop *GfPlayComEventPlayerStop::create(bool isStop) {
  // __LINE__ must be 548 as in the original file: its value changes the instruction order.
#line 548
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComEventPlayerStop(isStop);
}

GfPlayComResetBladePlayerStop::GfPlayComResetBladePlayerStop(bool isStop) : GfPlayCom(PCOMTYPE_UNKNOWN_6, true), unknown10(isStop) {
  if (unknown10 && GfGameScene::get() != nullptr) {
    GfGameScene::get()->setResetBladePlayerStop(true);
  }
}

void GfPlayComResetBladePlayerStop::start() {
  if (!unknown10 && GfGameScene::get() != nullptr) {
    GfGameScene::get()->setResetBladePlayerStop(false);
  }
}

GfPlayComResetBladePlayerStop *GfPlayComResetBladePlayerStop::create(bool isStop) {
  // __LINE__ must be 578 as in the original file: its value changes the instruction order.
#line 578
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComResetBladePlayerStop(isStop);
}

int GfPlayComAfterEventScript::s_activate;

GfPlayComAfterEventScript::GfPlayComAfterEventScript(u32 event) : GfPlayCom(PCOMTYPE_UNKNOWN_8, false), unknown10(0), unknown14(event), m_GF_SCOM_HANDLE(reinterpret_cast<GF_SCOM_HANDLE *>(-1)) {
  s_activate++;
}

GfPlayComAfterEventScript::~GfPlayComAfterEventScript() { s_activate--; }

void GfPlayComAfterEventScript::start() {
  int startID = GfDataEvent::getEventAfterScriptStartID(unknown14);
  const char *name = GfDataEvent::getEventAfterScriptName(unknown14);
  if (name != nullptr && name[0] != '\0') {
    GfGameEvent::setAfterEventStartID(startID);
    m_GF_SCOM_HANDLE = SCOM_SCRIPT::create(SCRIPT_SLOT_UNKNOWN_3, name, true);
  }
}

void GfPlayComAfterEventScript::end() { GfGameEvent::setAfterEventStartID(0); }

bool GfPlayComAfterEventScript::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    SCOM_SCRIPT::create(SCRIPT_SLOT_UNKNOWN_3, nullptr, false);
    return true;
  }
  return !GfReqSmallCom::get()->isValid(m_GF_SCOM_HANDLE);
}

GfPlayComAfterEventScript *GfPlayComAfterEventScript::create(u32 event) {
  if (GfGameManager::isAdvertize()) {
    GfMenuFade::setFade(1, 0, mm::Col4::black);
  }
  // __LINE__ must be 655 as in the original file: its value changes the instruction order.
#line 655
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComAfterEventScript(event);
}

void GfPlayComCallbackEventSequence::start() { GfEvent::callEventPlay(unknown14 ? GEV_UNKNOWN_11 : GEV_UNKNOWN_12, unknown10); }

void GfPlayComCallbackEventSequence::end() {}

bool GfPlayComCallbackEventSequence::update(const fw::UpdateInfo &, bool) { return true; }

GfPlayComCallbackEventSequence *GfPlayComCallbackEventSequence::create(int sequence, bool isStart) {
  // __LINE__ must be 790 as in the original file: its value changes the instruction order.
#line 790
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComCallbackEventSequence(sequence, isStart);
}

int GfPlayComOpenMenu::s_active;

GfPlayComOpenMenu::GfPlayComOpenMenu() : GfPlayCom(PCOMTYPE_UNKNOWN_11, false) { s_active++; }

GfPlayComOpenMenu::~GfPlayComOpenMenu() { s_active--; }

void GfPlayComOpenMenu::start() { GfMenuManager::openMenu(unknown10); }

void GfPlayComOpenMenu::end() {}

bool GfPlayComOpenMenu::update(const fw::UpdateInfo &, bool isCancel) {
  bool isEnd = false;
  if (!GfMenuManager::isOpenFullScreen()) {
    isEnd = true;
  }
  if (isCancel && !isEnd) {
    GfMenuManager::closeFullScreen(true, true);
    isEnd = false;
  }
  return isEnd;
}

GfPlayComOpenMenu *GfPlayComOpenMenu::create(u32 menu) {
  // __LINE__ must be 845 as in the original file: its value changes the instruction order.
#line 845
  GfPlayComOpenMenu *command = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComOpenMenu();
  command->unknown10 = menu;
  return command;
}

void GfPlayComOpenMenu2::start() { unknown1c = 3; }

void GfPlayComOpenMenu2::end() {
  if (gmk::GmkManager::get() != nullptr) {
    gmk::GmkManager::get()->updateImmediate();
  }
}

bool GfPlayComOpenMenu2::update(const fw::UpdateInfo &, bool isCancel) {
  switch (unknown18) {
  case 0:
    if (--unknown1c <= 0) {
      if (GfSequentialPlay::isSequenceSpecialAction()) {
        return true;
      }
      switch (unknown14) {
      case MAINMENU_UNKNOWN_1:
        GfMenuManager::setMainmenuOpenSystem();
        break;
      case MAINMENU_UNKNOWN_2:
        GfMenuManager::setMainmenuOpenMap();
        break;
      default:
        break;
      }
      GfMenuManager::openFullScreen(1, true, true);
      unknown18 = 1;
      return false;
    }
    break;
  case 1:
    bool isEnd = false;
    if (!GfMenuManager::isOpenFullScreen()) {
      isEnd = true;
    }
    if (isCancel && !isEnd) {
      GfMenuManager::closeFullScreen(true, true);
      isEnd = false;
    }
    return isEnd;
  }
  return false;
}

GfPlayComOpenMenu2 *GfPlayComOpenMenu2::create(u32 type, MAINMENU menu) {
  // __LINE__ must be 921 as in the original file: its value changes the instruction order.
#line 921
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComOpenMenu2(type, menu);
}

int GfPlayComStartTutorial::s_activateCount;

void GfPlayComStartTutorial::start() {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_TUTORIAL);
  if (bdat != nullptr && static_cast<int>(unknown10) >= Bdat::getIdTop(bdat) && static_cast<int>(unknown10) - Bdat::getIdTop(bdat) < Bdat::getIdCount(bdat)) {
    GfScriptManager::loadScript(SCRIPT_SLOT_UNKNOWN_4, Bdat::getVal(bdat, "script_file", unknown10).valueString);
    GfScriptManager::startScript(SCRIPT_SLOT_UNKNOWN_4);
    s_activateCount++;
  }
}

void GfPlayComStartTutorial::end() { s_activateCount--; }

bool GfPlayComStartTutorial::update(const fw::UpdateInfo &, bool) { return GfScriptManager::isScriptFinish(SCRIPT_SLOT_UNKNOWN_4); }

GfPlayComStartTutorial *GfPlayComStartTutorial::create(u32 tutorial) {
  // __LINE__ must be 973 as in the original file: its value changes the instruction order.
#line 973
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComStartTutorial(tutorial);
}

void GfPlayComMiniGame::start() { GfMenuManager::openFullScreen(4, true, true); }

void GfPlayComMiniGame::end() {}

bool GfPlayComMiniGame::update(const fw::UpdateInfo &, bool isCancel) {
  bool isEnd = false;
  if (!GfMenuManager::isOpenFullScreen()) {
    isEnd = true;
  }
  if (isCancel && !isEnd) {
    GfMenuManager::closeFullScreen(true, true);
    isEnd = false;
  }
  return isEnd;
}

GfPlayComMiniGame *GfPlayComMiniGame::create() {
  // __LINE__ must be 1016 as in the original file: its value changes the instruction order.
#line 1016
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMiniGame();
}

bool GfPlayComMenuChapterSave::s_bExist;

void GfPlayComMenuChapterSave::start() {
  GfDataUtil::setChapterSave(unknown10, GfDataUtil::getScenarioFlag());
  unknown14 = false;
}

void GfPlayComMenuChapterSave::end() {
  GfPlayFactory::createOneEvent(unknown10);
  s_bExist = false;
}

bool GfPlayComMenuChapterSave::update(const fw::UpdateInfo &, bool) {
  if (!unknown14) {
    GfMenuManager::openSave();
    unknown14 = true;
    return false;
  }
  return !GfMenuManager::isOpenFullScreen();
}

bool GfPlayComMenuChapterSave::isDisp() { return s_bExist; }

GfPlayComMenuChapterSave *GfPlayComMenuChapterSave::create(u32 chapter) {
  // __LINE__ must be 1100 as in the original file: its value changes the instruction order.
#line 1100
  GfPlayComMenuChapterSave *command = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuChapterSave(chapter);
  s_bExist = true;
  return command;
}

int GfPlayComMenuChapter::s_activate;

GfPlayComMenuChapter::GfPlayComMenuChapter(u32 chapter) : GfPlayCom(PCOMTYPE_UNKNOWN_14, false), unknown10(chapter) { s_activate++; }

GfPlayComMenuChapter::~GfPlayComMenuChapter() { s_activate--; }

void GfPlayComMenuChapter::start() { GfMenuManager::openChapterTelop(unknown10); }

void GfPlayComMenuChapter::end() {}

bool GfPlayComMenuChapter::update(const fw::UpdateInfo &, bool) { return !GfMenuManager::isOpenChapterTelop(); }

GfPlayComMenuChapter *GfPlayComMenuChapter::create(u32 chapter) {
  // __LINE__ must be 1149 as in the original file: its value changes the instruction order.
#line 1149
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuChapter(chapter);
}

int GfPlayComMenuChapterEnd::s_activate;

GfPlayComMenuChapterEnd::GfPlayComMenuChapterEnd(u32 chapter) : GfPlayCom(PCOMTYPE_UNKNOWN_15, false), unknown10(chapter) { s_activate++; }

GfPlayComMenuChapterEnd::~GfPlayComMenuChapterEnd() { s_activate--; }

void GfPlayComMenuChapterEnd::start() { GfMenuManager::openChapterEndTelop(unknown10); }

void GfPlayComMenuChapterEnd::end() {}

bool GfPlayComMenuChapterEnd::update(const fw::UpdateInfo &, bool) { return !GfMenuManager::isOpenChapterTelop(); }

GfPlayComMenuChapterEnd *GfPlayComMenuChapterEnd::create(u32 chapter) {
  // __LINE__ must be 1197 as in the original file: its value changes the instruction order.
#line 1197
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuChapterEnd(chapter);
}

int GfPlayComMenuZone::s_activate;

GfPlayComMenuZone::GfPlayComMenuZone(u32 zone) : GfPlayCom(PCOMTYPE_UNKNOWN_16, false), unknown10(zone) { s_activate++; }

GfPlayComMenuZone::~GfPlayComMenuZone() { s_activate--; }

void GfPlayComMenuZone::start() {
  GfMenuManager::openZoneTelop(unknown10);
  unknown14 = 10.0f;
}

void GfPlayComMenuZone::end() {}

bool GfPlayComMenuZone::update(const fw::UpdateInfo &info, bool) {
  unknown14 -= info.unknown04;
  if (unknown14 <= 0.0f) {
    return true;
  }
  return !GfMenuManager::isOpenZoneTelop();
}

GfPlayComMenuZone *GfPlayComMenuZone::create(u32 zone) {
  // __LINE__ must be 1253 as in the original file: its value changes the instruction order.
#line 1253
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuZone(zone);
}

int GfPlayComMenuDummyTutorial::s_activate;

GfPlayComMenuDummyTutorial::GfPlayComMenuDummyTutorial(u32 tutorial) : GfPlayCom(PCOMTYPE_UNKNOWN_17, false), unknown10(tutorial) { s_activate++; }

GfPlayComMenuDummyTutorial::~GfPlayComMenuDummyTutorial() { s_activate--; }

void GfPlayComMenuDummyTutorial::start() { GfMenuManager::openDummyTutorial(unknown10); }

void GfPlayComMenuDummyTutorial::end() {}

bool GfPlayComMenuDummyTutorial::update(const fw::UpdateInfo &, bool) { return !GfMenuManager::isOpenDummyTutorial(); }

GfPlayComMenuDummyTutorial *GfPlayComMenuDummyTutorial::create(u32 tutorial) {
  // __LINE__ must be 1297 as in the original file: its value changes the instruction order.
#line 1297
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuDummyTutorial(tutorial);
}

void GfPlayComMenuQuestList::start() { GfMenuManager::openFullScreen(1, true, true); }

void GfPlayComMenuQuestList::end() {}

bool GfPlayComMenuQuestList::update(const fw::UpdateInfo &, bool isCancel) {
  bool isEnd = false;
  if (!GfMenuManager::isOpenFullScreen()) {
    isEnd = true;
  }
  if (isCancel && !isEnd) {
    GfMenuManager::closeFullScreen(true, true);
    isEnd = false;
  }
  return isEnd;
}

GfPlayComMenuQuestList *GfPlayComMenuQuestList::create() {
  // __LINE__ must be 1337 as in the original file: its value changes the instruction order.
#line 1337
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuQuestList();
}

void GfPlayComMenuKizunaring::start() { GfMenuKizunaring::openMenu(unknown10); }

void GfPlayComMenuKizunaring::end() {}

bool GfPlayComMenuKizunaring::update(const fw::UpdateInfo &, bool isCancel) {
  bool isEnd = false;
  if (!GfMenuKizunaring::isOpenMenu()) {
    isEnd = true;
  }
  if (isCancel && !isEnd) {
    GfMenuKizunaring::closeMenu();
    isEnd = true;
  }
  return isEnd;
}

GfPlayComMenuKizunaring *GfPlayComMenuKizunaring::create(u32 blade) {
  // __LINE__ must be 1378 as in the original file: its value changes the instruction order.
#line 1378
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuKizunaring(blade);
}

int GfPlayComMenuPrecious::s_activate;

GfPlayComMenuPrecious::GfPlayComMenuPrecious(u32 item) : GfPlayCom(PCOMTYPE_UNKNOWN_22, false), unknown10(item) { s_activate++; }

GfPlayComMenuPrecious::~GfPlayComMenuPrecious() { s_activate--; }

void GfPlayComMenuPrecious::start() { GfMenuManager::openPreciousWindow(unknown10); }

void GfPlayComMenuPrecious::end() {}

bool GfPlayComMenuPrecious::update(const fw::UpdateInfo &, bool) { return !GfMenuManager::isOpenPreciousWindow(); }

GfPlayComMenuPrecious *GfPlayComMenuPrecious::create(u32 item) {
  // __LINE__ must be 1428 as in the original file: its value changes the instruction order.
#line 1428
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuPrecious(item);
}

mm::mtl::FixedQueue<u32, 32> GfPlayComMenuCommon::s_list;
u32 GfPlayComMenuCommon::s_gblHandle;

GfPlayComMenuCommon::GfPlayComMenuCommon(u32 window, u32 handle) : GfPlayCom(PCOMTYPE_UNKNOWN_23, false), unknown10(window) {
  unknown14 = handle & 0xffffff;
  if (s_list.size() >= 32) {
    s_list.pop_front();
  }
  s_list.push(unknown14);
}

GfPlayComMenuCommon::~GfPlayComMenuCommon() {
  for (mm::mtl::FixedQueue<u32, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
    if ((*it & 0xffffff) == unknown14) {
      *it = ((GfMenuManager::getCommonWindowResult() + 1) << 24) | unknown14;
      break;
    }
  }
}

void GfPlayComMenuCommon::start() {
  if (!GfGameManager::isAdvertize()) {
    SCOM_FADE::create(1, 15, mm::Col4::zero);
  }
  GfMenuManager::openCommonWindow(unknown10);
}

bool GfPlayComMenuCommon::update(const fw::UpdateInfo &, bool isCancel) {
  if (!isCancel && GfMenuManager::isOpenCommonWindow()) {
    if (!GfGameManager::isLeaveGameForDebug()) {
      return false;
    }
    GfMenuManager::closeCommonWindow();
  }
  return true;
}

bool GfPlayComMenuCommon::isDisp(u32 window) {
  for (mm::mtl::FixedQueue<u32, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
    if ((*it >> 24) == 0 && (*it & 0xffffff) == window) {
      return true;
    }
  }
  return false;
}

u32 GfPlayComMenuCommon::getResult(u32 window) {
  for (mm::mtl::FixedQueue<u32, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
    if ((*it & 0xffffff) == window) {
      return *it >> 24;
    }
  }
  return 0;
}

GfPlayComMenuCommon *GfPlayComMenuCommon::create(u32 window) {
  u32 handle = s_gblHandle++;
  // __LINE__ must be 1526 as in the original file: its value changes the instruction order.
#line 1526
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuCommon(window, handle);
}

mm::mtl::FixedQueue<u32, 32> GfPlayComMenuCommonFromParam::s_list;
u32 GfPlayComMenuCommonFromParam::s_gblHandle;

GfPlayComMenuCommonFromParam::GfPlayComMenuCommonFromParam(const MenuCommonWindowParam &param, u32 handle)
    : GfPlayCom(PCOMTYPE_UNKNOWN_24, false), m_menuCommonWindowParam(param), unknown60(handle & 0xffffff) {
  if (s_list.size() >= 32) {
    s_list.pop_front();
  }
  s_list.push(unknown60);
}

GfPlayComMenuCommonFromParam::~GfPlayComMenuCommonFromParam() {
  for (mm::mtl::FixedQueue<u32, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
    if ((*it & 0xffffff) == unknown60) {
      *it = ((GfMenuManager::getCommonWindowResult() + 1) << 24) | unknown60;
      break;
    }
  }
}

void GfPlayComMenuCommonFromParam::start() {
  if (!GfGameManager::isAdvertize()) {
    SCOM_FADE::create(1, 15, mm::Col4::zero);
  }
  GfMenuManager::openCommonWindow(m_menuCommonWindowParam);
}

bool GfPlayComMenuCommonFromParam::update(const fw::UpdateInfo &, bool isCancel) {
  if (!isCancel && GfMenuManager::isOpenCommonWindow()) {
    if (!GfGameManager::isLeaveGameForDebug()) {
      return false;
    }
    GfMenuManager::closeCommonWindow();
  }
  return true;
}

bool GfPlayComMenuCommonFromParam::isDisp(u32 window) {
  for (mm::mtl::FixedQueue<u32, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
    if ((*it >> 24) == 0 && (*it & 0xffffff) == window) {
      return true;
    }
  }
  return false;
}

u32 GfPlayComMenuCommonFromParam::getResult(u32 window) {
  for (mm::mtl::FixedQueue<u32, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
    if ((*it & 0xffffff) == window) {
      return *it >> 24;
    }
  }
  return 0;
}

GfPlayComMenuCommonFromParam *GfPlayComMenuCommonFromParam::create(const MenuCommonWindowParam &param) {
  u32 handle = s_gblHandle++;
  // __LINE__ must be 1624 as in the original file: its value changes the instruction order.
#line 1624
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuCommonFromParam(param, handle);
}

GfPlayComSalvage::GfPlayComSalvage(GF_OBJ_HANDLE *handle) : GfPlayCom(PCOMTYPE_UNKNOWN_25, false), m_GF_OBJ_HANDLE(handle), unknown20(3), unknown24(STATE_UNKNOWN_0) {
  if (GfGameScene::get() != nullptr) {
    unknown10 = GfGameScene::get()->createPlayerPause();
  }
}

void GfPlayComSalvage::start() {}

void GfPlayComSalvage::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown10);
  }
}

bool GfPlayComSalvage::updateForWait(const fw::UpdateInfo &info) {
  if (--unknown20 <= 0) {
    if (GfSequentialPlay::isSequenceSpecialAction()) {
      return true;
    }
    if (GfPause::isPause(PAUSE_BIT_UNKNOWN_6)) {
      return true;
    }
    unknown24 = STATE_UNKNOWN_1;
    GfGameSalvage::startSalvage(m_GF_OBJ_HANDLE);
  }
  return false;
}

bool GfPlayComSalvage::updateForSalvage(const fw::UpdateInfo &info, bool isCancel) {
  if (isCancel) {
    GfGameSalvage::cancelSalvage();
  } else if (!GfGameSalvage::isStateWait()) {
    return false;
  }
  GfGameSpeed::setSalvageSpeed(1.0f);
  return true;
}

bool GfPlayComSalvage::update(const fw::UpdateInfo &info, bool isCancel) {
  switch (unknown24) {
  case STATE_UNKNOWN_0:
    return updateForWait(info);
  case STATE_UNKNOWN_1:
    return updateForSalvage(info, isCancel);
  }
  return false;
}

GfPlayComSalvage *GfPlayComSalvage::create(GF_OBJ_HANDLE *handle) {
  // __LINE__ must be 1715 as in the original file: its value changes the instruction order.
#line 1715
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComSalvage(handle);
}

bool GfPlayComWaitPlayerToStartGmkTuto::update(const fw::UpdateInfo &info, bool isCancel) {
  if (isCancel) {
    return true;
  }
  unknown10 += info.unknown04;
  if (GfGameManager::isGmkTutorialMoverOK()) {
    return true;
  }
  return unknown10 > 10.0f;
}

GfPlayComWaitPlayerToStartGmkTuto *GfPlayComWaitPlayerToStartGmkTuto::create() {
  // __LINE__ must be 2009 as in the original file: its value changes the instruction order.
#line 2009
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComWaitPlayerToStartGmkTuto();
}

GfPlayComGimmickTaskComplete::GfPlayComGimmickTaskComplete(gmk::GmkType gmkType, u32 gimmick, f32 time)
    : GfPlayCom(PCOMTYPE_UNKNOWN_35, false), unknown10(gmkType), unknown14(gimmick), unknown18(time) {}

bool GfPlayComGimmickTaskComplete::update(const fw::UpdateInfo &info, bool) {
  unknown18 -= info.unknown04;
  if (unknown18 > 0.0f) {
    return false;
  }
  GfQuestTask::completeGimmickTask(unknown10, unknown14);
  return true;
}

GfPlayComGimmickTaskComplete *GfPlayComGimmickTaskComplete::create(gmk::GmkType gmkType, u32 gimmick, f32 time) {
  // __LINE__ must be 2596 as in the original file: its value changes the instruction order.
#line 2596
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComGimmickTaskComplete(gmkType, gimmick, time);
}

u32 GfPlayComTalk::s_questTargetNpc;
u32 GfPlayComTalk::s_questTargetCondID;

GfPlayComTalk::GfPlayComTalk(const GfSetupPfTalk &talk) : GfPlayCom(PCOMTYPE_UNKNOWN_33, false), m_setupPfTalk(talk), unknown34(talk.unknown10), unknown3c(), unknown40() {
  if (GfGameScene::get() != nullptr) {
    unknown30 = GfGameScene::get()->createPlayerPause();
  }
  unknown38 = GfGameManager::getMapID();
  s_questTargetNpc = 0;
  s_questTargetCondID = 0;
}

u32 GfPlayComTalk::getQuestTargetNpc(u32 condId) {
  if (s_questTargetCondID == condId) {
    return s_questTargetNpc;
  }
  return 0;
}

void GfPlayComTalk::start() {
  QuestID progress = GfQuestManager::getProgressCurrentQuest(QTYPE_UNKNOWN_0);
  unknown3c.unknown00 = progress.unknown00;
  unknown3c.unknown02 = progress.unknown02;
  QuestID lastOrder = GfQuestManager::getLastOrder();
  unknown40.unknown00 = lastOrder.unknown00;
  unknown40.unknown02 = lastOrder.unknown02;
  GfGameTalk::play(m_setupPfTalk);
  GfObjSetupNpc *setup = GfObjUtil::getObjSetup<GfObjSetupNpc>(m_setupPfTalk.m_GF_OBJ_HANDLE);
  if (setup != nullptr) {
    unknown34 = setup->unknown10;
    if (unknown34 != 0) {
      GfAchievStats::checkTalk(unknown34, m_setupPfTalk.m_GF_OBJ_HANDLE);
      u32 taskIndex;
      if (GfQuestUtil::getTalkNpcInfo(taskIndex, unknown34, unknown3c)) {
        s_questTargetNpc = unknown34;
        s_questTargetCondID = taskIndex;
      }
    }
  }
}

void GfPlayComTalk::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown30);
  }
  if (!GfGameEvent::isCancelFlag()) {
    QuestID quest;
    if (unknown40 == GfQuestManager::getLastOrder()) {
      quest.unknown00 = 0;
      quest.unknown02 = 0;
    } else {
      quest = GfQuestManager::getLastOrder();
    }
    GfQuestUtil::finishTalkNpc(unknown38, unknown34, quest);
  }
  s_questTargetNpc = 0;
  s_questTargetCondID = 0;
}

bool GfPlayComTalk::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    GfGameTalk::end();
    return true;
  }
  return !GfGameTalk::isPlaying();
}

GfPlayComTalk *GfPlayComTalk::create(const GfSetupPfTalk &talk) {
  // __LINE__ must be 2441 as in the original file: its value changes the instruction order.
#line 2441
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComTalk(talk);
}

GfPlayComQuestOrderUI::GfPlayComQuestOrderUI(QuestID quest, bool isForce) : GfPlayCom(PCOMTYPE_UNKNOWN_34, false), m_questID(quest), unknown14(isForce), m_menuCallContext(nullptr) {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setPlayerTalkForce(true);
  }
}

GfPlayComQuestOrderUI::~GfPlayComQuestOrderUI() { mm::mtl::safeRelease(m_menuCallContext); }

void GfPlayComQuestOrderUI::start() {
  if (GfQuestInfo::isDispUI(m_questID)) {
    m_menuCallContext = GfMenuCallContext::create();
    GfMenuObjQuestLog::order(m_menuCallContext, m_questID);
  }
}

void GfPlayComQuestOrderUI::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setPlayerTalkForce(false);
  }
}

bool GfPlayComQuestOrderUI::update(const fw::UpdateInfo &, bool) {
  if (m_menuCallContext != nullptr) {
    if (!m_menuCallContext->isTerm()) {
      return false;
    }
    GfQuestEvent::clearDispUI();
  }
  return true;
}

GfPlayComQuestOrderUI *GfPlayComQuestOrderUI::create(QuestID quest, bool isForce) {
  // __LINE__ must be 2502 as in the original file: its value changes the instruction order.
#line 2502
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComQuestOrderUI(quest, isForce);
}

bool GfPlayComBattleStart::update(const fw::UpdateInfo &info, bool) {
  if (unknown20 == 0) {
    if (!GfGameUtil::enterPlayerBattle(unknown18, reinterpret_cast<GF_OBJ_HANDLE *>(-1), false)) {
      unknown1c += info.unknown04;
      if (unknown1c < 3.0f) {
        return false;
      }
    }
    unknown1c = 0.0f;
    unknown20 = 1;
    return false;
  } else if (unknown20 == 1) {
    unknown1c += info.unknown04;
    if (unknown1c < 1.0f) {
      return false;
    }
  }
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setAutoBattle(false);
  }
  return true;
}

GfPlayComBattleStart *GfPlayComBattleStart::create(bool isStart) {
  // __LINE__ must be 2689 as in the original file: its value changes the instruction order.
#line 2689
  GfPlayComBattleStart *command = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComBattleStart(isStart);
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setAutoBattle(true);
  }
  return command;
}

GfPlayComExecuteSignal::GfPlayComExecuteSignal(bool isStart, GfSequentialPlaySignal *signal) : GfPlayCom(PCOMTYPE_UNKNOWN_38, true), unknown10(isStart), m_sequentialPlaySignal(signal) {
  if (unknown10) {
    m_sequentialPlaySignal->isActive = true;
  }
}

void GfPlayComExecuteSignal::start() {
  if (!unknown10) {
    m_sequentialPlaySignal->isActive = false;
  }
}

GfPlayComExecuteSignal *GfPlayComExecuteSignal::create(bool isStart, GfSequentialPlaySignal *signal) {
  if (signal == nullptr) {
    return nullptr;
  }
  // __LINE__ must be 2722 as in the original file: its value changes the instruction order.
#line 2722
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComExecuteSignal(isStart, signal);
}

void GfPlayComMenuObjCommonText::start() {
  m_menuCallContext = GfMenuCallContext::create();
  GfMenuObjCommonText::openKizunaDialog(m_menuCallContext, m_openKizunaParam);
}

void GfPlayComMenuObjCommonText::end() {
  if (m_menuCallContext != nullptr) {
    GfMenuObjCommonText::close();
    mm::mtl::safeRelease(m_menuCallContext);
  }
}

bool GfPlayComMenuObjCommonText::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    return true;
  }
  return m_menuCallContext->isTerm();
}

int GfPlayComMenuObjCommonText::s_activate;

GfPlayComMenuObjCommonText::GfPlayComMenuObjCommonText(GfMenuObjCommonText::OpenKizunaParam &param) : GfPlayCom(PCOMTYPE_UNKNOWN_23, false), m_menuCallContext(nullptr) {
  this->m_openKizunaParam = param;
  s_activate++;
}

GfPlayComMenuObjCommonText::~GfPlayComMenuObjCommonText() { s_activate--; }

GfPlayComMenuObjCommonText *GfPlayComMenuObjCommonText::create(GfMenuObjCommonText::OpenKizunaParam &param) {
  // __LINE__ must be 3127 as in the original file: its value changes the instruction order.
#line 3127
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMenuObjCommonText(param);
}

GfPlayComChainAttack::GfPlayComChainAttack() : GfPlayCom(PCOMTYPE_UNKNOWN_40, true), unknown10(0), unknown14(0) {}

void GfPlayComChainAttack::start() { unknown14 = 3; }

void GfPlayComChainAttack::end() { GfChainAttack::destroy(); }

bool GfPlayComChainAttack::update(const fw::UpdateInfo &info, bool) {
  switch (unknown10) {
  case 0:
    if (--unknown14 <= 0) {
      if (GfSequentialPlay::isInnerState(GF_STATE_UNKNOWN_20)) {
        return true;
      }
      if (GfChainAttack::get() != nullptr) {
        GfChainAttack::get()->startSetup();
      }
      unknown10 = 1;
    }
    return false;
  case 1:
    if (GfChainAttack::get() == nullptr) {
      return true;
    }
    GfChainAttack::get()->update(info);
    return false;
  }
  return true;
}

GfPlayComChainAttack *GfPlayComChainAttack::create() {
  // __LINE__ must be 2783 as in the original file: its value changes the instruction order.
#line 2783
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComChainAttack();
}

GfPlayComArtsMovie::GfPlayComArtsMovie(const char *name) : GfPlayCom(PCOMTYPE_UNKNOWN_41, true) {
  if (name != nullptr) {
    unknown10 = name;
  }
}

void GfPlayComArtsMovie::start() {
  if (GfArtsMovie::get() != nullptr) {
    GfArtsMovie::get()->startSetup(unknown10.c_str());
  }
}

void GfPlayComArtsMovie::end() { GfArtsMovie::destroy(); }

bool GfPlayComArtsMovie::update(const fw::UpdateInfo &info, bool) {
  if (GfArtsMovie::get() != nullptr) {
    GfArtsMovie::get()->update(info);
    return false;
  }
  return true;
}

GfPlayComArtsMovie *GfPlayComArtsMovie::create(const char *name) {
  // __LINE__ must be 2826 as in the original file: its value changes the instruction order.
#line 2826
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComArtsMovie(name);
}

void GfPlayComMapjump::start() { unknown10 = GfReqCommand::reqMapjump(m_mapjumpInfo); }

void GfPlayComMapjump::end() {}

bool GfPlayComMapjump::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    return true;
  }
  return !GfReqManager::isValid(unknown10);
}

GfPlayComMapjump *GfPlayComMapjump::create(const GfMapjumpInfo &info) {
  // __LINE__ must be 424 as in the original file: its value changes the instruction order.
#line 424
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMapjump(info);
}

int GfPlayComGmkTutorialSeq::s_activate;

GfPlayComGmkTutorialSeq::GfPlayComGmkTutorialSeq(const char *name, u32 tutorial) : GfPlayCom(PCOMTYPE_UNKNOWN_30, false) {
  unknown10 = name;
  unknown54 = tutorial;
  if (GfGameScene::get() != nullptr) {
    unknown58 = GfGameScene::get()->createPlayerPause();
  }
  s_activate++;
}

GfPlayComGmkTutorialSeq::~GfPlayComGmkTutorialSeq() { s_activate--; }

void GfPlayComGmkTutorialSeq::start() { GfFieldGmkTutorial::get()->create(unknown10.c_str(), unknown54); }

void GfPlayComGmkTutorialSeq::end() {
  GfFieldGmkTutorial::get()->dispose();
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown58);
  }
}

bool GfPlayComGmkTutorialSeq::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    GfFieldGmkTutorial::get()->dispose();
  } else if (!GfFieldGmkTutorial::get()->isEnd()) {
    return false;
  }
  GfGameManager::setGmkTutorialSequenceOK(false);
  GfGameManager::setGmkTutorialMoverOK(false);
  return true;
}

GfPlayComGmkTutorialSeq *GfPlayComGmkTutorialSeq::create(const char *name, u32 tutorial) {
  // __LINE__ must be 2082 as in the original file: its value changes the instruction order.
#line 2082
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComGmkTutorialSeq(name, tutorial);
}

int GfPlayComGmkCameraSeq::s_activate;

GfPlayComGmkCameraSeq::GfPlayComGmkCameraSeq(mm::mtl::IntrusivePtr<fw::Camera> camera) : GfPlayCom(PCOMTYPE_UNKNOWN_31, false) {
  unknown10 = camera;
  if (GfGameScene::get() != nullptr) {
    unknown18 = GfGameScene::get()->createPlayerPause();
  }
  s_activate++;
}

GfPlayComGmkCameraSeq::~GfPlayComGmkCameraSeq() { s_activate--; }

void GfPlayComGmkCameraSeq::start() {}

void GfPlayComGmkCameraSeq::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown18);
  }
}

bool GfPlayComGmkCameraSeq::update(const fw::UpdateInfo &, bool isCancel) {
  if (!isCancel && unknown10->unknowna0) {
    return false;
  }
  GfGameManager::setGmkTutorialSequenceOK(false);
  GfGameManager::setGmkTutorialMoverOK(false);
  return true;
}

GfPlayComGmkCameraSeq *GfPlayComGmkCameraSeq::create(mm::mtl::IntrusivePtr<fw::Camera> camera) {
#line 2139
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComGmkCameraSeq(camera);
}

int GfPlayComQuestCompleteUI::s_active;

GfPlayComQuestCompleteUI::GfPlayComQuestCompleteUI(QuestID quest, QuestID child, QSTATE state)
    : GfPlayCom(PCOMTYPE_UNKNOWN_35, false), unknown10(quest), unknown14(child), unknown18(state), m_menuCallContext(nullptr) {
  s_active++;
}

GfPlayComQuestCompleteUI::~GfPlayComQuestCompleteUI() {
  mm::mtl::safeRelease(m_menuCallContext);
  s_active--;
}

void GfPlayComQuestCompleteUI::start() {
  m_menuCallContext = GfMenuCallContext::create();
  GfMenuObjQuestLog::complete(m_menuCallContext, unknown10);
}

void GfPlayComQuestCompleteUI::end() { GfQuestManager::requestRefreshQuestTaskState(); }

bool GfPlayComQuestCompleteUI::update(const fw::UpdateInfo &, bool) {
  if (m_menuCallContext->isTerm()) {
    GfQuestEvent::clearDispUI();
    return true;
  }
  return false;
}

GfPlayComQuestCompleteUI *GfPlayComQuestCompleteUI::create(QuestID quest, QuestID child, QSTATE state) {
  // __LINE__ must be 2561 as in the original file: its value changes the instruction order.
#line 2561
  GfPlayComQuestCompleteUI *command = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComQuestCompleteUI(quest, child, state);
  GfQuestManager::setCompleteQuest(quest, child, state);
  return command;
}

GfPlayComCollect::GfPlayComCollect(GF_OBJ_HANDLE *handle) : GfPlayCom(PCOMTYPE_UNKNOWN_26, false), m_GF_OBJ_HANDLE(handle) {
  if (GfGameScene::get() != nullptr) {
    unknown18 = GfGameScene::get()->createPlayerPause();
  }
}

GfPlayComCollect *GfPlayComCollect::create(GF_OBJ_HANDLE *handle) {
  // __LINE__ must be 1769 as in the original file: its value changes the instruction order.
#line 1769
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComCollect(handle);
}

void GfPlayComCollect::start() {
  GfFieldCollect::get()->start(m_GF_OBJ_HANDLE);
  SCOM_FIELD_VOICE::create(CV_FIELD_UNKNOWN_4, CV_PRIO_UNKNOWN_1);
}

void GfPlayComCollect::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown18);
  }
}

bool GfPlayComCollect::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    return true;
  }
  if (GfFieldCollect::get()->unknown19) {
    GfObj *obj = GfObjUtil::getObj(GfGameManager::getControlMover());
    if (obj == nullptr) {
      return true;
    }
    if (strcmp(obj->getComponent<GfComAsm>()->getStateName(ANIM_LAYER_UNKNOWN_0), "S_idle") == 0) {
      return true;
    }
  }
  return false;
}

GfPlayComFieldTbox::GfPlayComFieldTbox(GF_OBJ_HANDLE *handle) : GfPlayCom(PCOMTYPE_UNKNOWN_27, false), m_GF_OBJ_HANDLE(handle), unknown2c(0), unknown30(0.0f) {
  if (GfGameScene::get() != nullptr) {
    unknown18 = GfGameScene::get()->createPlayerPause();
  }
  m_questID = GfQuestUtil::getCurrentTBoxWithEvent(handle);
  gmk::AGmkBase *gmk = gmk::getBindedGmkInst(handle);
  if (gmk != nullptr && gmk->getGmkType() == gmk::GMK_TYPE_TBOX && static_cast<gmk::GmkTbox *>(gmk)->getBdatInfo()->unknown02 &&
      static_cast<gmk::GmkTbox *>(gmk)->getProgress() == gmk::GmkTbox::PROGRESS_UNKNOWN_0) {
    m_questID = toQuestID(0);
  }
}

void GfPlayComFieldTbox::start() {
  GfFieldTbox::get()->start(m_GF_OBJ_HANDLE);
  SCOM_FIELD_VOICE::create(CV_FIELD_UNKNOWN_3, CV_PRIO_UNKNOWN_1);
}

void GfPlayComFieldTbox::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown18);
  }
}

bool GfPlayComFieldTbox::isOpenFinish() const {
  GfFieldTbox *tbox = GfFieldTbox::get();
  if (!tbox->unknown28) {
    return true;
  }
  if (!tbox->unknown11) {
    return false;
  }
  GfObj *obj = GfObjUtil::getObj(GfGameManager::getControlMover());
  if (obj == nullptr) {
    return true;
  }
  return strcmp(obj->getComponent<GfComAsm>()->getStateName(ANIM_LAYER_UNKNOWN_0), "S_idle") == 0;
}

bool GfPlayComFieldTbox::updateForCheckOpenFinish(const fw::UpdateInfo &) {
  if (!isOpenFinish()) {
    return false;
  }
  if (GfFieldTbox::get() == nullptr || GfFieldTbox::get()->unknown12) {
    unknown2c = m_questID.empty() ? 2 : 1;
    return false;
  }
  return true;
}

bool GfPlayComFieldTbox::updateForCompleteQuest(const fw::UpdateInfo &info) {
  unknown30 += info.unknown04;
  if (unknown30 < 0.5f && !GfQuestInfo::isQuestFin(m_questID)) {
    return false;
  }
  return true;
}

bool GfPlayComFieldTbox::updateForWaitItemDrop(const fw::UpdateInfo &info) {
  if (GfFieldTbox::get() != nullptr) {
    unknown30 += info.unknown04;
    if (unknown30 < 5.0f && !GfFieldTbox::get()->isDropitemsEmitted()) {
      return false;
    }
  }
  return true;
}

bool GfPlayComFieldTbox::update(const fw::UpdateInfo &info, bool isCancel) {
  if (!isCancel) {
    switch (unknown2c) {
    case 0:
      return updateForCheckOpenFinish(info);
    case 1:
      return updateForCompleteQuest(info);
    case 2:
      return updateForWaitItemDrop(info);
    }
  }
  return true;
}

GfPlayComFieldTbox *GfPlayComFieldTbox::create(GF_OBJ_HANDLE *handle) {
  // __LINE__ must be 1910 as in the original file: its value changes the instruction order.
#line 1910
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComFieldTbox(handle);
}

void GfPlayComFieldSeq::start() { m_iFieldSeq->create(m_GF_OBJ_HANDLE); }

void GfPlayComFieldSeq::end() {
  m_iFieldSeq->dispose();
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->destroyPlayerPause(unknown28);
  }
}

bool GfPlayComFieldSeq::update(const fw::UpdateInfo &, bool isCancel) {
  if (isCancel) {
    return m_iFieldSeq->cancel();
  }
  return m_iFieldSeq->isEnd();
}

GfPlayComFieldSeq::GfPlayComFieldSeq(IFieldSeq *sequence, GF_OBJ_HANDLE *handle) : GfPlayCom(PCOMTYPE_UNKNOWN_28, false), m_iFieldSeq(sequence), m_GF_OBJ_HANDLE(handle) {
  if (GfGameScene::get() != nullptr) {
    unknown28 = GfGameScene::get()->createPlayerPause();
  }
}

GfPlayComFieldSeq *GfPlayComFieldSeq::create(IFieldSeq *sequence, GF_OBJ_HANDLE *handle) {
  // __LINE__ must be 1972 as in the original file: its value changes the instruction order.
#line 1972
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComFieldSeq(sequence, handle);
}

mm::mtl::FixedVector<u8, 3> GfPlayComResetBlade::s_execFlag;

GfPlayComResetBlade::GfPlayComResetBlade(u32 partyId, int blade) : GfPlayCom(PCOMTYPE_UNKNOWN_42, true), unknown10(-1), unknown14(partyId), unknown18(blade), unknown1c(0), unknown20(0) {
  // The size test of the search stays in the game in front of the assert of push_back (cbz at 0x7100384468).
  MM_VERIFY(mm::mtl::find(s_execFlag.begin(), s_execFlag.end(), static_cast<u8>(partyId)) == s_execFlag.end());
  s_execFlag.push_back(static_cast<u8>(partyId));
}

GfPlayComResetBlade::~GfPlayComResetBlade() {
  size_t index = 0;
  for (; index != s_execFlag.size(); index++) {
    if (*s_execFlag.at(index) == static_cast<u8>(unknown14)) {
      break;
    }
  }
  s_execFlag.erase(s_execFlag.begin() + index);
}

void GfPlayComResetBlade::start() { unknown1c = 3; }

void GfPlayComResetBlade::end() {}

// The accessor is a temporary of the condition: as a named local the expired block stays in line and the function is 46 instructions long,
// the game (0x7100384654, 48) places it after the ret.
bool GfPlayComResetBlade::update(const fw::UpdateInfo &, bool) {
  bool isEnd = true;
  switch (unknown20) {
  case 0:
    if (!GfGameManager::isBattle() && !GfObjAcc(GfGameParty::getHandleDriver(unknown14)).isBattle()) {
      if (--unknown1c > 0) {
        isEnd = false;
      } else if (!GfSequentialPlay::isSequenceSpecialAction()) {
        unknown10 = GfReqCommand::reqChangeBladeWithSetId(unknown14, unknown18, true);
        unknown20 = 1;
        isEnd = false;
      }
    }
    break;
  case 1:
    if (GfReqManager::isValid(unknown10)) {
      isEnd = false;
    } else {
      unknown10 = -1;
    }
    break;
  }
  return isEnd;
}

GfPlayComResetBlade *GfPlayComResetBlade::create(u32 partyId, int blade) {
  // __LINE__ must be 2906 as in the original file: it is the line argument of the allocation.
#line 2906
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComResetBlade(partyId, blade);
}

bool GfPlayComResetBlade::isPlaying(u32 partyId) { return mm::mtl::find(s_execFlag.begin(), s_execFlag.end(), static_cast<u8>(partyId)) != s_execFlag.end(); }

GfPlayComMoverSwitch::GfPlayComMoverSwitch() : GfPlayCom(PCOMTYPE_UNKNOWN_43, true), unknown10(-1), unknown14(0), unknown18(0) {}

GfPlayComMoverSwitch::~GfPlayComMoverSwitch() {}

void GfPlayComMoverSwitch::start() { unknown14 = 3; }

void GfPlayComMoverSwitch::end() {}

bool GfPlayComMoverSwitch::update(const fw::UpdateInfo &, bool) {
  if (unknown18 == 0) {
    if (--unknown14 > 0) {
      return false;
    }
    if (GfSequentialPlay::isSequenceSpecialAction()) {
      return true;
    }
    DataParamAcc acc(GfGameManager::getPartyLeaderDriver());
    if (!acc.isValid()) {
      return true;
    }
    u32 blade = acc.getBlade(-1, false);
    if (GfDataBlade::isDummyBlade(blade)) {
      return true;
    }
    RQ_SETUP_PARTY party;
    GfGameParty::getCurrentPartyInfo(party);
    if (party.unknownc8 == 3) {
      party.unknownc8 = 4;
      party.unknowncc = blade;
    } else {
      party.unknownc8 = 3;
      party.unknowncc = (acc.isValid() && acc.getObjType() == 3) ? acc.getBdatId() : 0;
    }
    unknown10 = GfReqCommand::reqChangeParty(party);
    unknown18 = 1;
    return false;
  }
  if (unknown18 == 1) {
    if (GfReqManager::isValid(unknown10)) {
      return false;
    }
    unknown10 = -1;
  }
  return true;
}

GfPlayComMoverSwitch *GfPlayComMoverSwitch::create() {
  // __LINE__ must be 2999 as in the original file: its value changes the instruction order.
#line 2999
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComMoverSwitch();
}

GfPlayComHoodHomuraBattou::GfPlayComHoodHomuraBattou() : GfPlayCom(PCOMTYPE_UNKNOWN_43, true) {
  GfObjAcc bladeAcc(GfGameParty::getHandleBlade(0, -1));
  GfObjSetupBlade *setup = GfObjUtil::getObjSetup<GfObjSetupBlade>(bladeAcc.getHandle());
  if (setup != nullptr) {
    setup->unknown71 = false;
    GfObjUtil::rebuild(bladeAcc.getHandle());
    setup->unknown50 = 1.0f;
    setup->unknown60 = true;
    setup->unknown64 = VFACC_UNKNOWN_FFFFFFFF;
  }
}

void GfPlayComHoodHomuraBattou::start() {}

void GfPlayComHoodHomuraBattou::end() {}

bool GfPlayComHoodHomuraBattou::update(const fw::UpdateInfo &, bool) {
  GfObjAcc bladeAcc(GfGameParty::getHandleBlade(0, -1));
  if (!bladeAcc.isValid()) {
    return true;
  }
  if (bladeAcc.isRebuild() || !GfGameObj::isValidGameObj(bladeAcc.getHandle(), true, nullptr)) {
    return false;
  }
  if (GfGameManager::isEnableBattouWithHoodHomura(false)) {
    GfGameUtil::enterPlayerBattle(false, unknown020, false);
  }
  return true;
}

GfPlayComHoodHomuraBattou *GfPlayComHoodHomuraBattou::create() {
  // __LINE__ must be 3069 as in the original file: its value changes the instruction order.
#line 3069
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComHoodHomuraBattou();
}

void GfPlayComReturnTitle::start() { GfMenuObjPopup::closeAll(); }

void GfPlayComReturnTitle::end() {}

bool GfPlayComReturnTitle::update(const fw::UpdateInfo &, bool) {
  if (m_paramReturnTitle.unknown00) {
    if (GfGameManager::isPlayEnemyVoice() || GfGameManager::isPartyMemberPlayVoice()) {
      unknown1c = 19;
      return false;
    }
    if (unknown1c > 0) {
      --unknown1c;
    }
    if (unknown1c > 0) {
      return false;
    }
  }
  if (m_paramReturnTitle.unknown01) {
    GfGameUtil::incGameClearCount();
  }
  if (tl::TitleMain::get() != nullptr) {
    tl::TitleMain::returnTitle(SAVESLOT_UNKNOWN_FFFFFFFF);
  }
  return true;
}

GfPlayComReturnTitle *GfPlayComReturnTitle::create(const ParamReturnTitle &param) {
  // __LINE__ must be 2650 as in the original file: its value changes the instruction order.
#line 2650
  return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComReturnTitle(param);
}

bool GfPlayComPlayerDead::isDead() { return get() != nullptr && get()->m_dead; }

bool GfPlayComPlayerDead::replaceDeadType(GfPlayerDead dead) {
  if (dead == PLAYER_DEAD_UNKNOWN_4 && get() != nullptr && get()->unknown20 != PLAYER_DEAD_UNKNOWN_4) {
    if (!get()->unknown38) {
      get()->setupForFallout();
      return true;
    }
  }
  return false;
}

void GfPlayComPlayerDead::setupForFallout() {
  unknown20 = PLAYER_DEAD_UNKNOWN_4;
  // __LINE__ must be 2186 as in the original file: it is the line argument of operator new.
#line 2186
  m_deadCamera = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfDeadCamera(unknown20);
  MsgObjectNotifyDead message(0, nullptr);
  message.unknown08 = unknown20;
  SCOM_CHAR_DEAD::create(GfGameManager::getControlMover(), message);
}

void GfPlayComPlayerDead::start() {
  GfEvent::addEventCallback(this);
  // The local places the load of unknown20 (0x7100382f88) before the store of unknown28 (0x7100382f90); read at the test it gives the store first.
  bool isFallout = unknown20 == PLAYER_DEAD_UNKNOWN_4;
  unknown28 = 3.0f;
  if (isFallout) {
    setupForFallout();
    ParamObj object = {GfGameManager::getControlMover(), 0, 0};
    SCOM_FIELD_VOICE::createFallDead(object);
  }
}

void GfPlayComPlayerDead::end() {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setDeadType(PLAYER_DEAD_UNKNOWN_0);
  }
  if (m_deadCamera != nullptr) {
    delete m_deadCamera;
    m_deadCamera = nullptr;
  }
  GfGameParty::setPartyGauge(0);
  GfEvent::removeEventCallback(this);
}

bool GfPlayComPlayerDead::update(const fw::UpdateInfo &info, bool isCancel) {
  if (isCancel) {
    return true;
  }
  if (!unknown38) {
    unknown24 += info.unknown04;
    if (unknown24 < unknown28) {
      return unknown3a;
    }
    if (!GfGameManager::isPlayEnemyVoice() && !GfGameManager::isPartyMemberPlayVoice()) {
      GfQuestManager::resetBattleTaskForPlayerDead();
      GfMapjumpInfo mapjump;
      // The game stores the jump type 2 (0x71003831f0) before it calls getLandmarkPoint (0x71003831f4) and stores the id; written after setMapjump it is stored after the id and the code differs from
      // +0xec.
      mapjump.unknown108 = 2;
      mapjump.setMapjump(GfFieldManager::getLandmarkPoint());
      mapjump.unknown103 = true;
      if (!GfGameUtilSkipTravel::isEnableSkipTravel(GfFieldManager::getLandmarkPoint())) {
        if (GfFieldWeather::getCloudSea(GfDataMap::getMapID(GfFieldManager::getLandmarkPoint())) == CLOUD_SEA_UNKNOWN_1) {
          GfDataMap::setCloudType(GfGameManager::getMapID(), CLOUD_SEA_UNKNOWN_0);
          GfFieldWeather::setCloudSea(GfDataMap::getMapID(GfFieldManager::getLandmarkPoint()), CLOUD_SEA_UNKNOWN_0);
        }
      }
      GfReqCommand::reqMapjump(mapjump);
      unknown38 = true;
      return false;
    }
    if (!unknown3a) {
      unknown2c -= info.unknown04;
      return unknown2c <= 0.0f;
    }
  } else {
    if (!unknown39) {
      return false;
    }
    if (unknown20 == PLAYER_DEAD_UNKNOWN_1) {
      SCOM_FIELD_VOICE::createRestart(CV_FIELD_UNKNOWN_21);
    } else {
      SCOM_FIELD_VOICE::createRestart(CV_FIELD_UNKNOWN_22);
    }
  }
  return true;
}

void GfPlayComPlayerDead::gevMapjump(GEV event, const MapjumpCallbackInfo &) {
  if (event == GEV_UNKNOWN_4) {
    m_dead = false;
  } else if (event == GEV_UNKNOWN_6) {
    unknown39 = true;
  }
}

GfPlayComPlayerDead *GfPlayComPlayerDead::create(GfPlayerDead dead) {
  // __LINE__ must be 2329 as in the original file: its value changes the instruction order.
#line 2329
  GfPlayComPlayerDead *command = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfPlayComPlayerDead(dead);
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setDeadType(dead);
  }
  return command;
}

} // namespace gf
