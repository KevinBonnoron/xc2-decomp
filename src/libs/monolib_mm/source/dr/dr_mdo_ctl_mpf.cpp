#include "dr/dr_mdo_ctl_mpf.h"
#include "dr/dr_res_bit_tbl.h"

#include <new>
#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_base.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_ctl_mpf_auto.h"
#include "dr/dr_mdo_ctl_mpf_inst.h"
#include "dr/dr_mdo_ctl_mpf_work.h"
#include "dr/dr_mdo_ctl_nom.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_mdo_mpf_man.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_mdo_zsort.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_res_mdo_seam_wrk_pos_mpf.h"
#include "dr/dr_res_mdo_sort.h"
#include "ml/align.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace grlib {
class CGLibVtxInstans;
} // namespace grlib

namespace ml {

// Inferred role: header of an mpf model resource; original type name unknown.
struct unknown784 {
  u8 _00[0x08];
  u32 unknown08; // Inferred role: model data offset; original member name unknown.
  u32 unknown0c; // Inferred role: material data offset; original member name unknown.
  u8 _10[0x14 - 0x10];
  u32 unknown14; // Inferred role: vertex data offset; original member name unknown.
  u8 _18[0x1c - 0x18];
  u32 unknown1c; // Inferred role: texture data offset, zero when there is none; original member name unknown.
  u8 _20[0x28 - 0x20];
  u32 unknown28; // Inferred role: mpf data offset; original member name unknown.
};

DrMdoCtlMpf::DrMdoCtlMpf(const void *data, const char *path, DrMan *drMan, int viewNum)
    : DrMdlObj(viewNum), unknown1b0(nullptr), unknown1b8(nullptr), unknown1c0(0), m_drMdoCtlMpfWork(nullptr), m_drMdoCtlMpfAuto(nullptr), m_drMdoCtlMpfInst(nullptr), m_drResMdoSeamWrkPosMpf(nullptr),
      m_drResMdoSortMpf(nullptr) {
  unknown1c = unknown037_2;
  drMan->m_drMdlMan->addMpfObj();
  m_drMan = drMan;
  const unknown784 *header = static_cast<const unknown784 *>(data);
  const u8 *bytes = static_cast<const u8 *>(data);
  // The game branches on the texture offset (cbz, 0x71007f834c) and keeps the null for the arm without textures; a ternary argument gives a csel: 42 instructions
  // against the game's 44.
  if (header->unknown1c == 0) {
    initMpfMaterial(bytes + header->unknown0c, bytes + header->unknown14, bytes + header->unknown08, nullptr, false);
  } else {
    initMpfMaterial(bytes + header->unknown0c, bytes + header->unknown14, bytes + header->unknown08, bytes + header->unknown1c, false);
  }
  setupMpf(bytes + header->unknown28);
}

DrMdoCtlMpf::~DrMdoCtlMpf() { releaseMpf(); }

void DrMdoCtlMpf::releaseMpf() {
  m_drMdoCtlMpfAuto->autoMpfRelease();
  m_drMdoCtlMpfAuto->~DrMdoCtlMpfAuto();
  m_drResMdoSortMpf->~DrResMdoSortMpf();
  if (unknown1b0 != nullptr) {
    mtl::MemManager::deallocate(unknown1b0, 0, false);
    unknown1b0 = nullptr;
  }
  if (unknown1b8 != nullptr) {
    mtl::MemManager::deallocate(unknown1b8, 0, false);
    unknown1b8 = nullptr;
  }
  releaseMat();
  m_drMan->m_drMdlMan->delMpfObj();
}

void DrMdoCtlMpf::resourceInit() { setupMpfResource(); }

// Inferred layout: header of the mpf data of a model; original type and member names unknown.
struct unknown1049 {
  s32 unknown00; // Inferred role: object count; original member name unknown.
  u32 unknown04; // Inferred role: object data offset; original member name unknown.
  u8 _08[0x1c - 0x08];
  s32 unknown1c; // Inferred role: auto mpf data offset, zero when there is none; original member name unknown.
};

void DrMdoCtlMpf::setupMpf(const u8 *data) {
  if (unknown1b0 != nullptr) {
    mtl::MemManager::deallocate(unknown1b0, 0, false);
    unknown1b0 = nullptr;
  }
  const unknown1049 *header = reinterpret_cast<const unknown1049 *>(data);
  unknown1a4 = header->unknown00;
  unknown1a8 = reinterpret_cast<const MdsMpfObjData *>(data + header->unknown04);
  int size = DrMdoCtlMpfWork::calcRenderListWork(unknown1a4, unknown1a8);
  size += unknown30->unknown20->unknown54 * sizeof(DrResChkList);
  size += unknown30->unknown170 * 8 * sizeof(DrResChkList *);
  size += sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto) + sizeof(DrMdoCtlMpfInst) + sizeof(DrResMdoSeamWrkPosMpf) + sizeof(DrResMdoSortMpf);
  if (header->unknown1c != 0) {
    size = unknown990<16>(size);
    size += DrMdoCtlMpfAuto::calcWorkSize(data + header->unknown1c);
  }
  unknown1b0 = static_cast<u8 *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x20, false, "no name", 0));
  m_drMdoCtlMpfWork = reinterpret_cast<DrMdoCtlMpfWork *>(unknown1b0);
  m_drMdoCtlMpfAuto = reinterpret_cast<DrMdoCtlMpfAuto *>(unknown1b0 + sizeof(DrMdoCtlMpfWork));
  new (m_drMdoCtlMpfAuto) DrMdoCtlMpfAuto;
  m_drMdoCtlMpfInst = reinterpret_cast<DrMdoCtlMpfInst *>(unknown1b0 + sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto));
  m_drResMdoSeamWrkPosMpf = reinterpret_cast<DrResMdoSeamWrkPosMpf *>(unknown1b0 + sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto) + sizeof(DrMdoCtlMpfInst));
  m_drMdoCtlMpfInst->setupInstMpf(data);
  m_drResMdoSeamWrkPosMpf->setupMpfBasePos(data);
  int offset = sizeof(DrMdoCtlMpfWork) + sizeof(DrMdoCtlMpfAuto) + sizeof(DrMdoCtlMpfInst) + sizeof(DrResMdoSeamWrkPosMpf);
  DrMdoMpfMan *mpfMan = m_drMan->m_drMdlMan->m_drMdoMpfMan;
  offset += m_drMdoCtlMpfWork->setupRenderListWork(unknown1b0 + offset, unknown1a4, unknown1a8, mpfMan);
  m_drResMdoSortMpf = reinterpret_cast<DrResMdoSortMpf *>(unknown1b0 + offset);
  new (m_drResMdoSortMpf) DrResMdoSortMpf(this);
  offset += sizeof(DrResMdoSortMpf);
  unknown198 = reinterpret_cast<DrResChkList *>(unknown1b0 + offset);
  unknown190 = reinterpret_cast<DrResChkList **>(unknown198 + unknown30->unknown20->unknown54);
  if (header->unknown1c != 0) {
    offset += unknown30->unknown20->unknown54 * sizeof(DrResChkList);
    offset += unknown30->unknown170 * 8 * sizeof(DrResChkList *);
    offset = unknown990<16>(offset);
    m_drMdoCtlMpfAuto->setupAutoMpf(data, data + header->unknown1c, unknown1b0 + offset);
  }
}

void DrMdoCtlMpf::update() {
  updateAlphaCall();
  updateMpf();
  if (unknownf8 & unknown028_15) {
    m_drMan->m_drMdlMan->unknown230->unknown00 = true;
  }
  if (unknownf8 & unknown028_16) {
    m_drMan->m_drMdlMan->unknown230->unknown01 = true;
  }
}

void DrMdoCtlMpf::updateMpf() {
  m_AABBMax = mm::Vec3(1.0f, 1.0f, 1.0f);
  m_AABBMin = mm::Vec3(-1.0f, -1.0f, -1.0f);
  m_length = 100000.0f;
  unknownf8 = 0;
  unknown168 = 0;
  m_center = mm::Vec3(0.0f, 0.0f, 0.0f);
  DrMdoMpfMan *mpfMan = m_drMan->m_drMdlMan->m_drMdoMpfMan;
  if (mpfMan != nullptr) {
    mpfMan->unknown3d24 = m_frameSpd;
  }
  calcMpfRenderList();
  updateMpfMatUniformBlock();
}

// The loop repeats DrMdoCtlMpfInst::calcInstMpf (0x71007f9fc4), which the game inlines here (0x71007f9bf8 to 0x71007f9c44). The call form
// `m_drMdoCtlMpfInst->calcInstMpf(view, m_drMdoCtlMpfWork, m_drResMdoSeamWrkPosMpf)` has the same 67 instructions, but LSR biases the loop counter by 28 there (`orr w25, wzr, #0x1c`,
// `ldrh w8, [x1], #-28`) where the game keeps it at zero (`mov x24, xzr`, `ldrh w8, [x1, #28]`, 0x71007f9c28): the use-list order of the counter of the loop cloned by the inliner differs from the one
// of the loop written here (measured: the same loop IR through the backend with the order of the counter's uses changed gives either form). In calcInstMpf, `++i`, `[i++]` and `trees[i]` written twice
// instead of the `tree` local did not change the inlined loop (`[i++]` also broke the standalone function).
void DrMdoCtlMpf::calcMpfRenderList() {
  unknown1a0 = 0;
  m_drMdoCtlMpfWork->beginList();
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrMdoMpfMan *mpfMan = m_drMan->m_drMdlMan->m_drMdoMpfMan;
  DrMdoCtlMpfInst *inst = m_drMdoCtlMpfInst;
  DrResMdoSeamWrkPosMpf *pos = m_drResMdoSeamWrkPosMpf;
  if (pos->unknown18 != 0) {
    inst->m_drMdoCtlMpfWork = m_drMdoCtlMpfWork;
    inst->m_drResMdoSeamWrkPosMpf = pos;
    for (int i = 0; i < pos->unknown18; i++) {
      // The game loads the object data (0x71007f9c1c) before the load of the node's object index (0x71007f9c28).
      const MdsMpfObjData *objects = inst->m_mdsMpfObjData;
      const MdsMpfObjTreeData *tree = &inst->m_drResMdoSeamWrkPosMpf->m_mdsMpfObjTreeData[i];
      inst->calcMpfObjTree(tree, view, objects[tree->unknown1c].unknown0c);
    }
  }
  m_drMdoCtlMpfAuto->autoMpfCalc(view->unknown9ab, true, view, m_drMdoCtlMpfWork, mpfMan);
  if (calcMpfMatSetup()) {
    mpfMan->unknown3d30 |= 2;
    m_drMan->m_drMdlMan->unknown230->unknown0c = true;
  }
}

bool DrMdoCtlMpf::calcMpfMatSetup() {
  int size = (unknown30->unknown30 / 32) * 4 + 4;
  size = unknown990<32>(size);
  memset(unknown30->unknown108, 0, size);
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  const MdsMpfObjData *data = unknown1a8;
  bool isDrawn = false;
  for (int i = 0; i < unknown1a4; i++, data++) {
    if (m_drMdoCtlMpfWork->m_wkMpfObjSelect[i].m_objChk == 0) {
      continue;
    }
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *tails[8];
    for (int j = 0; j < 8; j++) {
      lists[j] = nullptr;
      tails[j] = nullptr;
    }
    const MdsMdlTopHeader *top = &unknown30->m_mdsMdlTopHeader[i];
    int count = top->unknown04;
    if (count != 0) {
      const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
      for (int j = 0; j < count; j++, info++) {
        if (info->unknown04 & 1) {
          tails[0] = stockRenderList(lists[0], tails[0], j);
          unknownf8 |= 1;
        }
        if (info->unknown04 & 2) {
          tails[4] = stockRenderList(lists[4], tails[4], j);
          unknownf8 |= 0x10;
          if (info->unknown00 & 8) {
            unknownf8 |= 0x10000;
          }
        } else if (info->unknown00 & 8) {
          unknownf8 |= 0x8000;
        }
        ML_BIT_SET(unknown30->unknown108, info->unknown0e);
      }
      const u16 type = data->unknown06;
      if (type == 1 || type == 3) {
        m_drMdoCtlMpfWork->createAutoList(i, view, instans);
      } else {
        m_drMdoCtlMpfWork->createPosList(i, instans);
      }
    }
    isDrawn = true;
  }
  if (isDrawn) {
    m_drMan->m_drMdlMan->unknown218->setViewLast(m_drResMdoSortMpf);
    return true;
  }
  return false;
}

void DrMdoCtlMpf::callZPrepassRender() {
  if ((unknownf8 & unknown028_0) == 0) {
    return;
  }
  defMpfZPreRender();
}

void DrMdoCtlMpf::callRenderMpf() {
  if ((unknownf8 & unknown028_0) == 0) {
    return;
  }
  DrMan::get()->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_3);
  unknownf4 = 0;
  unknownf2 = 0;
  defMpfrender();
  DrMan::get()->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_3);
}

void DrMdoCtlMpf::defMpfZPreRender() {
  unknown17a = -1;
  unknownf4 = 0;
  unknownf2 = 0;
  beginSetup();
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  m_drMan->m_drAPCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
  for (int i = 0; i < unknown1a4; i++) {
    if (m_drMdoCtlMpfWork->m_wkMpfObjSelect[i].m_objChk == 0) {
      continue;
    }
    // The game takes the row of the object as the flat table plus a 32-bit i * 8 (lsl w8, w21, #3; add x8, x9, w8, sxtw #3, 0x71007faa5c) and loads unknownf4 after
    // it: with the type of unknown190 retyped flat, `unknown190[i * 8 + unknownf4]` gives 73 instructions against the game's 74, so the row stays a local.
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *list = lists[unknownf4];
    if (list == nullptr) {
      continue;
    }
    const MdsMdlTopHeader *top = &unknown30->m_mdsMdlTopHeader[i];
    const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    while (true) {
      mpfZPrePassRender(i, infos + list->unknown00, m_drMdoCtlMpfWork, instans);
      if (list->unknown02 == 0) {
        break;
      }
      list = &unknown198[list->unknown02 - 1u];
    }
  }
}

void DrMdoCtlMpf::defMpfrender() {
  beginSetup();
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
  m_drMan->m_drPixlMan->selectGBuffRenderTarget(0x1f);
  cache->setupDepthStencil(0x18, 1, 0, 3);
  cache->setupAlphaBlend(0);
  for (int i = 0; i < unknown1a4; i++) {
    if (m_drMdoCtlMpfWork->m_wkMpfObjSelect[i].m_objChk == 0) {
      continue;
    }
    // Same row address and load order as defMpfZPreRender.
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *list = lists[unknownf4];
    if (list == nullptr) {
      continue;
    }
    const MdsMdlTopHeader *top = &unknown30->m_mdsMdlTopHeader[i];
    const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    while (true) {
      mpfDrawRender(i, infos + list->unknown00, m_drMdoCtlMpfWork, instans);
      if (list->unknown02 == 0) {
        break;
      }
      list = &unknown198[list->unknown02 - 1u];
    }
  }
  cache->setupAlphaBlend(0);
}

void DrMdoCtlMpf::createDisplaList() {}

} // namespace ml
