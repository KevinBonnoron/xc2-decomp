#pragma once
#include "types.h"

namespace skt {

void print_each_char(const char *text);
void errorLog(u32 errorNo, const char *message, const char *file, int line);

} // namespace skt
