#pragma once

namespace fw {
class Reflection;
} // namespace fw

namespace gf {

// The createXReflection functions return references: createGFReflections (0x71005b7e38) stores each result in a ParamManager slot with the reference count incremented without a
// null test, which only a reference return (nonnull dereferenceable at the call) gives; a pointer return keeps `cbz` before every incref. The return type is not part of the symbol.
fw::Reflection &createLookAtIKReflection();
fw::Reflection &createSpineIKReflection();
fw::Reflection &createSPCIKReflection();
fw::Reflection &createSpineRotateIKReflection();
fw::Reflection &createFootIKReflection();

} // namespace gf
