#pragma once
#include <stddef.h>

#include "types.h"

namespace nn {
namespace os {
struct EventType;
} // namespace os
} // namespace nn

// Declarations of the NintendoSDK movie library the game imports (namespace movie, not nn). Class, function and enum
// names and signatures come from the game's import symbols, for example
// _ZN5movie7DecoderC1ENS_11DecoderTypeENS_19DecoderOutputFormatE and _ZN5movie9ExtractorC1ENS_13ContainerTypeE;
// nnheaders has no movie declarations. The virtual functions have no symbol in the game, so they are named unknownNNN
// in vtable order, with the vtable offset in a comment. The sizes come from the operator new calls of
// MovieDecoderPlayer::CreateDecoder (0x71006994dc) and MovieDecoderPlayer::CreateExtractor (0x71006993c0): 0x10 bytes.

namespace movie {

enum Status {
  Status_Success = 0,
  Status_UNKNOWN_4096 = 0x1000,  // Returned by GetMediaTime while no anchor time is set; original name unknown.
  Status_UNKNOWN_8192 = 0x2000,  // Returned by the extractor at the end of the stream; original name unknown.
  Status_UNKNOWN_4098 = 0x1002,  // Returned when an allocation fails; original name unknown.
  Status_UNKNOWN_4104 = 0x1008,  // Returned when the file cannot be opened; original name unknown.
  Status_UNKNOWN_4107 = 0x100b,  // Returned for a null argument; original name unknown.
  Status_UNKNOWN_4109 = 0x100d,  // Returned when a thread cannot be created; original name unknown.
  Status_UNKNOWN_8196 = 0x2004,  // Returned by the decoder wrappers for a null decoder; original name unknown.
  Status_UNKNOWN_12291 = 0x3003, // Returned by CreateDecoders for a null extractor; original name unknown.
};

enum ContainerType {};

enum DecoderType {};

enum DecoderOutputFormat {};

typedef void *(*AllocateFunction)(size_t size, size_t alignment, void *context);
typedef void (*FreeFunction)(void *pointer, void *context);
typedef void *(*ReallocateFunction)(void *pointer, size_t size, void *context);

void SetAllocator(AllocateFunction allocate, FreeFunction free, ReallocateFunction reallocate, void *context);
void SetCoreMask(u64 coreMask);
// The game imports _ZN5movie14StatusToStringENS_6StatusE; AudioVideoWorkerThreadFunction (0x7100698ab0) passes the
// returned pointer to a %s.
const char *StatusToString(Status status);

// The size and the four event pointers come from MovieDecoderPlayer::Initialize (0x71006981b8), which fills the two
// objects at 0xb0 and 0xd0 (0x20 bytes each) with the addresses of four events.
class DecoderEvents {
public:
  nn::os::EventType *unknown00;
  nn::os::EventType *unknown08;
  nn::os::EventType *unknown10;
  nn::os::EventType *unknown18;
};

// The size comes from the array of two objects the constructor of MovieDecoderPlayer initialises at 0xb10 (0xb18 is the
// next one); the members are unknown.
class MediaData {
public:
  MediaData();
  ~MediaData();
  MediaData &operator=(const MediaData &other);
  void Clear();
  bool FindInt32(const char *name, int *value) const;
  bool FindString(const char *name, const char **value) const;

  u8 _00[0x08];
};

// The size comes from the 0x30 byte stack object of VideoRenderer::Render (0x7100697a0c); the members are unknown.
class Buffer {
public:
  Buffer();
  Buffer(size_t capacity);
  Buffer(void *data, size_t capacity);
  Buffer(const Buffer &other);
  ~Buffer();
  Buffer &operator=(const Buffer &other);
  u8 *Base() const;
  size_t Capacity() const;
  s64 GetInt64Data() const;
  void SetInt64Data(s64 data);
  u32 GetUint32Data() const;
  void SetUint32Data(u32 data);
  void SetInt32Data(int data);
  void SetRange(int offset, int size);
  void SetDataAndCapacity(void *data, size_t capacity);
  int Size() const;
  int Offset() const;

  u8 _00[0x30];
};

class Decoder {
public:
  Decoder(DecoderType type, DecoderOutputFormat format);
  virtual ~Decoder();
  virtual Status unknown001(MediaData *format);                                                  // vtable offset 0x10
  virtual Status unknown002(DecoderEvents *events);                                              // vtable offset 0x18
  virtual Status unknown003(MediaData *format);                                                  // vtable offset 0x20
  virtual Status unknown004();                                                                   // vtable offset 0x28
  virtual Status unknown005();                                                                   // vtable offset 0x30
  virtual Status unknown006();                                                                   // vtable offset 0x38
  virtual Status unknown007();                                                                   // vtable offset 0x40
  virtual Status unknown008(int *index, int *count);                                             // vtable offset 0x48
  virtual Status unknown009(int index, Buffer *buffer);                                          // vtable offset 0x50
  virtual Status unknown010(int index, int offset, int size, s64 presentationTimeUs, u32 flags); // vtable offset 0x58
  virtual Status unknown011(int *index, s64 *presentationTimeUs, int *flags, int *count);        // vtable offset 0x60
  virtual Status unknown012(int index, Buffer *buffer);                                          // vtable offset 0x68
  virtual Status unknown013(int *first, int *second);                                            // vtable offset 0x70
  virtual Status unknown014(int index);                                                          // vtable offset 0x78
  virtual Status unknown015();                                                                   // vtable offset 0x80

  u8 _08[0x10 - 0x08];
};

class ClientStreamReader;

class Extractor {
public:
  Extractor(ContainerType type);
  virtual ~Extractor();
  virtual Status unknown001();                                             // vtable offset 0x10
  virtual Status unknown002();                                             // vtable offset 0x18
  virtual Status unknown003(int *count);                                   // vtable offset 0x20
  virtual Status unknown004(int index, MediaData *format);                 // vtable offset 0x28
  virtual Status unknown005(int index);                                    // vtable offset 0x30
  virtual Status unknown006();                                             // vtable offset 0x38
  virtual Status unknown007(s64 timeUs);                                   // vtable offset 0x40
  virtual Status unknown008(s64 *index);                                   // vtable offset 0x48
  virtual Status unknown009(Buffer *buffer);                               // vtable offset 0x50
  virtual Status unknown010();                                             // vtable offset 0x58
  virtual Status unknown011(s64 *timeUs);                                  // vtable offset 0x60
  virtual Status unknown012();                                             // vtable offset 0x68
  virtual Status unknown013();                                             // vtable offset 0x70
  virtual Status unknown014(ClientStreamReader *reader, const char *path); // vtable offset 0x78

  u8 _08[0x10 - 0x08];
};

} // namespace movie
