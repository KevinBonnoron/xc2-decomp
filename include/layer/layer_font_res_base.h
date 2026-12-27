#pragma once
#include <stddef.h>

#include "layer/layer_base.h"
#include "types.h"

namespace layer {

class LayerFontManager;

// Inferred base class of LayerFontResObj and LayerFontIconObj; original name unknown. The font manager keeps both kinds in the same lists: they share
// the manager at 0x20, the flags at 0x28 and setupResource in vtable slot 0x18 (LayerFontManager::update at 0x71009142d4 and 0x710091436c).
class unknown088 : public LayerBase {
public:
  virtual void setupResource() = 0;

  LayerFontManager *m_layerFontManager; // Inferred role: font manager; original member name unknown.
  u32 unknown28;                        // Inferred role: flags; original member name unknown.
};

static_assert(offsetof(unknown088, m_layerFontManager) == 0x20, "");
static_assert(offsetof(unknown088, unknown28) == 0x28, "");

} // namespace layer
