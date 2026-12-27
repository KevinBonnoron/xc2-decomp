#pragma once
#include <stddef.h>

#include "ssd/ssd_sound.h"
#include "ssd/ssd_text.h"
#include "types.h"

namespace ssd {

class IoStreamBase : public Object {
public:
  IoStreamBase() : Object(ObjectType::FILE_STREAM), unknown18(0) {}

  enum OpenMode : u8 {
    OPEN_MODE_READ = 1,
    OPEN_MODE_UNKNOWN_4 = 4, // Inferred role: create the file for saving; original name unknown.
  };

  enum SeekMode : u8 {
    SEEK_MODE_BEGIN = 1,
    SEEK_MODE_CURRENT = 2,
    SEEK_MODE_END = 3,
  };

  virtual bool IsOpen() const;
  virtual long Open(const TextRef &path, OpenMode mode);
  virtual long Open(void *data, u64 size, OpenMode mode);
  virtual long Close();
  virtual long GetSize(u64 *size) const;
  virtual long Read(u64 size, void *buffer, u64 *readSize);
  virtual long Write(u64 size, const void *buffer, u64 *writeSize);
  virtual long Seek(SeekMode mode, u64 offset, u64 *position);
  virtual long GetPosition(u64 *position) const;
  virtual long Tell(u64 *position);
  virtual u64 CheckAccessSize(u64 size);
  long GetData(u64 offset, u64 size, void *buffer, u64 *readSize);

  // Inferred role: seek to an absolute position, used to restore a saved position; original name unknown.
  void unknown001(u64 position) { Seek(SEEK_MODE_BEGIN, position, nullptr); }

  u64 unknown18; // Inferred role: cleared by the constructor; original member name unknown.
};

// The block is a base: the game zeroes it before it stores the vtable of the stream (PreLoadData, 0x710099b2b8).
class MemoryStream : public IoStreamBase, public MemoryBlock {
public:
  MemoryStream() : MemoryBlock{nullptr, 0} {}
  bool IsOpen() const override;
  long Open(void *data, u64 size, OpenMode mode) override;
  long Close() override;
  long Read(u64 size, void *buffer, u64 *readSize) override;
  long Write(u64 size, const void *buffer, u64 *writeSize) override;
  long Seek(SeekMode mode, u64 offset, u64 *position) override;
  long Tell(u64 *position) override;
  long GetSize(u64 *size) const override;
  long GetPosition(u64 *position) const override;
  u64 CheckAccessSize(u64 size) override;

  using MemoryBlock::unknown08; // Object has a member of the same name.
  u64 unknown30;                // Inferred role: position; original member name unknown.
};

static_assert(offsetof(IoStreamBase, unknown18) == 0x18, "");
static_assert(offsetof(MemoryStream, unknown30) == 0x30, "");

} // namespace ssd
