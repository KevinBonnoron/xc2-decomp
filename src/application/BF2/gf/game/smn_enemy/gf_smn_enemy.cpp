#include "gf/game/smn_enemy/gf_smn_enemy.h"

#include <algorithm>

#include "bdat.h"
#include "framework/debug/debug_draw.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/scom/gf_scom_obj.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_enemy/gmk_enemy.h"
#include "gmk/gmk_enemy/gmk_routed_enemy.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_set.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/vector.h"

constexpr size_t CAPACITY_UNKNOWN_40 = 40; // Inferred role: smn enemy capacity; original name unknown.

namespace gf {

GfRelSmnEnemy::GfRelSmnEnemy(const CreateInfo *info) : unknown40(1.0f), unknown44(5.0f), m_distHvCond() {
  GfObjManager::addListener(this, OBJEVT_UNKNOWN_0);
  if (info != nullptr) {
    create(*info);
  }
}

GfRelSmnEnemy::~GfRelSmnEnemy() {
  dispose();
  GfObjManager::removeListener(this);
}

void GfRelSmnEnemy::dispose() {
  disposeEnemies(false);
  if (unknown50.size() != 0) {
    unknown50.clear();
    unknown50.destroy();
  }
  m_createInfo = CreateInfo();
}

namespace {

// Inferred role: summon enemy slot of the bdat row (the index of the "EnemyID" array and its enemy id); original name unknown.
struct unknown005 {
  unknown005() : unknown00(0), unknown02(0) {}

  u8 unknown00;  // Inferred role: index in the "EnemyID" array; original member name unknown.
  u16 unknown02; // Inferred role: enemy id; original member name unknown.
};

const char *POP_POS_NAMES[] = {"PosA", "PosB", "PosC"};

} // namespace

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Number of enemies to pop, at most 3 for the summon type 1, for GfRelSmnEnemy::create (1.0.0: 0x7100389990), which compares the u8 count itself (0x7100389fb4).
// Forms tried in place of it: the if with either test first, ?:, mm::min and std::min (with ?: or if), nested ifs, and five types of the count (541 to 544 of 544 instructions).
static u8 getPopNum(s8 summonType, u8 num) {
  if (summonType == 1 && num >= 3) {
    return 3;
  }
  return num;
}

void GfRelSmnEnemy::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  GfObjAcc acc(info.m_GF_OBJ_HANDLE);
  acc.getObj();
  unsigned char *bdat = GfDataBdat::getFP(BDAT_BTL_SUMMON);
  unknown005 enemies[3];
  int enemyNum = 0;
  for (u8 i = 0; i < 3; i++) {
    u16 enemyId = Bdat::getArrayVal(bdat, "EnemyID", info.unknown08, i).valueU16;
    if (enemyId != 0) {
      enemies[enemyNum].unknown00 = i;
      enemies[enemyNum].unknown02 = enemyId;
      enemyNum++;
    }
  }
  if (enemyNum == 0) {
    dispose();
    return;
  }
  s8 summonType = Bdat::getValCheck(bdat, "SummonType", info.unknown08, 1);
  // The game destroys the accessor (0x7100389c1c, bl DataParamAcc::~DataParamAcc) before the lookup of the gimmick; at the end of the function it would come after the pop loop.
  {
    DataParamAcc paramAcc(info.m_GF_OBJ_HANDLE);
    const SDataEnemy *data = paramAcc.getSDataEnemy();
    u16 radius = GfBdatRsc::get()->getRscEnEnRadius(data->unknown44);
    f32 scale = acc.getModelScale();
    unknown40 = scale * radius;
    u32 limit = static_cast<u16>(Bdat::getValCheck(bdat, "LimitRad", info.unknown08, 2));
    unknown44 = scale * limit;
    if (unknown44 < unknown40) {
      unknown44 = unknown40;
    }
  }
  gmk::AGmkBase *gmk = gmk::getBindedGmkInst(info.m_GF_OBJ_HANDLE);
  if (gmk == nullptr) {
    gmk::DistHvCond distHvCond;
    distHvCond.set(120.0f, 140.0f);
    m_distHvCond = distHvCond;
  } else {
    const f32 *horizontalDist;
    const f32 *verticalDist;
    switch (gmk->getGmkType()) {
    case gmk::GMK_TYPE_ENEMY:
      horizontalDist = &static_cast<gmk::GmkEnemy *>(gmk)->getReleaseRadius();
      verticalDist = &static_cast<gmk::GmkEnemy *>(gmk)->getReleaseHeight();
      break;
    case gmk::GMK_TYPE_ROUTED_ENEMY:
      horizontalDist = &static_cast<gmk::GmkRoutedEnemy *>(gmk)->getReleaseRadius();
      verticalDist = &static_cast<gmk::GmkRoutedEnemy *>(gmk)->getReleaseHeight();
      break;
    default:
      dispose();
      return;
    }
    m_distHvCond.set(*horizontalDist, *verticalDist);
  }

  u8 num = Bdat::getValCheck(bdat, "Num", info.unknown08, 1);
  unknown50.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknown50.reserve(num, 16);
  unknown78.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknown78.reserve(num);
  unknowna0.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknowna0.reserve(num);
  u8 popNum = getPopNum(summonType, num);
  u8 rate = Bdat::getValCheck(bdat, "Rate", info.unknown08, 1);
  unsigned char *arrangeBdat = GfDataBdat::getFP(BDAT_CHR_EN_ARRANGE);
  unsigned char *paramBdat = GfDataBdat::getFP(BDAT_CHR_EN_PARAM);
  unsigned char *rscBdat = GfDataBdat::getFP(BDAT_RSC_EN);
  for (u8 i = 0; i < popNum; i++) {
    if (static_cast<f32>(rate) <= ml::mtRandf1() * 100.0f) {
      continue;
    }
    PopInfo pop;
    int index = i;
    if (summonType != 1) {
      index = ml::mtRand(0, enemyNum);
    }
    pop.unknown00 = enemies[index].unknown00;
    pop.unknown02 = enemies[index].unknown02;
    if (pop.unknown02 != 0) {
      u16 arrangeId = Bdat::getValCheck(arrangeBdat, "ParamID", pop.unknown02, 2);
      u16 resourceId = Bdat::getValCheck(paramBdat, "ResourceID", arrangeId, 2);
      pop.unknown04 = Bdat::getValCheck(rscBdat, "ActType", resourceId, 1);
      pop.unknown08 = static_cast<u32>(static_cast<u16>(Bdat::getValCheck(rscBdat, "ChestHeight", resourceId, 2))) * 0.01f;
    }
    if (summonType == 1) {
      const char *name = POP_POS_NAMES[pop.unknown00];
      pop.unknown10.x = Bdat::getArrayVal(bdat, name, info.unknown08, 0).valueS16;
      pop.unknown10.y = Bdat::getArrayVal(bdat, name, info.unknown08, 1).valueS16;
      pop.unknown10.z = Bdat::getArrayVal(bdat, name, info.unknown08, 2).valueS16;
      pop.unknown10 *= 0.01f;
    }
    if (pop.isValid()) {
      unknown50.push_back(pop);
    }
  }
}

void GfRelSmnEnemy::update(f32 deltaTime) {
  if (m_createInfo.m_GF_OBJ_HANDLE == unknown020 || m_createInfo.unknown08 < 1) {
    return;
  }
  if (isOwnerValid()) {
    updatePopEnemy();
    updateDepopEnemy();
    validatePopPos();
  } else {
    disposeWaitEnemies();
  }
}

bool GfRelSmnEnemy::isOwnerValid() const {
  GfObjAcc acc(m_createInfo.m_GF_OBJ_HANDLE);
  return !acc.isDestroy() && !acc.testFlag(OBJ_FLAG_UNKNOWN_17) && acc.getObj() != nullptr;
}

u32 GfRelSmnEnemy::getEnemyNum() const {
  if (m_createInfo.m_GF_OBJ_HANDLE == unknown020) {
    return 0;
  }
  if (m_createInfo.unknown08 > 0) {
    return unknowna0.size();
  }
  return 0;
}

GF_OBJ_HANDLE *GfRelSmnEnemy::getEnemy(u32 index) const {
  if (m_createInfo.m_GF_OBJ_HANDLE == unknown020 || m_createInfo.unknown08 < 1) {
    return unknown020;
  }
  return unknowna0[index];
}

void GfRelSmnEnemy::disposeWaitEnemies() {
  if (!unknown78.empty()) {
    for (std::pair<PopInfo *, GF_OBJ_HANDLE *> *enemy = unknown78.begin(), *end = unknown78.end(); enemy != end; ++enemy) {
      if (enemy->second != unknown020) {
        GfObjUtil::destroy(enemy->second);
      }
    }
    unknown78.destroy();
  }
}

void GfRelSmnEnemy::disposeEnemies(bool isFade) {
  disposeWaitEnemies();
  if (!unknowna0.empty()) {
    for (GF_OBJ_HANDLE **enemy = unknowna0.begin(), **end = unknowna0.end(); enemy != end; ++enemy) {
      if (*enemy != unknown020) {
        if (isFade) {
          SCOM_DESTROY_GAME_OBJ::create(*enemy, 0.5f, 0);
        } else {
          GfObjUtil::destroy(*enemy);
        }
      }
    }
    unknowna0.destroy();
  }
}

void GfRelSmnEnemy::debugDraw() const {
  if (m_createInfo.m_GF_OBJ_HANDLE != unknown020 && m_createInfo.unknown08 > 0) {
    GfObjAcc acc(m_createInfo.m_GF_OBJ_HANDLE);
    if (acc.getObj() != nullptr) {
      mm::Mat44 matrix;
      acc.getWorldTransform().unknown001(matrix);
      matrix.rows[3][1] += 0.1f;
      fw::debug::drawCircleLine(matrix, unknown40, mm::Col4::blue);
      fw::debug::drawCircleLine(matrix, unknown44, mm::Col4::red);
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: the matrix of the created position, or of the object of the create info; false without a transform. User: GfRelSmnEnemy::getPopPos (0x710038b38c), 223 instructions;
// written out in the caller: 223 instructions, 29 rows of register differences.
static inline bool calcCreateMatrix(const GfRelSmnEnemy::CreateInfo &createInfo, mm::Mat44 &matrix) {
  if (createInfo.unknown20) {
    matrix.unknown007(createInfo.unknown10);
  } else {
    GfObjAcc acc(createInfo.m_GF_OBJ_HANDLE);
    if (!acc.isValidTransform()) {
      return false;
    }
    acc.getWorldTransform().unknown001(matrix);
  }
  return true;
}

bool GfRelSmnEnemy::getPopPos(mm::Vec3 &position, const PopInfo &info) const {
  mm::Vec3 offset;
  if (!info.unknown10.unknown003()) {
    offset = info.unknown10;
  } else {
    mm::Quat rotation;
    rotation.unknown001(ml::mtRandf1(-3.1415927f, 3.1415927f) * 0.5f);
    offset = rotation * mm::Vec3(0.0f, 0.0f, ml::mtRandf1(unknown40, unknown44));
  }
  mm::Mat44 matrix;
  if (!calcCreateMatrix(m_createInfo, matrix)) {
    return false;
  }
  position = matrix.unknown023(offset);
  {
    gmk::PopPosSafeCond::CreateInfo createInfo;
    createInfo.unknown00 = position;
    createInfo.unknown00.y += 0.5f;
    createInfo.unknown10 = info.unknown04;
    createInfo.unknown14 = info.unknown08;
    gmk::PopPosSafeCond safeCond(&createInfo);
    if (!safeCond.isMatch(position)) {
      return false;
    }
  }
  fw::TColiCheckResult<256> result;
  result.clear();
  fw::ColiCheckConfig config;
  config.unknown08 = 0.0f;
  config.unknown0c = 0.0f;
  config.unknown14 = false;
  config.unknown15 = false;
  config.unknown04 = 0x80000040;
  config.unknown10 = 0;
  config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0 | fw::ColiCheckConfig::FLAG_UNKNOWN_3;
  mm::Vec3 height(0.0f, info.unknown08, 0.0f);
  mm::Vec3 start = matrix.unknown004() + height;
  mm::Vec3 end = position + height;
  return !fw::ColiCheck::testLineChara(result, start, end, config);
}

void GfRelSmnEnemy::updatePopEnemy() {
  u8 *bdat = GfDataBdat::getFP(57);
  GfObjAcc acc(m_createInfo.m_GF_OBJ_HANDLE);
  for (PopInfo &info : unknown50) {
    mm::Vec3 position;
    if (!info.unknown20 && getPopPos(position, info)) {
      mm::Vec3 rotation(0.0f, 0.0f, 0.0f);
      mm::unknown018(acc.getWorldTransform().unknown10, rotation);
      Bdat::uVal unique = Bdat::getArrayVal(bdat, "Unique", m_createInfo.unknown08, info.unknown00);
      GF_OBJ_HANDLE *handle = GfObjFactory::createSmnEnemy(info.unknown02, position, rotation, unique.valueS16 == 0);
      if (handle != unknown020) {
        GfGameUtil::setGameObjWait(handle, true);
        GfObjSetupEnemy *setup = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
        setup->validateBy_pop_act_type(unique.valueU8);
        if (unknown78.m_buffer != nullptr) {
          unknown78.push_back(std::make_pair(&info, handle));
          info.unknown20 = true;
          return;
        }
      }
    }
  }
}

void GfRelSmnEnemy::updateDepopEnemy() {
  if (!unknowna0.empty()) {
    for (GF_OBJ_HANDLE **enemy = unknowna0.begin(), **end = unknowna0.end(); enemy != end; ++enemy) {
      GfObjSetupEnemy *setup = GfObjUtil::getObjSetup<GfObjSetupEnemy>(*enemy);
      if (0.0f < m_distHvCond.unknown00 && 0.0f < m_distHvCond.unknown04 && !m_distHvCond.isMatch(setup->unknown20)) {
        unknowna0.erase(enemy);
        SCOM_DESTROY_GAME_OBJ::create(*enemy, 0.5f, 0);
        return;
      }
    }
  }
}

void GfRelSmnEnemy::validatePopPos() {
  if (unknowna0.size() != 0) {
    for (GF_OBJ_HANDLE **enemy = unknowna0.begin(), **end = unknowna0.end(); enemy != end; ++enemy) {
      GF_OBJ_HANDLE *enemyHandle = *enemy;
      if (!GfGameObj::isValidGameObj(enemyHandle, true, nullptr) || GfGameUtil::isGameObjWait(enemyHandle)) {
        return;
      }
    }
  }
  if (unknown78.size() != 0) {
    // The game draws the random index before begin() checks its buffer (mtRandf2 call, then the assert).
    size_t index = static_cast<size_t>(unknown78.size() * ml::mtRandf2());
    std::pair<PopInfo *, GF_OBJ_HANDLE *> *wait = unknown78.begin() + index;
    bool isCenter = wait->first->unknown10.unknown003();
    GF_OBJ_HANDLE *handle = wait->second;
    GfObjAcc acc(handle);
    GfObj *obj = acc.getObj();
    if (obj == nullptr) {
      return;
    }
    GfComBehaviorEnemy *behavior = obj->getComponent<GfComBehaviorEnemy>();
    if (behavior == nullptr) {
      return;
    }
    GfObjSetupEnemy *setup = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
    if (behavior->validatePopPos(setup->unknown20, setup->unknown30, false, isCenter)) {
      unknown78.erase(wait);
      unknowna0.push_back(handle);
      behavior->onPopped();
      GfGameUtil::setGameObjWait(handle, false);
    } else {
      mm::Vec3 position;
      if (getPopPos(position, *wait->first)) {
        fw::Transform transform;
        transform.unknown00 = position;
        mm::unknown005(transform.unknown10, setup->unknown30);
        setup->setInitialTransform(transform);
      }
    }
  }
}

void GfRelSmnEnemy::removeEnemy(GF_OBJ_HANDLE *handle) {
  if (!unknown78.empty()) {
    for (std::pair<PopInfo *, GF_OBJ_HANDLE *> *enemy = unknown78.begin(), *end = unknown78.end(); enemy != end; ++enemy) {
      if (enemy->second == handle) {
        unknown78.erase(enemy);
        return;
      }
    }
  }
  if (!unknowna0.empty()) {
    GF_OBJ_HANDLE **enemy = std::find(unknowna0.begin(), unknowna0.end(), handle);
    if (enemy != unknowna0.end()) {
      unknowna0.erase(enemy);
    }
  }
}

GfSmnEnemyManager::GfSmnEnemyManager() {
  unknown08.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknown08.reserve(CAPACITY_UNKNOWN_40);
}

GfSmnEnemyManager::~GfSmnEnemyManager() {
  clearSmnEnemies();
  get()->unknown08.destroy();
}

void GfSmnEnemyManager::clearSmnEnemies() {
  GfSmnEnemyManager *manager = get();
  if (manager != nullptr) {
    if (manager->unknown08.size() != 0) {
      for (GfRelSmnEnemy **enemy = manager->unknown08.begin(), **end = manager->unknown08.end(); enemy != end; ++enemy) {
        if (*enemy != nullptr) {
          delete *enemy;
        }
      }
      get()->unknown08.clear();
    }
    for (GF_OBJ_HANDLE *handle : *GfGameObj::getList(OBJECT_TYPE_ENEMY)) {
      gmk::AGmkBase *gmk = gmk::getBindedGmkInst(handle);
      if (gmk != nullptr && gmk->getGmkType() == gmk::GMK_TYPE_ENEMY && static_cast<gmk::GmkEnemy *>(gmk)->m_gmkEnemyInsts.m_bdatInfo.unknown03) {
        GfObjUtil::destroy(handle);
      }
    }
  }
}

void GfSmnEnemyManager::create() {
  dispose();
  // __LINE__ must be 716 as in the original file: its value changes the instruction order.
#line 716
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfSmnEnemyManager();
}

void GfSmnEnemyManager::dispose() {
  if (get() != nullptr) {
    delete get();
  }
}

void GfSmnEnemyManager::update(f32 deltaTime) {
  if (get() != nullptr) {
    for (GfRelSmnEnemy **enemy = get()->unknown08.begin(); enemy != get()->unknown08.end(); ++enemy) {
      GfRelSmnEnemy *smnEnemy = *enemy;
      smnEnemy->update(deltaTime);
      if (smnEnemy->m_createInfo.m_GF_OBJ_HANDLE != unknown020 && smnEnemy->m_createInfo.unknown08 > 0) {
        continue;
      }
      delete smnEnemy;
      enemy = get()->unknown08.erase(enemy) - 1;
    }
  }
}

namespace {

// Inferred role: asks the summoned enemy gimmicks around a position to pop their enemies; original name unknown.
struct unknown004 {
  void operator()(const gmk::AGmkBase &gmk) {
    if (!gmk.isValid()) {
      return;
    }
    const gmk::GmkEnemy &enemy = static_cast<const gmk::GmkEnemy &>(gmk);
    if (!enemy.m_gmkEnemyInsts.m_bdatInfo.unknown03) {
      return;
    }
    mm::Vec3 distance = unknown00 - enemy.m_createBaseInfo.m_xform->unknown00;
    if (unknown08 < distance.unknown005(distance)) {
      return;
    }
    if (enemy.m_gmkEnemyInsts.m_bdatInfo.isPopCondMatchedOfSmn()) {
      gmk::ForcePopEnemyInfo info;
      info.unknown00 = unknown0c;
      enemy.m_gmkEnemyInsts.reqForcePopGobInst(info);
    }
  }

  const mm::Vec3 &unknown00; // Inferred role: summon position; original member name unknown.
  f32 unknown08;             // Inferred role: squared summon radius; original member name unknown.
  u8 unknown0c;              // Inferred role: enemy genus; original member name unknown.
};

} // namespace

bool GfSmnEnemyManager::execAbsSummon(const AbsSmnInfo &info) {
  GfObj *owner = GfObjUtil::getObj(info.m_GF_OBJ_HANDLE);
  if (owner == nullptr) {
    return false;
  }
  GfComTransform *transform = owner->getComponent<GfComTransform>();
  if (transform == nullptr) {
    return false;
  }
  const mm::Vec3 &position = transform->getPosition();
  f32 radiusSq = info.unknown08 * info.unknown08;
  for (GF_OBJ_HANDLE *handle : *GfGameObj::getList(OBJECT_TYPE_ENEMY)) {
    if (info.unknown0c != 0) {
      DataParamAcc paramAcc(handle);
      if (!paramAcc.isValid()) {
        continue;
      }
      // Decision 2026-11-14 #12: the game keeps the accessor's data in a local across the destructor of paramAcc (csel w24, wzr, w28, eq then cbnz w24); testing it in the `if` duplicates the
      // destructor call (206 instructions instead of 207).
      const SDataEnemy *data = paramAcc.getSDataEnemy();
      if (data->m_genus != info.unknown0c) {
        continue;
      }
    }
    GfObjAcc acc(handle);
    GfObj *obj = acc.getObj();
    if (obj == nullptr) {
      continue;
    }
    GfComBehaviorEnemy *behavior = obj->getComponent<GfComBehaviorEnemy>();
    if (behavior == nullptr) {
      continue;
    }
    mm::Vec3 distance = position - acc.getWorldTransformNoSync().unknown00;
    if (radiusSq < distance.unknown005(distance)) {
      continue;
    }
    behavior->reqChangeBattle();
  }
  unknown004 traverser = {position, radiusSq, info.unknown0c};
  return gmk::GmkManager::get()->traverseGmkInst(gmk::GMK_TYPE_ENEMY, traverser);
}

bool GfSmnEnemyManager::execRelSummon(const RelSmnInfo &info) {
  if (get()->unknown08.capacity() > get()->unknown08.size()) {
    GfRelSmnEnemy::CreateInfo createInfo;
    createInfo.m_GF_OBJ_HANDLE = info.m_GF_OBJ_HANDLE;
    createInfo.unknown08 = info.unknown08;
    GfRelSmnEnemy *enemy = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfRelSmnEnemy(&createInfo);
    get()->unknown08.push_back(enemy);
    return true;
  }
  return false;
}

void GfSmnEnemyManager::debugDraw() {
  GfSmnEnemyManager *manager = get();
  if (manager != nullptr) {
    for (GfRelSmnEnemy **enemy = manager->unknown08.begin(), **end = manager->unknown08.end(); enemy != end; ++enemy) {
      (*enemy)->debugDraw();
    }
  }
}

void GfRelSmnEnemy::listenerGfObj(OBJEVT event, GF_OBJ_HANDLE *handle, u32 objectType) {
  if (event == OBJEVT_UNKNOWN_3) {
    removeEnemy(handle);
  }
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfSmnEnemyManager>::~PtrSingleton();

template void mm::mtl::Vector<gf::GF_OBJ_HANDLE *>::expand(size_t, size_t);
template gf::GfRelSmnEnemy **mm::mtl::Vector<gf::GfRelSmnEnemy *>::erase(gf::GfRelSmnEnemy **);
template void mm::mtl::Vector<gf::GfRelSmnEnemy *>::expand(size_t, size_t);
template void mm::mtl::Vector<gf::GfRelSmnEnemy::PopInfo>::push_back(const gf::GfRelSmnEnemy::PopInfo &);
template void mm::mtl::Vector<gf::GfRelSmnEnemy::PopInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<std::pair<gf::GfRelSmnEnemy::PopInfo *, gf::GF_OBJ_HANDLE *>>::expand(size_t, size_t);
