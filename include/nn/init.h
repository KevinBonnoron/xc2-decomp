#pragma once
#include <stddef.h>

// Public SDK names, as in open-ead nnheaders include/nn/init.h (https://github.com/open-ead/nnheaders); the game
// exports _ZN2nn4init19InitializeAllocatorEPvm (0x71009a9c08) and _ZN2nn4init12GetAllocatorEv (0x71009a9c5c).
namespace nn {
namespace mem {
class StandardAllocator;
} // namespace mem

namespace init {

void InitializeAllocator(void *address, size_t size);
mem::StandardAllocator *GetAllocator();

} // namespace init
} // namespace nn
