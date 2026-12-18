#include "cloud/cloud_mdl_data_obj.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_list_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_mdl.h"
#include "grlib/cglib_ctl_vertex.h"
#include "mtl/mem_manager.h"

namespace cloud {

CloudMdlDataObj::CloudMdlDataObj()
    : unknown00(nullptr), unknown08(nullptr), unknown10(nullptr), unknown48(nullptr), unknown60(nullptr), unknown68(nullptr), unknown70(nullptr), unknown78(0), unknown7c(0), unknown80(0) {}

CloudMdlDataObj::~CloudMdlDataObj() { releaseData(); }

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
  unknown001 *part = unknown50 + index;
  unknown002 *entry = unknown58 + part->unknownb4;
  grlib::CGLibCtlVertex::setVertex(unknown68[entry->unknown00].unknown00);
}

void CloudMdlDataObj::render(u32 index) {
  unknown001 *part = unknown50 + index;
  unknown002 *entry = unknown58 + part->unknownb4;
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
    u32 cleared = flags & ~3u;
    u32 set = flags | 1u;
    u32 next = (flags & 2u) == 0 ? cleared : set;
    unknown80 = next & ~2u;
  }
  return true;
}

} // namespace cloud
