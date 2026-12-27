#pragma once
#include <stddef.h>

#include "types.h"

namespace ml {

class DrPixlTileParm {
public:
  DrPixlTileParm();
  ~DrPixlTileParm();
  enum TileType {
    TILE_TYPE_UNKNOWN_0,     // Inferred role: main; original name unknown.
    TILE_TYPE_UNKNOWN_1,     // Inferred role: deferred light (DrShdLgtClustered::render); original name unknown.
    TILE_TYPE_UNKNOWN_2 = 2, // Inferred role: refraction tile; original name unknown.
    TILE_TYPE_UNKNOWN_3 = 3, // Inferred role: mpf seam map tile; original name unknown.
    TILE_TYPE_UNKNOWN_4 = 4, // Inferred role: occlusion and gpu check tile; original name unknown.
    TILE_TYPE_UNKNOWN_5 = 5, // Inferred role: global IBL proxy volume tile (DrShdLgtGlobalIBL::renderLinkList); original name unknown.
    TILE_TYPE_UNKNOWN_6 = 6, // Inferred role: global IBL full screen tile (DrShdLgtGlobalIBL::renderByLinkList); original name unknown.
    TILE_TYPE_UNKNOWN_7 = 7, // Inferred role: tmaa tile (DrPixlPostObjTMAA::renderTMAA); original name unknown.
    TILE_TYPE_UNKNOWN_8 = 8, // Inferred role: apply LUT tile (DrPixlPostObj3dLut::render_applyLUT); original name unknown.
  };

  void begin(TileType type);
  void end(TileType type);
  void update();

  struct unknown001 {
    bool unknown00; // Inferred role: tile type enabled; original member name unknown.
    u32 unknown04;  // Inferred role: tile cache width; original member name unknown.
    u32 unknown08;  // Inferred role: tile cache height; original member name unknown.
  };

  s16 unknown00;              // Inferred role: tile mode; original member name unknown.
  unknown001 unknown04[2][9]; // Inferred role: tile cache settings per mode and tile type; original member name unknown.
};

static_assert(offsetof(DrPixlTileParm, unknown00) == 0x00, "");
static_assert(offsetof(DrPixlTileParm, unknown04) == 0x04, "");
static_assert(sizeof(DrPixlTileParm) == 0xdc, "");

} // namespace ml
