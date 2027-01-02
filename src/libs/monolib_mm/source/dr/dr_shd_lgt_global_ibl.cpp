#include "dr/dr_shd_lgt_global_ibl.h"
#include "mtl/mem_release.h"

#include <algorithm> // IWYU pragma: keep
#include <math.h>
#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_draw_work_info.h"
#include "dr/dr_light_obj_global_ibl.h"
#include "dr/dr_man.h"
#include "dr/dr_mem_handle_allocator.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj_cube_map_multi_ibl.h"
#include "dr/dr_pixl_post_obj_ssr.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_requet_ibl.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_lgt_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_pixl_counter.h"
#include "grlib/cglib_render_array.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "ml/work_cpu.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep
#include "mm_mtl/vector.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace ml {

namespace _dr_shd_lgt_glb_ibl {

bool CompareByPriority(const DrLightObjGlobalIBL *a, const DrLightObjGlobalIBL *b) {
  u32 priorityA = a->getPriority();
  u32 priorityB = b->getPriority();
  return priorityA > priorityB;
}

} // namespace _dr_shd_lgt_glb_ibl

const size_t DrShdLgtGlobalIBL::s_UBElemnentSize[3] = {0x1800, 0x800, 0x200};

void (DrShdLgtGlobalIBL::*const DrShdLgtGlobalIBL::s_FuncUpdateUBTable[3])(u8 *work, int viewNum) = {
    &DrShdLgtGlobalIBL::updateUB_ShMatrixList,
    &DrShdLgtGlobalIBL::updateUB_ToProxySpace,
    &DrShdLgtGlobalIBL::updateUB_IBLPos_WS,
};

DrShdLgtGlobalIBL::DrShdLgtGlobalIBL(DrMan *drMan) : m_drMan(drMan) {
  for (unknown001 &view : unknown10) {
    view.unknown00.setAllocator(&drMan->unknown38);
    view.unknown00.reserve(32);
    for (int j = 0; j < 32; j++) {
      memset(&view.unknown40[j], 0, sizeof(unknown002));
      view.unknown40[j].unknown00 = j;
    }
    memset(view.unknown340, 0, sizeof(view.unknown340));
    view.unknown2048 = new (drMan->unknown10) grlib::CGLibDblUniformBlock();
    view.unknown2048->setup(0x2200);
    view.unknown2050 = true;
  }
}

DrShdLgtGlobalIBL::~DrShdLgtGlobalIBL() {
  for (int i = 0; i < 4; i++) {
    unknown001 &view = unknown10[i];
    MTL_SAFE_DELETE(view.unknown2048);
    view.unknown00.unknown001();
  }
}

void DrShdLgtGlobalIBL::delViewInfo(int viewNum) {}

void DrShdLgtGlobalIBL::resetColorBuff(int index) {
  if (m_drMan->unknown120[index]->unknownfe4 == 3) {
    unknown10[index].unknown2050 = true;
  }
}

bool DrShdLgtGlobalIBL::isEnable() const { return unknown10[m_drMan->unknown1c98].unknown00.size() > 0; }

void DrShdLgtGlobalIBL::setUniformBlock(u32 index) const { unknown10[m_drMan->unknown1c98].unknown2048->setUniformBlock(index); }

void DrShdLgtGlobalIBL::setStorageBuffer(u32 index) const { unknown10[m_drMan->unknown1c98].unknown2048->setStorageBuffer(index); }

const mm::Mat44 &DrShdLgtGlobalIBL::getSHMatrix(u32 row, u32 column) const {
  const unknown001 &view = unknown10[m_drMan->unknown1c98];
  return view.unknown340[row * 3 + column];
}

void DrShdLgtGlobalIBL::updateUB_ShMatrixList(u8 *work, int viewNum) { grlib::ShdMat44TransposeMat44Array(reinterpret_cast<f32 *>(work), unknown10[viewNum].unknown340, 0x60); }

void DrShdLgtGlobalIBL::updateUB_ToProxySpace(u8 *work, int viewNum) {
  unknown001 &view = unknown10[viewNum];
  for (int i = 0; i < 32; i++) {
    const DrLightObjGlobalIBL *obj = view.unknown40[i].m_drLightObjGlobalIBL;
    grlib::ShdMat44TransposeMat44(reinterpret_cast<f32 *>(work), obj == nullptr ? mm::Mat44::identity : obj->unknown3d0);
    work += sizeof(mm::Mat44);
  }
}

void DrShdLgtGlobalIBL::updateUB_IBLPos_WS(u8 *work, int viewNum) {
  unknown001 &view = unknown10[viewNum];
  for (int i = 0; i < 32; i++) {
    mm::Vec4 position = mm::Vec4::zero;
    const DrLightObjGlobalIBL *obj = view.unknown40[i].m_drLightObjGlobalIBL;
    position = obj == nullptr ? position : mm::Vec4(obj->unknown390, 1.0f);
    grlib::ShdF32SetVec4(reinterpret_cast<f32 *>(work), &position.x);
    work += sizeof(mm::Vec4);
  }
}

void DrShdLgtGlobalIBL::getSHAverage(mm::Vec3 &average, u32 index) const {
  const unknown001 &view = unknown10[m_drMan->unknown1c98];
  average.x = view.unknown340[index * 3].rows[3][3];
  average.y = view.unknown340[index * 3 + 1].rows[3][3];
  average.z = view.unknown340[index * 3 + 2].rows[3][3];
  if (average.isError()) {
    average = mm::Vec3::zero;
  }
}

void DrShdLgtGlobalIBL::update(int viewNum) {
  if (viewNum == 0 || (viewNum > 0 && m_drMan->unknown059(viewNum))) {
    updateView(viewNum);
  }
}

// Inferred role: the relight request of a slot; original name unknown. updateView builds it in both of its request paths. The request, the call and the next state as one
// member give 661 to 680 of 682 aligned instructions (seven parameter lists); a member for the call and the next state, or for the next state alone, gives 680.
inline DrRequetIBL DrShdLgtGlobalIBL::unknown006(unknown002 &slot, int viewNum) {
  DrRequetIBL request(slot.m_drLightObjGlobalIBL);
  request.unknown00 = slot.unknown00;
  request.unknown10 = &unknown10[viewNum].unknown340[slot.unknown00 * 3];
  request.unknown28 = &slot.unknown04[slot.unknown08];
  request.unknown08 = m_drMan->m_drPixlMan->unknown10[viewNum].unknown1f0;
  return request;
}

void DrShdLgtGlobalIBL::updateView(int viewNum) {
  for (int i = 0; i != 32; i++) {
    unknown002 &slot = unknown10[viewNum].unknown40[i];
    if (slot.unknown04[(slot.unknown08 + 2) % 3] == 3) {
      slot.unknown004(nullptr);
    }
  }
  for (int i = 0; i < 32; i++) {
    unknown002 &slot = unknown10[viewNum].unknown40[i];
    if (slot.m_drLightObjGlobalIBL != nullptr) {
      bool isLinked = false;
      for (mm::mtl::List<DrLightObjGlobalIBL *>::iterator it = unknown10[viewNum].unknown00.begin(); it != unknown10[viewNum].unknown00.end(); ++it) {
        if (*it == slot.m_drLightObjGlobalIBL) {
          isLinked = true;
          break;
        }
      }
      if (!isLinked) {
        slot.unknown004(nullptr);
      }
    }
  }
  mm::mtl::FixedList<SlotCandidate, 32> candidates;
  for (mm::mtl::List<DrLightObjGlobalIBL *>::iterator it = unknown10[viewNum].unknown00.begin(); it != unknown10[viewNum].unknown00.end(); ++it) {
    DrLightObjGlobalIBL *obj = *it;
    SlotCandidate candidate;
    candidate.m_drLightObjGlobalIBL = obj;
    candidate.unknown08 = obj->unknown3c0;
    candidate.unknown0c = 0;
    if (!candidates.empty()) {
      bool isInserted = false;
      for (mm::mtl::FixedList<SlotCandidate, 32>::iterator pos = candidates.begin(); pos != candidates.end(); ++pos) {
        if (pos->unknown08 < candidate.unknown08) {
          if (candidates.size() == 32) {
            mm::mtl::FixedList<SlotCandidate, 32>::iterator next = pos;
            ++next;
            candidates.pop_back();
            if (next == candidates.end()) {
              candidates.push_back(candidate);
            } else {
              candidates.insert(pos, candidate);
            }
          } else {
            candidates.insert(pos, candidate);
          }
          isInserted = true;
          break;
        }
      }
      if (isInserted || candidates.size() >= 32) {
        continue;
      }
    }
    candidates.push_back(candidate);
  }
  for (int i = 0; i < 32; i++) {
    unknown002 &slot = unknown10[viewNum].unknown40[i];
    if (slot.m_drLightObjGlobalIBL != nullptr && slot.unknown04[(slot.unknown08 + 2) % 3] != 3) {
      bool isErased = false;
      for (mm::mtl::FixedList<SlotCandidate, 32>::iterator pos = candidates.begin(); pos != candidates.end(); ++pos) {
        if (pos->m_drLightObjGlobalIBL == slot.m_drLightObjGlobalIBL) {
          candidates.erase(pos);
          isErased = true;
          break;
        }
      }
      if (!isErased) {
        DrPixlPostObjCubeMapMultiIBL *cubeMap = m_drMan->m_drPixlMan->unknown10[viewNum].m_drPixlPostMan->m_drPixlPostObjCubeMapMultiIBL;
        if (cubeMap != nullptr) {
          cubeMap->cancelIBL(reinterpret_cast<u64>(slot.m_drLightObjGlobalIBL));
        }
      }
    }
  }
  for (u32 i = 0; i < 32 && candidates.size() != 0; i++) {
    unknown002 &slot = unknown10[viewNum].unknown40[i];
    if (slot.m_drLightObjGlobalIBL == nullptr) {
      slot.unknown004(candidates.begin()->m_drLightObjGlobalIBL);
      candidates.pop_front();
    }
  }
  DrPixlPostObjCubeMapMultiIBL *cubeMap = m_drMan->m_drPixlMan->unknown10[viewNum].m_drPixlPostMan->m_drPixlPostObjCubeMapMultiIBL;
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  if (!viewWork->unknown9ac && !viewWork->unknown9a9) {
    u64 oldest = ~0ull;
    u32 best = 32;
    for (u32 i = 0; i != 32; i++) {
      unknown002 &slot = unknown10[viewNum].unknown40[i];
      if (slot.m_drLightObjGlobalIBL != nullptr && slot.unknown04[(slot.unknown08 + 2) % 3] != 3 && slot.m_drLightObjGlobalIBL->unknown3b8 < oldest) {
        int state = slot.unknown08;
        bool isCandidate = slot.unknown04[state] == 0;
        if (!isCandidate && slot.unknown04[state] == 2) {
          u64 count = (slot.unknown04[0] == 2) + (slot.unknown04[1] == 2) + (slot.unknown04[2] == 2);
          isCandidate = count >= 2;
        }
        if (isCandidate) {
          oldest = slot.m_drLightObjGlobalIBL->unknown3b8;
          best = i;
        }
      }
    }
    if (best < 32) {
      unknown002 &slot = unknown10[viewNum].unknown40[best];
      if (cubeMap != nullptr) {
        DrRequetIBL request = unknown006(slot, viewNum);
        if (cubeMap->requestIBL(request)) {
          slot.unknown08 = (slot.unknown08 + 1) % 3;
          DrLightObjGlobalIBL *requested = slot.m_drLightObjGlobalIBL;
          requested->unknown3b8 = WorkCpu::getFrameCount();
        }
      }
    }
  } else if (cubeMap != nullptr) {
    for (int i = 0; i != 32; i++) {
      unknown002 &slot = unknown10[viewNum].unknown40[i];
      if (slot.m_drLightObjGlobalIBL != nullptr && slot.m_drLightObjGlobalIBL->unknown3c4) {
        DrRequetIBL request = unknown006(slot, viewNum);
        if (cubeMap->requestIBL(request)) {
          slot.unknown08 = (slot.unknown08 + 1) % 3;
          DrLightObjGlobalIBL *requested = slot.m_drLightObjGlobalIBL;
          requested->unknown3b8 = WorkCpu::getFrameCount();
        }
      }
    }
  }
  unknown10[viewNum].unknown1b40.clear();
  for (mm::mtl::List<DrLightObjGlobalIBL *>::iterator it = unknown10[viewNum].unknown00.begin(); it != unknown10[viewNum].unknown00.end(); ++it) {
    DrLightObjGlobalIBL *obj = *it;
    if (obj->unknown3c4) {
      unknown10[viewNum].unknown1b40.push_back(obj);
    }
  }
  std::sort(unknown10[viewNum].unknown1b40.begin(), unknown10[viewNum].unknown1b40.end(), _dr_shd_lgt_glb_ibl::CompareByPriority);
  IDrDrawWorkInfo &workInfo = m_drMan->m_iDrDrawWorkInfo[m_drMan->unknown1c98];
  mm::Mat44 *sh = workInfo.unknown360.unknown002();
  getLowestPrioritySH(sh[0], sh[1], sh[2]);
}

void DrShdLgtGlobalIBL::updateUniformBlock(int viewNum) { updateUniformBlockImpl(viewNum); }

void DrShdLgtGlobalIBL::updateUniformBlockImpl(int viewNum) {
  unknown001 &view = unknown10[viewNum];
  u8 *work = static_cast<u8 *>(view.unknown2048->getBuff());
  for (int i = 0; i < 3; i++) {
    (this->*s_FuncUpdateUBTable[i])(work, viewNum);
    work += s_UBElemnentSize[i];
  }
  view.unknown2048->updateData();
}

// The slot loops of render (0x7100895178) and renderGlobalIBL (0x71008954d8) are written with the exit test `i != 32`: the game steps one byte-offset induction
// variable (`add x8, x8, #24; cmp x8, #768; b.ne`, 0x7100895230 in render) and `i < 32` gives one instruction more in both (a `mul` of the index by 0x18 instead
// of the game's `madd`); the loop of removeObj (0x7100895024) matches either way and keeps `i < 32`. The tests of removeObj are written null, state, then the
// object (ruling 4): with the object compared before the state byte the first branch becomes `cmp x9, #0` instead of the game's `cbz x9`. The object is passed to
// cancelIBL as an id (`unsigned long` in the symbol), as DrRequetIBL stores it.
void DrShdLgtGlobalIBL::render(DrShdLgtMan *man) {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->unknown269) {
    renderIndexTable();
    renderGlobalIBL(man);
  }
}

// Inferred role: slot with a requested state and a ready previous state; original name unknown. The states are tested in a loop: written out as three compares the game's
// byte loads are merged into a word load.
static inline bool unknown005(const DrShdLgtGlobalIBL::unknown002 &slot) {
  if (slot.unknown04[(slot.unknown08 + 2) % 3] != 3) {
    for (int i = 0; i < 3; i++) {
      if (slot.unknown04[i] == 2) {
        return true;
      }
    }
  }
  return false;
}

// Inferred role: slot that has a light object and passes unknown005; original name unknown.
static inline bool unknown004(const DrShdLgtGlobalIBL::unknown002 &slot) { return slot.m_drLightObjGlobalIBL != nullptr && unknown005(slot); }

void DrShdLgtGlobalIBL::renderIndexTable() {
  unknown001 &view = unknown10[m_drMan->unknown1c98];
  memset(view.unknown1f48, 0xff, sizeof(view.unknown1f48));
  for (int i = 0; i != 32; i++) {
    const unknown002 &slot = view.unknown40[i];
    if (unknown004(slot)) {
      for (u32 j = 0; j < view.unknown1b40.size(); j++) {
        if (view.unknown1b40[j] == slot.m_drLightObjGlobalIBL) {
          view.unknown1f48[j] = i;
        }
      }
    }
  }
  for (u32 j = 0; j < view.unknown1b40.size(); j++) {
    u32 &entry = view.unknown1f48[j];
    if (entry == 0xffffffff) {
      const DrLightObjGlobalIBL *obj = view.unknown1b40[j];
      f32 nearest = 1000.0f;
      int index = -1;
      for (int i = 0; i != 32; i++) {
        const unknown002 &slot = view.unknown40[i];
        if (unknown004(slot)) {
          f32 similarity = obj->calcSimilarity(*slot.m_drLightObjGlobalIBL);
          if (similarity < nearest) {
            nearest = similarity;
            index = i;
          }
        }
      }
      entry = index == -1 ? 0 : index;
    }
  }
}

void DrShdLgtGlobalIBL::renderGlobalIBL(DrShdLgtMan *man) {
  renderLinkList(man);
  const unknown001 &view = unknown10[m_drMan->unknown1c98];
  for (int i = 0; i != 32; i++) {
    const unknown002 &slot = view.unknown40[i];
    if (slot.m_drLightObjGlobalIBL != nullptr && slot.unknown04[(slot.unknown08 + 2) % 3] != 3 && (slot.unknown04[0] == 2 || slot.unknown04[1] == 2 || slot.unknown04[2] == 2)) {
      grlib::CGLibCtlShader::setMemoryBarrierBit(2);
      renderByLinkList(man);
      return;
    }
  }
}

void DrShdLgtGlobalIBL::getLowestPrioritySH(mm::Mat44 &red, mm::Mat44 &green, mm::Mat44 &blue) const {
  const unknown001 &view = unknown10[m_drMan->unknown1c98];
  int index = -1;
  for (DrLightObjGlobalIBL *const *it = view.unknown1b40.end(); it != view.unknown1b40.begin(); --it) {
    const unknown002 &slot = view.unknown40[0];
    if (slot.m_drLightObjGlobalIBL == nullptr) {
      break;
    }
    if (slot.m_drLightObjGlobalIBL == it[-1] && slot.unknown04[(slot.unknown08 + 2) % 3] != 3 && (slot.unknown04[0] == 2 || slot.unknown04[1] == 2 || slot.unknown04[2] == 2)) {
      index = slot.unknown00;
    }
  }
  if (index != -1) {
    red = view.unknown340[index * 3];
    green = view.unknown340[index * 3 + 1];
    blue = view.unknown340[index * 3 + 2];
  } else {
    memset(&red, 0, sizeof(mm::Mat44));
    memset(&green, 0, sizeof(mm::Mat44));
    memset(&blue, 0, sizeof(mm::Mat44));
  }
}

void DrShdLgtGlobalIBL::addObj(DrLightObjGlobalIBL *obj, int viewNum) { unknown10[viewNum].unknown00.push_back(obj); }

// Inferred role: slot of a light object, and the address of the slot's object pointer; original name unknown.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. User: findSlotByPosition (0x71008956a4). The game keeps both &slot and &slot->object after the unrolled search and tests the object through the latter.
// Forms tried without the second result, all with one value after the search: range-for, pointer for, while, a reference to the object in the loop, find_if, an out
// parameter for the slot, index loops (not unrolled); with both results in two locals of the caller the loop is not unrolled.
static const DrShdLgtGlobalIBL::unknown002 *findSlot(const mm::mtl::FixedArray<DrShdLgtGlobalIBL::unknown002, 32> &slots, DrLightObjGlobalIBL *const &obj, DrLightObjGlobalIBL *const *&light) {
  for (const DrShdLgtGlobalIBL::unknown002 &slot : slots) {
    if (slot.m_drLightObjGlobalIBL == obj) {
      light = &slot.m_drLightObjGlobalIBL;
      return &slot;
    }
  }
  return nullptr;
}

bool DrShdLgtGlobalIBL::findSlotByPosition(const mm::Vec3 &position, u32 &index, f32 *shMatrices, mm::Mat44 &world, mm::Vec3 &center) const {
  const unknown001 &view = unknown10[m_drMan->unknown1c98];
  for (auto *const *it = view.unknown1b40.begin(), *const *end = view.unknown1b40.end(); it != end; it++) {
    if (!(*it)->isInRange(position)) {
      continue;
    }
    DrLightObjGlobalIBL *const *light;
    const unknown002 *slot = findSlot(view.unknown40, *it, light);
    if (slot == nullptr || *light == nullptr || !unknown005(*slot)) {
      return false;
    }
    u32 matrixIndex = slot->unknown00;
    world = (*light)->unknown3d0;
    center = (*light)->unknown390;
    if (matrixIndex == 0xffffffff) {
      return false;
    }
    index = matrixIndex;
    memcpy(shMatrices, &view.unknown340[static_cast<s32>(matrixIndex) * 3], sizeof(mm::Mat44) * 3);
    return true;
  }
  return false;
}

void DrShdLgtGlobalIBL::removeObj(DrLightObjGlobalIBL *obj, int viewNum) {
  for (int i = 0; i < 32; i++) {
    const unknown002 &slot = unknown10[viewNum].unknown40[i];
    if (slot.m_drLightObjGlobalIBL != nullptr && slot.unknown04[(slot.unknown08 + 2) % 3] != 3 && slot.m_drLightObjGlobalIBL == obj) {
      DrPixlPostObjCubeMapMultiIBL *cubeMap = m_drMan->m_drPixlMan->unknown10[viewNum].m_drPixlPostMan->m_drPixlPostObjCubeMapMultiIBL;
      if (cubeMap != nullptr) {
        cubeMap->cancelIBL(reinterpret_cast<u64>(obj));
      }
    }
  }
  mm::mtl::List<DrLightObjGlobalIBL *> &list = unknown10[viewNum].unknown00;
  for (mm::mtl::List<DrLightObjGlobalIBL *>::iterator it = list.begin(), end = list.end(); it != end;) {
    mm::mtl::List<DrLightObjGlobalIBL *>::iterator next = it;
    ++next;
    if (*it == obj) {
      list.erase(it);
    }
    it = next;
  }
}

void DrShdLgtGlobalIBL::debugRender2D(int viewNum) {
  grlib::CGLibRenderArrayCubeMap *prem = m_drMan->m_drPixlMan->unknown10[viewNum].unknown1f0;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  u32 level = mm::min(postParm->unknown24c, prem->unknown90);
  int x = 0;
  int y = 0;
  for (u32 i = 0; i < prem->unknown8c; i++) {
    postParm = m_drMan->unknown120[m_drMan->unknown1c98];
    f32 scale = 1.0f;
    if (postParm->getToneMapOn()) {
      scale = m_drMan->m_drPixlMan->unknown7f0->unknown188;
    }
    const unknown002 &slot = unknown10[viewNum].unknown40[i];
    if (slot.m_drLightObjGlobalIBL != nullptr && slot.unknown04[(slot.unknown08 + 2) % 3] != 3) {
      for (u32 face = 0; face < 6; face++) {
        m_drMan->m_drPixlMan->debugRenderCubeArray(*prem->unknown70, i, face, level, false, x + face * 65, y, 64, 64, true, scale);
      }
      int bottom = y + 129;
      if (bottom > m_drMan->unknown5b8->unknown1c) {
        x += 390;
        y = 0;
      } else {
        y += 65;
      }
    }
  }
}

void DrShdLgtGlobalIBL::renderByLinkList(DrShdLgtMan *man) {
  if (unknown10[m_drMan->unknown1c98].unknown1b40.size() != 0) {
    m_drMan->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_6);
    DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
    DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
    DrShdLgtGlobalIBL *globalIBL = m_drMan->m_drShdMan->m_drShdLgtMan->m_drShdLgtGlobalIBL;
    DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
    // Both getPixlObj calls are written in each arm (the identical tail is merged after register allocation). The second call after the join, with an index phi, gives 442 instructions: pixlMan is
    // then spilled once, in the join (`str x21` in the head block and `str x20` in the join); written in the arms the head block holds the game's `stp x21, x20` (441).
    DrPixlRenderTarget *target;
    DrPixlRenderTarget *second;
    if (m_drMan->isIBLHalfRes()) {
      target = pixlMan->getPixlObj(10);
      second = pixlMan->getPixlObj(11);
    } else {
      target = pixlMan->getPixlObj(14);
      second = pixlMan->getPixlObj(9);
    }
    target->setRenderTarget(*second);
    DrAPGxType::setupBlend(0);
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    shdList->bindTriangleTex();
    DrShdLgtObj *shader = man->getGlobalIBLShader(DrShdLgtMan::GIBL_SHADER_TYPE_UNKNOWN_2);
    f32 wetFirst = postParm->unknown1090.unknown00;
    f32 wetSecond = postParm->unknown10a0;
    bool isWet = wetFirst > 0.0f || wetSecond > 0.0f;
    bool isSSROn = postParm->getSSROn();
    // The game calls getSSROn before the first declaration (0x7100896dc8) and makes each `cinc` before its getDeclarationOfs call (0x7100896de4, 0x7100896e0c); with the selects in the
    // arguments they are made after the call (439 instructions against 441).
    u32 wetSurface = isWet ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("WET_SURFACE"), wetSurface);
    u32 enableSSR = isSSROn ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_SSR"), enableSSR);
    man->setupGlobalIBLShader(shader);
    {
      grlib::CGLibUniformEtcUtility uniform(shader);
      uniform.setUseUniformBlock("UB_CmnVS");
      uniform.setMat44SetMat44(uniform.unknown001("gProjInv"), viewWork->unknown3c0);
      uniform.updateData();
      uniform.setUniformBlock();
    }
    {
      grlib::CGLibUniformEtcUtility uniform(shader);
      uniform.setUseUniformBlock("UB_PS");
      u32 screenInfoOffset = uniform.unknown001("gScreenInfo");
      u32 invViewOffset = uniform.unknown001("gInvView");
      u32 mipCountOffset = uniform.unknown001("gMipCount");
      u32 viewYVecOffset = uniform.unknown001("gViewYVec");
      mm::Vec4 screenInfo;
      screenInfo.x = 1.0f / static_cast<f32>(target->unknownbc);
      screenInfo.y = 1.0f / static_cast<f32>(target->unknownc0);
      screenInfo.z = 0.0f;
      screenInfo.w = 0.0f;
      if (postParm->unknown1060 && m_drMan->isIBLHalfRes()) {
        screenInfo.z = viewWork->unknownac0.x;
        screenInfo.w = viewWork->unknownac0.y;
      }
      uniform.setVec4SetVec4(screenInfoOffset, screenInfo);
      uniform.setMat44SetMat44(invViewOffset, viewWork->unknown00);
      {
        mm::Vec4 value;
        value.x = 5.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        value.w = 0.0f;
        uniform.setVec4SetVec4(mipCountOffset, value);
      }
      {
        mm::Vec4 value;
        value.x = viewWork->unknown40.rows[1][0];
        value.y = viewWork->unknown40.rows[1][1];
        value.z = viewWork->unknown40.rows[1][2];
        value.w = postParm->unknownf88;
        uniform.setVec4SetVec4(viewYVecOffset, value);
      }
      if (isWet) {
        u32 wetOffset = uniform.unknown001("gWetParm[0]");
        f32 wetDamp = postParm->unknown1090.unknown04;
        f32 wetThird = postParm->unknown1098.unknown00;
        f32 wetScale = postParm->unknown1098.unknown04;
        wetDamp = 1.0f - wetDamp;
        if (wetDamp > 0.99f) {
          wetDamp = 0.99f;
        }
        f32 wet[8];
        wet[0] = wetFirst;
        wet[1] = wetDamp;
        wet[3] = wetFirst * wetScale;
        wet[4] = 1.25f / (1.0f - wetDamp);
        wet[2] = wetThird;
        wet[5] = wetSecond;
        wet[7] = 0.0f;
        wet[6] = 0.0f;
        uniform.setF32SetF32Array(wetOffset, wet, 8);
      }
      uniform.updateData();
      uniform.setUniformBlock();
    }
    // The shader of the lookups is written out in each call like the other post process functions (ruling 8, measured): a local `grlib::CGLibShader *` for
    // `shader->unknown38 + shader->unknown58` gives 424 instructions against the game's 441.
    globalIBL->setUniformBlock(shader->unknown001()->getUniformBlockOfs("UB_SHMatrix"));
    int nomLocation = shader->unknown001()->getTextureLocation("gTNom");
    int depLocation = shader->unknown001()->getTextureLocation("gTDep");
    int etcLocation = shader->unknown001()->getTextureLocation("gTEtc");
    int velocityLocation = shader->unknown001()->getTextureLocation("gTVelocity");
    int stencilLocation = shader->unknown001()->getTextureLocation("gTStencil");
    int premLocation = shader->unknown001()->getTextureLocation("gTPREM");
    shader->unknown001()->getTextureLocation("offsetBuffer");
    int linkedListLocation = shader->unknown001()->getTextureLocation("linkedListBuffer");
    int ssrLocation = shader->unknown001()->getTextureLocation("gTSSR");
    DrAPCache *apCache = m_drMan->m_drAPCache;
    DrPixlRenderTarget *nom = pixlMan->getPixlObj(2);
    DrPixlRenderTarget *dep = pixlMan->getPixlObj(4);
    DrPixlRenderTarget *etc = pixlMan->getPixlObj(1);
    DrPixlRenderTarget *velocity = pixlMan->getPixlObj(3);
    DrPixlRenderTarget *offsetBuffer = pixlMan->unknown7f0->unknown1e0;
    grlib::CGLibRenderArrayCubeMap *prem = pixlMan->unknown7f0->unknown1f0;
    DrPixlRenderTarget *reflection = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjSSR->getReflectionTexture();
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*pixlMan->getDepthObj()->unknown130, stencilLocation);
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*nom->unknown70, nomLocation);
    apCache->setTexture(*dep->unknown70, depLocation);
    apCache->setTexture(*etc->unknown70, etcLocation);
    apCache->beginCubeTextureSampling(true);
    apCache->setTexture(*prem->unknown70, premLocation);
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*velocity->unknown70, velocityLocation);
    apCache->setTexture(*offsetBuffer->unknown70, linkedListLocation);
    apCache->beginTexSampling(2, 1);
    apCache->setTexture(*reflection->unknown70, ssrLocation);
    shdList->renderTriangle();
    target->setColorInvalidate();
    second->setColorInvalidate();
    m_drMan->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_6);
  }
}

void DrShdLgtGlobalIBL::setShaderGlobalIBLListFadeParameter(DrShdLgtObj *shader, u32 index, const mm::Mat44 &world, const mm::Vec4 &fadeMul, const mm::Vec4 &fadeCenter,
                                                            grlib::CGLibDblUniformBlock &block, u32 blockIndex) {
  u8 *buffer = static_cast<u8 *>(block.getBuff());
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  u32 offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gWVP");
  if (offset != 0xffffffff) {
    mm::Mat44 worldViewProj;
    worldViewProj.unknown009(world, viewWork->unknown200);
    grlib::ShdMat44SetMat44(reinterpret_cast<f32 *>(buffer + offset), worldViewProj);
  }
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gIndex");
  if (offset != 0xffffffff) {
    int indexValue[4] = {};
    indexValue[0] = index;
    grlib::ShdS32SetIVec4(reinterpret_cast<int *>(buffer + offset), indexValue);
  }
  u32 widthValue;
  u32 heightValue;
  if (m_drMan->isIBLHalfRes()) {
    widthValue = m_drMan->m_drPixlMan->getPixlObj(10)->unknownbc;
    heightValue = m_drMan->m_drPixlMan->getPixlObj(10)->unknownc0;
  } else {
    widthValue = m_drMan->m_drPixlMan->getPixlObj(14)->unknownbc;
    heightValue = m_drMan->m_drPixlMan->getPixlObj(14)->unknownc0;
  }
  f32 width = static_cast<f32>(widthValue);
  f32 height = static_cast<f32>(heightValue);
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gFragToUV");
  if (offset != 0xffffffff) {
    mm::Vec4 value;
    value.x = 1.0f / width;
    value.y = 1.0f / height;
    value.z = 0.0f;
    value.w = 0.0f;
    grlib::ShdVec4SetVec4(reinterpret_cast<f32 *>(buffer + offset), value);
  }
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gFragToScreen");
  if (offset != 0xffffffff) {
    mm::Vec4 value;
    value.x = 2.0f / width;
    value.y = -2.0f / height;
    value.z = -1.0f;
    value.w = 1.0f;
    grlib::ShdVec4SetVec4(reinterpret_cast<f32 *>(buffer + offset), value);
  }
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gScreenToViewPos");
  if (offset != 0xffffffff) {
    mm::Vec4 value;
    value.y = tanf(viewWork->unknown4c4 * 0.5f);
    value.x = value.y * viewWork->unknown4c0;
    value.w = 0.0f;
    value.z = 0.0f;
    grlib::ShdVec4SetVec4(reinterpret_cast<f32 *>(&buffer[offset]), value);
  }
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gToLocal");
  if (offset != 0xffffffff) {
    mm::Mat44 toLocal = viewWork->unknown00;
    mm::Mat44 inverse;
    inverse.unknown014(world);
    toLocal.unknown009(toLocal, inverse);
    grlib::ShdMat44SetMat44(reinterpret_cast<f32 *>(buffer + offset), toLocal);
  }
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gFadeParamMul");
  if (offset != 0xffffffff) {
    grlib::ShdVec4SetVec4(reinterpret_cast<f32 *>(&buffer[offset]), fadeMul);
  }
  offset = shader->unknown001()->getUniformBlockValOfs(blockIndex, "gFadeParamCenter");
  if (offset != 0xffffffff) {
    grlib::ShdVec4SetVec4(reinterpret_cast<f32 *>(buffer + offset), fadeCenter);
  }
  u32 depLocation = shader->unknown001()->getTextureLocation("gTDep");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(4)->unknown70, depLocation);
}

// 0x7100898a10. The block from the SH matrices on is the one of renderByLinkList, written out (ruling 8, measured): as one static inline helper for both functions it is left out
// of line (1282 instructions against 1444 here, 289 against 441 there).
void DrShdLgtGlobalIBL::setShaderGlobalIBLDirectFadeParameter(DrShdLgtObj *shader, u32 index, const mm::Mat44 &world, const mm::Vec4 &fadeMul, const mm::Vec4 &fadeCenter,
                                                              grlib::CGLibUniformEtcUtility &viewUniform, grlib::CGLibUniformEtcUtility &fadeUniform) {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  // One block for both matrices: the later temporaries then share the slot of the first, as in the game.
  {
    mm::Mat44 worldViewProj;
    worldViewProj.unknown009(world, viewWork->unknown200);
    viewUniform.setMat44SetMat44(viewUniform.unknown001("gWVP"), worldViewProj);
    mm::Mat44 worldView;
    worldView.unknown009(world, viewWork->unknown00);
    viewUniform.setMat44SetMat44(viewUniform.unknown001("gWV"), worldView);
  }
  {
    u32 offset = fadeUniform.unknown001("gIndex");
    int indexValue[4] = {};
    indexValue[0] = index;
    fadeUniform.setS32SetIVec4(offset, indexValue);
  }
  f32 width = static_cast<f32>(m_drMan->m_drPixlMan->getPixlObj(14)->unknownbc);
  f32 height = static_cast<f32>(m_drMan->m_drPixlMan->getPixlObj(14)->unknownc0);
  {
    u32 offset = fadeUniform.unknown001("gFragToUV");
    mm::Vec4 value;
    value.x = 1.0f / width;
    value.y = 1.0f / height;
    value.z = 0.0f;
    value.w = 0.0f;
    fadeUniform.setVec4SetVec4(offset, value);
  }
  {
    u32 offset = fadeUniform.unknown001("gFragToScreen");
    mm::Vec4 value;
    value.x = 2.0f / width;
    value.y = -2.0f / height;
    value.z = -1.0f;
    value.w = 1.0f;
    fadeUniform.setVec4SetVec4(offset, value);
  }
  {
    u32 offset = fadeUniform.unknown001("gScreenToViewPos");
    mm::Vec4 value;
    value.y = tanf(viewWork->unknown4c4 * 0.5f);
    value.x = value.y * viewWork->unknown4c0;
    value.w = 0.0f;
    value.z = 0.0f;
    fadeUniform.setVec4SetVec4(offset, value);
  }
  {
    u32 offset = fadeUniform.unknown001("gToLocal");
    mm::Mat44 toLocal = viewWork->unknown00;
    mm::Mat44 inverse;
    inverse.unknown014(world);
    toLocal.unknown009(toLocal, inverse);
    fadeUniform.setMat44SetMat44(offset, toLocal);
  }
  fadeUniform.setVec4SetVec4(fadeUniform.unknown001("gFadeParamMul"), fadeMul);
  fadeUniform.setVec4SetVec4(fadeUniform.unknown001("gFadeParamCenter"), fadeCenter);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrShdLgtGlobalIBL *globalIBL = m_drMan->m_drShdMan->m_drShdLgtMan->m_drShdLgtGlobalIBL;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 wetFirst = postParm->unknown1090.unknown00;
  f32 wetSecond = postParm->unknown10a0;
  postParm->getSSROn();
  u32 invViewOffset = fadeUniform.unknown001("gInvView");
  u32 mipCountOffset = fadeUniform.unknown001("gMipCount");
  u32 viewYVecOffset = fadeUniform.unknown001("gViewYVec");
  fadeUniform.setMat44SetMat44(invViewOffset, viewWork->unknown00);
  {
    mm::Vec4 value;
    value.x = 5.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    value.w = 0.0f;
    fadeUniform.setVec4SetVec4(mipCountOffset, value);
  }
  {
    mm::Vec4 value;
    value.x = viewWork->unknown40.rows[1][0];
    value.y = viewWork->unknown40.rows[1][1];
    value.z = viewWork->unknown40.rows[1][2];
    value.w = postParm->unknownf88;
    fadeUniform.setVec4SetVec4(viewYVecOffset, value);
  }
  if (wetFirst > 0.0f || wetSecond > 0.0f) {
    u32 wetOffset = fadeUniform.unknown001("gWetParm[0]");
    f32 wetDamp = postParm->unknown1090.unknown04;
    f32 wetThird = postParm->unknown1098.unknown00;
    f32 wetScale = postParm->unknown1098.unknown04;
    wetDamp = 1.0f - wetDamp;
    if (wetDamp > 0.99f) {
      wetDamp = 0.99f;
    }
    f32 wet[8];
    wet[0] = wetFirst;
    wet[1] = wetDamp;
    wet[3] = wetFirst * wetScale;
    wet[4] = 1.25f / (1.0f - wetDamp);
    wet[2] = wetThird;
    wet[5] = wetSecond;
    wet[7] = 0.0f;
    wet[6] = 0.0f;
    fadeUniform.setF32SetVec4Array(wetOffset, wet, 2);
  }
  globalIBL->setUniformBlock(shader->unknown001()->getUniformBlockOfs("UB_SHMatrix"));
  int nomLocation = shader->unknown001()->getTextureLocation("gTNom");
  int depLocation = shader->unknown001()->getTextureLocation("gTDep");
  int etcLocation = shader->unknown001()->getTextureLocation("gTEtc");
  int velocityLocation = shader->unknown001()->getTextureLocation("gTVelocity");
  int stencilLocation = shader->unknown001()->getTextureLocation("gTStencil");
  int premLocation = shader->unknown001()->getTextureLocation("gTPREM");
  shader->unknown001()->getTextureLocation("offsetBuffer");
  int linkedListLocation = shader->unknown001()->getTextureLocation("linkedListBuffer");
  int ssrLocation = shader->unknown001()->getTextureLocation("gTSSR");
  DrPixlRenderTarget *nom = pixlMan->getPixlObj(2);
  DrPixlRenderTarget *dep = pixlMan->getPixlObj(4);
  DrPixlRenderTarget *etc = pixlMan->getPixlObj(1);
  DrPixlRenderTarget *velocity = pixlMan->getPixlObj(3);
  DrPixlRenderTarget *offsetBuffer = pixlMan->unknown7f0->unknown1e0;
  grlib::CGLibRenderArrayCubeMap *prem = pixlMan->unknown7f0->unknown1f0;
  DrPixlRenderTarget *reflection = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjSSR->getReflectionTexture();
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*pixlMan->getDepthObj()->unknown130, stencilLocation);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*nom->unknown70, nomLocation);
  apCache->setTexture(*dep->unknown70, depLocation);
  apCache->setTexture(*etc->unknown70, etcLocation);
  apCache->beginCubeTextureSampling(true);
  apCache->setTexture(*prem->unknown70, premLocation);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*velocity->unknown70, velocityLocation);
  apCache->setTexture(*offsetBuffer->unknown70, linkedListLocation);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*reflection->unknown70, ssrLocation);
}

// 0x7100895eb8. The declaration indices are named, as in renderByLinkList: the game computes them before the getDeclarationOfs calls. As arguments: useCounter 889 instructions, each fade index 893,
// against 894.
void DrShdLgtGlobalIBL::renderLinkList(DrShdLgtMan *man) {
  m_drMan->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_5);
  int viewIndex = m_drMan->unknown1c98;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  bool isCounterOnly = m_drMan->unknown120[viewIndex]->unknown1062;
  {
    int clearColor[4] = {0, 0, 0, 0};
    pixlMan->unknown7f0->unknown1e8->clearIntTexture(clearColor, static_cast<GrlClaerMask>(0xf));
    pixlMan->unknown7f0->unknown1e0->clearIntTexture(clearColor, static_cast<GrlClaerMask>(0xf));
  }
  DrPixlRenderTarget *target = pixlMan->unknown7f0->unknown1e0;
  if (m_drMan->isIBLHalfRes()) {
    target->setRenderTarget(*pixlMan->unknown7f0->unknown1b0->unknown120);
  } else {
    target->setRenderTarget(*pixlMan->getDepthObj()->unknown120);
  }
  const unknown001 &view = unknown10[viewIndex];
  if (isCounterOnly) {
    grlib::CGLibColorCtl::setColorBufferOff();
    for (s64 i = 0; i < static_cast<int>(view.unknown1b40.size()); i++) {
      DrLightObjGlobalIBL *obj = view.unknown1b40[i];
      if (obj->unknown3c4) {
        for (u32 j = 0; j < obj->unknown18; j++) {
          if (obj->unknown011(j).unknown118 && !obj->unknown011(j).unknown119) {
            grlib::CGLibPixlCounter &counter = obj->unknown20[j].m_cGLibPixlCounter;
            obj->bindVertex(j);
            counter.beginCounter();
            DrAPGxType::setupCullingBack();
            DrAPGxType::setupStencilTestWriteMask(true, false, 3, false, 0, 0, 0, 0, 0, 0, 0);
            DrShdLgtObj *shader = man->getGlobalIBLShader(DrShdLgtMan::GIBL_SHADER_TYPE_UNKNOWN_0);
            shader->setDeclarationIdx(shader->getDeclarationOfs("USE_PIXL_COUNTER"), 2);
            man->setupGlobalIBLShader(shader);
            grlib::CGLibDblUniformBlock &block = obj->unknown20[j].unknown150;
            u32 offset = shader->unknown001()->getUniformBlockOfs("UB_VS");
            shader->setShaderGlobalIBLIndexVS(m_drMan, obj->unknown011(j).unknown50, static_cast<u8 *>(block.getBuff()), offset);
            block.updateData();
            block.setUniformBlock(offset);
            obj->drawVertex();
            counter.endCounter();
          }
        }
      }
    }
  }
  for (s64 i = 0; i < static_cast<int>(view.unknown1b40.size()); i++) {
    DrLightObjGlobalIBL *obj = view.unknown1b40[i];
    if (obj->unknown3c4 && obj->unknown18 != 0) {
      bool isLast = i == view.unknown1b40.size() - 1;
      u32 fullScreenIndex = isLast ? 1 : 2;
      for (u32 j = 0; j < obj->unknown18; j++) {
        if (obj->unknown011(j).unknown118) {
          obj->bindVertex(j);
          grlib::CGLibPixlCounter &counter = obj->unknown20[j].m_cGLibPixlCounter;
          bool isCounterDrawn = !obj->unknown011(j).unknown119 && isCounterOnly;
          if (!isLast) {
            grlib::CGLibColorCtl::setColorBufferOff();
            DrAPGxType::setupCullingFront();
            DrAPGxType::setupStencilTestWriteMask(true, false, 6, true, 0x40, 0x40, 0x40, 7, 2, 0, 0);
            DrShdLgtObj *shader = man->getGlobalIBLShader(DrShdLgtMan::GIBL_SHADER_TYPE_UNKNOWN_0);
            u32 useCounter = isCounterDrawn ? 1 : 2;
            shader->setDeclarationIdx(shader->getDeclarationOfs("USE_PIXL_COUNTER"), useCounter);
            man->setupGlobalIBLShader(shader);
            grlib::CGLibDblUniformBlock &block = obj->unknown20[j].unknown150;
            u32 offset = shader->unknown001()->getUniformBlockOfs("UB_VS");
            shader->setShaderGlobalIBLIndexVS(m_drMan, obj->unknown011(j).unknown50, static_cast<u8 *>(block.getBuff()), offset);
            block.updateData();
            block.setUniformBlock(offset);
            counter.setUniformBlock(shader->unknown001()->getUniformBlockOfs("UB_Counter"));
            obj->drawVertex();
          }
          grlib::CGLibCtlShader::setMemoryBarrierBit(2);
          bool hasNext = m_drMan->unknown120[m_drMan->unknown1c98]->unknown105f && i != view.unknown1b40.size() - 1;
          obj->beginOccQuery();
          grlib::CGLibColorCtl::setColorBufferOn();
          DrAPGxType::setupBlend(0xb);
          DrAPGxType::setupCullingBack();
          if (isLast) {
            DrAPGxType::setupStencilTestWriteMask(false, false, 3, true, 0x40, 0x40, 0x40, 7, 1, 1, 1);
          } else {
            DrAPGxType::setupStencilTestWriteMask(true, false, 3, true, 0x40, 0x40, 0x40, 2, 1, 1, 1);
          }
          u8 fadeDir = obj->unknown011(j).unknown11a;
          u8 fadeShape = obj->unknown011(j).unknown11b;
          u8 fadePos = obj->unknown011(j).unknown11c;
          bool fadeInvert = obj->unknown011(j).unknown11d;
          DrShdLgtObj *shader = man->getGlobalIBLShader(DrShdLgtMan::GIBL_SHADER_TYPE_UNKNOWN_1);
          u32 useCounter = isCounterDrawn ? 1 : 2;
          shader->setDeclarationIdx(shader->getDeclarationOfs("USE_PIXL_COUNTER"), useCounter);
          shader->setDeclarationIdx(shader->getDeclarationOfs("FULL_SCREEN"), fullScreenIndex);
          shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_SHAPE"), fadeShape);
          u32 fadeDirIndex = hasNext ? fadeDir + 1 : 1;
          shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_DIR"), fadeDirIndex);
          u32 fadeInvertIndex = fadeInvert ? 1 : 2;
          shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_INVERT"), fadeInvertIndex);
          u32 fadePosIndex = fadePos + 1;
          shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_POS"), fadePosIndex);
          man->setupGlobalIBLShader(shader);
          grlib::CGLibDblUniformBlock &vsBlock = obj->unknown20[j].unknown150;
          grlib::CGLibDblUniformBlock &psBlock = obj->unknown20[j].unknown188;
          u32 vsOffset = shader->unknown001()->getUniformBlockOfs("UB_VS");
          u32 psOffset = shader->unknown001()->getUniformBlockOfs("UB_PS");
          setShaderGlobalIBLListFadeParameter(shader, view.unknown003(i), obj->unknown011(j).unknown50, obj->unknown011(j).unknown130, obj->unknown011(j).unknown140, psBlock, psOffset);
          psBlock.updateData();
          vsBlock.setUniformBlock(vsOffset);
          psBlock.setUniformBlock(psOffset);
          counter.setUniformBlock(shader->unknown001()->getUniformBlockOfs("UB_Counter"));
          grlib::CGLibCtlTexture::setUAVTexture(*pixlMan->unknown7f0->unknown1e8->unknown70, 0, 0, 0);
          obj->drawVertex();
          grlib::CGLibCtlShader::setMemoryBarrierBit(2);
          if (obj->unknown011(j).unknown119 && !isLast) {
            DrAPGxType::setupCullingFront();
            DrAPGxType::setupStencilTestWriteMask(false, false, 3, true, 0x40, 0x40, 0x40, 2, 1, 1, 1);
            obj->drawVertex();
          }
          grlib::CGLibCtlShader::setMemoryBarrierBit(2);
          obj->endOccQuery();
        }
      }
    }
  }
  grlib::CGLibColorCtl::setColorBufferOn();
  DrAPGxType::setupCullingBack();
  m_drMan->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_5);
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
}

// 0x7100898274 (487 instructions). `view` is the alias of `unknown10[viewIndex]` that the other functions of this unit take (getSHMatrix, getSHAverage, getLowestPrioritySH...) and is used
// by the loop bounds, the stencil argument, hasNext and the fade call. Measured without it (`unknown10[viewIndex]` written out) or with `pixlMan` declared before `viewIndex`: 487
// instructions, the one difference being x19 and x23 swapped between pixlMan and viewIndex (0x71008982a0); with the alias taken right after viewIndex the registers are the game's.
void DrShdLgtGlobalIBL::renderDirect(DrShdLgtMan *man) {
  int viewIndex = m_drMan->unknown1c98;
  const unknown001 &view = unknown10[viewIndex];
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  {
    int clearColor[4] = {0, 0, 0, 0};
    pixlMan->unknown7f0->unknown1e8->clearIntTexture(clearColor, static_cast<GrlClaerMask>(0xf));
    pixlMan->unknown7f0->unknown1e0->clearIntTexture(clearColor, static_cast<GrlClaerMask>(0xf));
  }
  DrPixlRenderTarget *target = m_drMan->m_drPixlMan->getPixlObj(14);
  DrPixlRenderTarget *second = m_drMan->m_drPixlMan->getPixlObj(9);
  target->setRenderTarget(*pixlMan->getDepthObj()->unknown120, *second);
  for (s64 i = 0; i < static_cast<int>(view.unknown1b40.size()); i++) {
    DrLightObjGlobalIBL *obj = view.unknown1b40[i];
    for (u32 j = 0; j < obj->unknown18; j++) {
      obj->bindVertex(j);
      grlib::CGLibColorCtl::setColorBufferOff();
      DrAPGxType::setupCullingFront();
      DrAPGxType::setupStencilTestWriteMask(true, false, i == view.unknown1b40.size() - 1 ? 7 : 6, true, 0x40, 0x40, 0x40, 7, 2, 0, 0);
      DrShdLgtObj *shader = man->getGlobalIBLShader(DrShdLgtMan::GIBL_SHADER_TYPE_UNKNOWN_0);
      shader->setDeclarationIdx(shader->getDeclarationOfs("USE_PIXL_COUNTER"), 2);
      man->setupGlobalIBLShader(shader);
      {
        grlib::CGLibUniformEtcUtility uniform(shader);
        uniform.setUseUniformBlock("UB_VS");
        shader->setShaderGlobalIBLIndexVS(m_drMan, obj->unknown20[j].unknown50, uniform.getBuff(), shader->unknown001()->getUniformBlockOfs("UB_VS"));
        uniform.updateData();
        uniform.setUniformBlock();
        obj->drawVertex();
      }
      bool hasNext = m_drMan->unknown120[m_drMan->unknown1c98]->unknown105f && i != view.unknown1b40.size() - 1;
      obj->beginOccQuery();
      grlib::CGLibColorCtl::setColorBufferOn();
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_8, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      DrAPGxType::setupCullingBack();
      DrAPGxType::setupStencilTestWriteMask(true, false, 3, true, 0x40, 0x40, 0x40, 2, 1, 1, 1);
      u8 fadeDir = obj->unknown20[j].unknown11a;
      u8 fadeShape = obj->unknown20[j].unknown11b;
      u8 fadePos = obj->unknown20[j].unknown11c;
      bool fadeInvert = obj->unknown20[j].unknown11d;
      shader = man->getGlobalIBLShader(DrShdLgtMan::GIBL_SHADER_TYPE_UNKNOWN_3);
      shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_SHAPE"), fadeShape);
      u32 fadeDirIndex = hasNext ? fadeDir + 1 : 1;
      shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_DIR"), fadeDirIndex);
      u32 fadeInvertIndex = fadeInvert ? 1 : 2;
      shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_INVERT"), fadeInvertIndex);
      u32 fadePosIndex = fadePos + 1;
      shader->setDeclarationIdx(shader->getDeclarationOfs("FADE_POS"), fadePosIndex);
      man->setupGlobalIBLShader(shader);
      {
        grlib::CGLibUniformEtcUtility viewUniform(shader);
        viewUniform.setUseUniformBlock("UB_VS");
        grlib::CGLibUniformEtcUtility fadeUniform(shader);
        fadeUniform.setUseUniformBlock("UB_PS");
        setShaderGlobalIBLDirectFadeParameter(shader, view.unknown003(i), obj->unknown20[j].unknown50, obj->unknown20[j].unknown130, obj->unknown20[j].unknown140, viewUniform, fadeUniform);
        viewUniform.updateData();
        viewUniform.setUniformBlock();
        fadeUniform.updateData();
        fadeUniform.setUniformBlock();
        grlib::CGLibCtlTexture::setUAVTexture(*pixlMan->unknown7f0->unknown1e8->unknown70, 0, 0, 0);
      }
      obj->drawVertex();
      DrAPGxType::setupCullingFront();
      DrAPGxType::setupStencilTestWriteMask(false, false, 3, true, 0x40, 0x40, 0x40, 2, 1, 1, 1);
      obj->drawVertex();
      obj->endOccQuery();
    }
  }
  grlib::CGLibColorCtl::setColorBufferOn();
  DrAPGxType::setupCullingBack();
}
} // namespace ml

template mm::mtl::FixedList<ml::DrShdLgtGlobalIBL::SlotCandidate, 32>::iterator
    mm::mtl::FixedList<ml::DrShdLgtGlobalIBL::SlotCandidate, 32>::erase(mm::mtl::FixedList<ml::DrShdLgtGlobalIBL::SlotCandidate, 32>::iterator);
