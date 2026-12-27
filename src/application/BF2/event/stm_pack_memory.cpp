#include "event/stm_pack_memory.h"

#include "event/memory_manager.h"
#include "mm_mtl/singleton.h"
#include "mtl/mem_manager.h"

namespace event {

StmPackMemory::StmPackMemory(mtl::ALLOC_HANDLE handle)
    : unknown08(0), m_ALLOC_HANDLE(handle), unknown10(nullptr), unknown18(0), unknown20(0), unknown28(0), unknown5838(0), unknown5840(0), unknown5848(0), unknown5850(0), unknown5858(0),
      unknown58e8(0), unknown58f0(0) {}

void StmPackMemory::loadStream(const char *name, const char *headerPath, const char *dataPath) {
  Stream *stream = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle()) Stream(name);
  stream->m_stmPackHeader.create(m_ALLOC_HANDLE, headerPath);
  stream->m_stmPackData.create(dataPath);
  unknown5860.push_back(stream);
}

void StmPackMemory::changeStream(const char *name) {
  for (size_t i = 0; i < unknown5860.size(); i++) {
    if (__builtin_strcmp(unknown5860[i]->unknown00.c_str(), name) == 0) {
      unknown58f0 = i;
      return;
    }
  }
}

void StmPackMemory::stopStream() { unknown08 |= FLAG_UNKNOWN_2; }

bool StmPackMemory::isBusy() {
  for (size_t i = 0; i < unknown5860.size(); i++) {
    if (unknown5860[i]->m_stmPackData.isBusy()) {
      return true;
    }
  }
  return false;
}

StmPackMemory::~StmPackMemory() {
  unknown5838 = 0;
  unknown20 = 0;
  unknown28 = 0;
  unknown30.clear();
  mtl::MemManager::deallocate(unknown10, 0, false);
  for (size_t i = 0; i < unknown5860.size(); i++) {
    Stream *stream = unknown5860[i];
    stream->m_stmPackData.destroy();
    stream->m_stmPackHeader.destroy();
    delete stream;
  }
  unknown5860.clear();
}

void StmPackMemory::update() {
  if (!(unknown08 & FLAG_UNKNOWN_0)) {
    for (size_t i = 0; i < unknown5860.size(); i++) {
      if (unknown5860[i]->m_stmPackHeader.isLoading()) {
        return;
      }
    }
    if (!getCurrentStream()->m_stmPackData.open()) {
      return;
    }
    unknown18 = mtl::MemManager::maxAllocSize(m_ALLOC_HANDLE) / PAGE_UNKNOWN_4096 - 2;
    unknown10 = mtl::MemManager::allocate(m_ALLOC_HANDLE, unknown18 * PAGE_UNKNOWN_4096, PAGE_UNKNOWN_4096, false, "no name", 0);
    unknown08 |= FLAG_UNKNOWN_0;
  }
  if (!(unknown08 & FLAG_UNKNOWN_0)) {
    return;
  }
  freeCut();
  if (unknown08 & FLAG_UNKNOWN_1) {
    if (waitCut()) {
      unknown08 &= ~FLAG_UNKNOWN_1;
    }
  } else if (!(unknown08 & FLAG_UNKNOWN_2)) {
    if (loadCut()) {
      unknown08 |= FLAG_UNKNOWN_1;
    }
  }
}

void StmPackMemory::freeCut() {
  if (unknown30.empty()) {
    return;
  }
  StmPackRes &res = unknown30.front();
  if (!(res.unknown04 & StmPackRes::FLAG_UNKNOWN_1) || res.unknown00 > 0 || (res.unknown08 >= 0 && res.unknown08-- != 0)) {
    if (res.unknown50 >= unknown58f0) {
      return;
    }
  }
  size_t lastPage = res.unknown40;
  unknown30.erase(unknown30.begin());
  if (unknown30.empty()) {
    unknown20 = lastPage;
  } else {
    unknown20 = unknown30.front().unknown38;
  }
}
void StmPackMemory::loadCut(void *buffer, size_t size, size_t firstFile, size_t lastFile, size_t firstPage, size_t lastPage, int prio) {
  size_t dataOfs = getLoadStream()->m_stmPackHeader.getDataOfs(firstFile);
  getLoadStream()->m_stmPackData.read(buffer, size, dataOfs);
  StmPackRes res(buffer, size, dataOfs, firstFile, lastFile, firstPage, lastPage, prio, unknown5858, unknown58e8);
  unknown5858++;
  unknown30.push_back(res);
}

bool StmPackMemory::loadCut(void *buffer, size_t size, size_t firstPage, size_t &nextPage) {
  if (!getLoadStream()->m_stmPackData.isSuccess()) {
    return false;
  }
  size_t firstFile = unknown5838;
  u32 prio = getLoadStream()->m_stmPackHeader.getPrio(unknown5838);
  size_t dataOfs = getLoadStream()->m_stmPackHeader.getDataOfs(unknown5838);
  size_t cutSize = getLoadStream()->m_stmPackHeader.getDataSize(unknown5838);
  unknown5848 = cutSize;
  unknown5850 = size;
  if (cutSize >= size) {
    return false;
  }
  size_t count = getLoadStream()->m_stmPackHeader.getCount();
  for (size_t i = unknown5838 + 1; i < count; i++) {
    if (prio != getLoadStream()->m_stmPackHeader.getPrio(i)) {
      break;
    }
    size_t dataSize = getLoadStream()->m_stmPackHeader.getDataOfs(i) + getLoadStream()->m_stmPackHeader.getDataSize(i) - dataOfs;
    if (size <= dataSize) {
      break;
    }
    unknown5838 = i;
    cutSize = dataSize;
  }
  size_t lastPage = firstPage + cutSize / PAGE_UNKNOWN_4096 + 1;
  loadCut(buffer, cutSize, firstFile, unknown5838, firstPage, lastPage, prio);
  nextPage = lastPage;
  unknown5838++;
  return true;
}

bool StmPackMemory::waitCut() {
  if (getLoadStream()->m_stmPackData.isBusy()) {
    return false;
  }
  for (size_t i = 0; i < unknown30.size(); i++) {
    unknown30[i].loadCompleate();
  }
  if (unknown5838 < getLoadStream()->m_stmPackHeader.getCount()) {
    unknown5840 = getLoadStream()->m_stmPackHeader.getPrio(unknown5838);
  } else {
    unknown5840 = 9999999;
  }
  return true;
}

void StmPackMemory::render(const mm::Rect<int> &rect, f32 frame) {}

void *StmPackMemory::adr(const char *path, size_t *size) {
  for (StmPackRes *res = unknown30.begin(); res != unknown30.end(); res++) {
    if (res->isLoading() || res->unknown50 != unknown58f0) {
      continue;
    }
    for (size_t i = res->unknown28; i <= res->unknown30; i++) {
      if (__builtin_strcmp(path, getCurrentStream()->m_stmPackHeader.getPath(i)) == 0) {
        res->unknown00++;
        if (size != nullptr) {
          *size = getCurrentStream()->m_stmPackHeader.getDataSize(i);
        }
        return res->getFileAdr(getCurrentStream()->m_stmPackHeader.getDataOfs(i));
      }
    }
  }
  return nullptr;
}

void StmPackMemory::free(void *adr, int frame) {
  for (StmPackRes *res = unknown30.begin(); res != unknown30.end(); res++) {
    if (res->isLoading()) {
      continue;
    }
    if (reinterpret_cast<size_t>(res->unknown10) <= reinterpret_cast<size_t>(adr) && reinterpret_cast<size_t>(adr) < res->unknown18 + reinterpret_cast<size_t>(res->unknown10)) {
      res->unknown04 |= StmPackRes::FLAG_UNKNOWN_1;
      res->unknown00--;
      return;
    }
  }
}

bool StmPackMemory::isFailure() const { return getLoadStream()->m_stmPackHeader.isFailure() || getLoadStream()->m_stmPackData.isFailure(); }

// The symbol at 0x71000a4ec8 reads +0x58e8, +0x58f0 and +0x5840;
// check confirms the code match, while the original member names remain unknown.
bool StmPackMemory::isLoadingPrio(f32 prio) const {
  if (unknown58e8 <= unknown58f0) {
    if (static_cast<f32>(unknown5840) <= prio) {
      return true;
    }
  }
  return false;
}

bool StmPackMemory::loadCut() {
  size_t count = getLoadStream()->m_stmPackHeader.getCount();
  if (unknown5838 < count) {
    size_t loadPage = unknown28;
    size_t freePage = unknown20;
    size_t maxPage = unknown18;
    if (freePage > loadPage) {
      if (static_cast<int>(freePage) > static_cast<int>(loadPage) &&
          loadCut(static_cast<u8 *>(unknown10) + loadPage * PAGE_UNKNOWN_4096, (freePage - loadPage) * PAGE_UNKNOWN_4096 - PAGE_UNKNOWN_4096, loadPage, unknown28)) {
        return true;
      }
    } else {
      if (static_cast<int>(maxPage) >= static_cast<int>(loadPage) &&
          loadCut(static_cast<u8 *>(unknown10) + loadPage * PAGE_UNKNOWN_4096, (maxPage - loadPage) * PAGE_UNKNOWN_4096, loadPage, unknown28)) {
        return true;
      }
      if (static_cast<int>(freePage) > 0 && loadCut(unknown10, freePage * PAGE_UNKNOWN_4096 - PAGE_UNKNOWN_4096, 0, unknown28)) {
        return true;
      }
    }
    return false;
  }
  if (unknown58e8 < unknown5860.size() - 1) {
    getLoadStream()->m_stmPackData.close();
    unknown5838 = 0;
    unknown5840 = 0;
    unknown58e8++;
    return getLoadStream()->m_stmPackData.open();
  }
  unknown5840 = 9999999;
  return false;
}

} // namespace event
