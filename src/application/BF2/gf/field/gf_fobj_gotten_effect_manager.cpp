#include "gf/field/gf_fobj_gotten_effect_manager.h"

#include "eflib/effect_send_param.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_transform.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_acc.h"
#include "mm_math/mm_mat44.h"

namespace fw {
enum EF_CATEGORY : int;
} // namespace fw

namespace gf {

GfFobjGottenEffectManager::GfFobjGottenEffectManager(const CreateInfo *info) : unknown00(0) {
  if (info != nullptr) {
    create(*info);
  }
}

void GfFobjGottenEffectManager::create(const CreateInfo &info) {
  dispose();
  unknown00 = info.unknown00;
  createResHandles();
  unknown20.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknown20.reserve(info.unknown00, 16);
}

void GfFobjGottenEffectManager::dispose() {
  if (unknown20.size() != 0) {
    for (EffectInfo &effect : unknown20) {
      fw::EffectManager::get()->kill(effect.unknown40);
    }
    unknown20.destroy();
  }
  unknown00 = 0;
}

void GfFobjGottenEffectManager::update(f32 deltaTime) {
  if (unknown00 == 0) {
    return;
  }

  for (EffectInfo *it = unknown20.begin(); it != unknown20.end(); ++it) {
    it->unknown50 += deltaTime;
    mm::Mat44 matrix;
    mm::Vec3 target;
    if (it->unknown50 > 0.8f || !getTargetPos(target, it->m_GF_OBJ_HANDLE)) {
      fw::EffectManager::get()->dead(it->unknown40);
      it = unknown20.erase(it);
      // The game subtracts 0x60 at 0x71002f67ec, even for the first element, before the loop increment.
      --it;
    } else {
      f32 rate = it->unknown50 * 1.25f;
      mm::Vec3 delta = target - it->unknown30;
      it->unknown20 += delta;
      it->unknown30 += delta;
      mm::Vec3 q0 = it->unknown00 + (it->unknown10 - it->unknown00) * rate;
      mm::Vec3 q1 = it->unknown10 + (it->unknown20 - it->unknown10) * rate;
      mm::Vec3 q2 = it->unknown20 + (it->unknown30 - it->unknown20) * rate;
      mm::Vec3 r0 = q0 + (q1 - q0) * rate;
      mm::Vec3 r1 = q1 + (q2 - q1) * rate;
      matrix.unknown007(r0 + (r1 - r0) * rate);
      fw::EffectManager::get()->setMatrix(it->unknown40, matrix);
    }
  }
}

void GfFobjGottenEffectManager::createEffect(const CreateEffectInfo &info) {
  if (unknown20.size() == unknown20.capacity()) {
    return;
  }
  void *effect = unknown08[info.unknown18];
  if (effect == nullptr) {
    return;
  }
  mm::Vec3 target;
  if (!getTargetPos(target, info.m_GF_OBJ_HANDLE)) {
    return;
  }
  mm::Vec3 direction = target - info.unknown00;
  if (!direction.unknown003()) {
    direction.unknown001();
  }
  EffectInfo effectInfo;
  effectInfo.unknown50 = 0.0f;
  mm::Vec3 firstControl = (mm::Vec3::unitY - direction) * 3.0f + info.unknown00;
  mm::Vec3 secondControl = target + (direction + mm::Vec3::unitY) * 3.0f;
  effectInfo.unknown00 = info.unknown00;
  effectInfo.unknown30 = target;
  effectInfo.unknown10 = firstControl;
  effectInfo.unknown20 = secondControl;
  effectInfo.unknown40 = fw::EffectManager::get()->create(effect, true);
  effectInfo.m_GF_OBJ_HANDLE = info.m_GF_OBJ_HANDLE;
  unknown20.push_back(effectInfo);
  fw::EffectManager::get()->setCategory(effectInfo.unknown40, static_cast<fw::EF_CATEGORY>(1));
  effect::SendParam param;
  param.unknown00.unknown007(info.unknown00);
  fw::EffectManager::get()->setParam(effectInfo.unknown40, &param);
}

void GfFobjGottenEffectManager::createResHandles() {
  unknown08[0] = fw::EffectManager::get()->search("cmn_200_030", nullptr);
  unknown08[1] = fw::EffectManager::get()->search("cmn_200_031", nullptr);
  unknown08[2] = fw::EffectManager::get()->search("cmn_200_032", nullptr);
}

bool GfFobjGottenEffectManager::getTargetPos(mm::Vec3 &position, GF_OBJ_HANDLE *handle) const {
  GfObjAcc acc(handle);
  if (acc.isValidTransform()) {
    position = acc.getWorldTransform().unknown00;
    position.y += 1.0f;
    return true;
  }
  return false;
}

} // namespace gf

template void mm::mtl::Vector<gf::GfFobjGottenEffectManager::EffectInfo>::push_back(const gf::GfFobjGottenEffectManager::EffectInfo &);
template gf::GfFobjGottenEffectManager::EffectInfo *mm::mtl::Vector<gf::GfFobjGottenEffectManager::EffectInfo>::erase(gf::GfFobjGottenEffectManager::EffectInfo *);
template void mm::mtl::Vector<gf::GfFobjGottenEffectManager::EffectInfo>::expand(size_t, size_t);
