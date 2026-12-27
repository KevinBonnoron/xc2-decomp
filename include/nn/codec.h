#pragma once

#include <stddef.h>

#include "types.h"

// Opus decoder of the SDK. It is not in open-ead nnheaders: the class and function names come from the imports of the
// game (_ZN2nn5codec11OpusDecoderC1Ev, _ZN2nn5codec11OpusDecoderD1Ev), the size from the layout of
// ssd::StreamController. The members are unknown.

namespace nn {
namespace codec {

class OpusDecoder {
public:
  OpusDecoder();
  ~OpusDecoder();
  // The game imports _ZNK2nn5codec11OpusDecoder17GetWorkBufferSizeEii and _ZN2nn5codec11OpusDecoder10InitializeEiiPvm;
  // ssd::StreamController::ExecOpenStream (0x710099f600) passes the sample rate and channel count, allocates the returned size and
  // aborts unless Initialize returns zero. The return types and parameter names are inferred.
  size_t GetWorkBufferSize(int sampleRate, int channelCount) const;
  int Initialize(int sampleRate, int channelCount, void *buffer, size_t bufferSize);
  // The game imports _ZN2nn5codec11OpusDecoder17DecodeInterleavedEPmPiPsmPKvm; ssd::StreamController::ExecOpusDecode
  // (0x710099fd34) treats a non-zero result as a failure. The parameter names are inferred.
  int DecodeInterleaved(size_t *outConsumed, int *outSampleCount, s16 *output, size_t outputSize, const void *input, size_t inputSize);

  u8 _00[0x30];
};

static_assert(sizeof(OpusDecoder) == 0x30, "");

} // namespace codec
} // namespace nn
