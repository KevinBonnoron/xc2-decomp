#include "gf/game/gf_game_voice.h"

#include <functional>
#include <string.h>

#include "framework/lang_util.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_btl.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/salvage/gf_salvage_voice.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/sound/gf_sound.h"
#include "ml/rand.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep
#include "mm_mtl/fixstr.h"

namespace fw {
enum SoundCategory : int;
} // namespace fw
namespace mm {
struct Vec3;
} // namespace mm

namespace gf {

namespace _gfgvo {

// The three constants keep the names of the game's symbols gf::_gfgvo::s_szVoicePath, s_szVoiceTest and s_szVoiceExt.
const char *s_szVoicePath = "/stream/voice/";
const char *s_szVoiceTest = "test/";
const char *s_szVoiceExt = ".wav";

} // namespace _gfgvo

namespace {

// Inferred role: middle number of the field voice name per CV_FIELD; original name unknown.
const u8 unknown001[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 2, 0};
// Inferred role: number of driver voice variations per CV_FIELD; original name unknown.
const u8 unknown002[] = {2, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1};
// Inferred role: driver voice number per CV_FIELD; original name unknown.
const u8 unknown003[] = {50, 51, 52, 53, 54, 55, 57, 59, 1, 62, 64, 65, 66, 66, 66, 68, 70, 72, 73, 77, 78, 80, 82, 2, 2, 84, 85, 87, 88, 88, 95, 96, 96, 98, 98, 98, 65};
// Inferred role: number of blade voice variations per CV_FIELD; original name unknown.
const u8 unknown004[] = {2, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1};
// Inferred role: blade voice number per CV_FIELD; original name unknown.
const u8 unknown005[] = {50, 51, 52, 53, 54, 56, 58, 59, 1, 61, 63, 65, 66, 66, 66, 67, 69, 71, 73, 79, 79, 81, 83, 2, 2, 84, 85, 86, 88, 88, 94, 97, 97, 98, 98, 98, 65};

} // namespace

class VoiceInfo {
public:
  class PJOB {
  public:
    PJOB(VoiceInfo *info) : m_voiceInfo(info) {}
    virtual ~PJOB() {}
    virtual bool exec() = 0;
    virtual const GfVoiceName *getName() { return nullptr; }
    virtual GAME_VOICE_HANDLE *getVoiceHandle() const { return nullptr; }

    VoiceInfo *m_voiceInfo; // Inferred role: owner; original member name unknown.
  };

  class PJOB_PLAY : public PJOB {
  public:
    PJOB_PLAY(VoiceInfo *info, GAME_VOICE_HANDLE *voiceHandle, const ParamObj &object, const GfVoiceName &name, CV_PRIO priority)
        : PJOB(info), m_voiceHandle(voiceHandle), m_paramObj(object), m_name(name), unknown44(priority) {}
    ~PJOB_PLAY() {}
    bool exec() override;
    const GfVoiceName *getName() override { return &m_name; }
    GAME_VOICE_HANDLE *getVoiceHandle() const override { return m_voiceHandle; }

    GAME_VOICE_HANDLE *m_voiceHandle;
    ParamObj m_paramObj; // Inferred role: object; original member name unknown.
    GfVoiceName m_name;
    CV_PRIO unknown44; // Inferred role: priority; original member name unknown.
  };

  class PJOB_STOP : public PJOB {
  public:
    PJOB_STOP(VoiceInfo *info, CV_PRIO priority) : PJOB(info), unknown10(priority) {}
    ~PJOB_STOP() {}
    bool exec() override;

    CV_PRIO unknown10; // Inferred role: priority; original member name unknown.
  };

  class PJOB_WAIT_STOP : public PJOB {
  public:
    PJOB_WAIT_STOP(VoiceInfo *info) : PJOB(info) {}
    ~PJOB_WAIT_STOP() {}
    bool exec() override;
  };

  VoiceInfo();
  void clear();
  void destroyJob();
  void update(const fw::UpdateInfo &info);
  void checkInvalid(const fw::UpdateInfo &info);
  bool isEmpty() const;
  bool isSoundValid() const;
  bool isEnableVoiceHandle(GAME_VOICE_HANDLE *voice) const;
  const GfVoiceName &getName() const;
  void applyPosition(const mm::Vec3 &position);
  void applyPause(const GfGameVoice::VoiceInfoPause &pause);
  void setPlayInfoStart(GAME_VOICE_HANDLE *voice, SoundHandle sound, const ParamObj &object, CV_PRIO priority);
  void setPlayInfoStop(CV_PRIO priority);
  void setPlayInfoFailed(const ParamObj &object, GAME_VOICE_HANDLE *voice);
  void addPlay(GAME_VOICE_HANDLE *voice, const ParamObj &object, const GfVoiceName &name, CV_PRIO priority);
  void addPlay(GAME_VOICE_HANDLE *voice, const char *name, CV_PRIO priority);
  void addPlay(GAME_VOICE_HANDLE *voice, SoundHandle sound, const GfVoiceName &name);
  void addStop(CV_PRIO priority);
  void addWaitStop();

  bool unknown00;                            // Inferred role: waiting to play; original member name unknown.
  CV_PRIO unknown04;                         // Inferred role: priority; original member name unknown.
  u32 unknown08;                             // Inferred role: cleared by clear; original member name unknown.
  f32 unknown0c;                             // Inferred role: time since the play request; original member name unknown.
  ParamObj m_paramObj;                       // Inferred role: object; original member name unknown.
  SoundHandle m_soundHandle;                 // Inferred role: sound; original member name unknown.
  GAME_VOICE_HANDLE *m_GAME_VOICE_HANDLE;    // Inferred role: voice handle; original member name unknown.
  mm::mtl::FixedQueue<PJOB *, 16> unknown30; // Inferred role: jobs; original member name unknown.
};

static_assert(offsetof(VoiceInfo, unknown04) == 0x04, "");
static_assert(offsetof(VoiceInfo, unknown0c) == 0x0c, "");
static_assert(offsetof(VoiceInfo, m_paramObj) == 0x10, "");
static_assert(offsetof(VoiceInfo, m_soundHandle) == 0x20, "");
static_assert(offsetof(VoiceInfo, m_GAME_VOICE_HANDLE) == 0x28, "");
static_assert(offsetof(VoiceInfo, unknown30) == 0x30, "");
static_assert(sizeof(VoiceInfo) == 0xc0, "");
static_assert(sizeof(VoiceInfo::PJOB_PLAY) == 0x48, "");
static_assert(sizeof(VoiceInfo::PJOB_STOP) == 0x18, "");
static_assert(sizeof(VoiceInfo::PJOB_WAIT_STOP) == 0x10, "");

// Inferred role: tells whether a voice belongs to an object, by handle or by type and id; original name unknown.
inline bool unknown007(const ParamObj &voice, const ParamObj &object) {
  if (voice.m_GF_OBJ_HANDLE == unknown020) {
    return voice.unknown08 == object.unknown08 && voice.unknown0c == object.unknown0c;
  }
  return voice.m_GF_OBJ_HANDLE == object.m_GF_OBJ_HANDLE;
}

// Inferred role: predicate selecting the voice of an object; original name unknown.
struct unknown008 {
  unknown008(const ParamObj &object) : m_paramObj(object) {}
  bool operator()(VoiceInfo *info) const { return unknown007(info->m_paramObj, m_paramObj); }

  ParamObj m_paramObj;
};

GfVoiceName::GfVoiceName(const char *name) {
  unknown14 = strlen(name);
  // Negated on purpose: `>= 10` and `< 10` put the two arms in the wrong order.
  if (!(unknown14 < 10)) {
    unknown18 = 0;
  } else {
    unknown00 = name;
    unknown18 = 0;
    if (unknown14 == 8) {
      unknown18 = 2;
    }
    if (unknown14 == 9) {
      unknown18 = isHanaVoice(name) ? 2 : 3;
    }
  }
  if (getCharaId() == 15) {
    bool isCond = GfGameCond::isGameCond(1421);
    switch (unknown14) {
    case 8:
      unknown00 += isCond ? "b" : "a";
      unknown14++;
      break;
    case 9:
      unknown00[8] = isCond ? 'b' : 'a';
      break;
    }
  }
  GfBdatBtl *bdat = GfBdatBtl::get();
  for (u32 id = bdat->getVo_Field_FilterStart(), end = bdat->getVo_Field_FilterEnd(); id < end; id++) {
    if (strcmp(unknown00.c_str(), bdat->getVo_Field_FilterTargetFile(id)) == 0) {
      if (bdat->getVo_Field_FilterCondition(id) == 0 || GfGameCond::isGameCond(bdat->getVo_Field_FilterCondition(id))) {
        if (bdat->getVo_Field_FilterChangeFile(id) != nullptr) {
          unknown00 = bdat->getVo_Field_FilterChangeFile(id);
        } else {
          unknown00.clear();
        }
      }
    }
  }
  if (unknown00.length() == 0) {
    unknown18 = 0;
  }
}

bool GfVoiceName::isValid() const { return unknown18 != 0; }

bool GfVoiceName::isHanaVoice(const char *name) {
  if (name == nullptr || strlen(name) < 9) {
    return false;
  }
  return static_cast<u8>(name[8]) > 0x60;
}

bool GfVoiceName::getVoicePath(mm::mtl::FixStr<16> &path) const {
  if (unknown18 == 0) {
    return false;
  }
  mm::mtl::FixStr<16> directory;
  if (unknown00.length() != 0) {
    int length = unknown18 != -1 ? unknown18 : unknown00.length();
    unknown00.unknown001(directory, 0, length);
  }
  path = directory;
  path += "/";
  return true;
}

bool GfVoiceName::isEnemyVoice() const {
  if (unknown18 > 0) {
    int id = getCharaId();
    return static_cast<u32>(id) - 0x65 < 0x3a;
  }
  return false;
}

int GfVoiceName::getCharaId() const {
  if (unknown18 > 0) {
    int id = 0;
    int scale = 1;
    for (int i = unknown18 - 1; i >= 0; i--, scale *= 10) {
      id += (static_cast<u8>(unknown00.c_str()[i]) - '0') * scale;
    }
    return id;
  }
  return 0;
}

u32 GfVoiceName::getObjType() const {
  u32 id = 0;
  if (unknown18 > 0) {
    id = getCharaId();
    if (id - 1 < 8) {
      return OBJECT_TYPE_PC;
    }
  }
  if (id - 0xb < 0x12) {
    return OBJECT_TYPE_BLADE;
  }
  if (id - 0x1f < 0x1c) {
    return OBJECT_TYPE_BLADE;
  }
  if (id - 0x3d < 0x20) {
    return OBJECT_TYPE_BLADE;
  }
  if (id >= 0x65) {
    return OBJECT_TYPE_ENEMY;
  }
  return OBJECT_TYPE_NONE;
}

int GfVoiceName::getVoiceId() const {
  if (unknown18 != 0) {
    int id = 0;
    int scale = 1;
    for (int i = unknown18 + 1; i >= unknown18; i--, scale *= 10) {
      id += (static_cast<u8>(unknown00.c_str()[i]) - '0') * scale;
    }
    return id;
  }
  return 0;
}

void GfVoiceName::addNumber2keta(mm::mtl::FixStr<16> &name, u32 number) {
  mm::mtl::FixStr<16> numberStr;
  if (number < 10) {
    numberStr.format("0%d", number);
  } else {
    numberStr.format("%d", number);
  }
  name += numberStr.c_str();
}

const char *GfVoiceName::getCharacterVoiceStr(GF_OBJ_HANDLE *handle) {
  DataParamAcc acc(handle);
  return acc.getVoiceStr();
}

VoiceInfo::VoiceInfo() : unknown00(true), unknown04(CV_PRIO_UNKNOWN_0), unknown0c(0.0f), m_paramObj{unknown020, 0, 0}, m_soundHandle(), m_GAME_VOICE_HANDLE(nullptr) { clear(); }

void VoiceInfo::clear() {
  if (m_soundHandle.isValid()) {
    GfSound *sound = GfSound::get();
    if (sound != nullptr) {
      sound->stopVoice(m_soundHandle, 0.0f);
    }
    m_soundHandle.clear();
  }
  unknown04 = CV_PRIO_UNKNOWN_0;
  m_GAME_VOICE_HANDLE = nullptr;
  m_paramObj = {unknown020, 0, 0};
  unknown08 = 0;
  unknown0c = 0.0f;
  destroyJob();
  unknown00 = true;
}

void VoiceInfo::destroyJob() {
  // The game never advances the iterator (disassembly: the index is hoisted out of the loop, only the end is reloaded).
  for (mm::mtl::FixedQueue<PJOB *, 16>::iterator it = unknown30.begin(); it != unknown30.end();) {
    delete *it;
  }
  unknown30.clear();
}

void VoiceInfo::update(const fw::UpdateInfo &info) {
  for (mm::mtl::FixedQueue<PJOB *, 16>::iterator it = unknown30.begin(); it != unknown30.end();) {
    PJOB *job = *it;
    if (!job->exec()) {
      break;
    }
    delete job;
    it = unknown30.erase(it);
  }
  if (m_soundHandle.isValid()) {
    GfObjAcc acc(m_paramObj.m_GF_OBJ_HANDLE);
    if (acc.isValidTransform()) {
      applyPosition(acc.getWorldTransform().unknown00);
    }
  }
  unknown0c += info.unknown04;
}

// Inline: GfGameVoice::update (0x7100358a94) passes the info, which clang drops when an external function of the unit ignores it. In the game the functions of VoiceInfo are among the template
// functions which the unit emits last (FixedList<VoiceInfo *>::erase at 0x7100358e80 comes between isEmpty and update).
inline void VoiceInfo::checkInvalid(const fw::UpdateInfo &) {
  if (m_soundHandle.isValid()) {
    GfSound *sound = GfSound::get();
    bool isPlaying = sound != nullptr && (sound->isPlaying(m_soundHandle) || sound->isPreparing(m_soundHandle));
    f32 &time = unknown0c;
    if (!isPlaying || time > 60.0f) {
      GfGameVoice::addResult(m_paramObj, m_GAME_VOICE_HANDLE, CV_RESULT_UNKNOWN_3);
      sound->stopVoice(m_soundHandle, 0.0f);
      m_GAME_VOICE_HANDLE = nullptr;
      m_soundHandle.clear();
      unknown04 = CV_PRIO_UNKNOWN_0;
      time = 0.0f;
    }
  }
}

bool VoiceInfo::isEmpty() const {
  if (m_soundHandle.isValid()) {
    return false;
  }
  return unknown30.size() == 0;
}

void VoiceInfo::applyPause(const GfGameVoice::VoiceInfoPause &) { GfObjUtil::getObjLayer(m_paramObj.m_GF_OBJ_HANDLE); }

const GfVoiceName &VoiceInfo::getName() const {
  static GfVoiceName s_empty("");
  for (PJOB *job : unknown30) {
    const GfVoiceName *name = job->getName();
    if (name != nullptr) {
      return *name;
    }
  }
  return s_empty;
}

bool VoiceInfo::isEnableVoiceHandle(GAME_VOICE_HANDLE *voice) const {
  if (voice != nullptr) {
    if (m_GAME_VOICE_HANDLE == voice) {
      return true;
    }
    for (mm::mtl::FixedQueue<PJOB *, 16>::const_iterator it = unknown30.begin(); it != unknown30.end(); ++it) {
      if ((*it)->getVoiceHandle() == voice) {
        return true;
      }
    }
  }
  return false;
}

bool VoiceInfo::isSoundValid() const { return m_soundHandle.isValid(); }

void VoiceInfo::applyPosition(const mm::Vec3 &) { m_soundHandle.isValid(); }

void GfGameVoice::addResult(const ParamObj &object, GAME_VOICE_HANDLE *voice, CV_RESULT result) {
  GfGameVoice *gameVoice = get();
  if (gameVoice->unknown118.full()) {
    gameVoice->unknown118.pop_front();
  }
  gameVoice->unknown118.push(unknown001(object.m_GF_OBJ_HANDLE, object.unknown08, object.unknown0c, voice, result));
}

void VoiceInfo::setPlayInfoFailed(const ParamObj &object, GAME_VOICE_HANDLE *voice) { GfGameVoice::addResult(object, voice, CV_RESULT_UNKNOWN_6); }

void VoiceInfo::setPlayInfoStart(GAME_VOICE_HANDLE *voice, SoundHandle sound, const ParamObj &object, CV_PRIO priority) {
  unknown00 = false;
  if (sound.isValid()) {
    GfSound::get()->stopVoice(m_soundHandle, 0.0f);
    m_GAME_VOICE_HANDLE = nullptr;
    m_soundHandle.clear();
    m_GAME_VOICE_HANDLE = voice;
    m_soundHandle = sound;
    unknown04 = priority;
  } else {
    GfGameVoice::addResult(object, voice, CV_RESULT_UNKNOWN_6);
  }
}

void VoiceInfo::setPlayInfoStop(CV_PRIO priority) {
  if (unknown04 == priority) {
    GfGameVoice::addResult(m_paramObj, m_GAME_VOICE_HANDLE, CV_RESULT_UNKNOWN_5);
  } else if (unknown04 < priority) {
    GfGameVoice::addResult(m_paramObj, m_GAME_VOICE_HANDLE, CV_RESULT_UNKNOWN_4);
  } else {
    GfGameVoice::addResult(m_paramObj, m_GAME_VOICE_HANDLE, CV_RESULT_UNKNOWN_3);
  }
  m_soundHandle.clear();
  m_GAME_VOICE_HANDLE = nullptr;
  unknown04 = CV_PRIO_UNKNOWN_0;
  unknown00 = false;
}

bool VoiceInfo::PJOB_PLAY::exec() {
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    DataParamAcc acc(m_paramObj);
    fw::SoundCategory category = acc.getObjType() == OBJECT_TYPE_ENEMY ? CATEGORY_ENE_VO : CATEGORY_VOICE;
    const mm::mtl::FixStr<16> &langPath = fw::LangUtil::getVoiceFolder();
    mm::mtl::FixStr<16> voicePath;
    GfGameVoice::getCharPath(voicePath, m_name.unknown00.c_str());
    mm::mtl::FixStr<128> path;
    path.format("%s%s/%s%s%s", _gfgvo::s_szVoicePath, langPath.c_str(), voicePath.c_str(), m_name.unknown00.c_str(), _gfgvo::s_szVoiceExt);
    SoundHandle handle = sound->playVoice(path.c_str(), 1.0f, false, category);
    m_voiceInfo->setPlayInfoStart(m_voiceHandle, handle, m_paramObj, unknown44);
  }
  return true;
}

bool VoiceInfo::PJOB_STOP::exec() {
  GfSound *sound = GfSound::get();
  if (sound != nullptr && m_voiceInfo->m_soundHandle.isValid()) {
    sound->stopVoice(m_voiceInfo->m_soundHandle, 0.0f);
    m_voiceInfo->setPlayInfoStop(unknown10);
  }
  return true;
}

bool VoiceInfo::PJOB_WAIT_STOP::exec() { return !m_voiceInfo->m_soundHandle.isValid(); }

void GfGameVoice::build(const GfSetupParam &param) {
// __LINE__ of the operator new call is 0x78 in the game.
#line 120
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGameVoice(param);
}

GfGameVoice::GfGameVoice(const GfSetupParam &param) : unknown08(false), unknown110(0) { initialize(param); }

GfGameVoice::~GfGameVoice() {}

void GfGameVoice::initialize(const GfSetupParam &) {
  for (int i = 0; i < 6; i++) {
#line 139
    VoiceInfo *info = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) VoiceInfo();
    unknown10.push_back(info);
  }
  unknown08 = true;
}

void GfGameVoice::destroy() {
  GfGameVoice *voice = get();
  voice->finalize();
  delete voice;
}

void GfGameVoice::finalize() {
  while (unknown10.size() != 6) {
    GfSleep(1);
  }
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
  }
  unknown10.clear();
  unknown08 = false;
}

void GfGameVoice::update(const fw::UpdateInfo &info) {
  GfGameVoice *voice = get();
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = voice->unknown90.begin(); it != voice->unknown90.end(); ++it) {
    (*it)->checkInvalid(info);
  }
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = voice->unknown90.begin(); it != voice->unknown90.end();) {
    if ((*it)->isEmpty()) {
      voice->unknown10.push_back(*it);
      it = voice->unknown90.erase(it);
    } else {
      ++it;
    }
  }
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = voice->unknown90.begin(); it != voice->unknown90.end(); ++it) {
    (*it)->update(info);
  }
}

VoiceInfo *GfGameVoice::getPlayInfo(const ParamObj &object) {
  if (object.m_GF_OBJ_HANDLE != unknown020 || object.unknown0c != 0) {
    mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = mm::mtl::find_if(unknown90.begin(), unknown90.end(), unknown008(object));
    if (unknown90.end() != it) {
      return *it;
    }
  }
  return nullptr;
}

VoiceInfo *GfGameVoice::getPlayInfo(GAME_VOICE_HANDLE *voice) {
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = unknown90.begin(); it != unknown90.end(); ++it) {
    if ((*it)->m_GAME_VOICE_HANDLE == voice) {
      return *it;
    }
  }
  return nullptr;
}

VoiceInfo *GfGameVoice::getInfoLowestPrio() {
  VoiceInfo *lowest = nullptr;
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = unknown90.begin(); it != unknown90.end(); ++it) {
    if (lowest == nullptr || lowest->unknown04 > (*it)->unknown04) {
      lowest = *it;
    }
  }
  return lowest;
}

// destroyVoiceAll calls addStop through a pointer to member and comes before it, the order of the addresses in the game (0x71003592fc, 0x7100359434): addStop is then not yet optimized when it is
// inlined there. The __LINE__ values below say that the source had the VoiceInfo functions in another order.
void GfGameVoice::destroyVoiceAll() {
  GfGameVoice *voice = get();
  mm::mtl::for_each(voice->unknown90.begin(), voice->unknown90.end(), std::bind(&VoiceInfo::addStop, std::placeholders::_1, CV_PRIO_UNKNOWN_0));
}

// The __LINE__ of the operator new calls of addPlay, addStop and addWaitStop are 0x349, 0x351, 0x361 and 0x369 in the game.
void VoiceInfo::addStop(CV_PRIO priority) {
  if (!unknown30.full() && m_soundHandle.isValid()) {
#line 865
    unknown30.push(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PJOB_STOP(this, priority));
  }
}

void VoiceInfo::addWaitStop() {
  if (!unknown30.full() && m_soundHandle.isValid()) {
#line 873
    unknown30.push(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PJOB_WAIT_STOP(this));
  }
}

void VoiceInfo::addPlay(GAME_VOICE_HANDLE *voice, const ParamObj &object, const GfVoiceName &name, CV_PRIO priority) {
  if (!unknown30.full()) {
    m_paramObj = object;
#line 841
    unknown30.push(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PJOB_PLAY(this, voice, object, name, priority));
  }
}

void VoiceInfo::addPlay(GAME_VOICE_HANDLE *voice, const char *name, CV_PRIO priority) {
  if (!unknown30.full()) {
    m_paramObj = {unknown020, 0, 0};
#line 849
    unknown30.push(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PJOB_PLAY(this, voice, m_paramObj, GfVoiceName(name), priority));
  }
}

void VoiceInfo::addPlay(GAME_VOICE_HANDLE *voice, SoundHandle sound, const GfVoiceName &) {
  m_soundHandle = sound;
  m_GAME_VOICE_HANDLE = voice;
  unknown04 = CV_PRIO_UNKNOWN_3;
}

// Inferred role: queues the stop of what a voice info plays, then the new voice; original name unknown.
static inline GAME_VOICE_HANDLE *unknown010(VoiceInfo *info, GAME_VOICE_HANDLE *handle, const ParamObj &object, const GfVoiceName &name, CV_PRIO priority) {
  if (object.m_GF_OBJ_HANDLE != unknown020 || object.unknown0c != 0) {
    info->addStop(priority);
    info->addWaitStop();
  }
  info->addPlay(handle, object, name, priority);
  return handle;
}

// Each case ends with its own call: with one tail shared in the source the registers of the handle and of the info are exchanged (the game's code merges them again).
GAME_VOICE_HANDLE *GfGameVoice::playVoice(const ParamObj &object, const char *name, CV_PRIO priority) {
  ParamObj voiceObject = object;
  GfVoiceName voiceName(name);
  if (GfManager::isDestroyNow() || !voiceName.isValid()) {
    return nullptr;
  }
  GfGameVoice *voice = get();
  VoiceInfo *info = voice->getPlayInfo(voiceObject);
  if (voiceName.isValid() &&
      (strstr(voiceName.unknown00.c_str(), "51740101") != nullptr || strstr(voiceName.unknown00.c_str(), "51740102") != nullptr || strstr(voiceName.unknown00.c_str(), "51740103") != nullptr)) {
    voiceObject = ParamObj{unknown020, 0, 0};
    info = nullptr;
  }
  if (info != nullptr) {
    if (priority < info->unknown04) {
      return nullptr;
    }
    return unknown010(info, voice->createHandle(), voiceObject, voiceName, priority);
  }
  if (!voice->unknown10.empty()) {
    GAME_VOICE_HANDLE *handle = voice->createHandle();
    info = voice->unknown10.front();
    voice->unknown10.pop_front();
    voice->unknown90.push_back(info);
    return unknown010(info, handle, voiceObject, voiceName, priority);
  }
  info = voice->getInfoLowestPrio();
  if (info == nullptr || priority < info->unknown04 || !info->unknown30.empty()) {
    return nullptr;
  }
  return unknown010(info, voice->createHandle(), voiceObject, voiceName, priority);
}

GAME_VOICE_HANDLE *GfGameVoice::playVoice(const char *name) {
  GfVoiceName voiceName(name);
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    const mm::mtl::FixStr<16> &langPath = getLangPath();
    mm::mtl::FixStr<16> voicePath;
    getCharPath(voicePath, voiceName.unknown00.c_str());
    mm::mtl::FixStr<128> path;
    path.format("%s%s/%s%s%s", _gfgvo::s_szVoicePath, langPath.c_str(), voicePath.c_str(), voiceName.unknown00.c_str(), _gfgvo::s_szVoiceExt);
    GfGameVoice *voice = get();
    if (voice != nullptr && !voice->unknown10.empty()) {
      GAME_VOICE_HANDLE *handle = voice->createHandle();
      VoiceInfo *info = voice->unknown10.front();
      voice->unknown10.pop_front();
      voice->unknown90.push_back(info);
      info->addPlay(handle, sound->playVoice(path.c_str(), 1.0f, false, CATEGORY_VOICE), voiceName);
      return handle;
    }
  }
  return nullptr;
}

GAME_VOICE_HANDLE *GfGameVoice::playNarrationVoice(const char *name) {
  GfVoiceName voiceName(name);
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    const mm::mtl::FixStr<16> &langPath = getLangPath();
    mm::mtl::FixStr<16> voicePath;
    getCharPath(voicePath, voiceName.unknown00.c_str());
    mm::mtl::FixStr<128> path;
    path.format("%s%s/%s%s%s", _gfgvo::s_szVoicePath, langPath.c_str(), voicePath.c_str(), voiceName.unknown00.c_str(), _gfgvo::s_szVoiceExt);
    GfGameVoice *voice = get();
    if (voice != nullptr && !voice->unknown10.empty()) {
      GAME_VOICE_HANDLE *handle = voice->createHandle();
      VoiceInfo *info = voice->unknown10.front();
      voice->unknown10.pop_front();
      voice->unknown90.push_back(info);
      info->addPlay(handle, sound->playVoice(path.c_str(), 1.0f, false, CATEGORY_NAREVO), voiceName);
      return handle;
    }
  }
  return nullptr;
}

void GfGameVoice::getCharPath(mm::mtl::FixStr<16> &path, const char *name) {
  GfVoiceName voiceName(name);
  voiceName.getVoicePath(path);
}

void GfGameVoice::playStop(GF_OBJ_HANDLE *handle) {
  if (handle != unknown020) {
    ParamObj object = {handle, 0, 0};
    VoiceInfo *info = get()->getPlayInfo(object);
    if (info != nullptr) {
      info->addStop(CV_PRIO_UNKNOWN_0);
    }
  }
}

void GfGameVoice::playStop(GAME_VOICE_HANDLE *voice) {
  GfGameVoice *self = get();
  if (self != nullptr) {
    VoiceInfo *info = self->getPlayInfo(voice);
    if (info != nullptr) {
      info->addStop(CV_PRIO_UNKNOWN_0);
    }
  }
}

int GfGameVoice::getResult(GAME_VOICE_HANDLE *voice) {
  GfGameVoice *self = get();
  mm::mtl::FixedQueue<unknown001, 256>::iterator result =
      mm::mtl::find_if(self->unknown118.begin(), self->unknown118.end(), [voice](const unknown001 &entry) { return entry.m_GAME_VOICE_HANDLE == voice; });
  if (result != self->unknown118.end()) {
    return (*result).unknown18;
  }
  mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = mm::mtl::find_if(self->unknown90.begin(), self->unknown90.end(), [voice](VoiceInfo *info) { return info->isEnableVoiceHandle(voice); });
  return it != self->unknown90.end() ? CV_RESULT_UNKNOWN_2 : CV_RESULT_UNKNOWN_3;
}

int GfGameVoice::getResult(GF_OBJ_HANDLE *handle) {
  GfGameVoice *self = get();
  ParamObj object = {handle, 0, 0};
  VoiceInfo *info = self->getPlayInfo(object);
  if (info != nullptr) {
    if (info->unknown00) {
      return CV_RESULT_UNKNOWN_1;
    }

    return getResult(info->m_GAME_VOICE_HANDLE);
  }

  mm::mtl::FixedQueue<unknown001, 256>::iterator result =
      mm::mtl::find_if(self->unknown118.begin(), self->unknown118.end(), [handle](const unknown001 &entry) { return handle != unknown020 && entry.unknown00 == handle; });
  if (result != self->unknown118.end()) {
    return (*result).unknown18;
  }

  return CV_RESULT_UNKNOWN_0;
}

void GfGameVoice::gevLayerPause(u32 layer, bool isPause) {
  GfGameVoice *voice = get();
  VoiceInfoPause pause = {layer, isPause};
  for (mm::mtl::FixedList<VoiceInfo *, 6>::iterator it = voice->unknown90.begin(); it != voice->unknown90.end(); ++it) {
    (*it)->applyPause(pause);
  }
}

void GfGameVoice::gevMapjump(GEV event, const MapjumpCallbackInfo &) {
  if (event == GEV_UNKNOWN_2) {
    destroyVoiceAll();
  }
}

bool GfGameVoice::isPlayEnemyVoice() const {
  for (mm::mtl::FixedList<VoiceInfo *, 6>::const_iterator it = unknown90.begin(); it != unknown90.end(); ++it) {
    if ((*it)->getName().isEnemyVoice()) {
      return true;
    }
  }
  return false;
}

bool GfGameVoice::isPlayVoice(GF_OBJ_HANDLE *handle) const {
  ParamObj object = {handle, 0, 0};
  for (mm::mtl::FixedList<VoiceInfo *, 6>::const_iterator it = unknown90.begin(); it != unknown90.end(); ++it) {
    if (unknown007((*it)->m_paramObj, object)) {
      return true;
    }
  }
  return false;
}

bool GfGameVoice::isInitialized() {
  GfGameVoice *voice = get();
  if (voice != nullptr) {
    return voice->unknown08;
  }
  return false;
}

const mm::mtl::FixStr<16> &GfGameVoice::getLangPath() { return fw::LangUtil::getVoiceFolder(); }

GAME_VOICE_HANDLE *GfGameVoice::createHandle() {
  u64 handle = unknown110 + 1;
  if (handle == 0) {
    handle++;
  }
  unknown110 = handle;
  return reinterpret_cast<GAME_VOICE_HANDLE *>(handle);
}

GAME_VOICE_HANDLE *GfGameVoice::playVoice(GF_OBJ_HANDLE *handle, const char *name, CV_PRIO priority) {
  ParamObj object = {handle, 0, 0};
  return playVoice(object, name, priority);
}

GAME_VOICE_HANDLE *GfGameVoice::playVoice(u32 type, u32 id, const char *name, CV_PRIO priority) {
  ParamObj object = {unknown020, type, id};
  return playVoice(object, name, priority);
}

void GfGameVoice::applyHanaVoiceCondirtion(GfVoiceName &) {}

// 1.0.0: 0x710035bae0, 162 instructions. The two tables (0x7100f6ab6c and 0x7100f6ab78, 12 bytes each) are read through two adrp/add pairs, and the game keeps the `cmp w, #9` of both values
// (the "0%d" against "%d" choice of the inlined addNumber2keta). Forms measured against the game: two plain `static const u8[12]` (also u32 or non-const) are folded by InstCombine
// (FoldCmpLoadFromIndexedGlobal: 156 instructions, no compare); one `[2][12]` table or a struct of two arrays keeps the compares but shares one base (`add x22, x8, w20, uxtw`, the second
// table at [x22, #12], 160 instructions); one struct per table (a GEP with a constant field index) gives the game's code. The values are read into locals before the voice name is built: the
// game loads the group before the strlen of the voice string and the number before the first strcat (read in the argument the function has 160 instructions and 63 differing lines).
GAME_VOICE_HANDLE *GfSalvageVoice::playVoice(GF_OBJ_HANDLE *handle, CV_SALVAGE voice) {
  DataParamAcc acc(handle);
  if (acc.getObjType() == OBJECT_TYPE_PC && acc.getValidDriverId() == DRIVER_UNKNOWN_1) {
    // Inferred role: one table of the voice numbers, indexed by the salvage voice; original type name unknown.
    struct unknown009 {
      u8 unknown00[12];
    };
    static const unknown009 GROUP = {{60, 60, 60, 60, 60, 50, 60, 60, 60, 60, 60, 60}};
    static const unknown009 NUMBER = {{1, 2, 3, 4, 5, 1, 6, 7, 8, 9, 10, 11}};
    u32 group = GROUP.unknown00[voice];
    u32 number = NUMBER.unknown00[voice];
    mm::mtl::FixStr<16> name;
    name = acc.getVoiceStr();
    GfVoiceName::addNumber2keta(name, group);
    GfVoiceName::addNumber2keta(name, 1);
    GfVoiceName::addNumber2keta(name, number);
    ParamObj object = {handle, 0, 0};
    return GfGameVoice::playVoice(object, name.c_str(), CV_PRIO_UNKNOWN_1);
  }
  return nullptr;
}

GAME_VOICE_HANDLE *GfSalvageVoice::playResultVoice(GF_OBJ_HANDLE *handle, CV_SALVAGE_RESULT voice) {
  DataParamAcc acc(handle);
  if (acc.getObjType() == OBJECT_TYPE_PC && acc.getValidDriverId() == DRIVER_UNKNOWN_1) {
    mm::mtl::FixStr<16> name;
    name = acc.getVoiceStr();
    GfVoiceName::addNumber2keta(name, 60);
    GfVoiceName::addNumber2keta(name, 1);
    GfVoiceName::addNumber2keta(name, voice + 12);
    ParamObj object = {handle, 0, 0};
    return GfGameVoice::playVoice(object, name.c_str(), CV_PRIO_UNKNOWN_1);
  }
  return nullptr;
}

GAME_VOICE_HANDLE *GfFieldVoice::playVoice(GF_OBJ_HANDLE *handle, CV_FIELD voice, CV_PRIO priority) {
  ParamObj object = {handle, 0, 0};
  return playVoice(object, voice, priority);
}

GAME_VOICE_HANDLE *GfFieldVoice::playVoice(u32 type, u32 id, CV_FIELD voice, CV_PRIO priority) {
  ParamObj object = {unknown020, type, id};
  return playVoice(object, voice, priority);
}

GAME_VOICE_HANDLE *GfFieldVoice::playVoice(const ParamObj &object, CV_FIELD voice, CV_PRIO priority) {
  DataParamAcc acc(object);
  if (acc.getObjType() == OBJECT_TYPE_PC || acc.getObjType() == OBJECT_TYPE_BLADE) {
    u32 middle = unknown001[voice];
    int variation;
    const u8 *numbers;
    if (acc.getObjType() == OBJECT_TYPE_PC) {
      variation = ml::mtRand(unknown002[voice]);
      numbers = unknown003;
    } else {
      variation = ml::mtRand(unknown004[voice]);
      numbers = unknown005;
    }
    u32 number = numbers[voice];
    mm::mtl::FixStr<16> name;
    name = acc.getVoiceStr();
    GfVoiceName::addNumber2keta(name, number);
    GfVoiceName::addNumber2keta(name, middle + 1);
    GfVoiceName::addNumber2keta(name, variation + 1);
    if (strcmp(acc.getVoiceStr(), "15") == 0) {
      name += "a";
    }
    return GfGameVoice::playVoice(object, name.c_str(), priority);
  }
  return nullptr;
}

GAME_VOICE_HANDLE *GfFieldVoice::playVoice(const ParamObj &object, CV_FIELD voice, u32 middle, u32 variation, CV_PRIO priority) {
  DataParamAcc acc(object);
  if (acc.getObjType() == OBJECT_TYPE_PC || acc.getObjType() == OBJECT_TYPE_BLADE) {
    const u8 *numbers = acc.getObjType() == OBJECT_TYPE_PC ? unknown003 : unknown005;
    u32 number = numbers[voice];
    mm::mtl::FixStr<16> name;
    name = acc.getVoiceStr();
    GfVoiceName::addNumber2keta(name, number);
    GfVoiceName::addNumber2keta(name, middle + 1);
    GfVoiceName::addNumber2keta(name, variation + 1);
    if (strcmp(acc.getVoiceStr(), "15") == 0) {
      name += "a";
    }
    u32 id = acc.getObjType() == OBJECT_TYPE_PC ? acc.getValidDriverId() : acc.getValidBdatId();
    return GfGameVoice::playVoice(acc.getObjType(), id, name.c_str(), priority);
  }
  return nullptr;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfGameVoice>::~PtrSingleton();
template mm::mtl::FixedList<gf::VoiceInfo *, 6>::iterator mm::mtl::FixedList<gf::VoiceInfo *, 6>::erase(mm::mtl::FixedList<gf::VoiceInfo *, 6>::iterator it);
