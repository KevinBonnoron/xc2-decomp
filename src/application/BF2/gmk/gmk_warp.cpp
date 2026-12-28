#include "gmk/gmk_warp.h"
#include "bdat.h"
#include "eflib/effect_send_param.h"
#include "framework/debug/debug_draw.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_coli_check.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/rtti.h"

namespace fw {
enum EF_CATEGORY : int;
} // namespace fw

namespace gmk {

template bool TGmkList<GmkWarp, GmkWarp::BdatInfo, 1347567959u, 1u, GmkWarpGobCustom>::initGmkBdatInfo(GmkWarp::BdatInfo &, int &, const AGmkBase &);

constexpr int WILDCARD_UNKNOWN_1_3 = 1;                                          // Inferred role: wildcard warp icon dist row; original name unknown.
constexpr u32 WARP_ICON_FADE_OUT_UNKNOWN_5 = 5;                                  // Inferred role: warp icon fade out frame; original name unknown.
const fw::EF_CATEGORY EF_CATEGORY_UNKNOWN_1_2 = static_cast<fw::EF_CATEGORY>(1); // Inferred role: warp icon effect category; original name unknown.

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether one warp point has to be popped or depopped. Its user is GmkWarp::update (0x7100613f64, 392 instructions); written out there it is 389 without a match.
void checkPointCond(gf::GF_OBJ_HANDLE *handle, const GmkWarp::BdatInfo &info, const mm::Vec3 &position, bool &isPop, bool &isDepop) {
  isPop = false;
  isDepop = false;
  if (handle == gf::unknown020) {
    isPop = info.isPopCondMatched(position);
  } else if (info.isDepopCondMatched(position)) {
    isDepop = true;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: places a game object setup. Its user is GmkWarp::update (0x7100613f64): with the two assignments written there the rotation is loaded after the position
// stores (392 instructions, no match), while the game loads it before them.
void setSetupTransform(gf::GfObjSetup *setup, const mm::Vec3 &position, const mm::Vec3 &rotation) {
  setup->unknown20 = position;
  setup->unknown30 = rotation;
}

} // namespace

void GmkWarp::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  unknown00 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
  m_bootedGmkCond = BootedGmkCond(bdat, id, nullptr);
  unknown02 = bdat.getValCheck("nameRadius", id, BDAT_TYPE_UNKNOWN_2);
  u8 *mapList = gf::GfDataBdat::getFP(gf::BDAT_FLD_MAPLIST);
  if (mapList != nullptr) {
    int map = gf::GfGameManager::getMapID();
    if (map >= Bdat::getIdTop(mapList) && Bdat::getIdTop(mapList) + Bdat::getIdCount(mapList) > map) {
      u8 displayRadius = Bdat::getValCheck(mapList, "ene_disp_r", map, BDAT_TYPE_UNKNOWN_1);
      u8 displayHeight = Bdat::getValCheck(mapList, "ene_disp_h", map, BDAT_TYPE_UNKNOWN_1);
      unknown08.set(displayRadius, displayHeight);
      u8 releaseRadius = Bdat::getValCheck(mapList, "ene_release_r", map, BDAT_TYPE_UNKNOWN_1);
      u8 releaseHeight = Bdat::getValCheck(mapList, "ene_release_h", map, BDAT_TYPE_UNKNOWN_1);
      unknown10.set(displayRadius + releaseRadius, displayHeight + releaseHeight);
    }
  }
}

bool GmkWarp::BdatInfo::isPopCondMatched(const mm::Vec3 &position) const {
  if (!isPopCondCommonMatched()) {
    return false;
  }
  return unknown08.isMatch(position);
}

bool GmkWarp::BdatInfo::isPopCondCommonMatched() const {
  if (unknown00 != 0 && !gf::GfGameCond::isGameCond(unknown00)) {
    return false;
  }
  if (m_bootedGmkCond.isEnable() && !m_bootedGmkCond.isMatch()) {
    return false;
  }
  return true;
}

bool GmkWarp::BdatInfo::isDepopCondMatched(const mm::Vec3 &position) const {
  if (!isPopCondCommonMatched()) {
    return true;
  }
  return !unknown10.isMatch(position);
}

void GmkWarp::BdatInfo::debugDraw(const AGmkBase &gmk) const {}

GmkWarp::GmkWarp() : _48(), m_distCond(), unknown6c(false), unknown6d(true) {
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    unknown50[i] = gf::unknown020;
  }
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    unknown60[i] = 0;
  }
}

void GmkWarp::create(const CreateInfo &info) {
  AGmkBase::create(info);
  f32 iconDistance = unknown921(WILDCARD_UNKNOWN_1_3);
  m_distCond.unknown00 = iconDistance * iconDistance;
}

void GmkWarp::dispose() {
  clearIcons();
  clearGobInsts();
  AGmkBase::dispose();
}

void GmkWarp::clearIcons() {
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    disposeIcon(i, false);
  }
}

void GmkWarp::clearGobInsts() {
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown50[i] != gf::unknown020) {
      unknown098(unknown50[i]);
    }
  }
}

// The two point blocks are written out: in a loop over POINT_UNKNOWN_2 the creation is not unrolled (320 instructions against 392) and the condition check is 397.
void GmkWarp::update(f32 deltaTime) {
  AGmkBase::update(deltaTime);
  if (!isValid()) {
    return;
  }
  if (!isInterestPosExist()) {
    return;
  }
  const unknown004 *points = unknown005();
  const BdatInfo *info = unknown002();
  CBdatWrapper bdat = AGmkBase::unknown004();
  int id = m_createInfo.unknown18;
  bool isDepop[POINT_UNKNOWN_2];
  bool isPop[POINT_UNKNOWN_2];
  checkPointCond(unknown50[0], *info, points->unknown00, isPop[0], isDepop[0]);
  checkPointCond(unknown50[1], *info, points->unknown10, isPop[1], isDepop[1]);
  if (isPop[0] || isPop[1]) {
    if (canCreateGameEntity()) {
      gf::GF_OBJ_HANDLE *handle = gf::GfObjFactory::createGmkCollection(bdat, id);
      bindToGameObj(handle);
      gmk::unknown002(handle, true);
      setEventDisp(handle, debugIsDispGmkType(getGmkType()));
      setSetupTransform(mm::mtl::dynamicCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(handle)->unknown30), points->unknown00, mm::Vec3(0.0f, points->unknown0c, 0.0f));
      unknown50[0] = handle;
    }
    if (canCreateGameEntity()) {
      gf::GF_OBJ_HANDLE *handle = gf::GfObjFactory::createGmkCollection(bdat, id);
      bindToGameObj(handle);
      gmk::unknown002(handle, true);
      setEventDisp(handle, debugIsDispGmkType(getGmkType()));
      setSetupTransform(mm::mtl::dynamicCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(handle)->unknown30), points->unknown10, mm::Vec3(0.0f, points->unknown1c, 0.0f));
      unknown50[1] = handle;
    }
  } else if (isDepop[0] && isDepop[1]) {
    for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
      gf::GF_OBJ_HANDLE *handle = unknown50[i];
      if (handle != gf::unknown020) {
        unbindToGameObj(handle);
        disposeGobInst(handle, 1.0f);
        unknown50[i] = gf::unknown020;
      }
    }
  }
  if (!unknown6c) {
    if (m_distCond.unknown001(points->unknown00) || m_distCond.unknown001(points->unknown10)) {
      for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
        if (unknown60[i] == 0) {
          createIcon(i);
        }
      }
    } else {
      for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
        disposeIcon(i, true);
      }
    }
  }
}

void GmkWarp::debugDraw() const {
  if (!isValid()) {
    return;
  }
  const unknown004 *points = unknown005();
  mm::Vec3 offset(0.0f, 0.05f, 0.0f);
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    // With the rotation written into `end` the start is computed before sinf and cosf (129 instructions, no match).
    mm::Vec3 direction = unknown017(mm::Vec3::unitZ, i == 0 ? points->unknown0c : points->unknown1c);
    const mm::Vec3 &point = i == 0 ? points->unknown00 : points->unknown10;
    mm::Vec3 start = point + offset;
    mm::Vec3 end = direction + point + offset;
    mm::Col4 color;
    color.r = mm::Col3::green.r;
    color.g = mm::Col3::green.g;
    color.b = mm::Col3::green.b;
    color.a = 1.0f;
    fw::debug::drawArrow(start, end, color);
  }
}

void GmkWarp::createIcon(u32 index) {
  if (!canCreateGameEntity()) {
    return;
  }
  disposeIcon(index, false);
  void *data = fw::EffectManager::get()->search("cmn_100_100", nullptr);
  if (data == nullptr) {
    return;
  }
  unknown60[index] = fw::EffectManager::get()->create(data, true);
  if (unknown60[index] == 0) {
    return;
  }
  fw::EffectManager::get()->setCategory(unknown60[index], EF_CATEGORY_UNKNOWN_1_2);
  validateIconPos();
}

void GmkWarp::disposeIcon(u32 index, bool isFadeOut) {
  if (unknown60[index] == 0) {
    return;
  }
  if (isFadeOut) {
    fw::EffectManager::get()->fadeOutDead(unknown60[index], WARP_ICON_FADE_OUT_UNKNOWN_5);
  } else {
    fw::EffectManager::get()->remove(unknown60[index]);
  }
  unknown60[index] = 0;
}

void GmkWarp::validateDisp() const {
  bool isDisp = unknown6d && debugIsDispGmkType(getGmkType());
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown50[i] != gf::unknown020) {
      setEventDisp(unknown50[i], isDisp);
    }
  }
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown60[i] != 0) {
      fw::EffectManager::get()->setDisp(unknown60[i], isDisp);
    }
  }
}

void GmkWarp::debugUpdateMmf() {}

void GmkWarp::reqDeadIcon() {
  if (unknown6c) {
    return;
  }
  unknown6c = true;
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown60[i] != 0) {
      fw::EffectManager::get()->dead(unknown60[i]);
      unknown60[i] = 0;
    }
  }
}

void GmkWarp::reqRecreateIcon() {
  if (!unknown6c) {
    return;
  }
  unknown6c = false;
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown60[i] == 0) {
      createIcon(i);
    }
  }
}

void GmkWarp::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  AGmkBase::onGobEvent(event, handle);
  if (event != gf::IGfObjListener::OBJEVT_UNKNOWN_3) {
    return;
  }
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown50[i] == handle) {
      unknown50[i] = gf::unknown020;
      break;
    }
  }
}

void GmkWarp::validateIconPos() {
  fw::ColiCheckConfig config;
  config.unknown14 = true;
  config.unknown10 = 1;
  config.unknown04 = 0x80000021;
  config.unknown00 = 9;
  for (u32 i = 0; i < POINT_UNKNOWN_2; i++) {
    if (unknown60[i] != 0) {
      effect::SendParam param;
      const unknown004 *points = unknown005();
      param.unknown00.setRotY(i == 0 ? points->unknown0c : points->unknown1c);
      mm::Vec3 position;
      mm::Vec3 start = i == 0 ? points->unknown00 : points->unknown10;
      start.y += 3.0f;
      if (!getYSnapPos(position, start, 6.0f, config)) {
        position = mm::Vec3(start.x, start.y - 3.0f, start.z);
      }
      param.unknown00.unknown025(position);
      param.unknowna3 = unknown6d && debugIsDispGmkType(getGmkType());
      fw::EffectManager::get()->setParam(unknown60[i], &param);
    }
  }
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkWarp::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkWarp>::expand(size_t, size_t);

template void mm::mtl::Vector<gmk::GmkWarp::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkWarp::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkWarp>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkWarp>::resize(size_t);
