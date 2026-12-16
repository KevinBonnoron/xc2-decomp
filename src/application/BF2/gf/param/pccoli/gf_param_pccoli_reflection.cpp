// Original file name from the game string C:/Monolithsoft/BF2/prog/application/BF2/gf/param/pccoli/gf_param_pccoli_reflection.cpp.
#include "gf/param/pccoli/gf_param_pccoli_reflection.h"

#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reflection.h"
#include "gf/param/pccoli/gf_param_pccoli.h"
#include "mm_mtl/vector.h"

namespace gf {

fw::Reflection &createReflectionPcColi() {
#line 25
  fw::Reflection *reflection = new (fw::Allocator::getDebAllocator(), 16, __FILE__, __LINE__) fw::Reflection();
  reflection->unknown10.resize(1, nullptr);
  PcColiParam::createReflection(reflection, "pccoli", 0);
  return *reflection;
}

} // namespace gf
