#include "dr/dr_mdo_texture_man.h"

#include "dr/dr_man.h"
#include "dr/dr_res_etc_tex_list.h"
#include "dr/dr_res_list_head.h"
#include "dr/dr_res_mdo_tex_list.h"
#include "mtl/alloc_handle.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {

DrMdoTextureMan::DrMdoTextureMan(DrMan *drMan) : m_drMan(drMan), unknown08(), unknown18() {}

DrMdoTextureMan::~DrMdoTextureMan() {
  unknown08.unknown005();
  unknown18.unknown005();
}

DrResMdoTexList *DrMdoTextureMan::createTextureObj(const u8 *data) {
  DrResMdoTexList *list = unknown103(unknown08.unknown00, data);
  if (list != nullptr) {
    return list;
  }
  list = new (m_drMan->unknown10) DrResMdoTexList(data);
  if (list != nullptr) {
    unknown08.unknown004(list);
  }
  return list;
}

DrResMdoTexList *DrMdoTextureMan::createTextureObj(const u8 *header, const u8 *data) {
  DrResMdoTexList *list = unknown103(unknown08.unknown00, header);
  if (list != nullptr) {
    return list;
  }
  list = new (m_drMan->unknown10) DrResMdoTexList(header, data);
  if (list != nullptr) {
    unknown08.unknown004(list);
  }
  return list;
}

DrResMdoTexList *DrMdoTextureMan::createTextureObj(const u8 *header, DrCalcStmListObj *stmList, const u8 *data, const MdsTexHeader *stmHeader) {
  DrResMdoTexList *list = unknown103(unknown08.unknown00, stmList);
  if (list != nullptr) {
    return list;
  }
  list = new (m_drMan->unknown10) DrResMdoTexList(header, stmList, data, stmHeader);
  if (list != nullptr) {
    unknown08.unknown004(list);
  }
  return list;
}

DrResMdoTexList *DrMdoTextureMan::createTextureObj(const u8 *header, DrCalcStmListObj *stmList, const u8 *data, const u16 *stmTexIdx) {
  DrResMdoTexList *list = unknown103(unknown08.unknown00, stmList);
  if (list != nullptr) {
    return list;
  }
  list = new (m_drMan->unknown10) DrResMdoTexList(header, stmList, data, stmTexIdx);
  if (list != nullptr) {
    unknown08.unknown004(list);
  }
  return list;
}

void DrMdoTextureMan::update() {
  for (DrResMdoTexList *list = unknown08.unknown00; list != nullptr; list = list->unknown08) {
    list->update();
  }
  DrResEtcTexList *list = unknown18.unknown00;
  while (list != nullptr) {
    DrResEtcTexList *next = list->unknown08;
    if (list->unknown30 & 1) {
      unknown18.unknown001(list);
      delete list;
    }
    list = next;
  }
}

void DrMdoTextureMan::releaseTextureObj(DrResMdoTexList *list) {
  list->unknown18--;
  if (list->unknown18 < 0) {
    list->unknown18 = 0;
  }
  if (list->unknown18 > 0) {
    return;
  }
  unknown08.unknown001(list);
  delete list;
}

DrResEtcTexList *DrMdoTextureMan::createEtxTexture(const u8 *data) {
  DrResEtcTexList *list = new (m_drMan->unknown10) DrResEtcTexList(data);
  unknown18.unknown004(list);
  return list;
}

grlib::CGLibTextureBuffer *DrMdoTextureMan::getTextureID(u32 id) {
  for (DrResEtcTexList *list = unknown18.unknown00; list != nullptr; list = list->unknown08) {
    grlib::CGLibTextureBuffer *texture = list->getTextureID(id);
    if (texture != nullptr) {
      return texture;
    }
  }
  return nullptr;
}

grlib::CGLibTextureBuffer *DrMdoTextureMan::getTextureName(const char *name) {
  for (DrResEtcTexList *list = unknown18.unknown00; list != nullptr; list = list->unknown08) {
    grlib::CGLibTextureBuffer *texture = list->getTextureName(name);
    if (texture != nullptr) {
      return texture;
    }
  }
  return nullptr;
}

} // namespace ml
