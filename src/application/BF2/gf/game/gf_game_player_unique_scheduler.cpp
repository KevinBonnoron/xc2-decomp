#include "gf/game/gf_game_player_unique_scheduler.h"

#include <algorithm>

#include "fw/fw_param_manager.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/param/unique_motion/gf_param_unique_motion.h"
#include "ml/rand.h"

namespace gf {

void GfGamePlayerUniqueScheduler::build(const GfSetupParam &) {
  GfGamePlayerUniqueScheduler *scheduler = new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGamePlayerUniqueScheduler();
  scheduler->setup();
}

void GfGamePlayerUniqueScheduler::setup() {
  GfEvent::addEventCallback(this);
  unknown1d0 = fw::ParamManager::get()->unknown408[12];
}

void GfGamePlayerUniqueScheduler::destroy() {
  GfGamePlayerUniqueScheduler *scheduler = get();
  scheduler->cleanup();
  delete scheduler;
}

void GfGamePlayerUniqueScheduler::cleanup() { GfEvent::removeEventCallback(this); }

void GfGamePlayerUniqueScheduler::update(const fw::UpdateInfo &info) {
  GfGamePlayerUniqueScheduler *scheduler = get();
  if (scheduler == nullptr || GfGameManager::isBattle()) {
    return;
  }

  scheduler->executeRequest(info);
  scheduler->judge(info);
}

void GfGamePlayerUniqueScheduler::executeRequest(const fw::UpdateInfo &info) {
  for (u32 index = 0; index < UNIT_UNKNOWN_6; index++) {
    unknown001 &unit = unknown30[index];
    if (unit.unknown0c != UNIT_STATE_UNKNOWN_3) {
      continue;
    }

    unit.unknown14 -= info.unknown04;
    if (unit.unknown14 < 0.0f) {
      MsgPcFieldSetUniqueMotion message(unit.unknown10 < MOTION_UNKNOWN_3 ? unit.unknown10 : 0);
      GfObj *obj = GfObjUtil::getObj(unit.unknown00);
      if (obj != nullptr) {
        sendMessage(obj, message);
      }

      unit.unknown0c = UNIT_STATE_UNKNOWN_1;
    }
  }
}

// Inferred role: asks a ready character whether it can play a unique motion; original name unknown.
inline void GfGamePlayerUniqueScheduler::unknown005(unknown001 &unit) {
  if (unit.unknown0c == UNIT_STATE_UNKNOWN_1) {
    MsgPcFieldTestEnableUniqueMotion message;
    GfObj *obj = GfObjUtil::getObj(unit.unknown00);
    if (obj != nullptr) {
      sendMessage(obj, message);
      if (message.unknown08) {
        unit.unknown0c = UNIT_STATE_UNKNOWN_2;
      }
    }
  }
}

void GfGamePlayerUniqueScheduler::judge(const fw::UpdateInfo &info) {
  const UniqueMotionParam *param = getParam();
  unknown28 += info.unknown04;
  if (!(unknown28 > param->interval)) {
    return;
  }
  for (unknown001 &unit : unknown30) {
    unknown005(unit);
  }
  if (ml::mtRandf1() * 100.0f < param->presetProbablity) {
    GfBdatUniqueMotion::PresetKey key(unknown30[0].unknown0c == UNIT_STATE_UNKNOWN_2 ? unknown30[0].unknown08 : 0,
                                      unknown30[1].unknown0c == UNIT_STATE_UNKNOWN_2 ? unknown30[1].unknown08 : 0,
                                      unknown30[2].unknown0c == UNIT_STATE_UNKNOWN_2 ? unknown30[2].unknown08 : 0,
                                      unknown30[3].unknown0c == UNIT_STATE_UNKNOWN_2 ? unknown30[3].unknown08 : 0,
                                      unknown30[4].unknown0c == UNIT_STATE_UNKNOWN_2 ? unknown30[4].unknown08 : 0,
                                      unknown30[5].unknown0c == UNIT_STATE_UNKNOWN_2 ? unknown30[5].unknown08 : 0);
    std::sort(key.ids, key.ids + UNIT_UNKNOWN_6);
    if (!unknownc0.empty()) {
      int total = 0;
      for (const GfBdatUniqueMotion::PresetInfo *preset : unknownc0) {
        if (preset->m_presetKey.isContain(key)) {
          total += preset->unknown00;
        }
      }
      if (total > 0) {
        int roll = ml::mtRand(1, total);
        const GfBdatUniqueMotion::PresetInfo *selected = nullptr;
        for (const GfBdatUniqueMotion::PresetInfo *preset : unknownc0) {
          roll -= preset->unknown00;
          if (roll <= 0) {
            selected = preset;
            break;
          }
        }
        if (selected != nullptr) {
          for (u32 chara = 0; chara < UNIT_UNKNOWN_6; chara++) {
            u16 id = selected->unknown04[chara].unknown00;
            if (id == 0) {
              continue;
            }
            for (unknown001 &unit : unknown30) {
              if (unit.unknown08 == id) {
                unit.unknown0c = UNIT_STATE_UNKNOWN_3;
                unit.unknown10 = selected->unknown04[chara].unknown02;
                unit.unknown14 = selected->unknown04[chara].unknown04;
                break;
              }
            }
          }
        }
      }
    }
  }
  for (u32 index = 0; index < UNIT_UNKNOWN_6; index++) {
    unknown001 &unit = unknown30[index];
    if (unit.unknown0c == UNIT_STATE_UNKNOWN_2) {
      const GfBdatUniqueMotion::CharaInfo *chara = GfBdatUniqueMotion::getCharaInfo(unit.unknown08);
      if (chara != nullptr && static_cast<u32>(ml::mtRand(1, 100)) <= chara->unknown02) {
        u32 total = 0;
        for (u16 frequency : chara->unknown0c) {
          total += frequency;
        }
        int roll = ml::mtRand(1, total > 1 ? total : 1);
        u32 motion = 0;
        for (u32 i = 0; i < 3; i++) {
          roll -= chara->unknown0c[i];
          if (roll <= 0) {
            motion = i;
            break;
          }
        }
        unit.unknown0c = UNIT_STATE_UNKNOWN_3;
        unit.unknown10 = motion;
        f32 minimum = chara->unknown04;
        f32 maximum = chara->unknown08;
        unit.unknown14 = minimum + (maximum - minimum) * ml::mtRandf1();
      }
      if (unit.unknown0c == UNIT_STATE_UNKNOWN_2) {
        unit.unknown0c = UNIT_STATE_UNKNOWN_1;
      }
    }
  }
  unknown28 = 0.0f;
}

GfGamePlayerUniqueScheduler::GfGamePlayerUniqueScheduler() : unknown28(0.0f) {}

GfGamePlayerUniqueScheduler::~GfGamePlayerUniqueScheduler() {}

const UniqueMotionParam *GfGamePlayerUniqueScheduler::getParam() const {
  const fw::ParamList *list = unknown1d0.operator->();
  if (list->unknown0c == 0 || list->unknown10 == nullptr) {
    return nullptr;
  }

  return static_cast<const UniqueMotionParam *>(list->unknown10[0].param);
}

void GfGamePlayerUniqueScheduler::gevBattleStart() {
  unknown28 = 0.0f;
  for (u32 index = 0; index < UNIT_UNKNOWN_6; index++) {
    unknown30[index].unknown0c = UNIT_STATE_UNKNOWN_1;
  }
}

// Inferred role: sets the unit of a party member from its handle; original name unknown.
static void unknown002(GfGamePlayerUniqueScheduler::unknown001 &unit, GF_OBJ_HANDLE *handle) {
  unit.unknown00 = handle;
  if (handle != unknown020) {
    unit.unknown08 = GfObjUtil::getObjSetup(handle)->unknown10;
    unit.unknown0c = GfGamePlayerUniqueScheduler::UNIT_STATE_UNKNOWN_1;
  } else {
    unit.unknown08 = 0;
    unit.unknown0c = GfGamePlayerUniqueScheduler::UNIT_STATE_UNKNOWN_0;
  }
}

void GfGamePlayerUniqueScheduler::gevPartyMemberOK(bool isOK) {
  if (isOK) {
    for (u32 partyId = 0; partyId < 3; partyId++) {
      unknown002(unknown30[partyId * 2], GfGameParty::getHandleDriver(partyId));
      unknown002(unknown30[partyId * 2 + 1], GfGameParty::getHandleBlade(partyId, -1));
    }
    rebuildPreset();
  }
}

void GfGamePlayerUniqueScheduler::onReload() {
  GfGamePlayerUniqueScheduler *scheduler = get();
  if (scheduler != nullptr) {
    scheduler->rebuildPreset();
  }
}

void GfGamePlayerUniqueScheduler::rebuildPreset() {
  unknownc0.clear();
  GfBdatUniqueMotion::PresetKey key(unknown30[0].unknown08, unknown30[1].unknown08, unknown30[2].unknown08, unknown30[3].unknown08, unknown30[4].unknown08, unknown30[5].unknown08);
  std::sort(key.ids, key.ids + UNIT_UNKNOWN_6);
  GfBdatUniqueMotion::queryPreset(&unknownc0, key);
}

} // namespace gf
