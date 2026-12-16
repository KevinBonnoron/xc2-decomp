#include "layer/layer_texture_obj.h"

#include <new>

#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "layer/layer_manager.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace layer {

namespace {

struct unknown001 {
  u8 _00[4];
  s32 unknown04; // Inferred role: image count; original member name unknown.
};
} // namespace

template void LayerLinkList<LayerTextureObj>::deleteList(LayerTextureObj *node);

LayerTextureMan::LayerTextureMan(LayerManager *manager) : m_layerManager(manager) {}

LayerTextureObj::LayerTextureObj(const u8 *data, LayerManager *manager, LayerTextureMan *textureMan)
    : unknown00(nullptr), unknown08(nullptr), unknown10(data), unknown18(1), unknown2c(0), unknown38(nullptr), unknown40(textureMan) {
  unknown28 = 1;
  setupTexture(data, manager);
}

void LayerTextureObj::textureRelease() {
  if (unknown38 != nullptr) {
    for (s32 i = 0; i < unknown2c; i++) {
      m_texture[i].~CGLibTextureBuffer();
    }
    if (unknown38 != nullptr) {
      mtl::MemManager::deallocate(unknown38, 0, false);
      unknown38 = nullptr;
    }
    unknown2c = 0;
  }
}

const grlib::CGLibTextureBuffer *LayerTextureObj::getTexture(int index) const { return &m_texture[index]; }

grlib::CGLibTextureBuffer *LayerTextureObj::getTexture(int index) { return &m_texture[index]; }

LayerTextureObj::~LayerTextureObj() { textureRelease(); }

void LayerTextureObj::release() {
  LayerLinkList<LayerTextureObj> *list = unknown40;
  s32 count = unknown18 - 1;
  if (unknown18 <= 0) {
    count = 0;
  }
  unknown18 = count;
  if (count <= 0) {
    list->deleteList(this);
  }
}

void LayerTextureObj::setupTexture(const u8 *data, LayerManager *manager) {
  textureRelease();
  unknown20 = data;
  unknown2c = reinterpret_cast<const unknown001 *>(data)->unknown04;
  m_texture = static_cast<grlib::CGLibTextureBuffer *>(mtl::MemManager::allocate(manager->unknown2c, static_cast<size_t>(unknown2c) * sizeof(grlib::CGLibTextureBuffer), 0x10, false, "no name", 0));
  unknown38 = m_texture;
  for (s32 i = 0; i < unknown2c; i++) {
    new (&m_texture[i]) grlib::CGLibTextureBuffer();
  }
}

void LayerTextureObj::setupResource() {
  if (unknown28 == 0) {
    return;
  }

  if (unknown2c >= 1) {
    // Table: a leading word that is not read, then three words per entry (offset, size, unread
    // third word) at 0x710090e810; m_texture holds unknown2c buffers of 0x70 bytes (0x710090e870).
    const u32 *info = reinterpret_cast<const u32 *>(unknown20 + *reinterpret_cast<const u32 *>(unknown20));
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[0], unknown20 + info[1], info[2], false, nullptr, true);
    for (s32 i = 1; i < unknown2c; i++) {
      // Ruling 2: the local only reads a member and places the game's load. The game loads unknown20 into x8
      // and m_texture into x9 (0x710090e844, 0x710090e848); written inline the two registers swap and the
      // add x0 moves, so the three call sites stop matching at +0x6c.
      const u8 *data = unknown20;
      grlib::CGLibTexture::createTextureImagePtrs(m_texture[i], data + info[1 + i * 3], info[2 + i * 3], false, nullptr, true);
    }
  }

  unknown28 = 0;
}

LayerTextureMan::~LayerTextureMan() {
  LayerTextureObj *textureObj = unknown00;
  while (textureObj != nullptr) {
    LayerTextureObj *next = textureObj->unknown08;
    delete textureObj;
    textureObj = next;
  }
  unknown10 = 0;
  unknown00 = nullptr;
  unknown08 = nullptr;
}

void LayerTextureMan::releaseTextureObj(LayerTextureObj *textureObj) {
  s32 count = textureObj->unknown18 - 1;
  if (textureObj->unknown18 <= 0) {
    count = 0;
  }
  textureObj->unknown18 = count;
  if (count <= 0) {
    deleteList(textureObj);
  }
}

LayerTextureObj *LayerTextureMan::createTextureObj(const u8 *data) {
  for (LayerTextureObj *textureObj = unknown00; textureObj != nullptr; textureObj = textureObj->unknown08) {
    if (textureObj->unknown10 == data) {
      textureObj->unknown18++;
      return textureObj;
    }
  }

  LayerTextureObj *textureObj = new (m_layerManager->unknown28) LayerTextureObj(data, m_layerManager, this);
  if (textureObj != nullptr) {
    unknown002(textureObj);
  }
  return textureObj;
}

} // namespace layer
