#include "ssd/ssd_extended_float.h"

#include <string.h>

#include "types.h"

namespace ssd {

void ExtendedFloat::FP64toFP80(double value) {
  // The value is stored to the stack and its bytes are read back one by one in the bit loop (str d0 at 0x71009a5dac), the bits are read through the same union.
  union {
    double d;
    u64 bits;
    u8 bytes[8];
  } in;
  in.d = value;
  // The game clears 8 + 2 bytes (str xzr at 0x71009a5db4, strh wzr at 0x71009a5de0); the last two members are written after the exponent bytes.
  for (int i = 0; i < 8; i++) {
    unknown00[i] = 0;
  }
  // The sign is read from the low byte of the double (and w10, w8, #0x80 at 0x71009a5dbc), as the game does.
  int sign = in.bits & 0x80;
  int exponent = static_cast<int>((in.bits >> 52) & 0x7ff) + 0x3c00;
  unknown00[0] = sign | (exponent >> 8);
  unknown00[1] = exponent;
  unknown00[2] = 0x80;
  unknown00[8] = 0;
  unknown00[9] = 0;
  for (int i = 0x11; i < 0x45; i++) {
    int source = i - 5;
    unknown00[i / 8] |= ((in.bytes[7 - source / 8] >> (7 - (source & 7))) & 1) << (7 - (i & 7));
  }
}

double ExtendedFloat::FP80toFP64() {
  // The bytes are read through a pointer: with the class aligned to 2 a direct read of unknown00[0] and unknown00[1] is widened to one ldrh, the game loads them separately (ldrb 0x71009a5cf4,
  // 0x71009a5cfc).
  const u8 *in = unknown00;
  u8 bytes[8] = {};
  int raw = (in[0] & 0x7f) << 8 | in[1];
  int exponent = (static_cast<s8>(in[2]) < 0 ? -0x3c00 : -0x3c01) + raw;
  bytes[6] = exponent << 4;
  bytes[7] = (in[0] & 0x80) | (exponent >> 4);
  int start = static_cast<s8>(in[2]) < 0 ? 0x11 : 0x12;
  // 52 fraction bits are moved one by one, most significant bit first. A do loop keeps the game's counter (cmp w8, #52) where the for form lets LSR count with the destination bit.
  int i = 0;
  do {
    int source = start + i;
    int destination = i + 12;
    bytes[7 - destination / 8] |= ((in[source / 8] >> (7 - (source & 7))) & 1) << (7 - (destination & 7));
    i++;
  } while (i != 0x34);
  double result;
  memcpy(&result, bytes, sizeof(result));
  return result;
}

} // namespace ssd
