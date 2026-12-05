#include "layer/layer_acc_layout_binary.h"

#include <string.h>

#include "layer/layer_acc_manager.h"
#include "layer/layer_acc_obj_base.h"
#include "layer/layer_anime_obj.h"
#include "layer/layer_base.h"
#include "layer/layer_manager.h"
#include "layer/layer_obj.h"
#include "layer/layer_obj_util.h"

namespace layer {

LayerAccLayoutBinary::LayerAccLayoutBinary(const void *data) {
  unknown00 = static_cast<const u8 *>(data);
  const unknown002 *header = static_cast<const unknown002 *>(data);
  unknown08 = header->unknown20;
  m_lyrLayoutPosData = reinterpret_cast<const LyrLayoutPosData *>(unknown00 + header->unknown1c);
  if (header->unknown10 != 0) {
    const unknown003 *resNames = reinterpret_cast<const unknown003 *>(unknown00 + header->unknown10);
    unknown20 = reinterpret_cast<const unknown001 *>(unknown00 + resNames->unknown00);
    unknown18 = resNames->unknown04;
  } else {
    unknown20 = nullptr;
    unknown18 = 0;
  }
}

u32 LayerAccLayoutBinary::getPosIdx(const char *name) const {
  for (s32 i = 0; i < static_cast<s32>(unknown08); i++) {
    if (strcmp(name, reinterpret_cast<const char *>(unknown00 + m_lyrLayoutPosData[i].unknown04)) == 0) {
      return i;
    }
  }
  return 0xffffffff;
}

const char *LayerAccLayoutBinary::getPosName(u32 index) const {
  if (index < unknown08) {
    return reinterpret_cast<const char *>(unknown00 + m_lyrLayoutPosData[index].unknown04);
  }
  return nullptr;
}

u32 LayerAccLayoutBinary::getResIdx(const char *name) const {
  for (s32 i = 0; i < unknown18; i++) {
    if (strcmp(name, reinterpret_cast<const char *>(unknown00 + unknown20[i].unknown00)) == 0) {
      return i;
    }
  }
  return 0xffffffff;
}

const char *LayerAccLayoutBinary::getResName(u32 index) const {
  if (index < static_cast<u32>(unknown18)) {
    return reinterpret_cast<const char *>(unknown00 + unknown20[index].unknown00);
  }
  return nullptr;
}

void LayerAccLayoutBinary::setLayoutPosData(f32 &x, f32 &y, u32 index) {
  const LyrLayoutPosData *table = m_lyrLayoutPosData;
  if (index < unknown08) {
    const LyrLayoutPosData &data = table[index];
    if (LayerManager::get()->m_coordinate == LAYER_COORDINATE_PIXEL) {
      x = data.unknown2c;
      x = data.unknown2e;
    } else {
      x = data.unknown20;
      x = data.unknown24;
    }
  }
}

void LayerAccLayoutBinary::setLayoutPosData(f32 &x, f32 &y, const char *name) {
  u32 index = getPosIdx(name);
  if (index == 0xffffffff) {
    return;
  }
  setLayoutPosData(x, y, index);
}

void LayerAccLayoutBinary::setLayoutPosData(f32 &x, f32 &y, f32 &width, f32 &height, u32 index) {
  const LyrLayoutPosData *table = m_lyrLayoutPosData;
  if (index < unknown08) {
    const LyrLayoutPosData &data = table[index];
    if (LayerManager::get()->m_coordinate == LAYER_COORDINATE_PIXEL) {
      x = data.unknown2c;
      y = data.unknown2e;
      width = data.unknown30 - data.unknown2c;
      height = data.unknown32 - data.unknown2e;
    } else {
      x = data.unknown20;
      y = data.unknown24;
      width = data.unknown18;
      height = data.unknown1c;
    }
  }
}

void LayerAccLayoutBinary::setLayoutPosData(f32 &x, f32 &y, f32 &width, f32 &height, const char *name) {
  u32 index = getPosIdx(name);
  if (index == 0xffffffff) {
    return;
  }
  setLayoutPosData(x, y, width, height, index);
}

void LayerAccLayoutBinary::setLayoutObj(LayerObj *object, u32 index, bool initScale) {
  if (index < unknown08) {
    f32 info[4];
    LayerObjUtil::getLayoutInfo(info,
                                &m_lyrLayoutPosData[index],
                                static_cast<LayerCenterType>(object->m_layerResRenderInfo.m_centerType),
                                static_cast<u16>(object->m_layerResRenderInfo.m_pixelWidth),
                                static_cast<u16>(object->m_layerResRenderInfo.m_pixelHeight));
    if (initScale) {
      object->setInitPosScl(info[0], info[1], info[2], info[3]);
    } else {
      object->setInitPos(info[0], info[1]);
    }
  }
}

void LayerAccLayoutBinary::setLayoutObj(LayerObj *object, const char *name, bool initScale) {
  u32 index = getPosIdx(name);
  if (index == 0xffffffff) {
    return;
  }
  setLayoutObj(object, index, initScale);
}

// 0x71008f9880. The values are read into locals before the stores through `info` (the reference may alias the escaped `pos` array, so a load after a
// store stays behind it): the font arm copies the position as `ldp w8, w9` / `stp w8, w9` (0x71008f98e4), the x position is read as a float before the
// flip test (`ldr s1, [sp]` 0x71008f98f8, used by the fadd of the flipped arm), the position y before the first store (0x71008f9904), the two scale
// quotients are computed before their stores (`ldp s0, s2` then two fdiv then `stp`, 0x71008f9920) and the flipped arm reads the width and the y before
// the position stores (0x71008f993c). Direct `info.unknown08 = pos[0]` statements are 71 instructions; without the sclX/sclY locals 69.
void LayerAccLayoutBinary::setLayoutAnimeObj(LayerAnimeInfo &info, const LayerObj *object, u32 index, bool initScale) {
  if (index < unknown08) {
    f32 pos[4];
    LayerObjUtil::getLayoutInfo(pos,
                                &m_lyrLayoutPosData[index],
                                static_cast<LayerCenterType>(object->m_layerResRenderInfo.m_centerType),
                                static_cast<u16>(object->m_layerResRenderInfo.m_pixelWidth),
                                static_cast<u16>(object->m_layerResRenderInfo.m_pixelHeight));
    if (object->unknown18 == LAYER_OBJ_TYPE_FONT) {
      f32 x = pos[0];
      f32 y = pos[1];
      info.unknown08 = x;
      info.unknown0c = y;
      info.unknown00 |= 1;
    } else {
      f32 x = pos[0];
      if (!(object->unknowna8 & 0x2)) {
        f32 y = pos[1];
        info.unknown08 = x;
        info.unknown0c = y;
        info.unknown00 |= 1;
        if (initScale) {
          f32 sclX = pos[2] / object->m_layerResRenderInfo.unknown00;
          f32 sclY = pos[3] / object->m_layerResRenderInfo.unknown04;
          info.unknown14 = sclX;
          info.unknown18 = sclY;
          info.unknown00 |= 4;
        }
      } else {
        f32 width = pos[2];
        f32 y = pos[1];
        info.unknown08 = x + width;
        info.unknown0c = y;
        info.unknown00 |= 1;
        if (initScale) {
          f32 height = pos[3];
          info.unknown14 = width;
          info.unknown18 = height;
          info.unknown00 |= 4;
        }
      }
    }
  }
}

void LayerAccLayoutBinary::setLayoutAnimeObj(LayerAnimeInfo &info, const LayerObj *object, const char *name, bool initScale) {
  u32 index = getPosIdx(name);
  if (index == 0xffffffff) {
    return;
  }
  setLayoutAnimeObj(info, object, index, initScale);
}

} // namespace layer
