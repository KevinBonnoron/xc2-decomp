#include "framework/script/script_manager.h"

#include <sched.h>
#include <string.h>

#include "dr/dr_man.h"
#include "ml/dev_file_th.h"
#include "ml/path_util.h"
#include "mm_mtl/fixstr.h"
#include "types.h"
#include "vm/vm.h"

namespace fw {

ScriptInfo::ScriptInfo() : unknown08(nullptr), unknown10(0), unknown21c(-1), unknown220(nullptr), unknown228(STATE_UNKNOWN_0), unknown22c(0), unknown230(nullptr), m_scriptManager(nullptr) {}

ScriptInfo::~ScriptInfo() { destroy(); }

void ScriptInfo::destroy() {
  if (isLinked()) {
    unlink();
  } else if (unknown220 != nullptr) {
    ml::DevFileTh::cancel(unknown220, false);
    unknown220 = nullptr;
  }

  clear();
}

void ScriptInfo::initialize(ScriptManager *manager, int type, void *vm, u32 size) {
  clear();
  this->unknown08 = vm;
  this->unknown10 = size;
  this->m_scriptManager = manager;
  this->unknown21c = type;
}

void ScriptInfo::clear() {
  unknown14.clear();
  unknown118.clear();
  unknown228 = STATE_UNKNOWN_0;
  unknown22c = 0;
  unknown220 = nullptr;
}

void ScriptInfo::unlink() {
  if ((unknown22c & FLAG_UNKNOWN_3) != 0 && unknown08 != nullptr) {
    unknown22c &= ~FLAG_UNKNOWN_3;
    vmUnlink(unknown08);
  }
}

void ScriptInfo::load(const mm::mtl::FixStr<256> &path, ml::FILE_PRIO priority) {
  if (strcmp(path.c_str(), unknown14.c_str()) == 0) {
    relink();
    return;
  }
  destroy();
  // Evidence: after the zero run of the clear() inlined in destroy(), the game (0x710019d0ac) stores the two FixStr lengths and a separate `str wzr` of
  // the flags before it builds the DevFileParamTh. A second clear() merges the flags into the zero run (130 instructions); these statements give 131.
  unknown14.clear();
  unknown118.clear();
  unknown22c = 0;
  ml::DevFileParamTh param;
  param.unknown40 = unknown08;
  param.unknown48 = unknown10;
  param.unknown00 = path.c_str();
  param.unknown68 = priority;
  param.unknown60 = this;
  unknown220 = ml::DevFileTh::readFile(param);
  if (unknown220 != nullptr) {
    unknown14 = path;
    const char *name = ml::PathUtil::getFilePtrFromPath(path.c_str());
    if (name != nullptr) {
      unknown118 = name;
    } else {
      unknown118 = path.c_str();
    }
    unknown001(FLAG_UNKNOWN_0);
    unknown228 = STATE_UNKNOWN_1;
  }
}

void ScriptInfo::loadFromMemory(const mm::mtl::FixStr<256> &path, const char *data, size_t size) {
  if (strcmp(path.c_str(), unknown14.c_str()) == 0) {
    relink();
    memcpy(unknown08, data, size);
    return;
  }
  destroy();
  unknown14 = path;
  const char *name = ml::PathUtil::getFilePtrFromPath(path.c_str());
  if (name != nullptr) {
    unknown118 = name;
  } else {
    unknown118 = path.c_str();
  }
  unknown22c &= ~(FLAG_UNKNOWN_0 | FLAG_UNKNOWN_3 | FLAG_UNKNOWN_5);
  memcpy(unknown08, data, size);
  unknown001(FLAG_UNKNOWN_1);
  unknown228 = STATE_UNKNOWN_1;
}

void ScriptInfo::relink() {
  unlink();
  unknown22c = (unknown22c & ~(FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2 | FLAG_UNKNOWN_3 | FLAG_UNKNOWN_5)) | FLAG_UNKNOWN_1;
  unknown228 = STATE_UNKNOWN_1;
}

void ScriptInfo::execute() {
  if (unknown08 == nullptr) {
    return;
  }
  if (unknown228 == STATE_UNKNOWN_1) {
    waitLoad();
  } else if (unknown228 == STATE_UNKNOWN_2) {
    update();
  }
}

void ScriptInfo::start() {
  if ((unknown22c & FLAG_UNKNOWN_2) != 0) {
    return;
  }

  u32 previousFlags = unknown22c;
  unknown001(FLAG_UNKNOWN_2);
  if ((previousFlags & FLAG_UNKNOWN_1) != 0) {
    execute();
  }
}

void ScriptInfo::waitLoad() {
  if ((unknown22c & (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) == (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) {
    if ((unknown22c & FLAG_UNKNOWN_3) == 0 && vmLink(unknown08) != 0) {
      vmStart(unknown08);
      unknown001(FLAG_UNKNOWN_3 | FLAG_UNKNOWN_6);
      if (m_scriptManager != nullptr) {
        m_scriptManager->notifyEvent(unknown21c, static_cast<ScriptEventParam::State>(2));
      }
    }

    unknown228 = STATE_UNKNOWN_2;
  }
}

void ScriptInfo::update() {
  if (vmThreadIsFinish(unknown08) == 0) {
    return;
  }

  unknown22c &= ~FLAG_UNKNOWN_6;
  unknown228 = STATE_UNKNOWN_3;
  if (m_scriptManager != nullptr) {
    m_scriptManager->notifyEvent(unknown21c, static_cast<ScriptEventParam::State>(STATE_UNKNOWN_3));
  }
}

bool ScriptInfo::OnFileEvent(ml::EventFileTh *event) {
  if (unknown220 != event->unknown08) {
    return false;
  }
  s32 size = event->unknown30;
  unknown22c &= ~FLAG_UNKNOWN_0;
  if (event->type == ml::EventFileTh::TYPE_UNKNOWN_2 && size != 0) {
    unknown001(FLAG_UNKNOWN_1);
  } else {
    unknown001(FLAG_UNKNOWN_5);
  }
  unknown220 = nullptr;
  if (m_scriptManager != nullptr) {
    m_scriptManager->notifyEvent(unknown21c, static_cast<ScriptEventParam::State>(isLoaded()));
  }
  return true;
}

bool ScriptInfo::isLoaded() const { return (unknown22c & FLAG_UNKNOWN_1) != 0; }

bool ScriptInfo::isLoading() const { return (unknown22c & FLAG_UNKNOWN_0) != 0; }

bool ScriptInfo::isLoadErr() const { return (unknown22c & FLAG_UNKNOWN_5) != 0; }

void ScriptInfo::sleep() {
  if ((unknown22c & FLAG_UNKNOWN_6) != 0 && unknown08 != nullptr) {
    vmThreadSleepAll(unknown08);
  }
}

void ScriptInfo::wakeup() {
  if ((unknown22c & FLAG_UNKNOWN_6) != 0 && unknown08 != nullptr) {
    vmThreadWakeupAll(unknown08);
  }
}

bool ScriptInfo::isFinish() const { return unknown228 == STATE_UNKNOWN_3; }

bool ScriptInfo::isEmpty() const { return unknown228 == STATE_UNKNOWN_0; }

bool ScriptInfo::isActive() const { return (unknown22c & FLAG_UNKNOWN_6) != 0; }

} // namespace fw
