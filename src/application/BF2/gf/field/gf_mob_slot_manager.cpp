#include "gf/field/gf_mob_slot_manager.h"

#include "fw/fw_transform.h"
#include "gf/asset/gf_slot.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_mob/gmk_mob.h"
#include "gmk/gmk_mob/gmk_routed_mob.h"
#include "gmk/gmk_set.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/rtti.h"

namespace gmk {
class AGmkBase;
} // namespace gmk

namespace gf {

namespace {

// Inferred role: squared distance of two positions; original name unknown.
f32 unknown003(const mm::Vec3 &center, const mm::Vec3 &position) {
  f32 y = center.y - position.y;
  f32 x = center.x - position.x;
  f32 z = center.z - position.z;
  return x * x + y * y + z * z;
}

// Inferred role: collects the mobs of a gimmick with their squared distance to a position; original name unknown.
template <typename T> struct unknown010 {
  void operator()(const gmk::AGmkBase &base) {
    const T &gmk = static_cast<const T &>(base);
    if (gmk.isValid()) {
      const gmk::GmkMobInsts &insts = gmk::unknown011(gmk);
      u32 count = gmk::unknown012(insts);
      for (u32 index = 0; index < count; index++) {
        GF_OBJ_HANDLE *handle = gmk::unknown013(insts, index);
        GfObjAcc acc(handle);
        f32 distSq;
        if (acc.isValidTransform()) {
          distSq = unknown003(center, acc.getWorldTransform().unknown00);
        } else {
          distSq = unknown003(center, mm::mtl::dynamicCast<GfObjSetupMob>(GfObjManager::getObjInfo(handle)->unknown30)->unknown20);
        }
        GfMobSlotManager::unknown001 info = {handle, distSq};
        mobSlotManager->unknown000.push_back(info);
      }
    }
  }

  GfMobSlotManager *mobSlotManager;
  mm::Vec3 center;
};

// Inferred role: first slot of the list, the invalid one when it is empty; original name unknown.
GF_SLOT_HANDLE *unknown004(const mm::mtl::FixedVector<GF_SLOT_HANDLE *, 88> &slots) { return slots.empty() ? unknown006 : slots.front(); }

// Inferred role: disposes the instance of a mob and the ones bound to it; original name unknown. It takes the info of the mob, not its handle: the game reads the handle again for the last call.
void unknown014(const GfMobSlotManager::unknown001 &info) {
  GfObjManager *manager = GfObjManager::get();
  if (manager != nullptr) {
    mm::mtl::FixedList<GF_OBJ_HANDLE *, 32> *multiBind = manager->getMultiBindList(info.unknown00);
    if (multiBind != nullptr) {
      for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 32>::iterator bound = multiBind->begin(); bound != multiBind->end(); ++bound) {
        gmk::disposeGobInst(*bound, 1.0f);
      }
    }
  }
  gmk::disposeGobInst(info.unknown00, 1.0f);
}

} // namespace

GfMobSlotManager::GfMobSlotManager() : unknown528(1e12f) { unknown408.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0)); }

bool GfMobSlotManager::addFailedPopDistSq(f32 distSq) {
  if (unknown420.size() == unknown420.capacity()) {
    return false;
  }
  for (f32 *it = unknown420.begin(); it != unknown420.end(); it++) {
    if (!(*it < distSq)) {
      unknown420.insert(it, distSq);
      return true;
    }
  }
  unknown420.push_back(distSq);
  return true;
}

void GfMobSlotManager::update() {
  if (GfGameManager::isMapjump()) {
    return;
  }
  if (GfFieldGimmick::get()->unknownf4ac.unknown00) {
    return;
  }
  unknown408.clear();
  if (!gmk::isInterestPosExist()) {
    return;
  }
  createMobInfos();
  f32 emptyDistSq = 1e12f;
  bool isEmptyFound = false;
  for (unknown001 *it = unknown000.begin(), *end = unknown000.end(); it != end; ++it) {
    GF_OBJ_HANDLE *handle = it->unknown00;
    if (GfObjUtil::isSearchEmptyResource(handle)) {
      emptyDistSq = it->unknown08 < emptyDistSq ? it->unknown08 : emptyDistSq;
      isEmptyFound = true;
      continue;
    }
    mm::mtl::FixedVector<GF_SLOT_HANDLE *, 88> slots;
    GfObjUtil::getMobSlotHandle(slots, handle);
    GF_SLOT_HANDLE *slot = unknown004(slots);
    if (slot != unknown006) {
      if (unknown408.find(slot) == unknown408.end() || it->unknown08 < unknown408[slot]) {
        unknown408[slot] = it->unknown08;
      }
    }
  }
  if (!isEmptyFound) {
    return;
  }
  if (unknown408.size() == 0) {
    return;
  }
  f32 farthestDistSq = 0.0f;
  GF_SLOT_HANDLE *farthestSlot = unknown006;
  for (mm::mtl::Map<GF_SLOT_HANDLE *, f32>::iterator it = unknown408.begin(); it != unknown408.end(); ++it) {
    if (farthestDistSq < it->second) {
      farthestSlot = it->first;
      farthestDistSq = it->second;
    }
  }
  if (emptyDistSq < farthestDistSq) {
    for (unknown001 *it = unknown000.begin(), *end = unknown000.end(); it != end; ++it) {
      mm::mtl::FixedVector<GF_SLOT_HANDLE *, 88> slots;
      GfObjUtil::getMobSlotHandle(slots, it->unknown00);
      if (farthestSlot == unknown004(slots)) {
        unknown014(*it);
      }
    }
  }
}

void GfMobSlotManager::createMobInfos() {
  unknown000.clear();
  if (!gmk::isInterestPosExist()) {
    return;
  }
  const mm::Vec3 &interestPos = gmk::getInterestPos();
  unknown010<gmk::GmkMob> mobs = {this, interestPos};
  gmk::GmkManager::get()->traverseGmkInst(gmk::GmkMob::GMK_TYPE, mobs);
  if (unknown420.size() != 0) {
    unknown528 = unknown420.back();
  } else if (GfObjManager::getGfObjCapacity(OBJECT_TYPE_MOB) < static_cast<int>(unknown000.size())) {
    unknown528 = 0.0f;
  }
  f32 limitDistSq = unknown528;
  unknown001 *farthest = nullptr;
  for (unknown001 *it = unknown000.begin(), *end = unknown000.end(); it != end; ++it) {
    if (limitDistSq < it->unknown08) {
      farthest = it;
      limitDistSq = it->unknown08;
    }
  }
  if (farthest != nullptr) {
    // The game reads the position of the removed mob and never uses it: the calls of both arms are still there.
    GfObjAcc acc(farthest->unknown00);
    if (acc.isValidTransform()) {
      mm::Vec3 position = acc.getWorldTransform().unknown00;
    } else {
      mm::Vec3 position = GfObjUtil::getObjSetup<GfObjSetupMob>(farthest->unknown00)->unknown20;
    }
    unknown014(*farthest);
    unknown000.erase(farthest);
    if (unknown420.size() != 0) {
      unknown420.pop_back();
    }
  }
  unknown010<gmk::GmkRoutedMob> routedMobs = {this, interestPos};
  gmk::GmkManager::get()->traverseGmkInst(gmk::GmkRoutedMob::GMK_TYPE, routedMobs);
}

void GfMobSlotManager::disposeMobInfos() { unknown000.clear(); }

} // namespace gf
