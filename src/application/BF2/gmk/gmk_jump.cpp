#include "gmk/gmk_jump.h"

#include "framework/debug/debug_draw.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"

#include "bdat.h"
#include "eflib/effect_send_param.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_coli_check.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "mm_mtl/rtti.h"

namespace fw {
enum EF_CATEGORY : int;
} // namespace fw

namespace gmk {

template bool TGmkList<GmkJump, GmkJump::BdatInfo, 1347245386u, 3u, GmkJumpGobCustom>::initGmkBdatInfo(GmkJump::BdatInfo &, int &, const AGmkBase &);

constexpr int WILDCARD_UNKNOWN_1_2 = 1;                                        // Inferred role: wildcard jump icon dist row; original name unknown.
constexpr int WILDCARD_UNKNOWN_37_2 = 37;                                      // Inferred role: wildcard jump icon height row; original name unknown.
constexpr u32 ICON_FADE_OUT_UNKNOWN_5 = 5;                                     // Inferred role: icon fade out frame; original name unknown.
const fw::EF_CATEGORY EF_CATEGORY_UNKNOWN_1 = static_cast<fw::EF_CATEGORY>(1); // Inferred role: icon effect category; original name unknown.

void GmkJump::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  unknown00 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
  unknown02 = bdat.getValCheck("jumpType", id, BDAT_TYPE_UNKNOWN_1);
  unknown04 = bdat.getValCheck("nameRadius", id, BDAT_TYPE_UNKNOWN_2);
}

bool GmkJump::BdatInfo::isPopCondMatched() const {
  if (unknown00 != 0 && !gf::GfGameCond::isGameCond(unknown00)) {
    return false;
  }
  return true;
}

void GmkJump::BdatInfo::debugDraw(const AGmkBase &gmk) const {}

GmkJump::GmkJump() : _48(), unknown50(false), unknown58(gf::unknown020), unknown60(), unknown68(), m_distCond(), unknown78(false), unknown79(true) {}

void GmkJump::create(const CreateInfo &info) {
  AGmkBase::create(info);
  u8 *mapList = gf::GfDataBdat::getFP(gf::BDAT_FLD_MAPLIST);
  if (mapList != nullptr) {
    int map = gf::GfGameManager::getMapID();
    if (map >= Bdat::getIdTop(mapList) && Bdat::getIdTop(mapList) + Bdat::getIdCount(mapList) > map) {
      u8 displayRadius = Bdat::getValCheck(mapList, "ene_disp_r", map, BDAT_TYPE_UNKNOWN_1);
      u8 displayHeight = Bdat::getValCheck(mapList, "ene_disp_h", map, BDAT_TYPE_UNKNOWN_1);
      unknown60.set(displayRadius, displayHeight);
      u8 releaseRadius = Bdat::getValCheck(mapList, "ene_release_r", map, BDAT_TYPE_UNKNOWN_1);
      u8 releaseHeight = Bdat::getValCheck(mapList, "ene_release_h", map, BDAT_TYPE_UNKNOWN_1);
      unknown68.set(displayRadius + releaseRadius, displayHeight + releaseHeight);
      f32 iconDistance = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_WILDCARD_DATA), 0, WILDCARD_UNKNOWN_1_2, BDAT_TYPE_UNKNOWN_8).valueF32;
      m_distCond.unknown00 = iconDistance * iconDistance;
      return;
    }
  }
  dispose();
}

void GmkJump::dispose() {
  disposeIcon(false);
  disposeGobInst(false);
  AGmkBase::dispose();
}

void GmkJump::disposeIcon(bool isFadeOut) {
  if (unknown70 == 0) {
    return;
  }
  if (isFadeOut) {
    fw::EffectManager::get()->fadeOutDead(unknown70, ICON_FADE_OUT_UNKNOWN_5);
  } else {
    fw::EffectManager::get()->remove(unknown70);
  }
  unknown70 = 0;
}

void GmkJump::disposeGobInst(bool isFadeOut) {
  if (unknown58 == gf::unknown020) {
    return;
  }
  if (isFadeOut) {
    gmk::disposeGobInst(unknown58, 1.0f);
  } else {
    unbindToGameObj(unknown58);
    gf::GfObjUtil::destroy(unknown58);
    unknown58 = gf::unknown020;
  }
}

void GmkJump::createGobInst() {
  if (!canCreateGameEntity()) {
    return;
  }
  disposeGobInst(false);
  CBdatWrapper bdat = unknown004();
  unknown58 = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.unknown18);
  bindToGameObj(unknown58);
  unknown002(unknown58, true);
  setEventDisp(unknown58, debugIsDispGmkType(getGmkType()));
  gf::GfObjSetupGimmick *setup = mm::mtl::dynamicCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(unknown58)->unknown30);
  setup->unknown20 = getData()->position;
}

void GmkJump::update(f32 deltaTime) {
  AGmkBase::update(deltaTime);
  if (!isValid()) {
    return;
  }
  unknown50 = getBdatInfo()->isPopCondMatched();
  if (!isInterestPosExist()) {
    return;
  }
  if (canPopGobInst()) {
    createGobInst();
  } else if (canDepopGobInst()) {
    disposeGobInst(true);
  }
  if (unknown78) {
    return;
  }
  if (unknown50 && DistCond::isMatch(m_distCond.unknown00, getData()->position)) {
    if (unknown70 == 0) {
      createIcon();
    }
  } else {
    disposeIcon(true);
  }
}

bool GmkJump::canPopGobInst() const {
  if (unknown58 != gf::unknown020 || !unknown50) {
    return false;
  }
  const mm::Vec3 &position = getData()->position;
  return unknown60.isMatch(position);
}

bool GmkJump::canDepopGobInst() const {
  if (unknown58 == gf::unknown020) {
    return false;
  }
  if (!unknown50) {
    return true;
  }
  const mm::Vec3 &position = getData()->position;
  return !unknown68.isMatch(position);
}

void GmkJump::createIcon() {
  if (!canCreateGameEntity()) {
    return;
  }
  disposeIcon(false);
  const char *name;
  switch (getBdatInfo()->unknown02) {
  case 0:
    name = "cmn_100_103";
    break;
  case 1:
    name = "cmn_100_106";
    break;
  default:
    name = "cmn_100_103";
    break;
  }
  void *data = fw::EffectManager::get()->search(name, nullptr);
  if (data == nullptr) {
    return;
  }
  unknown70 = fw::EffectManager::get()->create(data, true);
  if (unknown70 == 0) {
    return;
  }
  fw::EffectManager::get()->setCategory(unknown70, EF_CATEGORY_UNKNOWN_1);
  validateIconPos();
}

void GmkJump::debugUpdateMmf() {}

void GmkJump::validateIconPos() {
  if (unknown70 == 0) {
    return;
  }
  fw::ColiCheckConfig config;
  effect::SendParam param;
  const unknown001 *point = unknown016();
  mm::Vec3 position;
  f32 rotation;
  if (getBdatInfo()->unknown02 == 1) {
    mm::Vec3 start = *point;
    start.y += 3.0f;
    config.unknown08 = 0.0f;
    config.unknown0c = 0.0f;
    config.unknown14 = true;
    config.unknown15 = false;
    config.unknown10 = 2;
    config.unknown04 = 0x80000020;
    config.unknown00 = 9;
    if (!getYSnapPos(position, start, 6.0f, config)) {
      position = *point;
    }
    rotation = 0.0f;
  } else {
    position.x = point->x;
    position.z = point->z;
    position.y = point->y + Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_WILDCARD_DATA), 0, WILDCARD_UNKNOWN_37_2, BDAT_TYPE_UNKNOWN_8).valueF32;
    rotation = point->unknown0c;
  }
  param.unknown00.setRotY(rotation);
  param.unknown00.rows[3][0] += position.x;
  param.unknown00.rows[3][1] += position.y;
  param.unknown00.rows[3][2] += position.z;
  param.unknowna3 = unknown79 && debugIsDispGmkType(getGmkType());
  fw::EffectManager::get()->setParam(unknown70, &param);
}

void GmkJump::reqDeadIcon() {
  if (unknown78) {
    return;
  }
  unknown78 = true;
  if (unknown70 != 0) {
    fw::EffectManager::get()->dead(unknown70);
    unknown70 = 0;
  }
}

void GmkJump::reqRecreateIcon() {
  if (!unknown78) {
    return;
  }
  unknown78 = false;
  if (unknown70 == 0) {
    createIcon();
  }
}

void GmkJump::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  AGmkBase::onGobEvent(event, handle);
  if (event == gf::IGfObjListener::OBJEVT_UNKNOWN_3) {
    disposeGobInst(false);
  }
}

void GmkJump::validateDisp() const {
  bool isDisp = unknown79 && debugIsDispGmkType(getGmkType());
  gf::GfObjAcc acc(unknown58);
  if (acc.isValid()) {
    acc.setDisp(gf::OBJDISP_UNKNOWN_3, isDisp);
  }
  if (unknown70 != 0) {
    fw::EffectManager::get()->setDisp(unknown70, isDisp);
  }
}

void GmkJump::debugDraw() const {
  if (!isValid()) {
    return;
  }
  const unknown001 *points = unknown016();
  mm::Col4 color;
  if (!unknown50) {
    color = mm::Col4::gray;
  } else {
    color = mm::Col4(mm::Col3::yellow.r, mm::Col3::yellow.g, mm::Col3::yellow.b, 1.0f);
  }
  for (u32 i = 0; i < 2; i++) {
    mm::Vec3 end = unknown017(mm::Vec3::unitZ, points[i].unknown0c) + points[i];
    fw::debug::drawArrow(points[i], end, color);
  }
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkJump::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkJump>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkJump>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkJump>::resize(size_t);

template void mm::mtl::Vector<gmk::GmkJump::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkJump::BdatInfo>::resize(size_t);
