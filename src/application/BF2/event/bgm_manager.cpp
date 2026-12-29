#include "event/bgm_manager.h"

#include "bdat.h"
#include "event/bgm_util.h"
#include "event/debug_manager.h"
#include "event/extend.h"
#include "event/frame_manager.h"
#include "event/skip_manager.h"
#include "framework/debug/debug_draw.h"
#include "gf/game/event/gf_event_bgm_setup.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_cond.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/singleton.h"

#include <cstring>

namespace event {

const s32 BgmManager::unknown001[7] = {15, 20, 23, 25, 23, 20, 15};

bool BgmUtil::checkFieldBgm(const char *name, mm::mtl::FixStr<64> &result) {
  if (strstr(name, "bgm/") == nullptr) {
    return false;
  }
  u8 *conditions = Bdat::getFP("RSC_BgmCondition");
  u8 *list = Bdat::getFP("RSC_BgmList");
  mm::mtl::FixStr<64> file = mm::mtl::Singleton<Extend>::getPtr()->filename(name);
  file += ".wav";
  auto isValidId = [list](const int &id) { return id >= Bdat::getIdTop(list) && Bdat::getIdTop(list) + Bdat::getIdCount(list) > id; };

  bool found = false;
  bool changed; // Only read for a matching row. Initializing it before the search adds an instruction (501 instead of 500).
  for (int i = 0; i < Bdat::getIdCount(conditions); i++) {
    int row = Bdat::getIdTop(conditions) + i;
    u32 conditionIds[4];
    int bgmIds[4] = {};
    mm::mtl::FixStr<64> files[4];
    auto readSlot = [&](int j, const char *conditionKey, const char *bgmKey) {
      conditionIds[j] = Bdat::getVal(conditions, conditionKey, row).valueU16;
      bgmIds[j] = Bdat::getVal(conditions, bgmKey, row).valueU16;
      files[j] = bgmIds[j] ? Bdat::getVal(list, "filename", bgmIds[j]).valueString : "";
    };
    readSlot(0, "ConditionA", "BgmIDA");
    readSlot(1, "ConditionB", "BgmIDB");
    readSlot(2, "ConditionC", "BgmIDC");
    readSlot(3, "ConditionD", "BgmIDD");

    if (!conditionIds[0] || !bgmIds[0] || !isValidId(bgmIds[0])) {
      continue;
    }
    for (int j = 0; j < 4; j++) {
      if (strcmp(file.c_str(), files[j].c_str()) == 0) {
        found = true;
        break;
      }
    }
    if (!found) {
      continue;
    }

    const int *selected = nullptr;
    for (int j = 0; j < 4; j++) {
      if (conditionIds[j] && bgmIds[j] && isValidId(bgmIds[j]) && gf::GfGameCond::isGameCond(conditionIds[j])) {
        selected = &bgmIds[j];
        break;
      }
    }
    changed = selected != nullptr;
    if (changed) {
      result = "bgm/";
      result += Bdat::getVal(list, "filename", *selected).valueString;
      const char *extension = strstr(result.c_str(), ".wav");
      if (extension != nullptr) {
        result.erase(extension - result.c_str(), 4);
      }
    }
    break;
  }

  if (found && changed) {
    changed = strcmp(result.c_str(), name) != 0;
  }
  return found && changed;
}

BgmManager::BgmManager() : unknown10(0), unknown14(0), unknown7c(0.0f) {}

void BgmManager::clear() {
  if (unknown10 & (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_5)) {
    gf::EventBgmSetup setup;
    // The game (0x71000aa2d0) calls FrameManager::getPtr() and loads the flag word again after the first flag test, and stores the fade last; the two
    // locals place the call (ruling 1) and the load (ruling 2) before the stores. Without both 41 instructions against 42, and with only one of them too.
    // unknown63 = false repeats the default, as the store at 0x71000aa338 does (P3).
    f32 fadeSeconds = mm::mtl::Singleton<FrameManager>::getPtr()->isPause(FrameManager::PAUSE_TYPE_UNKNOWN_17_2) ? 0.0f : 10.0f * TO_SEC;
    bool isHandOver = unknown10 & FLAG_UNKNOWN_0;
    setup.unknown4c = fadeSeconds;
    setup.unknown62 = true;
    setup.unknown63 = false;
    setup.unknown61 = isHandOver;
    gf::GfGameEvent::stopBgm(setup);
    unknown10 &= ~(FLAG_UNKNOWN_1 | FLAG_UNKNOWN_5);
  }
  unknown18 = "";
  unknown7c = 0.0f;
  unknown10 = 0;
}

// Inferred role: fills the setup of a bgm play, for BgmManager::update and BgmManager::play; original name unknown.
// Their seconds are computed before the name copy only through the helper (written out, update is 248 instructions against the game's 253).
static void unknown038(gf::EventBgmSetup &setup, const char *file, f32 volume, f32 volumeSeconds, f32 fadeSeconds, f32 startSeconds, f32 delaySeconds, f32 fadeOutSeconds, f32 overTimeSeconds,
                       bool isKeep) {
  setup.unknown00 = file;
  setup.m_playBgmVolume = volume;
  setup.unknown48 = volumeSeconds;
  setup.unknown4c = fadeSeconds;
  setup.unknown50 = startSeconds;
  setup.unknown54 = delaySeconds;
  setup.unknown58 = fadeOutSeconds;
  setup.unknown60 = isKeep;
  setup.unknown5c = overTimeSeconds;
  setup.unknown62 = true;
  setup.unknown65 = true;
  if (!isKeep) {
    setup.unknown63 = true;
    if (volume > 0.0f) {
      setup.unknown64 = true;
    }
  }
}

void BgmManager::update() {
  if (!(unknown10 & FLAG_UNKNOWN_1)) {
    return;
  }
  const FrameInfo &info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
  if (!mm::mtl::Singleton<FrameManager>::getPtr()->isPause(FrameManager::PAUSE_TYPE_UNKNOWN_17_2)) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && !gf::GfGameEvent::isPlayBgm()) {
      stop();
    }
  }
  if (unknown10 & FLAG_UNKNOWN_6) {
    if (unknown84-- < 1) {
      gf::EventBgmSetup setup;
      const char *file = unknown18.c_str()[0] == '\0' ? "" : mm::mtl::Singleton<Extend>::getPtr()->wav(unknown18.c_str());
      unknown038(setup,
                 file,
                 unknown5c,
                 unknown60 * TO_SEC,
                 unknown64 * TO_SEC,
                 __builtin_fmaxf(unknown80 + unknown68 - unknown6c, 0.0f) * TO_SEC,
                 0.0f,
                 unknown70 * TO_SEC,
                 unknown74 >= 0.0f ? unknown74 * TO_SEC : -1.0f,
                 (unknown10 & FLAG_UNKNOWN_4) != 0);
      gf::GfGameEvent::playBgm(setup);
      setFlag(FLAG_UNKNOWN_6, false);
    }
  }
  if (!(unknown10 & FLAG_UNKNOWN_3)) {
    unknown7c -= info.unknown04;
    if (unknown7c < 0.0f && (unknown10 & FLAG_UNKNOWN_1)) {
      stop();
    }
  }
  if (unknown10 & FLAG_UNKNOWN_2) {
    unknown6c -= info.unknown04;
    if (unknown6c < 0.0f) {
      setFlag(FLAG_UNKNOWN_2, false);
    }
  }
}

void BgmManager::render() {
  if (!(unknown14 & DISP_FLAG_UNKNOWN_0) || !(unknown10 & FLAG_UNKNOWN_1)) {
    return;
  }
  fw::debug::drawCompareZ(false);
  fw::debug::drawSquare2D(mm::Rect<s32>(20, 560, 350, 60), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
  fw::debug::drawLineSquare2D(mm::Rect<s32>(20, 560, 350, 60), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
  fw::debug::drawFont(25, 565, mm::Col4::white, "BGM");
  if (!(unknown10 & FLAG_UNKNOWN_2)) {
    if (mm::mtl::Singleton<FrameManager>::getPtr()->isPause(FrameManager::PAUSE_TYPE_UNKNOWN_17_2)) {
      ml::mtInit(0);
    }
    for (s32 i = 0; i < 7; i++) {
      fw::debug::drawSquare2D(mm::Rect<s32>(30 + i * 5, 610, 5, -unknown001[i] - ml::mtRand(5)), mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
    }
  }
  if (!(unknown10 & FLAG_UNKNOWN_2)) {
    fw::debug::drawFont(70, 580, "  %s", mm::mtl::Singleton<Extend>::getPtr()->filename(unknown18.c_str()));
  } else {
    fw::debug::drawFont(70, 580, "delay(%.2f)", unknown6c);
  }
  if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
    fw::debug::drawFont(70, 600, "   %d / %d", static_cast<int>(gf::GfGameEvent::getPlayBgmTime() * 30.0f), static_cast<int>(gf::GfGameEvent::getPlayBgmTotalTime() * 30.0f));
  } else {
    fw::debug::drawFont(70, 600, "   SKIP..");
  }
  fw::debug::drawSquare2D(mm::Rect<s32>(210, 600, 8, static_cast<int>(gf::GfGameEvent::getPlayBgmVolume() * -30.0f)), mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
  fw::debug::drawFont(225, 580, "vol");
  fw::debug::drawFont(200, 600, "%.2f", gf::GfGameEvent::getPlayBgmVolume());
  if (!(unknown10 & FLAG_UNKNOWN_3)) {
    fw::debug::drawFont(270, 570, "life %d", static_cast<int>(unknown7c));
  } else {
    fw::debug::drawFont(270, 570, "life ∞");
  }
  if (mm::mtl::Singleton<FrameManager>::getPtr()->isPause(FrameManager::PAUSE_TYPE_UNKNOWN_17_2)) {
    fw::debug::drawFont(270, 595, "PAUSE");
  }
  if (unknown70 > 0.0f) {
    fw::debug::drawFont(380, 630, "DELAYSTOP %.2f", unknown70);
  }
  if (unknown74 != 0.0f) {
    fw::debug::drawFont(380, 605, "OVERTIME  %.2f", unknown74);
  }
}

void BgmManager::stop() {
  if (unknown10 & FLAG_UNKNOWN_1) {
    gf::EventBgmSetup setup;
    setup.unknown00 = "";
    setup.m_playBgmVolume = 1.0f;
    setup.unknown48 = 0.0f;
    setup.unknown4c = 0.0f;
    setup.unknown50 = 0.0f;
    setup.unknown54 = 0.0f;
    setup.unknown58 = 0.0f;
    setup.unknown5c = 0.0f;
    setup.unknown60 = false;
    setup.unknown62 = true;
    setup.unknown63 = true;
    setup.unknown64 = true;
    setup.unknown65 = true;
    gf::GfGameEvent::playBgm(setup);
    setFlag(FLAG_UNKNOWN_1, false);
    setFlag(FLAG_UNKNOWN_6, false);
    setFlag(FLAG_UNKNOWN_5, true);
  }
}

void BgmManager::setHandOver(bool isHandOver) { setFlag(FLAG_UNKNOWN_0, isHandOver); }

void BgmManager::play(const char *name, f32 playFrame, f32 volume, f32 volumeFrame, f32 fadeFrame, f32 delayFrame, f32 fadeOutFrame, f32 startFrame, bool isKeep, f32 overTimeFrame) {
  mm::mtl::FixStr<64> fieldName;
  if (BgmUtil::checkFieldBgm(name, fieldName)) {
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("[ev]bgm exchange %s -> %s", name, fieldName.c_str());
    name = fieldName.c_str();
  }
  mm::mtl::FixStr<64> path;
  if (name[0] != '\0') {
    path += "/stream/";
    path += name;
  }
  gf::EventBgmSetup setup;
  unknown038(setup,
             name[0] == '\0' ? "" : mm::mtl::Singleton<Extend>::getPtr()->wav(path.c_str()),
             volume,
             volumeFrame * TO_SEC,
             fadeFrame * TO_SEC,
             startFrame * TO_SEC,
             delayFrame * TO_SEC,
             fadeOutFrame * TO_SEC,
             overTimeFrame >= 0.0f ? overTimeFrame * TO_SEC : -1.0f,
             isKeep);
  gf::GfGameEvent::playBgm(setup);
  unknown18 = path.c_str();
  unknown5c = volume;
  unknown60 = volumeFrame;
  unknown64 = fadeFrame;
  unknown68 = startFrame;
  unknown6c = delayFrame;
  unknown70 = fadeOutFrame;
  unknown74 = overTimeFrame >= 0.0f ? overTimeFrame : -1.0f;
  unknown7c = playFrame;
  m_startedTotalFrame = mm::mtl::Singleton<FrameManager>::getPtr()->getTotalFrame();
  setFlag(FLAG_UNKNOWN_1, true);
  setFlag(FLAG_UNKNOWN_3, playFrame <= 0.0f);
  setFlag(FLAG_UNKNOWN_2, delayFrame > 0.0f);
  setFlag(FLAG_UNKNOWN_4, isKeep);
  setFlag(FLAG_UNKNOWN_6, false);
}

void BgmManager::playDefaultBgm(f32 fadeFrame) {
  if (fadeFrame >= 0.0f) {
    gf::EventBgmSetup setup;
    setup.unknown00 = "";
    setup.m_playBgmVolume = 1.0f;
    setup.unknown48 = 0.0f;
    setup.unknown4c = fadeFrame * TO_SEC;
    setup.unknown50 = 0.0f;
    setup.unknown54 = 0.0f;
    setup.unknown58 = 0.0f;
    setup.unknown60 = true;
    setup.unknown62 = true;
    setup.unknown65 = true;
    setup.unknown5c = 0.0f;
    gf::GfGameEvent::playBgm(setup);
  }
  gf::EventBgmSetup setup;
  setup.unknown00 = "";
  setup.m_playBgmVolume = 1.0f;
  setup.unknown48 = 0.0f;
  setup.unknown4c = 0.0f;
  setup.unknown50 = 0.0f;
  setup.unknown54 = 0.0f;
  setup.unknown58 = 0.0f;
  setup.unknown5c = 0.0f;
  setup.unknown60 = false;
  setup.unknown62 = true;
  setup.unknown63 = true;
  setup.unknown64 = true;
  setup.unknown65 = true;
  gf::GfGameEvent::playBgm(setup);
  unknown10 |= FLAG_UNKNOWN_5;
}

void BgmManager::changeVolume(f32 volume, f32 frame) {
  if ((unknown10 & FLAG_UNKNOWN_1) == 0) {
    return;
  }
  mm::clampRef(volume, 0.0f, 1.0f);
  unknown5c = volume;
  gf::EventBgmSetup setup;
  setup.unknown48 = frame * TO_SEC;
  setup.m_playBgmVolume = volume;
  gf::GfGameEvent::changeVolume(setup);
}

void BgmManager::setSyncFrame(f32 frame) {
  if (unknown10 & FLAG_UNKNOWN_1) {
    frame = __builtin_fmaxf(frame, 0.0f);
    if (frame < gf::GfGameEvent::getPlayBgmTotalTime() * TO_FR) {
      mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("bgm play offset %.1f", __builtin_fmaxf(frame + unknown68 - unknown6c, 0.0f));
      gf::EventBgmSetup setup;
      setup.unknown00 = "";
      setup.m_playBgmVolume = 1.0f;
      setup.unknown48 = 0.0f;
      setup.unknown4c = 0.0f;
      setup.unknown50 = 0.0f;
      setup.unknown54 = 0.0f;
      setup.unknown58 = 0.0f;
      setup.unknown5c = 0.0f;
      setup.unknown60 = false;
      setup.unknown62 = true;
      setup.unknown63 = true;
      setup.unknown64 = true;
      setup.unknown65 = true;
      gf::GfGameEvent::playBgm(setup);
      unknown10 |= FLAG_UNKNOWN_6;
      unknown80 = frame;
      unknown84 = 1;
    } else {
      stop();
    }
  }
}

f32 BgmManager::getStartedTotalFrame() const { return m_startedTotalFrame; }

void BgmManager::cancelOverTime() const {
  if ((unknown10 & FLAG_UNKNOWN_1) != 0 && unknown74 != 0.0f) {
    gf::GfGameEvent::cancelOverTime();
  }
}

void BgmManager::setDisp(bool isDisp) {
  if (isDisp) {
    unknown14 |= DISP_FLAG_UNKNOWN_0;
  } else {
    unknown14 &= ~DISP_FLAG_UNKNOWN_0;
  }
}

bool BgmManager::isDisp() const { return (unknown14 & DISP_FLAG_UNKNOWN_0) != 0; }

void BgmManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  // Two cases with their own clear(): the game has a 16 entry jump table (0x71000ab518), which needs four clusters (grouped labels make three and give a compare
  // chain, 59 instructions against 60); the inlined bodies are merged by the branch folder.
  case MSG_TYPE_UNKNOWN_1:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_2:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  case MSG_TYPE_UNKNOWN_16:
    render();
    break;
  default:
    break;
  }
}

} // namespace event
