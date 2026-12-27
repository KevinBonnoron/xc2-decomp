#pragma once
#include <stddef.h>

#include "nn/result.h"

// Reconstructed from the symbols imported by the game executable (_ZN2nn2fs14CommitSaveDataEPKc,
// _ZN2nn2fs8OpenFileEPNS0_10FileHandleEPKci, _ZN2nn2fs11GetFileSizeEPlNS0_10FileHandleE,
// _ZN2nn2fs9CloseFileENS0_10FileHandleE, _ZN2nn2fs8ReadFileEPmNS0_10FileHandleElPvm, _ZN2nn2fs8ReadFileENS0_10FileHandleElPvm) and from how the game calls
// them; the parameter names, the return types and the layout of FileHandle are inferred (the game opens files with
// mode 1), no SDK header was used. Unmount follows include/nn/fs/fs_mount.h of open-ead/nnheaders;
// QueryMountRomCacheSize and MountRom follow include/nn/fs/fs_rom.h of that project, parameter names included. The
// game imports the latter two in ml::DevFileNxTh::initializeSDK (0x7100728a68).
namespace nn {
namespace account {
class Uid;
} // namespace account

namespace fs {

struct FileHandle {
  void *handle;
};

// Public SDK names, as in open-ead nnheaders: the functions in include/nn/fs/fs_files.h, WriteOption and WriteOptionFlag_Flush in
// include/nn/fs/fs_types.h. The game imports
// _ZN2nn2fs10CreateFileEPKcl and _ZN2nn2fs9WriteFileENS0_10FileHandleElPKvmRKNS0_11WriteOptionE.
// ml::DevFileNxTh::writeBlock stores the single word 1 as the option (0x710072b994).
struct WriteOption {
  int flags;
};

const int WriteOptionFlag_Flush = 1;

Result CommitSaveData(const char *mountName);
Result OpenFile(FileHandle *outHandle, const char *path, int mode);
Result GetFileSize(long *outSize, FileHandle handle);
void CloseFile(FileHandle handle);
Result ReadFile(size_t *outSize, FileHandle handle, long offset, void *buffer, size_t size);
Result ReadFile(FileHandle handle, long offset, void *buffer, size_t size);
Result CreateFile(const char *path, long size);
Result WriteFile(FileHandle handle, long offset, const void *buffer, size_t size, const WriteOption &option);
Result Unmount(const char *mountPoint);
// The game imports _ZN2nn2fs18IsSaveDataExistingERKNS_7account3UidE, _ZN2nn2fs14EnsureSaveDataERKNS_7account3UidE and
// _ZN2nn2fs13MountSaveDataEPKcRKNS_7account3UidE (ml::DevFileNxTh::initializeSave, 0x7100728b80).
bool IsSaveDataExisting(const account::Uid &uid);
Result EnsureSaveData(const account::Uid &uid);
Result MountSaveData(const char *mountName, const account::Uid &uid);
Result QueryMountRomCacheSize(size_t *size);
Result MountRom(const char *name, void *cache, size_t cache_size);

} // namespace fs
} // namespace nn
