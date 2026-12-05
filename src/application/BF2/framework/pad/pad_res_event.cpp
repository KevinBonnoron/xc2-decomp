#include "framework/pad/pad_res_event.h"

#include <new>
#include <string.h>

#include "anm/anm_reference_object.h"
#include "bin/bin_binary_resolver.h"
#include "mm_mtl/intrusive_ptr.h" // IWYU pragma: keep
#include "mm_mtl/vector.h"        // IWYU pragma: keep

namespace fw {

// Inferred role: header of the pad event binary; original type name unknown.
struct PadEventImporter::unknown001 {
  u32 unknown00;          // Inferred role: version, 1; original member name unknown.
  char unknown04[4];      // Inferred role: magic "PADD"; original member name unknown.
  PadResEvent *unknown08; // Inferred role: event object constructed in place; original member name unknown.
};

PadResEvent *PadEventImporter::create(void *data, const char *path) { return importBinary(data); }

PadResEvent *PadEventImporter::importBinary(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "PADD", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 1) {
    return nullptr;
  }
  // The game constructs the event in place in the loaded blob (0x7100195084, 0x710019508c), then reads the member again.
  anm::SerialiseArg arg;
  new (binary->unknown08) PadResEvent(arg);
  return binary->unknown08;
}

} // namespace fw

template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::PadResEvent const>>::expand(size_t, size_t);
template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::PadResEvent const>>::push_back(mm::mtl::IntrusivePtr<fw::PadResEvent const> const &);

template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::PadResEvent const>>::extend(size_t, size_t, const mm::mtl::IntrusivePtr<fw::PadResEvent const> &);
template void mm::mtl::Vector<mm::mtl::IntrusivePtr<fw::PadResEvent const>>::resize(size_t, const mm::mtl::IntrusivePtr<fw::PadResEvent const> &);
