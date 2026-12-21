#include "gmk/gmk_battle_lock.h"

#include "eflib/effect_send_param.h"
#include "framework/effect/effect_manager.h"
#include "gf/data/gf_data_util.h"
#include "gf/game/gf_game_manager.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

namespace fw {
enum EF_CATEGORY : int;
} // namespace fw

namespace gmk {

template bool TGmkList<GmkBattleLock, GmkBattleLock::BdatInfo, 1129075778u, 3u, GmkBattleLockGob>::initGmkBdatInfo(GmkBattleLock::BdatInfo &, int &, const AGmkBase &);

GmkBattleLock::GmkBattleLock() : unknownc0(0), unknownc4(0) {}

GmkType GmkBattleLock::getGmkType() const { return GMK_TYPE; }

bool GmkBattleLock::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

void GmkBattleLock::create(const CreateInfo &info) { AGmkBase::create(info); }

void GmkBattleLock::debugDraw() const { isValid(); }

void GmkBattleLock::dispose() {
  disposeEffect(false);
  m_gmkCollision.dispose();
  AGmkBase::dispose();
}

void GmkBattleLock::disposeEffect(bool isFadeOut) {
  if (unknownc0 != 0) {
    if (isFadeOut) {
      int deadFlag = fw::EffectManager::get()->getDeadFlag(unknownc0);
      if (deadFlag == 0) {
        fw::EffectManager::get()->fadeOutDead(unknownc0, 5);
      } else {
        fw::EffectManager::get()->dead(unknownc0);
      }
    } else {
      fw::EffectManager::get()->remove(unknownc0);
    }
    unknownc0 = 0;
  }
}

void GmkBattleLock::createGmkCollision() {
  if (!canCreateGameEntity()) {
    return;
  }
  m_gmkCollision.create(*this, true);
}

void GmkBattleLock::createEffect() {
  if (!canCreateGameEntity()) {
    return;
  }
  disposeEffect(false);
  const unknown001 *data = unknown002();
  switch (m_createBaseInfo.unknown10->unknown0c) {
  case SHAPE_TYPE_UNKNOWN_3:
    unknownc0 = fw::EffectManager::get()->create(data->unknown00 ? "cmn_204_001" : "cmn_204_011", nullptr, true);
    break;
  case SHAPE_TYPE_UNKNOWN_4:
    unknownc0 = fw::EffectManager::get()->create(data->unknown00 ? "cmn_204_000" : "cmn_204_010", nullptr, true);
    break;
  default:
    break;
  }
  if (unknownc0 != 0) {
    fw::EffectManager::get()->setCategory(unknownc0, static_cast<fw::EF_CATEGORY>(1));
    applyEffectParam();
  }
}

void GmkBattleLock::update(f32 deltaTime) {
  debugUpdateMmf();
  if (isValid()) {
    if (unknownc4 > 0) {
      if (m_gmkCollision.unknown58 == nullptr && gf::GfGameManager::isEnableCreateBattleLock()) {
        createGmkCollision();
        createEffect();
      }
    } else if (m_gmkCollision.unknown58 != nullptr && (gf::GfDataUtil::getScenarioFlag() != SCENARIO_FLAG_UNKNOWN_7039 || !gf::GfGameManager::isBattle())) {
      m_gmkCollision.dispose();
      disposeEffect(true);
    }
    if (unknownc0 != 0) {
      bool isDisp = !gf::GfGameManager::isPlayEvent();
      fw::EffectManager::get()->setDisp(unknownc0, isDisp);
    }
  }
}

void GmkBattleLock::applyEffectParam() const {
  if (unknownc0 == 0) {
    return;
  }
  effect::SendParam param;
  switch (m_createBaseInfo.unknown10->unknown0c) {
  case SHAPE_TYPE_UNKNOWN_3:
    param.unknown00.unknown010(m_createBaseInfo.m_xform->unknown20.x, m_createBaseInfo.m_xform->unknown20.y, m_createBaseInfo.m_xform->unknown20.z);
    break;
  case SHAPE_TYPE_UNKNOWN_4:
    param.unknown00.unknown010(m_createBaseInfo.m_xform->unknown20.x, m_createBaseInfo.m_xform->unknown20.y, m_createBaseInfo.m_xform->unknown20.x);
    break;
  case SHAPE_TYPE_UNKNOWN_0:
  case SHAPE_TYPE_UNKNOWN_1:
  case SHAPE_TYPE_UNKNOWN_2:
    param.unknown00.unknown010(mm::Vec3::unit.x, mm::Vec3::unit.y, mm::Vec3::unit.z);
    break;
  default:
    break;
  }
  mm::Mat44 rotation;
  rotation.unknown011(m_createBaseInfo.m_xform->unknown10);
  param.unknown00 = param.unknown00 * rotation;
  mm::Vec3 position = m_createBaseInfo.m_xform->unknown00;
  param.unknown00.rows[3][0] += position.x;
  param.unknown00.rows[3][1] += position.y;
  param.unknown00.rows[3][2] += position.z;
  fw::EffectManager::get()->setParam(unknownc0, &param);
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkBattleLock::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkBattleLock::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkBattleLock::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkBattleLock>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkBattleLock>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkBattleLock>::resize(size_t);
