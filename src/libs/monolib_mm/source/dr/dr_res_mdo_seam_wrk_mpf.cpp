#include "dr/dr_res_mdo_seam_wrk_mpf.h"

#include "dr/dr_calc_view_work.h"
#include "dr/dr_mdo_ctl_mpf_auto.h"
#include "dr/dr_mdo_ctl_mpf_inst.h"
#include "dr/dr_mdo_ctl_mpf_work.h"
#include "dr/dr_mdo_ctl_seam_mpf_map.h"
#include "dr/dr_res_mdo_seam_parm_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_pos_mpf.h"
#include "mm_math/mm_vec3.h"
#include "mtl/mem_manager.h"

namespace mm {
struct Vec3NA;
}

namespace ml {

f32 DrResMdoSeamWrkMpf::SEAM_MPFMAP_READ_CHECK = 60.0f;

DrResMdoSeamWrkMpf::DrResMdoSeamWrkMpf()
    : unknown18(nullptr), unknown4c(0), unknown54(0), unknown56(0), unknown58(0), unknown5c(0), unknown60(0), unknown64(0), unknown68(0), unknown6c(0), m_mdoWrkMatRes(nullptr), unknown78(nullptr),
      m_drMdoCtlMpfWork(nullptr), m_drMdoCtlMpfAuto(nullptr), m_drMdoCtlMpfInst(nullptr), unknownd8(nullptr), unknowne8(0) {}

DrResMdoSeamWrkMpf::~DrResMdoSeamWrkMpf() { release(); }

void DrResMdoSeamWrkMpf::release() {
  if (m_mdoWrkMatRes != nullptr) {
    m_drMdoCtlMpfAuto->autoMpfRelease();
    m_drMdoCtlMpfAuto->~DrMdoCtlMpfAuto();
    m_drMdoCtlMpfAuto = nullptr;
    m_drMdoCtlMpfInst = nullptr;
    m_drMdoCtlMpfWork = nullptr;
    if (m_mdoWrkMatRes != nullptr) {
      mtl::MemManager::deallocate(m_mdoWrkMatRes, 0, false);
      m_mdoWrkMatRes = nullptr;
    }
    if (unknown78 != nullptr) {
      mtl::MemManager::deallocate(unknown78, 0, false);
      unknown78 = nullptr;
    }
  }
  unknown18 = nullptr;
  unknown54 = 0;
}

void DrResMdoSeamWrkMpf::changeMemCall() {
  const MdsSeamMpfMapHead *head = reinterpret_cast<const MdsSeamMpfMapHead *>(unknown18->m_buffer);
  m_mdsSeamMpfMapHead = head;
  const u8 *data = reinterpret_cast<const u8 *>(head) + head->unknown08;
  const unknown001 *mpf = reinterpret_cast<const unknown001 *>(data);
  m_mdsMpfObjData = reinterpret_cast<const MdsMpfObjData *>(data + mpf->unknown04);
  unknown40 = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(head) + head->unknown1c);
  m_drMdoCtlMpfInst->setupInstMpf(data);
  m_drMdoCtlMpfWork->changeMemWork(m_mdsMpfObjData);
  if (mpf->unknown1c != 0) {
    m_drMdoCtlMpfAuto->changeMemAutoMpf(data, data + mpf->unknown1c);
  }
}

void DrResMdoSeamWrkMpf::releaseCache(DrMdoCtlSeamMpfMap *ctl) {
  for (int i = 0; i < unknown50; i++) {
    if ((unknown80[i >> 5] & (1 << (i & 0x1f))) != 0 && unknownd8[i].m_drResMdoSeamMemObj != nullptr) {
      ctl->releaseFreeSeamMemObj(unknownd8[i].m_drResMdoSeamMemObj);
      unknownd8[i].m_drResMdoSeamMemObj = nullptr;
    }
  }
  for (int i = 0; i < unknown58; i++) {
    ctl->releaseFreeSeamMemObj(unknownb8[i]);
  }
  unknown58 = 0;
  release();
}

void DrResMdoSeamWrkMpf::beginCalc() {
  unknown48 = 0;
  unknown4e = 0;
  unknown60 = 0;
  unknown64 = 0;
  unknown68 = 0;
  unknown6c = 0;
}

void DrResMdoSeamWrkMpf::calcCacheInfo() {
  for (int i = 0; i < unknown54; i++) {
    DrResMdoSeamWrkPosMpf *pos = unknowne0[i];
    if ((pos->m_drResMdoSeamMemObj->unknown24 & 2) != 0) {
      pos->changeMemCall();
    }
  }
  for (int i = 0; i < unknown58; i++) {
    if ((unknownb8[i]->unknown24 & 2) != 0) {
      setupMpfPoliWork(i);
    }
  }
}

void DrResMdoSeamWrkMpf::calcMpfMatSetup(DrCalcViewWork *view, grlib::CGLibVtxInstans *instans) {
  const MdsMpfObjData *obj = m_mdsMpfObjData;
  for (int i = 0; i < unknown52; i++, obj++) {
    if (m_drMdoCtlMpfWork->getObjChk(i) != 0) {
      unknown48 |= 1;
      unknown4e++;
      if (obj->unknown06 == 1 || obj->unknown06 == 3) {
        m_drMdoCtlMpfWork->createAutoList(i, view, instans);
      } else {
        m_drMdoCtlMpfWork->createPosList(i, instans);
      }
    }
  }
}

u32 DrResMdoSeamWrkMpf::updateRenderList(DrCalcViewWork *view, grlib::CGLibVtxInstans *instans, DrMdoCtlSeamMpfMap *ctl) {
  u32 result = 0;
  beginCalc();
  if (unknown56 < 20) {
    seachEtcMpfPos(&ctl->m_drResMdoSeamParmRead, ctl);
    seachMpfPoli(&ctl->m_drResMdoSeamParmRead, ctl);
    m_drMdoCtlMpfWork->beginList();
    calcCacheInfo();
    for (int i = 0; i < unknown54; i++) {
      m_drMdoCtlMpfInst->calcSeamInstMpf(view, m_drMdoCtlMpfWork, unknowne0[i]);
    }
    m_drMdoCtlMpfAuto->autoMpfCalc(view->unknown9ab, true, view, m_drMdoCtlMpfWork, m_drMdoMpfMan);
    calcMpfMatSetup(view, instans);
    result = unknown48;
  }
  return result;
}

u32 DrResMdoSeamWrkPosMpf::getDataSize() const {
  if (m_drResMdoSeamMemObj != nullptr) {
    return m_drResMdoSeamMemObj->m_size;
  }
  return 0;
}

void DrResMdoSeamWrkMpf::setEtcMpfCache(int id, DrResMdoSeamMemObj *memObj) {
  const unknown002 *entry = unknown40;
  for (int i = 0; i < unknown50; i++, entry++) {
    if (entry->unknown00 == id) {
      unknown80[i >> 5] |= 1 << (i & 0x1f);
      unknownd8[i].setupMpfEtcPos(i, memObj);
      unknowne0[unknown54] = &unknownd8[i];
      unknown54++;
      return;
    }
  }
}

void DrResMdoSeamWrkPosMpf::setupMpfEtcPos(int index, DrResMdoSeamMemObj *memObj) {
  m_drResMdoSeamMemObj = memObj;
  unknown28 = index;
  const u8 *data = memObj->m_buffer;
  const unknown001 *header = reinterpret_cast<const unknown001 *>(data);
  unknown10 = data;
  unknown00 = data + header->unknown04;
  m_mdsMpfObjTreeData = reinterpret_cast<const MdsMpfObjTreeData *>(data + header->unknown0c);
  unknown18 = header->unknown10;
}

void DrResMdoSeamWrkMpf::setMpfPoliCache(int id, DrResMdoSeamMemObj *memObj) {
  const MdsMpfAutoHead *autoHead = m_drMdoCtlMpfAuto->unknown00;
  const unknown003 *poli = reinterpret_cast<const unknown003 *>(reinterpret_cast<const u8 *>(autoHead) + autoHead->unknown5c);
  const unknown004 *entry = reinterpret_cast<const unknown004 *>(reinterpret_cast<const u8 *>(poli) + poli->unknown08);
  for (int i = 0; i < poli->unknown0c; i++, entry++) {
    if (entry->unknown00 == id) {
      unknown88[i >> 5] |= 1 << (i & 0x1f);
      unknownb8[unknown58] = memObj;
      unknown98[unknown58] = i;
      setupMpfPoliWork(unknown58);
      unknown58++;
      return;
    }
  }
}

void DrResMdoSeamWrkMpf::setupMpfPoliWork(int index) {
  _wkMpfAutoBuff *buff = unknownb0[index];
  const unknown005 *data = reinterpret_cast<const unknown005 *>(unknownb8[index]->m_buffer);
  buff->unknown00 = data->unknown24;
  buff->unknown08 = data->unknown2c;
  buff->unknown04 = data->unknown28;
  buff->unknown0c = data->unknown30;
  buff->unknown10 = reinterpret_cast<const u8 *>(data) + data->unknown00;
  buff->unknown18 = reinterpret_cast<const unknown515 *>(reinterpret_cast<const u8 *>(data) + data->unknown04);
  buff->unknown20 = reinterpret_cast<const mm::Vec3NA *>(reinterpret_cast<const u8 *>(data) + data->unknown08);
  buff->unknown28 = reinterpret_cast<const mm::Vec3NA *>(reinterpret_cast<const u8 *>(data) + data->unknown0c);
  buff->unknown30 = reinterpret_cast<const unknown516 *>(reinterpret_cast<const u8 *>(data) + data->unknown10);
  if (data->unknown14 == 0) {
    buff->m_mdsMpfAutoTree = nullptr;
  } else {
    buff->m_mdsMpfAutoTree = reinterpret_cast<const MdsMpfAutoTree *>(reinterpret_cast<const u8 *>(data) + data->unknown14);
  }
  buff->unknown40 = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(data) + data->unknown18);
  buff->unknown48 = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(data) + data->unknown1c);
  buff->unknown50 = reinterpret_cast<const unknown515 *>(reinterpret_cast<const u8 *>(data) + data->unknown20);
  if (data->unknown34 != 0) {
    buff->m_mdsMpfAutoPosData = reinterpret_cast<const MdsMpfAutoPosData *>(reinterpret_cast<const u8 *>(data) + data->unknown34);
    buff->m_mdsMpfAutoPosTree = reinterpret_cast<const MdsMpfAutoPosTree *>(reinterpret_cast<const u8 *>(data) + data->unknown38);
    buff->unknown68 = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(data) + data->unknown3c);
  } else {
    buff->m_mdsMpfAutoPosData = nullptr;
  }
}

void DrResMdoSeamWrkMpf::seachEtcMpfPos(DrResMdoSeamParmRead *parmRead, DrMdoCtlSeamMpfMap *ctl) {
  const unknown002 *entry = unknown40;
  if (parmRead->unknown40 == 0) {
    for (int i = 0; i < unknown50; i++, entry++) {
      if ((unknown80[i >> 5] & (1 << (i & 0x1f))) == 0 && entry->unknown04 >= parmRead->unknown50.x && entry->unknown10 <= parmRead->unknown50.x && entry->unknown0c >= parmRead->unknown50.z &&
          entry->unknown18 <= parmRead->unknown50.z && entry->unknown08 >= parmRead->unknown50.y && entry->unknown14 <= parmRead->unknown50.y) {
        parmRead->setStockMpfInst(entry->unknown00, this);
      }
    }
  } else {
    for (int i = 0; i < unknown50; i++, entry++) {
      if ((unknown80[i >> 5] & (1 << (i & 0x1f))) == 0) {
        bool hit = entry->unknown04 >= parmRead->unknown50.x && entry->unknown10 <= parmRead->unknown50.x && entry->unknown0c >= parmRead->unknown50.z && entry->unknown18 <= parmRead->unknown50.z &&
                   entry->unknown08 >= parmRead->unknown50.y && entry->unknown14 <= parmRead->unknown50.y;
        for (int j = 0; !hit && j < parmRead->unknown40; j++) {
          // The game tests the bit of the position index j here, not of the entry index i (seachEtcMpfPos 0x710088b854); kept as it is.
          hit = (unknown80[j >> 5] & (1 << (j & 0x1f))) == 0 && entry->unknown04 >= parmRead->unknown10[j].x && entry->unknown10 <= parmRead->unknown10[j].x &&
                entry->unknown0c >= parmRead->unknown10[j].z && entry->unknown18 <= parmRead->unknown10[j].z && entry->unknown08 >= parmRead->unknown10[j].y &&
                entry->unknown14 <= parmRead->unknown10[j].y;
        }
        if (hit) {
          parmRead->setStockMpfInst(entry->unknown00, this);
        }
      }
    }
  }
  entry = unknown40;
  for (int i = 0; i < unknown50; i++, entry++) {
    if ((unknown80[i >> 5] & (1 << (i & 0x1f))) != 0) {
      unknown60 += unknownd8[i].getDataSize();
      unknown64++;
      bool hit = entry->unknown04 >= parmRead->unknown50.x && entry->unknown10 <= parmRead->unknown50.x && entry->unknown0c >= parmRead->unknown50.z && entry->unknown18 <= parmRead->unknown50.z &&
                 entry->unknown08 >= parmRead->unknown50.y && entry->unknown14 <= parmRead->unknown50.y;
      for (int j = 0; !hit && j < parmRead->unknown40; j++) {
        hit = entry->unknown04 >= parmRead->unknown10[j].x && entry->unknown10 <= parmRead->unknown10[j].x && entry->unknown0c >= parmRead->unknown10[j].z &&
              entry->unknown18 <= parmRead->unknown10[j].z && entry->unknown08 >= parmRead->unknown10[j].y && entry->unknown14 <= parmRead->unknown10[j].y;
      }
      if (!hit) {
        unknown80[i >> 5] &= ~(1 << (i & 0x1f));
        if (unknownd8[i].m_drResMdoSeamMemObj != nullptr) {
          ctl->releaseFreeSeamMemObj(unknownd8[i].m_drResMdoSeamMemObj);
          unknownd8[i].m_drResMdoSeamMemObj = nullptr;
        }
        // The game reads unknownd8 once here, before the length of the cached list: written in the loop test, the load follows the guard and is paired with unknowne0
        // (ldp), which is not the game's code (measured 2026-12-13, both 367 instructions, 8 rows).
        DrResMdoSeamWrkPosMpf *pos = &unknownd8[i];
        for (int k = 0; k < unknown54; k++) {
          if (unknowne0[k] == pos) {
            unknown54--;
            for (int m = k; m < unknown54; m++) {
              unknowne0[m] = unknowne0[m + 1];
            }
            break;
          }
        }
      }
    }
  }
}

void DrResMdoSeamWrkPosMpf::changeMemCall() {
  const u8 *data = m_drResMdoSeamMemObj->m_buffer;
  const unknown001 *header = reinterpret_cast<const unknown001 *>(data);
  unknown10 = data;
  unknown00 = data + header->unknown04;
  m_mdsMpfObjTreeData = reinterpret_cast<const MdsMpfObjTreeData *>(data + header->unknown0c);
}

} // namespace ml
