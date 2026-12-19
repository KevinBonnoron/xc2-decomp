#include "layer/layer_font_tag.h"

#include "types.h"

namespace layer {

// 0x7100915770. Emits one ruby glyph per stored code, then spreads the unused ruby span across the emitted
// positions on the active axis.
void LayerFontTag::calcTagRubyEnd() {
  if (unknown490 != 0) {
    u64 coordinate = unknown38 == 0 ? 2 : 3;
    s32 start = unknown488[unknown3c];
    s32 end = unknown494[unknown3c];
    if (end > start) {
      f32 remaining = static_cast<f32>(end - start);
      unknown001 *instances = unknown50;
      for (s32 i = 0; i < unknown490; i++) {
        createRubyFontCode(unknown88[i]);
      }
      remaining -= static_cast<f32>(static_cast<u32>(unknown488[unknown3c] - start));
      if (remaining > 0.0f) {
        f32 step = remaining / (static_cast<f32>(unknown490) + 1.0f);
        for (s32 i = 0; i < unknown490; i++) {
          instances[i].unknown00[coordinate] += step * static_cast<f32>(i + 1);
        }
      }
    }
  }
  unknown490 = 0;
}

} // namespace layer
