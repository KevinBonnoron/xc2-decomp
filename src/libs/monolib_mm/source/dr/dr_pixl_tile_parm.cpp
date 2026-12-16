#include "dr/dr_pixl_tile_parm.h"

#include "dr/dr_man.h"
#include "grlib/cglib_gpu_cache.h"

namespace ml {

DrPixlTileParm::DrPixlTileParm() : unknown00(0) {
  for (int type = 0; type < 9; type++) {
    for (int mode = 0; mode < 2; mode++) {
      unknown04[mode][type].unknown00 = false;
      unknown04[mode][type].unknown04 = 0x40;
      unknown04[mode][type].unknown08 = 0x40;
    }
  }
  unknown04[0][1].unknown00 = true;
  unknown04[0][1].unknown04 = 0x80;
  unknown04[0][1].unknown08 = 0x80;
  unknown04[0][2].unknown00 = true;
  unknown04[0][2].unknown04 = 0x40;
  unknown04[0][2].unknown08 = 0x40;
  unknown04[0][3].unknown00 = true;
  unknown04[0][4].unknown00 = true;
  unknown04[1][4].unknown00 = true;
  unknown04[0][5].unknown00 = true;
  unknown04[0][5].unknown04 = 0x40;
  unknown04[0][5].unknown08 = 0x40;
  unknown04[1][5].unknown00 = true;
  unknown04[1][5].unknown04 = 0x20;
  unknown04[1][5].unknown08 = 0x20;
  unknown04[0][6].unknown00 = true;
  unknown04[0][6].unknown04 = 0x40;
  unknown04[0][6].unknown08 = 0x40;
  unknown04[0][7].unknown00 = true;
  unknown04[0][7].unknown04 = 0x40;
  unknown04[0][7].unknown08 = 0x40;
}

DrPixlTileParm::~DrPixlTileParm() {}

void DrPixlTileParm::begin(TileType type) {
  if (unknown04[unknown00][TILE_TYPE_UNKNOWN_0].unknown00) {
    if (type != TILE_TYPE_UNKNOWN_0) {
      return;
    }
  } else if (!unknown04[unknown00][type].unknown00) {
    return;
  }
  grlib::CGLibGPUCache::setTiledCacheSize(unknown04[unknown00][type].unknown04, unknown04[unknown00][type].unknown08);
  grlib::CGLibGPUCache::setTiledCacheAction(GRL_TILED_CACHE_ACTION_UNKNOWN_1);
}

void DrPixlTileParm::end(TileType type) {
  if (unknown04[unknown00][TILE_TYPE_UNKNOWN_0].unknown00) {
    if (type != TILE_TYPE_UNKNOWN_0) {
      return;
    }
  } else if (!unknown04[unknown00][type].unknown00) {
    return;
  }
  grlib::CGLibGPUCache::setTiledCacheAction(GRL_TILED_CACHE_ACTION_UNKNOWN_3);
  grlib::CGLibGPUCache::setTiledCacheAction(GRL_TILED_CACHE_ACTION_UNKNOWN_2);
}

void DrPixlTileParm::update() { unknown00 = DrMan::get()->unknown1c60 == 0; }

} // namespace ml
