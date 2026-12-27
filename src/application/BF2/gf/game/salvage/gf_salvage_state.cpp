#include <math.h>
#include <stddef.h>

#include "bdat.h"
#include "fw/fw_pad.h"
#include "gf/camera/gf_camera_player.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_salvage.h"
#include "gf/event/gf_event.h"
#include "gf/field/gf_field_time.h"
#include "gf/game/gf_game_speed.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/salvage/gf_game_salvage.h"
#include "gf/gf_manager.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_field_skill.h"
#include "gf/menu/object/gf_menu_obj_button_challenge2.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_cylinderselect.h"
#include "gf/menu/object/gf_menu_obj_salvage.h"
#include "gf/object/component/behavior/gf_com_behavior_salvage.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gf/scom/gf_scom_fade.h"
#include "gf/scom/gf_scom_obj.h"
#include "gf/util/gf_item_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_manager.h"
#include "ml/dev_clock.h"
#include "ml/dev_pad.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace ai {
class State;
} // namespace ai
namespace fw {
struct UpdateInfo;
} // namespace fw

namespace gf {

constexpr f32 unknown015 = 0.4f;             // Inferred role: setup fade out sec; original name unknown.
constexpr f32 unknown016 = 0.9f;             // Inferred role: setup fade in sec; original name unknown.
constexpr f32 unknown017 = 0.9f;             // Inferred role: dive fade sec; original name unknown.
constexpr f32 unknown036 = 2.0f;             // Inferred role: dive fade wait sec; original name unknown.
constexpr f32 unknown038 = 0.2f;             // Inferred role: party form delay sec; original name unknown.
constexpr f32 unknown039 = 1.0f;             // Inferred role: cam wait sec; original name unknown.
constexpr u32 FRAME_UNKNOWN_10 = 10;         // Inferred role: fade frame; original name unknown.
constexpr int SALVAGE_ID_UNKNOWN_42 = 0x2a;  // Inferred role: salvage id no time lapse; original name unknown.
constexpr int LAPSED_TIME_UNKNOWN_120 = 120; // Inferred role: lapsed time range; original name unknown.
constexpr int LAPSED_TIME_UNKNOWN_300 = 300; // Inferred role: lapsed time base; original name unknown.

void StateSalvageSkillCheck::enter(GfGameSalvage *salvage, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  salvage->unknownb0 = 0;
  salvage->unknownb4 = 0;
  salvage->clearLogSkill();
  unknown20.clear();
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_FIELD_SKILL_RANDOM);
  u32 chances[4]; // The game's array takes 16 bytes; only the three levels are used.
  chances[0] = static_cast<u8>(Bdat::getValCheck(bdat, "Level1Chance", 8, 1));
  chances[1] = static_cast<u8>(Bdat::getValCheck(bdat, "Level2Chance", 8, 1));
  chances[2] = static_cast<u8>(Bdat::getValCheck(bdat, "Level3Chance", 8, 1));
  GfMenuFieldSkill::StartParam param;
  // Without these stores the zero stores of the constructor come out in another order.
  param.unknown100 = nullptr;
  param.unknown08.clear();
  param.unknown00 = 0;
  mm::mtl::FixedVector<u16, 422> blades;
  if (GfDataSalvage::getSalvageSkillBlade(blades)) {
    size_t count = blades.size();
    for (int i = 0; i < count; i++) {
      u16 blade = blades[i];
      u32 level = GfDataSalvage::getSalvageSkillLevel(blade);
      bool isSuccess = false;
      u32 chance = chances[level - 1];
      if (ml::mtRand(100) < chance) {
        isSuccess = true;
        salvage->unknownb4 += level;
        GfMenuFieldSkill::BladeSkillInfo info = {blade, 9, static_cast<u8>(level)};
        if (param.unknown08.size() != param.unknown08.capacity()) {
          param.unknown08.push_back(info);
        }
      }
      salvage->setLogSkill(isSuccess, level);
    }
    if (param.unknown08.size() != 0) {
      GfMenuFieldSkill::start(param);
    }
  }
}

void StateSalvageSkillCheck::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageSkillCheck::update(GfGameSalvage *, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (!GfMenuFieldSkill::isRunning()) {
    reqState(m_state + 1);
  }
}

void StateSalvageWait::enter(GfGameSalvage *, ai::State *) {}

void StateSalvageWait::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageWait::update(GfGameSalvage *, const fw::UpdateInfo &) {}

void StateSalvageTBoxCheck::enter(GfGameSalvage *, ai::State *) {}

void StateSalvageTBoxCheck::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageTBoxCheck::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (salvage->isTboxExist()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_2);
  } else {
    reqState(GfGameSalvage::STATE_UNKNOWN_3);
  }
}

void StateSalvageErrorMessage::enter(GfGameSalvage *, ai::State *) {
  context = GfMenuCallContext::create();
  GfMenuObjCommonText::open(context, 0xe, 0);
}

void StateSalvageErrorMessage::leave(GfGameSalvage *, ai::State *) {
  if (context != nullptr) {
    context->release();
    context = nullptr;
  }
}

void StateSalvageErrorMessage::update(GfGameSalvage *, const fw::UpdateInfo &) {
  if (context->isTerm()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_0);
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageItemSelect::enter(GfGameSalvage *salvage, ai::State *) {
  u8 *bdat = salvage->getBindedBdatFp();
  int id = salvage->getBindedBdatId();
  u32 specialItem = static_cast<u16>(Bdat::getValCheck(bdat, "SpecialItem", id, 2));
  context = GfMenuCallContext::create();
  GfMenuObjCylinderSelect::open(context, specialItem);
  GfGameUtil::setDispByGmkType(gmk::GMK_TYPE_SALVAGE, false);
  GfEvent::callSalvageStateChange(GfGameSalvage::STATE_UNKNOWN_3);
}

void StateSalvageItemSelect::leave(GfGameSalvage *, ai::State *) {
  if (context != nullptr) {
    context->release();
    context = nullptr;
  }
}

void StateSalvageItemSelect::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (context->isTerm() && !context->unknown18.empty()) {
    GfMenuCallContext::GfMenuResult result;
    context->popResult(result);
    if (result.unknown00 == 0) {
      salvage->unknownb8 = result.unknown04;
      GfItemUtil::addItemBox(result.unknown04, -1);
      reqState(m_state + 1);
    } else {
      reqState(GfGameSalvage::STATE_UNKNOWN_20);
    }
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageSetupFadeOut::enter(GfGameSalvage *, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  SCOM_FADE::create(0, FRAME_UNKNOWN_10, mm::Col4::black);
  GfEvent::callSalvageStateChange(GfGameSalvage::STATE_UNKNOWN_4);
}

void StateSalvageSetupFadeOut::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageSetupFadeOut::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown015) {
    reqState(m_state + 1);
  }
}

void StateSalvageLoad::enter(GfGameSalvage *salvage, ai::State *) { salvage->createModel(); }

void StateSalvageLoad::leave(GfGameSalvage *salvage, ai::State *) {
  mm::Mat44 matrix;
  if (salvage->getEventOrigin(matrix) && salvage->isValidModel()) {
    mm::Vec3 position(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]);
    f32 rotation = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
    salvage->setModelTransform(position, rotation * mm::RAD_TO_DEG);
    salvage->createCameraDiveStart(position, rotation);
  }
}

void StateSalvageLoad::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (salvage->isValidModel()) {
    reqState(m_state + 1);
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageSetupFadeIn::enter(GfGameSalvage *salvage, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  salvage->setPartyDisp(false);
  SCOM_FADE::create(0, FRAME_UNKNOWN_10, mm::Col4(0.0f, 0.0f, 0.0f, 0.0f));
  GfEvent::callSalvageStateChange(GfGameSalvage::STATE_UNKNOWN_6);
}

void StateSalvageSetupFadeIn::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageSetupFadeIn::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown016) {
    reqState(m_state + 1);
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageStartVoice::enter(GfGameSalvage *salvage, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  if (salvage->unknownb4 != 0) {
    salvage->playVoice(GfGameSalvage::VOICETYPE_UNKNOWN_1);
  } else {
    salvage->playVoice(GfGameSalvage::VOICETYPE_UNKNOWN_0);
  }
}

void StateSalvageStartVoice::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageStartVoice::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (salvage->isVoiceEnd()) {
    reqState(m_state + 1);
  }
}

void StateSalvageDiveStart::enter(GfGameSalvage *salvage, ai::State *) {
  salvage->clearLogButtonChallenge();
  salvage->playAnimation(GfGameSalvage::ANIMATION_UNKNOWN_1);
  salvage->playCameraDiveStart();
  unknown30 = 0;
  unknown34 = 0;
  unknown38 = 0;
  for (u32 i = 0; i < 3; i++) {
    unknown18[i] = nullptr;
  }
  for (u32 i = 0; i < 3; i++) {
    unknown3c[i] = salvage->getButtonChallengeId(i);
  }
  GfComBehaviorSalvage *behavior = salvage->getGfComBehaviorSalvage();
  if (behavior != nullptr) {
    behavior->unknown98.bind(this, &StateSalvageDiveStart::callback);
  }
}

void StateSalvageDiveStart::leave(GfGameSalvage *salvage, ai::State *) {
  GfComBehaviorSalvage *behavior = salvage->getGfComBehaviorSalvage();
  if (behavior != nullptr) {
    behavior->unknown98.clear();
  }
  for (u32 i = 0; i < 3; i++) {
    if (unknown18[i] != nullptr) {
      unknown18[i]->release();
      unknown18[i] = nullptr;
    }
  }
}

void StateSalvageDiveStart::callback() {
  if (unknown30 < 3) {
    int index = unknown30++;
    unknown34 = unknown3c[index];
    GfMenuCallContext *&context = unknown18[index];
    if (context == nullptr) {
      context = GfMenuCallContext::create();
    } else {
      if (!context->isTerm()) {
        GfMenuObjButtonChallenge2::close(context);
      }
      context->reset();
    }
    GfMenuObjButtonChallenge2::OptionParam option;
    option.unknown02 = false;
    option.unknown00 = false;
    option.unknown01 = false;
    option.unknown04 = 0.16f;
    GfMenuObjButtonChallenge2::open(context, unknown34, option);
    GfGameSpeed::setSalvageSpeed((3 - unknown30) * 0.05f + 0.1f);
  }
}

// 1.0.0: 0x710037e324, 185 instructions. Forms measured against the game:
// - the second vibration info is a named local and `matrix` is declared after it: the game keeps the info at sp+0x58, apart from the Mat44 (sp+0x10, shared with the first info, the
//   temporary of the button challenge vibration) and shared with `result`, frame 0xc0. With a temporary for the second info the info shares the slot of the matrix (frame 0xa0); with
//   a named info and the Mat44 declared first the frame is right but the slots are in another order (result at 0x18, matrix at 0x30). Its stores (0x0c and 0x10 pair, 0x04 and 0x08
//   pair, 0x14, then the id) come out of the one-argument constructor unchanged.
// - the voice switch written case 1 then case 2 tests the value 2 first like the game (an if chain with `unknown30 == 2` first tests 1 first, and a switch with case 2 first too).
// - `case 1` of the vibration switch repeats the default (15) on purpose: without it the function does not match (measured).
// - setSalvageSpeed and setLogButtonChallenge also run for a value below 1 (0x710037e49c is the target of the `value < 1` branch at 0x710037e48c).
void StateSalvageDiveStart::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (unknown30 >= 1) {
    GfMenuCallContext *context = unknown18[unknown30 - 1];
    if (context != nullptr && !context->unknown18.empty()) {
      GfMenuCallContext::GfMenuResult result;
      context->popResult(result);
      if (result.unknown04 == 2) {
        int value = result.unknown00;
        if (value >= 100) {
          unknown38++;
          salvage->unknownb0 += Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_SALVAGE_CONFIG), "Value", 2, 3);
        } else if (value >= 50) {
          salvage->unknownb0 += Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_SALVAGE_CONFIG), "Value", 1, 3);
        } else if (unknown30 >= 3) {
          salvage->unknownb0 = 0;
        }
        if (value >= 1) {
          fw::VibrationID vibration = fw::VIBRATION_ID_UNKNOWN_15;
          switch (unknown30) {
          case 1:
            vibration = fw::VIBRATION_ID_UNKNOWN_15;
            break;
          case 2:
            vibration = fw::VIBRATION_ID_UNKNOWN_21;
            break;
          case 3:
            vibration = fw::VIBRATION_ID_UNKNOWN_1;
            break;
          }
          fw::PadManager::playVibration(ml::PadVibrationInfo(vibration));
          if (value >= 50) {
            switch (unknown30) {
            case 1:
              salvage->playVoice(GfGameSalvage::VOICETYPE_UNKNOWN_2);
              break;
            case 2:
              salvage->playVoice(GfGameSalvage::VOICETYPE_UNKNOWN_3);
              break;
            }
          }
        }
        GfGameSpeed::setSalvageSpeed(1.0f);
        salvage->setLogButtonChallenge(unknown3c[unknown30 - 1], value);
      }
    }
  }
  if (salvage->isAnimationEnd()) {
    GfGameSalvage::VoiceType voice;
    GfGameSalvage::SEID se;
    fw::VibrationID vibration;
    int challengeResult;
    GfGameSalvage::AnimationType animation;
    if (unknown38 > 2) {
      voice = GfGameSalvage::VOICETYPE_UNKNOWN_5;
      se = GfGameSalvage::SEID_UNKNOWN_601;
      vibration = fw::VIBRATION_ID_UNKNOWN_4;
      challengeResult = 2;
      animation = GfGameSalvage::ANIMATION_UNKNOWN_3;
    } else if (salvage->unknownb0 > 0) {
      voice = GfGameSalvage::VOICETYPE_UNKNOWN_4;
      se = GfGameSalvage::SEID_UNKNOWN_602;
      vibration = fw::VIBRATION_ID_UNKNOWN_4;
      challengeResult = 1;
      animation = GfGameSalvage::ANIMATION_UNKNOWN_2;
    } else {
      voice = GfGameSalvage::VOICETYPE_UNKNOWN_6;
      se = GfGameSalvage::SEID_UNKNOWN_603;
      vibration = fw::VIBRATION_ID_UNKNOWN_6;
      challengeResult = 0;
      animation = GfGameSalvage::ANIMATION_UNKNOWN_4;
    }
    salvage->playAnimation(animation);
    salvage->playVoice(voice);
    salvage->playSE(se);
    ml::PadVibrationInfo info(vibration);
    fw::PadManager::playVibration(info);
    salvage->setLogButtonChallengeResult(challengeResult);
    GfGameSpeed::setSalvageSpeed(1.0f);
    mm::Mat44 matrix;
    if (salvage->getEventOrigin(matrix) && salvage->isValidModel()) {
      mm::Vec3 position(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]);
      f32 rotation = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
      salvage->createCameraDive(animation, position, rotation);
      salvage->destroyCameraDiveStart();
    }
    reqState(m_state + 1);
  }
}

void StateSalvageDiveWait::enter(GfGameSalvage *, ai::State *) {}

void StateSalvageDiveWait::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageDiveWait::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (salvage->isCameraDive()) {
    salvage->playCameraDive();
    reqState(m_state + 1);
  }
}

void StateSalvageDiveEnd::enter(GfGameSalvage *, ai::State *) {}

void StateSalvageDiveEnd::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageDiveEnd::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (salvage->isAnimationEnd()) {
    reqState(m_state + 1);
  }
}

void StateSalvageDiveFadeOut::enter(GfGameSalvage *, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  SCOM_FADE::create(0, FRAME_UNKNOWN_10, mm::Col4::black);
}

void StateSalvageDiveFadeOut::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageDiveFadeOut::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown017) {
    reqState(m_state + 1);
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageDiveFadeWait::enter(GfGameSalvage *salvage, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  if (salvage->getBindedBdatId() != SALVAGE_ID_UNKNOWN_42 && !salvage->isChaseKikuInSupervia()) {
    int lapsedTime = ml::mtRand(-LAPSED_TIME_UNKNOWN_120, LAPSED_TIME_UNKNOWN_120 + 1) + LAPSED_TIME_UNKNOWN_300;
    int hour = GfFieldTime::get()->getHour();
    int minute = GfFieldTime::get()->getMin();
    int time = lapsedTime + hour * 60 + minute;
    if (time >= 24 * 60) {
      time -= 24 * 60;
    }
    hour = time / 60;
    minute = time - hour * 60;
    GfFieldTime::get()->setHour(hour);
    GfFieldTime::get()->setMin(minute);
    salvage->setLogLapsedTime(lapsedTime);
  } else {
    salvage->setLogLapsedTime(0);
  }
  int item = salvage->unknownb8;
  u8 *bdat = salvage->getBindedBdatFp();
  int id = salvage->getBindedBdatId();
  u16 specialEventId = Bdat::getValCheck(bdat, "SpecialEventID", id, 2);
  u16 specialItem = Bdat::getValCheck(bdat, "SpecialItem", id, 2);
  int tableIndex = item - 20000;
  if (tableIndex > 4) {
    tableIndex = 5;
  }
  mm::mtl::FixStr<16> table;
  table.format("SalvageTable%d", tableIndex);
  if (!specialEventId || specialItem != item) {
    u16 count = Bdat::getValCheck(bdat, table.c_str(), id, 2);
    GfGameSalvage::RaffleInfo info;
    info.unknown00 = count == 0 ? 1 : count;
    info.unknown04 = salvage->unknownb0;
    info.unknown08 = salvage->unknownb4;
    salvage->execRaffle(info);
  }
  salvage->calcClimb();
  salvage->playSE(GfGameSalvage::SEID_UNKNOWN_604);
  salvage->playDiveVibration();
}

void StateSalvageDiveFadeWait::leave(GfGameSalvage *salvage, ai::State *) {
  salvage->destroyCameraDive();
  mm::Mat44 matrix;
  if (salvage->getEventOrigin(matrix)) {
    mm::Vec3 position(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]);
    f32 rotation = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
    salvage->createCameraClimb(salvage->getClimbAnimationType(), position, rotation);
  }
}

void StateSalvageDiveFadeWait::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown036) {
    reqState(m_state + 1);
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageDiveFadeIn::enter(GfGameSalvage *salvage, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  SCOM_FADE::create(0, FRAME_UNKNOWN_10, mm::Col4(0.0f, 0.0f, 0.0f, 0.0f));
  salvage->playClimbReady();
  salvage->playWireStart(0.0f, 2.0f, 0.3f);
}

void StateSalvageDiveFadeIn::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageDiveFadeIn::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown017) {
    reqState(m_state + 1);
  }
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
}

void StateSalvageClimbStart::enter(GfGameSalvage *salvage, ai::State *) {
  unknown18 = salvage->getClimbAnimationType();
  unknown19 = 0;
  salvage->playClimb();
  salvage->playCameraClimb();
  mm::Mat44 matrix;
  if (salvage->getEventTbox(matrix)) {
    mm::Vec3 position(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]);
    f32 rotation = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
    salvage->createCameraCut01(position, rotation);
  }
  GfComBehaviorSalvage *behavior = salvage->getGfComBehaviorSalvage();
  if (behavior != nullptr) {
    behavior->unknown98.bind(this, &StateSalvageClimbStart::callback);
  }
}

void StateSalvageClimbStart::leave(GfGameSalvage *salvage, ai::State *) {
  GfComBehaviorSalvage *behavior = salvage->getGfComBehaviorSalvage();
  if (behavior != nullptr) {
    behavior->unknown98.clear();
  }
}

void StateSalvageClimbStart::callback() {
  fw::VibrationID vibration = fw::VIBRATION_ID_UNKNOWN_15;
  switch (unknown18) {
  case GfGameSalvage::ANIMATION_UNKNOWN_5:
    vibration = fw::VIBRATION_ID_UNKNOWN_13;
    break;
  case GfGameSalvage::ANIMATION_UNKNOWN_6:
    vibration = unknown19 == 0 ? fw::VIBRATION_ID_UNKNOWN_10 : fw::VIBRATION_ID_UNKNOWN_13;
    break;
  case GfGameSalvage::ANIMATION_UNKNOWN_7:
    vibration = fw::VIBRATION_ID_UNKNOWN_7;
    break;
  case GfGameSalvage::ANIMATION_UNKNOWN_8:
    vibration = fw::VIBRATION_ID_UNKNOWN_14;
    break;
  case GfGameSalvage::ANIMATION_UNKNOWN_9:
    vibration = fw::VIBRATION_ID_UNKNOWN_22;
    break;
  case GfGameSalvage::ANIMATION_UNKNOWN_10:
    vibration = unknown19 == 0 ? fw::VIBRATION_ID_UNKNOWN_8 : fw::VIBRATION_ID_UNKNOWN_14;
    break;
  }
  fw::PadManager::playVibration(ml::PadVibrationInfo(vibration));
  unknown19++;
}

void StateSalvageClimbStart::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (salvage->isClimbEnd() && salvage->isCameraClimbEnd()) {
    reqState(m_state + 1);
  }
}

void StateSalvageResult::enter(GfGameSalvage *salvage, ai::State *) {
  ml::DevClock::getClockNow(unknown18);
  unknown20 = false;
  salvage->destroyCameraClimb();
  salvage->playCameraCut01();
  salvage->execPop();
}

void StateSalvageResult::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageResult::update(GfGameSalvage *salvage, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= 1.0f && !unknown20) {
    unknown20 = true;
    int num = salvage->getTBoxNum();
    if (num - 1U < 3) {
      static const fw::VibrationID TBOX_VIBRATION[3] = {fw::VIBRATION_ID_UNKNOWN_2, fw::VIBRATION_ID_UNKNOWN_8, fw::VIBRATION_ID_UNKNOWN_9};
      fw::PadManager::playVibration(ml::PadVibrationInfo(TBOX_VIBRATION[num - 1]));
    }
  }
  if (salvage->isCameraCut01End()) {
    reqState(m_state + 1);
  }
}

// 0x710037efb0, 50 instructions: the highest RSC_ID of the treasure boxes (4, 5, 6) gives the result UI parameter 1, 2, 3 and the
// salvager points 1, 3, 6. The cases are written in ascending order: the compare order and the orr/str order of the arms then match.
void StateSalvageResultUi::enter(GfGameSalvage *salvage, ai::State *) {
  salvage->applyPartyForm();
  GfGameSalvage::RaffleRet ret;
  salvage->getRaffleResult(ret);
  context = GfMenuCallContext::create();
  GfMenuObjSalvage::ResultParam param = {0};
  u32 point = 0;
  switch (ret.unknown04) {
  case 4:
    param.unknown00 = 1;
    point = 1;
    break;
  case 5:
    param.unknown00 = 2;
    point = 3;
    break;
  case 6:
    param.unknown00 = 3;
    point = 6;
    break;
  }
  salvage->addSalvagerPoint(point);
  GfMenuObjSalvage::openResult(context, param);
  SCOM_ACHIEV_INC::addTotalCount(4, 1);
  SCOM_ACHIEV_INC::create(4, 1, 0);
}

void StateSalvageResultUi::leave(GfGameSalvage *salvage, ai::State *) {
  if (context != nullptr) {
    context->release();
    context = nullptr;
  }
  salvage->setPartyDisp(true);
  SCOM_QUEST_GIMMICK::createSalvage(gmk::getBindedGmkInst(GfGameSalvage::get()->m_GF_OBJ_HANDLE)->m_createInfo.unknown18, 0.0f);
}

void StateSalvageResultUi::update(GfGameSalvage *, const fw::UpdateInfo &) {
  if (GfManager::isDestroyNow()) {
    reqState(GfGameSalvage::STATE_UNKNOWN_20);
  }
  if (context->isTerm()) {
    reqState(m_state + 1);
  }
}

void StateSalvagePartyFormDelay::enter(GfGameSalvage *, ai::State *) { ml::DevClock::getClockNow(unknown18); }

void StateSalvagePartyFormDelay::leave(GfGameSalvage *salvage, ai::State *) {
  PlayerCamera::setOnceOff();
  salvage->destroyCameraCut01();
  salvage->destroyModel();
  salvage->createLog();
}

void StateSalvagePartyFormDelay::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown038) {
    reqState(m_state + 1);
  }
}

void StateSalvageCamWait::enter(GfGameSalvage *, ai::State *) { ml::DevClock::getClockNow(unknown18); }

void StateSalvageCamWait::leave(GfGameSalvage *, ai::State *) {}

void StateSalvageCamWait::update(GfGameSalvage *, const fw::UpdateInfo &) {
  f32 time = 0.0f;
  ml::DevClock::getTimeNow(time, unknown18);
  if (time >= unknown039) {
    reqState(m_state + 1);
  }
}

void StateSalvageFinish::enter(GfGameSalvage *, ai::State *) { ml::DevClock::getClockNow(unknown18); }

void StateSalvageFinish::leave(GfGameSalvage *, ai::State *) {
  GfGameUtil::setDispByGmkType(gmk::GMK_TYPE_SALVAGE, true);
  GfEvent::callSalvageStateChange(GfGameSalvage::STATE_UNKNOWN_20);
}

void StateSalvageFinish::update(GfGameSalvage *, const fw::UpdateInfo &) { reqState(GfGameSalvage::STATE_UNKNOWN_0); }

} // namespace gf
