#include "dr/dr_res_mdo_seam_wrk_mpf.h"

#include <new>
#include <string.h>

#include "dr/dr_calc_view_work.h"
#include "dr/dr_mdo_ctl_mpf_auto.h"
#include "dr/dr_mdo_ctl_mpf_inst.h"
#include "dr/dr_mdo_ctl_mpf_work.h"
#include "dr/dr_mdo_ctl_seam.h"
#include "dr/dr_mdo_ctl_seam_mpf_map.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_mdo_seam_parm_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_pos_mpf.h"
#include "ml/align.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"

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
    MTL_SAFE_FREE(m_mdoWrkMatRes);
    MTL_SAFE_FREE(unknown78);
  }
  unknown18 = nullptr;
  unknown54 = 0;
}

void DrResMdoSeamWrkMpf::setupWork(MdoWrkMatRes *matRes, mtl::ALLOC_HANDLE handle, const MdsSeamMpfMapHead *head, DrMdoMpfMan *mpfMan) {
  unknown54 = 0;
  unknown56 = 0;
  m_mdoWrkMatRes = matRes;
  m_drMdoMpfMan = mpfMan;
  m_mdsSeamMpfMapHead = head;
  unknown58 = 0;
  unknown5c = 0;
  const u8 *data = reinterpret_cast<const u8 *>(head) + head->unknown08;
  const unknown001 *mpf = reinterpret_cast<const unknown001 *>(data);
  unknown52 = mpf->unknown00;
  m_mdsMpfObjData = reinterpret_cast<const MdsMpfObjData *>(data + mpf->unknown04);
  unknown40 = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(head) + head->unknown1c);
  unknown50 = head->unknown20;
  int size = unknown50 * (sizeof(DrResMdoSeamWrkPosMpf) + sizeof(DrResMdoSeamWrkPosMpf *)) + sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto) + sizeof(DrMdoCtlMpfInst);
  int sizeDiff = (0x20 - size % 0x20) % 0x20;
  int bits = (unknown50 / 32) * 4 + 4;
  int bitmapSize = unknown990<32>(bits);
  unknowna4 = bitmapSize;
  int renderSize = DrMdoCtlMpfWork::calcRenderListWork(unknown52, m_mdsMpfObjData);
  int total = renderSize + size + sizeDiff + bitmapSize;
  int autoSize = 0;
  if (mpf->unknown1c != 0) {
    total = unknown990<16>(total);
    autoSize = DrMdoCtlMpfAuto::calcWorkSize(data + mpf->unknown1c);
    total += autoSize;
    if (reinterpret_cast<const MdsMpfAutoHead *>(data + mpf->unknown1c)->unknown5c != 0) {
      const unknown003 *poli = reinterpret_cast<const unknown003 *>(data + mpf->unknown1c + reinterpret_cast<const MdsMpfAutoHead *>(data + mpf->unknown1c)->unknown5c);
      int offset = total + sizeof(_wkMpfAutoBuff) * 10 + sizeof(_wkMpfAutoBuff *) * 10 + sizeof(DrResMdoSeamMemObj *) * 10 + sizeof(u16) * 10;
      total = unknown990<32>(offset);
      int polyBits = (poli->unknown0c / 32) * 4 + 4;
      unknowna0 = unknown990<32>(polyBits);
      total += unknowna0 * 2;
    }
  }
  unknown78 = mtl::MemManager::allocate(handle, total, 0x20, false, "no name", 0);
  m_drMdoCtlMpfWork = static_cast<DrMdoCtlMpfWork *>(unknown78);
  new (m_drMdoCtlMpfWork) DrMdoCtlMpfWork();
  m_drMdoCtlMpfAuto = static_cast<DrMdoCtlMpfAuto *>(static_cast<void *>(static_cast<u8 *>(unknown78) + sizeof(DrMdoCtlMpfWork)));
  new (m_drMdoCtlMpfAuto) DrMdoCtlMpfAuto();
  m_drMdoCtlMpfInst = static_cast<DrMdoCtlMpfInst *>(static_cast<void *>(static_cast<u8 *>(unknown78) + sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto)));
  new (m_drMdoCtlMpfInst) DrMdoCtlMpfInst();
  int offset = sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto) + sizeof(DrMdoCtlMpfInst);
  int count = unknown50;
  if (count != 0) {
    unknownd8 = static_cast<DrResMdoSeamWrkPosMpf *>(static_cast<void *>(static_cast<u8 *>(unknown78) + sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto) + sizeof(DrMdoCtlMpfInst)));
    for (int i = 0; i < unknown50; i++) {
      unknownd8[i].m_drResMdoSeamMemObj = nullptr;
    }
    offset += count * sizeof(DrResMdoSeamWrkPosMpf);
    unknowne0 = static_cast<DrResMdoSeamWrkPosMpf **>(static_cast<void *>(static_cast<u8 *>(unknown78) + offset));
    offset += unknown50 * sizeof(void *);
  }
  offset = unknown990<32>(offset);
  unknown80 = static_cast<u32 *>(static_cast<void *>(static_cast<u8 *>(unknown78) + offset));
  offset += unknowna4;
  memset(unknown80, 0, unknowna4);
  m_drMdoCtlMpfInst->setupInstMpf(data);
  int used = m_drMdoCtlMpfWork->setupRenderListWork(static_cast<u8 *>(unknown78) + offset, unknown52, m_mdsMpfObjData, m_drMdoMpfMan);
  if (mpf->unknown1c != 0) {
    offset += used;
    offset = unknown990<16>(offset);
    m_drMdoCtlMpfAuto->setupAutoMpf(data, data + mpf->unknown1c, static_cast<u8 *>(unknown78) + offset);
    if (reinterpret_cast<const MdsMpfAutoHead *>(data + mpf->unknown1c)->unknown5c != 0) {
      offset += autoSize;
      unknowna8 = unknown763<_wkMpfAutoBuff>(unknown78, offset);
      unknownb0 = unknown763<_wkMpfAutoBuff *>(unknown78, offset + sizeof(_wkMpfAutoBuff) * 10);
      unknownb8 = unknown763<DrResMdoSeamMemObj *>(unknown78, offset + sizeof(_wkMpfAutoBuff) * 10 + sizeof(_wkMpfAutoBuff *) * 10);
      unknown98 = unknown763<u16>(unknown78, offset + sizeof(_wkMpfAutoBuff) * 10 + sizeof(_wkMpfAutoBuff *) * 10 + sizeof(DrResMdoSeamMemObj *) * 10);
      offset += sizeof(_wkMpfAutoBuff) * 10 + sizeof(_wkMpfAutoBuff *) * 10 + sizeof(DrResMdoSeamMemObj *) * 10 + sizeof(u16) * 10;
      offset = unknown990<32>(offset);
      unknown88 = unknown763<u32>(unknown78, offset);
      unknown90 = unknown763<u32>(unknown78, offset + unknowna0);
      memset(unknown88, 0, unknowna0);
      m_drMdoCtlMpfAuto->unknown6c |= 0x40;
      unknown5c |= 2;
      for (int i = 0; i < 10; i++) {
        unknownb0[i] = &unknowna8[i];
      }
    }
  }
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

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: advances the counter of the frames a work stays hidden and sets the hidden flag, true when it stays released. User: DrResMdoSeamWrkMpf::update (0x710088b418, 142
// instructions). Written in place: 140 instructions; with a reference local for the counter: 141. The game addresses the counter through a register of its own (0x710088b530).
static inline bool advanceHiddenCount(s16 &count, u32 &flags, bool isHidden) {
  if (isHidden && count < 20) {
    count = 21;
    flags |= 4;
  } else {
    count++;
    if (count >= 20) {
      flags |= 4;
      if (count >= 23) {
        count = 23;
        if (!(flags & 1)) {
          return true;
        }
      }
    }
  }
  return false;
}

bool DrResMdoSeamWrkMpf::update(const DrResMdoSeamParmRead *parmRead, bool isOpen, u32 flags) {
  unknown5c &= ~0x10;
  if (m_mdoWrkMatRes != nullptr) {
    if (unknown18->unknown24 & 2) {
      unknown5c |= 0x10;
      changeMemCall();
    }
    if (isOpen && !(unknown5c & 1)) {
      return true;
    }
    bool isHidden = (flags & 0x100) != 0 && !(m_mdsSeamMpfMapHead->unknown24 & 1);
    u64 id = unknown28->unknown24;
    if (id != 0) {
      isHidden |= (parmRead->unknown60[id >> 5] & (1 << (id & 0x1f))) != 0;
    }
    if (!isHidden) {
      int axis;
      for (axis = 0; axis < 3; axis++) {
        if (unknown28->unknown00[axis] + SEAM_MPFMAP_READ_CHECK < (&parmRead->unknown50.x)[axis] || unknown28->unknown0c[axis] - SEAM_MPFMAP_READ_CHECK > (&parmRead->unknown50.x)[axis]) {
          break;
        }
      }
      if (axis == 3 && !(unknown5c & 4)) {
        unknown5c &= ~1;
        unknown56 = 0;
        return false;
      }
    }
    if (advanceHiddenCount(unknown56, unknown5c, isHidden)) {
      return true;
    }
    unknown5c &= ~1;
    return false;
  }
  unknown56 = 0;
  return false;
}

void DrResMdoSeamWrkMpf::releaseCache(DrMdoCtlSeamMpfMap *ctl) {
  for (int i = 0; i < unknown50; i++) {
    if (ML_BIT_TEST(unknown80, i) != 0 && unknownd8[i].m_drResMdoSeamMemObj != nullptr) {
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

bool DrResMdoSeamWrkMpf::seachMpfPoliPos(const MdsMpfAutoHead *head, const mm::Vec3 &position, DrResMdoSeamParmRead *parmRead) {
  u8 flags = 0;
  const u8 *base = reinterpret_cast<const u8 *>(head) + head->unknown5c;
  const unknown003 *table = reinterpret_cast<const unknown003 *>(base);
  const f32 posX = position.x;
  const f32 margin = table->unknown24 + table->unknown24;
  const f32 originX = table->unknown18;
  const f32 originZ = table->unknown1c;
  const f32 posZ = position.z;
  auto cellIndex = [table](f32 distance) { return static_cast<s32>(distance * (1.0f / table->unknown20)); };
  s32 endX = cellIndex(posX - (originX - margin));
  s32 endZ = cellIndex(posZ - (originZ - margin));
  s32 startX = cellIndex(posX - (margin + originX));
  s32 startZ = cellIndex(posZ - (margin + originZ));
  if (endX < 0 || startX >= table->unknown00 || endZ < 0 || startZ >= table->unknown04) {
    return false;
  }

  if (startX < 0) {
    startX = 0;
  }
  if (startZ < 0) {
    startZ = 0;
  }
  if (endX >= table->unknown00) {
    endX = table->unknown00 - 1;
  }
  if (endZ >= table->unknown04) {
    endZ = table->unknown04 - 1;
  }

  const unknown006 *grid = reinterpret_cast<const unknown006 *>(base + table->unknown10);
  const unknown004 *entries = reinterpret_cast<const unknown004 *>(base + table->unknown08);
  const f32 maxX = posX + margin;
  const f32 maxZ = margin + posZ;
  const f32 minX = posX - margin;
  const f32 minZ = posZ - margin;
  for (s32 x = startX; x <= endX; x++) {
    for (s32 z = startZ; z <= endZ; z++) {
      const unknown006 &cell = grid[table->unknown04 * x + z];
      const s32 count = cell.unknown04;
      const u16 *ids = reinterpret_cast<const u16 *>(base + cell.unknown00);
      for (s32 i = 0; i < count; i++, ids++) {
        if (ML_BIT_TEST(unknown90, *ids)) {
          continue;
        }
        const unknown004 &entry = entries[*ids];
        if (minX > entry.unknown04 || minZ > entry.unknown08 || maxX < entry.unknown0c || maxZ < entry.unknown10) {
          continue;
        }
        if (ML_BIT_TEST(unknown88, *ids) == 0 && unknown58 < 10) {
          parmRead->setStockMpfPoli(entry.unknown00, this);
          flags = 1;
        }
        ML_BIT_SET(unknown90, *ids);
      }
    }
  }
  // 0x710088c754 masks the loop result (and w8, w5, #1) before it joins the out-of-grid return. A bool local moves the mask past the join.
  return (flags & 1) != 0;
}

void DrResMdoSeamWrkMpf::setEtcMpfCache(int id, DrResMdoSeamMemObj *memObj) {
  const unknown002 *entry = unknown40;
  for (int i = 0; i < unknown50; i++, entry++) {
    if (entry->unknown00 == id) {
      ML_BIT_SET(unknown80, i);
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
      ML_BIT_SET(unknown88, i);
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
  buff->unknown10 = reinterpret_cast<const MdsMpfAutoPoli *>(reinterpret_cast<const u8 *>(data) + data->unknown00);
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
      if (ML_BIT_TEST(unknown80, i) == 0 && entry->unknown04 >= parmRead->unknown50.x && entry->unknown10 <= parmRead->unknown50.x && entry->unknown0c >= parmRead->unknown50.z &&
          entry->unknown18 <= parmRead->unknown50.z && entry->unknown08 >= parmRead->unknown50.y && entry->unknown14 <= parmRead->unknown50.y) {
        parmRead->setStockMpfInst(entry->unknown00, this);
      }
    }
  } else {
    for (int i = 0; i < unknown50; i++, entry++) {
      if (ML_BIT_TEST(unknown80, i) == 0) {
        bool hit = entry->unknown04 >= parmRead->unknown50.x && entry->unknown10 <= parmRead->unknown50.x && entry->unknown0c >= parmRead->unknown50.z && entry->unknown18 <= parmRead->unknown50.z &&
                   entry->unknown08 >= parmRead->unknown50.y && entry->unknown14 <= parmRead->unknown50.y;
        for (int j = 0; !hit && j < parmRead->unknown40; j++) {
          // The game tests the bit of the position index j here, not of the entry index i (seachEtcMpfPos 0x710088b854); kept as it is.
          hit = ML_BIT_TEST(unknown80, j) == 0 && entry->unknown04 >= parmRead->unknown10[j].x && entry->unknown10 <= parmRead->unknown10[j].x && entry->unknown0c >= parmRead->unknown10[j].z &&
                entry->unknown18 <= parmRead->unknown10[j].z && entry->unknown08 >= parmRead->unknown10[j].y && entry->unknown14 <= parmRead->unknown10[j].y;
        }
        if (hit) {
          parmRead->setStockMpfInst(entry->unknown00, this);
        }
      }
    }
  }
  entry = unknown40;
  for (int i = 0; i < unknown50; i++, entry++) {
    if (ML_BIT_TEST(unknown80, i) != 0) {
      unknown60 += unknownd8[i].getDataSize();
      unknown64++;
      bool hit = entry->unknown04 >= parmRead->unknown50.x && entry->unknown10 <= parmRead->unknown50.x && entry->unknown0c >= parmRead->unknown50.z && entry->unknown18 <= parmRead->unknown50.z &&
                 entry->unknown08 >= parmRead->unknown50.y && entry->unknown14 <= parmRead->unknown50.y;
      for (int j = 0; !hit && j < parmRead->unknown40; j++) {
        hit = entry->unknown04 >= parmRead->unknown10[j].x && entry->unknown10 <= parmRead->unknown10[j].x && entry->unknown0c >= parmRead->unknown10[j].z &&
              entry->unknown18 <= parmRead->unknown10[j].z && entry->unknown08 >= parmRead->unknown10[j].y && entry->unknown14 <= parmRead->unknown10[j].y;
      }
      if (!hit) {
        ML_BIT_CLEAR(unknown80, i);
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

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: removes the cached polygon at index, moving its buffer to the end of the table. User: seachMpfPoli (0x710088be10). 20 forms written in place (the buffer read inside or
// before the range test, spellings of the last store) keep at least 3 differing rows; the buffer has to be an argument.
inline void DrResMdoSeamWrkMpf::removeMpfPoli(int index, _wkMpfAutoBuff *buff) {
  if (index + 1 < unknown58) {
    for (int j = index; j + 1 < unknown58; j++) {
      unknownb0[j] = unknownb0[j + 1];
      unknownb8[j] = unknownb8[j + 1];
      unknown98[j] = unknown98[j + 1];
    }
    unknownb0[unknown58 - 1] = buff;
  }
  unknown58--;
}

void DrResMdoSeamWrkMpf::seachMpfPoli(DrResMdoSeamParmRead *parmRead, DrMdoCtlSeamMpfMap *ctl) {
  const MdsMpfAutoHead *head = m_drMdoCtlMpfAuto->unknown00;
  if (head == nullptr || head->unknown5c == 0) {
    return;
  }
  memset(unknown90, 0, unknowna0);
  bool found = seachMpfPoliPos(head, parmRead->unknown50, parmRead);
  for (int i = 0; i < parmRead->unknown40; i++) {
    found |= seachMpfPoliPos(head, parmRead->unknown10[i], parmRead);
  }
  for (int i = 0; i < unknown58; i++) {
    unknown68 += unknownb8[i]->m_size;
    unknown6c++;
    u16 id = unknown98[i];
    if ((unknown90[id >> 5] & (1 << (id & 0x1f))) == 0) {
      unknown88[id >> 5] &= ~(1 << (id & 0x1f));
      ctl->releaseFreeSeamMemObj(unknownb8[i]);
      removeMpfPoli(i, unknownb0[i]);
      i--;
    }
  }
  if (found) {
    m_drMdoCtlMpfAuto->unknown6c |= 0x40;
    unknown5c |= 2;
  } else {
    m_drMdoCtlMpfAuto->unknown6c &= ~0x40;
    if ((unknown5c & 2) != 0) {
      m_drMdoCtlMpfAuto->resetPrePos();
      unknown5c &= ~2;
    }
  }
  m_drMdoCtlMpfAuto->setBuffTbl(unknownb0, unknown58);
}

void DrResMdoSeamWrkPosMpf::changeMemCall() {
  const u8 *data = m_drResMdoSeamMemObj->m_buffer;
  const unknown001 *header = reinterpret_cast<const unknown001 *>(data);
  unknown10 = data;
  unknown00 = data + header->unknown04;
  m_mdsMpfObjTreeData = reinterpret_cast<const MdsMpfObjTreeData *>(data + header->unknown0c);
}

} // namespace ml
