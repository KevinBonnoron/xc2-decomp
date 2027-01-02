#include "gmk/gmk_map_gimmick.h"

#include "bdat.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_coli_check.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_game_flag.h"
#include "gf/field/gf_field_lod.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "gmk/gmk_manager.h"
#include "gmk/gmk_map_obj.h"
#include "gmk/gmk_set.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"
#include "scn/scn_obj_acc.h"

namespace gmk {

template bool TGmkList<GmkMapGimmick, GmkMapGimmick::BdatInfo, 1196441933u, 2u, GmkMapGimmickGob>::initGmkBdatInfo(GmkMapGimmick::BdatInfo &, int &, const AGmkBase &);

void GmkMapGimmick::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  u16 popTime = bdat.getValCheck("popTime", id, BDAT_TYPE_UNKNOWN_3);
  m_timeCond.unknown08 = popTime;
  m_weatherCond.unknown08 = bdat.getValCheck("popWeather", id, BDAT_TYPE_UNKNOWN_1);
  m_bootedGmkCond = BootedGmkCond(bdat, id, nullptr);
  unknown00 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
  unknown02 = bdat.getValCheck("nameRadius", id, BDAT_TYPE_UNKNOWN_2);
  unknown04 = bdat.getValCheck("mapobjID", id, BDAT_TYPE_UNKNOWN_2);
  unknown06 = Bdat::getFlagVal(bdat.unknown00, "flag", id, "MSG_ray") != 0;
}

bool GmkMapGimmick::BdatInfo::isPopCondMatched() const {
  if (m_timeCond.isEnable() && !m_timeCond.isMatch()) {
    return false;
  }
  if (m_weatherCond.isEnable() && !m_weatherCond.isMatch()) {
    return false;
  }
  if (m_bootedGmkCond.isEnable() && !m_bootedGmkCond.isMatch()) {
    return false;
  }
  if (unknown00 != 0 && !gf::GfGameCond::isGameCond(unknown00)) {
    return false;
  }
  return true;
}

void GmkMapGimmick::BdatInfo::debugDraw(const AGmkBase &gmk) const {}

GmkMapGimmick::GmkMapGimmick() : unknown48(0.0f), unknown50(nullptr), unknown60(gf::unknown020), unknown68(true), unknowna8(false), unknowna9(false) {}

void GmkMapGimmick::update(f32 deltaTime) {
  AGmkBase::update(deltaTime);
  if (isValid() && unknown50) {
    (this->*unknown50)(deltaTime);
  }
}

void GmkMapGimmick::onPlayerAccessed(gf::GF_OBJ_HANDLE *handle) {}

GmkType GmkMapGimmick::getGmkType() const { return GMK_TYPE; }

void GmkMapGimmick::dispose() {
  unknown50 = nullptr;
  disposeGobInst();
  AGmkBase::dispose();
}

void GmkMapGimmick::createGobInst() {
  if (!canCreateGameEntity()) {
    return;
  }
  disposeGobInst();
  CBdatWrapper bdat = {getBindedBdatFp()};
  unknown60 = gf::GfObjFactory::createGmkMapGimmick(bdat, m_createInfo.unknown18);
  gf::GfObjSetupGimmick *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupGimmick>(unknown60);
  unknown003(setup, m_createBaseInfo.m_xform);
  unknown002(unknown60, !unknowna8);
  if (getBdatInfo()->unknown06) {
    setup->unknown6c |= 8;
  }
  bindToGameObj(unknown60);
  if (unknowna8) {
    gf::GfPlayFactory::createMapGimmick(unknown60);
  }
}

void GmkMapGimmick::disposeGobInst() {
  if (unknown60 != gf::unknown020) {
    unknown098(unknown60);
  }
}

// Inferred role: value of the BDAT column G%d_LOD_switchtype, which gives the prefix; original name unknown. An integer variable instead of this type gives 183 instructions against the game's 198.
enum class unknown901 : u8 { LOD_SWITCHTYPE_UNKNOWN_1 = 1, LOD_SWITCHTYPE_UNKNOWN_2, LOD_SWITCHTYPE_UNKNOWN_3 };

void GmkMapGimmick::validateLodState() const {
  gf::GfFieldLod *lod = gf::GfFieldLod::get();
  if (lod == nullptr || !lod->unknown80c) {
    return;
  }
  u8 *bdat = getBindedBdatFp();
  int id = m_createInfo.unknown18;
  mm::mtl::FixStr<32> name;
  for (int i = 0; i < 5; i++) {
    name.format("G%d_LODmodel", i);
    u16 lodId = Bdat::getValCheck(bdat, name.c_str(), id, BDAT_TYPE_UNKNOWN_2);
    if (lodId == 0) {
      continue;
    }
    name.format("G%d_LODanime_play", i);
    u8 play = Bdat::getValCheck(bdat, name.c_str(), id, BDAT_TYPE_UNKNOWN_1);
    bool isReverse = false;
    u32 switchId = 0;
    switch (play) {
    case 0: {
      bool isDisp = isNotSolved();
      gf::GfFieldLod::get()->setFade(lodId, isDisp, true);
      continue;
    }
    case 2:
      isReverse = true;
      break;
    case 4:
      switchId = 1;
      break;
    case 5:
      switchId = 2;
      break;
    case 6:
      switchId = 3;
      break;
    }
    if (switchId != 0) {
      name.format("G%d_LOD_switchtype", i);
      unknown901 type = static_cast<unknown901>(Bdat::getValCheck(bdat, name.c_str(), id, BDAT_TYPE_UNKNOWN_1));
      if (type < unknown901::LOD_SWITCHTYPE_UNKNOWN_1 || type > unknown901::LOD_SWITCHTYPE_UNKNOWN_3) {
        type = unknown901::LOD_SWITCHTYPE_UNKNOWN_1;
      }
      u32 value = isNotSolved() ? static_cast<u32>(type) : switchId;
      gf::GfFieldLod::get()->setLodSwitchId(lodId, value);
    } else {
      bool isPlayed = gf::GfFieldLod::get()->setAnimReverse(lodId, isReverse ? !isNotSolved() : isNotSolved(), true);
      bool isSolved = !isNotSolved();
      if (isPlayed) {
        if (isSolved) {
          const gf::GfFieldLod::BdatInfo *info = gf::GfFieldLod::get()->findBdatInfo(lodId);
          if (info != nullptr) {
            if (info->unknown04 > 0.0f) {
              gf::GfFieldLod::get()->setFade(lodId, true, true);
            } else if (info->unknown08 > 0.0f) {
              gf::GfFieldLod::get()->setFade(lodId, false, true);
            }
          }
        }
      } else if (isSolved) {
        validateEffectWithoutLodControl(lodId, true);
      }
    }
  }
}

bool GmkMapGimmick::validateEffectWithoutLodControl(int lodId, bool isDisp) const {
  const GmkSet *set = m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet;
  if (set != nullptr && set->m_createInfo.unknown24) {
    return false;
  }
  m_fieldLodEffect.createAsset(lodId);
  if (!m_fieldLodEffect.unknown2a) {
    return false;
  }
  if (m_fieldLodEffect.getAsset(gf::FIELD_LOD_STATE_UNKNOWN_0) == nullptr) {
    return false;
  }
  if (isDisp) {
    // Ruling 1 (2026-11-13): the local places the second getAsset call (0x710060eb18) before the manager is fetched (0x710060eb1c);
    // the nested form isLoop(getAsset(...)) compiles to 88 instructions against the game's 87.
    void *asset = m_fieldLodEffect.getAsset(gf::FIELD_LOD_STATE_UNKNOWN_0);
    if (!fw::EffectManager::get()->isLoop(asset)) {
      return false;
    }
  }
  gf::GfFieldLod *lod = gf::GfFieldLod::get();
  if (lod->m_fieldLodColiAnim.m_createInfo.unknown00 != nullptr && lod->m_fieldLodColiAnim.m_createInfo.m_fieldLod != nullptr) {
    u16 partsId = lod->unknown08[lodId - lod->unknown808];
    ml::ScnObjAccSeamPos seamPos(lod->m_fieldLodColiAnim.m_createInfo.unknown00);
    int max = seamPos.getMax();
    for (int i = 0; i < max; i++) {
      ml::ScnObjAccPartsPos partsPos = seamPos.getObj(i);
      if (partsId == partsPos.getID() && m_fieldLodEffect.unknown2c == 0) {
        m_fieldLodEffect.createInst(gf::FIELD_LOD_STATE_UNKNOWN_0, partsPos, false);
      }
    }
  }
  return true;
}

void GmkMapGimmick::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  AGmkBase::onGobEvent(event, handle);
  if (event == gf::IGfObjListener::OBJEVT_UNKNOWN_3) {
    unknown60 = gf::unknown020;
  }
}

void GmkMapGimmick::debugDraw() const {
  if (!isValid()) {
    return;
  }
  GameFlagCond cond(1, getGameFlagId());
  cond.isMatch(0);
}

int GmkMapGimmick::getGameFlagId() const { return m_createInfo.unknown18 + 0xab66; }
bool GmkMapGimmick::isNotSolved() const {
  GameFlagCond cond(1, getGameFlagId());
  return cond.isMatch(0);
}

void GmkMapGimmick::setSolved() const { gf::GfGameFlag::setLocal(1, getGameFlagId(), 1); }

void GmkMapGimmick::create(const CreateInfo &info) {
  AGmkBase::create(info);
  if (isValid()) {
    f32 radius = static_cast<f32>(getBdatInfo()->unknown02);
    unknown48 = (radius + 10.0f) * (radius + 10.0f);
    unknown50 = &GmkMapGimmick::seqInit;
  }
}

// Both conditions make the flag test of isNotSolved() themselves, one with a named condition and one with a temporary: with isNotSolved() in either of them,
// or with the same form in both, seqUpdate is 167 instructions against 164 (its two inlined member loads are merged into one address).
bool GmkMapGimmick::canPopGobInst() const {
  if (unknown60 != gf::unknown020) {
    return false;
  }
  GameFlagCond cond(1, getGameFlagId());
  if (!cond.isMatch(0)) {
    return false;
  }
  if (!getBdatInfo()->isPopCondMatched()) {
    return false;
  }
  if (unknowna8 && !unknowna9) {
    return false;
  }
  if (unknown48 > 0.0f) {
    if (!DistCond::isMatch(unknown48, m_createBaseInfo.m_xform->unknown00)) {
      return false;
    }
  }
  return true;
}

bool GmkMapGimmick::canDepopGobInst() const {
  if (unknown60 == gf::unknown020) {
    return false;
  }
  if (!GameFlagCond(1, getGameFlagId()).isMatch(0)) {
    return true;
  }
  if (!getBdatInfo()->isPopCondMatched()) {
    return true;
  }
  if (unknown48 > 0.0f && !DistCond::isMatch(unknown48, m_createBaseInfo.m_xform->unknown00)) {
    return true;
  }
  return false;
}

void GmkMapGimmick::seqInit(f32) {
  const BdatInfo *info = getBdatInfo();
  if (info->unknown04 != 0) {
    const AGmkBase *gmk = GmkManager::get()->findFirstGmkInstByBdatId(GMK_TYPE_MAP_OBJ, info->unknown04);
    if (gmk == nullptr) {
      gmk = GmkManager::get()->findFirstGmkInstByBdatId(GMK_TYPE_ROUTED_MAP_OBJ, info->unknown04);
    }
    if (gmk == nullptr) {
      return;
    }
    GameFlagCond cond(1, getGameFlagId());
    bool isMatched = cond.isMatch(0);
    // The game writes the two flags of the map object found by id, also when the routed map object (0x50 handle) was found (0x710060e230).
    const GmkMapObj *mapObj = static_cast<const GmkMapObj *>(gmk);
    mapObj->unknown51 = true;
    mapObj->unknown52 = isMatched;
  }
  const GmkSet *set = m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet;
  if (set == nullptr || !set->m_createInfo.unknown24) {
    validateLodState();
  }
  unknown50 = &GmkMapGimmick::seqUpdate;
}

// Repeats the body of gmk::isPointBehindGround (ruling 8): the call costs 275 against the inline threshold 275, so it is not inlined and
// seqUpdate is 123 instructions against 164.
// Forms of the function measured for a lower cost: a nested pair of members in ColiCheckConfig (270, no other site shows one), early return, flag, ternary, reference to the camera position
// (all 275 or the standalone copy no longer matches). The constructor of ColiCheckConfig leaves the cost at 275.
static bool unknown900(const mm::Vec3 &position) {
  if (isCameraExist()) {
    fw::TColiCheckResult<256> result;
    result.clear();
    mm::Vec3 start = getCameraPos();
    fw::ColiCheckConfig config;
    config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0 | fw::ColiCheckConfig::FLAG_UNKNOWN_3;
    config.unknown10 = 0;
    config.unknown04 = 0x80000020;
    return fw::ColiCheck::testLineChara(result, start, position, config);
  }
  return false;
}

void GmkMapGimmick::seqUpdate(f32 deltaTime) {
  if (isInterestPosExist()) {
    if (canPopGobInst()) {
      createGobInst();
    } else if (canDepopGobInst()) {
      disposeGobInst();
    }
  }
  if (unknown60 != gf::unknown020 && !getBdatInfo()->unknown06) {
    mm::Vec3 position = m_createBaseInfo.m_xform->unknown00;
    position.y += 0.1f;
    unknown68 = !unknown900(position);
  }
}

bool GmkMapGimmickList::updateImmediate() {
  bool isValidList = isValid();
  u32 savedUpdateGmkNumPerFrame = updateGmkNumPerFrame;
  u32 savedUpdateGmkIndex = updateGmkIndex;
  if (seq) {
    updateGmkNumPerFrame = getInstNum();
    updateGmkIndex = 0;
    (this->*seq)(0.0f);
  }
  updateGmkNumPerFrame = savedUpdateGmkNumPerFrame;
  updateGmkIndex = savedUpdateGmkIndex;
  if (!isValidList) {
    return false;
  }
  return unknown230.updateImmediate();
}

const AGmkBase *GmkMapGimmickList::getInst(u32 index) const { return &gmkInsts[index]; }

void GmkMapGimmickList::createGmk(void *data) {
  TGmkList::createGmk(data);
  unknown001(unknown230, getCreateInfo());
}

void GmkMapGimmickList::dispose() {
  unknown230.dispose();
  TGmkList::dispose();
}

void GmkMapGimmickList::update(f32 deltaTime) {
  unknown230.update(deltaTime);
  TGmkList::update(deltaTime);
}

void GmkMapGimmickList::setUpdateGmkNumPerFrame(u32 num) {
  TGmkList::setUpdateGmkNumPerFrame(num);
  unknown230.setUpdateGmkNumPerFrame(num);
}

void GmkMapGimmickList::debugDraw() const {
  TGmkList::debugDraw();
  unknown230.debugDraw();
}

void GmkMapGimmickList::debugUpdateMmf() {
  TGmkList::debugUpdateMmf();
  unknown230.debugUpdateMmf();
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkMapGimmick::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMapGimmick>::expand(size_t, size_t);

template void mm::mtl::Vector<gmk::GmkMapGimmick::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMapGimmick::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkMapGimmick>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMapGimmick>::resize(size_t);
