#include "framework/effect/effect_lod_manager.h"

#include "eflib/effect_send_param.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_model_object.h"
#include "fw/fw_update_info.h"
#include "ml/attr_transform.h"
#include "ml/scn.h"
#include "ml/threadval.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"
#include "scn/scn_obj_acc.h"

#include <math.h>

namespace fw {

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Three calls in EffectLodManager::update (0x710016a784). Written out, the distance matches only with a single-use local for the node position.
inline f32 calcDistance(const mm::Vec3 &from, const mm::Vec3 &to) {
  mm::Vec3 delta = from - to;
  return sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

} // namespace

EffectLodManager::EffectLodManager() {
  unknown08 = nullptr;
  unknown10 = nullptr;
}

EffectLodManager::~EffectLodManager() { term(); }

void EffectLodManager::term() {
  for (mm::mtl::IntrusiveList<unknown001>::iterator it = unknown18.begin(); it != unknown18.end();) {
    unknown001 *node = &*it;
    EffectManager::get()->remove(node->unknown10);
    it = unknown18.erase(it);
    delete node;
  }
  unknown18.clear();
  unknown08 = nullptr;
  unknown10 = nullptr;
}

void EffectLodManager::update(const UpdateInfo &info) {
  if (unknown10 == nullptr || unknown10->getInterface() == nullptr) {
    return;
  }
  const mm::Vec3 cameraPosition = ml::Scn::get()->getCam(-1)->unknown70.m_front->unknown00.unknown10;
  ml::ScnObjAccSeamEtcPos seam(unknown10->getInterface());
  for (mm::mtl::IntrusiveList<unknown001>::iterator it = unknown18.begin(); it != unknown18.end(); ++it) {
    unknown001 *node = it.get();
    mm::Vec3 position = node->unknown60.unknown004();
    ml::ScnObjAccPartsEtcPos parts = seam.getObj(node->unknowna0);
    bool isVisible = calcDistance(cameraPosition, position) < node->unknowna8;
    f32 alpha = 1.0f;
    if (node->unknownc0) {
      f32 length = calcDistance(cameraPosition, position);
      if (length <= node->unknownac[0]) {
        alpha = 0.0f;
      } else if (node->unknownac[0] < length && length < node->unknownac[1]) {
        alpha = (length - node->unknownac[0]) / (node->unknownac[1] - node->unknownac[0]);
      }
    }
    if (node->unknownc1) {
      f32 length = calcDistance(cameraPosition, position);
      if (length >= node->unknownb4[1]) {
        alpha = 0.0f;
      } else if (node->unknownb4[0] < length && length < node->unknownb4[1]) {
        alpha = 1.0f - (length - node->unknownb4[0]) / (node->unknownb4[1] - node->unknownb4[0]);
      }
    }
    isVisible &= parts.isDisp(node->unknowna4);
    bool isChanged = false;
    if (fabsf(node->unknownc4 - alpha) > 0.000001f || info.unknown08 != unknown30) {
      isChanged = true;
    }
    if (isVisible) {
      if (!node->unknownc2) {
        node->unknown10 = EffectManager::get()->create(node->unknown38, unknown08, true);
        node->unknownc2 = true;
        isChanged = true;
      }
      if (isChanged) {
        effect::SendParam param;
        param.unknown98 = 20.0f;
        param.unknown80 = info.unknown08;
        param.unknown00 = node->unknown60;
        param.unknown60.x = node->unknownbc;
        param.unknown40.a = alpha;
        EffectManager::get()->setParam(node->unknown10, &param);
      }
    } else if (node->unknown10 != 0) {
      EffectManager::get()->remove(node->unknown10);
      node->unknownc2 = false;
      node->unknown10 = 0;
    }
    node->unknownc4 = alpha;
  }
  unknown30 = info.unknown08;
}

} // namespace fw
