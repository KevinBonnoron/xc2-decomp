#include "dr/dr_mdo_tex_simple_man.h"

#include "dr/dr_man.h"
#include "dr/dr_res_mdo_tex_list.h"
#include "ml/critical_section.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrMdoTexSimpleMan::DrMdoTexSimpleMan(DrMan *drMan) : m_drMan(drMan), unknown08(), unknown28(), unknown38() {}

DrMdoTexSimpleMan::~DrMdoTexSimpleMan() {
  for (int i = 0; i < 2; i++) {
    unknown08[i].unknown005();
  }
  unknown38.unknown005();
  unknown28.unknown005();
}

DrResMdoTexSimple *DrMdoTexSimpleMan::createTextureObj(const void *data, int size, bool isMiddle) {
  CS lock(DrMan::getCriticalSection());
  DrResMdoTexSimple *tex = new (m_drMan->unknown10) DrResMdoTexSimple(data, size, isMiddle);
  unknown08[DrMan::s_nDblStockIdx].unknown004(tex);
  return tex;
}

void DrMdoTexSimpleMan::update() {
  unknown38.unknown005();
  int index = DrMan::s_nDblIdx;
  DrResMdoTexSimple *tex = unknown08[index].unknown00;
  while (tex != nullptr) {
    tex->createTex();
    DrResMdoTexSimple *next = tex->unknown08;
    unknown28.unknown004(tex);
    tex = next;
  }
  unknown08[index].unknown00 = nullptr;
  unknown08[index].unknown08 = nullptr;
  tex = unknown28.unknown00;
  if (tex != nullptr) {
    // The flags are tested before the next texture is loaded (0x7100830d1c: ldr w, and, then ldr x), and the do loop behind its guard keeps the
    // join of the unlink and the append in front of the loop test (the while form tail duplicates its store, 0x7100830d58).
    do {
      bool isRelease = (tex->unknown8c & (4 << index)) != 0;
      DrResMdoTexSimple *next = tex->unknown08;
      if (isRelease) {
        unknown28.unknown001(tex);
        unknown38.unknown004(tex);
      }
      tex = next;
    } while (tex != nullptr);
  }
}

} // namespace ml
