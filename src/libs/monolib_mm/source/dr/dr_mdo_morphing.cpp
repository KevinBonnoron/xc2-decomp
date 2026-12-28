#include "dr/dr_mdo_morphing.h"

#include <string.h>

#include "dr/dr_man.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_etc_params.h"
#include "dr/dr_res_mdo_morp_obj.h"
#include "dr/dr_res_mdo_vertex.h"
#include "dr/dr_res_shd.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_one_uniform_block.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_uniform_array.h"

namespace ml {

DrMdoMorphing::DrMdoMorphing(MdoWrkMatRes *matRes, DrResMdoMorpObj *morpObj, DrResEtcPamObj *pamObj) : m_mdoWrkMatRes(matRes), m_drResMdoMorpObj(morpObj), m_drResEtcPamObj(pamObj) {}

DrMdoMorphing::~DrMdoMorphing() {}

void DrMdoMorphing::updateParms() {
  if (m_drResMdoMorpObj->unknown00 != 0) {
    return;
  }
  unknown1c = -1;
  for (u32 i = 0; i < m_drResMdoMorpObj->unknown10; i++) {
    DrResMdoMorpObj::unknown004 &entry = m_drResMdoMorpObj->unknown08[i];
    u32 description = entry.unknown18->unknown08;
    if ((description & 0xffff) == 7) {
      entry.unknown00 = m_drResEtcPamObj->m_drResEtcParams[description >> 16].getParams();
    }
  }
}

// Inferred role: the table of the morph blend of a vertex resource; original name unknown.
static inline const unknown051 *unknown001(const DrResMdoVertex *vertex) {
  return reinterpret_cast<const unknown051 *>(reinterpret_cast<const u8 *>(vertex->unknown28) + vertex->unknown28->unknown28);
}

void DrMdoMorphing::resetDefVertex() {
  const u8 *base = reinterpret_cast<const u8 *>(m_mdoWrkMatRes->m_drResMdoVertex->unknown28);
  const unknown051 *mofBlend = unknown001(m_mdoWrkMatRes->m_drResMdoVertex);
  const unknown137 *entry = reinterpret_cast<const unknown137 *>(base + mofBlend->unknown04);
  const unknown050 *infos = reinterpret_cast<const unknown050 *>(base + mofBlend->infoOffset);
  DrShdDataList *list = DrMan::getIns()->m_drShdMan->m_drShdDataList;
  grlib::CGLibPolygon::setRasterizer(1);
  DrResShdStreamOut *stmOut = list->getStmOutObj(5);
  int prevDeclaration = -1;
  for (int i = 0; i < mofBlend->unknown00; i++, entry++) {
    s8 declaration = entry->unknown10;
    if (declaration != prevDeclaration) {
      stmOut->m_drShdDataObj->setDeclarationIdx(0, declaration);
      stmOut->setupStreamShader(0);
      prevDeclaration = declaration;
    }
    u32 next = entry->unknown04 + 1;
    grlib::CGLibCtlVertex::setUniformVertex((*m_mdoWrkMatRes->unknowna8)[next], 0x20, 0, 0, 0);
    (*m_mdoWrkMatRes->unknowna8)[entry->unknown04].setStorageBuffer(0);
    grlib::CGLibCtlVertex::renderVertex(GRL_PRIMITIVE_UNKNOWN_0, infos[next].unknown04);
  }
  grlib::CGLibPolygon::setRasterizer(0);
  grlib::CGLibCtlShader::setMemoryBarrierBit(1);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: index of the morph of one weight of blendVertex (0x7100831afc), read with an unsigned index from a signed counter. Forms tried without the helper:
// `morphs[j]`, `*(morphs + j)`, an `s64` counter and a local index give `cmp x22, w8, sxtw` for `cmp w22, w8` (1 row), a `size_t` counter 2 rows, a `u32`, `s16` or `u16`
// counter 140 instructions; a cast of the counter at the call matches, and the helper states it instead (as decision 7).
static inline u16 getMorphIndex(const u16 *morphs, u32 index) { return morphs[index]; }

void DrMdoMorphing::blendVertex() {
  const u8 *base = reinterpret_cast<const u8 *>(m_mdoWrkMatRes->m_drResMdoVertex->unknown28);
  const unknown051 *mofBlend = unknown001(m_mdoWrkMatRes->m_drResMdoVertex);
  const unknown137 *entry = reinterpret_cast<const unknown137 *>(base + mofBlend->unknown04);
  const unknown050 *infos = reinterpret_cast<const unknown050 *>(base + mofBlend->infoOffset);
  DrShdDataList *list = DrMan::getIns()->m_drShdMan->m_drShdDataList;
  grlib::CGLibPolygon::setRasterizer(1);
  DrResShdStreamOut *stmOut = list->getStmOutObj(6);
  grlib::CGLibEtcUniformBlock uniform;
  bool isRebuild = false;
  int prevDeclaration = -1;
  for (int i = 0; i < mofBlend->unknown00; i++, entry++) {
    s8 declaration = entry->unknown10;
    if (declaration != prevDeclaration) {
      stmOut->m_drShdDataObj->setDeclarationIdx(0, declaration);
      stmOut->setupStreamShader(0);
      prevDeclaration = declaration;
    }
    s32 location = stmOut->unknown08[0];
    (*m_mdoWrkMatRes->unknowna8)[entry->unknown04].setStorageBuffer(0);
    u32 first = entry->unknown04 + 2;
    if (entry->unknown08 > 0) {
      const u16 *morphs = reinterpret_cast<const u16 *>(base + entry->unknown0c);
      const unknown050 *info = &infos[first];
      u32 next = first;
      for (int j = 0; j < entry->unknown08; j++, next++, info++) {
        if (info->unknown04 == 0) {
          continue;
        }
        const DrResMdoMorpObj::unknown004 *morph = m_drResMdoMorpObj->unknown08 + getMorphIndex(morphs, j);
        if (morph->unknown00 == 0.0f) {
          continue;
        }
        if (isRebuild) {
          uniform.Rebuilding();
        }
        memcpy(uniform.getBuff(), &morph->unknown00, sizeof(morph->unknown00));
        uniform.updateData(0x10);
        uniform.setUniformBlock(location);
        grlib::CGLibCtlVertex::setUniformVertex((*m_mdoWrkMatRes->unknowna8)[next], 0x20, 0, 0, 0);
        grlib::CGLibCtlVertex::renderVertex(GRL_PRIMITIVE_UNKNOWN_0, info->unknown04);
        grlib::CGLibCtlShader::setMemoryBarrierBit(1);
        isRebuild = true;
      }
    }
  }
  grlib::CGLibPolygon::setRasterizer(0);
}

void DrMdoMorphing::oldPosVertex() {
  const u8 *base = reinterpret_cast<const u8 *>(m_mdoWrkMatRes->m_drResMdoVertex->unknown28);
  const unknown051 *mofBlend = unknown001(m_mdoWrkMatRes->m_drResMdoVertex);
  const unknown137 *entry = reinterpret_cast<const unknown137 *>(base + mofBlend->unknown04);
  const unknown050 *infos = reinterpret_cast<const unknown050 *>(base + mofBlend->infoOffset);
  DrShdDataList *list = DrMan::getIns()->m_drShdMan->m_drShdDataList;
  grlib::CGLibPolygon::setRasterizer(1);
  DrResShdStreamOut *stmOut = list->getStmOutObj(8);
  stmOut->setupStreamShader(0);
  for (int i = 0; i < mofBlend->unknown00; i++, entry++) {
    u32 next = entry->unknown04 + 1;
    grlib::CGLibCtlVertex::setUniformVertex((*m_mdoWrkMatRes->unknowna8)[next], 0x20, 0, 0, 0);
    (*m_mdoWrkMatRes->unknowna8)[entry->unknown04].setStorageBuffer(0);
    grlib::CGLibCtlVertex::renderVertex(GRL_PRIMITIVE_UNKNOWN_0, infos[next].unknown04);
  }
  grlib::CGLibPolygon::setRasterizer(0);
  grlib::CGLibCtlShader::setMemoryBarrierBit(1);
}

int DrMdoMorphing::isBlendCheck() const {
  int result = 0;
  int state = 0;
  for (u32 i = 0; i < m_drResMdoMorpObj->unknown10; i++) {
    const DrResMdoMorpObj::unknown004 &entry = m_drResMdoMorpObj->unknown08[i];
    if (entry.unknown04 == entry.unknown00) {
      if (entry.unknown00 != 0.0f) {
        state = 2;
        if (result == 1) {
          return 2;
        }
      }
    } else {
      if (state == 2) {
        return 2;
      }
      if (entry.unknown00 != 0.0f) {
        return 2;
      }
      result = 1;
    }
  }
  return result;
}

void DrMdoMorphing::parmsUpdate() {
  for (u32 i = 0; i < m_drResMdoMorpObj->unknown10; i++) {
    m_drResMdoMorpObj->unknown08[i].unknown04 = m_drResMdoMorpObj->unknown08[i].unknown00;
  }
}

} // namespace ml
