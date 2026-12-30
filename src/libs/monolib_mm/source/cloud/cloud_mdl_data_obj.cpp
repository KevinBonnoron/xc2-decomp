#include "cloud/cloud_mdl_data_obj.h"

#include <new>

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_list_man.h"
#include "cloud/cloud_mdl_parts.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_mdl.h"
#include "grlib/cglib_ctl_vertex.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace cloud {

namespace {

// Inferred model resource layout from the byte offsets and counts in create (0x71007c4454); original names unknown.
struct unknown004 {
  u8 _00[0xc];
  u32 unknown0c; // Part table offset.
  s32 unknown10; // Part count.
  u32 unknown14; // Vertex index table offset.
  u8 _18[4];
  u32 unknown1c; // Buffer header offset.
};

struct unknown005 {
  u32 unknown00; // Vertex list table offset.
  s32 unknown04; // Vertex list count.
  u32 unknown08; // Memory pool offset.
  u32 unknown0c; // Memory pool size.
};

// create advances 0x10 bytes per vertex list and halves the index byte size for 16-bit indices.
struct unknown007 {
  u32 unknown00; // Vertex offset.
  u32 unknown04; // Vertex byte size.
  u32 unknown08; // Index offset.
  u32 unknown0c; // Index byte size.
};

static_assert(offsetof(unknown004, unknown1c) == 0x1c, "");
static_assert(sizeof(unknown007) == 0x10, "");

} // namespace

CloudMdlDataObj::CloudMdlDataObj()
    : unknown00(nullptr), unknown08(nullptr), unknown10(nullptr), unknown48(nullptr), unknown60(nullptr), unknown68(nullptr), unknown70(nullptr), unknown78(0), unknown7c(0), unknown80(0) {}

CloudMdlDataObj::~CloudMdlDataObj() { releaseData(); }

void CloudMdlDataObj::create(const void *data) {
  unknown48 = static_cast<const char *>(data);
  const unknown004 *header = static_cast<const unknown004 *>(data);
  const unknown001 *parts = reinterpret_cast<const unknown001 *>(unknown48 + header->unknown0c);
  unknown7c = header->unknown10;
  const unknown005 *buffers = reinterpret_cast<const unknown005 *>(unknown48 + header->unknown1c);
  const unknown007 *lists = reinterpret_cast<const unknown007 *>(unknown48 + buffers->unknown00);
  unknown78 = buffers->unknown04;

  u32 listsSize = unknown78 * sizeof(unknown003);
  u32 partsSize = unknown7c * sizeof(CloudMdlParts *);
  unknown60 = mtl::MemManager::allocate(CloudMan::get()->unknown10, partsSize + listsSize, 0x10, false, "no name", 0);
  unknown70 = static_cast<CloudMdlParts **>(unknown60);
  unknown68 = reinterpret_cast<unknown003 *>(static_cast<u8 *>(unknown60) + partsSize);

  unknown50 = parts;
  unknown58 = reinterpret_cast<const unknown002 *>(unknown48 + header->unknown14);
  unknown18.setupBuffer(const_cast<char *>(unknown48 + buffers->unknown08), buffers->unknown0c);

  for (s32 i = 0; i < unknown78; i++) {
    new (&unknown68[i].unknown00) grlib::CGLibVtxVertex();
    new (&unknown68[i].unknown28) grlib::CGLibVtxIndex();
    unknown68[i].unknown00.createMemVertexBuff(&unknown18, lists[i].unknown00, lists[i].unknown04, 12);
    unknown68[i].unknown28.createMemIndexBuff(&unknown18, lists[i].unknown08, lists[i].unknown0c / 2, GRL_PRIMITIVE_UNKNOWN_4, GRL_INDEX_FORMAT_UNKNOWN_1);
  }

  CloudMdlListMan *listMan = &CloudMan::get()->unknown50->m_cloudObjMdl->m_cloudMdlListMan;
  for (s32 i = 0; i < unknown7c; i++) {
    unknown70[i] = listMan->createObj();
    unknown70[i]->setMdl(this, i);
  }
}

void CloudMdlDataObj::releaseData() {
  for (s32 i = 0; i < unknown78; i++) {
    unknown68[i].unknown00.release();
    unknown68[i].unknown28.release();
  }
  CloudMdlListMan *listMan = &CloudMan::get()->unknown50->m_cloudObjMdl->m_cloudMdlListMan;
  for (s32 i = 0; i < unknown7c; i++) {
    listMan->releaseObj(unknown70[i]);
  }
  unknown18.release();
  if (unknown60 != nullptr) {
    mtl::MemManager::deallocate(unknown60, 0, false);
    unknown60 = nullptr;
  }
  unknown48 = nullptr;
  unknown70 = nullptr;
  unknown78 = 0;
  unknown7c = 0;
  unknown68 = nullptr;
}

void CloudMdlDataObj::setCallDisp(bool isCallDisp) {
  // The game computes the cleared and the set value into separate registers before the select.
  u32 flags = unknown80;
  u32 cleared = flags & ~3u;
  u32 set = flags | 2u;
  unknown80 = isCallDisp ? set : cleared;
}

// Sets the double-buffer half bit selected by CloudMan::s_nDblStIdx.
void CloudMdlDataObj::release() { unknown80 |= 0x40u << CloudMan::s_nDblStIdx; }

void CloudMdlDataObj::bindVertex(u32 index) {
  const unknown001 *part = unknown50 + index;
  const unknown002 *entry = unknown58 + part->unknownb4;
  grlib::CGLibCtlVertex::setVertex(unknown68[entry->unknown00].unknown00);
}

void CloudMdlDataObj::render(u32 index) {
  const unknown001 *part = unknown50 + index;
  const unknown002 *entry = unknown58 + part->unknownb4;
  u32 list = entry->unknown00;
  unknown68[list].unknown28.drawIndex(entry->unknown02, entry->unknown04 * 2);
}

bool CloudMdlDataObj::update() {
  if ((unknown80 & 0x100u) != 0) {
    return false;
  }
  u32 flags = unknown80;
  if ((flags & (0x40u << CloudMan::s_nDblDfIdx)) != 0) {
    unknown80 = (flags & ~0x101u) | 0x100u;
  } else {
    unknown80 = ((flags & 2u) == 0 ? (flags & ~3u) : (flags | 1u)) & ~2u;
  }
  return true;
}

} // namespace cloud
