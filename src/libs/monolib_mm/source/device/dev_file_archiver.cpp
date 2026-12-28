#include "device/dev_file_archiver.h"

#include <sched.h>
#include <stddef.h>
#include <string.h>

#include "device/dev_file_dic_allocator.h"
#include "ml/work_root.h"
#include "mm_mtl/singleton.h" // IWYU pragma: keep
#include "mm_mtl/vector.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Decrypts a section of an archive with its xor key, twice in DevFileArchiver::addArchive (0x7100731c84). With the loops written there the offset of the first section is loaded behind the
// tests (254 instructions against 253): 48 orders of the declarations, index, end pointer and down counting loops, the tests nested, swapped or in the loop condition, none matches.
static inline void decryptSection(void *data, u32 size, u32 key) {
  if (key != 0 && size != 0) {
    u32 *words = static_cast<u32 *>(data);
    for (u32 i = 0; i < size / 4; i++, words++) {
      *words ^= key;
    }
  }
}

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

void DevFileArchiver::addArchive(MEDIA media, const void *data, size_t size, const char *name, const char *file) {
  mm::mtl::FixedVector<unknown002 *, 16> &archives = unknown10[media].unknown08;
  for (unknown002 **it = archives.begin(); it != archives.end(); ++it) {
    if (strcmp((*it)->unknown00.c_str(), name) == 0) {
      return;
    }
  }
  unknown002 *archive = new (m_ALLOC_HANDLE) unknown002(&m_devFileDicAllocator);
  u8 *buffer = static_cast<u8 *>(mtl::MemManager::allocate(m_ALLOC_HANDLE, size, 16, false, "no name", 0));
  memcpy(buffer, data, size);
  const unknown004 *header = reinterpret_cast<const unknown004 *>(buffer);
  u8 *tail = buffer + header->unknown0c;
  u32 tailSize = header->unknown10;
  u32 key = header->unknown24 ^ 0xf3f35353;
  unknown001 *table = reinterpret_cast<unknown001 *>(buffer + header->unknown1c);
  decryptSection(tail, tailSize, key);
  decryptSection(buffer + header->unknown14, header->unknown18, key);
  archive->unknown190.loadFromMemory(buffer + header->unknown0c, header->unknown04, buffer + header->unknown14, header->unknown08);
  mm::mtl::FixStr<128> path(DevFileTh::getDvdRoot());
  path += file;
  archive->unknown00 = name;
  archive->unknown1e0 = buffer;
  archive->unknown1e8 = table;
  archive->unknown84 = file;
  archive->unknown108 = path;
  archives.push_back(archive);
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
