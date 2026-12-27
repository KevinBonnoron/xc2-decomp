// Original file name from the game string C:/Monolithsoft/BF2/prog/libs/skdlib/src/skdlib/importer/skd_importer.cpp.
#include <new>
#include <string.h>

#include "anm/anm_reference_object.h"
#include "bin/bin_binary_resolver.h"
#include "mm_mtl/vector.h"    // IWYU pragma: keep
#include "skd/skd_dynamics.h" // IWYU pragma: keep

namespace skd {

ResDynamics *DynamicsImporter::import(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "SKDY", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 2) {
    return nullptr;
  }
  anm::SerialiseArg arg;
  return new (binary->unknown08) ResDynamics(arg);
}

bool DynamicsImporter::restore(void *data) { return bin::BinaryResolver::restore(data); }

} // namespace skd

template void mm::mtl::Vector<skd::ResSolver>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionShpere>::push_back(const skd::ResCollisionShpere &);
template void mm::mtl::Vector<skd::ResCollisionCapsule>::push_back(const skd::ResCollisionCapsule &);
template void mm::mtl::Vector<skd::ResCollisionPlane>::push_back(const skd::ResCollisionPlane &);
template void mm::mtl::Vector<skd::ResHingeConstraint>::push_back(const skd::ResHingeConstraint &);
template void mm::mtl::Vector<skd::ResNodeCollision>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionShpere>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionCapsule>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionPlane>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResNode>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResStickConstraint>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResSpringConstraint>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResHingeConstraint>::expand(size_t, size_t);
