#include "ml/dev_file_th.h"

#include <string.h>
#include <strings.h>

#include "device/dev_file_archiver.h"
#include "device/nx/dev_file_archive_nx.h"
#include "device/nx/dev_file_nx_th.h"
#include "ml/dev_file_accessor.h"
#include "ml/dev_file_error.h"
#include "ml/dev_file_job_th.h"
#include "ml/device.h"
#include "ml/file_handle_th.h"
#include "ml/lib_main.h"
#include "ml/ml_mem.h"
#include "ml/path_util.h"
#include "ml/reslist.h"
#include "ml/rom_mount.h"
#include "ml/thread.h"
#include "ml/work_cpu.h"
#include "ml/work_obj.h"
#include "ml/work_root.h"
#include "ml/work_system.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/construct.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/str_util.h"
#include "mtl/mem_manager.h"
#include "nn/fs.h"
#include "nn/os.h"
#include "nn/result.h"
#include "nn/time_span.h"

// nn::fs::CreateDirectory(char const*) is imported by the game and not declared by include/nn/fs.h; signature of open-ead nnheaders (nn/fs/fs_directories.h).
namespace nn {
namespace fs {
Result CreateDirectory(const char *path);
} // namespace fs
} // namespace nn

namespace ml {

namespace dfn_detail {

bool createDirectoryRecursively(const char *path) {
  if (path[0] == '.') {
    return true;
  }
  mm::mtl::FixStr<256> fullPath(path);
  int slash = fullPath.unknown004('/');
  if (slash == -1) {
    return false;
  }
  int start = 0;
  if (DevFileTh::getMediaType(path) != MEDIA_UNKNOWN_1) {
    int pos = fullPath.unknown003(":/");
    start = pos < 0 ? 0 : pos + 2;
  }
  int index = fullPath.unknown005('/', start);
  while (index <= slash && index != -1) {
    mm::mtl::FixStr<256> directory(fullPath.c_str(), index + 1);
    nn::Result result = nn::fs::CreateDirectory(directory.c_str());
    // 0x402: nn::fs::ResultPathAlreadyExists (module 2, description 2).
    if (!result.IsSuccess() && result.GetInnerValueForDebug() != 0x402) {
      return false;
    }
    index = fullPath.unknown005('/', index + 1);
  }
  return true;
}

} // namespace dfn_detail

namespace dvfl_detail {

mm::mtl::FixedVector<LoadMediaParam, 8> g_loadMedia;
mm::mtl::FixedVector<ReserveArchiveParam, 8> g_reserveArchives;
mm::mtl::FixedVector<IDevFileEvent *, 8> g_FileEventListener;

void clearLoadMedia() { g_loadMedia.clear(); }

void addMediaPath(MEDIA media, const char *path, int priority) {
  mm::mtl::FixStr<128> name(path);
  if (name.length() != 0) {
    unknown108(name);
    if (name[name.length() - 1] == '/') {
      name.resize(name.length() - 1);
    }
  }
  if (strcmp(name.c_str(), "rom:") != 0 && !isRomMountMode()) {
    name += "/";
    name += "nx";
  }
  for (LoadMediaParam *it = g_loadMedia.begin(); it != g_loadMedia.end(); ++it) {
    if (it->unknown00 == media && strcasecmp(it->unknown08.c_str(), name.c_str()) == 0) {
      if (it->unknown04 == priority) {
        return;
      }
      g_loadMedia.erase(it);
      break;
    }
  }
  LoadMediaParam *position = g_loadMedia.begin();
  while (position != g_loadMedia.end() && position->unknown04 >= priority) {
    ++position;
  }
  LoadMediaParam param;
  param.unknown00 = media;
  param.unknown04 = priority;
  param.unknown08 = name;
  g_loadMedia.insert(position, param);
}

} // namespace dvfl_detail

DevFileTh::~DevFileTh() {}

namespace {

// Inferred role: session hio port name buffer returned by getSessionHioPortName; original name and type unknown.
// Size evidence: the object is at 0x71014b9cc8 and the next game object (the PtrSingleton<DevClock> instance) at 0x71014b9d08, so it holds at
// most 0x40 bytes. Its only reference is getSessionHioPortName (0x7100736d94) and nothing writes it in this build: the real size cannot be
// checked.
char unknown109[0x40];

// Inferred role: path given to initializePath, without a trailing slash; original name unknown.
mm::mtl::FixStr<128> unknown117;

// Inferred role: directory of the given path with its last slash, returned by getSysDebugPath; original name unknown.
mm::mtl::FixStr<128> unknown118;

// Inferred role: given path with "/pc" appended, the root of the pc paths; original name unknown.
mm::mtl::FixStr<128> unknown119;

// Inferred role: given path with "/nx" appended, returned by getDvdRoot; original name unknown.
mm::mtl::FixStr<128> unknown120;

// Inferred role: temporary folder returned by getTempFolder; no function of this build writes it. Original name unknown.
mm::mtl::FixStr<256> unknown121;

// Inferred role: second argument of initializePath, tells the constructor to register the archive accessor; original name unknown.
bool unknown122;

// Inferred role: parameters given to setup; original name unknown.
DevFileTh::SetupParam unknown126;

} // namespace

MEDIA DevFileTh::getMediaType(const char *path) {
  mm::mtl::FixStr<256> name(path);
  if (name.length() != 0) {
    dvfl_detail::unknown108(name);
    if (name[name.length() - 1] == '/') {
      name.resize(name.length() - 1);
    }
  }
  mm::mtl::unknown002(name);
  auto comparePrefix = [&](const char *prefix) {
    int length = strlen(prefix);
    for (int i = 0; i < length; i++) {
      if (name[i] < prefix[i]) {
        return -1;
      }
      if (name[i] > prefix[i]) {
        return 1;
      }
    }
    return 0;
  };

  if (comparePrefix("usbkey_") == 0) {
    return MEDIA_UNKNOWN_2;
  }
  if (comparePrefix("nand:") == 0 || comparePrefix("save:") == 0) {
    return MEDIA_UNKNOWN_6;
  }
  if (comparePrefix("usb:") == 0) {
    return MEDIA_UNKNOWN_5;
  }
  if (comparePrefix("sd:") == 0) {
    return MEDIA_UNKNOWN_8;
  }
  if (comparePrefix("host:") == 0) {
    return MEDIA_UNKNOWN_3;
  }
  if (comparePrefix("//") == 0) {
    return MEDIA_UNKNOWN_2;
  }
  if (name.length() >= 2 && name[1] == ':') {
    return MEDIA_UNKNOWN_1;
  }
  return MEDIA_UNKNOWN_0;
}

bool DevFileTh::normalizeDvdFileName(mm::mtl::FixStr<256> &fileName, const char *path) {
  MEDIA media = getMediaType(path);
  fileName.clear();
  if (media == MEDIA_UNKNOWN_0) {
    if (path[0] != '/' && path[0] != '\\') {
      if (strstr(path, "rom:") == nullptr) {
        fileName = "/";
      }
    }
  }
  fileName += path;
  dvfl_detail::unknown108(fileName);
  int length = fileName.length();
  // 1.0.0: 0x710072ccfc. `skip` is the length of the dvd or pc root the path starts with, else the length of its directory part, from which the
  // lower-casing starts. `file` is declared at the top of the function: the same statements with `const char *file` declared inside the last
  // `else` block give a `csel` for the `file != path` test (121 instructions), the game keeps its `subs`/`b.ne` over the shared zero. A test of the
  // directory length after the chain, or a chain ending in `skip = file - path`, gave the same `csel` or a `sub` without the branch (120, other layout).
  int skip;
  const char *file;
  if (media == MEDIA_UNKNOWN_0) {
    skip = 0;
  } else if (strcasestr(path, unknown120.c_str()) == path) {
    skip = strlen(unknown120.c_str());
  } else if (strcasestr(path, unknown119.c_str()) == path) {
    skip = strlen(unknown119.c_str());
  } else {
    file = PathUtil::getFilePtrFromPath(path);
    if (file != path) {
      skip = file - path;
    } else {
      skip = 0;
    }
  }
  for (int i = 0; i < length; i++) {
    char c = fileName[i];
    if (i >= skip && c >= 'A' && c <= 'Z') {
      c += 'a' - 'A';
    }
    if (c == '\\') {
      c = '/';
    }
    fileName[i] = c;
  }
  return true;
}

void DevFileTh::makeMediaFileName(mm::mtl::FixStr<256> &fileName, const char *directory, const char *path) {
  if (getMediaType(path) != MEDIA_UNKNOWN_0) {
    fileName = path;
    return;
  }
  fileName = directory;
  if (fileName.length() != 0) {
    dvfl_detail::unknown108(fileName);
    if (fileName[fileName.length() - 1] == '/') {
      fileName.resize(fileName.length() - 1);
    }
  }
  if (path[0] == '\\' || path[0] == '/') {
    fileName += path;
  } else {
    fileName += "/";
    fileName += path;
  }
  dvfl_detail::unknown108(fileName);
}

void DevFileTh::flushSave() {
  if (DevFileNxTh::m_mountSave) {
    nn::fs::CommitSaveData("save");
  }
}

FileHandleTh *DevFileTh::checkValidFile(const char *path, IWorkEvent *event) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return nullptr;
  }
  return file->unknown1c0->checkValidFile(path, event);
}

int DevFileTh::getFileSize(const char *path, mm::VAL64 *size) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return -1;
  }
  MEDIA type = getMediaType(path);
  if (type == MEDIA_UNKNOWN_1 || type == MEDIA_UNKNOWN_2 || type == MEDIA_UNKNOWN_3) {
    return -1;
  }
  for (const dvfl_detail::LoadMediaParam *media = dvfl_detail::g_loadMedia.begin(); media != dvfl_detail::g_loadMedia.end(); ++media) {
    Impl *impl = file->unknown1c0.operator->();
    if (impl->unknown588f0[media->unknown00] != nullptr) {
      int archiveSize = file->unknown1c0->getArchiveFileSize(path, size, *media);
      if (archiveSize >= 0) {
        return archiveSize;
      }
    }
    int fileSize = file->unknown1c0->getFileSize(path, size, *media);
    if (fileSize >= 0) {
      return fileSize;
    }
  }
  return -1;
}

void *DevFileTh::readFileBlock(const DevFileParamTh &param, int *size, mm::VAL64 *time) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return nullptr;
  }
  MEDIA type = getMediaType(param.unknown00);
  if (type == MEDIA_UNKNOWN_1 || type == MEDIA_UNKNOWN_2 || type == MEDIA_UNKNOWN_3) {
    return nullptr;
  }
  for (const dvfl_detail::LoadMediaParam *media = dvfl_detail::g_loadMedia.begin(); media != dvfl_detail::g_loadMedia.end(); ++media) {
    // 0x71007230ec: both indices are loaded after the UniquePtr assertion. Direct subscripting through -> hoists the loads (17 differences).
    // Impl::readFileBlock does not use this; clang omits x0 at both calls, so the original expression cannot be checked.
    Impl *impl = file->unknown1c0.operator->();
    DevFileAccessor *archive = impl->unknown588f0[media->unknown00];
    if (archive != nullptr) {
      void *data = file->unknown1c0->readFileBlock(param, size, time, *media, archive);
      if (data != nullptr) {
        return data;
      }
    }
    impl = file->unknown1c0.operator->();
    DevFileAccessor *accessor = impl->unknown588b0[media->unknown00];
    if (accessor != nullptr) {
      void *data = file->unknown1c0->readFileBlock(param, size, time, *media, accessor);
      if (data != nullptr) {
        return data;
      }
    }
  }
  return nullptr;
}

bool DevFileTh::writeFileBlock(const char *path, const void *data, u32 size, int offset) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->writeFileBlock(path, data, size, offset);
}

FileHandleTh *DevFileTh::readFile(const DevFileParamTh &param) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return nullptr;
  }
  return file->unknown1c0->readFile(param);
}

FileHandleTh *DevFileTh::rfOpen(const DevFileParamTh &param) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return nullptr;
  }
  return file->unknown1c0->rfOpen(param);
}

FileHandleTh *DevFileTh::writeFile(const char *path, IWorkEvent *event, const void *data, int size, int offset) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return nullptr;
  }
  return file->unknown1c0->writeFile(path, event, data, size, offset);
}

void DevFileTh::rfCancel(FileHandleTh *handle) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->rfCancel(handle);
  }
}

bool DevFileTh::rfRead(FileHandleTh *handle, const DevFileParamTh &param) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->rfRead(handle, param);
}

bool DevFileTh::rfIsBusy(FileHandleTh *handle) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->rfIsBusy(handle);
}

bool DevFileTh::isBusy() {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->isBusy();
}

bool DevFileTh::getFilesBlock(char *&files, int &num, mtl::ALLOC_HANDLE handle, const char *path, const char *extension) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->getFilesBlock(files, num, handle, path, extension);
}

bool DevFileTh::deleteFileBlock(const char *path) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->deleteFileBlock(path);
}

bool DevFileTh::rfClose(FileHandleTh *handle) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->rfClose(handle);
  }
  return false;
}

bool DevFileTh::rfIsBusy() {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->rfIsBusy();
}

void DevFileTh::cancel(FileHandleTh *handle, bool isForce) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->cancelRequest(handle);
  }
}

bool DevFileTh::isValidHandle(FileHandleTh *handle) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->isValidHandle(handle);
  }
  return false;
}

bool DevFileTh::isLoading(FileHandleTh *handle) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->isLoading(handle);
}

bool DevFileTh::isInitialized() {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  // The game compares the safe-bool member pointer with null (csel/cbnz, then the constant adjustment test `orr w9, wzr, #1; tbnz` at
  // 0x710072ca14-0x710072ca28); `!file->unknown1c0` gives 31 instructions instead of 34.
  if (file->unknown1c0 == nullptr) {
    return false;
  }
  return file->unknown1c0->isInitialized();
}

bool DevFileTh::isLoadingBusy() {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->isLoadingBusy();
}

const char *DevFileTh::getSessionHioPortName() {
  if (get() == nullptr) {
    return "";
  }
  return unknown109;
}

u32 DevFileTh::Impl::thFileLoader(void *argument) {
  Impl *impl = static_cast<Impl *>(argument);
  impl->unknown5a3a4++;
  nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(100000000));
  while (!impl->unknown5a3a0) {
    if (DevFileTh::isInitialized()) {
      impl->thUpdate();
    }
  }
  impl->unknown5a3a4--;
  return 0;
}

void DevFileTh::Impl::registAccessor(MEDIA media, DevFileAccessor *accessor) { unknown588b0[media] = accessor; }

void DevFileTh::Impl::removeAccessor(MEDIA media) { unknown588b0[media] = nullptr; }

void DevFileTh::Impl::registArchiveAccessor(MEDIA media, DevFileAccessor *accessor) { unknown588f0[media] = accessor; }

void DevFileTh::Impl::removeArchiveAccessor(MEDIA media) { unknown588f0[media] = nullptr; }

void DevFileTh::Impl::suspendThread() {}

bool DevFileTh::Impl::isSuspendThread() { return false; }

void DevFileTh::Impl::resumeThread() {}

void DevFileTh::Impl::setSuspend(bool suspend) {}

bool DevFileTh::Impl::isSuspend() const { return false; }

bool DevFileTh::Impl::isInitialized() { return m_initialized; }

void DevFileTh::Impl::start() {
  for (size_t i = 0; i < unknown08808.size(); i++) {
    Thread *thread = *unknown08808.at(i);
    if (thread != nullptr) {
      thread->resume();
    }
  }
}

namespace {

typedef mm::mtl::FixedList<DevFileJobTh *, 640> unknown003;

// Inferred role: tells whether a job list holds a job of the file handle; original name unknown.
bool unknown004(unknown003 &list, FileHandleTh *handle) {
  for (unknown003::iterator it = list.begin(); it != list.end(); ++it) {
    if ((*it)->m_fileHandleTh == handle) {
      return true;
    }
  }
  return false;
}

} // namespace

DevFileTh::Impl::Impl() : unknown5893c(false), unknown5a340(), unknown5a344(), unknown5a3a0(false), unknown5a3a4(0), unknown5a3a8(), unknown5a3b0() {
  // The value-initialization of the last two members above is visible: the game zero-fills them before their constructors.
  unknown58938 = 0;
  m_iWorkEvent = nullptr;
  for (u32 i = 0; i < 8; i++) {
    unknown588b0[i] = nullptr;
  }
  for (u32 i = 0; i < 8; i++) {
    unknown588f0[i] = nullptr;
  }
  unknown58930.clear();
  m_initialized = false;
  unknown5a340 = mtl::MemManager::create(MlMem::getProductMem(), 0x50000, "FileDevMem", true, static_cast<mtl::AllocatorType>(1), 0x80);
  unknown5a344 = mtl::MemManager::create(MlMem::getProductMem(), 0xa00000, "FileArcMem", true, static_cast<mtl::AllocatorType>(1), 0x80);
  unknown58940.assign(FileHandleTh());
  new (unknown5a340) DevFileNxTh(unknown5a340);
  new (unknown5a340) DevFileArchiveNx(unknown5a340);
  new (unknown5a340) DevFileBlackListNxTh(unknown5a340);
  new (unknown5a340) DevFileArchiver(unknown5a344);
  for (size_t i = 0; i < unknown126.unknown00; i++) {
    Thread *thread = Thread::create("DevFileThread", false, thFileLoader, this, 0x10000, WorkCpu::getSubWorkCPUID(), -2);
    if (thread != nullptr) {
      unknown08808.push_back(thread);
    }
  }
}

DevFileTh::Impl::~Impl() {
  unknown5a3a0 = true;
  unknown5a3a8.notify_all();
  while (unknown5a3a4 > 0) {
    nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(1000000));
  }
  // Not a `for` loop: clang then drops the assertion of operator[], which the game keeps (0x7100730c8c).
  if (!unknown08808.empty()) {
    size_t i = 0;
    do {
      if (*unknown08808.at(i) != nullptr) {
        unknown08808[i]->release();
      }
    } while (++i < unknown08808.size());
  }
  while (!unknown00000.empty()) {
    DevFileJobTh *job = unknown00000.front();
    unknown00000.pop_front();
    releaseRequest(job);
  }
  while (!unknown02d20.empty()) {
    DevFileJobTh *job = unknown02d20.front();
    unknown02d20.pop_front();
    releaseRequest(job);
  }
  while (!unknown05a40.empty()) {
    DevFileJobTh *job = unknown05a40.front();
    unknown05a40.pop_front();
    releaseRequest(job);
  }
  for (u32 i = 0; i < 8; i++) {
    unknown588b0[i] = nullptr;
  }
  for (u32 i = 0; i < 8; i++) {
    unknown588f0[i] = nullptr;
  }
  unknown58930.clear();
  delete DevFileNxTh::get();
  delete DevFileArchiveNx::get();
  delete DevFileBlackListNxTh::get();
  delete DevFileArchiver::get();
  if (unknown5a344.isValid()) {
    mtl::MemManager::erase(unknown5a344);
    unknown5a344 = mtl::ALLOC_HANDLE();
  }
  if (unknown5a340.isValid()) {
    mtl::MemManager::erase(unknown5a340);
    unknown5a340 = mtl::ALLOC_HANDLE();
  }
}

void DevFileTh::Impl::thUpdate() {
  while (!unknown5a3a0) {
    DevFileJobTh *job = nullptr;
    FileHandleTh *handle = nullptr;
    {
      CS cs(unknown5a350);
      if (!unknown00000.empty()) {
        job = unknown00000.front();
        handle = job->m_fileHandleTh;
        unknown00000.pop_front();
        unknown02d20.push_back(job);
        if (handle->unknown00 >= FileHandleTh::FTYPE_UNKNOWN_1 && handle->unknown00 <= FileHandleTh::FTYPE_UNKNOWN_3) {
          handle->unknown94 |= 0x80000;
        } else if (handle->unknown00 == FileHandleTh::FTYPE_UNKNOWN_4) {
          handle->unknown94 |= 0x200000;
        }
        job->unknown08 = 1;
      }
    }
    if (job != nullptr) {
      job->asyncUpdate();
      CS cs(unknown5a350);
      if (handle->unknown00 >= FileHandleTh::FTYPE_UNKNOWN_1 && handle->unknown00 <= FileHandleTh::FTYPE_UNKNOWN_3) {
        handle->unknown94 &= ~0x80000;
      } else if (handle->unknown00 == FileHandleTh::FTYPE_UNKNOWN_4) {
        handle->unknown94 &= ~0x200000;
      }
      unknown02d20.erase(mm::mtl::find(unknown02d20.begin(), unknown02d20.end(), job));
      unknown05a40.push_back(job);
    }
    std::unique_lock<std::mutex> lock(unknown5a3b0);
    unknown5a3a8.wait(lock, [this] {
      CS cs(unknown5a350);
      return !unknown00000.empty() || unknown5a3a0;
    });
  }
}

void DevFileTh::Impl::appendRequest(DevFileJobTh *job) {
  CS cs(unknown5a350);
  unknown003::iterator it = unknown00000.begin();
  for (; it != unknown00000.end(); ++it) {
    const FileHandleTh *handle = (*it)->m_fileHandleTh;
    if (job->m_fileHandleTh < handle) {
      break;
    }
  }
  if (it != unknown00000.end()) {
    unknown00000.insert(it, job);
  } else {
    unknown00000.push_back(job);
  }
  unknown5a3a8.notify_one();
}

void DevFileTh::setup(const SetupParam &param) { unknown126 = param; }

bool DevFileTh::Impl::isValidHandle(FileHandleTh *handle) {
  CS cs(unknown5a350);
  if (handle != nullptr) {
    if (unknown004(unknown00000, handle) || unknown004(unknown02d20, handle) || unknown004(unknown05a40, handle)) {
      return true;
    }
  }
  return false;
}

void DevFileTh::Impl::cancelRequest(FileHandleTh *handle) {
  CS cs(unknown5a350);
  if (handle != nullptr) {
    bool found = false;
    for (unknown003::iterator it = unknown00000.begin(); it != unknown00000.end(); ++it) {
      if ((*it)->m_fileHandleTh == handle) {
        (*it)->unknown18 = true;
        found = true;
        break;
      }
    }
    if (!found) {
      for (unknown003::iterator it = unknown02d20.begin(); it != unknown02d20.end(); ++it) {
        if ((*it)->m_fileHandleTh == handle) {
          (*it)->unknown18 = true;
          found = true;
          break;
        }
      }
    }
    if (!found) {
      for (unknown003::iterator it = unknown05a40.begin(); it != unknown05a40.end(); ++it) {
        if ((*it)->m_fileHandleTh == handle) {
          (*it)->unknown18 = true;
          break;
        }
      }
    }
    handle->unknown94 |= 0x10000;
  }
}

void *DevFileTh::Impl::readFileBlock(const DevFileParamTh &param, int *size, mm::VAL64 *time, const dvfl_detail::LoadMediaParam &media, DevFileAccessor *accessor) {
  if (size != nullptr) {
    *size = -1;
  }
  if (accessor == nullptr || !accessor->isValid()) {
    return nullptr;
  }
  FileHandleTh handle;
  handle.setup(param);
  void *buffer = mtl::MemManager::allocate(WorkRoot::getMemTMP(), 0x80000, 0x1000, false, "no name", 0);
  bool success = accessor->readBlockSlice(&handle, media.unknown08.c_str(), buffer, 0x80000);
  mtl::MemManager::deallocate(buffer, 0, false);
  if (!success) {
    return nullptr;
  }
  void *data = handle.unknown08;
  handle.unknown08 = nullptr;
  if (size != nullptr) {
    *size = data != nullptr ? handle.unknown18 : -1;
  }
  if (time != nullptr) {
    time->unknown08 = handle.unknown1c8;
    time->unknown00 = handle.m_time;
  }
  return data;
}

namespace {

// Inferred role: adds an accessor to the list of a read job unless the same one is already in it; original name unknown.
void unknown124(DevFileReaderTh *job, MEDIA media, const char *path, DevFileAccessor *accessor) {
  DevFileReaderTh::unknown001 entry = {media, path, accessor};
  if (mm::mtl::find(job->unknown20.begin(), job->unknown20.end(), entry) == job->unknown20.end()) {
    job->unknown20.push_back(entry);
  }
}

} // namespace

FileHandleTh *DevFileTh::Impl::readFile(const DevFileParamTh &param) {
  CS cs(unknown5a350);
  FileHandleTh *handle = allocHandle(param);
  if (handle != nullptr) {
    DevFileReaderTh *job = new (unknown5a340) DevFileReaderTh();
    job->m_fileHandleTh = handle;
    MEDIA media = getMediaType(param.unknown00);
    for (const dvfl_detail::LoadMediaParam *loadMedia = dvfl_detail::g_loadMedia.begin(); loadMedia != dvfl_detail::g_loadMedia.end(); ++loadMedia) {
      if (media == MEDIA_UNKNOWN_0) {
        DevFileAccessor *archive = unknown588f0[loadMedia->unknown00];
        if (archive != nullptr) {
          unknown124(job, loadMedia->unknown00, loadMedia->unknown08.c_str(), archive);
        }
      }
      DevFileAccessor *accessor = unknown588b0[loadMedia->unknown00];
      if (accessor != nullptr && accessor->isValid()) {
        unknown124(job, loadMedia->unknown00, loadMedia->unknown08.c_str(), accessor);
      }
    }
    DevFileAccessor *archive = unknown588f0[media];
    if (archive != nullptr && archive->isValid()) {
      unknown124(job, media, archive->getMediaRootPath(), archive);
    }
    DevFileAccessor *accessor = unknown588b0[media];
    if (accessor != nullptr && accessor->isValid()) {
      unknown124(job, media, accessor->getMediaRootPath(), accessor);
    }
    appendRequest(job);
  }
  return handle;
}

FileHandleTh *DevFileTh::Impl::writeFile(const char *path, IWorkEvent *event, const void *data, int size, int offset) {
  CS cs(unknown5a350);
  FileHandleTh *handle = nullptr;
  DevFileAccessor *accessor = unknown588b0[getMediaType(path)];
  if (accessor != nullptr && accessor->isValid()) {
    handle = allocWriteHandle(path, data, size, offset, event);
    if (handle != nullptr) {
      if (offset < 0) {
        offset = 0;
        handle->unknown004(0x10);
      }
      handle->unknown001(offset, 0);
      DevFileJobTh *job = accessor->createWriter(unknown5a340);
      job->m_fileHandleTh = handle;
      appendRequest(job);
    }
  }
  return handle;
}

bool DevFileTh::Impl::writeFileBlock(const char *path, const void *data, u32 size, int offset) {
  DevFileAccessor *accessor = unknown588b0[getMediaType(path)];
  if (accessor == nullptr || !accessor->isValid()) {
    return false;
  }
  FileHandleTh handle;
  handle.initWriter(path, const_cast<void *>(data), size, 0, nullptr);
  if (offset < 0) {
    offset = 0;
    handle.unknown004(0x10);
  }
  handle.unknown001(offset, 0);
  DevFileResult result;
  return accessor->writeBlock(&handle, result);
}

int DevFileTh::Impl::getFileSize(const char *path, mm::VAL64 *size, const dvfl_detail::LoadMediaParam &param) {
  DevFileAccessor *accessor = unknown588b0[param.unknown00];
  if (accessor != nullptr && accessor->isValid()) {
    return accessor->getFileSize(path, size, param.unknown08.c_str());
  }
  return -1;
}

int DevFileTh::Impl::getArchiveFileSize(const char *path, mm::VAL64 *size, const dvfl_detail::LoadMediaParam &param) {
  DevFileAccessor *accessor = unknown588f0[param.unknown00];
  if (accessor != nullptr) {
    return accessor->getFileSize(path, size, param.unknown08.c_str());
  }
  return -1;
}

void DevFileTh::Impl::rfCancel(FileHandleTh *handle) {
  if (handle != nullptr) {
    CS cs(unknown5a378);
    if ((handle->unknown94 >> 5 & 1) && handle->unknown1d4 != INVALID_FILE_CHANNEL) {
      handle->unknown94 |= 0x10000;
    }
  }
}

bool DevFileTh::Impl::rfIsBusy() {
  CS cs(unknown5a378);
  DevFileAccessor *accessor = unknown588f0[0];
  if (accessor == nullptr) {
    accessor = unknown588b0[0];
  }
  if (accessor != nullptr && accessor->rfIsBusy(nullptr)) {
    return true;
  }
  for (int i = 1; i < 8; i++) {
    accessor = unknown588b0[i];
    if (accessor != nullptr && accessor->rfIsBusy(nullptr)) {
      return true;
    }
  }
  return false;
}

FileHandleTh *DevFileTh::Impl::rfOpen(const DevFileParamTh &param) {
  CS cs(unknown5a378);
  DevFileAccessor *accessor = unknown005(getMediaType(param.unknown00));
  if (accessor == nullptr) {
    return nullptr;
  }
  u32 channel;
  // The game's search starts at channel 1 and is unrolled (273 instructions); starting at 0 the loop stays rolled (160).
  for (channel = 1; channel < 13; channel++) {
    if (!unknown58940[channel].unknown1f4 && !accessor->rfIsUsedChannel(channel)) {
      break;
    }
  }
  if (channel == 13) {
    return nullptr;
  }
  FileHandleTh *handle = &unknown58940[channel];
  handle->setup(param);
  handle->unknown004(0x20);
  handle->unknown1d4 = channel;
  handle->unknown80 = param.unknown68;
  for (const dvfl_detail::LoadMediaParam *media = dvfl_detail::g_loadMedia.begin(); media != dvfl_detail::g_loadMedia.end(); ++media) {
    if (accessor->rfOpen(handle, media->unknown08.c_str())) {
      return handle;
    }
  }
  mm::mtl::destruct(handle);
  return nullptr;
}

bool DevFileTh::Impl::rfClose(FileHandleTh *handle) {
  CS cs(unknown5a378);
  DevFileAccessor *accessor = unknown005(getMediaType(handle->unknown98.c_str()));
  if (accessor != nullptr) {
    accessor->rfClose(handle);
    mm::mtl::destruct(handle);
  }
  return false;
}

bool DevFileTh::Impl::rfRead(FileHandleTh *handle, const DevFileParamTh &param) {
  CS cs(unknown5a378);
  s32 channel = handle->unknown1d4;
  MEDIA media = getMediaType(handle->unknown98.c_str());
  if (channel != INVALID_FILE_CHANNEL) {
    DevFileAccessor *accessor = unknown005(media);
    if (accessor != nullptr && handle->unknown1f4) {
      return accessor->rfRead(handle, param);
    }
  }
  return false;
}

bool DevFileTh::Impl::rfIsBusy(FileHandleTh *handle) {
  bool isBusy = false;
  if (handle != nullptr) {
    CS cs(unknown5a378);
    s32 channel = handle->unknown1d4;
    MEDIA media = getMediaType(handle->unknown98.c_str());
    if (channel != INVALID_FILE_CHANNEL) {
      DevFileAccessor *accessor = unknown005(media);
      if (accessor != nullptr) {
        isBusy = accessor->rfIsBusy(handle);
      }
    }
  }
  return isBusy;
}

bool DevFileTh::Impl::getFilesBlock(char *&files, int &num, mtl::ALLOC_HANDLE handle, const char *path, const char *extension) {
  DevFileAccessor *accessor = unknown588b0[getMediaType(path)];
  if (accessor != nullptr && accessor->isValid()) {
    return accessor->getFilesBlock(files, num, handle, path, extension);
  }
  return false;
}

bool DevFileTh::Impl::deleteFileBlock(const char *path) {
  DevFileAccessor *accessor = unknown588b0[getMediaType(path)];
  if (accessor != nullptr && accessor->isValid()) {
    return accessor->deleteFileBlock(path);
  }
  return false;
}

bool DevFileTh::Impl::isBusy() {
  CS cs(unknown5a350);
  return unknown00000.size() != 0 || unknown02d20.size() != 0;
}

bool DevFileTh::Impl::isLoading(FileHandleTh *handle) {
  CS cs(unknown5a350);
  for (mm::mtl::FixedList<DevFileJobTh *, 640>::iterator it = unknown02d20.begin(); it != unknown02d20.end(); ++it) {
    if ((*it)->m_fileHandleTh == handle) {
      return true;
    }
  }
  return false;
}

FileHandleTh *DevFileTh::Impl::allocHandle(const DevFileParamTh &param) {
  CS cs(unknown5a350);
  FileHandleTh *handle = unknown08850.allocate();
  if (handle != nullptr) {
    handle->setup(param);
    handle->unknown1f4 = true;
  }
  return handle;
}

FileHandleTh *DevFileTh::Impl::allocWriteHandle(const char *path, const void *data, int size, int offset, IWorkEvent *event) {
  CS cs(unknown5a350);
  FileHandleTh *handle = unknown08850.allocate();
  if (handle == nullptr) {
    return nullptr;
  }
  handle->initWriter(path, const_cast<void *>(data), size, offset, event);
  handle->unknown1f4 = true;
  return handle;
}

bool DevFileTh::Impl::isLoadingBusy() {
  CS cs(unknown5a350);
  for (unknown003::iterator it = unknown02d20.begin(); it != unknown02d20.end(); ++it) {
    // The game holds the `m_node != 0` assert of operator* (fixed_list.h line 84) at 0x71007347a0-0x71007347b4 without a load of the value,
    // then returns true: a statement without effect that the game really holds. `!empty()` gives 33 instructions, `if (*it != nullptr)` 54.
    *it;
    return true;
  }
  return false;
}

FileHandleTh *DevFileTh::Impl::checkValidFile(const char *path, IWorkEvent *event) {
  CS cs(unknown5a350);
  DevFileParamTh param;
  param._08 = unknown5a340;
  param.unknown00 = path;
  param.unknown60 = event;
  FileHandleTh *handle = nullptr;
  DevFileAccessor *accessor = unknown005(getMediaType(path));
  if (accessor != nullptr && accessor->isValid()) {
    handle = allocHandle(param);
    if (handle != nullptr) {
      DevFileJobTh *job = accessor->createFileValid(unknown5a340);
      job->m_fileHandleTh = handle;
      appendRequest(job);
    }
  }
  return handle;
}

void DevFileTh::Impl::releaseRequest(DevFileJobTh *job) {
  FileHandleTh *handle = job->m_fileHandleTh;
  handle->releaseBuffer();
  delete job;
  unknown08850.deallocate(handle);
}

void DevFileTh::Impl::updateCancel() {
  for (unknown003::iterator it = unknown00000.begin(); it != unknown00000.end();) {
    DevFileJobTh *job = *it;
    if (job->unknown18) {
      it = unknown00000.erase(mm::mtl::find(unknown00000.begin(), unknown00000.end(), job));
      releaseRequest(job);
    } else {
      ++it;
    }
  }
}

void DevFileTh::Impl::tail() {
  {
    CS cs(unknown5a350);
    updateCancel();
    while (!unknown05a40.empty()) {
      DevFileJobTh *job = unknown05a40.front();
      FileHandleTh *handle = job->m_fileHandleTh;
      CBM cbm;
      if (handle->unknown94 & 0x10000) {
        cbm = CBM_UNKNOWN_4;
      } else {
        cbm = handle->unknown1e8;
      }
      handle->call(cbm);
      unknown05a40.pop_front();
      releaseRequest(job);
    }
  }
  for (u32 i = 0; i < 8; i++) {
    DevFileAccessor *accessor = unknown588b0[i];
    if (accessor != nullptr) {
      accessor->tail();
    }
  }
  for (u32 i = 0; i < 8; i++) {
    DevFileAccessor *accessor = unknown588f0[i];
    if (accessor != nullptr) {
      accessor->tail();
    }
  }
}

namespace {

// Inferred role: gives the path of a file handle and the ratio of its size already transferred; original name unknown.
void unknown111(const FileHandleTh *handle, mm::mtl::FixStr<256> &name, f32 &ratio) {
  name = handle->unknown98;
  if (handle->unknown18 != 0) {
    ratio = static_cast<f32>(handle->m_currentPtr) / static_cast<f32>(static_cast<u32>(handle->unknown18));
  } else {
    ratio = 0.0f;
  }
}

} // namespace

bool DevFileTh::Impl::getReadingInfo(mm::mtl::FixStr<256> &name, f32 &ratio) {
  CS cs(unknown5a350);
  if (name.length() == 0) {
    return false;
  }
  for (unknown003::iterator it = unknown02d20.begin(); it != unknown02d20.end(); ++it) {
    const FileHandleTh *handle = (*it)->m_fileHandleTh;
    if (handle != nullptr && handle->unknown00 >= FileHandleTh::FTYPE_UNKNOWN_1 && handle->unknown00 <= FileHandleTh::FTYPE_UNKNOWN_3) {
      unknown111(handle, name, ratio);
      return true;
    }
  }
  for (unknown003::iterator it = unknown05a40.begin(); it != unknown05a40.end(); ++it) {
    const DevFileJobTh *job = *it;
    if (job->unknown08 == 1 || job->unknown08 == 2) {
      const FileHandleTh *handle = job->m_fileHandleTh;
      if (handle != nullptr && handle->unknown00 >= FileHandleTh::FTYPE_UNKNOWN_1 && handle->unknown00 <= FileHandleTh::FTYPE_UNKNOWN_3) {
        unknown111(handle, name, ratio);
        return true;
      }
    }
  }
  ratio = 0.0f;
  return false;
}

bool DevFileTh::Impl::getWritingInfo(mm::mtl::FixStr<256> &name, f32 &ratio) {
  CS cs(unknown5a350);
  if (name.length() == 0) {
    return false;
  }
  for (unknown003::iterator it = unknown02d20.begin(); it != unknown02d20.end(); ++it) {
    const DevFileJobTh *job = *it;
    if (job->unknown08 == 1 || job->unknown08 == 2) {
      const FileHandleTh *handle = job->m_fileHandleTh;
      if (handle != nullptr && handle->unknown00 == FileHandleTh::FTYPE_UNKNOWN_4) {
        unknown111(handle, name, ratio);
        return true;
      }
    }
  }
  for (unknown003::iterator it = unknown05a40.begin(); it != unknown05a40.end(); ++it) {
    const DevFileJobTh *job = *it;
    if (job->unknown08 == 1 || job->unknown08 == 2) {
      const FileHandleTh *handle = job->m_fileHandleTh;
      if (handle != nullptr && handle->unknown00 == FileHandleTh::FTYPE_UNKNOWN_4) {
        unknown111(handle, name, ratio);
        return true;
      }
    }
  }
  ratio = 0.0f;
  return false;
}

bool DevFileTh::isSuspend() {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->isSuspend();
  }
  return false;
}

bool DevFileTh::setSuspend(bool suspend) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  file->unknown1c0->setSuspend(suspend);
  return true;
}

DevFileTh::DevFileTh(const char *name, WorkObj *parent) : DevBase(name, parent, 4), unknown1c0(new (MlMem::getProductMem()) Impl()), _1c8(0), unknown1c9(false) {
  registAccessor(MEDIA_UNKNOWN_0, DevFileNxTh::get());
  registAccessor(MEDIA_UNKNOWN_1, DevFileError::get());
  registAccessor(MEDIA_UNKNOWN_2, DevFileError::get());
  registAccessor(MEDIA_UNKNOWN_3, DevFileError::get());
  registAccessor(MEDIA_UNKNOWN_6, DevFileNxTh::get());
  if (unknown122) {
    registArchiveAccessor(MEDIA_UNKNOWN_0, DevFileArchiveNx::get());
  }
  unknown1c0->start();
}

void DevFileTh::registAccessor(MEDIA media, DevFileAccessor *accessor) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->registAccessor(media, accessor);
  }
}

void DevFileTh::removeAccessor(MEDIA media) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->removeAccessor(media);
  }
}

void DevFileTh::registArchiveAccessor(MEDIA media, DevFileAccessor *accessor) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->registArchiveAccessor(media, accessor);
  }
}

void DevFileTh::removeArchiveAccessor(MEDIA media) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->removeArchiveAccessor(media);
  }
}

u32 DevFileTh::addressAlignment(MEDIA media) {
  DevFileTh *file = get();
  if (file != nullptr) {
    // The reference places the index extension of `media` after the assert of `operator->` (0x7100736d48: `add x8, x8, w19, uxtw #3`);
    // `file->unknown1c0->unknown588b0[media]` evaluates the index first and keeps it extended in x20 across the assert (6 rows).
    DevFileTh::Impl &impl = *file->unknown1c0;
    DevFileAccessor *accessor = impl.unknown588b0[media];
    if (accessor != nullptr) {
      return accessor->addressAlignment();
    }
  }
  return 16;
}

bool DevFileTh::initialize() {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  return file->unknown1c0->initialize();
}

bool DevFileTh::finalize() {
  DevFileTh *file = get();
  if (file == nullptr) {
    return true;
  }
  return file->unknown1c0->finalize();
}

bool DevFileTh::Impl::initialize() {
  bool result = true;
  for (u32 i = 0; i < 8; i++) {
    DevFileAccessor *accessor = unknown588b0[i];
    if (accessor != nullptr && !unknown58930.test(i)) {
      if (accessor->initialize()) {
        unknown58930.set(i);
      } else {
        result = false;
      }
    }
  }
  if (unknown122) {
    for (u32 i = 0; i < 8; i++) {
      DevFileAccessor *accessor = unknown588f0[i];
      if (accessor != nullptr) {
        result &= accessor->initialize();
      }
    }
  }
  if (result) {
    loadBootArchive();
    m_initialized = true;
  }
  return result;
}

void DevFileTh::Impl::loadBootArchive() {
  if (!unknown122) {
    return;
  }
  for (const dvfl_detail::ReserveArchiveParam &archive : dvfl_detail::g_reserveArchives) {
    DevFileAccessor *accessor = unknown588b0[archive.unknown00];
    if (accessor == nullptr) {
      continue;
    }
    const char *root = accessor->getMediaRootPath();
    int size = accessor->getFileSize(archive.unknown04.c_str(), nullptr, root);
    if (size > 0) {
      DevFileParamTh param;
      param.unknown00 = archive.unknown04.c_str();
      param._08 = WorkRoot::getMemTMP();
      FileHandleTh handle;
      handle.setup(param);
      if (accessor->readBlock(&handle, root)) {
        // 0x7100731858 loads the buffer before the singleton. Passing the member directly loads it after the media index.
        void *data = handle.unknown08;
        DevFileArchiver::get()->addArchive(archive.unknown00, data, size, archive.unknown10c.c_str(), archive.unknown88.c_str());
      }
    }
  }
}

bool DevFileTh::Impl::finalize() {
  bool result = true;
  for (u32 i = 0; i < 8; i++) {
    DevFileAccessor *accessor = unknown588f0[i];
    if (accessor != nullptr) {
      result &= accessor->finalize();
    }
  }
  for (u32 i = 0; i < 8; i++) {
    DevFileAccessor *accessor = unknown588b0[i];
    if (accessor != nullptr) {
      result &= accessor->finalize();
    }
  }
  return result;
}

bool DevFileTh::wkStandbyLogin() {
  if (!Device::isColdStartReady()) {
    return false;
  }
  if (!isInitialized() && !initialize()) {
    return false;
  }
  return WorkObj::wkStandbyLogin();
}

bool DevFileTh::wkStandbyLogout() {
  if (unknown60.size() != 0 || WorkSystem::get() != nullptr || LibMain::get() != nullptr) {
    return false;
  }
  if (!finalize()) {
    return false;
  }
  return WorkObj::wkStandbyLogout();
}

void DevFileTh::initializeEnv(const char *path) {
  char buffer[1024] = {};
  initializePath(buffer, false);
}

const char *DevFileTh::getDvdRoot() {
  if (isRomMountMode()) {
    return "rom:";
  }
  return unknown120.c_str();
}

const char *DevFileTh::getSysDebugPath() {
  if (isRomMountMode()) {
    return "";
  }
  return unknown118.c_str();
}

bool DevFileTh::getTempFolder(mm::mtl::FixStr<256> &path) {
  if (unknown121.length() == 0) {
    return false;
  }
  path = unknown121;
  return true;
}

bool DevFileTh::changePcPath(mm::mtl::FixStr<256> &path, const char *file) {
  path = file;
  dvfl_detail::unknown108(path);
  MEDIA media = getMediaType(file);
  if (media == MEDIA_UNKNOWN_0) {
    path = unknown120.c_str();
    if (file[0] == '/') {
      path += file;
    } else {
      path += "/";
      path += file;
    }
  } else if (media == MEDIA_UNKNOWN_1 || media == MEDIA_UNKNOWN_2) {
    path = file;
  } else {
    return false;
  }
  return true;
}

bool DevFileTh::changePcDvdPath(mm::mtl::FixStr<256> &path) {
  dvfl_detail::unknown108(path);
  if (strcasestr(path.c_str(), unknown120.c_str()) == path.c_str()) {
    path.erase(0, unknown120.length());
    mm::mtl::FixStr<256> rest(path);
    path = unknown119.c_str();
    path += rest.c_str();
    return true;
  }
  return strcasestr(path.c_str(), unknown119.c_str()) == path.c_str();
}

bool DevFileTh::changeDvdLocalPath(mm::mtl::FixStr<256> &path) {
  dvfl_detail::unknown108(path);
  if (strcasestr(path.c_str(), unknown120.c_str()) == path.c_str()) {
    path.erase(0, unknown120.length());
  }
  return true;
}

bool DevFileTh::changeConsoleDvdPath(mm::mtl::FixStr<256> &path) {
  dvfl_detail::unknown108(path);
  if (strcasestr(path.c_str(), unknown119.c_str()) == path.c_str()) {
    path.erase(0, unknown119.length());
    mm::mtl::FixStr<256> rest(path);
    path = unknown120.c_str();
    path += rest.c_str();
    return true;
  }
  return strcasestr(path.c_str(), unknown120.c_str()) == path.c_str();
}

void DevFileTh::initializePath(const char *path, bool flag) {
  unknown122 = flag;
  mm::mtl::FixStr<128> root(path);
  if (root.length() != 0) {
    dvfl_detail::unknown108(root);
    if (root[root.length() - 1] == '/') {
      root.resize(root.length() - 1);
    }
  }
  if (root.length() == 0) {
    root = "../romdata";
  }
  unknown117 = root;
  unknown119 = root;
  unknown119 += "/";
  unknown119 += "pc";
  unknown120 = root;
  unknown120 += "/";
  unknown120 += "nx";
  unknown118 = root;
  int pos = unknown118.unknown004('/');
  if (pos != -1) {
    unknown118.erase(pos + 1, -1);
  }
  if (isRomMountMode()) {
    dvfl_detail::addMediaPath(MEDIA_UNKNOWN_0, "rom:", -1);
  } else if (path != nullptr && path[0] != '\0') {
    dvfl_detail::addMediaPath(MEDIA_UNKNOWN_0, path, -1);
  }
}

void DevFileTh::addMediaPath(MEDIA media, const char *path, int priority) {
  if (path != nullptr && path[0] != '\0') {
    dvfl_detail::addMediaPath(media, path, priority);
  }
}

void DevFileTh::registArchive(MEDIA media, const char *path, const char *file, const char *name) {
  if (get() == nullptr) {
    dvfl_detail::ReserveArchiveParam archive;
    archive.unknown00 = media;
    archive.unknown04 = path;
    archive.unknown88 = file;
    archive.unknown10c = name;
    dvfl_detail::g_reserveArchives.push_back(archive);
  } else {
    DevFileParamTh param;
    param._08 = WorkRoot::getMemTMP();
    param._54 = 16;
    param.unknown00 = path;
    int size = 0;
    void *data = readFileBlock(param, &size, nullptr);
    if (data != nullptr && size > 0) {
      DevFileArchiver::get()->addArchive(media, data, size, name, file);
      operator delete(data);
    }
  }
}

void DevFileTh::removeArchive(MEDIA media, const char *name) {
  DevFileArchiver *archiver = DevFileArchiver::get();
  if (archiver != nullptr) {
    archiver->removeArchive(media, name);
  }
}

bool DevFileTh::removeFileJob(DevFileJob *job) { return true; }

bool DevFileTh::getReadingInfo(mm::mtl::FixStr<256> &name, f32 &ratio) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->getReadingInfo(name, ratio);
  }
  return false;
}

bool DevFileTh::getWritingInfo(mm::mtl::FixStr<256> &name, f32 &ratio) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->getWritingInfo(name, ratio);
  }
  return false;
}

void DevFileTh::enableLapTimeForDebug(bool enable) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->enableLapTimeForDebug(enable);
  }
}

bool DevFileTh::isLapTimeForDebug() {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->isLapTimeForDebug();
  }
  return false;
}

bool DevFileTh::entryCb(IWorkEvent *event) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  file->unknown1c0->m_iWorkEvent = event;
  return true;
}

bool DevFileTh::removeCb(IWorkEvent *event) {
  DevFileTh *file = get();
  if (file == nullptr) {
    return false;
  }
  file->unknown1c0->m_iWorkEvent = nullptr;
  return true;
}

void DevFileTh::addEventListener(IDevFileEvent *listener) { dvfl_detail::g_FileEventListener.push_back(listener); }

void DevFileTh::removeEventListener(IDevFileEvent *listener) {
  IDevFileEvent **it = mm::mtl::find(dvfl_detail::g_FileEventListener.begin(), dvfl_detail::g_FileEventListener.end(), listener);
  if (it != dvfl_detail::g_FileEventListener.end()) {
    dvfl_detail::g_FileEventListener.erase(it);
  }
}

bool DevFileTh::isNowSaving() {
  DevFileTh *file = get();
  if (file != nullptr) {
    return file->unknown1c9;
  }
  return false;
}

void DevFileTh::setNowSaving(bool isSaving) {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c9 = isSaving;
  }
}

bool DevFileTh::checkValidFileBlock(const char *path) { return getFileSize(path, nullptr) >= 0; }

void DevFileTh::sendCommand(const char *command, const char *argument) {}

void DevFileTh::wkUpdate() {}

void DevFileTh::wkTail() {
  DevFileTh *file = get();
  if (file != nullptr) {
    file->unknown1c0->tail();
  }
}

bool DevFileTh::icbError(CERR_STRUCT *error) { return true; }

void DevFileTh::icbDecide(CERR_STRUCT *error, ERR_DECIDE decide) {}

bool DevFileReaderTh::asyncUpdate() {
  void *buffer = mtl::MemManager::allocate(WorkRoot::getMemTMP(), 0x80000, 0x1000, false, "no name", 0);
  bool isRead = false;
  for (unknown001 *it = unknown20.begin(); it != unknown20.end(); ++it) {
    m_fileHandleTh->m_currentPtr = 0;
    if (it->m_devFileAccessor->readBlockSlice(m_fileHandleTh, it->unknown08, buffer, 0x80000)) {
      isRead = true;
      break;
    }
    if (unknown18) {
      break;
    }
  }
  if (buffer != nullptr) {
    mtl::MemManager::deallocate(buffer, 0, false);
  }
  if (unknown18) {
    m_fileHandleTh->unknown94 |= 0x10000;
    m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_4;
    return false;
  }
  if (isRead) {
    m_fileHandleTh->unknown94 |= 0x40000;
    m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_2;
    unknown08 = 2;
    return true;
  }
  m_fileHandleTh->unknown94 |= 0x20000;
  m_fileHandleTh->unknown1e8 = CBM_UNKNOWN_4;
  unknown08 = -1;
  return false;
}

} // namespace ml

template mm::mtl::PtrSingleton<ml::DevFileTh>::~PtrSingleton();

template void mm::mtl::UniquePtr<ml::DevFileTh::Impl>::_safe_bool_helper::safe_bool_function() const;

template mm::mtl::FixedVector<ml::IDevFileEvent *, 8>::~FixedVector();

template mm::mtl::FixedVector<ml::dvfl_detail::LoadMediaParam, 8>::~FixedVector();

template ml::dvfl_detail::LoadMediaParam *mm::mtl::FixedVector<ml::dvfl_detail::LoadMediaParam, 8>::insert(ml::dvfl_detail::LoadMediaParam *it, const ml::dvfl_detail::LoadMediaParam &value);

template mm::mtl::FixedVector<ml::dvfl_detail::ReserveArchiveParam, 8>::~FixedVector();
