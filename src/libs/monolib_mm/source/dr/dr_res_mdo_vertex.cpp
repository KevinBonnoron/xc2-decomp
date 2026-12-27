#include "dr/dr_res_mdo_vertex.h"

#include <new>

#include "dr/dr_calc_stm_list_obj.h"
#include "dr/dr_man.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_one_uniform_block.h"
#include "grlib/cglib_uniform_array.h"
#include "grlib/cglib_vtl_mem_pool.h"
#include "grlib/cglib_vtx_index.h"
#include "grlib/cglib_vtx_vertex.h"
#include "mm_math/mm_math.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace ml {

static const GrlPrimitiveType unknown068[] = {GRL_PRIMITIVE_TRIANGLES, GRL_PRIMITIVE_QUADS, GRL_PRIMITIVE_TRIANGLE_STRIP}; // Inferred role: primitive types; original name unknown.
static const GrlIndexFormat unknown066[] = {GRL_INDEX_FORMAT_U16, GRL_INDEX_FORMAT_U32};                                   // Inferred role: index formats; original name unknown.

void DrResMdoVertex::beginVertexSetup() { unknown4e = -1; }

DrResMdoVertex::DrResMdoVertex(const u8 *resource) : unknown00(nullptr), unknown08(nullptr), unknown10(resource), unknown18(1), m_buffer(nullptr), m_drCalcStmListObj(nullptr) {
  setupVertex(resource);
}

void DrResMdoVertex::setupVertex(const u8 *resource) {
  vertexRelease();
  const unknown055 *header = reinterpret_cast<const unknown055 *>(resource);
  unknown28 = header;
  u32 vertexOffset = header->unknown00;
  unknown48 = header->unknown04;
  u32 indexOffset = header->unknown08;
  unknown4a = header->unknown0c;
  u32 etcVertexOffset = header->unknown20;
  unknown4c = header->unknown24;
  if (header->unknown1c != 0) {
    unknown30 = reinterpret_cast<const unknown049 *>(resource + header->unknown1c);
  } else {
    unknown30 = nullptr;
  }
  if (header->unknown28 != 0) {
    const unknown051 *mofBlendHeader = reinterpret_cast<const unknown051 *>(resource + header->unknown28);
    unknown38 = reinterpret_cast<const unknown050 *>(resource + mofBlendHeader->infoOffset);
  } else {
    unknown38 = nullptr;
  }

  u32 uniformVertexOffset = header->unknown34;
  m_buffer = static_cast<u8 *>(mtl::MemManager::allocate(
      DrMan::getIns()->unknown10,
      (unknown48 + unknown4c + unknown4a) * sizeof(grlib::CGLibVtxVertex) +
          (uniformVertexOffset != 0 ? sizeof(grlib::CGLibVtlMemPool) + sizeof(unknown056) + sizeof(grlib::CGLibVtxVertex) + sizeof(grlib::CGLibOneUniformBlock) : sizeof(grlib::CGLibVtlMemPool)),
      0x10,
      false,
      "no name",
      0));
  unknown50 = reinterpret_cast<grlib::CGLibVtxVertex *>(m_buffer);
  for (int i = 0; i < unknown48; i++) {
    new (&unknown50[i]) grlib::CGLibVtxVertex;
  }
  int offset = unknown48 * sizeof(grlib::CGLibVtxVertex);
  if (unknown4c != 0) {
    unknown60 = reinterpret_cast<grlib::CGLibVtxVertex *>(m_buffer + offset);
    for (int i = 0; i < unknown4c; i++) {
      new (&unknown60[i]) grlib::CGLibVtxVertex;
    }
    offset += unknown4c * sizeof(grlib::CGLibVtxVertex);
  }
  if (header->unknown34 != 0) {
    unknown70 = reinterpret_cast<unknown056 *>(m_buffer + offset);
    unknown70->unknown00 = reinterpret_cast<grlib::CGLibVtxVertex *>(m_buffer + offset + sizeof(unknown056));
    new (unknown70->unknown00) grlib::CGLibVtxVertex;
    unknown70->unknown08 = reinterpret_cast<grlib::CGLibOneUniformBlock *>(m_buffer + offset + sizeof(unknown056) + sizeof(grlib::CGLibVtxVertex));
    new (unknown70->unknown08) grlib::CGLibOneUniformBlock;
    offset += sizeof(unknown056) + sizeof(grlib::CGLibVtxVertex) + sizeof(grlib::CGLibOneUniformBlock);
  } else {
    unknown70 = nullptr;
  }
  m_resIndexObj = reinterpret_cast<grlib::CGLibVtxIndex *>(m_buffer + offset);
  for (int i = 0; i < unknown4a; i++) {
    new (&m_resIndexObj[i]) grlib::CGLibVtxIndex;
  }
  offset += unknown4a * sizeof(grlib::CGLibVtxIndex);
  unknown68 = reinterpret_cast<grlib::CGLibVtlMemPool *>(m_buffer + offset);
  new (unknown68) grlib::CGLibVtlMemPool;
  unknown68->setupBuffer(const_cast<u8 *>(reinterpret_cast<const u8 *>(unknown28)) + header->unknown30, header->unknown2c);

  const unknown046 *vertexInfos = reinterpret_cast<const unknown046 *>(resource + vertexOffset);
  for (int i = 0; i < unknown48; i++) {
    unknown50[i].createMemVertexBuff(unknown68, vertexInfos[i].unknown00, vertexInfos[i].unknown08 * vertexInfos[i].unknown04, vertexInfos[i].unknown08);
  }
  const unknown048 *etcVertexInfos = reinterpret_cast<const unknown048 *>(resource + etcVertexOffset);
  for (int i = 0; i < unknown4c; i++) {
    unknown60[i].createMemVertexBuff(unknown68, etcVertexInfos[i].unknown00, etcVertexInfos[i].unknown08 * etcVertexInfos[i].unknown04, etcVertexInfos[i].unknown08);
  }
  const unknown047 *indexInfos = reinterpret_cast<const unknown047 *>(resource + indexOffset);
  for (int i = 0; i < unknown4a; i++) {
    m_resIndexObj[i].createMemIndexBuff(unknown68, indexInfos[i].unknown00, indexInfos[i].unknown04, unknown068[indexInfos[i].unknown08], unknown066[indexInfos[i].unknown0a]);
  }
  if (header->unknown38 != 0) {
    unknown40 = reinterpret_cast<const unknown053 *>(reinterpret_cast<const u8 *>(unknown28) + header->unknown38);
  } else {
    unknown40 = nullptr;
  }
  if (header->unknown34 != 0) {
    const unknown052 *uniformInfo = reinterpret_cast<const unknown052 *>(reinterpret_cast<const u8 *>(unknown28) + header->unknown34);
    unknown70->unknown00->createMemVertexBuff(unknown68, uniformInfo->vertexOffset, uniformInfo->vertexSize, uniformInfo->vertexStride);
    unknown70->unknown08->setup(unknown68, uniformInfo->uniformSize, uniformInfo->uniformOffset);
    unknown70->unknown08->updateData();
  }
}

DrResMdoVertex::~DrResMdoVertex() { vertexRelease(); }

void DrResMdoVertex::vertexRelease() {
  if (m_buffer == nullptr) {
    return;
  }
  for (int i = 0; i < unknown48; i++) {
    unknown50[i].~CGLibVtxVertex();
  }
  for (int i = 0; i < unknown4c; i++) {
    unknown60[i].~CGLibVtxVertex();
  }
  for (int i = 0; i < unknown4a; i++) {
    m_resIndexObj[i].~CGLibVtxIndex();
  }
  if (unknown70 != nullptr) {
    unknown70->unknown00->~CGLibVtxVertex();
    unknown70->unknown08->~CGLibOneUniformBlock();
    unknown70 = nullptr;
  }
  unknown68->~CGLibVtlMemPool();
  MTL_SAFE_FREE(m_buffer);
}

void DrResMdoVertex::update() {
  if (m_drCalcStmListObj != nullptr) {
    unknown035 *res = m_drCalcStmListObj->getResVertexObj();
    if (res->unknown10 & 1) {
      changeMemVertex(res->unknown00);
    }
  }
}

bool DrResMdoVertex::isEtcVertex(int index) {
  if (unknown30 != nullptr && (unknown30[index].unknown00 & 1)) {
    return true;
  }
  return false;
}

void DrResMdoVertex::mulVertex(const mm::Mat44 &matrix, int index) {
  const u8 *resource = reinterpret_cast<const u8 *>(unknown28);
  void *buffer;
  u32 size;
  const unknown046 *info = reinterpret_cast<const unknown046 *>(resource + unknown28->unknown00) + index;
  const f32 *source = reinterpret_cast<const f32 *>(getVertexTbl(index));
  grlib::CGLibVtxVertex &vertex = unknown50[index];
  vertex.lock(&buffer, &size);
  int count = info->unknown04;
  int stride = static_cast<s32>(info->unknown08) >> 2;
  for (int i = 0; i < count; i++, source += stride) {
    mm::unknown029(*static_cast<mm::Vec3 *>(buffer), matrix, *reinterpret_cast<const mm::Vec3 *>(source));
    buffer = static_cast<f32 *>(buffer) + stride;
  }
  vertex.unlock();
}

const u8 *DrResMdoVertex::getVertexTbl(int index) const {
  const u8 *resource = reinterpret_cast<const u8 *>(unknown28);
  return resource + reinterpret_cast<const unknown046 *>(resource + unknown28->unknown00)[index].unknown00;
}

u32 DrResMdoVertex::getVertexMax(int index) const { return unknown50[index].unknown08; }

void DrResMdoVertex::setVertexBind(int index) {
  if (unknown4e != index) {
    grlib::CGLibCtlVertex::setVertex(unknown50[index]);
    unknown4e = index;
  }
}

u32 DrResMdoVertex::setWeightVertexBind(int index) {
  const u16 &vertexIdx = unknown28->unknown10[index];
  if (vertexIdx == 0) {
    return 0;
  }
  grlib::CGLibCtlVertex::setVertex(unknown50[vertexIdx]);
  unknown4e = vertexIdx;
  return unknown50[vertexIdx].unknown08;
}

const unknown054 *DrResMdoVertex::getWeightVertexInfo(int index, int pass) {
  const u8 *resource = reinterpret_cast<const u8 *>(unknown28);
  const u16 *infoIdxTbl = reinterpret_cast<const u16 *>(resource + unknown40->unknown0c);
  u32 infoIdx = infoIdxTbl[pass * 9 + index];
  if (infoIdx != 0) {
    const unknown054 *infos = reinterpret_cast<const unknown054 *>(resource + unknown40->unknown04);
    return &infos[infoIdx - 1];
  }
  return nullptr;
}

grlib::CGLibVtxVertex *DrResMdoVertex::getWeightVertex() { return &unknown50[unknown40->unknown08]; }

void DrResMdoVertex::setEtcVertexBind(int index, int stream) {
  unknown4e = -1;
  grlib::CGLibCtlVertex::setAddVertex(unknown60[unknown30[index].unknown02], 0, stream, 0);
}

void DrResMdoVertex::setMofBlendVertexBind(grlib::CGLibOneUniformArray *uniforms, int index, int stream) {
  unknown4e = -1;
  u16 mofBlendIdx = unknown30[index].unknown04;
  grlib::CGLibCtlVertex::setUniformVertex((*uniforms)[mofBlendIdx], unknown38[mofBlendIdx].unknown08, 0, stream, 0);
}

grlib::CGLibVtxVertex *DrResMdoVertex::getResVertexObj(int index) { return &unknown50[index]; }

grlib::CGLibVtxIndex *DrResMdoVertex::getResIndexObj(int index) { return &m_resIndexObj[index]; }

grlib::CGLibVtxVertex *DrResMdoVertex::getResEtcVertexObj(int index) {
  if (unknown30 == nullptr) {
    return nullptr;
  }
  if (!(unknown30[index].unknown00 & 1)) {
    return nullptr;
  }
  return &unknown60[unknown30[index].unknown02];
}

bool DrResMdoVertex::getVertexInfo(int index, const MdsMdlVertexFmt **format, int *count) {
  if (index < unknown48) {
    const u8 *resource = reinterpret_cast<const u8 *>(unknown28);
    const unknown046 *infos = reinterpret_cast<const unknown046 *>(resource + unknown28->unknown00);
    *format = reinterpret_cast<const MdsMdlVertexFmt *>(resource + infos[index].unknown0c);
    *count = infos[index].unknown10;
    return true;
  }
  return false;
}

void DrResMdoVertex::render(int index) { m_resIndexObj[index].drawIndex(); }

void DrResMdoVertex::renderIns(int index, int instanceCount) { m_resIndexObj[index].drawInsIndex(instanceCount); }

} // namespace ml
