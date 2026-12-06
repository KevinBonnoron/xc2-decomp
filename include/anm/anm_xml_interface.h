#pragma once

#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"

namespace anm {

void parseArrayStr(const char *str, mm::mtl::Vector<mm::mtl::FixStr<32>> *array);

} // namespace anm
