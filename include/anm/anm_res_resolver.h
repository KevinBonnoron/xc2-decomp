#pragma once
#include "types.h"

namespace anm {

class Binding;
class MirrorMapper;
class Skeleton;
class SimpleMapper;

class ResResolver {
public:
  virtual const Binding *importBinding(const char *name, u32 id) const = 0;
  // Returns bool: fw::AnimResAsmResolver::restoreBinding (0x710014df38) tail calls anm::AnimationImporter::restore and returns false with `mov w0, wzr` otherwise.
  virtual bool restoreBinding(const char *name, u32 id) const = 0;
  virtual const Skeleton *getSkekelton() const = 0;
  virtual const MirrorMapper *getMirrorMapper() const = 0;
  virtual const SimpleMapper *getSimpleMapper() const = 0;
};

} // namespace anm
