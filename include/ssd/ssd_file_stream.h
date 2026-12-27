#pragma once
#include <stddef.h>

#include "nn/fs.h"
#include "ssd/ssd_io_stream.h"
#include "types.h"

namespace ssd {

class TextRef;
struct MemoryBlock;

class FileStream : public IoStreamBase {
public:
  FileStream();
  ~FileStream() override {
    if (IsOpen()) {
      Close();
    }
  }
  long Close() override;
  static void Initialize();
  static void Finalize();
  static long Delete(const TextRef &path);
  static long Load(const TextRef &path, MemoryBlock *block, u64 *outSize, u64 alignment);
  static long Save(const TextRef &path, const MemoryBlock &block, u64);
  void Clear();
  bool IsOpen() const override;
  long Open(const TextRef &path, OpenMode mode) override;
  long GetSize(u64 *size) const override;
  long Read(u64 size, void *buffer, u64 *readSize) override;
  long Write(u64 size, const void *buffer, u64 *writeSize) override;
  long Seek(SeekMode mode, u64 offset, u64 *position) override;
  long GetPosition(u64 *position) const override;
  long Tell(u64 *position) override;
  u64 CheckAccessSize(u64 size) override;
  // Inferred helper: size of the file, the open test being left of a compiled out assert as in Write; original name unknown.
  u64 unknown001() const {
    IsOpen();
    return unknown28;
  }

  u64 unknown20;                // Inferred role: position; original member name unknown.
  u64 unknown28;                // Inferred role: size; original member name unknown.
  nn::fs::FileHandle unknown30; // Inferred role: file handle; original member name unknown.
};

static_assert(offsetof(FileStream, unknown20) == 0x20, "");
static_assert(offsetof(FileStream, unknown30) == 0x30, "");
static_assert(sizeof(FileStream) == 0x38, "");

} // namespace ssd
