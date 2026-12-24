#pragma once
#include "mm_mtl/fixstr.h"

namespace event {

class BgmUtil {
public:
  static bool checkFieldBgm(const char *name, mm::mtl::FixStr<64> &result);
};

} // namespace event
