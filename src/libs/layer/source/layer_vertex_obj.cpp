#include "layer/layer_vertex_obj.h"

#include <new>

#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_vtl_mem_pool.h"
#include "grlib/cglib_vtx_index.h"
#include "grlib/cglib_vtx_vertex.h"
#include "layer/layer_manager.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace layer {

LayerVertexMan::LayerVertexMan(LayerManager *manager) : m_layerManager(manager) {}

LayerVertexObj::LayerVertexObj(const u8 *data, LayerManager *manager, LayerVertexMan *vertexMan) : unknown00(nullptr), unknown08(nullptr), unknown10(data), unknown18(1), unknown60(vertexMan) {
  unknown1c = -1;
  unknown20 = nullptr;
  unknown28 = 0;
  unknown2c = 0;
  setupVertex(data, manager);
}

LayerVertexObj::~LayerVertexObj() { vertexRelease(); }

// 0x710090eab8. Written like the constructor loops of LayerTextureObj::setupResource. The pool pointer is stored in unknown58 and read back from there for
// setupBuffer (the game reloads it after the pool constructor, 0x710090eb48; a local keeps it in a register); the vertex count and the index count are
// added in that order (the game loads both through ldrsw, 0x710090eaec and 0x710090eb00, and adds them as 64 bit values for the allocation size); the index
// table is read in the arguments of createMemIndexBuff (the game loads the index array and the pool before the table, 0x710090ec78), the vertex table
// through an entry local (the game loads the table first, 0x710090ec20); the offset of the index array is a 32 bit sum (`madd w11` + `uxtw`, 0x710090ebb0).
void LayerVertexObj::setupVertex(const u8 *data, LayerManager *manager) {
  vertexRelease();
  unknown30 = data;
  const unknown001 *header = reinterpret_cast<const unknown001 *>(data);
  unknown38 = data + header->unknown00;
  unknown28 = header->unknown04;
  unknown40 = data + header->unknown08;
  unknown2c = header->unknown0c;
  unknown20 = mtl::MemManager::allocate(manager->unknown28, (static_cast<size_t>(unknown28) + unknown2c) * 0x28 + 0x30, 0x10, false, "no name", 0);
  unknown58 = static_cast<grlib::CGLibVtlMemPool *>(unknown20);
  new (unknown58) grlib::CGLibVtlMemPool();
  unknown58->setupBuffer(const_cast<u8 *>(unknown30) + header->unknown10, header->unknown14);
  unknown48 = reinterpret_cast<grlib::CGLibVtxVertex *>(static_cast<u8 *>(unknown20) + sizeof(grlib::CGLibVtlMemPool));
  for (s32 i = 0; i < unknown28; i++) {
    new (&unknown48[i]) grlib::CGLibVtxVertex();
  }
  unknown50 = reinterpret_cast<grlib::CGLibVtxIndex *>(static_cast<u8 *>(unknown20) + static_cast<u32>(unknown28 * 0x28 + 0x30));
  for (s32 i = 0; i < unknown2c; i++) {
    new (&unknown50[i]) grlib::CGLibVtxIndex();
  }
  for (s32 i = 0; i < unknown28; i++) {
    const unknown002 *entry = reinterpret_cast<const unknown002 *>(unknown38) + i;
    u32 stride = s_nVertexSize[entry->unknown08];
    unknown48[i].createMemVertexBuff(unknown58, entry->unknown00, entry->unknown04 * stride, stride);
  }
  for (s32 i = 0; i < unknown2c; i++) {
    unknown50[i].createMemIndexBuff(
        unknown58, reinterpret_cast<const unknown003 *>(unknown40)[i].unknown00, reinterpret_cast<const unknown003 *>(unknown40)[i].unknown04, GRL_PRIMITIVE_UNKNOWN_4, GRL_INDEX_FORMAT_UNKNOWN_1);
  }
}

void LayerVertexObj::vertexRelease() {
  if (unknown20 != nullptr) {
    for (s32 i = 0; i < unknown28; i++) {
      unknown48[i].~CGLibVtxVertex();
    }
    for (s32 i = 0; i < unknown2c; i++) {
      unknown50[i].~CGLibVtxIndex();
    }
    unknown58->~CGLibVtlMemPool();
    if (unknown20 != nullptr) {
      mtl::MemManager::deallocate(unknown20, 0, false);
      unknown20 = nullptr;
    }
  }
}

bool LayerVertexObj::setVertex(u32 index) {
  if (unknown1c == index) {
    return false;
  }
  unknown1c = index;
  grlib::CGLibCtlVertex::setVertex(unknown48[index]);
  return true;
}

void LayerVertexObj::render(u32 index) { unknown50[index].drawIndex(); }

void LayerVertexObj::release() {
  LayerLinkList<LayerVertexObj> *list = unknown60;
  s32 count = unknown18 - 1;
  if (unknown18 <= 0) {
    count = 0;
  }
  unknown18 = count;
  if (count <= 0) {
    list->unknown001(this);
    delete this;
  }
}

void LayerVertexMan::releaseVertexObj(LayerVertexObj *vertexObj) {
  s32 count = vertexObj->unknown18 - 1;
  if (vertexObj->unknown18 <= 0) {
    count = 0;
  }
  vertexObj->unknown18 = count;
  if (count <= 0) {
    unknown001(vertexObj);
    delete vertexObj;
  }
}

LayerVertexObj *LayerVertexMan::createVertexObj(const u8 *data) {
  for (LayerVertexObj *vertexObj = unknown00; vertexObj != nullptr; vertexObj = vertexObj->unknown08) {
    if (vertexObj->unknown10 == data) {
      vertexObj->unknown18++;
      return vertexObj;
    }
  }

  LayerVertexObj *vertexObj = new (m_layerManager->unknown28) LayerVertexObj(data, m_layerManager, this);
  if (vertexObj != nullptr) {
    unknown002(vertexObj);
  }
  return vertexObj;
}

LayerVertexMan::~LayerVertexMan() {
  LayerVertexObj *vertexObj = unknown00;
  while (vertexObj != nullptr) {
    LayerVertexObj *next = vertexObj->unknown08;
    delete vertexObj;
    vertexObj = next;
  }
  unknown10 = 0;
  unknown00 = nullptr;
  unknown08 = nullptr;
}

void LayerVertexObj::begin() { unknown1c = -1; }

} // namespace layer
