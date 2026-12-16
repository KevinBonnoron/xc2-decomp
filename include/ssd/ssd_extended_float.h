#pragma once
#include "types.h"

namespace ssd {

// 80 bit extended precision value in big endian byte order (sign and 15 bit exponent, then the 64 bit significand with its
// explicit integer bit), as stored by AIFF files. The game copies the value with halfword loads and stores
// (AudioFileAiff::ReadAiffCommon, 0x71009a57e4 to 0x71009a5814) and clears it as 8 + 2 bytes (FP64toFP80, 0x71009a5db4 and
// 0x71009a5de0), so its alignment is 2.
class alignas(2) ExtendedFloat {
public:
  void FP64toFP80(double value);
  double FP80toFP64();

  u8 unknown00[10]; // Inferred role: big endian 80 bit value; original member name unknown.
};

static_assert(sizeof(ExtendedFloat) == 0xa, "");

} // namespace ssd
