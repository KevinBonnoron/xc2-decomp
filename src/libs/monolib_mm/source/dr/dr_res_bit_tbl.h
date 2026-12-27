#pragma once
#include "types.h"

// Inferred macro names; macros leave no trace in the binary. Test, set and clear of one bit of a table of 32 bit words, for the users which keep
// only the pointer to the words. Inline functions are refused by these users (full checks): with the pointer and the index passed by value 59
// functions stop matching, in the other combinations of value and reference parameters 25 to 66. The shift of the index is the caller's: lsr for
// an unsigned or 16 bit one, asr for a signed one.
#define ML_BIT_TEST(bits, index) ((bits)[(index) >> 5] & (1 << ((index) & 0x1f)))
#define ML_BIT_SET(bits, index) ((bits)[(index) >> 5] |= 1 << ((index) & 0x1f))
#define ML_BIT_CLEAR(bits, index) ((bits)[(index) >> 5] &= ~(1 << ((index) & 0x1f)))

namespace ml {

// Bit table with its size; the name is in the mangled symbol of DrResMdoSeamWrkLow::updateRenderList.
struct DrResBitTbl {
  // Inferred role: reads one bit; original name unknown. The unsigned index gives the game's lsr with a signed loop counter (the read checks of the seam maps).
  u32 unknown001(u32 index) const { return ML_BIT_TEST(unknown00, index); }
  // Inferred role: sets one bit; original name unknown.
  void unknown002(u32 index) { ML_BIT_SET(unknown00, index); }
  // Inferred role: clears one bit; original name unknown.
  void unknown003(u32 index) { ML_BIT_CLEAR(unknown00, index); }

  u32 *unknown00; // Inferred role: bits; original member name unknown.
  u32 unknown08;  // Inferred role: byte size of the bits; original member name unknown.
};

static_assert(sizeof(DrResBitTbl) == 0x10, "");

} // namespace ml
