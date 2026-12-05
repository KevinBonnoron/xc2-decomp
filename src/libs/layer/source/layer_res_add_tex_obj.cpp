#include "layer/layer_res_add_tex_obj.h"

#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "layer/layer_manager.h"
#include "layer/layer_shd_manager.h"
#include "layer/layer_texture_obj.h"

namespace layer {

namespace {

struct unknown005 {
  u8 _00[0x24];
  u32 unknown24; // Inferred role: offset of the texture resource; original member name unknown.
};

} // namespace

LayerResAddTexObj::LayerResAddTexObj(const void *data, u32 index) : unknown00(nullptr), unknown08(nullptr), unknown10(data), m_layerTextureObj(nullptr) {
  unknown22 = 0;
  unknown20 = index;
}

LayerResAddTexObj::LayerResAddTexObj(grlib::CGLibTextureBuffer *texture, u32 index) {
  unknown00 = nullptr;
  unknown08 = nullptr;
  unknown22 = 0x400;
  unknown20 = index;
  unknown10_texture = texture;
  m_layerTextureObj = nullptr;
}

LayerResAddTexObj::~LayerResAddTexObj() { release(); }

void LayerResAddTexObj::release() {
  if (m_layerTextureObj != nullptr) {
    m_layerTextureObj->release();
    m_layerTextureObj = nullptr;
  }
}

// Ruling 8: the game inlines the body of LayerTextureObj::setupResource (0x710090e7d8) here (0x710090efa4 to 0x710090f038) while it keeps calls at
// its four other users. The call form `m_layerTextureObj->setupResource()` is a tail call, 34 instructions against 72: its inline cost is 280 against
// the threshold 275 at this call site (as at the four others), so the body is written out like the standalone copy.
void LayerResAddTexObj::setupResource() {
  release();
  if (unknown22 & 0x400) {
    return;
  }
  u32 offset = static_cast<const unknown005 *>(unknown10)->unknown24;
  if (offset == 0) {
    return;
  }
  m_layerTextureObj = LayerManager::get()->m_layerShdManager->m_layerTextureMan->createTextureObj(static_cast<const u8 *>(unknown10) + offset);
  LayerTextureObj *textureObj = m_layerTextureObj;
  if (textureObj->unknown28 == 0) {
    return;
  }
  if (textureObj->unknown2c >= 1) {
    const u32 *info = reinterpret_cast<const u32 *>(textureObj->unknown20 + *reinterpret_cast<const u32 *>(textureObj->unknown20));
    grlib::CGLibTexture::createTextureImagePtrs(textureObj->m_texture[0], textureObj->unknown20 + info[1], info[2], false, nullptr, true);
    for (s32 i = 1; i < textureObj->unknown2c; i++) {
      const u8 *data = textureObj->unknown20;
      grlib::CGLibTexture::createTextureImagePtrs(textureObj->m_texture[i], data + info[1 + i * 3], info[2 + i * 3], false, nullptr, true);
    }
  }
  textureObj->unknown28 = 0;
}

grlib::CGLibTextureBuffer *LayerResAddTexObj::getTexObj(u32 index) {
  if (unknown22 & 0x400) {
    return unknown10_texture;
  }
  return m_layerTextureObj->getTexture(index);
}

} // namespace layer
