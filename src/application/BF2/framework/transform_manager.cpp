#include "framework/reference_frame.h"

#include "mm_mtl/fixed_array.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/vector.h"
#include "types.h"

// The game builds these two functions (0x710017e354 and 0x710017e820) in a unit that only declares
// ReferenceFrame::syncWorldTransform: resolveWorldTrasform inlines the statements of getSyncedWorldMatrix and still calls
// syncWorldTransform. In reference_frame.cpp, which defines syncWorldTransform, it is inlined there first and the
// function has 199 instructions against the game's 307; syncWorldMatrix() (out of line, ruling 8) stays a call.
// The file name is inferred; the game's is unknown (Xenoblade Chronicles DE's assertion path
// framework/util/transform_updater.h names the header of TransformUpdater only).

namespace fw {

void TransformUpdater::resolveWorldTrasform() {
  for (u32 i = 0; i < unknown10.size(); i++) {
    if (unknown10[i]->m_referenceFrame != nullptr) {
      unknown10[i]->invalidateWorld();
    }
    unknown10[i]->getSyncedWorldMatrix();
  }
  for (u32 i = 0; i < unknown38.size(); i++) {
    if (unknown38[i]->m_referenceFrame != nullptr) {
      unknown38[i]->invalidateWorld();
    }
    unknown38[i]->getSyncedWorldMatrix();
  }
}

void TransformManager::update(u32 layerMask) {
  for (u32 layer = 0; layer < LAYER_UNKNOWN_32; layer++) {
    if ((1 << layer & layerMask) != 0) {
      for (mm::mtl::IntrusiveList<TransformUpdater>::iterator it = unknown08[layer].unknown00.begin(); it != unknown08[layer].unknown00.end(); ++it) {
        (*it).resolveWorldTrasform();
      }
    }
  }
}

} // namespace fw

template mm::mtl::PtrSingleton<fw::TransformManager>::~PtrSingleton();
