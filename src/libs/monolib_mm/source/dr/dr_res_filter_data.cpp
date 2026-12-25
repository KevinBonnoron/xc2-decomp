#include "dr/dr_res_filter_data.h"

#include <new>

#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

DrResFilterData::DrResFilterData(DrMan *man) {
  m_drMan = man;
  unknown100 = 0;
  unknownf0 = nullptr;
  unknownf8 = 0;
  for (int i = 0; i < 4; i++) {
    unknown10[i].unknown20[0] = 0;
    unknown10[i].unknown20[1] = 0;
    unknown10[i].unknown24[0] = 0;
    unknown10[i].unknown24[1] = 0;
    unknown10[i].unknown2c = 1000.0f;
    unknown10[i].unknown30 = 60.0f;
    unknown10[i].unknown34 = 1.0f;
  }
}

DrResFilterData::~DrResFilterData() { clear(); }

void DrResFilterData::clear() {
  if (unknownf8 != 0) {
    for (int i = 0; i < unknownf8; i++) {
      unknownf0[i].~CGLibTextureBuffer();
    }
    if (unknownf0 != nullptr) {
      mtl::MemManager::deallocate(unknownf0, 0, false);
      unknownf0 = nullptr;
    }
    unknownf8 = 0;
  }
}

// Measured forms (0x710086c59c): the entry pointer walked with the loop and the `size` local reproduce the game's induction variables and the
// multiply-before-handle order; the slots are walked by pointer (an indexed loop gives 104 instructions against 107).
void DrResFilterData::setFilterData(const void *data) {
  clear();
  const u8 *bytes = static_cast<const u8 *>(data);
  const u32 *header = reinterpret_cast<const u32 *>(data);
  u32 size = header[2] * 0x70u;
  unknownf0 = static_cast<grlib::CGLibTextureBuffer *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0));
  unknownf8 = header[2];
  const unknown002 *entry = reinterpret_cast<const unknown002 *>(bytes + header[3]);
  unknown08 = entry;
  for (s32 i = 0; i < static_cast<s32>(header[2]); i++, entry++) {
    new (&unknownf0[i]) grlib::CGLibTextureBuffer();
    grlib::CGLibTexture::createTextureImagePtrs(unknownf0[i], bytes + entry->unknown00, entry->unknown04, false, nullptr, true);
  }
  for (unknown001 *slot = unknown10; slot != unknown10 + 4; slot++) {
    slot->unknown20[0] = 0;
    slot->unknown20[1] = 0;
    slot->unknown24[0] = 0;
    slot->unknown24[1] = 0;
    slot->unknown2c = 1000.0f;
    slot->unknown30 = 60.0f;
    slot->unknown34 = 1.0f;
    slot->unknown00[0] = unknownf0;
    slot->unknown00[1] = unknownf0;
    slot->unknown10[0] = unknownf0;
    slot->unknown10[1] = unknownf0;
  }
}

void DrResFilterData::update(int index) {
  DrMan *man = DrMan::get();
  DrPixlPostParm *postParm = man->unknown120[man->unknown1c98];
  bool isColTblOn = postParm->getColTblOn();
  if (index == 0) {
    if (!isColTblOn || !postParm->m_colorFilterTransZ) {
      setFilterTex(0, postParm->unknown26c, postParm->m_colorFilterFrm);
    } else {
      set2LayerFilterTex(0, postParm->unknown26c, postParm->unknown278, postParm->m_colorFilterFrm);
    }
  } else if (isColTblOn) {
    if (!postParm->m_colorFilterTransZ) {
      setFilterTex(index, postParm->unknown26c, postParm->m_colorFilterFrm);
    } else {
      set2LayerFilterTex(index, postParm->unknown26c, postParm->unknown278, postParm->m_colorFilterFrm);
    }
  }
  updateColorFileter(index);
}

void DrResFilterData::set2LayerFilterTex(int index, int first, int second, f32 time) {
  unknown10[index].unknown20[0] = first;
  unknown10[index].unknown20[1] = second;
  unknown10[index].unknown30 = time;
}

void DrResFilterData::setFilterTex(int index, int texture, f32 time) {
  unknown10[index].unknown20[0] = unknown10[index].unknown20[1] = texture;
  unknown10[index].unknown30 = time;
}

void DrResFilterData::updateColorFileter(int index) {
  int id[2];
  bool isChanged = false;
  for (int i = 0; i < 2; i++) {
    id[i] = -1;
    if (unknown10[index].unknown20[i] != -1 && unknown10[index].unknown24[i] != static_cast<u16>(unknown10[index].unknown20[i])) {
      id[i] = unknown10[index].unknown20[i];
      isChanged = true;
    }
  }
  if (isChanged) {
    unknown10[index].unknown34 = 0.0f;
    unknown10[index].unknown2c = 0.0f;
    if (unknown10[index].unknown30 == 0.0f) {
      unknown10[index].unknown34 = 1.0f;
      unknown10[index].unknown2c = unknown10[index].unknown30;
    }
    for (int i = 0; i < 2; i++) {
      unknown10[index].unknown10[i] = unknown10[index].unknown00[i];
      if (id[i] != -1) {
        unknown10[index].unknown24[i] = id[i];
        unknown10[index].unknown00[i] = findFilterTexture(id[i]);
      }
    }
  } else {
    unknown10[index].unknown2c += m_drMan->m_glbSpd;
    if (unknown10[index].unknown34 >= 1.0f) {
      unknown10[index].unknown34 = 1.0f;
      unknown10[index].unknown2c = unknown10[index].unknown30;
    } else {
      unknown10[index].unknown34 = unknown10[index].unknown2c / unknown10[index].unknown30;
      return;
    }
  }
  unknown10[index].unknown20[0] = unknown10[index].unknown20[1] = -1;
}

grlib::CGLibTextureBuffer *DrResFilterData::findFilterTexture(u32 id) const {
  for (int i = 0; i < unknownf8; i++) {
    if (unknown08[i].unknown08 == id) {
      return &unknownf0[i];
    }
  }
  return unknownf0;
}

} // namespace ml
