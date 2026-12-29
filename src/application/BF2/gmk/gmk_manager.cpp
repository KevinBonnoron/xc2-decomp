#include "gmk/gmk_manager.h"

#include <math.h>

#include "bdat.h"
#include "dr/dr_man.h"
#include "framework/coli/coli_object.h"
#include "framework/debug/debug_draw.h"
#include "framework/memory/framework_memory.h"
#include "framework/navi/navi_util.h"
#include "framework/reference_frame.h"
#include "framework/resource/common_resource.h"
#include "framework/script/script_manager.h"
#include "fw/fw_bdat_manager.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/asset/gf_asset_multi_bind.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_field_lod.h"
#include "gf/field/gf_field_time.h"
#include "gf/field/gf_field_weather.h"
#include "gf/field/gf_mob_slot_manager.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_target.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/menu/gf_menu_common_window_param.h"
#include "gf/object/component/behavior/gf_com_behavior_npc.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_enemy_state_id.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/gimmick/gf_com_behavior_gmk.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_util.h"
#include "gf/scom/gf_scom_obj.h"
#include "gf/script/gf_script_manager.h"
#include "gmk/gmk_acc.h"
#include "gmk/gmk_anti_blade_area.h"
#include "gmk/gmk_area_bgm.h"
#include "gmk/gmk_area_weather.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_battle_lock.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_blade.h"
#include "gmk/gmk_climbing.h"
#include "gmk/gmk_collection.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_dmg_gimmick.h"
#include "gmk/gmk_door.h"
#include "gmk/gmk_effect.h"
#include "gmk/gmk_elevator.h"
#include "gmk/gmk_enemy/gmk_enemy.h"
#include "gmk/gmk_enemy/gmk_routed_enemy.h"
#include "gmk/gmk_event.h"
#include "gmk/gmk_field_lock.h"
#include "gmk/gmk_field_volume.h"
#include "gmk/gmk_foot_print.h"
#include "gmk/gmk_form_pc.h"
#include "gmk/gmk_grave.h"
#include "gmk/gmk_jump.h"
#include "gmk/gmk_kizuna_talk.h"
#include "gmk/gmk_landmark.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_map_gimmick.h"
#include "gmk/gmk_map_jump.h"
#include "gmk/gmk_map_obj.h"
#include "gmk/gmk_mob/gmk_mob.h"
#include "gmk/gmk_mob/gmk_routed_mob.h"
#include "gmk/gmk_npc/gmk_npc.h"
#include "gmk/gmk_npc/gmk_npc_manager.h"
#include "gmk/gmk_npc/gmk_routed_npc.h"
#include "gmk/gmk_phantom.h"
#include "gmk/gmk_precious.h"
#include "gmk/gmk_route.h"
#include "gmk/gmk_salvage.h"
#include "gmk/gmk_script.h"
#include "gmk/gmk_se.h"
#include "gmk/gmk_set.h"
#include "gmk/gmk_squad.h"
#include "gmk/gmk_target_point.h"
#include "gmk/gmk_tbox.h"
#include "gmk/gmk_tutorial.h"
#include "gmk/gmk_warp.h"
#include "idcoli/idcoli_util_coli.h"
#include "ml/attr_transform.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "ml/threadval.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/array.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/rtti.h"
#include "mtl/alloc_handle.h"

namespace mm {
struct Col4;
} // namespace mm

namespace gmk {

const ml::FILE_PRIO FILE_PRIO_UNKNOWN_7 = static_cast<ml::FILE_PRIO>(7); // Inferred role: gmk script file prio; original name unknown.

// Inferred role: file name (BDAT member prefix) of each gimmick type; original name unknown.
static const char *const unknown014[] = {
    "enemy",       "enemy",    "enemy", "npc",        "npc",        "npc",        "mapObj",     "mapObj", "mapObj", "tbox",      "event",     "enemy",         "fieldLock", "effect",     "effect",
    "se",          "se",       "se",    "mob",        "mob",        "mob",        "landmark",   nullptr,  nullptr,  "formPc",    "formPc",    "formPcEv",      "formPcEv",  "collection", "areaBgm",
    "areaWeather", "salvage",  nullptr, "mapGimmick", "precious",   "grave",      "kizunaTalk", "jump",   "warp",   "squad",     "squad",     "door",          "elevator",  "elevator",   "mapJump",
    "fieldVolume", "climbing", "blade", "dmgGimmick", "dmgGimmick", "dmgGimmick", "dmgGimmick", nullptr,  "enemy",  "footPrint", "footPrint", "antiBladeArea", "tutorial",
};

bool GmkBdat::isValid() const { return unknown120 != nullptr && fw::BdatManager::isEnableBdat(m_createInfo.unknown108); }

bool GmkBdat::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  unknown118 = fw::CommonResource::request(info.m_ALLOC_HANDLE, m_createInfo.unknown04.c_str(), 9, false);
  if (unknown118->getRefCount() != 1) {
    return false;
  }
  unknown128 = &GmkBdat::seqWaitResourceLoaded;
  return true;
}

void GmkBdat::dispose() {
  unknown128 = nullptr;
  if (m_createInfo.unknown108 >= 0) {
    fw::BdatManager::unregistBdat(m_createInfo.unknown108);
    m_createInfo.unknown108 = -1;
  }
  mm::mtl::safeRelease(unknown118);
  unknown120 = nullptr;
  m_createInfo = CreateInfo();
}

bool GmkManager::isGmkSetsReady() const {
  if (!isValid() || unknownf358.empty()) {
    return false;
  }
  for (GmkSet *const *it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    if (!(*it)->isValid() || !(*it)->isGmkListsCreated()) {
      return false;
    }
  }
  return true;
}

bool GmkSet::isValid() const { return m_createInfo.m_ALLOC_HANDLE.isValid() && m_createInfo.unknown04 > 0 && (!m_gmkBdat.m_createInfo.isValid() || m_gmkBdat.isValid()); }

bool GmkSet::isGmkListsCreated() const {
  if (&GmkSet::seqUpdate != unknown388) {
    return false;
  }
  int result = 2;
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    const IGmkList *list = unknown1b8[type];
    if (list != nullptr && list->getCreateInfo().unknown001()) {
      int invalid = !list->isValid();
      if (invalid) {
        result = invalid;
        break;
      }
    }
  }
  return result == 2;
}

bool GmkSet::isValidView() const {
  if (!isValid() || &GmkSet::seqUpdate != unknown388) {
    return false;
  }
  for (const IGmkList *list : unknown1b8) {
    if (list == nullptr || !list->getCreateInfo().unknown001()) {
      continue;
    }
    if (!list->isValid()) {
      return false;
    }
    if (!debugIsDispGmkType(list->getGmkType())) {
      continue;
    }
    u32 num = list->getInstNum();
    for (u32 i = 0; i < num; i++) {
      const AGmkBase *gmk = list->getInst(i);
      if (gmk != nullptr && gmk->isValid() && !isGmkInstValidView(*gmk)) {
        return false;
      }
    }
  }
  return true;
}

bool GmkSet::updateImmediate() {
  if (!isValid() || &GmkSet::seqUpdate != unknown388) {
    update(0.0f);
    return false;
  }
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    if (unknown1b8[type] != nullptr) {
      unknown1b8[type]->updateImmediate();
    }
  }
  m_gmkNpcManager.updateImmediate(0.0f);
  return true;
}

void GmkBdat::update(f32 deltaTime) {
  if (unknown128) {
    (this->*unknown128)(deltaTime);
  }
}

GmkManager::GmkManager() : m_gmkBdat(nullptr), unknown190(nullptr), unknown198(unknown080_0), unknownf380(nullptr) {}

GmkManager::~GmkManager() { dispose(); }

const char *GmkManager::getFilenameByType(int gmkSetId, GmkType type) const {
  const char *column = unknown014[type];
  if (column == nullptr) {
    return nullptr;
  }
  u8 *bdat = unknown190;
  if (Bdat::getMember(bdat, column) == nullptr) {
    return nullptr;
  }
  return reinterpret_cast<const char *>(Bdat::getValCheck(bdat, column, gmkSetId, BDAT_TYPE_UNKNOWN_7));
}

const char *GmkManager::getSheetnameByType(int gmkSetId, GmkType type) const {
  mm::mtl::FixStr<256> column;
  column.format("%s_bdat", unknown014[type]);
  u8 *bdat = unknown190;
  if (Bdat::getMember(bdat, column.c_str()) == nullptr) {
    return nullptr;
  }
  return reinterpret_cast<const char *>(Bdat::getValCheck(bdat, column.c_str(), gmkSetId, BDAT_TYPE_UNKNOWN_7));
}

int GmkManager::getMapBdatId(int gmkSetId) const {
  u8 *bdat = unknown190;
  int count = Bdat::getIdCount(bdat);
  int top = Bdat::getIdTop(bdat);
  if (gmkSetId < top || gmkSetId >= top + count) {
    return -1;
  }
  return static_cast<u16>(Bdat::getValCheck(bdat, "mapId", gmkSetId, BDAT_TYPE_UNKNOWN_2));
}

const AGmkBase *GmkManager::findFirstGmkInstByBdatId(GmkType type, int bdatId) const {
  for (GmkSet *const *it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    const GmkSet *set = *it;
    if (set == nullptr || !set->isValid()) {
      continue;
    }
    const AGmkBase *gmk = set->findFirstGmkInstByBdatId(type, bdatId);
    if (gmk != nullptr) {
      return gmk;
    }
  }
  return nullptr;
}

bool GmkManager::traverseGmkGameObj(IGmkGameObjTraverser &traverser) const {
  if (!isGmkSetsReady()) {
    return false;
  }
  for (GmkSet *const *it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    const GmkSet *set = *it;
    if (set == nullptr) {
      continue;
    }
    if (!set->traverseGmkGameObj(traverser)) {
      return false;
    }
  }
  return true;
}

// Inferred helper: the number of game objects of the instances of an enemy or a mob; original name unknown. The GmkRoutedEnemy instance of isGmkValidViewUnbound (0x71005e0d5c) and the
// GmkRoutedEnemy case of GmkSet::traverseGmkGameObj (0x71005dba38) only fold the offset 0x50 of its instances into every access (the game's code) when the number comes from a helper.
template <typename T> static u32 unknown019(const T &gmk) { return unknown012(unknown011(gmk)); }

// Inferred helper: passes a game object to a traverser unless it is the invalid handle; original name unknown.
static void unknown018(IGmkGameObjTraverser &traverser, gf::GF_OBJ_HANDLE *handle) {
  if (handle != gf::unknown020) {
    traverser.unknown001(handle);
  }
}

bool GmkSet::traverseGmkGameObj(IGmkGameObjTraverser &traverser) const {
  if (!isValid() || &GmkSet::seqUpdate != unknown388) {
    return false;
  }
  for (const IGmkList *list : unknown1b8) {
    if (list == nullptr || !list->isValid()) {
      continue;
    }
    u32 num = list->getInstNum();
    for (u32 i = 0; i < num; i++) {
      const AGmkBase *gmk = list->getInst(i);
      if (gmk == nullptr || !gmk->isValid()) {
        continue;
      }
      switch (gmk->getGmkType()) {
      case GMK_TYPE_ENEMY: {
        const GmkEnemy &enemy = static_cast<const GmkEnemy &>(*gmk);
        u32 count = unknown019(enemy);
        for (u32 j = 0; j < count; j++) {
          unknown018(traverser, unknown013(unknown011(enemy), j));
        }
        break;
      }
      case GMK_TYPE_ROUTED_ENEMY: {
        const GmkRoutedEnemy &enemy = static_cast<const GmkRoutedEnemy &>(*gmk);
        u32 count = unknown019(enemy);
        for (u32 j = 0; j < count; j++) {
          unknown018(traverser, unknown013(unknown011(enemy), j));
        }
        break;
      }
      case GMK_TYPE_NPC:
        unknown018(traverser, static_cast<const GmkNpc &>(*gmk).getGobInst());
        break;
      case GMK_TYPE_ROUTED_NPC:
        unknown018(traverser, static_cast<const GmkRoutedNpc &>(*gmk).getGobInst());
        break;
      case GMK_TYPE_MAP_OBJ:
        unknown018(traverser, static_cast<const GmkMapObj &>(*gmk).unknown48);
        break;
      case GMK_TYPE_ROUTED_MAP_OBJ:
        unknown018(traverser, static_cast<const GmkRoutedMapObj &>(*gmk).unknown50);
        break;
      case GMK_TYPE_TBOX:
        unknown018(traverser, static_cast<const GmkTbox &>(*gmk).unknown48);
        break;
      case GMK_TYPE_MOB: {
        const GmkMob &mob = static_cast<const GmkMob &>(*gmk);
        u32 count = unknown019(mob);
        for (u32 j = 0; j < count; j++) {
          unknown018(traverser, unknown013(unknown011(mob), j));
        }
        break;
      }
      case GMK_TYPE_ROUTED_MOB: {
        const GmkRoutedMob &mob = static_cast<const GmkRoutedMob &>(*gmk);
        u32 count = unknown019(mob);
        for (u32 j = 0; j < count; j++) {
          unknown018(traverser, unknown013(unknown011(mob), j));
        }
        break;
      }
      case GMK_TYPE_COLLECTION:
        unknown018(traverser, static_cast<const GmkCollection &>(*gmk).unknown48);
        break;
      case GMK_TYPE_SALVAGE: {
        const GmkSalvage &salvage = static_cast<const GmkSalvage &>(*gmk);
        unknown018(traverser, salvage.unknown58);
        u32 locatorNum = salvage.getGmkSalvageLocatorNum();
        for (u32 j = 0; j < locatorNum; j++) {
          const GmkSalvageLocator *locator = salvage.getGmkSalvageLocator(j);
          if (locator != nullptr) {
            traverser.unknown001(locator->unknownc0);
          }
        }
        break;
      }
      case GMK_TYPE_MAP_GIMMICK:
        unknown018(traverser, static_cast<const GmkMapGimmick &>(*gmk).unknown60);
        break;
      case GMK_TYPE_PRECIOUS:
        unknown018(traverser, static_cast<const GmkPrecious &>(*gmk).unknown58);
        break;
      case GMK_TYPE_GRAVE:
        unknown018(traverser, static_cast<const GmkGrave &>(*gmk).unknown50);
        break;
      case GMK_TYPE_KIZUNA_TALK:
        unknown018(traverser, static_cast<const GmkKizunaTalk &>(*gmk).unknown48);
        break;
      case GMK_TYPE_JUMP:
        unknown018(traverser, static_cast<const GmkJump &>(*gmk).unknown58);
        break;
      case GMK_TYPE_WARP: {
        const GmkWarp &warp = static_cast<const GmkWarp &>(*gmk);
        for (u32 j = 0; j < GmkWarp::POINT_UNKNOWN_2; j++) {
          unknown018(traverser, warp.unknown50[j]);
        }
        break;
      }
      case GMK_TYPE_DOOR:
        unknown018(traverser, static_cast<const GmkDoor &>(*gmk).unknown2b8);
        break;
      case GMK_TYPE_ELEVATOR: {
        const GmkElevator &elevator = static_cast<const GmkElevator &>(*gmk);
        for (u32 j = 0; j < 4; j++) {
          unknown018(traverser, elevator.unknown290[j]);
        }
        break;
      }
      case GMK_TYPE_BLADE:
        unknown018(traverser, static_cast<const GmkBlade &>(*gmk).unknown48);
        break;
      default:
        break;
      }
    }
  }
  return true;
}

const AGmkBase *GmkSet::findFirstGmkInstByBdatId(GmkType type, int bdatId) const {
  IGmkList *list = unknown1b8[type];
  if (list == nullptr) {
    return nullptr;
  }
  u32 num = list->getInstNum();
  for (u32 i = 0; i < num; i++) {
    const AGmkBase *gmk = list->getInst(i);
    if (gmk->isValid() && gmk->m_createInfo.unknown18 == bdatId) {
      return gmk;
    }
  }
  return nullptr;
}

const AGmkBase *GmkManager::findGmkInstByGmkInstIndex(int gmkSetId, GmkType type, u32 index) const {
  const GmkSet *set = findGmkSet(gmkSetId);
  if (set == nullptr) {
    return nullptr;
  }
  return set->findGmkInstByGmkInstIndex(type, index);
}

bool GmkManager::isValid() const {
  if (m_gmkBdat.unknown120 == nullptr || !fw::BdatManager::isEnableBdat(m_gmkBdat.m_createInfo.unknown108)) {
    return false;
  }
  return unknown190 != nullptr;
}

void GmkManager::update(f32 deltaTime) {
  m_gmkBdat.update(deltaTime);
  if (unknownf380) {
    (this->*unknownf380)(deltaTime);
  }
}

bool GmkManager::updateImmediate() {
  if (!isValid() || &GmkManager::seqUpdate != unknownf380) {
    update(0.0f);
    return false;
  }
  if (!unknownf358.empty()) {
    for (GmkSet **it = unknownf358.begin(); it != unknownf358.end(); ++it) {
      if (!(*it)->updateImmediate()) {
        return false;
      }
    }
  }
  return true;
}

bool GmkManager::isValidView() const {
  if (!isValid() || &GmkManager::seqUpdate != unknownf380) {
    return false;
  }
  for (GmkSet *const *it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    if (!(*it)->isValid() || !(*it)->isValidView()) {
      return false;
    }
  }
  return true;
}

void GmkManager::seqWaitValidateResDefBdatFp(f32 deltaTime) {
  if (m_gmkBdat.isValid()) {
    unknown190 = Bdat::getFP(m_createInfo.unknown28.c_str());
    unknownf380 = &GmkManager::seqUpdate;
  }
}

void GmkManager::seqUpdate(f32 deltaTime) {
  m_gmkPhantomManager.update(deltaTime);
  m_gmkSquadManager.update(deltaTime);
  TGmkActiveList<GmkPrecious>::unknown001(deltaTime);
  TGmkActiveList<GmkSe>::unknown001(deltaTime);
  TGmkActiveList<GmkSeLine>::unknown001(deltaTime);
  TGmkActiveList<GmkEvent>::unknown001(deltaTime);
  TGmkActiveList<GmkTutorial>::unknown001(deltaTime);
  u64 num = unknownf358.size();
  for (u64 i = 0; i < num; i++) {
    GmkSet *set = unknownf358[i];
    if (set != nullptr) {
      set->update(deltaTime);
    }
  }
}

void GmkManager::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  GmkBdat::CreateInfo bdatInfo;
  bdatInfo.m_ALLOC_HANDLE = info.m_ALLOC_HANDLE;
  bdatInfo.unknown04 = m_createInfo.unknown04.c_str();
  bdatInfo.unknown108 = 3;
  m_gmkBdat.create(bdatInfo);
  unknownf358.setAllocator(fw::FrameworkMemory::getAllocator(5));
  unknownf358.reserve(info.unknown4c);
  unknownf380 = &GmkManager::seqWaitValidateResDefBdatFp;
}

void GmkManager::dispose() {
  unknownf380 = nullptr;
  clearGmkSets();
  unknownf358.destroy();
  unknown190 = nullptr;
  m_gmkBdat.dispose();
}

void GmkManager::clearGmkSets() {
  if (unknownf358.empty()) {
    return;
  }
  for (GmkSet **it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
      *it = nullptr;
    }
  }
  unknownf358.clear();
}

void GmkManager::createGmkSet(mtl::ALLOC_HANDLE memory, int gmkSetId, const mm::Vec3 &position, f32 rotation) {
  if (!unknownf358.empty()) {
    for (GmkSet **it = unknownf358.begin(); it != unknownf358.end(); ++it) {
      if ((*it)->m_createInfo.unknown04 == gmkSetId) {
        return;
      }
    }
  }
  GmkSet::CreateInfo info;
  info.m_ALLOC_HANDLE = memory;
  info.unknown04 = gmkSetId;
  info.unknown10 = position;
  info.unknown20 = rotation;
  GmkSet *set = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSet(&info);
  unknownf358.push_back(set);
}

void GmkManager::disposeGmkSet(int gmkSetId) {
  if (unknownf358.empty()) {
    return;
  }
  for (GmkSet **it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    if ((*it)->m_createInfo.unknown04 == gmkSetId) {
      delete *it;
      unknownf358.erase(it);
      return;
    }
  }
}

int GmkManager::findFirstBdatId_RSC_GmkSetList(int map) const {
  if (!m_gmkBdat.isValid()) {
    return -1;
  }
  u8 *bdat = unknown190;
  int count = Bdat::getIdCount(bdat);
  int top = Bdat::getIdTop(bdat);
  for (int id = top; id < top + count; id++) {
    if (getMapBdatId(id) == map) {
      return id;
    }
  }
  return -1;
}

bool GmkManager::isBdatIdOfGmkInstExist(int gmkSetId, GmkType type, int bdatId) const {
  if (gmkSetId <= 0) {
    return false;
  }
  const char *sheetName = getSheetnameByType(gmkSetId, type);
  if (sheetName == nullptr) {
    return false;
  }
  if (sheetName[0] != '\0') {
    u8 *bdat = Bdat::isExistFP(sheetName);
    if (bdat != nullptr) {
      int count = Bdat::getIdCount(bdat);
      int top = Bdat::getIdTop(bdat);
      return top <= bdatId && bdatId < top + count;
    }
  }
  return false;
}

int GmkManager::findFirstBdatId_RSC_GmkSetList(GmkType type, int bdatId) const {
  int gmkSetId = findFirstBdatId_RSC_GmkSetList(gf::GfGameManager::getMapID());
  if (gmkSetId > 0 && isBdatIdOfGmkInstExist(gmkSetId, type, bdatId)) {
    return gmkSetId;
  }
  u8 *bdat = unknown190;
  if (bdat == nullptr) {
    return -1;
  }
  int count = Bdat::getIdCount(bdat);
  int top = Bdat::getIdTop(bdat);
  for (int id = top; id < top + count; id++) {
    if (isBdatIdOfGmkInstExist(id, type, bdatId)) {
      return id;
    }
  }
  return -1;
}

GmkSet *GmkManager::findGmkSet(int gmkSetId) const {
  for (GmkSet *const *it = unknownf358.begin(); it != unknownf358.end(); ++it) {
    GmkSet *set = *it;
    if (set != nullptr && set->m_createInfo.unknown04 == gmkSetId) {
      return set;
    }
  }
  return nullptr;
}

const AGmkBase *GmkSet::findGmkInstByGmkInstIndex(GmkType type, u32 index) const {
  IGmkList *list = unknown1b8[type];
  if (list != nullptr && index < list->getInstNum()) {
    return list->getInst(index);
  }
  return nullptr;
}

int getCurrentMapBdatId() { return gf::GfGameManager::getMapID(); }

void GmkSet::update(f32 deltaTime) {
  const GmkManager *manager = GmkManager::get();
  if (!manager->m_gmkBdat.isValid() || manager->unknown190 == nullptr) {
    return;
  }
  m_gmkBdat.update(deltaTime);
  m_gmkNpcManager.update(deltaTime);
  if (unknown388) {
    (this->*unknown388)(deltaTime);
  }
}

GmkSet::GmkSet(const CreateInfo *info) : m_gmkBdat(nullptr), m_gmkNpcManager(0xffffffff) {
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    unknown1b8[type] = nullptr;
  }
  unknown388 = nullptr;
  if (info != nullptr) {
    create(*info);
  }
}

void GmkSet::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  m_gmkNpcManager.unknown3c = !info.unknown24;
  unknown388 = &GmkSet::seqWaitToValidate_GfGameManager_m_mapID;
}

void GmkSet::dispose() {
  unknown388 = nullptr;
  disposeGmkLists();
  disposeMapBdat();
  m_createInfo = CreateInfo();
}

GmkSet::~GmkSet() { dispose(); }

const IGmkList *GmkSet::getGmkList(GmkType type) const { return unknown1b8[type]; }

IGmkList *GmkSet::getGmkList(GmkType type) { return unknown1b8[type]; }

void GmkSetOfSalvageChildren::createGmkLists(int gmkSetId) {
  for (int i = 0; i < GMK_TYPE_NUM; i++) {
    if (unknown1b8[i] != nullptr) {
      delete unknown1b8[i];
      unknown1b8[i] = nullptr;
    }
  }
  u8 *bdat = GmkManager::get()->unknown190;
  if (Bdat::getMember(bdat, "salvage") == nullptr) {
    return;
  }
  const char *fileName = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "salvage", gmkSetId, BDAT_TYPE_UNKNOWN_7));
  if (fileName == nullptr || fileName[0] == '\0') {
    return;
  }
  unknown1b8[GMK_TYPE_ENEMY] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkEnemyList(0);
  unknown1b8[GMK_TYPE_FORM_PC] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFormPcList(0);
  unknown1b8[GMK_TYPE_FORM_PCNPC] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFormPcnpcList(0);
  unknown1b8[GMK_TYPE_SALVAGE_LOCATOR] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSalvageLocatorList(0);
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    IGmkList *list = unknown1b8[type];
    if (list == nullptr) {
      continue;
    }
    const char *bdatName = GmkManager::get()->getSheetnameByType(gmkSetId, static_cast<GmkType>(type));
    IGmkList::CreateInfo info;
    info.m_ALLOC_HANDLE = m_createInfo.m_ALLOC_HANDLE;
    info.m_gmkSet = this;
    info.unknown10 = "gmk/";
    info.unknown10 += fileName;
    info.unknown10 += ".lvb";
    if (bdatName != nullptr) {
      info.unknown114 = bdatName;
    }
    info.unknown140 = m_createInfo.unknown10;
    info.unknown150 = m_createInfo.unknown20;
    list->create(info);
  }
  m_gmkNpcManager.dispose();
}

void GmkSet::seqWaitToValidate_GfGameManager_m_mapID(f32 deltaTime) {
  if (gf::GfGameManager::getMapID() != 0) {
    unknown388 = &GmkSet::seqCreateMapBdat;
  }
}

void GmkSet::disposeGmkLists() {
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    if (unknown1b8[type] != nullptr) {
      delete unknown1b8[type];
      unknown1b8[type] = nullptr;
    }
  }
}

void GmkSet::disposeMapBdat() { m_gmkBdat.dispose(); }

void GmkSet::seqUpdate(f32 deltaTime) {
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    if (unknown1b8[type] != nullptr) {
      unknown1b8[type]->update(deltaTime);
    }
  }
}

// The helper below has one user, isGmkValidViewUnbound (0x71005e0d5c, the GmkRoutedEnemy instance). With `const auto &insts = unknown011(enemy)` bound once, or with the calls
// written at each use, that instance keeps gmk + 0x50 in x19 for every load (97 instructions) where the game folds the offset into each access and adds 0x50 only for the loop (98); a
// helper is simplified on its own before it is inlined, which folds the offset (with unknown019, the other one that does so). The GmkEnemy, GmkMob and GmkRoutedMob instances match with both forms.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
template <typename T> static bool isInstsPopFinished(const T &gmk) { return unknown011(gmk).isPopFinished(); }

template <typename T> bool isGmkValidViewUnbound(const AGmkBase &gmk) {
  const T &enemy = static_cast<const T &>(gmk);
  if (!isInstsPopFinished(enemy)) {
    return false;
  }
  u32 num = unknown019(enemy);
  for (u32 i = 0; i < num; i++) {
    gf::GF_OBJ_HANDLE *handle = unknown013(unknown011(enemy), i);
    if (handle == gf::unknown020 || gf::GfObjUtil::isSearchEmptyResource(handle)) {
      continue;
    }
    if (!isValidView(handle)) {
      return false;
    }
  }
  return true;
}

// Inferred helper: checks the view of a game object that has a resource to wait for; original name unknown.
static bool unknown005(gf::GF_OBJ_HANDLE *handle) {
  if (handle == gf::unknown020 || gf::GfObjUtil::isSearchEmptyResource(handle)) {
    return true;
  }
  return isValidView(handle);
}

// isValidView (0x71005e40f4): testing the flag after the manager block in the caller, with either a guarded return or ||, gives 120 instructions instead of 118.
// A helper for just the list walk gives 117 (eor instead of mvn + and). Including the asset check keeps tbz w25 at 0x71005e4268.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
static bool isMultiBindReady(gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  u32 uniqId = acc.getMultiBindUniqId();
  if (uniqId == 0) {
    return true;
  }
  const gf::GfObjManager *manager = gf::GfObjManager::get();
  bool isResident = false;
  if (manager != nullptr) {
    mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 768> list;
    if (manager->getWaitingMultiBindObj(list, uniqId)) {
      for (auto it = list.begin(); it != list.end(); ++it) {
        if (*it == handle) {
          continue;
        }
        bool empty = gf::GfObjUtil::isSearchEmptyResource(*it);
        isResident = !empty;
        if (empty) {
          break;
        }
      }
    }
  }
  if (isResident) {
    const gf::GfAssetMultiBind *asset = manager->getAssetMultiBind(uniqId);
    if (asset != nullptr && asset->unknown08.size() < asset->unknown48c) {
      return false;
    }
  }
  return isResident;
}

bool isValidView(gf::GF_OBJ_HANDLE *handle) { return !isMultiBindReady(handle) || gf::GfGameObj::isValidGameObj(handle, false, nullptr); }

bool GmkSet::isGmkInstValidView(const AGmkBase &gmk) {
  switch (gmk.getGmkType()) {
  case GMK_TYPE_ENEMY:
    return isGmkValidViewUnbound<GmkEnemy>(gmk);
  case GMK_TYPE_ROUTED_ENEMY:
    return isGmkValidViewUnbound<GmkRoutedEnemy>(gmk);
  case GMK_TYPE_NPC:
    return unknown005(static_cast<const GmkNpc &>(gmk).getGobInst());
  case GMK_TYPE_ROUTED_NPC:
    return unknown005(static_cast<const GmkRoutedNpc &>(gmk).getGobInst());
  case GMK_TYPE_MAP_OBJ:
    return unknown005(static_cast<const GmkMapObj &>(gmk).unknown48);
  case GMK_TYPE_ROUTED_MAP_OBJ:
    return unknown005(static_cast<const GmkRoutedMapObj &>(gmk).unknown50);
  case GMK_TYPE_TBOX:
    return unknown005(static_cast<const GmkTbox &>(gmk).unknown48);
  case GMK_TYPE_MOB:
    if (isInEvent()) {
      return isGmkValidViewUnbound<GmkMob>(gmk);
    }
    return true;
  case GMK_TYPE_ROUTED_MOB:
    return isGmkValidViewUnbound<GmkRoutedMob>(gmk);
  case GMK_TYPE_GRAVE:
    return unknown005(static_cast<const GmkGrave &>(gmk).unknown50);
  case GMK_TYPE_BLADE:
    return unknown005(static_cast<const GmkBlade &>(gmk).unknown48);
  }
  return true;
}

bool GmkSet::createMapBdat(int map) {
  m_gmkBdat.dispose();
  GmkBdat::CreateInfo info;
  const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(GmkManager::get()->unknown190, "bdat", map, BDAT_TYPE_UNKNOWN_7));
  if (name == nullptr || name[0] == '\0') {
    return false;
  }
  info.m_ALLOC_HANDLE = m_createInfo.m_ALLOC_HANDLE;
  info.unknown04 = "gmk/";
  info.unknown04 += name;
  info.unknown04 += ".bdat";
  info.unknown108 = 4;
  return m_gmkBdat.create(info);
}

void GmkSet::createGmkLists(int gmkSetId) {
  m_gmkNpcManager.setUpdateNpcNumPerFrame(32);
  for (int i = 0; i < GMK_TYPE_NUM; i++) {
    if (unknown1b8[i] != nullptr) {
      delete unknown1b8[i];
      unknown1b8[i] = nullptr;
    }
  }
  unknown1b8[GMK_TYPE_ENEMY] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkEnemyList(32);
  unknown1b8[GMK_TYPE_ROUTED_ENEMY] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedEnemyList(8);
  unknown1b8[GMK_TYPE_ROUTED_ENEMY_POINT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedEnemyPointList(1);
  unknown1b8[GMK_TYPE_NPC] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkNpcList(0);
  unknown1b8[GMK_TYPE_ROUTED_NPC] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedNpcList(0);
  unknown1b8[GMK_TYPE_UNKNOWN_5] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutePointList(1);
  unknown1b8[GMK_TYPE_MAP_OBJ] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkMapObjList(8);
  unknown1b8[GMK_TYPE_ROUTED_MAP_OBJ] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedMapObjList(4);
  unknown1b8[GMK_TYPE_UNKNOWN_8] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutePointList(1);
  unknown1b8[GMK_TYPE_TBOX] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkTboxList(8);
  unknown1b8[GMK_TYPE_EVENT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkEventList(8);
  unknown1b8[GMK_TYPE_BATTLE_LOCK] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkBattleLockList(8);
  unknown1b8[GMK_TYPE_FIELD_LOCK] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFieldLockList(8);
  unknown1b8[GMK_TYPE_EFFECT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkEffectList(8);
  unknown1b8[GMK_TYPE_EFFECT_LOCATOR] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkEffectLocatorList(1);
  unknown1b8[GMK_TYPE_SE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSeList(8);
  unknown1b8[GMK_TYPE_SE_LINE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSeLineList(4);
  unknown1b8[GMK_TYPE_SE_LINE_POINT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSeLinePointList(1);
  unknown1b8[GMK_TYPE_MOB] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkMobList(8);
  unknown1b8[GMK_TYPE_ROUTED_MOB] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedMobList(4);
  unknown1b8[GMK_TYPE_UNKNOWN_20] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutePointList(1);
  unknown1b8[GMK_TYPE_LANDMARK] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkLandmarkList(8);
  unknown1b8[GMK_TYPE_ROUTE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRouteList(1);
  unknown1b8[GMK_TYPE_ROUTE_POINT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutePointList(1);
  unknown1b8[GMK_TYPE_FORM_PC] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFormPcList(1);
  unknown1b8[GMK_TYPE_FORM_PCNPC] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFormPcnpcList(1);
  unknown1b8[GMK_TYPE_UNKNOWN_26] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFormPcEvList(1);
  unknown1b8[GMK_TYPE_UNKNOWN_27] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFormPcnpcEvList(1);
  unknown1b8[GMK_TYPE_COLLECTION] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkCollectionList(1);
  unknown1b8[GMK_TYPE_AREA_BGM] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkAreaBgmList(1);
  unknown1b8[GMK_TYPE_AREA_WEATHER] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkAreaWeatherList(1);
  unknown1b8[GMK_TYPE_SALVAGE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSalvageList(1);
  unknown1b8[GMK_TYPE_SALVAGE_LOCATOR] = nullptr;
  unknown1b8[GMK_TYPE_MAP_GIMMICK] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkMapGimmickList(1);
  unknown1b8[GMK_TYPE_PRECIOUS] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkPreciousList(1);
  unknown1b8[GMK_TYPE_GRAVE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkGraveList(1);
  unknown1b8[GMK_TYPE_KIZUNA_TALK] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkKizunaTalkList(1);
  unknown1b8[GMK_TYPE_JUMP] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkJumpList(1);
  unknown1b8[GMK_TYPE_WARP] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkWarpList(1);
  unknown1b8[GMK_TYPE_SQUAD_LEADER] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSquadLeaderList(1);
  unknown1b8[GMK_TYPE_SQUAD_MEMBER] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkSquadMemberList(1);
  unknown1b8[GMK_TYPE_DOOR] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkDoorList(1);
  unknown1b8[GMK_TYPE_ELEVATOR] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkElevatorList(1);
  unknown1b8[GMK_TYPE_ELEVATOR_LOCATOR] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkElevatorLocatorList(1);
  unknown1b8[GMK_TYPE_MAP_JUMP] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkMapJumpList(1);
  unknown1b8[GMK_TYPE_FIELD_VOLUME] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkFieldVolumeList(1);
  unknown1b8[GMK_TYPE_CLIMBING] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkClimbingList(1);
  unknown1b8[GMK_TYPE_BLADE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkBladeList(1);
  unknown1b8[GMK_TYPE_DMG_GIMMICK] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkDmgGimmickList(1);
  unknown1b8[GMK_TYPE_DMG_PHANTOM] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkDmgPhantomList(1);
  unknown1b8[GMK_TYPE_DMG_EFFECT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkDmgEffectList(1);
  unknown1b8[GMK_TYPE_DMG_SE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkDmgSeList(1);
  unknown1b8[GMK_TYPE_TRIGGER] = nullptr;
  unknown1b8[GMK_TYPE_TARGET_POINT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkTargetPointList(1);
  unknown1b8[GMK_TYPE_ROUTED_FOOT_PRINT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedFootPrintList(1);
  unknown1b8[GMK_TYPE_ROUTED_FOOT_PRINT_POINT] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkRoutedFootPrintPointList(1);
  unknown1b8[GMK_TYPE_ANTI_BLADE_AREA] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkAntiBladeAreaList(1);
  unknown1b8[GMK_TYPE_TUTORIAL] = new (fw::FrameworkMemory::getMem(5), nullptr, 0, 4, false) GmkTutorialList(1);
  for (u32 type = 0; type < GMK_TYPE_NUM; type++) {
    IGmkList *list = unknown1b8[type];
    if (list == nullptr) {
      continue;
    }
    const char *fileName = GmkManager::get()->getFilenameByType(gmkSetId, static_cast<GmkType>(type));
    if (fileName == nullptr || fileName[0] == '\0') {
      continue;
    }
    const char *bdatName = GmkManager::get()->getSheetnameByType(gmkSetId, static_cast<GmkType>(type));
    IGmkList::CreateInfo info;
    info.m_ALLOC_HANDLE = m_createInfo.m_ALLOC_HANDLE;
    info.m_gmkSet = this;
    info.unknown10 = "gmk/";
    info.unknown10 += fileName;
    info.unknown10 += ".lvb";
    if (bdatName != nullptr) {
      info.unknown114 = bdatName;
    }
    info.unknown140 = m_createInfo.unknown10;
    info.unknown150 = m_createInfo.unknown20;
    list->create(info);
  }
}

void GmkSet::seqCreateMapBdat(f32 deltaTime) {
  createGmkLists(m_createInfo.unknown04);
  unknown388 = &GmkSet::seqUpdate;
}

void GmkSet::seqCreateMapGmk(f32 deltaTime) {
  if (m_gmkBdat.isValid() || !m_gmkBdat.m_createInfo.isValid()) {
    createGmkLists(m_createInfo.unknown04);
    unknown388 = &GmkSet::seqUpdate;
  }
}

bool isInEvent() { return gf::GfGameManager::isEvent(false); }

class GmkInstDispTraverserByBdatId {
public:
  GmkInstDispTraverserByBdatId(int bdatId, bool isDisp, bool isValidate) : unknown08(bdatId), unknown0c(isDisp), unknown0d(isValidate), unknown0e(false) {}
  virtual void onTraverse(const AGmkBase &gmk);
  void operator()(const AGmkBase &gmk) { onTraverse(gmk); }

  int unknown08;  // Inferred role: bdat id, every gimmick when not positive; original member name unknown.
  bool unknown0c; // Inferred role: display; original member name unknown.
  bool unknown0d; // Inferred role: apply the current display setting instead of setting it; original member name unknown.
  bool unknown0e; // Inferred role: a gimmick was traversed; original member name unknown.
};

// Inferred helper: sets the display of a routed enemy, or applies its current display setting; original name unknown.
static void unknown008(const GmkRoute &route, bool isValidate, bool isDisp) {
  const GmkRoutedEnemy &enemy = static_cast<const GmkRoutedEnemy &>(route);
  if (isValidate) {
    isDisp = enemy.m_gmkEnemyInsts.unknown140;
  }
  enemy.m_gmkEnemyInsts.unknown140 = isDisp;
  enemy.m_gmkEnemyInsts.validateDisp();
}

// Inferred helper: sets the display of a routed mob, or applies its current display setting; original name unknown.
static void unknown009(const GmkRoute &route, bool isValidate, bool isDisp) {
  const GmkRoutedMob &mob = static_cast<const GmkRoutedMob &>(route);
  if (isValidate) {
    isDisp = mob.m_gmkMobInsts.unknowna0;
  }
  mob.m_gmkMobInsts.unknowna0 = isDisp;
  mob.m_gmkMobInsts.validateDisp();
}

// Inferred helper: sets the display of a gimmick, or applies its current display setting; original name unknown.
static void unknown007(const AGmkBase &gmk, bool isValidate, bool isDisp) {
  switch (gmk.getGmkType()) {
  case GMK_TYPE_ENEMY: {
    const GmkEnemy &enemy = static_cast<const GmkEnemy &>(gmk);
    if (isValidate) {
      isDisp = enemy.m_gmkEnemyInsts.unknown140;
    }
    enemy.m_gmkEnemyInsts.unknown140 = isDisp;
    enemy.m_gmkEnemyInsts.validateDisp();
    break;
  }
  case GMK_TYPE_ROUTED_ENEMY:
    unknown008(static_cast<const GmkRoute &>(gmk), isValidate, isDisp);
    break;
  case GMK_TYPE_NPC: {
    const GmkNpc &npc = static_cast<const GmkNpc &>(gmk);
    if (isValidate) {
      isDisp = npc.unknown68;
    }
    npc.unknown68 = isDisp;
    npc.validateDisp();
    break;
  }
  case GMK_TYPE_ROUTED_NPC: {
    const GmkRoutedNpc &npc = static_cast<const GmkRoutedNpc &>(gmk);
    if (isValidate) {
      isDisp = npc.unknown79;
    }
    npc.unknown79 = isDisp;
    npc.validateDisp();
    break;
  }
  case GMK_TYPE_MAP_OBJ: {
    const GmkMapObj &mapObj = static_cast<const GmkMapObj &>(gmk);
    if (isValidate) {
      isDisp = mapObj.unknown50;
    }
    mapObj.unknown50 = isDisp;
    mapObj.validateDisp();
    break;
  }
  case GMK_TYPE_ROUTED_MAP_OBJ: {
    const GmkRoutedMapObj &mapObj = static_cast<const GmkRoutedMapObj &>(gmk);
    if (isValidate) {
      isDisp = mapObj.unknown58;
    }
    mapObj.unknown58 = isDisp;
    mapObj.validateDisp();
    break;
  }
  case GMK_TYPE_TBOX: {
    const GmkTbox &tbox = static_cast<const GmkTbox &>(gmk);
    if (isValidate) {
      isDisp = tbox.unknown50;
    }
    tbox.unknown50 = isDisp;
    tbox.validateDisp();
    break;
  }
  case GMK_TYPE_EFFECT: {
    const GmkEffect &effect = static_cast<const GmkEffect &>(gmk);
    if (isValidate) {
      isDisp = effect.unknownb0;
    }
    effect.unknownb0 = isDisp;
    effect.validateDisp();
    break;
  }
  case GMK_TYPE_SE: {
    const GmkSe &se = static_cast<const GmkSe &>(gmk);
    se.unknown100 = isValidate ? se.unknown100 : !isDisp;
    se.validateMute();
    break;
  }
  case GMK_TYPE_SE_LINE: {
    const GmkSeLine &se = static_cast<const GmkSeLine &>(gmk);
    se.unknown68 = isValidate ? se.unknown68 : !isDisp;
    se.validateMute();
    break;
  }
  case GMK_TYPE_MOB: {
    const GmkMob &mob = static_cast<const GmkMob &>(gmk);
    if (isValidate) {
      isDisp = mob.m_gmkMobInsts.unknowna0;
    }
    mob.m_gmkMobInsts.unknowna0 = isDisp;
    mob.m_gmkMobInsts.validateDisp();
    break;
  }
  case GMK_TYPE_ROUTED_MOB:
    unknown009(static_cast<const GmkRoute &>(gmk), isValidate, isDisp);
    break;
  case GMK_TYPE_COLLECTION: {
    const GmkCollection &collection = static_cast<const GmkCollection &>(gmk);
    if (isValidate) {
      collection.validateDisp();
    } else {
      collection.unknown6c = isDisp;
      collection.validateDisp();
    }
    break;
  }
  case GMK_TYPE_SALVAGE: {
    const GmkSalvage &salvage = static_cast<const GmkSalvage &>(gmk);
    if (isValidate) {
      salvage.validateDisp();
    } else {
      salvage.unknown128 = isDisp;
      salvage.validateDisp();
    }
    break;
  }
  case GMK_TYPE_PRECIOUS: {
    const GmkPrecious &precious = static_cast<const GmkPrecious &>(gmk);
    if (isValidate) {
      precious.validateDisp();
    } else {
      precious.unknown74 = isDisp;
      precious.validateDisp();
    }
    break;
  }
  case GMK_TYPE_KIZUNA_TALK: {
    const GmkKizunaTalk &kizunaTalk = static_cast<const GmkKizunaTalk &>(gmk);
    if (isValidate) {
      kizunaTalk.validateDisp();
    } else {
      kizunaTalk.unknown54 = isDisp;
      kizunaTalk.validateDisp();
    }
    break;
  }
  case GMK_TYPE_JUMP: {
    const GmkJump &jump = static_cast<const GmkJump &>(gmk);
    if (isValidate) {
      jump.validateDisp();
    } else {
      jump.unknown79 = isDisp;
      jump.validateDisp();
    }
    break;
  }
  case GMK_TYPE_WARP: {
    const GmkWarp &warp = static_cast<const GmkWarp &>(gmk);
    if (isValidate) {
      isDisp = warp.unknown6d;
    }
    warp.unknown6d = isDisp;
    warp.validateDisp();
    break;
  }
  case GMK_TYPE_BLADE: {
    const GmkBlade &blade = static_cast<const GmkBlade &>(gmk);
    if (isValidate) {
      isDisp = blade.unknown55;
    }
    blade.unknown55 = isDisp;
    blade.validateDisp();
    break;
  }
  case GMK_TYPE_DMG_EFFECT: {
    const GmkDmgEffect &effect = static_cast<const GmkDmgEffect &>(gmk);
    if (isValidate) {
      isDisp = effect.unknown48;
    }
    effect.unknown48 = isDisp;
    effect.validateDisp();
    break;
  }
  case GMK_TYPE_DMG_SE: {
    const GmkDmgSe &se = static_cast<const GmkDmgSe &>(gmk);
    se.unknowne0 = isValidate ? se.unknowne0 : !isDisp;
    se.validateMute();
    break;
  }
  default:
    break;
  }
}

void GmkInstDispTraverserByBdatId::onTraverse(const AGmkBase &gmk) {
  if (!gmk.isValid()) {
    return;
  }
  if (unknown08 < 1 || unknown08 == gmk.m_createInfo.unknown18) {
    if (unknown0d) {
      unknown007(gmk, true, false);
    } else {
      unknown007(gmk, false, unknown0c);
    }
    unknown0e = true;
  }
}

void setDispByGmkType(GmkType type, bool isDisp) {
  GmkInstDispTraverserByBdatId traverser(0, isDisp, false);
  GmkManager::get()->traverseGmkInst(type, traverser);
}

void setDispByGmkTypeAndBdatId(GmkType type, int bdatId, bool isDisp) {
  GmkInstDispTraverserByBdatId traverser(bdatId, isDisp, false);
  GmkManager::get()->traverseGmkInst(type, traverser);
}

void setDispByGmkTypeAndGmkIdx(int gmkSet, GmkType type, u32 index, bool isDisp) {
  const AGmkBase *gmk = GmkManager::get()->findGmkInstByGmkInstIndex(gmkSet, type, index);
  if (gmk != nullptr) {
    unknown007(*gmk, false, isDisp);
  }
}

void validateDispByGmkType(GmkType type) {
  GmkInstDispTraverserByBdatId traverser(0, false, true);
  GmkManager::get()->traverseGmkInst(type, traverser);
}

} // namespace gmk

template mm::mtl::PtrSingleton<gmk::GmkManager>::~PtrSingleton();

// clang-format off
#include "gmk/gmk_base.cpp"
#include "gmk/gmk_gob_event_listener_impl.h" // IWYU pragma: keep
#include "gmk/gmk_acc.cpp"
// clang-format on

namespace gmk {

GmkBdat::GmkBdat(const CreateInfo *info) : unknown118(nullptr), unknown120(nullptr), unknown128(nullptr) {
  if (info != nullptr) {
    create(*info);
  }
}

void GmkBdat::seqWaitResourceLoaded(f32) {
  if (!unknown118->valid()) {
    return;
  }
  unknown120 = unknown118->getAssetData();
  if (unknown120 == nullptr || fw::BdatManager::isExistBdat(m_createInfo.unknown108)) {
    dispose();
    return;
  }
  fw::BdatManager::loadBdatFromMemory(m_createInfo.unknown108, unknown120);
  unknown128 = nullptr;
}

static unknown080 getInterestType() {
  GmkManager *manager = GmkManager::get();
  if (manager == nullptr) {
    return unknown080_1;
  }
  return manager->unknown198;
}

bool isInterestPosExist() {
  switch (getInterestType()) {
  case unknown080_0:
    return isPlayerExist();
  case unknown080_1:
    return isCameraExist();
  }
  return false;
}

bool isPlayerExist() { return gf::GfGameManager::getControlMover() != gf::unknown020; }

bool isCameraExist() { return ml::Scn::sys() != nullptr && ml::Scn::sys()->getCam(-1) != nullptr; }

const mm::Vec3 &getInterestPos() {
  switch (getInterestType()) {
  case unknown080_0:
    return getPlayerPos();
  case unknown080_1:
    return getCameraPos();
  }
  return mm::Vec3::zero;
}

const mm::Vec3 &getPlayerPos() { return gf::GfObjUtil::getObj(gf::GfGameManager::getControlMover())->getComponent<gf::GfComTransform>()->getPosition(); }

const mm::Vec3 &getCameraPos() { return ml::Scn::sys()->getCam(-1)->unknown70.m_front->unknown00.unknown10; }

bool isPlayerInDoor() { return gf::GfGameManager::isRoom(); }

gf::GF_OBJ_HANDLE *getPlayer() { return gf::GfGameManager::getControlMover(); }

bool toScreenPos(mm::Vec2 &screenPos, const mm::Vec3 &position) {
  mm::Vec3 screen;
  bool isOnScreen = ml::ScnCamUtil::getScreenPos(screen, ml::Scn::sys()->getCam(-1), position);
  screenPos.x = screen.x;
  screenPos.y = screen.y;
  return isOnScreen;
}

AGmkBase *getBindedGmkInst(gf::GF_OBJ_HANDLE *handle) {
  if (handle == gf::unknown020) {
    return nullptr;
  }
  gf::GfObjAcc acc(handle);
  if (!acc.isValid() || acc.isDestroy() || acc.testFlag(gf::OBJ_FLAG_UNKNOWN_17) || acc.getObj() == nullptr) {
    return nullptr;
  }
  return reinterpret_cast<AGmkBase *>(acc.getUserData(gf::OBJ_USER_DATA_UNKNOWN_0));
}

bool hasEyeBlink(const AGmkBase &gmk) {
  u8 *bdat = gmk.m_createBaseInfo.m_ownerGmkEnemyList->getBindedBdatFp();
  if (bdat != nullptr) {
    u16 motion = Bdat::getValCheck(bdat, "Mot", gmk.m_createInfo.unknown18, BDAT_TYPE_UNKNOWN_2);
    if (motion) {
      // The game tests the u16 as `and w8, w0, #0xffff; cbz w8` (0x71005e4f9c, a zero test of the i16 value, see GfAutoTalk::BdatInfo::create) and zero-extends it
      // again, `and w19, w0, #0xffff` (0x71005e4fa4), before the getFP call (0x71005e4fb0); the widened local places that extension. Without it clang extends once,
      // `and w2, w19, #0xffff`, as the getFlagVal argument after the getFP call (checked: no match, same instruction count).
      u32 motionId = motion;
      return Bdat::getFlagVal(Bdat::getFP("FLD_NpcMobMotionId"), "flag", motionId, "notEyeBlink") == 0;
    }
  }
  return false;
}

GmkType getBindedGmkInstType(gf::GF_OBJ_HANDLE *handle) {
  AGmkBase *gmk = getBindedGmkInst(handle);
  if (gmk == nullptr) {
    return GMK_TYPE_UNKNOWN_59;
  }
  return gmk->getGmkType();
}

void setEventDisp(gf::GF_OBJ_HANDLE *handle, bool isDisp) {
  gf::GfObjAcc acc(handle);
  if (acc.isValid()) {
    acc.setDisp(gf::OBJDISP_UNKNOWN_3, isDisp);
  }
}

bool getGobPosRot(mm::Vec3 &position, mm::Quat &rotation, gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  if (!acc.isValidTransform()) {
    return false;
  }
  fw::Transform transform = acc.getWorldTransformNoSync();
  position = transform.unknown00;
  rotation = transform.unknown10;
  return true;
}

bool isModelRendered(gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  gf::GfObj *obj = acc.getObj();
  if (obj == nullptr) {
    return false;
  }
  gf::GfComModel *model = obj->getComponent<gf::GfComModel>();
  if (model == nullptr) {
    return false;
  }
  return model->isRender();
}

// Nothing calls this function in the binary: GmkClimbing::updateIcon (0x710061d414) and GmkMapGimmick::seqUpdate (0x710060ec64) inline its body. The call costs 275
// against the inline threshold 275 (-Rpass-analysis=inline), wherever the function is defined in the unit (before or after its callers, with isCameraExist and
// getCameraPos before or after it), so a call compiles to 17 instructions in updateIcon against the game's 59; defining it inline would inline it but stop emitting
// this copy (0x71005e4344, 51 instructions, matching). updateIcon therefore writes the body out again (ruling 8, see there).
bool isPointBehindGround(const mm::Vec3 &position) {
  if (isCameraExist()) {
    fw::TColiCheckResult<256> result;
    // The game stores the result members in the order of clear() (0x71005e4388 to 0x71005e4398), not in the one of the constructor, which
    // the other functions build the result with (0x71005d8bb8 to 0x71005d8bc4); the constructor alone, with the camera test written as an
    // early return or the declarations in another order, keeps the constructor's order.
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

bool isNaviMeshExist(const mm::Vec3 &position) {
  mm::Vec3 result;
  return fw::NaviUtil::testNaviColi(result, position, 2.0f, 2.0f);
}

bool getYSnapPos(mm::Vec3 &result, const mm::Vec3 &position, f32 distance, const fw::ColiCheckConfig &config) {
  fw::TColiCheckResult<256> hitResult;
  // The game stores the size, isHit and hitCount in this order (0x71005e4588 to 0x71005e4598), as the explicit clear() does: the constructor alone gives another
  // order (see isPointBehindGround).
  hitResult.clear();
  mm::Vec3 end;
  end.x = position.x;
  end.z = position.z;
  end.y = position.y - distance;
  fw::ColiCheck::testLineChara(hitResult, position, end, config);
  if (!hitResult.isHit) {
    return false;
  }
  f32 nearestDistanceSq = 1e12f;
  u32 num = hitResult.getCount();
  for (u32 i = 0; i < num; i++) {
    if (hitResult.getNormal(i).y < 0.0f) {
      continue;
    }
    const mm::Vec3 &hit = hitResult.getPosition(i);
    f32 dx = hit.x - position.x;
    f32 dy = hit.y - position.y;
    f32 dz = hit.z - position.z;
    f32 distanceSq = dx * dx + dy * dy + dz * dz;
    if (distanceSq < nearestDistanceSq) {
      result = hit;
      nearestDistanceSq = distanceSq;
    }
  }
  return nearestDistanceSq < 1e12f;
}

bool getYSnapPosRot(mm::Vec3 &position, mm::Quat &rotation, const mm::Vec3 &start, f32 distance) {
  fw::TColiCheckResult<256> result;
  // Same stores as the other overload (0x71005e476c to 0x71005e477c).
  result.clear();
  mm::Vec3 end;
  end.x = start.x;
  end.z = start.z;
  end.y = start.y - distance;
  fw::ColiCheckConfig config;
  config.unknown14 = true;
  config.unknown10 = 2;
  config.unknown04 = 0x80000020;
  config.unknown00 = 9;
  fw::ColiCheck::testLineChara(result, start, end, config);
  if (!result.isHit) {
    return false;
  }
  u32 num = result.getCount();
  if (num == 0) {
    return false;
  }
  const mm::Vec3 *nearestPosition = nullptr;
  const mm::Vec3 *nearestNormal = nullptr;
  f32 nearestDistanceSq = 1e12f;
  for (u32 i = 0; i < num; i++) {
    const mm::Vec3 &normal = result.getNormal(i);
    if (normal.y < 0.0f) {
      continue;
    }
    const mm::Vec3 &hit = result.getPosition(i);
    f32 dx = hit.x - start.x;
    f32 dy = hit.y - start.y;
    f32 dz = hit.z - start.z;
    f32 distanceSq = dx * dx + dy * dy + dz * dz;
    if (distanceSq < nearestDistanceSq) {
      nearestPosition = &hit;
      nearestNormal = &normal;
      nearestDistanceSq = distanceSq;
    }
  }
  if (nearestNormal == nullptr || nearestPosition == nullptr) {
    return false;
  }
  position = *nearestPosition;
  f32 angle = mm::acos(mm::Vec3::unitY.unknown005(*nearestNormal));
  mm::Vec3 axis;
  axis.x = mm::Vec3::unitY.y * nearestNormal->z - mm::Vec3::unitY.z * nearestNormal->y;
  axis.y = mm::Vec3::unitY.z * nearestNormal->x - nearestNormal->z * mm::Vec3::unitY.x;
  axis.z = nearestNormal->y * mm::Vec3::unitY.x - mm::Vec3::unitY.y * nearestNormal->x;
  if (!axis.unknown003()) {
    // The game normalises the axis twice, two full blocks (0x71005e4a04 to 0x71005e4a58 and 0x71005e4a5c to 0x71005e4ab8). Nothing in mm_math builds a quaternion from
    // an axis and an angle (mm_quat.h only has the rotation about y and the Euler angles), and a file-local helper that takes the axis by value, normalises it
    // and returns the quaternion does not match (the fmul operands at 0x71005e4ae4 are swapped).
    axis.unknown001();
    axis.unknown001();
    f32 sine = sinf(angle * 0.5f);
    f32 cosine = cosf(angle * 0.5f);
    // The game multiplies in the order x, y, z (fmul at 0x71005e4ae4, 0x71005e4aec, 0x71005e4af0), then stores z, w, x, y (stp at 0x71005e4af4 and 0x71005e4af8). The
    // expressions in the stores (z, w, x, y or x, y, z, w), a Vec3 product and a Quat temporary do not match (another instruction order).
    f32 x = axis.x * sine;
    f32 y = axis.y * sine;
    f32 z = axis.z * sine;
    rotation.z = z;
    rotation.w = cosine;
    rotation.x = x;
    rotation.y = y;
  } else {
    rotation = mm::Quat::identity;
  }
  return true;
}

void reqDrawCmnMsg(u32 messageId) {
  gf::MenuCommonWindowParam param;
  param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_FLD_HELPMS);
  param.unknown18 = messageId;
  gf::GfPlayFactory::createCommonMessage(param);
}

int getCapaOfGmkDmgPhantomTargetInfo() {
  int capacity = gf::GfObjManager::getGfObjCapacity(gf::OBJECT_TYPE_ENEMY);
  return capacity > 0 ? capacity + 3 : 3;
}

bool isGfObjNumFull(u32 objectType) {
  int capacity = gf::GfObjManager::getGfObjCapacity(objectType);
  if (capacity <= 0) {
    return false;
  }
  return capacity <= gf::GfObjManager::getObjectNum(objectType);
}

bool isInBattle() { return gf::GfGameManager::isBattle(); }

bool isInMapJumpWithLoadingSaveData() { return gf::GfGameManager::isMapjumpWithSaveData(); }

f32 getMobPopDistSq() {
  const gf::GfFieldGimmick *gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
  if (gimmick == nullptr) {
    return 1e12f;
  }
  return gimmick->m_mobSlotManager.unknown528;
}

void resetMobPopDistSq() {
  gf::GfFieldGimmick *gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
  if (gimmick == nullptr) {
    return;
  }
  gimmick->m_mobSlotManager.unknown420.clear();
  gimmick->m_mobSlotManager.unknown528 = 1e12f;
}

bool addFailedPopDistSq(f32 distSq) {
  gf::GfFieldGimmick *gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
  if (gimmick == nullptr) {
    return false;
  }
  return gimmick->m_mobSlotManager.addFailedPopDistSq(distSq);
}

u32 getBindedFsId(const AGmkBase &gmk) {
  GmkType type = gmk.getGmkType();
  if (type == GMK_TYPE_TBOX) {
    const GmkTbox &tbox = static_cast<const GmkTbox &>(gmk);
    const char *column = "FSID";
    if (tbox.getBdatInfo()->unknown02 && tbox.getProgress() == GmkTbox::PROGRESS_UNKNOWN_0) {
      column = "FSID2";
    }
    return Bdat::getValCheck(gmk.getBindedBdatFp(), column, gmk.m_createInfo.unknown18, BDAT_TYPE_UNKNOWN_2);
  }
  if (type == GMK_TYPE_JUMP || type == GMK_TYPE_WARP || type == GMK_TYPE_MAP_GIMMICK) {
    return Bdat::getValCheck(gmk.getBindedBdatFp(), "FSID", gmk.m_createInfo.unknown18, BDAT_TYPE_UNKNOWN_2);
  }
  return 0;
}

bool isMapJumpingWithSaveData() {
  const gf::GfFieldGimmick *gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
  if (gimmick == nullptr) {
    return false;
  }
  return gimmick->unknownfe40;
}

void setOpenMainMenuEnable(bool isEnable) { gf::GfGameManager::setStopMainMenuOpenForGimmick(!isEnable); }

void createMenuObj(gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  gf::GfObj *obj = acc.getObj();
  if (obj == nullptr) {
    return;
  }
  gf::GfComBehaviorGmk *behavior = obj->getComponent<gf::GfComBehaviorGmk>();
  if (behavior != nullptr) {
    behavior->createMenuObj();
  }
}

u32 GmkTbox::getProgress() const { return gf::GfGameFlag::getLocal(2, m_createInfo.unknown18 + GAME_FLAG_UNKNOWN_31765); }

u32 getBdatIdOfQuestTargetIcon(gf::GF_OBJ_HANDLE *handle, u16 iconType) {
  if (handle == gf::unknown020) {
    return 0xffffffff;
  }
  gf::GfObjAcc acc(handle);
  if (!acc.isValid() || acc.isDestroy() || acc.testFlag(gf::OBJ_FLAG_UNKNOWN_17) || acc.getObj() == nullptr) {
    return 0xffffffff;
  }
  gf::QuestID questId = {iconType, 0};
  return getBdatIdOfQuestTargetIcon(gf::GfQuestTarget::getIconType(handle, questId));
}

u32 getBdatIdOfQuestTargetIcon(u32 iconType) {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_FLD_WILDCARD_DATA);
  switch (iconType) {
  case 1:
    return Bdat::getValCheck(bdat, 1, 0xf, BDAT_TYPE_UNKNOWN_2).valueU16;
  case 2:
    return Bdat::getValCheck(bdat, 1, 0x10, BDAT_TYPE_UNKNOWN_2).valueU16;
  case 3:
    return Bdat::getValCheck(bdat, 1, 0x11, BDAT_TYPE_UNKNOWN_2).valueU16;
  case 4:
    return Bdat::getValCheck(bdat, 1, 0x12, BDAT_TYPE_UNKNOWN_2).valueU16;
  case 6:
    return Bdat::getValCheck(bdat, 1, 0x13, BDAT_TYPE_UNKNOWN_2).valueU16;
  default:
    return 0xffffffff;
  }
}

bool isEnemyPopCondOfQuestMatched(u16 enemy) {
  int remain = gf::GfQuestUtil::getEnemyPopRemainNumber(enemy);
  if (remain < 0) {
    return true;
  }
  if (remain == 0) {
    return false;
  }
  return remain > static_cast<int>(gf::GfGameUtil::getObjNumberByEnArrangeId(enemy));
}

bool canDepop(gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  gf::GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    if (obj->unknown28 == gf::OBJECT_TYPE_ENEMY) {
      if (acc.isBattle()) {
        return false;
      }
    } else if (obj->unknown28 == gf::OBJECT_TYPE_NPC) {
      gf::GfComBehaviorNpc *behavior = obj->getComponent<gf::GfComBehaviorNpc>();
      if (behavior != nullptr && behavior->unknown100) {
        return false;
      }
    }
  }
  return true;
}

bool canPopSquadMember(gf::GF_OBJ_HANDLE *handle) {
  if (gf::GfGameUtil::isGameObjWait(handle)) {
    return false;
  }
  gf::GfObjAcc acc(handle);
  if (acc.isValidTransform() && !acc.isDestroy() && !acc.testFlag(gf::OBJ_FLAG_UNKNOWN_17)) {
    gf::GfObj *obj = acc.getObj();
    if (obj == nullptr) {
      return false;
    }
    gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
    if (behavior != nullptr) {
      return behavior->getStateId() != gf::enemy::STATE_ID_UNKNOWN_13;
    }
  }
  return false;
}

bool isEnemyHoming(gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  gf::GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
    if (behavior != nullptr) {
      return behavior->getStateId() == gf::enemy::STATE_ID_UNKNOWN_13;
    }
  }
  return false;
}

void applyLodFade(u16 lodId, bool isImmediate) {
  const gf::GfFieldLod::BdatInfo *info = gf::GfFieldLod::get()->findBdatInfo(lodId);
  if (info == nullptr) {
    return;
  }
  if (info->unknown04 > 0.0f) {
    gf::GfFieldLod::get()->setFade(lodId, true, isImmediate);
  } else if (info->unknown08 > 0.0f) {
    gf::GfFieldLod::get()->setFade(lodId, false, isImmediate);
  }
}

u32 getDefeatedNum(int enemy) { return gf::GfDataEnemy::getEnemySuppress(enemy); }

void disposeGobInst(gf::GF_OBJ_HANDLE *handle, f32 fadeTime) {
  gf::GfObjAcc acc(handle);
  if (acc.getObj() == nullptr || acc.isDestroy() || acc.testFlag(gf::OBJ_FLAG_UNKNOWN_17)) {
    return;
  }
  gf::SCOM_DESTROY_GAME_OBJ::create(handle, fadeTime, 0);
}

void disposeGobInstWithAttr(gf::GF_OBJ_HANDLE *handle, u32 attribute, f32 fadeTime) {
  gf::GfObjAcc acc(handle);
  if (acc.getObj() == nullptr || acc.isDestroy() || acc.testFlag(gf::OBJ_FLAG_UNKNOWN_17)) {
    return;
  }
  gf::SCOM_DESTROY_GAME_OBJ::create(handle, fadeTime, attribute);
}

bool canObtainPreciousItem() { return gf::GfGameManager::isEnableGetFieldPrecious(); }

bool canCreateBattleLock() { return gf::GfGameManager::isEnableCreateBattleLock(); }

bool canDisposeBattleLock() {
  if (gf::GfDataUtil::getScenarioFlag() == SCENARIO_FLAG_UNKNOWN_7039) {
    return !gf::GfGameManager::isBattle();
  }
  return true;
}

const char *debugGetGmkTypeName(GmkType type) { return "(null)"; }

const char *debugGetShapeTypeName(ShapeType type) { return "(null)"; }

const char *debugGetGmkFileName(const AGmkBase &gmk) { return "(null)"; }

const char *debugGetGmkBdatRowName(const AGmkBase &gmk) { return "(null)"; }

const char *debugGetGmkBdatSheetName(const AGmkBase &gmk) { return "(null)"; }

static bool s_isScriptStart = false;
static bool s_isScriptEnd = false;
static int s_scriptStartId = -1;

GmkScript::GmkScript(const CreateInfo *info) : unknown30(nullptr) {
  if (info != nullptr) {
    m_createInfo = *info;
  }
}

void GmkScript::create(const CreateInfo &info) {
  endScript();
  m_createInfo = info;
}

void GmkScript::vmSetStartId(int id) { s_scriptStartId = id; }

int GmkScript::vmGetStartId() { return s_scriptStartId; }

bool GmkScript::isScriptStart() { return s_isScriptStart; }

bool GmkScript::isScriptEnd() { return s_isScriptEnd; }

bool GmkScript::isScriptExecuting() {
  const fw::ScriptManager *manager = fw::ScriptManager::get();
  return manager->unknown20[gf::SCRIPT_SLOT_UNKNOWN_1].isActive();
}

const char *GmkScript::getExecutingScriptName() {
  const fw::ScriptManager *manager = fw::ScriptManager::get();
  return manager->unknown20[gf::SCRIPT_SLOT_UNKNOWN_1].unknown118.c_str();
}

void GmkScript::vmBeginScript() {
  s_isScriptStart = true;
  s_isScriptEnd = false;
}

void GmkScript::vmEndScript() {
  s_isScriptStart = false;
  s_isScriptEnd = true;
}

void GmkScript::dispose() { endScript(); }

void GmkScript::endScript() {
  if (unknown30) {
    unknown30 = nullptr;
    vmEndScript();
    vmSetStartId(-1);
  }
}

void GmkScript::beginScript() {
  if (isScriptExecuting()) {
    return;
  }
  endScript();
  fw::ScriptManager::get()->loadScript(gf::SCRIPT_SLOT_UNKNOWN_1, m_createInfo.unknown00.c_str(), FILE_PRIO_UNKNOWN_7);
  vmSetStartId(m_createInfo.unknown24);
  fw::ScriptManager::get()->unknown20[gf::SCRIPT_SLOT_UNKNOWN_1].start();
  vmBeginScript();
  unknown30 = &GmkScript::seqWaitEndScript;
}

void GmkScript::seqWaitEndScript(f32) {
  const fw::ScriptManager *manager = fw::ScriptManager::get();
  if (!manager->unknown20[gf::SCRIPT_SLOT_UNKNOWN_1].isFinish()) {
    endScript();
  }
}

void GmkScript::update(f32 deltaTime) {
  if (unknown30) {
    (this->*unknown30)(deltaTime);
  }
}

void GmkPhantomSimple::CreateInfo::validateByAGmkBase(const AGmkBase &gmk) {
  u32 shapeType = gmk.m_createBaseInfo.unknown10->unknown0c;
  if (shapeType == SHAPE_TYPE_UNKNOWN_1) {
    // Inferred: a point shape has no phantom; the game only reads the list create info, likely for a stripped debug message.
    gmk.m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo();
    return;
  }
  unknown00 = unknown006[shapeType];
  unknown10 = gmk.m_createBaseInfo.m_xform->unknown00;
  unknown20 = gmk.m_createBaseInfo.m_xform->unknown10;
  switch (unknown00) {
  case GmkPhantom::SHAPE_TYPE_UNKNOWN_1:
    unknown30[0] = gmk.m_createBaseInfo.m_xform->unknown20.x * 0.5f;
    if (unknown30[0] < 0.0f) {
      unknown30[0] = -unknown30[0];
    }
    break;
  case GmkPhantom::SHAPE_TYPE_UNKNOWN_2:
    unknown30[0] = gmk.m_createBaseInfo.m_xform->unknown20.y;
    unknown30[1] = gmk.m_createBaseInfo.m_xform->unknown20.x * 0.5f;
    for (u32 i = 0; i < 2; i++) {
      if (unknown30[i] < 0.0f) {
        unknown30[i] = -unknown30[i];
      }
    }
    break;
  case GmkPhantom::SHAPE_TYPE_UNKNOWN_3:
    unknown30[0] = gmk.m_createBaseInfo.m_xform->unknown20.x * 0.5f;
    unknown30[1] = gmk.m_createBaseInfo.m_xform->unknown20.y * 0.5f;
    unknown30[2] = gmk.m_createBaseInfo.m_xform->unknown20.z * 0.5f;
    for (u32 i = 0; i < 3; i++) {
      if (unknown30[i] < 0.0f) {
        unknown30[i] = -unknown30[i];
      }
    }
    break;
  default:
    break;
  }
}

GmkPhantomSimple::GmkPhantomSimple(const CreateInfo *info) : unknown50(nullptr) {
  if (info != nullptr) {
    create(*info);
  }
}

void GmkPhantomSimple::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  fw::ColiPhantomInfo coliInfo;
  coliInfo.unknown04 = fw::COLI_TYPE_UNKNOWN_0;
  coliInfo.unknown14 = 0x100000;
  switch (info.unknown00) {
  case GmkPhantom::SHAPE_TYPE_UNKNOWN_1: {
    fw::unknown131 shape(info.unknown30[0]);
    coliInfo.unknown80 = &shape;
    unknown50 = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
    break;
  }
  case GmkPhantom::SHAPE_TYPE_UNKNOWN_2: {
    fw::unknown132 shape(info.unknown30[0], info.unknown30[1]);
    shape.unknown0c = false;
    coliInfo.unknown80 = &shape;
    unknown50 = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
    break;
  }
  case GmkPhantom::SHAPE_TYPE_UNKNOWN_3: {
    fw::unknown133 shape(mm::Vec3(info.unknown30[0], info.unknown30[1], info.unknown30[2]));
    shape.unknown10.unknown10 = false;
    coliInfo.unknown80 = &shape;
    unknown50 = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
    break;
  }
  default:
    break;
  }
  mm::Mat44 matrix;
  matrix.unknown011(info.unknown20);
  matrix.unknown025(info.unknown10);
  unknown50->setMatrix(matrix);
}

void GmkPhantomSimple::dispose() {
  if (unknown50 != nullptr) {
    unknown50->setColiUserData(nullptr);
    unknown50->setListener(nullptr);
  }
  mm::mtl::safeRelease(unknown50);
  m_createInfo = CreateInfo();
}

GmkPhantom::GmkPhantom(const CreateInfo *info) : unknown70(nullptr), unknown78(nullptr), unknown80(false), unknown81(false), unknown82(false), unknown83(false) {
  if (info != nullptr) {
    create(*info);
  }
  GmkPhantomManager::get()->addGmkPhantom(this);
}

void GmkPhantom::create(const AGmkBase &gmk, IGmkPhantomEventListener *listener, bool isCheckParty) {
  CreateInfo info;
  u32 shapeType = gmk.m_createBaseInfo.unknown10->unknown0c;
  if (shapeType == SHAPE_TYPE_UNKNOWN_1) {
    gmk.m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo();
    return;
  }
  info.unknown00 = unknown006[shapeType];
  info.unknown10 = gmk.m_createBaseInfo.m_xform->unknown00;
  info.unknown20.x = gmk.m_createBaseInfo.m_xform->unknown10.x;
  info.unknown20.y = gmk.m_createBaseInfo.m_xform->unknown10.y;
  info.unknown20.z = gmk.m_createBaseInfo.m_xform->unknown10.z;
  switch (info.unknown00) {
  case SHAPE_TYPE_UNKNOWN_1:
    info.unknown30.x = gmk.m_createBaseInfo.m_xform->unknown20.x * 0.5f;
    if (info.unknown30.x < 0.0f) {
      info.unknown30.x = -info.unknown30.x;
    }
    break;
  case SHAPE_TYPE_UNKNOWN_2:
    info.unknown30.x = gmk.m_createBaseInfo.m_xform->unknown20.y;
    info.unknown30.y = gmk.m_createBaseInfo.m_xform->unknown20.x * 0.5f;
    if (info.unknown30.x < 0.0f) {
      info.unknown30.x = -info.unknown30.x;
    }
    if (info.unknown30.y < 0.0f) {
      info.unknown30.y = -info.unknown30.y;
    }
    break;
  case SHAPE_TYPE_UNKNOWN_3:
    info.unknown30.x = gmk.m_createBaseInfo.m_xform->unknown20.x * 0.5f;
    info.unknown30.y = gmk.m_createBaseInfo.m_xform->unknown20.y * 0.5f;
    info.unknown30.z = gmk.m_createBaseInfo.m_xform->unknown20.z * 0.5f;
    if (info.unknown30.x < 0.0f) {
      info.unknown30.x = -info.unknown30.x;
    }
    if (info.unknown30.y < 0.0f) {
      info.unknown30.y = -info.unknown30.y;
    }
    if (info.unknown30.z < 0.0f) {
      info.unknown30.z = -info.unknown30.z;
    }
    break;
  default:
    break;
  }
  info.m_iGmkPhantomEventListener = listener;
  info.unknown48 = isCheckParty;
  create(info);
  unknown70 = gmk.m_createBaseInfo.unknown10->unknown00;
}

void GmkPhantom::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  fw::ColiPhantomInfo coliInfo;
  coliInfo.unknown04 = fw::COLI_TYPE_UNKNOWN_0;
  coliInfo.unknown14 = 0x100000;
  coliInfo.m_coliUserData = this;
  switch (info.unknown00) {
  case SHAPE_TYPE_UNKNOWN_1: {
    fw::unknown131 shape(info.unknown30.x);
    coliInfo.unknown80 = &shape;
    unknown78 = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
    break;
  }
  case SHAPE_TYPE_UNKNOWN_2: {
    fw::unknown132 shape(info.unknown30.x, info.unknown30.y);
    shape.unknown0c = false;
    coliInfo.unknown80 = &shape;
    unknown78 = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
    break;
  }
  case SHAPE_TYPE_UNKNOWN_3: {
    fw::unknown133 shape(mm::Vec3(info.unknown30.x, info.unknown30.y, info.unknown30.z));
    shape.unknown10.unknown10 = false;
    coliInfo.unknown80 = &shape;
    unknown78 = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
    break;
  }
  default:
    break;
  }
  mm::Mat44 matrix;
  matrix.unknown011(info.unknown20);
  matrix.unknown025(info.unknown10);
  unknown78->setMatrix(matrix);
}

GmkPhantom::~GmkPhantom() {
  if (GmkPhantomManager::get() != nullptr) {
    GmkPhantomManager::get()->removeGmkPhantom(this);
  }
  dispose();
}

void GmkPhantom::dispose() {
  if (unknown78 != nullptr) {
    unknown78->setColiUserData(nullptr);
    unknown78->setListener(nullptr);
  }
  unknown83 = false;
  mm::mtl::safeRelease(unknown78);
  unknown70 = nullptr;
}

void GmkPhantom::update(const GmkPhantomCheckResults &results) {
  if (unknown78 == nullptr) {
    return;
  }
  unknown81 = false;
  unknown82 = false;
  size_t resultNum = m_createInfo.unknown48 ? results.size() : 1;
  int resultIndex = -1;
  int hitIndex = -1;
  for (int i = 0; i < resultNum; i++) {
    const fw::TColiCheckResult<256> &result = results[i];
    u32 hitNum = result.getCount();
    for (u32 j = 0; j < hitNum; j++) {
      fw::ColiUserData *userData = result.hits[j].object->m_coliUserData;
      GmkPhantom *phantom = nullptr;
      if (userData != nullptr && userData->getRTTI()->isKindOf(&m_rtti)) {
        phantom = static_cast<GmkPhantom *>(userData);
      }
      if (phantom == this) {
        resultIndex = i;
        hitIndex = j;
        break;
      }
    }
    if (hitIndex >= 0) {
      break;
    }
  }
  bool isHit = hitIndex >= 0;
  if (unknown80 != isHit) {
    unknown80 = isHit;
    if (isHit) {
      unknown81 = true;
    } else {
      unknown82 = true;
    }
  }
  if (unknown81) {
    unknown83 = true;
    if (m_createInfo.m_iGmkPhantomEventListener != nullptr) {
      IGmkPhantomEventListener::OnEnterInfo info = {this, &results[resultIndex], hitIndex};
      m_createInfo.m_iGmkPhantomEventListener->onEnterPhantom(info);
    }
  }
  if (unknown82) {
    unknown83 = false;
    if (m_createInfo.m_iGmkPhantomEventListener != nullptr) {
      IGmkPhantomEventListener::OnLeaveInfo info = {this};
      m_createInfo.m_iGmkPhantomEventListener->onLeavePhantom(info);
    }
  }
}

void GmkPhantomManager::addGmkPhantom(GmkPhantom *phantom) { unknown08.push_back(phantom); }

void GmkPhantomManager::removeGmkPhantom(GmkPhantom *phantom) {
  if (phantom != nullptr) {
    unknown08.erase(phantom);
  }
}

void GmkPhantomManager::update(f32 deltaTime) {
  // The game computes &unknown20 once, before the clear loop, and reuses it for the first test and for the phantom loop (0x71005dc67c: x20 = this + 0x20). Written as
  // a reference to the member, the address dominates the whole function; with unknown20 named at each use the phantom loop is rotated with a guard (119 instructions
  // against the game's 115), where the game's is unrotated.
  GmkPhantomCheckResults &results = unknown20;
  for (u32 i = 0; i < 3; i++) {
    results[i].clear();
  }
  {
    gf::GfObjAcc acc(gf::GfGameManager::getControlMover());
    if (acc.isValidTransform()) {
      const mm::Vec3 &position = acc.getWorldTransform().unknown00;
      fw::ColiCheckConfig config;
      config.unknown14 = true;
      config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_1;
      config.unknown04 = 0x100000;
      config.unknown10 = 0;
      fw::ColiCheck::testSpherePhantom(results[0], position, 0.0f, config);
    }
  }
  for (u32 i = 1; i < 3; i++) {
    gf::GfObjAcc acc(gf::GfGameParty::getHandleDriver(i));
    if (acc.isValidTransform()) {
      const mm::Vec3 &position = acc.getWorldTransform().unknown00;
      fw::ColiCheckConfig config;
      config.unknown14 = true;
      config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_1;
      config.unknown04 = 0x100000;
      config.unknown10 = 0;
      fw::ColiCheck::testSpherePhantom(results[i], position, 0.0f, config);
    }
  }
  for (mm::mtl::IntrusiveList<GmkPhantom>::iterator it = unknown08.begin(); it != unknown08.end(); ++it) {
    it.get()->update(results);
  }
}

GmkPhantomManager::GmkPhantomManager() {}

GmkPhantomManager::~GmkPhantomManager() {}

} // namespace gmk

// GmkForm follows GmkPhantomManager in the game (0x71005e7b10 to 0x71005e8208).
// clang-format off
#include "gmk/gmk_form.cpp"
#include "gmk/gmk_ctrl_vol_se.cpp"
// clang-format on

namespace gmk {

ScenarioFlagCond::ScenarioFlagCond(const CBdatWrapper &bdat, int id, const AGmkBase &gmk) {
  u16 scenarioFlagMin = bdat.getValCheck("ScenarioFlagMin", id, BDAT_TYPE_UNKNOWN_2);
  u16 scenarioFlagMax = bdat.getValCheck("ScenarioFlagMax", id, BDAT_TYPE_UNKNOWN_2);
  if (scenarioFlagMax >= scenarioFlagMin) {
    unknown00 = scenarioFlagMin;
    unknown02 = scenarioFlagMax;
  }
}

ScenarioFlagCond::ScenarioFlagCond(const CBdatWrapper &bdat, int id, const char *prefix) {
  u16 scenarioFlagMin;
  u16 scenarioFlagMax;
  if (prefix == nullptr) {
    scenarioFlagMin = bdat.getValCheck("ScenarioFlagMin", id, BDAT_TYPE_UNKNOWN_2);
    scenarioFlagMax = bdat.getValCheck("ScenarioFlagMax", id, BDAT_TYPE_UNKNOWN_2);
  } else {
    mm::mtl::FixStr<32> name;
    name.format("%s%s", prefix, "ScenarioFlagMin");
    scenarioFlagMin = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_2);
    name.format("%s%s", prefix, "ScenarioFlagMax");
    scenarioFlagMax = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_2);
  }
  if (scenarioFlagMax >= scenarioFlagMin) {
    unknown00 = scenarioFlagMin;
    unknown02 = scenarioFlagMax;
  }
}

bool ScenarioFlagCond::isMatch() const {
  u16 scenarioFlag = gf::GfDataUtil::getScenarioFlag();
  return unknown00 <= scenarioFlag && scenarioFlag <= unknown02;
}

QuestFlagCond::QuestFlagCond(const CBdatWrapper &bdat, int id, const AGmkBase &gmk) {
  u16 questFlag = bdat.getValCheck("QuestFlag", id, BDAT_TYPE_UNKNOWN_2);
  u8 questFlagMin = bdat.getValCheck("QuestFlagMin", id, BDAT_TYPE_UNKNOWN_1);
  u8 questFlagMax = bdat.getValCheck("QuestFlagMax", id, BDAT_TYPE_UNKNOWN_1);
  if (questFlagMax >= questFlagMin) {
    unknown00 = questFlag;
    unknown02 = questFlagMin;
    unknown03 = questFlagMax;
  }
}

QuestFlagCond::QuestFlagCond(const CBdatWrapper &bdat, int id, const char *prefix) {
  u16 questFlag;
  u8 questFlagMin;
  u8 questFlagMax;
  if (prefix == nullptr) {
    questFlag = bdat.getValCheck("QuestFlag", id, BDAT_TYPE_UNKNOWN_2);
    questFlagMin = bdat.getValCheck("QuestFlagMin", id, BDAT_TYPE_UNKNOWN_1);
    questFlagMax = bdat.getValCheck("QuestFlagMax", id, BDAT_TYPE_UNKNOWN_1);
  } else {
    mm::mtl::FixStr<32> name;
    name.format("%s%s", prefix, "QuestFlag");
    questFlag = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_2);
    name.format("%s%s", prefix, "QuestFlagMin");
    questFlagMin = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_1);
    name.format("%s%s", prefix, "QuestFlagMax");
    questFlagMax = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_1);
  }
  if (questFlagMax >= questFlagMin) {
    unknown00 = questFlag;
    unknown02 = questFlagMin;
    unknown03 = questFlagMax;
  }
}

bool QuestFlagCond::isMatch() const {
  u8 state = gf::GfQuestInfo::getState(gf::toQuestID(unknown00));
  return (unknown02 <= state) & (state <= unknown03);
}

bool DistHvCond::isMatch(const mm::Vec3 &position) const {
  if (!isInterestPosExist()) {
    return false;
  }
  const mm::Vec3 &interestPos = getInterestPos();
  f32 y = interestPos.y - position.y;
  f32 verticalSq = y * y;
  if (unknown04 < verticalSq) {
    return false;
  }
  f32 x = interestPos.x - position.x;
  f32 z = interestPos.z - position.z;
  f32 horizontalSq = x * x + z * z;
  if (unknown00 < horizontalSq) {
    return false;
  }
  return true;
}

void DistHvCond::debugDraw(const mm::Vec3 &position, const mm::Col4 &color) const {
  f32 horizontalDist = sqrtf(unknown00);
  f32 verticalDist = sqrtf(unknown04);
  mm::Mat44 matrix;
  matrix.unknown007(position);
  fw::debug::drawCylinder(matrix, verticalDist + verticalDist, horizontalDist, color, 8);
}

void DistCond::debugDraw(const mm::Vec3 &position, const mm::Col4 &color) const {
  mm::Mat44 matrix;
  matrix.unknown007(position);
  fw::debug::drawSphere(matrix, sqrtf(unknown00), color, 12);
}

bool DistCond::isMatch(f32 distSq, const mm::Vec3 &position) {
  if (!isInterestPosExist()) {
    return false;
  }
  const mm::Vec3 &interestPos = getInterestPos();
  f32 x = interestPos.x - position.x;
  f32 y = interestPos.y - position.y;
  f32 z = interestPos.z - position.z;
  if (x * x + y * y + z * z > distSq) {
    return false;
  }
  return true;
}

bool TimeCond::isMatch() const {
  bool isMatched = false;
  if (gf::GfFieldTime::get() != nullptr) {
    isMatched = (gf::GfFieldTime::get()->getTimeRangeBits() & unknown08) != 0;
  }
  return isMatched;
}

bool WeatherCond::isMatch() const { return (gf::GfFieldWeather::getCurrentMapWeatherBit(false) & unknown08) != 0; }

bool CloudCond::isMatch() const {
  int cloudSea = gf::GfFieldWeather::getCurrentCloudSea();
  if (unknown08 == TYPE_UNKNOWN_0) {
    return cloudSea == 0;
  }
  if (unknown08 == TYPE_UNKNOWN_1) {
    return cloudSea == 1;
  }
  return false;
}

bool InOutDoorCond::isMatch() const {
  if (unknown08 && unknown09) {
    return true;
  }
  if (gf::GfGameManager::isRoom()) {
    return unknown08;
  }
  return unknown09;
}

bool GameFlagCond::isMatch(u32 value) const {
  switch (unknown08) {
  case 1:
    return gf::GfGameFlag::getLocal(1, unknown0c) == value;
  case 2:
    return gf::GfGameFlag::getLocal(2, unknown0c) == value;
  case 3:
    return gf::GfGameFlag::getLocal(4, unknown0c) == value;
  case 4:
    return gf::GfGameFlag::getLocal(8, unknown0c) == value;
  case 5:
    return gf::GfGameFlag::getLocal(16, unknown0c) == value;
  case 6:
    return gf::GfGameFlag::getLocal(32, unknown0c) == value;
  }
  return false;
}

PopPosSafeCond::PopPosSafeCond(const CreateInfo *info) : unknown20(false) {
  if (info != nullptr) {
    create(*info);
  }
}

bool getWaterHeight(f32 &height, const mm::Vec3 &position, f32 range) {
  fw::TColiCheckResult<256> result;
  // Same stores as getYSnapPos (0x71005e4b84 to 0x71005e4b8c): the explicit clear().
  result.clear();
  mm::Vec3 start = position;
  start.y += range * 0.5f;
  mm::Vec3 end = position;
  end.y -= range * 0.5f;
  fw::ColiCheckConfig config;
  config.unknown00 = 9;
  config.unknown10 = 1;
  if (!fw::ColiCheck::testLineChara(result, start, end, config)) {
    return false;
  }
  if (result.getMaterial(0).unknown00 != 1) {
    return false;
  }
  height = result.getPosition(0).y;
  return true;
}

bool isWaterHeightCondMatchedOfEnemy(const mm::Vec3 &position, u8 type, f32 depth) {
  f32 waterHeight = 0.0f;
  bool hasWater = getWaterHeight(waterHeight, position, 10.0f);
  bool isMatched = false;
  switch (type) {
  case 0:
    isMatched = !hasWater;
    break;
  case 1:
    isMatched = hasWater;
    break;
  case 2:
    if (hasWater) {
      isMatched = waterHeight - position.y < depth;
      break;
    }
    isMatched = true;
    break;
  case 3:
    isMatched = true;
    break;
  }
  return isMatched;
}

// 0x71005ec288, 83 instructions. The first switch is over the types 0 to 2 (one range test `cmp w8, #3; b.hs`, then `b.ne` on the same flags for type 3), and the water test is
// the inlined call form: `return isWaterHeightCondMatchedOfEnemy(...)` gives 85 instructions (a phi and `eor`), `if (...) { return true; } return false;` the game's two returns. The
// water type and depth are read as one 64-bit word before getWaterHeight, as the arguments of the call; `if (type <= 2)` gives `cmp #2; b.hi` (84 instructions).
bool PopPosSafeCond::isMatch(mm::Vec3 &position) const {
  switch (m_createInfo.unknown10) {
  case 0:
  case 1:
  case 2:
    if (!getYSnapPos(position, m_createInfo.unknown00, m_createInfo.unknown18)) {
      return false;
    }
    if (!isNaviMeshExist(position)) {
      return false;
    }
    if (isWaterHeightCondMatchedOfEnemy(position, m_createInfo.unknown10, m_createInfo.unknown14)) {
      return true;
    }
    return false;
  case 3:
    position = m_createInfo.unknown00;
    return true;
  default:
    position = mm::Vec3::zero;
    return true;
  }
}

BootedGmkCond::BootedGmkCond(u8 gimmickType, u16 gimmickId) : unknown00(0), unknown02(0) { createIfEnable(gimmickType, gimmickId); }

void BootedGmkCond::create(u8 gimmickType, u16 gimmickId) {
  this->unknown00 = gimmickType;
  this->unknown02 = gimmickId;
}

BootedGmkCond::BootedGmkCond(const CBdatWrapper &bdat, int id, const char *prefix) : unknown00(0), unknown02(0) {
  mm::mtl::FixStr<32> name;
  if (prefix == nullptr) {
    name = "gimmickType";
  } else {
    name.format("%sgimmickType", prefix);
  }
  u8 type = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_1);
  if (prefix == nullptr) {
    name = "gimmickID";
  } else {
    name.format("%sgimmickID", prefix);
  }
  u16 gmkId = bdat.getValCheck(name.c_str(), id, BDAT_TYPE_UNKNOWN_2);
  createIfEnable(type, gmkId);
}

void BootedGmkCond::dispose() { unknown00 = 0; }

bool BootedGmkCond::isMatch() const {
  GmkAcc::CreateInfoByBdatId info;
  switch (unknown00) {
  case 1:
    info.unknown00 = GMK_TYPE_MAP_GIMMICK;
    break;
  case 2:
    info.unknown00 = GMK_TYPE_DOOR;
    break;
  case 3:
    info.unknown00 = GMK_TYPE_ELEVATOR;
    break;
  case 4:
    info.unknown00 = GMK_TYPE_WARP;
    break;
  case 5:
    info.unknown00 = GMK_TYPE_JUMP;
    break;
  case 6:
    info.unknown00 = GMK_TYPE_DMG_GIMMICK;
    break;
  default:
    return false;
  }
  info.unknown04 = unknown02;
  GmkAcc acc(info);
  bool isMatched = false;
  if (acc.isValid()) {
    if (unknown00 == 1) {
      isMatched = !static_cast<const GmkMapGimmick *>(acc.m_aGmkBase)->isNotSolved();
    } else if (unknown00 == 2) {
      isMatched = static_cast<const GmkDoor *>(acc.m_aGmkBase)->isGmkFinished();
    }
  }
  return isMatched;
}

} // namespace gmk

// clang-format off
#include "gmk/gmk_collision.cpp"
#include "gmk/gmk_enemy/gmk_enemy.cpp"
#include "gmk/gmk_enemy/gmk_routed_enemy.cpp"
#include "gmk/gmk_npc/gmk_npc_manager_impl.h" // IWYU pragma: keep
#include "gmk/gmk_npc/gmk_npc_manager.cpp"
#include "gmk/gmk_npc/gmk_npc.cpp"
#include "gmk/gmk_npc/gmk_routed_npc.cpp"
#include "gmk/gmk_map_obj.cpp"
#include "gmk/gmk_tbox.cpp"
#include "gmk/gmk_event.cpp"
#include "gmk/gmk_battle_lock.cpp"
#include "gmk/gmk_field_lock.cpp"
#include "gmk/gmk_effect.cpp"
#include "gmk/gmk_se.cpp"
#include "gmk/gmk_squad.cpp"
#include "gmk/gmk_mob/gmk_mob.cpp"
#include "gmk/gmk_mob/gmk_routed_mob.cpp"
#include "gmk/gmk_landmark.cpp"
#include "gmk/gmk_route.cpp"
#include "gmk/gmk_form_pc.cpp"
#include "gmk/gmk_collection.cpp"
#include "gmk/gmk_area_bgm.cpp"
#include "gmk/gmk_area_weather.cpp"
#include "gmk/gmk_salvage.cpp"
#include "gmk/gmk_map_gimmick.cpp"
#include "gmk/gmk_precious.cpp"
#include "gmk/gmk_grave.cpp"
#include "gmk/gmk_kizuna_talk.cpp"
#include "gmk/gmk_jump.cpp"
#include "gmk/gmk_warp.cpp"
#include "gmk/gmk_door.cpp"
#include "gmk/gmk_elevator.cpp"
#include "gmk/gmk_map_jump.cpp"
#include "gmk/gmk_field_volume.cpp"
#include "gmk/gmk_climbing.cpp"
#include "gmk/gmk_blade.cpp"
#include "gmk/gmk_dmg_gimmick.cpp"
#include "gmk/gmk_trigger.cpp"
#include "gmk/gmk_target_point.cpp"
#include "gmk/gmk_foot_print.cpp"
#include "gmk/gmk_anti_blade_area.cpp"
#include "gmk/gmk_tutorial.cpp"
#include "gmk/gmk_camera.cpp"
// clang-format on
