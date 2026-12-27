#pragma once
#include <stddef.h>

#include "types.h"

namespace nn {
namespace fs {
struct FileHandle;
} // namespace fs
} // namespace nn

namespace movie {

// Local declaration of the SDK class the game derives StreamReader from: the name comes from the mangled symbol of
// MovieDecoderPlayer::CreateExtractor (movie::ClientStreamReader), the virtual functions are the ones StreamReader
// overrides (vtable _ZTV12StreamReader: destructors, Open, ReadAt, Close, GetSize).
class ClientStreamReader {
public:
  virtual ~ClientStreamReader() {}
  virtual bool Open(const char *path, void **handle) = 0;
  virtual size_t ReadAt(void *handle, s64 offset, void *buffer, size_t size) = 0;
  virtual bool Close(void *handle) = 0;
  virtual void GetSize(void *handle, s64 *size) = 0;
};

} // namespace movie

class StreamReader : public movie::ClientStreamReader {
public:
  StreamReader() : unknown08(nullptr), unknown10(0) {}
  ~StreamReader() override;
  bool Open(const char *path, void **handle) override;
  size_t ReadAt(void *handle, s64 offset, void *buffer, size_t size) override;
  bool Close(void *handle) override;
  void GetSize(void *handle, s64 *size) override;

  nn::fs::FileHandle *unknown08; // Inferred role: handle of the opened file, allocated by Open and freed by Close; original member name unknown.
  s64 unknown10;                 // Inferred role: size of the opened file; original member name unknown.
};

static_assert(offsetof(StreamReader, unknown08) == 0x08, "");
static_assert(offsetof(StreamReader, unknown10) == 0x10, "");
static_assert(sizeof(StreamReader) == 0x18, "");
