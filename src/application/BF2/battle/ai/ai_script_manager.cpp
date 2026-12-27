// Original file name inferred from the ai manager sources: the game calls AiScriptManager out of line.
#include <string.h>

#include "battle/ai/ai_manager.h"
#include "gf/script/gf_script_manager.h"
#include "mm_mtl/fixed_list.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace ai {

void AiScriptManager::_clear() {
  for (u32 i = 0; i < unknown003; i++) {
    _end(i);
  }
}

void AiScriptManager::_update() {
  for (u32 i = 0; i < unknown003; i++) {
    switch (unknown08[i].unknown0c) {
    case UNKNOWN001_UNKNOWN_1:
      _start(i);
      break;
    case UNKNOWN001_UNKNOWN_2:
      _load(i);
      break;
    case UNKNOWN001_UNKNOWN_4:
      _end(i);
      break;
    case UNKNOWN001_UNKNOWN_5:
      _reload(i);
      break;
    default:
      break;
    }
  }
}

void AiScriptManager::_start(int index) {
  if (gf::GfScriptManager::get() == nullptr) {
    return;
  }
  unknown08[index].unknown0c = UNKNOWN001_UNKNOWN_2;
  gf::GfScriptManager::loadScript(_getScriptType(index), unknown08[index].unknown00);
}

void AiScriptManager::_load(int index) {
  if (gf::GfScriptManager::get() == nullptr) {
    return;
  }
  u32 slot = _getScriptType(index);
  if (!gf::GfScriptManager::isScriptLoaded(slot)) {
    return;
  }
  if (!gf::GfScriptManager::isScriptActive(slot)) {
    gf::GfScriptManager::startScript(slot);
  }
  unknown08[index].unknown0c = UNKNOWN001_UNKNOWN_3;
}

void AiScriptManager::_reload(int index) {
  if (gf::GfScriptManager::get() == nullptr) {
    return;
  }
  u32 slot = _getScriptType(index);
  if (!gf::GfScriptManager::isScriptLoaded(slot)) {
    return;
  }
  gf::GfScriptManager::destroyScript(slot);
  unknown08[index].unknown0c = UNKNOWN001_UNKNOWN_1;
}

void AiScriptManager::_end(int index) {
  if (gf::GfScriptManager::get() == nullptr) {
    return;
  }
  unknown08[index].unknown00 = nullptr;
  unknown08[index].unknown08 = 0;
  unknown08[index].unknown0c = UNKNOWN001_UNKNOWN_0;
  gf::GfScriptManager::destroyScript(_getScriptType(index));
}

int AiScriptManager::_getScriptType(int index) { return index + gf::SCRIPT_SLOT_UNKNOWN_36; }

int AiScriptManager::_searchData(const char *name) {
  for (int i = 0; i < static_cast<int>(unknown003); i++) {
    if (unknown08[i].unknown0c != UNKNOWN001_UNKNOWN_0 && strcmp(unknown08[i].unknown00, name) == 0) {
      return i;
    }
  }
  return -1;
}

// The game folds the search into one loop (12 instructions); an early return emits 16.
int AiScriptManager::_searchEmpty() {
  int index = -1;
  for (int i = 0; i < static_cast<int>(unknown003); i++) {
    bool isEmpty = unknown08[i].unknown0c == UNKNOWN001_UNKNOWN_0;
    index = isEmpty ? i : index;
    if (isEmpty) {
      break;
    }
  }
  return index;
}

void AiScriptDataManager::init() { getPtr()->_init(); }

void AiScriptDataManager::destroy() { getPtr()->unknown08.clear(); }

void AiScriptDataManager::update(const fw::UpdateInfo &) {}

void AiScriptManager::init() {}

void AiScriptManager::destroy() { getPtr()->_clear(); }

void AiScriptManager::update(const fw::UpdateInfo &) { getPtr()->_update(); }

// Inferred role: the script slot of an index; no game symbol (inlined in start and end), original name unknown. start (0x710000388c) and end
// (0x7100003a48) inline _searchData and then address the found slot from the loop pointer, which sits on the state field (`ldr w8, [x21]`, count
// at `[x21, #-4]`). Written with `manager->unknown08[index]` at every use LSR anchors that pointer on the count field instead (start 73 insns
// against the game's 74, end 61 against 63, first difference +0x70: `ldr w8, [x21, #4]` in the loop and `ldp w8, w9, [x21]` in the found
// path). The IR of both forms is identical; only the order of the element GEP changes the use list that LSR reads. As a helper that returns the
// slot (start: every use, end: every use but the name store of the cleared slot, which through the helper anchors on the count field again: 61) the
// two functions match. A getter that returns the state by value or a reference to the state field alone, a switch on the state and `if`/`else`
// forms of the found path all give the same 73 and 61.
static AiScriptManager::unknown002 &unknown004(AiScriptManager *manager, int index) { return manager->unknown08[index]; }

bool AiScriptManager::start(const char *name) {
  AiScriptManager *manager = getPtr();
  int index = manager->_searchData(name);
  if (index == -1) {
    index = manager->_searchEmpty();
    if (index == -1) {
      return false;
    }
    unknown004(manager, index).unknown00 = name;
    unknown004(manager, index).unknown08 = 1;
    unknown004(manager, index).unknown0c = UNKNOWN001_UNKNOWN_1;
    return true;
  }
  unknown004(manager, index).unknown08++;
  if (unknown004(manager, index).unknown0c == UNKNOWN001_UNKNOWN_4) {
    unknown004(manager, index).unknown0c = UNKNOWN001_UNKNOWN_2;
  }
  return true;
}

bool AiScriptManager::end(const char *name) {
  AiScriptManager *manager = getPtr();
  int index = manager->_searchData(name);
  if (index == -1) {
    return false;
  }
  unknown004(manager, index).unknown08--;
  if (unknown004(manager, index).unknown08 > 0) {
    return true;
  }
  if (unknown004(manager, index).unknown0c == UNKNOWN001_UNKNOWN_1) {
    unknown004(manager, index).unknown08 = 0;
    unknown004(manager, index).unknown0c = UNKNOWN001_UNKNOWN_0;
    manager->unknown08[index].unknown00 = nullptr;
    return true;
  }
  unknown004(manager, index).unknown0c = UNKNOWN001_UNKNOWN_4;
  return true;
}

bool AiScriptManager::reload(const char *name) {
  AiScriptManager *manager = getPtr();
  int index = manager->_searchData(name);
  if (index == -1) {
    return false;
  }
  if (manager->unknown08[index].unknown0c != UNKNOWN001_UNKNOWN_2 && manager->unknown08[index].unknown0c != UNKNOWN001_UNKNOWN_3) {
    return false;
  }
  manager->unknown08[index].unknown0c = UNKNOWN001_UNKNOWN_5;
  return true;
}

} // namespace ai

// The game builds this file in the same unit: AiScriptDataManager::_init (0x7100003134) sits between init (0x7100003080) and destroy (0x71000032ac) of this file.
#include "ai_script_data_manager.cpp"
