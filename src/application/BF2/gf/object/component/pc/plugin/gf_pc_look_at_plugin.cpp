#include "gf/object/component/pc/plugin/gf_pc_look_at_plugin.h"

#include "framework/debug/debug_draw.h"
#include "framework/ik/ik_look_at_solver.h"
#include "framework/ik/ik_look_solver.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_search_obj.h"
#include "gf/game/gf_game_visible.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/gf_com_ik.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/map.h" // IWYU pragma: keep

namespace gf {

namespace pc {

LookAtPlugin::LookAtPlugin() : m_GF_SEARCH_OBJ(unknown012), unknown28(getAllocator(ALLOCATOR_UNKNOWN_0)), unknown40(nullptr), unknown68(0), unknown6c(0.0f), unknown70() {}

LookAtPlugin::~LookAtPlugin() {}

// 1.0.0: 0x7100578ca0, 254 instructions; the game keeps the null test of the IK component (cbz x21 at 0x7100578d3c, joining at the vector read), see GfComIK::unknown003 and
// UpdatableObject::getComponent.
bool LookAtPlugin::setup(GfComBehaviorPc &behavior) {
  unknown18 = fw::ParamManager::get()->unknown408[5];
  const GfComIK *ik = behavior.unknown08->getComponent<GfComIK>();
  fw::LookIkSolver *look = ik->unknown003<fw::LookIkSolver>(unknown002_3);
  if (look == nullptr) {
    return false;
  }
  unknown10 = look;
  const unknown002 *param = getParam();
  GfBdatLookAt *bdat = GfBdatLookAt::get();
  GfSearchParam search(0x1f8);
  search.unknown3c = bdat->getMaxRadius();
  search.unknown00 |= 1;
  // As onReloadBdat: getMaxUpper (0x7100578ee8) and getMaxLower (0x7100578ef4), then the flag (0x7100578ef8), then both stores (stp s8, s0 at 0x7100578f00); the stores first give 252 instructions.
  f32 upper = bdat->getMaxUpper();
  f32 lower = bdat->getMaxLower();
  search.unknown00 |= 2;
  search.unknown30 = upper;
  search.unknown34 = lower;
  // The game loads the param (ldr w9, [x22] at 0x7100578f04) before the flag store (0x7100578f0c) and stores it after; reading it at the store gives 251 instructions.
  f32 height = param->unknown00;
  search.unknown00 |= 4;
  search.unknown40 = unknown020;
  search.unknown38 = height;
  search.unknown60 = static_cast<GfObj *>(behavior.unknown08)->unknownf8;
  // The game copies the frame twice (reference count + 2 at 0x7100578f70): into this local, then into the param; without the local the function has 234 instructions.
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = behavior.unknown08->getComponent<GfComTransform>()->unknown001();
  search.unknown48 = frame;
  m_GF_SEARCH_OBJ = GfGameSearchObj::createObj(search);
  return true;
}

void LookAtPlugin::cleanup(GfComBehaviorPc &) {
  if (m_GF_SEARCH_OBJ != unknown012) {
    GfGameSearchObj::destroyObj(m_GF_SEARCH_OBJ);
    m_GF_SEARCH_OBJ = unknown012;
  }
  unknown10 = nullptr;
}

void LookAtPlugin::update(GfComBehaviorPc &behavior, const fw::UpdateInfo &info) {
  updateHoldHandles(behavior);
  for (u32 i = 0; i < 5; i++) {
    if (unknown70[i] > 0.0f) {
      unknown70[i] -= info.unknown04;
    }
  }
  if (unknown6c > 0.0f) {
    unknown6c -= info.unknown04;
  }
  if (unknown6c <= 0.0f && changeTarget()) {
    unknown6c = unknown40->unknown10->unknown0c;
  }
  if (unknown40 == nullptr) {
    unknown68 = 0;
  } else {
    GfObj *obj = GfObjUtil::getObj(unknown40->m_GF_OBJ_HANDLE);
    if (obj != nullptr) {
      MsgPcGetLookPoint message;
      if (static_cast<GfObj *>(behavior.unknown08)->sendMessage(obj, message)) {
        unknown10->setTarget(message.unknown10);
      }
    }
  }
}

void LookAtPlugin::updateHoldHandles(GfComBehaviorPc &behavior) {
  GfBdatLookAt *bdat = GfBdatLookAt::get();
  GfObjSetup *setup = GfObjUtil::getObjSetup(static_cast<GfObj *>(behavior.unknown08)->unknownf8);
  for (mm::mtl::Map<GF_OBJ_HANDLE *, TargetInfo>::iterator it = unknown28.begin(); it != unknown28.end(); ++it) {
    it->second.m_searchInfo = nullptr;
    it->second.unknown10 = nullptr;
  }
  if (m_GF_SEARCH_OBJ != unknown012) {
    mm::mtl::FixedList<GfSearchInfo *, 256> *list = GfGameSearchObj::getObj(m_GF_SEARCH_OBJ);
    for (mm::mtl::FixedList<GfSearchInfo *, 256>::iterator it = list->begin(); it != list->end(); ++it) {
      GfSearchInfo *info = *it;
      GF_OBJ_HANDLE *handle = info->m_GF_OBJ_HANDLE;
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj == nullptr || (obj->unknown110 & 2) == 0 || !GfGameVisible::isVisible(handle)) {
        continue;
      }
      GfObjSetup *targetSetup = GfObjUtil::getObjSetup(handle);
      if (targetSetup == nullptr) {
        continue;
      }
      const GfBdatLookAt::unknown001 *look = &bdat->getLookInfo(setup->unknown08, setup->unknown10, targetSetup->unknown08, targetSetup->unknown10);
      if (look->unknown14 == -0x80 || info->unknown20 > look->unknown00 || info->unknown10.y > look->unknown04 || -look->unknown08 > info->unknown10.y) {
        continue;
      }
      mm::mtl::Map<GF_OBJ_HANDLE *, TargetInfo>::iterator found = unknown28.find(handle);
      if (found != unknown28.end()) {
        found->second.m_searchInfo = info;
        found->second.unknown10 = look;
        continue;
      }
      TargetInfo target;
      target.m_GF_OBJ_HANDLE = info->m_GF_OBJ_HANDLE;
      target.m_searchInfo = info;
      target.unknown10 = look;
      target.unknown18 = bdat->getCharaType(targetSetup->unknown08, targetSetup->unknown10);
      target.unknown1c = false;
      unknown28.insert(mm::mtl::MapPair<GF_OBJ_HANDLE *, TargetInfo>((*it)->m_GF_OBJ_HANDLE, target));
    }
  }
  mm::mtl::FixedQueue<GF_OBJ_HANDLE *, 255> lost;
  for (mm::mtl::Map<GF_OBJ_HANDLE *, TargetInfo>::iterator it = unknown28.begin(); it != unknown28.end(); ++it) {
    if (it->second.m_searchInfo == nullptr) {
      lost.push(it->first);
    }
  }
  mm::mtl::FixedQueue<GF_OBJ_HANDLE *, 255>::iterator it = lost.begin();
  mm::mtl::FixedQueue<GF_OBJ_HANDLE *, 255>::iterator end = lost.end();
  // A guarded do loop: a plain for lets clang hoist the unknown40 load it shares with the code after the loop (358 instructions against 354).
  if (it != end) {
    do {
      if (unknown40 != nullptr && unknown40->m_GF_OBJ_HANDLE == *it) {
        unknown6c = 0.0f;
      }
      unknown28.erase(*it);
    } while (++it != end);
  }
  if (unknown40 == nullptr) {
    return;
  }
  mm::mtl::Map<GF_OBJ_HANDLE *, TargetInfo>::iterator current = unknown28.find(unknown40->m_GF_OBJ_HANDLE);
  if (current != unknown28.end()) {
    *unknown40 = current->second;
    unknown68 = unknown40->m_searchInfo->unknown24 >= 0.0f ? 1 : 2;
    return;
  }
  unknown40 = nullptr;
  const unknown002 *param = getParam();
  unknown10->fadeOut(param->unknown10);
}

const unknown002 *LookAtPlugin::getParam() const {
  const fw::ParamList *list = unknown18.operator->();
  return list->unknown0c > 4 ? static_cast<const unknown002 *>(list->unknown10[4].param) : nullptr;
}

bool LookAtPlugin::changeTarget() {
  TargetInfo *target = nullptr;
  for (mm::mtl::Map<GF_OBJ_HANDLE *, TargetInfo>::iterator it = unknown28.begin(); it != unknown28.end(); ++it) {
    TargetInfo &info = it->second;
    if (info.unknown1c) {
      continue;
    }
    if (unknown70[info.unknown18] > 0.0f) {
      continue;
    }
    u32 side = info.m_searchInfo->unknown24 >= 0.0f ? 1 : 2;
    if (unknown68 == side) {
      continue;
    }
    if (target != nullptr && (info.unknown10->unknown14 < target->unknown10->unknown14 || info.m_searchInfo->unknown20 >= target->m_searchInfo->unknown20)) {
      continue;
    }
    target = &info;
  }
  const unknown002 *param = getParam();
  if (target == nullptr) {
    if (unknown40 != nullptr) {
      unknown10->fadeOut(param->unknown10);
    }
    unknown40 = nullptr;
    return false;
  }
  if (unknown10->isEnable()) {
    unknown10->startTargetFade(param->unknown0c);
  }
  if (unknown40 == nullptr) {
    unknown10->fadeIn(param->unknown08);
  }
  target->unknown1c = true;
  if (target->unknown10 != nullptr) {
    unknown70[target->unknown18] = target->unknown10->unknown10;
  }
  unknown48 = *target;
  unknown40 = &unknown48;
  return true;
}

void LookAtPlugin::onActivate() {
  unknown40 = nullptr;
  unknown28.clear();
  unknown68 = 0;
  unknown6c = 0.0f;
  for (u32 i = 0; i < 5; i++) {
    unknown70[i] = 0.0f;
  }
}

void LookAtPlugin::onDeactivate() {
  const unknown002 *param = getParam();
  if (unknown40 != nullptr) {
    unknown10->fadeOut(param->unknown10);
  }
}

bool LookAtPlugin::getTargetTransform(const TargetInfo &info, fw::Transform *transform) const {
  GfObj *obj = GfObjUtil::getObj(info.m_GF_OBJ_HANDLE);
  if (obj != nullptr) {
    GfObjAcc acc(obj);
    const fw::Transform &worldTransform = acc.getWorldTransform();
    transform->unknown00 = worldTransform.unknown00;
    transform->unknown10 = worldTransform.unknown10;
    return true;
  }
  return false;
}

void LookAtPlugin::onReloadBdat() {
  GfBdatLookAt *bdat = GfBdatLookAt::get();
  GfGameSearchObj::GFSEARCH_INFO *info = GfGameSearchObj::getInfo(m_GF_SEARCH_OBJ);
  info->m_searchParam.unknown3c = bdat->getMaxRadius();
  info->m_searchParam.unknown00 |= 1;
  // The game calls getMaxUpper (1.0.0: 0x7100579c70) and getMaxLower (0x7100579c7c), then sets the flag (0x7100579c80), then stores both values (stp s8, s0 at 0x7100579c8c).
  f32 upper = bdat->getMaxUpper();
  f32 lower = bdat->getMaxLower();
  info->m_searchParam.unknown00 |= 2;
  info->m_searchParam.unknown30 = upper;
  info->m_searchParam.unknown34 = lower;
}

// Frame of 0xb0 bytes as in the game (1.0.0: 0x7100579d1c, 158 instructions) only with the GfObjAcc in its own block; the matrix is the affine matrix of the rotation (mm::unknown001) with the
// position set afterwards.
void LookAtPlugin::drawDebug() {
  for (mm::mtl::Map<GF_OBJ_HANDLE *, TargetInfo>::iterator it = unknown28.begin(); it != unknown28.end(); ++it) {
    TargetInfo &info = it->second;
    mm::Col4 color;
    if (&info == unknown40) {
      color = mm::Col4::red;
    } else if (!info.unknown1c) {
      color = mm::Col4::green;
    } else {
      color = mm::Col4::yellow;
    }
    GfObj *obj = GfObjUtil::getObj(info.m_GF_OBJ_HANDLE);
    if (obj != nullptr) {
      const fw::Transform *transform;
      {
        GfObjAcc acc(obj);
        transform = &acc.getWorldTransform();
      }
      mm::Vec3 position = transform->unknown00;
      mm::Mat44 matrix;
      mm::unknown001(matrix, transform->unknown10);
      matrix.setTrans(position);
      fw::debug::drawSphereLine(matrix, 1.0f, color, 12);
    }
  }
  const unknown002 *param = getParam();
  GfGameSearchObj::GFSEARCH_INFO *info = GfGameSearchObj::getInfo(m_GF_SEARCH_OBJ);
  info->m_searchParam.unknown38 = param->unknown00;
}

void LookAtPlugin::drawDebugTarget() {
  if (unknown40 != nullptr && unknown10.get() != nullptr) {
    fw::LookAtIkSolver *solver = unknown10->unknown28.get();
    if (solver != nullptr && solver->isEnable()) {
      solver->drawDebug();
    }
  }
}

} // namespace pc
} // namespace gf

typedef mm::mtl::RedBlackTreeBase<mm::mtl::Map<gf::GF_OBJ_HANDLE *, gf::pc::LookAtPlugin::TargetInfo>::MapTraits<gf::GF_OBJ_HANDLE *, gf::pc::LookAtPlugin::TargetInfo>> unknown101;

template void unknown101::free_node(unknown101::node *, bool);
template unknown101::node *unknown101::insert(const mm::mtl::MapPair<gf::GF_OBJ_HANDLE *, gf::pc::LookAtPlugin::TargetInfo> &);
template void unknown101::rebalance(unknown101::node *);
template void unknown101::erase(unknown101::node *);
template void unknown101::rebalance_after_erase(unknown101::node *);
