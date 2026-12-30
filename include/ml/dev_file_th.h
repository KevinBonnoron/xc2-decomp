#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <stddef.h>

#include "ml/critical_section.h"
#include "ml/dev_base.h"
#include "ml/error_cb.h"
#include "ml/file_handle_th.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/internal/fixed_object_allocator.h"
#include "mm_mtl/singleton.h"
#include "mm_mtl/unique_ptr.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace mm {
// Evidence: DevFileTh::Impl::readFileBlock (0x7100733aa4) stores the time (FileHandleTh::m_time) and the file time (FileHandleTh::unknown1c8)
// at offsets 0 and 8 of its VAL64 argument (0x7100733bf4, 0x7100733bfc), and fw::CommonResource::updateBlock (0x7100199570) passes the first
// one as the time stamp of AssetData::AssignFromMemory. FileResTh::loadBlock (0x710073813c) passes the two u64 members at 0xe0 and 0xe8 of
// FileResTh as its VAL64 argument, followed by the buffer owner flag at 0xf0, hence the size of 16 bytes. The frame of updateBlock (VAL64
// local at sp + 16, DevFileParamTh at sp + 40, 480 byte frame) is only reproduced with a 16 byte alignment. Nothing shows that the type is a
// union, hence the struct; the name is the one of the mangled symbols.
struct alignas(16) VAL64 {
  u64 unknown00; // Inferred role: time stamp; original member name unknown.
  u64 unknown08; // Inferred role: file time; original member name unknown.
};

static_assert(sizeof(VAL64) == 0x10, "");

namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace ml {

class Thread;
class WorkObj;

class DevFileAccessor;
class DevFileJobTh;
class DevFileJob;
class IDevFileEvent;
class IWorkEvent;

enum CBM : int {
  CBM_UNKNOWN_0 = 0, // Inferred role: no callback yet, value set by FileHandleTh::init; original name unknown.
  CBM_UNKNOWN_2 = 2,
  CBM_UNKNOWN_4 = 4,
  CBM_UNKNOWN_5 = 5,
  CBM_UNKNOWN_6 = 6,
  CBM_UNKNOWN_9 = 9,   // Inferred role: file exists, set by DevFileJobValidNxTh::asyncUpdate; original name unknown.
  CBM_UNKNOWN_10 = 10, // Inferred role: file missing, set by DevFileJobValidNxTh::asyncUpdate; original name unknown.
};
enum MEDIA {
  MEDIA_UNKNOWN_0 = 0, // Inferred role: path without media prefix.
  MEDIA_UNKNOWN_1 = 1, // Inferred role: media prefix that changePcPath keeps as it is; original name unknown.
  MEDIA_UNKNOWN_2 = 2, // Inferred role: media prefix that changePcPath keeps as it is; original name unknown.
  MEDIA_UNKNOWN_3 = 3, // Inferred role: media assigned the error accessor, like 1 and 2; original name unknown.
  MEDIA_UNKNOWN_5 = 5, // Inferred role: "usb:" media prefix in getMediaType; original name unknown.
  MEDIA_UNKNOWN_6 = 6, // Inferred role: media assigned the NX accessor, like 0; original name unknown.
  MEDIA_UNKNOWN_8 = 8, // Inferred role: media count, unset media of a DevFileArchiver list.
};

namespace dvfl_detail {
// Name from _ZN2ml9DevFileTh4Impl13readFileBlockERKNS_14DevFileParamThEPiPN2mm5VAL64ERKNS_11dvfl_detail14LoadMediaParamEPNS_15DevFileAccessorE.
struct LoadMediaParam {
  MEDIA unknown00;                // Inferred role: media; original member name unknown.
  s32 unknown04;                  // Inferred role: priority; original member name unknown.
  mm::mtl::FixStr<128> unknown08; // Inferred role: archive name; original member name unknown.
};

static_assert(offsetof(LoadMediaParam, unknown08) == 0x08, "");
static_assert(sizeof(LoadMediaParam) == 0x8c, "");

// Archive registered by DevFileTh::registArchive before the archiver exists.
struct ReserveArchiveParam {
  MEDIA unknown00;                 // Inferred role: media; original member name unknown.
  mm::mtl::FixStr<128> unknown04;  // Inferred role: archive path; original member name unknown.
  mm::mtl::FixStr<128> unknown88;  // Inferred role: second registArchive name; original member name unknown.
  mm::mtl::FixStr<128> unknown10c; // Inferred role: third registArchive name; original member name unknown.
};

static_assert(offsetof(ReserveArchiveParam, unknown04) == 0x04, "");
static_assert(offsetof(ReserveArchiveParam, unknown88) == 0x88, "");
static_assert(offsetof(ReserveArchiveParam, unknown10c) == 0x10c, "");
static_assert(sizeof(ReserveArchiveParam) == 0x190, "");

// Inferred role: replaces the backslashes of a path by slashes; original name unknown.
template <int LEN> void unknown108(mm::mtl::FixStr<LEN> &path) {
  for (int i = 0; i < path.length(); i++) {
    if (path[i] == '\\') {
      path[i] = '/';
    }
  }
}

void clearLoadMedia();
void addMediaPath(MEDIA media, const char *path, int priority);
} // namespace dvfl_detail

class EventFileTh {
public:
  enum {
    TYPE_UNKNOWN_2 = 2, // Inferred role: complete; original name unknown.
    TYPE_UNKNOWN_9 = 9, // Inferred role: valid; original name unknown.
  };

  EventFileTh(CBM cbm, FileHandleTh *handle);
  void setMemHandle(mtl::ALLOC_HANDLE handle);
  void *moveFileData();

  int type;
  FileHandleTh *unknown08; // Inferred role: file handle; original member name unknown.
  mtl::ALLOC_HANDLE m_memHandle;
  void *unknown18;       // Inferred role: file size; original member name unknown.
  const char *unknown20; // Inferred role: path; original member name unknown.
  void *unknown28;       // Inferred role: file data; original member name unknown.
  s32 unknown30;         // Inferred role: read size; original member name unknown.
  void *unknown38;       // Inferred role: event; original member name unknown.
};

static_assert(offsetof(EventFileTh, unknown08) == 0x08, "");
static_assert(offsetof(EventFileTh, m_memHandle) == 0x10, "");
static_assert(offsetof(EventFileTh, unknown38) == 0x38, "");

struct DevFileParamTh {
  DevFileParamTh()
      : unknown00(nullptr), _08(), _10(nullptr), unknown40(nullptr), unknown4c(0), unknown50(0), _54(0), _58(1), _5c(0), unknown60(nullptr), unknown68(10), _6c(true), _6d(false), _6e(false) {}

  const char *unknown00; // Inferred role: path; original member name unknown.
  mtl::ALLOC_HANDLE _08;
  mm::mtl::IAllocator *_10;
  mm::mtl::FixedVector<mtl::ALLOC_HANDLE, 8> _18;
  void *unknown40; // Inferred role: buffer; original member name unknown.
  u32 unknown48;   // Inferred role: size; original member name unknown.
  u32 unknown4c;   // Inferred role: offset; original member name unknown.
  u32 unknown50;   // Inferred role: read size; original member name unknown.
  u32 _54;
  u32 _58;
  u32 _5c;
  IWorkEvent *unknown60; // Inferred role: event; original member name unknown.
  u32 unknown68;         // Inferred role: priority; original member name unknown.
  bool _6c;
  bool _6d;
  bool _6e;
};

static_assert(sizeof(DevFileParamTh) == 0x70, "");

class DevFileTh : public DevBase, public mm::mtl::PtrSingleton<DevFileTh>, public unknown201 {
public:
  class Impl {
  public:
    Impl();
    ~Impl();
    static u32 thFileLoader(void *argument);
    void thUpdate();
    void releaseRequest(DevFileJobTh *job);
    void updateCancel();
    bool isLoadingBusy();
    FileHandleTh *checkValidFile(const char *path, IWorkEvent *event);
    bool writeFileBlock(const char *path, const void *data, u32 size, int offset);
    void *readFileBlock(const DevFileParamTh &param, int *size, mm::VAL64 *time, const dvfl_detail::LoadMediaParam &media, DevFileAccessor *accessor);
    FileHandleTh *writeFile(const char *path, IWorkEvent *event, const void *data, int size, int offset);
    FileHandleTh *readFile(const DevFileParamTh &param);
    FileHandleTh *rfOpen(const DevFileParamTh &param);
    bool rfRead(FileHandleTh *handle, const DevFileParamTh &param);
    bool rfIsBusy(FileHandleTh *handle);
    bool rfClose(FileHandleTh *handle);
    bool rfIsBusy();
    void cancelRequest(FileHandleTh *handle);
    bool isValidHandle(FileHandleTh *handle);
    void suspendThread();
    bool isSuspendThread();
    void resumeThread();
    static void setSuspend(bool suspend);
    bool isSuspend() const;
    bool isInitialized();
    bool initialize();
    void loadBootArchive();
    bool finalize();
    bool getReadingInfo(mm::mtl::FixStr<256> &name, f32 &ratio);
    bool getWritingInfo(mm::mtl::FixStr<256> &name, f32 &ratio);
    void registAccessor(MEDIA media, DevFileAccessor *accessor);
    void removeAccessor(MEDIA media);
    void registArchiveAccessor(MEDIA media, DevFileAccessor *accessor);
    void removeArchiveAccessor(MEDIA media);
    int getFileSize(const char *path, mm::VAL64 *size, const dvfl_detail::LoadMediaParam &param);
    int getArchiveFileSize(const char *path, mm::VAL64 *size, const dvfl_detail::LoadMediaParam &param);
    bool getFilesBlock(char *&files, int &num, mtl::ALLOC_HANDLE handle, const char *path, const char *extension);
    bool deleteFileBlock(const char *path);
    void rfCancel(FileHandleTh *handle);
    bool isBusy();
    bool isLoading(FileHandleTh *handle);
    FileHandleTh *allocHandle(const DevFileParamTh &param);
    FileHandleTh *allocWriteHandle(const char *path, const void *data, int size, int offset, IWorkEvent *event);
    void appendRequest(DevFileJobTh *job);
    void start();
    void tail();
    bool isLapTimeForDebug() { return false; }
    static void enableLapTimeForDebug(bool enable) {}

    // Inferred role: accessor of the media of a file handle, the archive accessor first for media 0; original name unknown.
    DevFileAccessor *unknown005(MEDIA media) const {
      if (media == 0 && unknown588f0[0] != nullptr) {
        return unknown588f0[0];
      }
      return unknown588b0[media];
    }

    mm::mtl::FixedList<DevFileJobTh *, 640> unknown00000;          // Inferred role: waiting jobs; original member name unknown.
    mm::mtl::FixedList<DevFileJobTh *, 640> unknown02d20;          // Inferred role: loading jobs; original member name unknown.
    mm::mtl::FixedList<DevFileJobTh *, 640> unknown05a40;          // Inferred role: finished jobs; original member name unknown.
    mm::mtl::FixedList<DevFileJobTh *, 8> unknown08760;            // Inferred role: list only constructed and destroyed; original member name unknown.
    mm::mtl::FixedVector<Thread *, 8> unknown08808;                // Inferred role: file loader threads; original member name unknown.
    mm::mtl::FixedObjectAllocator<FileHandleTh, 640> unknown08850; // Inferred role: file handle pool; original member name unknown.
    DevFileAccessor *unknown588b0[8];                              // Inferred role: accessor per media; original member name unknown.
    DevFileAccessor *unknown588f0[8];                              // Inferred role: archive accessor per media; original member name unknown.
    mm::mtl::unknown027<8> unknown58930;                           // Inferred role: initialized media, bit per accessor (Impl::initialize, 0x71007314c4); original member name unknown.
    bool m_initialized;
    s32 unknown58938;                                   // Role and original member name unknown.
    bool unknown5893c;                                  // Role and original member name unknown.
    mm::mtl::FixedArray<FileHandleTh, 13> unknown58940; // Inferred role: handles of the opened files, one per file channel; original member name unknown.
    mtl::ALLOC_HANDLE unknown5a340;                     // Inferred role: file memory handle given to created jobs and handles; original member name unknown.
    mtl::ALLOC_HANDLE unknown5a344;                     // Inferred role: memory of the archiver; original member name unknown.
    IWorkEvent *m_iWorkEvent;                           // Inferred role: registered event callback; original member name unknown.
    CriticalSection unknown5a350;                       // Inferred role: job lock; original member name unknown.
    CriticalSection unknown5a378;                       // Inferred role: read lock; original member name unknown.
    std::atomic<bool> unknown5a3a0;                     // Inferred role: loader thread stop request; original member name unknown.
    std::atomic<s32> unknown5a3a4;                      // Inferred role: running loader threads; original member name unknown.
    std::condition_variable unknown5a3a8;               // Inferred role: signals the loader threads; original member name unknown.
    std::mutex unknown5a3b0;                            // Inferred role: mutex of the condition variable; original member name unknown.
  };

  // Inferred role: parameters of setup, read by the constructor of Impl; original member names unknown.
  struct SetupParam {
    u32 unknown00 = 3;      // Inferred role: number of loader threads.
    bool unknown04 = true;  // Role and original member name unknown.
    bool unknown05 = false; // Role and original member name unknown.
  };

  DevFileTh(const char *name, WorkObj *parent);
  ~DevFileTh() override;

  static const int INVALID_FILE_CHANNEL; // Name from the game symbol _ZN2ml9DevFileTh20INVALID_FILE_CHANNELE; also in torna and xc1de.
  static bool normalizeDvdFileName(mm::mtl::FixStr<256> &fileName, const char *path);
  static void makeMediaFileName(mm::mtl::FixStr<256> &fileName, const char *directory, const char *path);
  static FileHandleTh *checkValidFile(const char *path, IWorkEvent *event);
  static const char *getDvdRoot();
  static const char *getSysDebugPath();
  static bool getTempFolder(mm::mtl::FixStr<256> &path);
  static bool changePcPath(mm::mtl::FixStr<256> &path, const char *file);
  static bool changePcDvdPath(mm::mtl::FixStr<256> &path);
  static bool changeDvdLocalPath(mm::mtl::FixStr<256> &path);
  static bool changeConsoleDvdPath(mm::mtl::FixStr<256> &path);
  static MEDIA getMediaType(const char *path);
  static bool isInitialized();
  static bool writeFileBlock(const char *path, const void *data, u32 size, int offset);
  static FileHandleTh *writeFile(const char *path, IWorkEvent *event, const void *data, int size, int offset);
  static void flushSave();
  static FileHandleTh *rfOpen(const DevFileParamTh &param);
  static bool rfRead(FileHandleTh *handle, const DevFileParamTh &param);
  static bool rfIsBusy(FileHandleTh *handle);
  static bool rfClose(FileHandleTh *handle);
  static FileHandleTh *readFile(const DevFileParamTh &param);
  static void *readFileBlock(const DevFileParamTh &param, int *size, mm::VAL64 *time);
  static void cancel(FileHandleTh *handle, bool isForce);
  static bool isValidHandle(FileHandleTh *handle);
  static bool isLoading(FileHandleTh *handle);
  static bool rfIsBusy();
  static void registAccessor(MEDIA media, DevFileAccessor *accessor);
  static bool isBusy();
  static void rfCancel(FileHandleTh *handle);
  static bool getFilesBlock(char *&files, int &num, mtl::ALLOC_HANDLE handle, const char *path, const char *extension);
  static bool deleteFileBlock(const char *path);
  static void removeAccessor(MEDIA media);
  static void registArchiveAccessor(MEDIA media, DevFileAccessor *accessor);
  static void removeArchiveAccessor(MEDIA media);
  static u32 addressAlignment(MEDIA media);
  static const char *getSessionHioPortName();
  static bool isLoadingBusy();
  static bool initialize();
  static bool finalize();
  static void initializeEnv(const char *path);
  static void initializePath(const char *path, bool flag);
  static void addMediaPath(MEDIA media, const char *path, int priority);
  static void registArchive(MEDIA media, const char *path, const char *file, const char *name);
  static void removeArchive(MEDIA media, const char *name);
  static bool removeFileJob(DevFileJob *job);
  static void setup(const SetupParam &param);
  static bool getReadingInfo(mm::mtl::FixStr<256> &name, f32 &ratio);
  static bool getWritingInfo(mm::mtl::FixStr<256> &name, f32 &ratio);
  static void enableLapTimeForDebug(bool enable);
  static bool isLapTimeForDebug();
  static bool entryCb(IWorkEvent *event);
  static bool removeCb(IWorkEvent *event);
  static void addEventListener(IDevFileEvent *listener);
  static void removeEventListener(IDevFileEvent *listener);
  static bool isSuspend();
  static bool setSuspend(bool suspend);
  static bool isNowSaving();
  static void setNowSaving(bool isSaving);
  static int getFileSize(const char *path, mm::VAL64 *size);
  static bool checkValidFileBlock(const char *path);
  static void sendCommand(const char *command, const char *argument);
  bool wkStandbyLogout() override;
  bool wkStandbyLogin() override;
  void wkTail() override;
  void wkUpdate() override;
  bool icbError(CERR_STRUCT *error) override;
  void icbDecide(CERR_STRUCT *error, ERR_DECIDE decide) override;

  mm::mtl::UniquePtr<Impl> unknown1c0; // Inferred role: implementation; original member name unknown.
  u8 _1c8;
  bool unknown1c9; // Inferred role: now saving; original member name unknown.
};

static_assert(offsetof(DevFileTh::Impl, unknown08808) == 0x8808, "");
static_assert(offsetof(DevFileTh::Impl, unknown588b0) == 0x588b0, "");
static_assert(offsetof(DevFileTh::Impl, unknown58940) == 0x58940, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a3a8) == 0x5a3a8, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a3b0) == 0x5a3b0, "");
static_assert(sizeof(DevFileTh::Impl) == 0x5a3d0, "");

static_assert(offsetof(DevFileTh::Impl, unknown02d20) == 0x2d20, "");
static_assert(offsetof(DevFileTh::Impl, unknown05a40) == 0x5a40, "");
static_assert(offsetof(DevFileTh::Impl, unknown08808) == 0x8808, "");
static_assert(offsetof(DevFileTh::Impl, unknown08850) == 0x8850, "");
static_assert(offsetof(DevFileTh::Impl, unknown588b0) == 0x588b0, "");
static_assert(offsetof(DevFileTh::Impl, unknown588f0) == 0x588f0, "");
static_assert(offsetof(DevFileTh::Impl, unknown58930) == 0x58930, "");
static_assert(offsetof(DevFileTh::Impl, m_initialized) == 0x58934, "");
static_assert(offsetof(DevFileTh::Impl, unknown58940) == 0x58940, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a340) == 0x5a340, "");
static_assert(offsetof(DevFileTh::Impl, m_iWorkEvent) == 0x5a348, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a350) == 0x5a350, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a378) == 0x5a378, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a3a0) == 0x5a3a0, "");
static_assert(offsetof(DevFileTh::Impl, unknown5a3a4) == 0x5a3a4, "");
static_assert(sizeof(DevFileTh::Impl) == 0x5a3d0, "");
static_assert(offsetof(DevFileTh, unknown1c0) == 0x1c0, "");
static_assert(offsetof(DevFileTh, unknown1c9) == 0x1c9, "");

} // namespace ml
