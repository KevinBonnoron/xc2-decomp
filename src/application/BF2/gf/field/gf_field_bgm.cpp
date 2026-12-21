#include "gf/field/gf_field_bgm.h"

#include <string.h>

#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_bgm.h"
#include "gf/data/gf_bdat_maplist.h"
#include "gf/event/gf_event.h"
#include "gf/game/event/gf_evt_bgm.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_scene.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/gf_pause.h"
#include "gf/util/gf_util.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/delegate.h" // IWYU pragma: keep

namespace fw {
enum SoundCategory : int;
} // namespace fw

namespace gf {

class BgmEvent; // IWYU pragma: keep

BGMCOND::BGMCOND() : unknown00(0), unknown0c(0), unknown10(0), unknown11(0), unknown58(0) {}

void BGMCOND::clear() {
  if (!unknown14.empty()) {
    unknown14 = "";
  }
  if (m_soundHandle.isValid()) {
    m_soundHandle.clear();
  }
  unknown00 = 0;
  unknown10 = 0;
  unknown11 = 0;
  unknown0c = 0;
}

void BGMCOND::copyPlayInfo(const BGMCOND &src) {
  unknown11 = src.unknown11;
  unknown0c = src.unknown0c;
  unknown10 = src.unknown10;
  m_soundHandle = src.m_soundHandle;
  unknown14 = src.unknown14;
  unknown00 = src.unknown00;
}

bool BGMCOND::isInvalidBgm() const { return !m_soundHandle.isValid(); }

bool BGMCOND::isInvalidPlay() const { return !m_soundHandle.isValid() && unknown11 == 0; }

bool BGMCOND::isSilentPlay() const { return strcmp(unknown14.c_str(), "SilentBgm") == 0; }

namespace _gffsn {
bool s_bStopBGM;
// s_szStreamPath and s_szBgmPath keep the names of the game's symbols gf::_gffsn::s_szStreamPath and gf::_gffsn::s_szBgmPath.
const char *s_szStreamPath = "/stream/";
const char *s_szBgmPath = "/bgm/";

// Inferred role: bgm condition ids of the field bgm; original name unknown.
static const u16 unknown001[] = {2, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 45, 46, 47, 48};

bool isFieldBgmList(u32 id) {
  for (u32 i = 0; i < sizeof(unknown001) / sizeof(unknown001[0]); i++) {
    if (unknown001[i] == id) {
      return true;
    }
  }
  return false;
}

f32 bgmvolControlFade(const fw::UpdateInfo &info, f32 time, bool isFadeOut) {
  if (time < 1e-6f) {
    if (isFadeOut) {
      return -1.0f;
    }
    return 1.0f;
  }
  if (isFadeOut) {
    return -(info.unknown04 / time);
  }
  return info.unknown04 / time;
}

f32 bgmvolControlMulti(f32 volume, bool isEnable) {
  if (!isEnable) {
    volume = 1.0f;
  }
  return volume;
}

f32 bgmvolMultiWeather(f32, f32, f32 volume) { return bgmvolControlMulti(volume, GfGameManager::isWeatherSE()); }

f32 bgmvolMultiMenuPause(f32, f32, f32 volume) { return bgmvolControlMulti(volume, GfPause::isPause(4) && GfGameManager::isFullScreenMenu()); }

f32 bgmvolMultiTalkPause(f32, f32, f32 volume) { return bgmvolControlMulti(volume, GfPause::isPause(4) && GfGameManager::isTalking()); }

f32 bgmvolFadeDeadSequence(ExecFadeParam &param) {
  bool isFadeOut = param.m_bgmTrack->m_fieldBgm->unknowna9;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeGimmick(ExecFadeParam &param) {
  bool isFadeOut = param.m_bgmTrack->m_fieldBgm->m_rscGimmickBgmID != 0;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolAdvertize(ExecFadeParam &param) {
  const fw::UpdateInfo &info = *param.unknown08;
  f32 time = GfManager::isExecModeAdvertize() ? param.unknown10->unknown20 : param.unknown10->unknown24;
  return bgmvolControlFade(info, time, GfManager::isExecModeAdvertize());
}

f32 bgmvolStop(ExecFadeParam &param) { return bgmvolControlFade(*param.unknown08, s_bStopBGM ? param.unknown10->unknown20 : param.unknown10->unknown24, s_bStopBGM); }

f32 bgmvolBattleBoss(ExecFadeParam &param) {
  bool isFadeOut = param.m_bgmTrack->m_fieldBgm->m_rscBossBattleBgmID != 0 || GfGameManager::isForceBossBattleBgm();
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolNotBattleBoss(ExecFadeParam &param) {
  bool isFadeOut = !(param.m_bgmTrack->m_fieldBgm->m_rscBossBattleBgmID != 0 || GfGameManager::isForceBossBattleBgm());
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeBattle(ExecFadeParam &param) {
  bool isFadeOut = GfGameManager::isBattle() || GfGameManager::isForceBossBattleBgm();
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeNotBattle(ExecFadeParam &param) {
  bool isFadeOut = !(GfGameManager::isBattle() || GfGameManager::isForceBossBattleBgm());
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeField(ExecFadeParam &param) {
  bool isFadeOut = !(GfGameManager::isBattle() || GfGameManager::isForceBossBattleBgm());
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeLeaveGame(ExecFadeParam &param) {
  bool isFadeOut = GfGameManager::isLeaveGameForDebug();
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeEnableEventBgm(ExecFadeParam &param) {
  bool isFadeOut = GfEvtBgm::get()->isEnableEventBgm() || GfGameManager::isForceEventBgm();
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeDisableEventBgm(ExecFadeParam &param) {
  bool isFadeOut = !(GfEvtBgm::get()->isEnableEventBgm() || GfGameManager::isForceEventBgm());
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeBattleEvent(ExecFadeParam &param) {
  bool isFadeOut = GfGameScene::get()->unknown648;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeNotBattleEvent(ExecFadeParam &param) {
  bool isFadeOut = GfGameScene::get()->unknown648;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolFadeEvent(ExecFadeParam &param) {
  bool isFadeOut = GfGameManager::isInnerState(GF_STATE_UNKNOWN_20) || GfGameManager::isForceEventBgm();
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolIsBattleDead(ExecFadeParam &param) {
  bool isFadeOut = GfGameManager::getDeadType() == 1;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolMapMatch(ExecFadeParam &param) {
  u32 map = GfGameManager::getMapID();
  u32 bgmCond = 0;
  if (map != 0) {
    bgmCond = GfBdatMaplist::get()->getMaplistbgm_cndID(map);
  }
  bool isFadeOut = bgmCond != param.m_bgmTrack->m_bgmCondID;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolGimmickMatch(ExecFadeParam &param) {
  bool isFadeOut = param.m_bgmTrack->m_fieldBgm->m_rscGimmickBgmID != param.m_bgmTrack->m_bgmCondID;
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolCondition(ExecFadeParam &param) {
  bool isFadeOut = !GfGameCond::isGameCond(param.m_bgmTrack->getBgmConditionConditionID(param.m_bgmTrack->m_bgmCondID, param.m_BGMCOND->unknown58));
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}

f32 bgmvolBossCondition(ExecFadeParam &param) {
  bool isFadeOut = !(GfGameCond::isGameCond(param.m_bgmTrack->getBgmConditionConditionID(param.m_bgmTrack->m_bgmCondID, param.m_BGMCOND->unknown58)) || GfGameManager::isForceBossBattleBgm());
  return bgmvolControlFade(*param.unknown08, isFadeOut ? param.unknown10->unknown20 : param.unknown10->unknown24, isFadeOut);
}
} // namespace _gffsn

// The singleton pointer is read once before the loop and kept across the calls (ldr x22, [x8] at 0x71002cfaf8, 0x71002d5108); written as GfBdatBgm::get()-> in the loop it is reloaded and
// the function has 78 instructions against the game's 79. The loop is the first of a function of its own, so its cleanup destinations are the game's (continue 4, loop end 2, return 1).
u32 BgmTrack::getBgmConditionConditionID(u32 id, u32 index) const {
  const GfBdatBgm *bdat = GfBdatBgm::get();
  u32 count = 0;
  for (u32 i = 0; i < 4; i++) {
    u32 condition = bdat->getBgmConditionCondition(id, i);
    if (condition == 0) {
      continue;
    }
    if (count == index) {
      return condition;
    }
    count++;
  }
  return 0;
}

u32 BgmTrack::getBgmConditionBgmID(u32 id, u32 index) const {
  const GfBdatBgm *bdat = GfBdatBgm::get();
  u32 count = 0;
  for (u32 i = 0; i < 4; i++) {
    u32 bgmId = bdat->getBgmConditionBgmID(id, i);
    if (bgmId == 0) {
      continue;
    }
    if (count == index) {
      return bgmId;
    }
    count++;
  }
  return 0;
}

u32 BgmTrack::getBgmCondID() const { return m_bgmCondID; }

void BgmTrack::destroy() {
  stopBGM(2.0f);
  unknown610 = 1.0f;
  unknown614 = 1.0f;
  unknown618 = 1.0f;
  m_categoryApply = CATEGORY_BGM;
}

void BgmTrack::setPause(bool pause) {
  m_pause = pause;
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    for (u32 i = 0; i < 4; i++) {
      if (unknown08[i].m_soundHandle.isValid()) {
        sound->setPause(unknown08[i].m_soundHandle, pause, 0.0f);
      }
    }
  }
}

// Its own loop: through unknown003 the two inlined copies of GfFieldBgm::getCurrentPlayBgmTrack do not match.
f32 BgmTrack::getVolume() const {
  for (const BGMCOND &cond : unknown08) {
    if (cond.m_soundHandle.isValid()) {
      return cond.unknown00;
    }
  }
  return 0.0f;
}

void BgmTrack::play(u32 bgmCondID) {
  if (m_bgmCondID != 0) {
    u32 i = 0;
    while (i < 4 && unknown08[i].unknown00 <= 0.0f) {
      i++;
    }
    if (i < 4) {
      return;
    }
    stopBGM(0.0f);
  }
  m_bgmCondID = bgmCondID;
}

void BgmTrack::stopBGM(f32 fadeTime) {
  for (u32 i = 0; i < 4; i++) {
    GfSound *sound = GfSound::get();
    if (sound != nullptr && unknown08[i].m_soundHandle.isValid()) {
      sound->stopBgm(unknown08[i].m_soundHandle, fadeTime);
    }
    unknown08[i].clear();
  }
  unknown614 = 0.0f;
  unknown618 = 1.0f;
  if (!unknown60e) {
    m_bgmCondID = 0;
  }
  unknown08[0].unknown14 = "";
}

void BgmTrack::destroyFader() {
  unknown178.clear();
  unknown3c0.clear();
}

void BgmTrack::play(const char *name) { unknown08[0].unknown14 = name; }

bool BgmTrack::isPlaying() const {
  for (u32 i = 0; i < 4; i++) {
    if (!unknown08[i].unknown14.empty() || unknown08[i].m_soundHandle.isValid()) {
      return true;
    }
  }
  return false;
}

const char *BgmTrack::getPlayingBgmFileName() const { return unknown08[0].unknown14.c_str(); }

void BgmTrack::setCategoryApply(u8 category) {
  m_categoryApply = category;
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    for (u32 i = 0; i < 4; i++) {
      if (unknown08[i].m_soundHandle.isValid()) {
        sound->setCategory(unknown08[i].m_soundHandle, static_cast<fw::SoundCategory>(category));
      }
    }
  }
}

void BgmTrack::playWithFadeout(u32 bgmCondID) {
  if (m_bgmCondID != 0) {
    stopBGM(4.0f);
  }
  m_bgmCondID = bgmCondID;
}

void BgmTrack::setPlayingBgmFileName(const char *name) { unknown08[0].unknown14 = name; }

f32 BgmTrack::getPlayTime() const {
  f32 result = 0.0f;
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    const SoundHandle *handle = unknown004();
    if (handle != nullptr) {
      f32 time;
      if (sound->getPlayTime(*handle, time)) {
        result = time;
      }
    }
  }
  return result;
}

f32 BgmTrack::getTotalTime() const {
  f32 result = 0.0f;
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    const SoundHandle *handle = unknown004();
    if (handle != nullptr) {
      f32 time;
      if (sound->getTotalTime(*handle, time)) {
        result = time;
      }
    }
  }
  return result;
}

bool BgmTrack::isLoop() const {
  GfSound *sound = GfSound::get();
  if (sound == nullptr) {
    return false;
  }
  const SoundHandle *handle = unknown004();
  if (handle == nullptr) {
    return false;
  }
  return sound->isLoop(*handle);
}

bool BgmTrack::isEnablePlayBgmData(const BGMCOND &cond) const {
  if (!cond.unknown14.empty()) {
    return true;
  }
  if (m_bgmCondID != 0 && getBgmConditionBgmID(m_bgmCondID, cond.unknown58) != 0) {
    return true;
  }
  return false;
}

void BgmTrack::streamVolume(const BGMCOND &cond) {
  unknown614 = cond.unknown00 * unknown610 * unknown618;
  if (unknown614 < 0.0f) {
    unknown614 = 0.0f;
  } else if (unknown614 > 1.0f) {
    unknown614 = 1.0f;
  }
  if (cond.m_soundHandle.isValid() && GfSound::get() != nullptr) {
    GfSound::get()->setVolume(cond.m_soundHandle, unknown614, 0.0f);
  }
}

bool BgmTrack::streamIsPlay(const BGMCOND &cond) const {
  GfSound *sound = nullptr;
  if (cond.m_soundHandle.isValid() && (sound = GfSound::get()) != nullptr) {
    return sound->isPlaying(cond.m_soundHandle) || sound->isPreparing(cond.m_soundHandle);
  }
  return false;
}

void BgmTrack::stopCondBGM(f32 fadeTime, BGMCOND &cond) {
  GfSound *sound = GfSound::get();
  if (sound != nullptr && cond.m_soundHandle.isValid()) {
    sound->stopBgm(cond.m_soundHandle, fadeTime);
  }
  cond.clear();
}

void BgmTrack::addVolumeFade(f32 (*function)(ExecFadeParam &), f32 fadeOutTime, f32 fadeInTime, bool flag) {
  unknown001 entry;
  entry.unknown00.bind(function);
  entry.unknown20 = fadeOutTime;
  entry.unknown24 = fadeInTime;
  entry.unknown28 = flag;
  unknown178.push_back(entry);
}

void BgmTrack::addVolumeMulti(f32 (*function)(f32, f32, f32), f32 arg0, f32 arg1, f32 arg2) {
  unknown002 entry;
  entry.unknown00.bind(function);
  entry.unknown20 = arg0;
  entry.unknown24 = arg1;
  entry.unknown28 = arg2;
  unknown3c0.push_back(entry);
}

void BgmTrack::calcMultiplyVolume(const fw::UpdateInfo &info) {
  f32 volume = 1.0f;
  f32 fadeOutTime = 5.0f;
  f32 fadeInTime = 5.0f;
  for (const unknown002 &entry : unknown3c0) {
    volume *= entry.unknown00(entry.unknown20, entry.unknown24, entry.unknown28);
    if (fadeOutTime > entry.unknown20) {
      fadeOutTime = entry.unknown20;
    }
    if (fadeInTime > entry.unknown24) {
      fadeInTime = entry.unknown24;
    }
  }
  if (volume < unknown610) {
    unknown610 -= info.unknown04 / fadeOutTime;
    mm::clampRef(unknown610, volume, 1.0f);
  } else if (volume > unknown610) {
    unknown610 += info.unknown04 / fadeInTime;
    mm::clampRef(unknown610, 0.0f, volume);
  }
}

bool BgmTrack::getPlayVolume(f32 &volume, const fw::UpdateInfo &info, const BGMCOND &cond, bool isFadeOut) {
  ExecFadeParam param;
  param.m_BGMCOND = &cond;
  param.m_bgmTrack = this;
  param.unknown08 = &info;
  volume = cond.unknown00;
  f32 minVolume = 0.0f;
  bool flag = false;
  for (const unknown001 &entry : unknown178) {
    param.unknown10 = &entry;
    f32 fade = entry.unknown00(param);
    if (isFadeOut && fade > 0.0f) {
      fade = -fade;
    }
    if (minVolume > fade) {
      flag = entry.unknown28;
      minVolume = fade;
    }
  }
  if (minVolume < 0.0f) {
    volume += minVolume;
    mm::clampRef(volume, 0.0f, 1.0f);
    return flag || isFadeOut;
  }
  f32 maxVolume = 0.0f;
  for (const unknown001 &entry : unknown178) {
    param.unknown10 = &entry;
    f32 fade = entry.unknown00(param);
    if (maxVolume < fade) {
      maxVolume = fade;
    }
  }
  if (maxVolume > 0.0f) {
    volume += maxVolume;
    mm::clampRef(volume, 0.0f, 1.0f);
  }
  return false;
}

void BgmTrack::copyPlayParam(BgmTrack *src) {
  m_bgmCondID = src->m_bgmCondID;
  unknown614 = src->unknown614;
  unknown610 = src->unknown610;
  unknown08 = src->unknown08;
  unknown629 = true;
  if (!unknown08[0].m_soundHandle.isValid() && unknown08[1].m_soundHandle.isValid()) {
    unknown08[0].copyPlayInfo(unknown08[1]);
    unknown08[1].clear();
  }
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    for (BGMCOND *cond = src->unknown08.begin(); cond != src->unknown08.end(); cond++) {
      if (cond->m_soundHandle.isValid()) {
        sound->setCategory(cond->m_soundHandle, static_cast<fw::SoundCategory>(m_categoryApply));
      }
    }
  }
  src->m_bgmCondID = 0;
  src->unknown610 = 0.0f;
  src->unknown614 = 0.0f;
  for (BGMCOND *cond = src->unknown08.begin(); cond != src->unknown08.end(); cond++) {
    cond->clear();
  }
}

void BgmTrack::copyPlayParam(BgmTrack *src, const BgmFileInfo &info) {
  m_bgmCondID = info.unknown00;
  unknown614 = src->unknown614;
  unknown610 = src->unknown610;
  unknown60d = true;
  for (u32 i = 0; i < 4; i++) {
    unknown08[i].clear();
  }
  SoundHandle handle;
  f32 volume = 0.0f;
  for (BGMCOND *cond = src->unknown08.begin(); cond != src->unknown08.end(); cond++) {
    if (cond->m_soundHandle.isValid()) {
      handle = cond->m_soundHandle;
      volume = cond->unknown00;
      cond->m_soundHandle.clear();
      break;
    }
  }
  if (handle.isValid()) {
    unknown08[info.unknown08].unknown0c = info.unknown04;
    unknown08[info.unknown08].m_soundHandle = handle;
    unknown08[info.unknown08].unknown00 = volume;
  }
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    for (BGMCOND *cond = src->unknown08.begin(); cond != src->unknown08.end(); cond++) {
      if (cond->m_soundHandle.isValid()) {
        sound->setCategory(cond->m_soundHandle, static_cast<fw::SoundCategory>(m_categoryApply));
      }
    }
  }
  src->m_bgmCondID = 0;
  src->unknown610 = 0.0f;
  src->unknown614 = 0.0f;
  for (BGMCOND *cond = src->unknown08.begin(); cond != src->unknown08.end(); cond++) {
    cond->clear();
  }
}

bool BgmTrack::makeBgmFile(mm::mtl::FixStr<64> &name, u32 &bgmID, u32 bgmCondID, u32 index) const {
  if (bgmCondID != 0) {
    bgmID = getBgmConditionBgmID(bgmCondID, index);
    if (bgmID != 0) {
      const char *file = GfBdatBgm::get()->getBgmListfilename(bgmID);
      if (util::getFilePtrFromPath(file) == file) {
        name.format("%s%s%s", _gffsn::s_szStreamPath, _gffsn::s_szBgmPath, file);
      } else {
        name.format("%s%s", _gffsn::s_szStreamPath, file);
      }
      return true;
    }
  }
  return false;
}

bool BgmTrack::makePlayFileName(mm::mtl::FixStr<64> &name) const {
  for (const BGMCOND *cond = unknown08.begin(); cond != unknown08.end(); cond++) {
    u32 bgmID;
    if (!cond->unknown14.empty()) {
      name = cond->unknown14.c_str();
      return true;
    }
    if (cond->m_soundHandle.isValid()) {
      // makeBgmFile is inlined (the game calls getBgmConditionBgmID directly, 0x71002d2c9c; its this is never read, ruling 6). The game tests the
      // name again after the lookup (0x71002d2ca8), on the path of a valid handle only.
      if (makeBgmFile(name, bgmID, m_bgmCondID, cond->unknown58)) {
        return true;
      }
      if (!cond->unknown14.empty()) {
        name = cond->unknown14.c_str();
        return true;
      }
    }
  }
  return false;
}

void BgmTrack::streamPlay(BGMCOND &cond) {
  GfSound *sound = GfSound::get();
  if (sound == nullptr || cond.unknown10) {
    return;
  }
  if (cond.unknown14.empty()) {
    mm::mtl::FixStr<64> name;
    u32 bgmID;
    if (makeBgmFile(name, bgmID, m_bgmCondID, cond.unknown58)) {
      for (BGMCOND &other : unknown08) {
        if (cond.unknown58 != other.unknown58 && bgmID == other.unknown0c && other.m_soundHandle.isValid()) {
          cond.copyPlayInfo(other);
          other.clear();
        }
      }
      if (!cond.m_soundHandle.isValid()) {
        cond.m_soundHandle = sound->playBgm(name.c_str(), getVolume(), false, -1, static_cast<fw::SoundCategory>(m_categoryApply));
        if (cond.m_soundHandle.isValid()) {
          cond.unknown0c = bgmID;
        }
      }
    }
  } else if (!cond.isSilentPlay()) {
    cond.m_soundHandle = sound->playBgm(cond.unknown14.c_str(), getVolume(), false, -1, static_cast<fw::SoundCategory>(m_categoryApply));
    if (cond.m_soundHandle.isValid() && unknown61c > 0.0f) {
      sound->setPlayTime(cond.m_soundHandle, unknown61c);
    }
    if (cond.isSilentPlay()) {
      cond.unknown11 = 1;
    }
  }
  if (cond.isInvalidPlay() && !cond.isSilentPlay()) {
    cond.unknown10 = 1;
    cond.unknown00 = 0.0f;
  }
}

void BgmTrack::update(const fw::UpdateInfo &info) {
  calcMultiplyVolume(info);
  bool isPlay = false;
  for (u32 i = 0; i < 4; i++) {
    BGMCOND &cond = unknown08[i];
    f32 volume;
    bool isFadeEnd = getPlayVolume(volume, info, cond, isPlay);
    if (cond.m_soundHandle.isValid()) {
      if (streamIsPlay(cond)) {
        if (volume > 0.0f && volume >= cond.unknown00) {
          isPlay = true;
        }
        cond.unknown00 = volume;
        if (isFadeEnd && volume <= 0.0f) {
          stopCondBGM(0.0f, cond);
        } else {
          streamVolume(cond);
        }
      } else {
        cond.clear();
      }
    } else {
      if (volume > 0.0f && !isPlay && !isFadeEnd) {
        if (isEnablePlayBgmData(cond)) {
          streamPlay(cond);
          if (!cond.isInvalidPlay()) {
            if (unknown60c) {
              volume = 1.0f;
            }
            if (cond.unknown00 < volume) {
              cond.unknown00 = volume;
            }
            streamVolume(cond);
            isPlay = true;
          } else {
            isPlay = cond.isSilentPlay();
          }
        } else {
          isPlay = false;
        }
      }
    }
  }
  unknown60d = isPlay;
}

BgmTrack::BgmTrack(GfFieldBgm *owner, bool unknown)
    : m_bgmCondID(0), unknown60c(unknown), unknown60e(false), unknown610(1.0f), unknown614(1.0f), unknown618(1.0f), unknown61c(0.0f), m_fieldBgm(owner), unknown629(false),
      m_categoryApply(CATEGORY_BGM) {
  BGMCOND cond;
  unknown08.assign(cond);
  for (u32 i = 0; i < 4; i++) {
    unknown08[i].unknown58 = i;
  }
}

enum {
  MAPJUMP_UNKNOWN_2 = 2, // Inferred role: mapjump type field destroy; original name unknown.
};

// __LINE__ must be 308, 309, 310, 311 and 312 as in the original file: they are the line arguments of the allocations.
GfFieldBgm::GfFieldBgm() : m_rscBossBattleBgmID(0), unknown94(0), m_rscBattleBgmID(3), m_rscGimmickBgmID(0), m_gimmickBgmID(-1), unknowna4(0), m_disableFieldBgmChange(false), unknowna9(false) {
#line 308
  unknown08.push_back(new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) BgmField(this));
  unknown08.push_back(new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) BgmBattle(this));
  unknown08.push_back(new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) BgmBattleBoss(this));
  unknown08.push_back(new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) BgmGimmick(this));
  unknown08.push_back(new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) BgmEvent(this));
}

u32 GfFieldBgm::getRscFieldBgmID() const {
  u32 map = GfGameManager::getMapID();
  if (map != 0) {
    return GfBdatMaplist::get()->getMaplistbgm_cndID(map);
  }
  return 0;
}

u32 GfFieldBgm::getRscBossBattleBgmID() const { return m_rscBossBattleBgmID; }

BgmTrack *GfFieldBgm::getCurrentPlayBgmTrack() {
  BgmTrack *result = nullptr;
  f32 maxVolume = 0.0f;
  for (BgmTrack *&track : unknown08) {
    if (!track->isPlaying() || maxVolume >= track->getVolume()) {
      continue;
    }
    result = track;
    maxVolume = track->getVolume();
  }
  return result;
}

void GfFieldBgm::setRscBattleBgmID(u32 id) {
  if (id == 0) {
    m_rscBossBattleBgmID = 0;
  } else if (GfBdatBgm::get()->getBgmConditionPriority(id) < 2) {
    m_rscBossBattleBgmID = 0;
    m_rscBattleBgmID = id;
  } else if (BgmBattle::get()->m_bgmCondID == id) {
    m_rscBossBattleBgmID = 0;
  } else {
    m_rscBossBattleBgmID = id;
    unknown94 = 0;
  }
}

u32 GfFieldBgm::getRscBattleBgmID() const { return m_rscBattleBgmID; }

u32 GfFieldBgm::getRscGimmickBgmID() const { return m_rscGimmickBgmID; }

bool GfFieldBgm::isDisableFieldBgmChange() const { return m_disableFieldBgmChange; }

void GfFieldBgm::setGimmickBgmID(u32 id) {
  if (id == 0 && m_gimmickBgmID != 0) {
    unknowna4 = 30;
  }
  m_gimmickBgmID = id;
}

void GfFieldBgm::gevBattleEnd() { m_rscBossBattleBgmID = 0; }

void GfFieldBgm::gevMapjump(GEV gev, const MapjumpCallbackInfo &info) {
  switch (gev) {
  case GEV_UNKNOWN_1:
    applyMapJumpStart(info);
    break;
  case GEV_UNKNOWN_6:
    applyMapJumpFadein(info);
    break;
  default:
    break;
  }
}

void GfFieldBgm::applyMapJumpStart(const MapjumpCallbackInfo &info) {
  if (info.unknown10 == MAPJUMP_UNKNOWN_2) {
    unknowna9 = true;
  }
  m_disableFieldBgmChange = true;
}

void GfFieldBgm::applyMapJumpCleanup(const MapjumpCallbackInfo &) {}

void GfFieldBgm::applyMapJumpFadein(const MapjumpCallbackInfo &info) {
  if (info.unknown10 == MAPJUMP_UNKNOWN_2) {
    unknowna9 = false;
  }
  m_disableFieldBgmChange = false;
}

void GfFieldBgm::destroy() {
  for (BgmTrack *track : unknown08) {
    track->stopBGM(2.0f);
    track->unknown610 = 1.0f;
    track->unknown614 = 1.0f;
    track->unknown618 = 1.0f;
    track->m_categoryApply = 1;
  }
}

void GfFieldBgm::update(const fw::UpdateInfo &info) {
  updateBattleBgm(info);
  updateGimmickBgm(info);
  if (!m_disableFieldBgmChange) {
    for (BgmTrack *track : unknown08) {
      track->update(info);
    }
  }
}

void GfFieldBgm::updateBattleBgm(const fw::UpdateInfo &) {
  if (m_rscBossBattleBgmID != 0 && m_rscBossBattleBgmID != 0xff && !BgmBattleBoss::get()->isPlaying()) {
    if (unknown94++ > 0x12a) {
      m_rscBossBattleBgmID = 0;
      unknown94 = 0;
    }
  }
}

void GfFieldBgm::updateGimmickBgm(const fw::UpdateInfo &) {
  unknowna4--;
  if (unknowna4 <= 0 && m_gimmickBgmID != static_cast<u32>(-1)) {
    m_rscGimmickBgmID = m_gimmickBgmID;
    m_gimmickBgmID = -1;
  }
}

void GfFieldBgm::gevPause(u32 resumeBits, u32 pauseBits) {
  if (!(resumeBits >> 2 & 1) && (pauseBits & 4)) {
    for (BgmTrack *track : unknown08) {
      track->setPause(true);
    }
  } else if ((resumeBits >> 2 & 1) && !(pauseBits & 4)) {
    for (BgmTrack *track : unknown08) {
      track->setPause(false);
    }
  }
}

bool GfFieldBgm::getBgmFileInfo(BgmFileInfo &info, const char *name) const {
  mm::mtl::FixStr<64> fileName = util::getNoPathExtName(name);
  GfBdatBgm *bdat = GfBdatBgm::get();
  for (u32 id = bdat->getBgmConditionStart(), end = bdat->getBgmConditionEnd(); id < end; id++) {
    for (u32 index = 0; index < 4; index++) {
      bdat->getBgmConditionCondition(id, index);
      u32 bgmID = bdat->getBgmConditionBgmID(id, index);
      if (bgmID != 0) {
        mm::mtl::FixStr<64> bgmName = util::getNoPathExtName(bdat->getBgmListfilename(bgmID));
        if (strcmp(fileName.c_str(), bgmName.c_str()) == 0) {
          info.unknown00 = id;
          info.unknown08 = index;
          info.unknown0c = _gffsn::isFieldBgmList(id);
          info.unknown04 = bgmID;
          return true;
        }
      }
    }
  }
  return false;
}

bool GfFieldBgm::isBossBgmCopied() const {
  if (BgmBattleBoss::get() != nullptr) {
    return BgmBattleBoss::get()->unknown629;
  }
  return false;
}

void GfFieldBgm::transferSoundParam(BgmTrack *track) {
  for (BgmTrack *&source : unknown08) {
    if (source != track && source->isPlaying()) {
      track->copyPlayParam(source);
      return;
    }
  }
}

void GfFieldBgm::setPause(bool isPause) {
  for (BgmTrack *track : unknown08) {
    track->setPause(isPause);
  }
}

void GfFieldBgm::gevPlayEvent(GEV gev, u32 value) {
  if (BgmEvent::get() != nullptr) {
    BgmEvent::get()->gevPlayEvent(gev, value);
  }
}

GfFieldBgm::~GfFieldBgm() {
  for (BgmTrack **it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
      *it = nullptr;
    }
  }
}

void GfFieldBgm::stopBgmForDebug(bool stop) { _gffsn::s_bStopBGM = stop; }

bool GfFieldBgm::isStopBgmForDebug() { return _gffsn::s_bStopBGM; }

BgmEvent::BgmEvent(GfFieldBgm *owner) : BgmTrack(owner, false) {}

void BgmEvent::gevPlayEvent(GEV gev, u32) {
  if (gev == GEV_UNKNOWN_12) {
    unknown6a0.clear();
  }
}

bool BgmEvent::isPlaying() const { return BgmTrack::isPlaying(); }

void BgmEvent::cancelOverTime() { m_eventBgmSetup.unknown5c = 0.0f; }

bool BgmEvent::isInvalidRequestBgmFile() const {
  GfEvtBgm *event = GfEvtBgm::get();
  if (event != nullptr) {
    // The game forms the event name address (add x1) before the playing name address (add x0), 0x71002d260c; the
    // single-use local places that computation first (ruling 2026-11-13 #2, P2). Also inlined in updatePlaying.
    const char *eventName = event->m_eventBgmSetup.unknown00.c_str();
    return strcmp(unknown08[0].unknown14.c_str(), eventName) != 0;
  }
  return false;
}

void BgmEvent::updatePlaying(const fw::UpdateInfo &info) {
  GfEvtBgm *event = GfEvtBgm::get();
  if (event->m_eventBgmSetup.unknown64) {
    unknown618 = event->m_eventBgmSetup.m_playBgmVolume;
  }
  if (isInvalidRequestBgmFile()) {
    stopBGM(m_eventBgmSetup.unknown62 ? m_eventBgmSetup.unknown4c : 0.5f);
  } else if (!unknown60d && event->isPlayBgm()) {
    event->setFadeoutVolume();
  }
  if (m_eventBgmSetup.unknown5c > 0.0f && !GfGameManager::isEvent(false)) {
    m_eventBgmSetup.unknown5c -= info.unknown04;
    if (m_eventBgmSetup.unknown5c <= 0.0f) {
      m_eventBgmSetup.unknown5c = 0.0f;
      event->setFadeoutVolume();
    }
  }
}

void BgmEvent::beginPlay() {
  GfEvtBgm *event = GfEvtBgm::get();
  destroyFader();
  addVolumeFade(_gffsn::bgmvolStop, 1.0f, 20.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeLeaveGame, 1.0f, 99.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeDeadSequence, 2.0f, 99.0f, true);
  addVolumeFade(
      _gffsn::bgmvolFadeDisableEventBgm, event->m_eventBgmSetup.unknown62 ? event->m_eventBgmSetup.unknown4c : 0.5f, event->m_eventBgmSetup.unknown63 ? event->m_eventBgmSetup.unknown48 : 0.5f, true);
  mm::mtl::FixStr<64> fileName;
  if (event->m_eventBgmSetup.unknown60) {
    BgmTrack *current = GfFieldBgm::get()->getCurrentPlayBgmTrack();
    if (current != nullptr && current != this) {
      copyPlayParam(current);
      m_eventBgmSetup = event->m_eventBgmSetup;
      makePlayFileName(fileName);
      if (!fileName.empty()) {
        m_bgmCondID = 0;
        event->setPlayBgmTakeOver(fileName.c_str());
      }
    }
  }
  if (fileName.empty()) {
    fileName = event->m_eventBgmSetup.unknown00;
  }
  if (event->m_eventBgmSetup.unknown64) {
    unknown618 = event->m_eventBgmSetup.m_playBgmVolume;
  }
  unknown61c = event->m_eventBgmSetup.unknown50;
  if (!fileName.empty()) {
    if (strcmp(unknown6a0.c_str(), fileName.c_str()) == 0) {
      return;
    }
    if (m_eventBgmSetup.unknown5c < 0.0f) {
      event->setFadeoutVolume();
      return;
    }
    unknown6a0 = fileName.c_str();
  }
  if (GfGameManager::isFullScreenMenu() && !GfManager::isExecModeThater()) {
    m_categoryApply = CATEGORY_SYSTEM;
  } else {
    m_categoryApply = CATEGORY_EVT_BGM;
  }
  unknown08[0].unknown14 = fileName;
  m_eventBgmSetup = event->m_eventBgmSetup;
}

void BgmEvent::checkStopByHandOver() {
  GfEvtBgm *event = GfEvtBgm::get();
  if (event->m_eventBgmSetup.unknown61 && BgmTrack::isPlaying()) {
    BgmFileInfo info;
    if (GfFieldBgm::get() != nullptr && GfFieldBgm::get()->getBgmFileInfo(info, unknown08[0].unknown14.c_str()) && info.unknown0c) {
      u32 map = GfGameManager::getMapID();
      u32 bgmCond = 0;
      if (map != 0) {
        bgmCond = GfBdatMaplist::get()->getMaplistbgm_cndID(map);
      }
      BgmTrack *track = nullptr;
      if (bgmCond == info.unknown00) {
        track = BgmField::get();
      }
      if (track == nullptr && m_fieldBgm->m_rscGimmickBgmID == info.unknown00) {
        track = BgmGimmick::get();
      }
      if (track != nullptr) {
        track->copyPlayParam(this, info);
        track->setCategoryApply(1);
        return;
      }
    }
    BgmTrack *boss = BgmBattleBoss::get();
    if (boss != nullptr) {
      // The game calls strstr before copyPlayParam (0x71002d2fd8); the local places that call first (ruling 2026-11-13 #1, P2).
      const char *silent = strstr(unknown08[0].unknown14.c_str(), "Silent");
      boss->copyPlayParam(this);
      boss->setCategoryApply(1);
      if (silent == nullptr) {
        if (GfGameScene::get() != nullptr) {
          GfGameScene::get()->setForceBossBattleBgm(true);
        }
      } else {
        boss->stopBGM(0.0f);
      }
    }
  }
}

void BgmEvent::updateEventBgm(const fw::UpdateInfo &info) {
  GfEvtBgm *event = GfEvtBgm::get();
  if (event != nullptr) {
    checkStopByHandOver();
    if (!isPlaying()) {
      if (event->isEnableEventBgm() || event->m_eventBgmSetup.unknown60) {
        beginPlay();
      }
    } else {
      updatePlaying(info);
    }
  }
}

void BgmEvent::update(const fw::UpdateInfo &info) {
  updateEventBgm(info);
  BgmTrack::update(info);
}

const char *BgmEvent::getTrackName() const { return "EventBGM"; }

BgmBattle::BgmBattle(GfFieldBgm *owner) : BgmTrack(owner, true) {
  addVolumeFade(_gffsn::bgmvolStop, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolCondition, 4.0f, 4.0f, true);
  addVolumeFade(_gffsn::bgmvolBattleBoss, 2.0f, 8.0f, false);
  addVolumeFade(_gffsn::bgmvolFadeNotBattle, 2.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeLeaveGame, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeDeadSequence, 2.0f, 99.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeEnableEventBgm, 2.0f, 2.0f, true);
  unknown60e = true;
  play(m_fieldBgm->m_rscBattleBgmID);
}

const char *BgmBattle::getTrackName() const { return "BattleBGM"; }

void BgmBattle::update(const fw::UpdateInfo &info) {
  if (m_bgmCondID != m_fieldBgm->m_rscBattleBgmID) {
    play(m_fieldBgm->m_rscBattleBgmID);
  }
  BgmTrack::update(info);
}

BgmBattleBoss::BgmBattleBoss(GfFieldBgm *owner) : BgmTrack(owner, true) {
  addVolumeFade(_gffsn::bgmvolStop, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolBossCondition, 4.0f, 4.0f, true);
  addVolumeFade(_gffsn::bgmvolNotBattleBoss, 8.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeNotBattle, 2.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeLeaveGame, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeDeadSequence, 2.0f, 99.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeEnableEventBgm, 2.0f, 2.0f, true);
  play(m_fieldBgm->m_rscBossBattleBgmID);
}

const char *BgmBattleBoss::getTrackName() const { return "BossBGM"; }

void BgmBattleBoss::update(const fw::UpdateInfo &info) {
  u32 id = m_fieldBgm->m_rscBossBattleBgmID;
  if (id != 0 && m_bgmCondID != id) {
    play(id);
  }
  BgmTrack::update(info);
  GfGameScene *scene = GfGameScene::get();
  if (scene != nullptr && scene->isForceBossBattleBgm() && !isPlaying()) {
    scene->setForceBossBattleBgm(false);
  }
}

BgmField::BgmField(GfFieldBgm *owner) : BgmTrack(owner, false) {
  addVolumeFade(_gffsn::bgmvolAdvertize, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolStop, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolCondition, 4.0f, 4.0f, true);
  addVolumeFade(_gffsn::bgmvolMapMatch, 4.0f, 4.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeBattle, 2.0f, 2.0f, false);
  addVolumeFade(_gffsn::bgmvolFadeLeaveGame, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeGimmick, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeEnableEventBgm, 2.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolIsBattleDead, 2.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeBattleEvent, 2.0f, 2.0f, true);
}

const char *BgmField::getTrackName() const { return "FieldBGM"; }

void BgmField::update(const fw::UpdateInfo &info) {
  u32 map = GfGameManager::getMapID();
  u32 id = 0;
  if (map != 0) {
    id = GfBdatMaplist::get()->getMaplistbgm_cndID(map);
  }
  if (m_bgmCondID != id) {
    playWithFadeout(id);
  }
  BgmTrack::update(info);
}

BgmGimmick::BgmGimmick(GfFieldBgm *owner) : BgmTrack(owner, false) {
  addVolumeFade(_gffsn::bgmvolAdvertize, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolStop, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolCondition, 4.0f, 4.0f, true);
  addVolumeFade(_gffsn::bgmvolGimmickMatch, 4.0f, 4.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeBattle, 2.0f, 2.0f, false);
  addVolumeFade(_gffsn::bgmvolFadeLeaveGame, 1.0f, 1.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeEnableEventBgm, 2.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolIsBattleDead, 2.0f, 2.0f, true);
  addVolumeFade(_gffsn::bgmvolFadeBattleEvent, 2.0f, 2.0f, true);
}

const char *BgmGimmick::getTrackName() const { return "GimmickBGM"; }

void BgmGimmick::update(const fw::UpdateInfo &info) {
  u32 id = m_fieldBgm->m_rscGimmickBgmID;
  if (m_bgmCondID != id) {
    playWithFadeout(id);
  }
  BgmTrack::update(info);
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfFieldBgm>::~PtrSingleton();
template float mm::mtl::Delegate<float(gf::ExecFadeParam &)>::staticFuncInvoker(const mm::mtl::Delegate<float(gf::ExecFadeParam &)> *, gf::ExecFadeParam &);
template mm::mtl::PtrSingleton<gf::BgmGimmick>::~PtrSingleton();
template mm::mtl::PtrSingleton<gf::BgmBattle>::~PtrSingleton();
template mm::mtl::PtrSingleton<gf::BgmBattleBoss>::~PtrSingleton();
template mm::mtl::PtrSingleton<gf::BgmEvent>::~PtrSingleton();
template mm::mtl::PtrSingleton<gf::BgmField>::~PtrSingleton();
template void mm::mtl::FixedArray<gf::BGMCOND, 4>::assign(const gf::BGMCOND &value);
