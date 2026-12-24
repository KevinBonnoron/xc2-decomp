#include <stddef.h>
#include <string.h>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_mem_handle_allocator.h"
#include "ml/critical_section.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "types.h"

namespace ml {
class WinProc;
class Scn;
} // namespace ml

namespace idcoli {

bool IDColiManager::getGrandAABB(mm::Vec3 &max, mm::Vec3 &min) const {
  max = mm::Vec3(-10000.0f, -10000.0f, -10000.0f);
  min = mm::Vec3(10000.0f, 10000.0f, 10000.0f);
  IDColiObj *object = unknown08[0].m_head;
  if (object != nullptr) {
    for (; object != nullptr; object = object->unknown10) {
      static_cast<IDColiObjGrand *>(object)->getGrandAABB(max, min);
    }

    return true;
  }

  max = mm::Vec3(100.0f, 100.0f, 100.0f);
  min = mm::Vec3(-100.0f, -100.0f, -100.0f);
  return false;
}

ml::CriticalSection &IDColiManager::getCriticalSection() {
  static ml::CriticalSection sect;
  return sect;
}

IDColiMemHandleAllocator::IDColiMemHandleAllocator() {}

IDColiMemHandleAllocator::IDColiMemHandleAllocator(mtl::ALLOC_HANDLE handle) : m_memHandle(handle) {}

void IDColiMemHandleAllocator::setMemHandle(mtl::ALLOC_HANDLE handle) { m_memHandle = handle; }

mtl::ALLOC_HANDLE IDColiMemHandleAllocator::getMemHandle() const { return m_memHandle; }

void *IDColiMemHandleAllocator::allocate(size_t size, size_t alignment) { return mtl::MemManager::allocate(m_memHandle, size, alignment, false, "no name", 0); }

void IDColiMemHandleAllocator::deallocate(void *pointer) {
  if (pointer != nullptr) {
    mtl::MemManager::deallocate(pointer, 0, false);
  }
}

IDColiManager::IDColiManager(ml::Scn *scn, mtl::ALLOC_HANDLE handle, u32 size) {
  m_ALLOC_HANDLE = mtl::ALLOC_HANDLE();
  m_ALLOC_HANDLE = mtl::MemManager::create(handle, size, "Collision", false);
  m_allocator.setMemHandle(m_ALLOC_HANDLE);
  memset(unknown08, 0, sizeof(unknown08) + sizeof(unknown48) + sizeof(unknown68) + sizeof(unknown88) + sizeof(unknowna8) + sizeof(_c8));
  s_nDebIdx = 0;
  s_nStkIdx = 1;
  m_subNum = 0;
  unknownd8[0] = nullptr;
  unknownd8[1] = nullptr;
  unknownd8[0] = new (m_ALLOC_HANDLE) IDColiTreeTop();
  unknownd8[1] = new (m_ALLOC_HANDLE) IDColiTreeTop();
  m_gblIdTbl = static_cast<u32 *>(mtl::MemManager::allocate(m_ALLOC_HANDLE, 0x400, 0x20, false, "no name", 0));
  memset(m_gblIdTbl, 0, 0x400);
}

IDColiManager::~IDColiManager() {
  release();
  if (m_gblIdTbl != nullptr) {
    mtl::MemManager::deallocate(m_gblIdTbl, 0, false);
    m_gblIdTbl = nullptr;
  }
  if (unknownd8[0] != nullptr) {
    delete unknownd8[0];
    unknownd8[0] = nullptr;
  }
  if (unknownd8[1] != nullptr) {
    delete unknownd8[1];
    unknownd8[1] = nullptr;
  }
  if (m_ALLOC_HANDLE.isValid()) {
    mtl::MemManager::erase(m_ALLOC_HANDLE);
    m_ALLOC_HANDLE = mtl::ALLOC_HANDLE();
  }
}

void IDColiManager::release() {
  for (int i = 0; i < 2; i++) {
    unknown48[i].unknown004();
    unknown68[i].unknown004();
    unknown88[i].unknown004();
    unknowna8[i].unknown004();
  }

  for (int i = 0; i < 4; i++) {
    unknown08[i].unknown004();
  }
}

void IDColiManager::update() {
  addDelUpdate();
  for (int i = 0; i < 4; i++) {
    updateList(unknown08[i]);
  }
}

void IDColiManager::addDelUpdate() {
  addList(unknown08[0], unknown48[s_nDebIdx], false);
  addList(unknown08[1], unknown68[s_nDebIdx], true);
  addList(unknown08[2], unknown88[s_nDebIdx], true);
  addList(unknown08[3], unknowna8[s_nDebIdx], false);
  delList(unknown08[0], false);
  delList(unknown08[1], true);
  delList(unknown08[2], true);
  delList(unknown08[3], false);
}

void IDColiManager::objUpdate() {
  for (int i = 0; i < 4; i++) {
    updateList(unknown08[i]);
  }
}

void IDColiManager::consistentUpdate() {
  unknownd8[0]->begin();
  unknownd8[1]->begin();
  updateConsistentList(unknown08[1]);
  updateConsistentList(unknown08[2]);
  unknownd8[0]->end();
  unknownd8[1]->end();
}

void IDColiManager::tail() {
  s_nDebIdx = s_nDebIdx == 0;
  s_nStkIdx = s_nDebIdx == 0;
}

IDColiObj *IDColiManager::createColiGrand(const void *binary) {
  ml::CS cs(getCriticalSection());
  IDColiObjGrand *object = new (m_ALLOC_HANDLE) IDColiObjGrand();
  object->createGrand(m_ALLOC_HANDLE, binary);
  unknown48[s_nStkIdx].unknown001(object);
  return object;
}

IDColiObj *IDColiManager::createColiCharacter() {
  ml::CS cs(getCriticalSection());
  IDColiObjCharCheck *object = new (m_ALLOC_HANDLE) IDColiObjCharCheck(unknownd8[0]);
  unknown68[s_nStkIdx].unknown001(object);
  return object;
}

IDColiObj *IDColiManager::createColiPhantom() {
  ml::CS cs(getCriticalSection());
  IDColiObjPhantomCheck *object = new (m_ALLOC_HANDLE) IDColiObjPhantomCheck(unknownd8[1]);
  unknown88[s_nStkIdx].unknown001(object);
  return object;
}

IDColiObj *IDColiManager::createColiGrdChar() {
  ml::CS cs(getCriticalSection());
  IDColiObjGrdChar *object = new (m_ALLOC_HANDLE) IDColiObjGrdChar();
  unknowna8[s_nStkIdx].unknown001(object);
  return object;
}

// The removal from the source list is ColiLinkList::unknown003 written out: with the call this function is 104 instructions against the game's 98.
void IDColiManager::addList(ColiLinkList<IDColiObj> &list, ColiLinkList<IDColiObj> &source, bool isSweep) {
  IDColiObj *object = source.m_head;
  while (object != nullptr) {
    IDColiObj *prev = object->unknown08;
    IDColiObj *next = object->unknown10;
    if (prev == nullptr) {
      if (next == nullptr) {
        source.m_head = nullptr;
        source.m_tail = nullptr;
      } else {
        source.m_head = next;
        next->unknown08 = nullptr;
      }
    } else if (next == nullptr) {
      source.m_tail = prev;
      prev->unknown10 = nullptr;
    } else {
      prev->unknown10 = next;
      object->unknown10->unknown08 = object->unknown08;
    }
    object->unknown08 = nullptr;
    object->unknown10 = nullptr;

    if (isSweep) {
      static_cast<IDColiObjBase *>(object)->sweepPush(static_cast<IDColiObjBase *>(getUseObject(list)));
    }

    if (list.m_tail == nullptr) {
      list.m_head = object;
      list.m_tail = object;
      object->unknown08 = nullptr;
    } else {
      list.m_tail->unknown10 = object;
      object->unknown08 = list.m_tail;
      list.m_tail = object;
    }
    object->unknown10 = nullptr;
    object = next;
  }

  source = ColiLinkList<IDColiObj>();
}

void IDColiManager::updateConsistentList(ColiLinkList<IDColiObj> &list) {
  for (int i = 0; i < 4; i++) {
    bool isUpdated = false;
    for (IDColiObj *object = list.m_head; object != nullptr; object = object->unknown10) {
      isUpdated |= object->SweepAndPruneUpdate();
    }
    if (!isUpdated) {
      break;
    }
  }

  IDColiObjBase *object = static_cast<IDColiObjBase *>(getUseObject(list));
  for (int axis = 0; axis < 2; axis++) {
    IDColiObjBase *last = object;
    while (last != nullptr) {
      IDColiObjBase *next = last->unknown198[axis];
      if (next == nullptr) {
        break;
      }
      last = next;
    }
    for (; last != nullptr; last = last->unknown188[axis]) {
      last->sweepTreeMax(static_cast<IdSweepAxisType>(axis), static_cast<IdVectorAxisType>(axis));
    }
  }

  for (IDColiObj *object = list.m_head; object != nullptr; object = object->unknown10) {
    object->consistentUpdate();
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: idcoli::IDColiManager::delList (0x71008d24a0). Tried without it: the member read, a ternary or an if at the use, a reference and a derived-class access (2 words).
static inline IDColiObj *getNextObject(IDColiObj *object) { return object != nullptr ? object->unknown10 : nullptr; }

void IDColiManager::delList(ColiLinkList<IDColiObj> &list, bool isSweep) {
  IDColiObj *object = list.m_head;
  while (object != nullptr) {
    if (!object->isDeleteCall()) {
      if (object->unknown18 & 4) {
        if (!(object->unknown1c & 0x80)) {
          if (isSweep) {
            static_cast<IDColiObjBase *>(object)->sweepPop();
            static_cast<IDColiObjBase *>(object)->releaseDefTree();
          }
          object->unknown1c |= 0x80;
        }
      } else if (object->unknown1c & 0x80) {
        if (isSweep) {
          static_cast<IDColiObjBase *>(object)->sweepPush(static_cast<IDColiObjBase *>(getUseObject(list)));
        }
        object->unknown1c &= ~0x80;
      }
      object = object->unknown10;
      continue;
    }

    IDColiObj *next = getNextObject(object);
    if (isSweep) {
      static_cast<IDColiObjBase *>(object)->sweepPop();
      static_cast<IDColiObjBase *>(object)->releaseDefTree();
    }
    list.unknown003(object);
    delete object;
    object = next;
  }
}

IDColiObj *IDColiManager::getUseObject(ColiLinkList<IDColiObj> &list) {
  for (IDColiObj *object = list.m_head; object != nullptr; object = object->unknown10) {
    if (!object->isDeleteCall() && !(object->unknown18 & 4) && !(object->unknown1c & 0x80)) {
      return object;
    }
  }

  return nullptr;
}

bool IDColiObj::isDeleteCall() const { return (unknown1c & (1 << IDColiManager::s_nDebIdx)) != 0; }

void IDColiManager::updateList(ColiLinkList<IDColiObj> &list) {
  for (IDColiObj *object = list.m_head; object != nullptr; object = object->unknown10) {
    object->update();
  }
}

void IDColiManager::poolUpdate(void *object) { static_cast<IDColiObj *>(object)->update(); }

int IDColiManager::isGblId(u32 id) { return m_gblIdTbl[id >> 5] & (1 << (id & 31)); }

void IDColiManager::setGblId(u32 id, bool isClear) {
  if (isClear) {
    m_gblIdTbl[id >> 5] &= ~(1 << (id & 31));
  } else {
    m_gblIdTbl[id >> 5] |= 1 << (id & 31);
  }
}

void *IDColiManager::getGblIdTbl() { return m_gblIdTbl; }

void IDColiManager::openDebugWindow(ml::WinProc *window) {}

void IDColiManager::debugDrawCharacter(bool isDraw) {}

void IDColiManager::debugDrawGrand(bool isDraw) {}

void IDColiManager::debugDrawPhantom(bool isDraw) {}

} // namespace idcoli
