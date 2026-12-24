#include <stddef.h>
#include <string.h>

#include "device/dev_file_archiver.h"
#include "device/dev_file_dic_allocator.h"
#include "ml/work_root.h"
#include "mm_mtl/singleton.h" // IWYU pragma: keep
#include "mm_mtl/vector.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

bool DevFileArchiver::getFileInfo(MEDIA media, const char *path, FileInfoResult &result) const {
  const mm::mtl::FixedVector<unknown002 *, 16> &archives = unknown10[media].unknown08;
  for (unknown002 *const *it = archives.begin(); it != archives.end(); ++it) {
    const unknown002 *archive = *it;
    int index = archive->unknown190.unknown001(path);
    if (index >= 0) {
      result.unknown00 = media;
      result.unknown88 = archive->unknown1e8[index];
      result.unknown04 = archive->unknown84;
      return true;
    }
  }
  return false;
}

bool DevFileArchiver::enumFolderFiles(MEDIA media, const char *folder, mm::mtl::Vector<mm::mtl::FixStr<256>> &files, bool) const {
  files.clear();
  const mm::mtl::FixedVector<unknown002 *, 16> &archives = unknown10[media].unknown08;
  size_t size = 0;
  for (unknown002 *const *it = archives.begin(); it != archives.end(); ++it) {
    size += (*it)->unknown190.unknown38;
  }
  if (size == 0) {
    return false;
  }
  char key[1024];
  mm::mtl::Vector<DevFileDictionary<int, DevFileDicAllocator, -1, -2, true>::result_triple_type> results;
  results.setAllocator(mtl::MemManager::getAllocator(WorkRoot::getMemTMP()));
  results.resize(size);
  for (unknown002 *const *it = archives.begin(); it != archives.end(); ++it) {
    unknown002 *archive = *it;
    strcpy(key, folder);
    size_t length = strlen(folder);
    size_t num = archive->unknown190.commonPrefixPredict(folder, &results[0], results.size());
    for (size_t i = 0; i < num; i++) {
      archive->unknown190.unknown003(key + length, results[i].unknown08, results[i].unknown10);
      const unknown001 &entry = archive->unknown1e8[results[i].unknown00];
      if (entry.unknown14 != -1 && !(entry.unknown10 & 1)) {
        files.push_back(key);
      }
    }
  }
  return true;
}

bool DevFileArchiver::removeArchive(MEDIA media, const char *name) {
  mm::mtl::FixedVector<unknown002 *, 16> &archives = unknown10[media].unknown08;
  for (unknown002 **it = archives.begin(); it != archives.end(); ++it) {
    unknown002 *archive = *it;
    if (strcmp(archive->unknown00.c_str(), name) == 0) {
      delete archive;
      archives.erase(it);
      return true;
    }
  }
  return false;
}

DevFileDicAllocator::DevFileDicAllocator(mtl::ALLOC_HANDLE mem) : m_mem(mem) {}

void DevFileDicAllocator::setMemHandle(mtl::ALLOC_HANDLE mem) { m_mem = mem; }

void *DevFileDicAllocator::allocate(size_t size, size_t alignment) { return mtl::MemManager::allocate(m_mem, size, alignment, false, "no name", 0); }

void DevFileDicAllocator::deallocate(void *pointer) { mtl::MemManager::deallocate(pointer, 0, false); }

void *DevFileDicAllocator::reallocate(void *pointer, size_t size) {
  if (pointer != nullptr) {
    return mtl::MemManager::reallocate(pointer, size, false);
  }
  return mtl::MemManager::allocate(m_mem, size, 4, false, "no name", 0);
}

DevFileArchiver::DevFileArchiver(mtl::ALLOC_HANDLE mem) : m_ALLOC_HANDLE(mem), m_devFileDicAllocator(mem) { initialize(); }

void DevFileArchiver::initialize() {
  for (int i = 0; i < 8; i++) {
    unknown10[i].unknown00 = static_cast<MEDIA>(i);
    unknown10[i].unknown04 = true;
  }
}

DevFileArchiver::~DevFileArchiver() { finalize(); }

void DevFileArchiver::finalize() {
  for (int i = 0; i < 8; i++) {
    mm::mtl::FixedVector<unknown002 *, 16> &archives = unknown10[i].unknown08;
    for (unknown002 **it = archives.begin(); it != archives.end(); ++it) {
      delete *it;
    }
    archives.clear();
  }
}

} // namespace ml

template class ml::DevFileDictionary<int, ml::DevFileDicAllocator, -1, -2, true>;

template void ml::DevFileDictionary<int, ml::DevFileDicAllocator, -1, -2, true>::reallocArray(ninfo *&array, int size, int from);

template void ml::DevFileDictionary<int, ml::DevFileDicAllocator, -1, -2, true>::reallocArray(block *&array, int size, int from);

template void mm::mtl::Vector<ml::DevFileDictionary<int, ml::DevFileDicAllocator, -1, -2, true>::result_triple_type>::extend(size_t, size_t);

template mm::mtl::PtrSingleton<ml::DevFileArchiver>::~PtrSingleton();
