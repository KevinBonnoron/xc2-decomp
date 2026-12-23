#include "device/nx/dev_file_nx_th.h"

#include <stdlib.h>
#include <string.h>

#include "device/nx/dev_file_util_nx.h"
#include "ml/critical_section.h"
#include "ml/dev_file_th.h"
#include "ml/device.h"
#include "ml/error_applet.h"
#include "ml/file_handle_th.h"
#include "ml/ml_mem.h"
#include "ml/rom_mount.h"
#include "ml/thread.h"
#include "ml/work_cpu.h"
#include "ml/work_root.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/internal/heap_allocator.h"
#include "mm_thread/mm_thread_csection.h"
#include "mtl/mem_manager.h"
#include "nn/account.h"
#include "nn/diag.h"
#include "nn/fs.h"
#include "nn/os.h"
#include "nn/result.h"
#include "nn/time_span.h"

// The mangled names of the imports are nn::fs::GetEntryType(nn::fs::DirectoryEntryType *, const char *), nn::fs::DeleteFile(const char *)
// and nn::fs::SetAllocator(void *(*)(unsigned long), void (*)(void *, unsigned long)); include/nn/fs.h does not declare them. The directory
// functions are nn::fs::OpenDirectory(nn::fs::DirectoryHandle *, const char *, int), GetDirectoryEntryCount(long *, nn::fs::DirectoryHandle),
// ReadDirectory(long *, nn::fs::DirectoryEntry *, nn::fs::DirectoryHandle, long) and CloseDirectory(nn::fs::DirectoryHandle). Their names, the types and
// the member names follow open-ead nnheaders (nn/fs/fs_directories.h, nn/fs/fs_types.h); the game reads the entry type as one byte at 0x304
// (unknown125), so DirectoryEntryType is a byte-sized enum here instead of nnheaders' int-sized enum in a union.
namespace nn {
namespace fs {
enum DirectoryEntryType : s8 {
  DirectoryEntryType_Directory,
  DirectoryEntryType_File,
};
enum OpenDirectoryMode {
  OpenDirectoryMode_Directory = 1 << 0,
  OpenDirectoryMode_File = 1 << 1,
  OpenDirectoryMode_All = OpenDirectoryMode_Directory | OpenDirectoryMode_File,
};
struct DirectoryHandle {
  u64 _internal;
};
struct DirectoryEntry {
  char mName[0x301];
  char _x302[3];
  DirectoryEntryType mType;
  s64 mFileSize;
};
Result OpenDirectory(DirectoryHandle *handleOut, const char *path, s32 openMode);
Result GetDirectoryEntryCount(s64 *entryCountOut, DirectoryHandle handle);
Result ReadDirectory(s64 *entryCountOut, DirectoryEntry *entriesOut, DirectoryHandle handle, s64 entryBufferLength);
void CloseDirectory(DirectoryHandle handle);
Result GetEntryType(DirectoryEntryType *type, const char *path);
Result DeleteFile(const char *path);
void SetAllocator(void *(*allocate)(size_t size), void (*deallocate)(void *pointer, size_t size));
} // namespace fs
} // namespace nn

namespace ml {

namespace dfn_detail {

bool createDirectoryRecursively(const char *path);

mm::mtl::HeapAllocator g_allocator;

} // namespace dfn_detail

// Name from the game symbol _ZN2ml18MemoryAutoReleaserD2Ev (0x7100729fb8): it frees a non-null pointer through free. The constructor is inline.
// The static initializer of the unity (0x710073da0c) stores null at the first byte of the object (0x710073dc34) and registers this destructor with
// __cxa_atexit (0x710073dc48): that dynamic initialization is what puts the object into the merged globals of the unity, in front of the strings
// of Device::isAllReady, which a plain `void *` would not be. The member and its role are inferred.
class MemoryAutoReleaser {
public:
  MemoryAutoReleaser() : unknown00(nullptr) {}
  ~MemoryAutoReleaser() {
    if (unknown00 != nullptr) {
      free(unknown00);
    }
  }

  void *unknown00; // Inferred role: buffer to free; original member name unknown.
};

static_assert(sizeof(MemoryAutoReleaser) == 0x08, "");

namespace {

// Inferred role: buffer of the mounted rom cache, set by initializeSDK; original name unknown.
MemoryAutoReleaser unknown113;

} // namespace

bool DevFileNxTh::m_mountRom;
bool DevFileNxTh::m_mountSave;
bool DevFileNxTh::m_validuser;
nn::account::UserHandle DevFileNxTh::m_appuser;
mm::mtl::FixStr<256> DevFileNxTh::m_rootPath;

void DevFileNxTh::initializeSDK(const Device::InitParam &param) {
  m_mountSave = false;
  m_validuser = false;
  if (param.unknown00 == 1) {
    size_t size = 0;
    NN_ASSERT(nn::fs::QueryMountRomCacheSize(&size).IsSuccess());
    void *cache = malloc(size);
    NN_ASSERT(nn::diag::detail::NotNullImpl(reinterpret_cast<u64>(cache)));
    NN_ASSERT(unknown113.unknown00 == nullptr);
    unknown113.unknown00 = cache;
    NN_ASSERT(nn::fs::MountRom("rom", cache, size).IsSuccess());
    setRomMountMode(true);
    m_mountRom = true;
  }
}

void DevFileNxTh::finalizeSDK() {
  if (m_mountSave) {
    nn::fs::Unmount("save");
  }
  if (m_mountRom) {
    nn::fs::Unmount("rom");
  }
  if (m_validuser) {
    nn::account::CloseUser(m_appuser);
  }
}

void DevFileNxTh::flushSave() {
  if (m_mountSave) {
    nn::fs::CommitSaveData("save");
  }
}

CriticalSection &DevFileNxTh::getLocker() {
  static CriticalSection sect;
  return sect;
}

void *DevFileNxTh::allocate(size_t size) {
  CS cs(getLocker());
  return dfn_detail::g_allocator.allocate(size, 16);
}

void DevFileNxTh::deallocate(void *pointer, size_t size) {
  CS cs(getLocker());
  dfn_detail::g_allocator.deallocate(pointer);
}

int DevFileNxTh::getFileSize(const char *path, mm::VAL64 *size, const char *archive) {
  mm::mtl::FixStr<256> fileName;
  DevFileTh::makeMediaFileName(fileName, archive, path);
  if (!DevFileBlackListNxTh::get()->check(path)) {
    return -1;
  }
  unknown002 file;
  file.isOpen = nn::fs::OpenFile(&file.handle, fileName.c_str(), 1).IsSuccess();
  if (!file.isOpen) {
    return -1;
  }
  s64 fileSize = DevFileUtilNx::getFileSize(file.handle);
  if (size != nullptr && fileSize >= 0) {
    size->unknown00 = 0;
  }
  return fileSize;
}

u32 DevFileNxTh::addressAlignment() { return 16; }

void DevFileNxTh::getMediaPath(mm::mtl::FixStr<256> &path, const char *file) {
  mm::mtl::FixStr<256> result;
  if (DevFileTh::getMediaType(file) == MEDIA_UNKNOWN_0) {
    result = DevFileTh::getDvdRoot();
    mm::mtl::FixStr<128> name(file);
    dvfl_detail::unknown108(result);
    if (result.length() != 0 && name[0] != '/' && result[result.length() - 1] != '/') {
      result += "/";
    }
    result += name.c_str();
  } else {
    result = file;
  }
  path = result;
}

const char *DevFileNxTh::getMediaRootPath() const { return DevFileTh::getDvdRoot(); }

bool DevFileNxTh::rfIsUsedChannel(u32 channel) { return unknown20->unknown00[channel].unknown10c; }

void DevFileNxTh::setMediaRootPath(const char *path) { m_rootPath = path; }

DevFileJobTh *DevFileNxTh::createLoader(mtl::ALLOC_HANDLE handle) { return new (handle) DevFileJobTh(); }

DevFileJobTh *DevFileNxTh::createWriter(mtl::ALLOC_HANDLE handle) { return new (handle) DevFileWriterNx; }

DevFileJobTh *DevFileNxTh::createFileValid(mtl::ALLOC_HANDLE handle) { return new (handle) DevFileJobValidNxTh(); }

bool DevFileWriterNx::asyncUpdate() {
  DevFileResult result;
  bool written = false;
  if (!unknown18) {
    written = DevFileNxTh::get()->writeBlock(m_fileHandleTh, result);
  }
  if (unknown18) {
    m_fileHandleTh->unknown004(0x10000);
    m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_6;
    return unknown08 == 2;
  }
  if (written) {
    m_fileHandleTh->unknown004(0x100000);
    m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_5;
    unknown08 = 2;
    return true;
  }
  m_fileHandleTh->unknown004(0x20000);
  m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_6;
  // 0x7100729798 reloads the handle before the result. A direct assignment reverses the loads.
  FileHandleTh *handle = m_fileHandleTh;
  handle->unknown1ec = result.unknown00;
  unknown08 = -1;
  return false;
}

bool DevFileJobValidNxTh::asyncUpdate() {
  mm::mtl::FixStr<256> path;
  DevFileNxTh::getMediaPath(path, m_fileHandleTh->unknown98.c_str());
  nn::fs::DirectoryEntryType type;
  nn::Result result = nn::fs::GetEntryType(&type, path.c_str());
  if (result.IsSuccess()) {
    m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_9;
    unknown08 = 2;
  } else {
    m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_10;
    unknown08 = -1;
  }
  return result.IsSuccess();
}

void DevFileNxTh::initializeAllocator(void *buffer, size_t size) {
  dfn_detail::g_allocator.create(buffer, size, "DevFileNxTh");
  nn::fs::SetAllocator(allocate, deallocate);
}

bool DevFileNxTh::deleteFileBlock(const char *path) {
  mm::mtl::FixStr<256> mediaPath;
  getMediaPath(mediaPath, path);
  return nn::fs::DeleteFile(mediaPath.c_str()).IsSuccess();
}

static void unknown125(const mm::mtl::FixStr<256> &path, char *&cursor, int &count, int &remaining, const char *extension);

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inlined in unknown125 (0x710073bbac): the stack slots of the file and subfolder paths sit above the ones of unknown125 only when this body is a callee.
static void addEntry(const mm::mtl::FixStr<256> &path, const nn::fs::DirectoryEntry *entry, char *&cursor, int &count, int &remaining, const char *extension) {
  if (entry->mType == nn::fs::DirectoryEntryType_File) {
    const char *dot;
    if (extension == nullptr || (dot = strchr(entry->mName, '.')) == nullptr || strcmp(dot + 1, extension) == 0) {
      mm::mtl::FixStr<256> name(path.c_str());
      name += entry->mName;
      strcpy(cursor, name.c_str());
      cursor += name.length() + 1;
      remaining -= name.length() + 1;
      count++;
    }
  } else {
    mm::mtl::FixStr<256> subfolder;
    if (strcmp(entry->mName, ".") != 0 && strcmp(entry->mName, "..") != 0) {
      subfolder = (path + entry->mName) + "/";
      unknown125(subfolder, cursor, count, remaining, extension);
    }
  }
}

// Inferred role: appends the names of the files of a folder, and of its subfolders, to a block of NUL terminated strings (0x710073bbac); original name unknown.
static void unknown125(const mm::mtl::FixStr<256> &path, char *&cursor, int &count, int &remaining, const char *extension) {
  mm::mtl::FixStr<256> mediaPath;
  DevFileTh::makeMediaFileName(mediaPath, DevFileNxTh::get()->getMediaRootPath(), path.c_str());
  nn::fs::DirectoryHandle directory;
  if (!nn::fs::OpenDirectory(&directory, mediaPath.c_str(), nn::fs::OpenDirectoryMode_All).IsSuccess()) {
    return;
  }
  s64 entryCount = 0;
  if (!nn::fs::GetDirectoryEntryCount(&entryCount, directory).IsSuccess()) {
    return;
  }
  if (entryCount == 0) {
    return;
  }
  nn::fs::DirectoryEntry *entries = static_cast<nn::fs::DirectoryEntry *>(mtl::MemManager::allocate(MlMem::getDebugMem(), entryCount * sizeof(nn::fs::DirectoryEntry), 16, false, "no name", 0));
  s64 read = 0;
  if (!nn::fs::ReadDirectory(&read, entries, directory, entryCount).IsSuccess()) {
    return;
  }
  for (s64 i = 0; i < read; i++) {
    addEntry(path, &entries[i], cursor, count, remaining, extension);
  }
  nn::fs::CloseDirectory(directory);
  if (entries != nullptr) {
    mtl::MemManager::deallocate(entries, 0, false);
  }
}

bool DevFileNxTh::getFilesBlock(char *&files, int &num, mtl::ALLOC_HANDLE handle, const char *path, const char *extension) {
  int remaining;
  char *cursor;
  mm::mtl::FixStr<256> directory(path);
  if (directory[directory.length() - 1] != '/' && directory[directory.length() - 1] != '\\') {
    directory += "/";
  }
  dvfl_detail::unknown108(directory);
  mtl::ALLOC_HANDLE memory = handle;
  remaining = 0x100000;
  num = 0;
  files = static_cast<char *>(mtl::MemManager::allocate(memory, 0x100000, 4, false, "no name", 0));
  files[0] = '\0';
  cursor = files;
  unknown125(directory, cursor, num, remaining, extension);
  return true;
}

// Inferred role: a write failed because the storage is full (file system result 2, descriptions 30 to 45); original name unknown.
static inline bool unknown149(const nn::Result &status) { return status.GetModule() == 2 && status.GetDescription() >= 30 && status.GetDescription() <= 45; }

// Inferred role: the result is nn::fs "path not found"; original name unknown. The result is passed by value.
static inline bool unknown150(nn::Result status) { return status.GetInnerValueForDebug() == 0x202; }

// Inferred role: the result is the one that stops the deletion of the old file; original name unknown.
static inline bool unknown151(nn::Result status) { return status.GetInnerValueForDebug() == 0xe02; }

bool DevFileNxTh::writeBlock(FileHandleTh *handle, DevFileResult &result) {
  CS lock(getWriteLock());
  mm::mtl::FixStr<256> path;
  getMediaPath(path, handle->unknown98.c_str());
  if (!dfn_detail::createDirectoryRecursively(path.c_str())) {
    result.unknown00 = 2;
    return false;
  }
  if (DevFileTh::getMediaType(path.c_str()) == MEDIA_UNKNOWN_6 && !m_mountSave) {
    result.unknown00 = 1;
    return false;
  }
  nn::Result status;
  nn::fs::DirectoryEntryType type;
  status = nn::fs::GetEntryType(&type, path.c_str());
  bool isCreate = unknown150(status);
  if (!isCreate && (handle->unknown94 & 0x10) == 0) {
    bool isChanged = false;
    {
      unknown002 file;
      file.isOpen = nn::fs::OpenFile(&file.handle, path.c_str(), 1).IsSuccess();
      if (file.isOpen) {
        s64 size = static_cast<int>(DevFileUtilNx::getFileSize(file.handle));
        if (size > 0) {
          isChanged = size != static_cast<u32>(handle->unknown18);
        }
      }
    }
    if (isChanged) {
      status = nn::fs::DeleteFile(path.c_str());
      if (unknown151(status)) {
        result.unknown00 = 3;
        SystemErrorApplet::showApplet(status);
        return false;
      }
      isCreate = true;
    }
  }
  if (isCreate) {
    if ((handle->unknown94 & 0x10) == 0) {
      status = nn::fs::CreateFile(path.c_str(), static_cast<u32>(handle->unknown18));
    } else {
      status = nn::fs::CreateFile(path.c_str(), 0);
    }
    if (unknown150(status)) {
      result.unknown00 = 2;
      SystemErrorApplet::showApplet(status);
      return false;
    }
    if (unknown149(status)) {
      result.unknown00 = 4;
      SystemErrorApplet::showApplet(status);
      return false;
    }
  }
  nn::fs::FileHandle file;
  if ((handle->unknown94 & 0x10) == 0) {
    status = nn::fs::OpenFile(&file, path.c_str(), 2);
  } else {
    status = nn::fs::OpenFile(&file, path.c_str(), 6);
  }
  if (!status.IsSuccess()) {
    if (status.GetInnerValueForDebug() == 0x202) {
      result.unknown00 = 2;
    } else if (status.GetInnerValueForDebug() == 0xe02) {
      result.unknown00 = 3;
    } else {
      result.unknown00 = 5;
    }
    SystemErrorApplet::showApplet(status);
    return false;
  }
  long offset;
  if ((handle->unknown94 & 0x10) != 0) {
    long size = 0;
    status = nn::fs::GetFileSize(&size, file);
    offset = status.IsSuccess() ? size : 0;
  } else {
    offset = static_cast<u32>(handle->unknown14);
  }
  status = nn::fs::WriteFile(file, offset, handle->unknown08, static_cast<u32>(handle->unknown18), nn::fs::WriteOption{nn::fs::WriteOptionFlag_Flush});
  bool isWritten = status.IsSuccess();
  if (!isWritten) {
    if (unknown149(status)) {
      result.unknown00 = 4;
      SystemErrorApplet::showApplet(status);
    } else {
      result.unknown00 = 6;
      SystemErrorApplet::showApplet(status);
    }
  } else {
    result.unknown00 = 0;
  }
  nn::fs::CloseFile(file);
  return isWritten;
}

bool DevFileNxTh::readBlock(FileHandleTh *handle, const char *path) {
  void *buffer = mtl::MemManager::allocate(WorkRoot::getMemTMP(), 0x20000, 4, false, "no name", 0);
  bool isRead = readBlockSlice(handle, path, buffer, 0x20000);
  if (buffer != nullptr) {
    mtl::MemManager::deallocate(buffer, 0, false);
  }
  return isRead;
}

bool DevFileNxTh::readBlockSlice(FileHandleTh *handle, const char *path, void *buffer, u32 size) {
  bool isRead = false;
  if ((handle->unknown94 & 0x10000) == 0) {
    mm::mtl::FixStr<256> fileName;
    DevFileTh::makeMediaFileName(fileName, path, handle->unknown98.c_str());
    if (DevFileBlackListNxTh::get()->check(handle->unknown98.c_str())) {
      unknown002 file;
      file.isOpen = nn::fs::OpenFile(&file.handle, fileName.c_str(), 1).IsSuccess();
      if (file.isOpen) {
        s64 fileSize = DevFileUtilNx::getFileSize(file.handle);
        if (fileSize >= 0) {
          FileReadResult result;
          isRead = DevFileUtilNx::readFileSlice(handle, file.handle, fileSize, 0, buffer, size, result);
          if (isRead) {
            handle->setTime(result.unknown0c, result.unknown10);
          }
        }
      }
    }
  }
  return isRead;
}

// 1.0.0: 0x710072c194. The same body as DevFileArchiveNx::rfIsBusy (0x710072f290); the comment there gives the forms the loop and the guard need.
bool DevFileNxTh::rfIsBusy(FileHandleTh *handle) {
  DevFileNxTh *file = get();
  if (handle == nullptr) {
    for (u32 i = 0; i < file->unknown20->unknown00.size(); i++) {
      OpenReadParam *channel = &file->unknown20->unknown00[i];
      mm::threading::ReadLockGuard guard(channel->unknown1a8);
      if (!channel->unknown10d || !channel->unknown10c) {
        continue;
      }
      return true;
    }
  } else {
    OpenReadParam *channel = &file->unknown20->unknown00[handle->unknown1d4];
    mm::threading::ReadLockGuard guard(channel->unknown1a8);
    if (channel->unknown10c) {
      return channel->unknown10d;
    }
  }
  return false;
}

bool DevFileNxTh::rfClose(FileHandleTh *handle) {
  OpenReadParam *channel = &get()->unknown20->unknown00[handle->unknown1d4];
  mm::threading::WriteLockGuard guard(channel->unknown1a8);
  bool isClosed = false;
  if (channel->unknown10f) {
    handle->unknown94 |= 0x10000;
    handle->m_iWorkEvent = nullptr;
    channel->unknown110 = true;
  } else {
    if (channel->unknown10d) {
      channel->unknown10d = false;
    }
    nn::fs::CloseFile(channel->unknown00);
    isClosed = true;
    channel->unknown10c = false;
  }
  return isClosed;
}

CriticalSection &DevFileNxTh::getWriteLock() {
  DevFileNxTh *self = get();
  if (self == nullptr) {
    static CriticalSection sect;
    return sect;
  }
  return self->unknown20->m_criticalSection;
}

bool DevFileNxTh::rfOpen(FileHandleTh *handle, const char *path) {
  OpenReadParam &channel = get()->unknown20->unknown00[handle->unknown1d4];
  mm::threading::WriteLockGuard guard(channel.unknown1a8);
  DevFileTh::makeMediaFileName(channel.unknown08, path, handle->unknown98.c_str());
  bool isOpened = true;
  if (!channel.unknown10c) {
    if (nn::fs::OpenFile(&channel.unknown00, channel.unknown08.c_str(), 1).IsSuccess()) {
      channel.unknown10c = true;
      channel.unknown10d = false;
      channel.unknown10e = false;
      channel.unknown110 = false;
    } else {
      isOpened = false;
    }
  }
  return isOpened;
}

DevFileNxTh::DevFileNxTh(mtl::ALLOC_HANDLE handle) : m_ALLOC_HANDLE(handle), unknown18(0), unknown20(new (handle) unknown001()) {
  __atomic_store_n(&unknown20->unknown17fc, 0, __ATOMIC_SEQ_CST);
  __atomic_store_n(&unknown20->unknown17f8, false, __ATOMIC_SEQ_CST);
}

DevFileNxTh::~DevFileNxTh() {}

bool DevFileNxTh::initialize() {
  if (unknown18 == 0) {
    for (size_t i = 1; i < unknown20->unknown00.size(); i++) {
      unknown20->unknown00[i].m_devFileAccessor = this;
      Thread *thread = Thread::create("rfLoadThread", false, thFileLoader, &unknown20->unknown00[i], 0x10000, WorkCpu::getSubWorkCPUID(), -2);
      if (thread != nullptr) {
        unknown20->unknown00[i].m_thread = thread;
        thread->resume();
      }
    }
    unknown18 = 1;
  }
  return true;
}

u32 DevFileNxTh::thFileLoader(void *argument) {
  OpenReadParam *channel = static_cast<OpenReadParam *>(argument);
  DevFileNxTh *accessor = static_cast<DevFileNxTh *>(channel->m_devFileAccessor);
  __atomic_fetch_add(&accessor->unknown20->unknown17fc, 1, __ATOMIC_SEQ_CST);
  while (!DevFileTh::isInitialized()) {
    nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(100000000));
  }
  accessor->thUpdate(argument);
  __atomic_fetch_sub(&accessor->unknown20->unknown17fc, 1, __ATOMIC_SEQ_CST);
  return 0;
}

void DevFileNxTh::thUpdate(void *argument) {
  OpenReadParam *channel = static_cast<OpenReadParam *>(argument);
  DevFileNxTh *accessor = static_cast<DevFileNxTh *>(channel->m_devFileAccessor);
  while (!__atomic_load_n(&accessor->unknown20->unknown17f8, __ATOMIC_SEQ_CST)) {
    channel->m_thread->waitSignalEvent();
    if (__atomic_load_n(&accessor->unknown20->unknown17f8, __ATOMIC_SEQ_CST)) {
      break;
    }
    void *buffer;
    u32 offset;
    int size;
    bool reading = false;
    {
      mm::threading::ReadLockGuard guard(channel->unknown1a8);
      buffer = channel->m_devFileParamTh.unknown40;
      offset = channel->m_devFileParamTh.unknown4c;
      size = channel->m_devFileParamTh.unknown50;
      if (channel->unknown10d) {
        reading = (channel->m_fileHandleTh->unknown94 & 0x10000) == 0;
      }
    }
    if (reading) {
      FileReadResult result;
      channel->unknown10f = true;
      if (DevFileUtilNx::readFile(channel->m_fileHandleTh, channel->unknown00, size, offset, buffer, size, result)) {
        mm::threading::WriteLockGuard guard(channel->unknown1a8);
        FileHandleTh *handle = channel->m_fileHandleTh;
        if (handle != nullptr) {
          int read = result.unknown00;
          if (result.unknown08) {
            handle->unknown18 = read;
            handle->m_currentPtr = read;
          } else {
            handle->m_currentPtr += read;
          }
        }
      }
      channel->unknown10f = false;
    }
  }
}

bool DevFileNxTh::finalize() {
  if (unknown18 == 1) {
    __atomic_store_n(&unknown20->unknown17f8, true, __ATOMIC_SEQ_CST);
    for (size_t i = 1; i < unknown20->unknown00.size(); i++) {
      if (unknown20->unknown00[i].m_thread != nullptr) {
        unknown20->unknown00[i].m_thread->setSignalEvent(true);
      }
    }
    unknown18 = 2;
  } else if (unknown18 == 2) {
    if (__atomic_load_n(&unknown20->unknown17fc, __ATOMIC_SEQ_CST) == 0) {
      unknown18 = 3;
    }
  } else if (unknown18 == 3) {
    for (size_t i = 1; i < unknown20->unknown00.size(); i++) {
      if (unknown20->unknown00[i].m_thread != nullptr) {
        unknown20->unknown00[i].m_thread->release();
      }
    }
    unknown18 = 4;
  }
  return unknown18 == 4;
}

bool DevFileNxTh::rfRead(FileHandleTh *handle, const DevFileParamTh &param) {
  if (handle == nullptr) {
    return false;
  }
  OpenReadParam &channel = get()->unknown20->unknown00[handle->unknown1d4];
  mm::threading::WriteLockGuard guard(channel.unknown1a8);
  if (!channel.unknown10c) {
    return false;
  }
  handle->m_currentPtr = 0;
  handle->setReadAdr(param.unknown50, param.unknown40, param.unknown50);
  handle->unknown001(param.unknown4c, param.unknown50);
  handle->unknown94 &= 0xfff0ffff;
  channel.m_devFileParamTh = param;
  channel.unknown10d = true;
  channel.m_fileHandleTh = handle;
  channel.unknown10e = false;
  channel.unknown110 = false;
  channel.m_thread->setSignalEvent(true);
  return true;
}

void DevFileNxTh::tail() {
  for (OpenReadParam *channel = unknown20->unknown00.begin(); channel != unknown20->unknown00.end(); channel++) {
    if (channel->unknown10d && channel->m_fileHandleTh != nullptr) {
      mm::threading::WriteLockGuard guard(channel->unknown1a8);
      if ((channel->m_fileHandleTh->unknown94 & 0x10000) == 0) {
        if (channel->m_fileHandleTh->m_currentPtr != 0 && channel->m_fileHandleTh->m_currentPtr == channel->m_fileHandleTh->unknown18) {
          channel->unknown10d = false;
          channel->m_fileHandleTh->call(CBM_UNKNOWN_2);
          channel->m_fileHandleTh = nullptr;
        }
      } else if (!channel->unknown10f) {
        if (channel->unknown110) {
          nn::fs::CloseFile(channel->unknown00);
          channel->unknown110 = false;
        }
        channel->unknown10c = false;
        channel->unknown10d = false;
        channel->m_fileHandleTh->call(CBM_UNKNOWN_4);
        channel->m_fileHandleTh = nullptr;
      }
    }
  }
}

bool DevFileBlackListNxTh::check(const char *path) {
  const char *pattern = unknown08;
  if (pattern == nullptr) {
    return true;
  }
  while (*path == '/' || *path == '\\') {
    path++;
  }
  while (*pattern != '\0') {
    const char *src = path;
    const char *dst = pattern;
    // Inferred codes: 0 same character, 1 end of the pattern, 6 wildcard matched, 7 mismatch.
    int result;
    for (;;) {
      char c = *src++;
      char t = *dst++;
      if (t == '\0') {
        result = 1;
      } else if (c == '\0') {
        result = 7;
      } else if (t == '*') {
        t = *dst++;
        while (t != c) {
          c = *src++;
          if (c == '\\') {
            c = '/';
          } else if (c == '\0') {
            break;
          } else if (c >= 'A' && c <= 'Z') {
            c += 'a' - 'A';
          }
        }
        if (t != c) {
          result = 7;
        } else if (t != '\0') {
          result = 6;
        } else {
          result = 1;
        }
      } else {
        if (c == '\\') {
          c = '/';
        }
        if (c >= 'A' && c <= 'Z') {
          c += 'a' - 'A';
        }
        result = t == c ? 0 : 7;
      }
      switch (result) {
      case 0:
      case 6:
        continue;
      case 7:
        while (*pattern++ != '\0') {
        }
        result = 0;
        break;
      }
      break;
    }
    if (result != 0) {
      return false;
    }
  }
  return true;
}

DevFileBlackListNxTh::DevFileBlackListNxTh(mtl::ALLOC_HANDLE handle) : unknown08(nullptr) {}

DevFileBlackListNxTh::~DevFileBlackListNxTh() {
  if (unknown08 != nullptr) {
    mtl::MemManager::deallocate(unknown08, 0, false);
    unknown08 = nullptr;
  }
}

} // namespace ml

template mm::mtl::PtrSingleton<ml::DevFileNxTh>::~PtrSingleton();
template mm::mtl::PtrSingleton<ml::DevFileBlackListNxTh>::~PtrSingleton();
