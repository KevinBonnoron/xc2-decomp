#include "anm/anm_xml_interface.h"
#include "mm/mm_std_base.h" // for MM_ASSERT
#include "mm_mtl/fixstr.h"  // for FixStr
#include "mm_mtl/vector.h"  // for Vector
#include "types.h"          // for u32

namespace anm {

void parseArrayStr(const char *str, mm::mtl::Vector<mm::mtl::FixStr<32>> *array) {
  if (str == nullptr) {
    return;
  }
  const char *part = str;
  char buffer[64];
  for (u32 i = 0; i + 1 < array->size(); i++) {
    const char *ret = __builtin_strchr(part, ' ');
    // The game defines this function in anm_xml_interface.h; the two asserts below keep that file and its lines.
#line 75 "../../src\\anmlib/base/anm_xml_interface.h"
    MM_ASSERT(ret);
    u32 diff = ret - part;
    MM_ASSERT(diff < 64);
    __builtin_memcpy(buffer, part, diff);
    buffer[diff] = 0;
    (*array)[i] = buffer;
    part = ret + 1;
  }
  (*array)[array->size() - 1] = part;
}

} // namespace anm
