#include "dr/dr_res_mdo_seam_wrk_low.h"

#include <string.h>

#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_mdo_alp_tbl.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_base.h"
#include "grlib/cglib_vtx_instans.h"
#include "ml/align.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

f32 DrResMdoSeamWrkLow::SEAM_LOWEMAP_READ_CHECK = 4000.0f;

DrResMdoSeamWrkLow::DrResMdoSeamWrkLow()
    : m_mdoWrkMatRes(nullptr), m_drResMdoSeamMemObj(nullptr), m_drResMdoAlpTbl(nullptr), unknown88(nullptr), unknown9c(0), unknowna0(0), unknowna4(0), unknowna8(0), unknownac(0), unknownb0(0),
      unknownb4(0), unknownb6(0) {}

DrResMdoSeamWrkLow::~DrResMdoSeamWrkLow() { release(); }

void DrResMdoSeamWrkLow::release() {
  grlib::CGLibVtxInstans *instans = m_drResMdoAlpTbl;
  if (instans != nullptr) {
    instans->release();
    instans->~CGLibVtxInstans();
    m_drResMdoAlpTbl = nullptr;
  }
  if (m_mdoWrkMatRes != nullptr) {
    mtl::MemManager::deallocate(m_mdoWrkMatRes, 0, false);
    m_mdoWrkMatRes = nullptr;
  }
  if (unknown88 != nullptr) {
    mtl::MemManager::deallocate(unknown88, 0, false);
    unknown88 = nullptr;
  }
  unknown9c = 0;
  m_drResMdoSeamMemObj = nullptr;
}

void DrResMdoSeamWrkLow::setupWork(MdoWrkMatRes *matRes, grlib::CGLibTriUniformArray *uniforms, mtl::ALLOC_HANDLE handle, const MdsSeamLowMapHead *head, const MdsSeamLowData *data, u32 max) {
  unknown9c = 0;
  m_mdoWrkMatRes = matRes;
  unknown20 = data;
  m_mdsSeamLowMapHead = head;
  unknownb0 = data->unknown2c;
  matRes->unknowna0 = uniforms;
  u32 size = matRes->unknown20->unknown54 * sizeof(unknown504);
  if (head->unknown2c != 0) {
    size += DrResMdoAlpTbl::calcCntWorkSize(head->unknown2c);
  } else {
    size += DrResMdoAlpTbl::calcCntWorkSize(m_mdoWrkMatRes->unknown170);
  }
  size = unknown991<32>(size);
  unknown98 = (matRes->unknown30 / 32 + 1) * 4;
  unknown98 = (matRes->unknown30 << 8 | 0x80) + unknown98;
  unknown98 = unknown990<32>(unknown98);
  size += unknown98;
  unknown88 = mtl::MemManager::allocate(handle, size, 0x20, false, "no name", 0);
  unknown38 = static_cast<unknown504 *>(unknown88);
  u32 meshSize = matRes->unknown20->unknown54 * sizeof(unknown504);
  m_drResMdoAlpTbl = reinterpret_cast<DrResMdoAlpTbl *>(static_cast<u8 *>(unknown88) + meshSize);
  u32 offset;
  if (head->unknown2c != 0) {
    offset = meshSize + DrResMdoAlpTbl::createCnt(static_cast<u8 *>(unknown88) + meshSize, head->unknown2c);
  } else {
    offset = meshSize + DrResMdoAlpTbl::createCnt(static_cast<u8 *>(unknown88) + meshSize, m_mdoWrkMatRes->unknown170);
  }
  offset = unknown991<32>(offset);
  unknown90 = reinterpret_cast<u32 *>(static_cast<u8 *>(unknown88) + offset);
  offset += (matRes->unknown30 / 32 + 1) * 4;
  unknown48 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown50 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown58 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown60 = reinterpret_cast<unknown504 **>(static_cast<u8 *>(unknown88) + offset);
  offset += matRes->unknown30 * 8 * sizeof(unknown504 *);
  unknown68 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + offset);
  unknown70 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + (offset + 0x20));
  unknown78 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + (offset + 0x40));
  unknown80 = reinterpret_cast<s32 *>(static_cast<u8 *>(unknown88) + (offset + 0x60));
  memset(unknown90, 0, unknown98);
  unknownb6 = 0;
}

void DrResMdoSeamWrkLow::changeMemCall() {
  m_mdsSeamLowMapHead = reinterpret_cast<const MdsSeamLowMapHead *>(m_drResMdoSeamMemObj->m_buffer);
  unknown9c |= 0x60;
}

void DrResMdoSeamWrkLow::callRenderListLowMap(const MdsMdlInfoHeader *info, u32 offset, int index, bool isFade) {
  int base = info->unknown0e * 8;
  if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_0) {
    unknownac |= 1;
    stockRenderListLowMap(base, 0, offset, index, isFade);
    if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) {
      unknownac |= 0x10;
      stockRenderListLowMap(base, 4, offset, index, false);
    }
  } else if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) {
    unknownac |= 0x10;
    stockRenderListLowMap(base, 4, offset, index, false);
  } else if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_6) {
    unknownac |= 0x20;
    stockRenderListLowMap(base, 5, offset, index, false);
  } else if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_3) {
    unknownac |= 2;
    stockRenderListLowMap(base, 1, offset, index, false);
  }
  if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_5) {
    unknownac |= 8;
    stockRenderListLowMap(base, 3, offset, index, false);
  }
  if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_2) {
    unknownac |= 4;
    stockRenderListLowMap(base, 2, offset, index, false);
  }
  if ((m_mdoWrkMatRes->unknown28 + info->unknown0e)->unknown04 & MdsMatInfoHeader::unknown015_23) {
    if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_6) {
      unknownac |= 0x200;
    } else {
      unknownac |= 0x100;
    }
  }
}

void DrResMdoSeamWrkLow::stockRenderListLowMap(int base, u32 kind, u32 offset, int index, bool isAlpha) {
  int slot = base + kind;
  unknown504 *entry = &unknown38[unknowna4];
  if (!isAlpha) {
    if (unknown50[slot] == nullptr) {
      unknown48[unknown68[kind] + m_mdoWrkMatRes->unknown30 * kind] = entry;
      unknown68[kind]++;
    } else {
      unknown50[slot]->unknown04 = unknowna4 + 1;
    }
    unknown50[slot] = entry;
    entry->unknown0a &= ~2;
  } else {
    if (unknown60[slot] == nullptr) {
      unknown58[unknown78[kind] + m_mdoWrkMatRes->unknown30 * kind] = entry;
      unknown78[kind]++;
    } else {
      unknown60[slot]->unknown04 = unknowna4 + 1;
    }
    unknown60[slot] = entry;
    if (unknown9c & 8) {
      entry->unknown0a |= 2;
    } else {
      entry->unknown0a &= ~2;
    }
  }
  entry->unknown08 = index;
  entry->unknown00 = offset;
  entry->unknown04 = 0;
  entry->unknown06 = 0;
  unknowna4++;
}

} // namespace ml
