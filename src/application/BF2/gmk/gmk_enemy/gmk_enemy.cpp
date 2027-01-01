#include "gmk/gmk_enemy/gmk_enemy.h"

#include "bdat.h"
#include "framework/debug/debug_draw.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_weather.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/object/component/enemy/gf_behavior_enemy_field.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_enemy_state_id.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_enemy/gmk_enemy_impl.h" // IWYU pragma: keep
#include "gmk/gmk_list_impl.h"            // IWYU pragma: keep
#include "gmk/gmk_squad.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"

namespace gmk {

template bool TGmkList<GmkEnemy, GmkEnemy::BdatInfo, 1296387653u, 5u, GmkEnemyGob>::initGmkBdatInfo(GmkEnemy::BdatInfo &, int &, const AGmkBase &);

static u32 getU8OrU16(const CBdatWrapper &bdat, const char *name, int id) {
  if (Bdat::getVarType(bdat.unknown00, name) == BDAT_TYPE_UNKNOWN_2) {
    return static_cast<u16>(bdat.getValCheck(name, id, BDAT_TYPE_UNKNOWN_2));
  }
  return static_cast<u8>(bdat.getValCheck(name, id, BDAT_TYPE_UNKNOWN_1));
}

void GmkEnemyInsts::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  m_scenarioFlagCond = ScenarioFlagCond(bdat, id);
  unknown12 = QuestFlagCond(bdat, id);
  unknown00 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
  m_timeCond.unknown08 = bdat.getValCheck("POP_TIME", id, BDAT_TYPE_UNKNOWN_3);
  m_weatherCond.unknown08 = bdat.getValCheck("popWeather", id, BDAT_TYPE_UNKNOWN_1);
  if (Bdat::getFlagVal(bdat.unknown00, "flag", id, "popCloud") != 0) {
    m_cloudCond.unknown08 = CloudCond::TYPE_UNKNOWN_1;
  }
  unknown02 = Bdat::getFlagVal(bdat.unknown00, "flag", id, "ene_priority") != 0;
  unknown03 = Bdat::getFlagVal(bdat.unknown00, "flag", id, "pop_smn") != 0;
  unknown04 = bdat.getValCheck("squadId", id, BDAT_TYPE_UNKNOWN_2);
  s16 squadScale = bdat.getValCheck("squadScale", id, BDAT_TYPE_UNKNOWN_2);
  unknown06 = squadScale == 0 ? 100 : squadScale;
  unknown08 = bdat.getValCheck("form", id, BDAT_TYPE_UNKNOWN_1);
  unknown09 = bdat.getValCheck("form_range", id, BDAT_TYPE_UNKNOWN_1);
  u16 mutekiQuest = bdat.getValCheck("muteki_QuestFlag", id, BDAT_TYPE_UNKNOWN_2);
  u8 mutekiQuestMin = bdat.getValCheck("muteki_QuestFlagMin", id, BDAT_TYPE_UNKNOWN_1);
  u8 mutekiQuestMax = bdat.getValCheck("muteki_QuestFlagMax", id, BDAT_TYPE_UNKNOWN_1);
  if (mutekiQuestMax >= mutekiQuestMin) {
    unknown48 = QuestFlagCond(mutekiQuest, mutekiQuestMin, mutekiQuestMax);
  }
  unknown0a = bdat.getValCheck("muteki_Condition", id, BDAT_TYPE_UNKNOWN_2);
  const char *name = reinterpret_cast<const char *>(bdat.getValCheck("name", id, BDAT_TYPE_UNKNOWN_7));
  if (name != nullptr && (__builtin_strcmp("ma20a_b05_23", name) == 0 || __builtin_strcmp("ma20a_b05_24", name) == 0)) {
    unknown0c = true;
  }
}

// 0x71005eca40, 98 instructions. The pop conditions are one positive chain with the single `return false` at its end, so the true returns share one block
// (a flat chain of early false returns keeps a copy of the true return after each test: 102). `type != 0` is tested first, like the game: with
// `type == 0` first the two tests of the type become a switch (cmp #1, b.eq, cbnz).
bool GmkEnemyInsts::BdatInfo::isPopCondMatched() const {
  if (unknown03) {
    return false;
  }
  if (isInvincibleCondMatched()) {
    return true;
  }
  if ((!m_scenarioFlagCond.isEnable() || m_scenarioFlagCond.isMatch()) && (!unknown12.isEnable() || unknown12.isMatch()) && (unknown00 == 0 || gf::GfGameCond::isGameCond(unknown00))) {
    if (!m_timeCond.isMatch()) {
      return false;
    }
    if (m_weatherCond.isEnable() && !m_weatherCond.isMatch()) {
      return false;
    }
    if (m_cloudCond.unknown08 == static_cast<CloudCond::Type>(-1)) {
      return true;
    }
    // Ruling 8: the cloud sea test is CloudCond::isMatch (0x71005ec0dc) written out. The call form (`if (m_cloudCond.isMatch()) { return true; }` after the
    // `-1` guard, inlined) gives 100 instructions and `return m_cloudCond.isMatch();` 102, against the game's 98 (measured 2026-12-04).
    int cloudSea = gf::GfFieldWeather::getCurrentCloudSea();
    if (m_cloudCond.unknown08 != CloudCond::TYPE_UNKNOWN_0) {
      if (m_cloudCond.unknown08 != CloudCond::TYPE_UNKNOWN_1) {
        return false;
      }
      if (cloudSea == 1) {
        return true;
      }
    } else if (cloudSea == 0) {
      return true;
    }
  }
  return false;
}

bool GmkEnemyInsts::BdatInfo::isInvincibleCondMatched() const {
  bool isMatched = false;
  if (unknown0a != 0) {
    if (!gf::GfGameCond::isGameCond(unknown0a)) {
      return false;
    }
    isMatched = true;
  }
  if (unknown48.isEnable()) {
    if (!unknown48.isMatch()) {
      return false;
    }
    isMatched = true;
  }
  return isMatched;
}

bool GmkEnemyInsts::BdatInfo::isPopCondMatchedOfSmn() const {
  if (m_scenarioFlagCond.isEnable() && !m_scenarioFlagCond.isMatch()) {
    return false;
  }
  return true;
}

void GmkEnemy::debugDraw() const {
  if (!isValid()) {
    return;
  }
  {
    mm::Mat44 matrix;
    matrix.unknown007(AGmkBase::m_createBaseInfo.m_xform->unknown00);
    fw::debug::drawCircleLine(matrix, getData()->unknown00, mm::Col4::cyan);
  }
  mm::Vec2 screen;
  if (toScreenPos(screen, AGmkBase::m_createBaseInfo.m_xform->unknown00)) {
    mm::mtl::FixStr<128> text;
    int offset;
    if (m_gmkEnemyInsts.unknown170 > 0.0f) {
      text.format("repop-time=%.1f", m_gmkEnemyInsts.unknown170);
      fw::debug::drawFont(static_cast<int>(screen.x), static_cast<int>(screen.y) + 24, mm::Col4::green, text.c_str());
      offset = 48;
    } else {
      offset = 24;
    }
    if (reinterpret_cast<const BdatInfo *>(m_createInfo.unknown10)->unknown02) {
      text.format("summon");
      fw::debug::drawFont(static_cast<int>(screen.x), static_cast<int>(screen.y) + offset, mm::Col4::red, text.c_str());
    }
  }
}

void GmkEnemy::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  unknown00 = bdat.getValCheck("tagetpoint_name", id, BDAT_TYPE_UNKNOWN_2);
  unknown02 = Bdat::getFlagVal(bdat.unknown00, "flag", id, "pop_smn") != 0;
  unknown04 = getU8OrU16(bdat, "ene_disp_r", id);
  unknown06 = getU8OrU16(bdat, "ene_disp_h", id);
}

bool GmkEnemyList::BdatInfo::create() {
  u8 *mapList = gf::GfDataBdat::getFP(gf::BDAT_FLD_MAPLIST);
  if (mapList == nullptr) {
    unknown00 = -1;
    return false;
  }
  unknown00 = gf::GfGameManager::getMapID();
  if (unknown00 < Bdat::getIdTop(mapList) || Bdat::getIdTop(mapList) + Bdat::getIdCount(mapList) <= unknown00) {
    unknown00 = -1;
    return false;
  }
  unknown04 = Bdat::getValCheck(mapList, "ene_disp_r", unknown00, BDAT_TYPE_UNKNOWN_1);
  unknown05 = Bdat::getValCheck(mapList, "ene_disp_h", unknown00, BDAT_TYPE_UNKNOWN_1);
  unknown06 = Bdat::getValCheck(mapList, "ene_release_r", unknown00, BDAT_TYPE_UNKNOWN_1);
  unknown07 = Bdat::getValCheck(mapList, "ene_release_h", unknown00, BDAT_TYPE_UNKNOWN_1);
  unknown08 = Bdat::getValCheck(mapList, "e_repoptime", unknown00, BDAT_TYPE_UNKNOWN_1);
  return true;
}

// Inferred helper: deletes a vector of game objects; original name unknown.
static void unknown003(mm::mtl::Vector<gf::GF_OBJ_HANDLE *> *&vector) {
  if (vector != nullptr) {
    delete vector;
    vector = nullptr;
  }
}

void GmkEnemyInsts::PopInfo::PopEnemyInfo::dispose() {
  unknown003(unknown10);
  unknown003(unknown18);
  unknown24 = 0.0f;
}

// Unrolled by hand in the original (the game's constructor merges the last member of an entry with the first members of the next entry into one block of zero stores, which the construction loop of an
// array does not).
GmkEnemyInsts::PopInfo::PopInfo() : unknown00(false), unknown01(0), unknown02(0), m_popEnemyInfo{PopEnemyInfo(), PopEnemyInfo(), PopEnemyInfo(), PopEnemyInfo()} {}

void GmkEnemyInsts::PopInfo::dispose() {
  m_popEnemyInfo[0].dispose();
  m_popEnemyInfo[1].dispose();
  m_popEnemyInfo[2].dispose();
  m_popEnemyInfo[3].dispose();
  unknown02 = 0;
}

int GmkEnemyInsts::PopInfo::getGobInstNum() const {
  int num = 0;
  for (u32 i = 0; i < 4; i++) {
    num += m_popEnemyInfo[i].unknown001();
  }
  return num;
}

bool GmkEnemyInsts::PopInfo::isPopFinished() const {
  u8 *arrange = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_ARRANGE);
  for (u32 i = 0; i < 4; i++) {
    const PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown00 != 0 && Bdat::getFlagVal(arrange, "Flag", info.unknown00, "Named") != 0 && gf::GfDataEnemy::getEnemySuppress(info.unknown00) != 0) {
      continue;
    }
    if (!info.unknown002()) {
      return false;
    }
  }
  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Searches a vector of game objects for a handle. Used by PopInfo::removeGobInst (1.0.0: 0x71005ee6a0) for both of its vectors. Forms tried without it: `mm::mtl::find(info.unknown10->begin(),
// info.unknown10->end(), handle)` written in the function gives 246 instructions (the vector pointer is loaded again after each assert of begin() and end()) against the game's 227; with the helper
// taking the vector by reference it matches.
static gf::GF_OBJ_HANDLE **findHandle(mm::mtl::Vector<gf::GF_OBJ_HANDLE *> &handles, gf::GF_OBJ_HANDLE *handle) { return mm::mtl::find(handles.begin(), handles.end(), handle); }

void GmkEnemyInsts::PopInfo::update(const GmkEnemyInsts &insts, const IPopXformFinder &finder) {
  AGmkBase *gmk = insts.m_createInfo.m_aGmkBase;
  if (!gmk->canCreateGameEntity()) {
    return;
  }
  bool canPopSquad = false;
  u16 priority = static_cast<u8>(!unknown00);
  u16 squadId = insts.m_bdatInfo.unknown04;
  for (size_t i = 0; i < 4; i++) {
    PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 == nullptr || info.unknown18 == nullptr) {
      continue;
    }
    if (squadId != 0) {
      if (i == 0) {
        const PopEnemyInfo &head = m_popEnemyInfo[0];
        if (head.unknown18 != nullptr && static_cast<u8>(static_cast<u32>(info.unknown10->size()) + static_cast<u32>(head.unknown18->size())) != 0) {
          gf::GF_OBJ_HANDLE *first;
          if (head.unknown18->size() == 0) {
            first = info.unknown10->unknown002(0);
          } else {
            first = head.unknown18->unknown002(0);
          }
          canPopSquad = canPopSquadMember(first);
        }
      } else if (!canPopSquad) {
        return;
      }
      u32 num = insts.m_popInfo.unknown001();
      bool isBusy = false;
      for (u32 j = 0; j < num; j++) {
        gf::GfObjAcc acc(insts.getGobInst(j));
        gf::GfObj *obj = acc.getObj();
        if (obj != nullptr) {
          gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
          if (behavior != nullptr) {
            if (behavior->getStateId() != gf::enemy::STATE_ID_UNKNOWN_13) {
              continue;
            }
            isBusy = true;
            break;
          }
        }
      }
      if (isBusy) {
        continue;
      }
    }
    u8 count = info.unknown10->size() + info.unknown18->size();
    count += info.unknown20;
    count += info.unknown21;
    while (count < info.unknown04) {
      u32 enemyId = info.unknown00;
      int remain = gf::GfQuestUtil::getEnemyPopRemainNumber(enemyId);
      if (remain < 0 || (remain != 0 && remain > static_cast<int>(gf::GfGameUtil::getObjNumberByEnArrangeId(enemyId)))) {
        gf::GF_OBJ_HANDLE *handle = gf::GfObjFactory::createGmkEnemy(info.unknown00, info.unknown02, priority, mm::Vec3::zero, mm::Vec3::zero, true);
        if (handle == gf::unknown020) {
          return;
        }
        gf::GfGameUtil::setGameObjWait(handle, true);
        insts.validateDisp(handle);
        gf::GfObjSetupEnemy *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupEnemy>(handle);
        setup->validateBy_pop_act_type(unknown01);
        setup->unknowna8 = info.unknown05;
        setup->unknownac = insts.m_forcePopEnemyInfo.unknown04;
        setup->unknownb0 = info.unknown0c && finder.isYSnap();
        setup->unknownb1 = insts.m_bdatInfo.unknown03;
        if (info.unknown06 == 1) {
          setup->unknown20.y = setup->unknown20.y - info.unknown08 * setup->unknown40;
        }
        info.unknown10->push_back(handle);
        gmk->bindToGameObj(handle);
        if (insts.m_bdatInfo.unknown0c) {
          gf::GfObjManager::get()->setMultiBind(handle, 65001, 2, false);
        }
        return;
      }
      info.unknown21++;
      count++;
    }
  }
}

void GmkEnemyInsts::PopInfo::removeGobInst(gf::GF_OBJ_HANDLE *handle, bool isDead) {
  if (handle == gf::unknown020 || unknown02 == 0) {
    return;
  }
  for (u32 i = 0; i < 4; i++) {
    PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 == nullptr || info.unknown18 == nullptr) {
      continue;
    }
    gf::GF_OBJ_HANDLE **it = findHandle(*info.unknown10, handle);
    if (it != info.unknown10->end()) {
      info.unknown10->erase(it);
    } else {
      it = findHandle(*info.unknown18, handle);
      if (it == info.unknown18->end()) {
        continue;
      }
      info.unknown18->erase(it);
    }
    if (isDead) {
      info.unknown20++;
    }
    break;
  }
  if (getGobInstNum() != 0) {
    return;
  }
  bool isRepop = true;
  for (u32 i = 0; i < 4; i++) {
    const PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 != nullptr && info.unknown18 != nullptr && info.unknown03 != 100) {
      isRepop = false;
      break;
    }
  }
  if (!isRepop) {
    dispose();
  } else if (!isDead) {
    for (u32 i = 0; i < 4; i++) {
      m_popEnemyInfo[i].unknown20 = 0;
      m_popEnemyInfo[i].unknown21 = 0;
    }
  }
  if (!isDead) {
    removeDefeatedNamedEnemyInfo();
  }
}

void GmkEnemyInsts::PopInfo::removeDefeatedNamedEnemyInfo() {
  u8 *arrange = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_ARRANGE);
  for (u32 i = 0; i < 4; i++) {
    PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 != nullptr && info.unknown18 != nullptr) {
      if (Bdat::getFlagVal(arrange, "Flag", info.unknown00, "Named") != 0 && gf::GfDataEnemy::getEnemySuppress(info.unknown00) != 0) {
        info.dispose();
      }
    }
  }
}

bool GmkEnemyInsts::PopInfo::hasEneID(u16 eneId, bool flag) const {
  for (u32 i = 0; i < 4; i++) {
    const PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 == nullptr || info.unknown18 == nullptr) {
      continue;
    }
    if (flag && info.unknown03 < 100) {
      continue;
    }
    if (info.unknown00 == eneId) {
      return true;
    }
  }
  return false;
}

bool GmkEnemyInsts::PopInfo::hasTypeGenus(u8 genus, bool flag) const {
  for (u32 i = 0; i < 4; i++) {
    const PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 == nullptr || info.unknown18 == nullptr) {
      continue;
    }
    if (flag && info.unknown03 < 100) {
      continue;
    }
    if (info.unknown07 == genus) {
      return true;
    }
  }
  return false;
}

bool GmkEnemyInsts::isGobInstExist() const {
  if (m_createInfo.m_aGmkBase == nullptr || m_createInfo.m_cBdatWrapper.unknown00 == nullptr || m_createInfo.unknown10 <= 0) {
    return false;
  }
  return m_popInfo.unknown001() != 0;
}

bool GmkEnemyInsts::isPopFinished() const {
  if (!isGfObjNumFull(gf::OBJECT_TYPE_ENEMY) && (unknown178 & unknown004_0) && (unknown178 & unknown004_1)) {
    return m_popInfo.isPopFinished();
  }
  return true;
}

void GmkEnemyInsts::validateDisp(gf::GF_OBJ_HANDLE *handle) const {
  AGmkBase *gmk = getBindedGmkInst(handle);
  if (gmk == nullptr) {
    return;
  }
  bool isDisp = debugIsDispGmkType(gmk->getGmkType()) && unknown140;
  setEventDisp(handle, isDisp);
}

// The game never reads insts (x1) here, but seqUpdatePopDepop still passes it: the function is inline (decision 60).
inline void GmkEnemyInsts::PopInfo::validatePopPos(f32 deltaTime, const GmkEnemyInsts &insts, const IPopXformFinder &finder) {
  for (u32 i = 0; i < 4; i++) {
    const PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 == nullptr || info.unknown18 == nullptr || info.unknown18->size() == 0) {
      continue;
    }
    for (gf::GF_OBJ_HANDLE *handle : *info.unknown18) {
      gf::GfObjAcc acc(handle);
      if (!acc.isValidModel() || !gf::GfGameObj::isValidGameObj(handle, true, nullptr) || gf::GfGameUtil::isGameObjWait(handle)) {
        return;
      }
    }
  }
  for (u32 i = 0; i < 4; i++) {
    PopEnemyInfo &info = m_popEnemyInfo[i];
    if (info.unknown10 == nullptr || info.unknown18 == nullptr || info.unknown10->size() == 0) {
      continue;
    }
    size_t index = static_cast<size_t>(info.unknown10->size() * ml::mtRandf2());
    gf::GF_OBJ_HANDLE **wait = info.unknown10->begin() + index;
    info.unknown24 += deltaTime;
    // The game keeps the sum in s11 across findPopPosRot and the water test (0x71005ee150 to 0x71005ee248): unknown24 is not read again after the call.
    f32 time = info.unknown24;
    gf::GF_OBJ_HANDLE *handle = *wait;
    gf::GfObjAcc acc(handle);
    gf::GfObj *obj = acc.getObj();
    if (obj == nullptr) {
      continue;
    }
    gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
    if (behavior == nullptr) {
      continue;
    }
    mm::Vec3 position = mm::Vec3::zero;
    mm::Vec3 rotation = mm::Vec3::zero;
    // findPopPosRot never reads this, so the game never sets x0 for the call (0x71005ee1c8, ruling 6); the original expression cannot be checked. It is called before the time test.
    bool isFound = findPopPosRot(position, rotation, handle, info, finder);
    if (time > 5.0f || isFound) {
      // Inlined, and evaluated before the second time test (0x71005ee1f0).
      bool isWaterMatched = isWaterHeightCondMatchedOfEnemy(position, info.unknown06, info.unknown08);
      if (time > 5.0f || isWaterMatched) {
        if (!behavior->validatePopPos(position, rotation, time > 5.0f, unknown01 != 3 && unknown01 != 4)) {
          return;
        }
        if (!finder.onPopGob(handle)) {
          return;
        }
        info.unknown10->erase(wait);
        info.unknown18->push_back(handle);
        behavior->onPopped();
        gf::GfGameUtil::setGameObjWait(handle, false);
        return;
      }
    }
  }
}

bool GmkEnemyInsts::PopInfo::findPopPosRot(mm::Vec3 &position, mm::Vec3 &rotation, gf::GF_OBJ_HANDLE *handle, const PopEnemyInfo &info, const IPopXformFinder &finder) {
  u8 *actMove = gf::GfDataBdat::getFP(gf::BDAT_FLD_ENACT_MOVE);
  if (Bdat::getValCheck(actMove, "actMove_Atr", info.unknown05, BDAT_TYPE_UNKNOWN_1) & 2) {
    AGmkBase *gmk = getBindedGmkInst(handle);
    if (gmk == nullptr || gmk->getGmkType() != GMK_TYPE_ENEMY) {
      return false;
    }
    int random = ml::mtRand();
    f32 angle = random * 6.2831855f;
    f32 halfAngle = angle * 0.5f;
    mm::Quat quat;
    quat.unknown001(halfAngle);
    position = gmk->m_createBaseInfo.m_xform->unknown00 + quat.rotate(mm::Vec3::unitX * static_cast<GmkEnemy *>(gmk)->getData()->unknown00);
    rotation.x = 0.0f;
    rotation.y = angle;
    rotation.z = 0.0f;
  } else {
    if (!finder.findPosRot(position, rotation, handle, info)) {
      return false;
    }
  }
  return true;
}

bool GmkEnemyInsts::isQuestDead() const {
  for (u32 i = 0; i < 4; i++) {
    if (m_popInfo.m_popEnemyInfo[i].unknown21 != m_popInfo.m_popEnemyInfo[i].unknown04) {
      return false;
    }
  }
  return true;
}

int GmkEnemyInsts::getGobInstCapa() const {
  int capacity = 0;
  for (u32 i = 0; i < 4; i++) {
    capacity += m_popInfo.m_popEnemyInfo[i].unknown04;
  }
  return capacity;
}

gf::GF_OBJ_HANDLE *GmkEnemyInsts::getGobInst(u32 index) const {
  for (u32 i = 0; i < 4; i++) {
    const PopInfo::PopEnemyInfo &info = m_popInfo.m_popEnemyInfo[i];
    u32 num = info.unknown001();
    if (index < num) {
      u8 slot = index;
      if (slot < info.unknown18->size()) {
        return (*info.unknown18)[slot];
      }
      return (*info.unknown10)[slot - info.unknown18->size()];
    }
    index -= num;
  }
  return gf::unknown020;
}

GmkEnemyInsts::GmkEnemyInsts()
    : m_createInfo(), m_bdatInfo(), unknown88(), unknown90(), m_popInfo(), unknown140(true), unknown141(false), m_forcePopEnemyInfo(), m_gmkSquad(nullptr), unknown158(false), unknown159(false),
      unknown15a(false), unknown160(nullptr), unknown170(-1.0f), unknown178(0), unknown180(false) {}

void GmkEnemyInsts::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  m_bdatInfo.create(info.m_cBdatWrapper, info.unknown10, *info.m_aGmkBase);
  unknown88.unknown00 = info.unknown14 * info.unknown14;
  unknown88.unknown04 = info.unknown18 * info.unknown18;
  unknown90.unknown00 = info.unknown1c * info.unknown1c;
  unknown90.unknown04 = info.unknown20 * info.unknown20;
  u32 enemyNum = static_cast<u8>(info.m_cBdatWrapper.getValCheck("ene1num", info.unknown10, BDAT_TYPE_UNKNOWN_1)) +
                 static_cast<u8>(info.m_cBdatWrapper.getValCheck("ene2num", info.unknown10, BDAT_TYPE_UNKNOWN_1)) +
                 static_cast<u8>(info.m_cBdatWrapper.getValCheck("ene3num", info.unknown10, BDAT_TYPE_UNKNOWN_1)) +
                 static_cast<u8>(info.m_cBdatWrapper.getValCheck("ene4num", info.unknown10, BDAT_TYPE_UNKNOWN_1));
  createSquad(m_bdatInfo.unknown04, enemyNum, m_bdatInfo.unknown06 * 0.01f);
  unknown160 = &GmkEnemyInsts::seqUpdatePopDepop;
}

void GmkEnemyInsts::disposeGobInsts(bool isFadeOut, bool isCheckBattle) {
  if (isGobInstExist()) {
    u32 num = m_popInfo.unknown001();
    for (u32 i = 0; i < num; i++) {
      gf::GF_OBJ_HANDLE *handle = getGobInst(i);
      if (handle != gf::unknown020) {
        if (isCheckBattle) {
          gf::GfObjAcc acc(handle);
          if (acc.isBattle()) {
            continue;
          }
        }
        if (isFadeOut) {
          gmk::disposeGobInst(handle, 1.0f);
        } else {
          m_createInfo.m_aGmkBase->unbindToGameObj(handle);
          gf::GfObjUtil::destroy(handle);
        }
      }
    }
    if (isFadeOut && !unknown180) {
      unknown160 = &GmkEnemyInsts::seqWaitToFadeOutOfGobInst;
    } else {
      m_popInfo.dispose();
    }
    if (unknown158) {
      unknown159 = false;
    }
  }
}

void GmkEnemyInsts::disposeSquad() { mm::mtl::safeRelease(m_gmkSquad); }

void GmkEnemyInsts::dispose() {
  unknown178 &= ~(unknown004_0 | unknown004_1 | unknown004_2);
  disposeGobInsts(false, false);
  disposeSquad();
  m_createInfo = CreateInfo();
}

void GmkEnemyInsts::validateDisp() const {
  u32 num = m_popInfo.getGobInstNum();
  for (u32 i = 0; i < num; i++) {
    validateDisp(getGobInst(i));
  }
}

bool GmkEnemyInsts::reqForcePopGobInst(const ForcePopEnemyInfo &info) const {
  if (m_popInfo.getGobInstNum() == 0) {
    if (m_bdatInfo.unknown03 && !(unknown178 & unknown004_2)) {
      return false;
    }
    unknown141 = true;
    m_forcePopEnemyInfo = info;
    return true;
  }
  return false;
}

void GmkEnemyInsts::removeGobInst(gf::GF_OBJ_HANDLE *handle) {
  m_popInfo.removeGobInst(handle, false);
  if (m_popInfo.getGobInstNum() == 0) {
    unknown159 = false;
  }
}

bool GmkEnemyInsts::reqClearRepopCounter() const {
  if (&GmkEnemyInsts::seqUpdateRepopCounter != unknown160) {
    return false;
  }
  unknown15a = true;
  return true;
}

void GmkEnemyInsts::seqUpdateRepopCounter(const UpdateInfo &info) {
  if (unknown15a) {
    unknown15a = false;
    unknown170 = 0.0f;
  }
  if (!unknown141) {
    unknown170 -= info.unknown00;
    if (unknown170 > 0.0f) {
      return;
    }
  }
  m_popInfo.removeDefeatedNamedEnemyInfo();
  unknown160 = &GmkEnemyInsts::seqUpdatePopDepop;
}

void GmkEnemyInsts::createGobInsts() {
  disposeGobInsts(false, false);
  PopInfo::CreateInfo info;
  info.unknown00 = m_createInfo.m_cBdatWrapper;
  info.unknown08 = m_createInfo.unknown10;
  info.unknown0c = m_forcePopEnemyInfo.unknown00;
  m_popInfo.create(info);
  if (unknown141) {
    unknown141 = false;
    unknown180 = true;
  } else {
    m_popInfo.removeDefeatedNamedEnemyInfo();
  }
}

void GmkEnemyInsts::onEnemyDead(gf::GF_OBJ_HANDLE *handle) {
  m_createInfo.m_aGmkBase->unbindToGameObj(handle);
  m_popInfo.removeGobInst(handle, true);
  if (m_popInfo.getGobInstNum() == 0) {
    unknown159 = false;
    if (!m_bdatInfo.unknown03) {
      unknown170 = m_createInfo.unknown24;
      unknown160 = &GmkEnemyInsts::seqUpdateRepopCounter;
    }
  }
}

void GmkEnemyInsts::seqUpdatePopDepop(const UpdateInfo &info) {
  if (!isInterestPosExist()) {
    return;
  }
  if (unknown178 & unknown004_0) {
    if (!m_popInfo.unknown02 || unknown141) {
      createGobInsts();
      u32 num = getGobInstCapa();
      info.m_iPopXformFinder->onCreateGobInsts(num);
    }
    if (unknown178 & unknown004_1) {
      m_popInfo.update(*this, *info.m_iPopXformFinder);
    }
  }
  if (m_popInfo.unknown02) {
    m_popInfo.validatePopPos(info.unknown00, *this, *info.m_iPopXformFinder);
  }
  if (canDepopGobInst()) {
    disposeGobInsts(true, true);
  }
}

void GmkEnemyInsts::seqWaitToFadeOutOfGobInst(const UpdateInfo &info) {
  if (m_popInfo.unknown001() == 0) {
    unknown160 = &GmkEnemyInsts::seqUpdatePopDepop;
  }
}

bool GmkEnemyInsts::canDepopGobInst() const {
  if (!isGobInstExist()) {
    return false;
  }
  if (!m_bdatInfo.unknown03) {
    if (!(unknown178 & unknown004_0) && !unknown180) {
      return true;
    }
  } else if (m_bdatInfo.m_scenarioFlagCond.isEnable() && !m_bdatInfo.m_scenarioFlagCond.isMatch()) {
    return true;
  }
  return !(unknown178 & unknown004_2);
}

void GmkEnemyInsts::updatePopDepopCond(const UpdateInfo &info) {
  if (!unknown141 && !m_bdatInfo.isPopCondMatched()) {
    unknown178 &= ~unknown004_0;
  } else {
    unknown178 |= unknown004_0;
  }
  if (!unknown158) {
    unknown001(unknown004_1, unknown88.isMatch(*info.unknown08));
  } else {
    unknown001(unknown004_1, unknown159);
  }
  unknown001(unknown004_2, unknown90.isMatch(*info.unknown08));
}

void GmkEnemyInsts::update(const UpdateInfo &info) {
  if (m_createInfo.m_aGmkBase == nullptr || m_createInfo.m_cBdatWrapper.unknown00 == nullptr || m_createInfo.unknown10 <= 0) {
    return;
  }
  updatePopDepopCond(info);
  if (unknown160) {
    (this->*unknown160)(info);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Number of members of the squad, for a member other than the first. Used by GmkEnemy::PopXformFinder::findPosRot (0x71005f021c), which loads the gimmick before it tests the index. Forms tried
// without it: the test and the count written in the function (238 instructions, or 236 with wrong targets when the gimmick is read before the test), and the whole squad placement in a helper (237,
// one instruction of the member test moved).
static inline bool getSquadMemberNum(u32 &num, int index, const GmkEnemyInsts::PopInfo &popInfo) {
  if (index == 0) {
    return false;
  }
  num = popInfo.unknown001();
  return true;
}

bool GmkEnemy::PopXformFinder::findPosRot(mm::Vec3 &position, mm::Vec3 &rotation, gf::GF_OBJ_HANDLE *handle, const GmkEnemyInsts::PopInfo::PopEnemyInfo &info) const {
  // The behaviour is looked up here and in the loop on purpose (ruling 8), as in GmkRoutedEnemy: with a helper which also fills the index from the handle, 17 branch
  // targets are wrong. The block ends the life of the first GfObjAcc: without it 13 stack slots differ.
  int index = 0;
  {
    gf::GfObjAcc acc(handle);
    gf::GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
      if (behavior != nullptr && behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown001()) {
        index = behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown28;
      }
    }
  }
  u32 num;
  if (getSquadMemberNum(num, index, m_gmkEnemy->m_gmkEnemyInsts.m_popInfo)) {
    if (num == 0) {
      return false;
    }
    u32 i = 0;
    for (;;) {
      gf::GfObjAcc acc(m_gmkEnemy->m_gmkEnemyInsts.getGobInst(i));
      gf::GfObj *obj = acc.getObj();
      if (obj != nullptr) {
        gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
        if (behavior != nullptr && behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown001() && behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown28 == 0 && acc.isValidTransform()) {
          m_gmkEnemy->m_gmkEnemyInsts.m_gmkSquad->getPosRotY(position, rotation.y, index);
          break;
        }
      }
      i++;
      if (i >= num) {
        return false;
      }
    }
    rotation.z = 0.0f;
    rotation.x = 0.0f;
  } else {
    if (m_gmkEnemy->m_createBaseInfo.unknown10->unknown0c == SHAPE_TYPE_UNKNOWN_1) {
      position = m_gmkEnemy->m_createBaseInfo.m_xform->unknown00;
      rotation = m_gmkEnemy->m_createBaseInfo.m_xform->unknown10;
    } else {
      m_gmkEnemy->getPositionInShape(position, false);
      rotation.y = ml::mtRandf1(-3.1415927f, 3.1415927f);
      rotation.z = 0.0f;
      rotation.x = 0.0f;
    }
  }
  if (info.unknown0c && m_gmkEnemy->getData()->m_ySnap) {
    if (!m_gmkEnemy->getPositionAppliedYSnap(position, position, false)) {
      return false;
    }
    if (!isNaviMeshExist(position)) {
      return false;
    }
  }
  return true;
}

bool GmkEnemy::PopXformFinder::isYSnap() const { return m_gmkEnemy->getData()->m_ySnap; }

bool GmkEnemy::PopXformFinder::onPopGob(gf::GF_OBJ_HANDLE *handle) const { return true; }

void GmkEnemy::PopXformFinder::onCreateGobInsts(u32 num) const {}

void GmkEnemy::update(f32 deltaTime) {
  debugUpdateMmf();
  if (!isValid()) {
    return;
  }
  GmkEnemyInsts::UpdateInfo info;
  PopXformFinder finder;
  finder.m_gmkEnemy = this;
  info.unknown00 = deltaTime;
  info.unknown08 = &m_createBaseInfo.m_xform->unknown00;
  info.m_iPopXformFinder = &finder;
  m_gmkEnemyInsts.update(info);
}

void GmkEnemy::create(const CreateInfo &info) {
  if (info.unknown10 != nullptr) {
    AGmkBase::create(info);
    GmkEnemyInsts::CreateInfo createInfo;
    // The game loads the info and the list (0x71005f0648, 0x71005f064c) before the call of getBindedBdatFp.
    const unknown071 *bdatInfo = info.unknown10;
    const GmkEnemyList *list = static_cast<const GmkEnemyList *>(m_createBaseInfo.m_ownerGmkEnemyList);
    createInfo.m_aGmkBase = this;
    createInfo.m_cBdatWrapper.unknown00 = list->getBindedBdatFp();
    createInfo.unknown10 = m_createInfo.unknown18;
    list->m_bdatInfo.unknown001(createInfo, *bdatInfo);
    m_gmkEnemyInsts.create(createInfo);
  } else {
    dispose();
  }
}

void GmkEnemy::dispose() {
  m_gmkEnemyInsts.dispose();
  AGmkBase::dispose();
}

GmkType GmkEnemy::getGmkType() const { return GMK_TYPE; }

IGmkList *GmkEnemy::getOwnerGmkEnemyList() const { return m_createBaseInfo.m_ownerGmkEnemyList; }

bool GmkEnemy::isPointInsideRandomWalk(const mm::Vec3 &position) const {
  const mm::Vec3 &center = m_createBaseInfo.m_xform->unknown00;
  f32 x = center.x - position.x;
  f32 y = center.y - position.y;
  f32 z = center.z - position.z;
  return x * x + y * y + z * z <= getData()->unknown00 * getData()->unknown00;
}

void GmkEnemy::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  AGmkBase::onGobEvent(event, handle);
  if (event == gf::IGfObjListener::OBJEVT_UNKNOWN_3) {
    m_gmkEnemyInsts.removeGobInst(handle);
  }
}

mm::Vec3 &GmkEnemy::getPositionInRandomWalk(mm::Vec3 &result, f32 angleMin, f32 angleMax, f32 distanceMin, f32 distanceMax) const {
  mm::Mat44 rotation;
  rotation.setRotY(ml::mtRandf1(angleMin, angleMax));
  f32 distance = getData()->unknown00 * ml::mtRandf1(distanceMin, distanceMax);
  mm::Vec3 offset(0.0f, 0.0f, distance);
  result = mm::unknown019(rotation, offset);
  result += m_createBaseInfo.m_xform->unknown00;
  return result;
}

bool GmkEnemy::isValid() const {
  if (m_createBaseInfo.m_ownerGmkEnemyList == nullptr || m_createInfo.unknown08 == nullptr || m_createInfo.unknown10 == nullptr) {
    return false;
  }
  if (m_gmkEnemyInsts.m_createInfo.m_aGmkBase == nullptr || m_gmkEnemyInsts.m_createInfo.m_cBdatWrapper.unknown00 == nullptr) {
    return false;
  }
  return m_gmkEnemyInsts.m_createInfo.unknown10 > 0;
}

GmkEnemyList::GmkEnemyList(u32 updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), unknown240(0xffffffff) {}

void GmkEnemyList::create(const CreateInfo &info) {
  if (!m_bdatInfo.create()) {
    dispose();
    return;
  }
  TGmkList::create(info);
}

void GmkEnemyList::createGmk(void *data) {
  TGmkList::createGmk(data);
  unknown001(unknown240, getCreateInfo());
}

void GmkEnemyList::dispose() {
  unknown240.dispose();
  TGmkList::dispose();
}

void GmkEnemyList::update(f32 deltaTime) {
  unknown240.update(deltaTime);
  TGmkList::update(deltaTime);
}

bool GmkEnemyList::updateImmediate() {
  if (!TGmkList::updateImmediate()) {
    return false;
  }
  return unknown240.updateImmediate();
}

const AGmkBase *GmkEnemyList::getInst(u32 index) const { return &gmkInsts[index]; }

void GmkEnemyList::setUpdateGmkNumPerFrame(u32 num) {
  TGmkList::setUpdateGmkNumPerFrame(num);
  unknown240.setUpdateGmkNumPerFrame(num);
}

void GmkEnemyList::debugDraw() const {
  TGmkList::debugDraw();
  unknown240.debugDraw();
}

void GmkEnemyList::debugUpdateMmf() {
  TGmkList::debugUpdateMmf();
  unknown240.debugUpdateMmf();
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkEnemy::BdatInfo>::expand(size_t, size_t);

template void mm::mtl::Vector<gmk::GmkEnemy::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEnemy::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkEnemy>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEnemy>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEnemy>::resize(size_t);
