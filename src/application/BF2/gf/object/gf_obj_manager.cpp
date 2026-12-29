#include "gf/object/gf_obj_manager.h"

#include <new>
#include <string.h>

#include "framework/framework.h"
#include "framework/object/updatable_object.h"
#include "framework/object/updatable_object_factory.h"
#include "framework/object/updatable_object_impl.h"
#include "fw/fw_update_info.h"
#include "gf/asset/gf_asset_def.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_multi_bind.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_init_param.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_alpha.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "ml/fixed_size_alloc.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/rtti.h"

namespace gf {

GfObjManager *GfObjManager::s_pThis;
mm::mtl::FixedList<GfObjManager::ObjListener, 256> GfObjManager::m_aListenerObj;

// Inferred helper: object info of a handle without the checks of getObjInfo; original name unknown.
static GFOBJ_INFO *unknown001(GF_OBJ_HANDLE *handle) {
  // The singleton is read first, then the index is computed, then the array pointer is loaded (the game's order in checkTerminate, getFollowObj and the setState functions).
  GfObjManager *manager = GfObjManager::s_pThis;
  GFOBJ_INFO *info = &manager->unknown18.unknown007[reinterpret_cast<u64>(handle) & 0xfff];
  return info->unknown08 == handle ? info : nullptr;
}

// Inferred role: capacity of each object type, -1 when unlimited; original table name unknown.
static const int unknown042[] = {
    // Inferred role: gfobj capacities; original name unknown.
    -1,
    -1,
    -1,
    -1,
    -1,
    40,
    32,
    64,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
};

// unknown484a2c is set to 40 by the game (0x71005a43e4); the call of initialize is inlined (356 instructions with the singleton pointer stored before it).
GfObjManager::GfObjManager(const GfSetupParam &param) : unknown10(false), unknown14(0), m_suspendUpdate(false), unknown484a2c(40) {
  s_pThis = this;
  initialize(param);
}

GfObjManager::~GfObjManager() { s_pThis = nullptr; }

void GfObjManager::build(const GfSetupParam &param) {
  // __LINE__ must be 81 as in the original file: it is the line argument of the allocation.
#line 81
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfObjManager(param);
}

void GfObjManager::destroy() {
  s_pThis->finalize();
  if (s_pThis != nullptr) {
    delete s_pThis;
    s_pThis = nullptr;
  }
  GfSleep(10);
}

void GfObjManager::initialize(const GfSetupParam &param) {
  memset(unknown4849c0, 0xff, sizeof(unknown4849c0));
  // The game computes the IGfEvent conversion of `this` (add x0, x19, #8, 0x71005a448c) before the four stores that clear
  // m_objectNum (a memset lowered to descending 8 byte stores), not at the call: the local places that computation.
  IGfEvent *event = this;
  memset(m_objectNum, 0, sizeof(m_objectNum));
  GfEvent::addEventCallback(event);
  GfObjLayerSpeed::initialize();
  unknown10 = true;
}

void GfObjManager::finalize() {
  requestDestroyAll();
  while (m_loadingObj.size() != 0 || unknown432260.size() != 0 || m_destroyObj.size() != 0 || unknown483320.size() != 0) {
    GfSleep(1);
  }
  GfObjLayerSpeed::finalize();
  GfEvent::removeEventCallback(this);
  unknown10 = false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: applies the changed camera fade, alpha, display and clip flags of one object. Single user: GfObjManager::updateChangeParamObjects (0x71005a62c0). With the body written in the loop the 199
// instructions differ in one row (the operand order of the eor that compares the two gpu clip flags).
static void applyChangedParam(GF_OBJ_HANDLE *handle, const fw::UpdateInfo &info) {
  GfObjAcc acc(handle);
  if (acc.isValid()) {
    GFOBJ_INFO *objInfo = acc.m_GFOBJ_INFO;
    f32 deltaTime = info.unknown08;
    bool isReset = GfObjUtil::testFlag(objInfo, OBJ_FLAG_UNKNOWN_4);
    if (isReset) {
      objInfo->unknown38.unknown004(OBJ_FLAG_UNKNOWN_4);
    }
    if (GfObjUtil::testFlag(objInfo, OBJ_FLAG_UNKNOWN_13) || isReset) {
      GfObjAlpha::updateCamera(objInfo->unknown08, deltaTime, false);
      objInfo->unknown38.unknown004(OBJ_FLAG_UNKNOWN_13);
    }
    if (acc.testFlag(OBJ_FLAG_UNKNOWN_22)) {
      acc.setRenderCameraFade(!acc.isCameraFadeDisableForBattle());
    } else {
      acc.setRenderCameraFade(false);
    }
    if (acc.testFlag(OBJ_FLAG_UNKNOWN_23)) {
      acc.setEnableCollideModelClip(!acc.isCameraFadeDisableForBattle());
    } else {
      acc.setEnableCollideModelClip(false);
    }
    acc.applyAlpha();
    bool isDispChanged = acc.isDispChanged();
    if (isReset || isDispChanged) {
      acc.applyDisp();
    }
    bool isClipChanged = objInfo->unknown38.unknown005(OBJ_FLAG_UNKNOWN_2) != objInfo->unknown40.unknown005(OBJ_FLAG_UNKNOWN_2);
    if (isReset || isClipChanged) {
      acc.applyClip();
    }
    bool isGpuClipChanged = objInfo->unknown38.test(OBJ_FLAG_UNKNOWN_3) != objInfo->unknown40.test(OBJ_FLAG_UNKNOWN_3);
    if (isReset || isGpuClipChanged) {
      acc.applyClipGpu();
    }
  }
}

void GfObjManager::updateChangeParamObjects(const fw::UpdateInfo &info) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown47a300.begin(); it != unknown47a300.end(); ++it) {
    applyChangedParam(*it, info);
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown47a300.begin(); it != unknown47a300.end(); ++it) {
    GfObjAcc acc(*it);
    if (acc.isValid()) {
      GFOBJ_INFO *objInfo = acc.m_GFOBJ_INFO;
      objInfo->unknown40 = objInfo->unknown38;
      if (acc.isDisp(static_cast<OBJDISP>(0))) {
        MsgObjectAlpha message(static_cast<OBJ_ALPHA>(6), 1.0f);
        objInfo->unknown18->sendMessage(objInfo->unknown18, message);
      }
    }
  }
  unknown47a300.clear();
}

void GfObjManager::update(const fw::UpdateInfo &info) {
  checkLoadingAndCreate(unknown020);
  checkTerminate();
  applyModelLayerPauseSpeed();
}

void GfObjManager::postUpdate(const fw::UpdateInfo &info) {
  updateLayerPauseObjects(info);
  updateFirstObjects(info);
  updateChangeParamObjects(info);
  GfObjLayerSpeed::cleanup();
}

bool GfObjManager::reloadForDebug(GF_OBJ_HANDLE *, bool) { return false; }

void GfObjManager::gevMapjump(GEV event, const MapjumpCallbackInfo &info) {
  if (event == GEV_UNKNOWN_2) {
    m_suspendUpdate = true;
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
      GfObjUtil::applyExecUpdate(*it);
    }
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
      GfObjUtil::applyExecUpdate(*it);
    }
  } else if (event == GEV_UNKNOWN_6) {
    m_suspendUpdate = false;
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
      GfObjUtil::applyExecUpdate(*it);
    }
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
      GfObjUtil::applyExecUpdate(*it);
    }
  }
}

void GfObjManager::addListener(IGfObjListener *listener, IGfObjListener::OBJEVT event) {
  ObjListener objListener = {listener, event};
  m_aListenerObj.push_back(objListener);
}

void GfObjManager::removeListener(IGfObjListener *listener) {
  for (mm::mtl::FixedList<ObjListener, 256>::iterator it = m_aListenerObj.begin(); it != m_aListenerObj.end(); ++it) {
    if (it->m_iGfObjListener == listener) {
      m_aListenerObj.erase(it);
      return;
    }
  }
}

void GfObjManager::callGfObjListener(IGfObjListener::OBJEVT event, GF_OBJ_HANDLE *handle) {
  u32 objectType = GfObjUtil::getObjType(handle);
  for (mm::mtl::FixedList<ObjListener, 256>::iterator it = m_aListenerObj.begin(); it != m_aListenerObj.end(); ++it) {
    if (it->unknown08 == IGfObjListener::OBJEVT_UNKNOWN_0 || it->unknown08 == event) {
      it->m_iGfObjListener->listenerGfObj(event, handle, objectType);
    }
  }
}

void GfObjManager::addApplyParam(GF_OBJ_HANDLE *handle) { addApplyParamObj(GfObjUtil::getObj(handle)); }

void GfObjManager::addApplyParamObj(GfObj *obj) {
  if (obj != nullptr) {
    // The game loads obj->unknown100 (0x71005a9e14) before the first index of the list (0x71005a9e18) and reads it again for the push (0x71005a9eb0, after the
    // assert calls): the local places the first load before begin(). Without it the base address of the list is formed first (144 instructions, 8 differing
    // lines); used for the push too the load is not repeated (142 instructions).
    GFOBJ_INFO *info = obj->unknown100;
    if (mm::mtl::find(unknown47a300.begin(), unknown47a300.end(), info->unknown08) == unknown47a300.end()) {
      unknown47a300.push_back(obj->unknown100->unknown08);
      for (mm::mtl::IntrusiveList<fw::UpdatableObject>::iterator it = obj->unknownb8.begin(), last = obj->unknownb8.end(); it != last; ++it) {
        fw::UpdatableObject *child = it->unknown18.get();
        // The game keeps the null test of the child before the virtual getRTTI call (cbz x24, 0x71005a9fc4); dynamicCast<GfObj>(it->unknown18.get()) as the first
        // user of the handle pointer lets SimplifyCFG drop both the handle test and the null test (142 instructions).
        GfObj *childObj = child != nullptr ? mm::mtl::dynamicCast<GfObj>(child) : nullptr;
        if (childObj != nullptr) {
          addApplyParamObj(childObj);
        }
      }
    }
  }
}

bool GfObjManager::isInitialized() {
  if (s_pThis != nullptr) {
    return s_pThis->unknown10;
  }
  return false;
}

int GfObjManager::getObjectNum(u32 objectType) { return s_pThis->m_objectNum[objectType]; }

int GfObjManager::getGfObjCapacity(u32 objectType) {
  if (objectType >= ARRAY_COUNT(unknown042)) {
    return -1;
  }
  if (objectType == OBJECT_TYPE_MOB && get() != nullptr && !GfGameManager::isPlayEvent()) {
    return get()->unknown484a2c;
  }
  return unknown042[objectType];
}

GFOBJ_INFO *GfObjManager::getObjInfo(GF_OBJ_HANDLE *handle) {
  if (s_pThis == nullptr) {
    return nullptr;
  }
  u32 index = reinterpret_cast<u64>(handle) & 0xfff;
  GFOBJ_INFO *info = &s_pThis->unknown18.unknown007[index];
  if (s_pThis->unknown18.unknown010(index)) {
    if (info->unknown08 == handle) {
      return info;
    }
    return nullptr;
  }
  return nullptr;
}

void GfObjManager::updateFirstObjects(const fw::UpdateInfo &info) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = unknown43b280.begin(); it != unknown43b280.end(); ++it) {
    GFOBJ_INFO *objInfo = getObjInfo(*it);
    if (objInfo != nullptr) {
      objInfo->unknown38.set(OBJ_FLAG_UNKNOWN_19, true);
    }
  }
  unknown43b280.clear();
}

bool GfObjManager::isSuspendUpdate() const { return m_suspendUpdate; }

GF_OBJ_HANDLE *GfObjManager::getExistFixedObj(int index) const {
  u32 slot = index;
  if (slot >= 0x100) {
    return unknown020;
  }
  if (unknown18.unknown010(slot)) {
    return unknown18.unknown007[slot].unknown08;
  }
  return unknown020;
}

const mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> *GfObjManager::getLoadingObj() const { return &m_loadingObj; }

const mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> *GfObjManager::getDestroyObj() const { return &m_destroyObj; }

u32 GfObjManager::createGfObjHandle(const GFOBJ_INFO *info, u32 index, int multiBind) {
  u32 generation;
  if (multiBind < 0) {
    u32 current = s_pThis->unknown14;
    u32 next = unknown14 + 1;
    u32 stored = unknown14 + 1;
    generation = current << 12;
    if (next > 0xffffd) {
      stored = 0;
      generation = 0;
    }
    unknown14 = stored;
  } else {
    generation = 0xfffff000;
  }
  return generation | (index & 0xfff);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: tells whether the object is created whatever the capacity of its type. User: GfObjManager::createGfObj (0x71005a675c). Written in place: 268 instructions against 271.
static bool isUncounted(const GfInitParam &param) {
  return param.unknown08 == unknown030_1 || param.isEvent() || (param.unknown08 | 4) == unknown030_13 || param.unknown002() || param.unknown08 - unknown030_10 < 4;
}

GF_OBJ_HANDLE *GfObjManager::createGfObj(u32 objectType, const GfInitParam &param) {
  if (!isUncounted(param)) {
    int capacity = getGfObjCapacity(objectType);
    if (capacity >= 0 && capacity <= getObjectNum(objectType)) {
      return unknown020;
    }
  }
  // Decision 62: a failed search leaves the index unwritten and createGfObjHandle reads it (w23 at 0x71005a6a84). The game keeps the block of a taken fixed index
  // (0x71005a68a4) apart from the equal block of a failed search (0x71005a6958); with `u32 index = param.unknown28` the two are merged: 270 instructions.
  u32 index;
  GFOBJ_INFO *info;
  if (param.unknown28 >= 0) {
    index = param.unknown28;
    info = nullptr;
    if (!unknown18.unknown010(index)) {
      unknown18.unknown006[index / 32] |= 1 << (index % 32);
      unknown18.unknown009++;
      info = unknown18.unknown007 + index;
    }
    new (info) GFOBJ_INFO();
  } else {
    info = new (unknown18.unknown003(&index, 256)) GFOBJ_INFO();
  }
  info->unknown50 = mm::Vec3::zero;
  info->unknown60 = mm::Quat::identity;
  GF_OBJ_HANDLE *handle = reinterpret_cast<GF_OBJ_HANDLE *>(static_cast<u64>(createGfObjHandle(info, index, param.unknown28)));
  info->unknown08 = handle;
  info->unknown38.set(OBJ_FLAG_UNKNOWN_1, true);
  info->unknown38.set(OBJ_FLAG_UNKNOWN_2, true);
  info->unknown38.set(OBJ_FLAG_UNKNOWN_3, true);
  info->unknown38.set(OBJ_FLAG_UNKNOWN_10, true);
  info->unknown38.set(OBJ_FLAG_UNKNOWN_22, param.unknown82);
  info->unknown38.set(OBJ_FLAG_UNKNOWN_23, param.unknown84);
  info->unknown38.set(OBJ_FLAG_UNKNOWN_18, param.unknown20 != 0xffffffff);
  info->unknowna0 = mm::Vec3(param.unknown4c, param.unknown4c, param.unknown4c);
  GfObj *obj = fw::UpdatableObjectFactory::unknown001<GfObj>(objectType, param.unknown40);
  info->unknown18 = obj;
  obj->unknown100 = info;
  info->unknown20 = info->unknown18->unknown18;
  info->unknown18->unknownf8 = handle;
  info->unknown04 = param.unknown40;
  GfObjUtil::applyExecUpdate(info->unknown18);
  m_objectNum[objectType]++;
  return handle;
}

void GfObjManager::enterStayObject(GF_OBJ_HANDLE *handle) {
  if (handle != unknown020) {
    GfObjAcc acc(handle);
    if (acc.testFlag(OBJ_FLAG_UNKNOWN_8)) {
      acc.setFlag(OBJ_FLAG_UNKNOWN_9, true);
      s_pThis->checkLoadingAndCreate(handle);
    }
  }
}

void GfObjManager::requestDestroyAll() {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
    GfObjUtil::destroy(*it);
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    GfObjUtil::destroy(*it);
  }
}

bool GfObjManager::isExistGfObj(bool isIgnoreMap) const {
  if (isIgnoreMap) {
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::const_iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
      GfObjAcc acc(*it);
      if (acc.getType() != OBJECT_TYPE_MAP) {
        return true;
      }
    }
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::const_iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
      GfObjAcc acc(*it);
      if (acc.getType() != OBJECT_TYPE_MAP) {
        return true;
      }
    }
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::const_iterator it = m_destroyObj.begin(); it != m_destroyObj.end(); ++it) {
      GfObjAcc acc(*it);
      if (acc.getType() != OBJECT_TYPE_MAP) {
        return true;
      }
    }
    return false;
  }
  if (m_destroyObj.size() != 0) {
    return true;
  }
  if (m_loadingObj.size() != 0) {
    return true;
  }
  return unknown432260.size() != 0;
}

bool GfObjManager::isExistLayerObj(u32 layer) const {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::const_iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
    if (GfObjUtil::getObjLayer(*it) == layer) {
      return true;
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::const_iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    if (GfObjUtil::getObjLayer(*it) == layer) {
      return true;
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::const_iterator it = m_destroyObj.begin(); it != m_destroyObj.end(); ++it) {
    if (GfObjUtil::getObjLayer(*it) == layer) {
      return true;
    }
  }
  return false;
}

void GfObjManager::destroyLayerObj(u32 layer) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
    if (GfObjUtil::getObjLayer(*it) == layer) {
      GfObjUtil::destroy(*it);
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    if (GfObjUtil::getObjLayer(*it) == layer) {
      GfObjUtil::destroy(*it);
    }
  }
}

void GfObjManager::destroyAllObj(bool isIgnoreMap) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
    GfObjAcc acc(*it);
    if (!isIgnoreMap || acc.getType() != OBJECT_TYPE_MAP) {
      GfObjUtil::destroy(*it);
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    GfObjAcc acc(*it);
    if (!isIgnoreMap || acc.getType() != OBJECT_TYPE_MAP) {
      GfObjUtil::destroy(*it);
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: casts a child object to GfObj, null without a child. Single user: unknown044 (0x71005a88bc). The null test inlined in the loop gives 323 instructions instead of 320: the assertion of the
// list iterator is then not moved to the end.
static GfObj *castChildObj(fw::UpdatableObject *object) {
  if (object == nullptr) {
    return nullptr;
  }
  return mm::mtl::dynamicCast<GfObj>(object);
}

static void unknown044(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &objs, GF_OBJ_HANDLE *handle);

bool GfObjManager::destroyAssetObj(GF_OBJ_HANDLE *handle) {
  if (handle == unknown020) {
    return false;
  }
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> objs;
  unknown044(objs, handle);
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024>::iterator it = objs.begin(); it != objs.end(); ++it) {
    GfObjUtil::destroy(*it);
  }
  return true;
}

// Inferred role: collects a handle with its children, its followers and the other users of its asset; original name unknown. 0x71005a88bc, 320 instructions.
static void unknown044(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &objs, GF_OBJ_HANDLE *handle) {
  if (handle == unknown020) {
    return;
  }
  if (mm::mtl::find(objs.begin(), objs.end(), handle) != objs.end()) {
    return;
  }
  objs.push_back(handle);
  GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
  if (info == nullptr) {
    return;
  }
  GfObj *obj = info->unknown18;
  for (mm::mtl::IntrusiveList<fw::UpdatableObject>::iterator it = obj->unknownb8.begin(), last = obj->unknownb8.end(); it != last; ++it) {
    unknown044(objs, castChildObj(it.operator->())->unknownf8);
  }
  if (GfObjManager::get() != nullptr) {
    mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> follows;
    if (GfObjManager::get()->getFollowObj(follows, handle)) {
      for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 768>::iterator it = follows.begin(); it != follows.end(); ++it) {
        unknown044(objs, *it);
      }
    }
  }
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> assetObjs;
  GfAssetManager::getObjectByUsingAssetHandle(assetObjs, GfObjUtil::getAssetHandle(handle));
  for (GF_OBJ_HANDLE *const &assetObj : assetObjs) {
    if (objs.end() == mm::mtl::find(objs.begin(), objs.end(), assetObj)) {
      unknown044(objs, assetObj);
    }
  }
}

void GfObjManager::getObjList(mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> &objs) {
  objs.clear();
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    objs.push_back(*it);
  }
}

bool GfObjManager::isValidMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId) const {
  if (uniqId == 0) {
    return true;
  }
  for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::const_iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
    if ((*it)->unknown488 == uniqId) {
      return (*it)->isValid();
    }
  }
  return false;
}

GfAssetMultiBind *GfObjManager::getAssetMultiBind(u32 uniqId) const {
  for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::const_iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
    if ((*it)->unknown488 == uniqId) {
      return *it;
    }
  }
  return nullptr;
}

mm::mtl::FixedList<GF_OBJ_HANDLE *, 32> *GfObjManager::getMultiBindList(GF_OBJ_HANDLE *handle) const {
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 32> *list = nullptr;
  GFOBJ_INFO *info = getObjInfo(handle);
  if (info->unknown00 != 0) {
    for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::const_iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
      GfAssetMultiBind *multiBind = *it;
      if (multiBind->unknown488 == info->unknown00) {
        // The game has `csel x0, xzr, x9, ne` (select on flag != 0, null first): the first SimplifyCFG only builds it from a ternary with plain GEP arms behind one read of `*it` and a single
        // return, which also gives the game's block layout (72 instructions). Two returns (or the ternary on `(*it)`) give `csel x0, x9, xzr, eq`.
        list = multiBind->unknown494 ? nullptr : &multiBind->unknown08;
        break;
      }
    }
  }
  return list;
}

GfAssetMultiBind *GfObjManager::getMultiBinder(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  if (acc.isValid()) {
    for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
      GfAssetMultiBind *multiBind = *it;
      if (multiBind->unknown488 == acc.getMultiBindUniqId()) {
        return multiBind;
      }
    }
  }
  return nullptr;
}

void GfObjManager::loadedMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId) {
  if (uniqId != 0) {
    for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
      if ((*it)->unknown488 == uniqId) {
        (*it)->loadedAsset(handle);
        return;
      }
    }
  }
}

void GfObjManager::unloadedMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId) {
  if (uniqId != 0) {
    for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
      if ((*it)->unknown488 == uniqId) {
        (*it)->unloadedAsset(handle);
        return;
      }
    }
  }
}

void GfObjManager::destroyMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId) {
  if (uniqId != 0) {
    for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
      if ((*it)->unknown488 == uniqId) {
        if (!(*it)->unbind(handle)) {
          return;
        }
        if ((*it)->unknown08.size() != 0) {
          return;
        }
        if (*it != nullptr) {
          delete *it;
          *it = nullptr;
        }
        unknown484560.erase(it);
        return;
      }
    }
  }
}

void GfObjManager::createGfObjProperty(GF_OBJ_HANDLE *handle) {
  GFOBJ_INFO *info = getObjInfo(handle);
  if (info != nullptr && info->m_objProperty == nullptr) {
    info->m_objProperty = GfObjProperty::create(handle);
  }
}

bool GfObjManager::isEmptyObj() const {
  if (m_loadingObj.size() != 0) {
    return false;
  }
  if (unknown432260.size() != 0) {
    return false;
  }
  if (m_destroyObj.size() != 0) {
    return false;
  }
  return unknown483320.size() == 0;
}

bool GfObjManager::hasReloadObjForDebug() { return false; }

void GfObjManager::addHandle(GF_OBJ_HANDLE *handle) { setStateLoading(handle); }

void GfObjManager::setStateLoading(GF_OBJ_HANDLE *handle) {
  unknown001(handle)->unknown06 = GFOBJ_STATE_UNKNOWN_1;
  if (mm::mtl::find(m_loadingObj.begin(), m_loadingObj.end(), handle) != m_loadingObj.end()) {
    return;
  }
  m_loadingObj.push_back(handle);
  GfAssetManager::setupLoadStart(GfObjUtil::getAssetHandle(handle));
}

void GfObjManager::setStateUpdate(GF_OBJ_HANDLE *handle) {
  unknown001(handle)->unknown06 = GFOBJ_STATE_UNKNOWN_2;
  unknown432260.push_back(handle);
  unknown43b280.push_back(handle);
}

void GfObjManager::setStateDestroy(GF_OBJ_HANDLE *handle) {
  unknown001(handle)->unknown06 = GFOBJ_STATE_UNKNOWN_3;
  m_destroyObj.push_back(handle);
}

bool GfObjManager::isFinishLoadState(GfObjAcc &acc, bool unknown) {
  loadedMultiBind(acc.getHandle(), acc.getMultiBindUniqId());
  if (!isValidMultiBind(acc.getHandle(), acc.getMultiBindUniqId()) && !unknown) {
    return false;
  }
  if (!acc.isLoadedWaitOK()) {
    return false;
  }
  if (acc.isLayerPause()) {
    acc.setDisp(OBJDISP_UNKNOWN_2, false);
    acc.applyDisp();
  }
  return true;
}

bool GfObjManager::getWaitingMultiBindObj(mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> &objs, u32 uniqId) const {
  for (mm::mtl::FixedList<GfAssetMultiBind *, 64>::const_iterator it = unknown484560.begin(); it != unknown484560.end(); ++it) {
    GfAssetMultiBind *multiBind = *it;
    if (multiBind->unknown488 == uniqId) {
      for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 32>::iterator bound = multiBind->unknown08.begin(); bound != multiBind->unknown08.end(); ++bound) {
        objs.push_back(*bound);
      }
      return objs.size() != 0;
    }
  }
  return false;
}

void GfObjManager::setMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId, u32 count, bool flag) {
  GFOBJ_INFO *info = getObjInfo(handle);
  GfAssetMultiBind *multiBind = getAssetMultiBind(uniqId);
  if (multiBind == nullptr) {
    // __LINE__ must be 1233 as in the original file: it is the line argument of the allocation.
#line 1233
    multiBind = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfAssetMultiBind(uniqId, flag);
    unknown484560.push_back(multiBind);
  }
  multiBind->unknown48c = count;
  multiBind->bind(handle);
  info->unknown00 = uniqId;
}

void GfObjManager::addFollowObj(GF_OBJ_HANDLE *handle) {
  if (mm::mtl::find(unknown483320.begin(), unknown483320.end(), handle) == unknown483320.end()) {
    unknown483320.push_back(handle);
  }
}

void GfObjManager::destroyObjAsset(GF_ASSET_HANDLE *asset) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
    if (GfAssetManager::isSameAsset(unknown001(*it)->m_GF_ASSET_HANDLE, asset)) {
      GfObjUtil::destroy(*it);
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    if (GfAssetManager::isSameAsset(unknown001(*it)->m_GF_ASSET_HANDLE, asset)) {
      GfObjUtil::destroy(*it);
    }
  }
}

bool GfObjManager::getFollowObj(mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> &objs, GF_OBJ_HANDLE *handle) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 256>::iterator it = unknown483320.begin(); it != unknown483320.end(); ++it) {
    if (unknown001(*it)->unknown88 == handle) {
      objs.push_back(*it);
    }
  }
  return objs.size() > 0;
}

// Inferred role: erases the handle from the list when it holds it; original name unknown.
template <typename T> static void unknown043(T &objs, GF_OBJ_HANDLE *const &handle) {
  typename T::iterator found = mm::mtl::find(objs.begin(), objs.end(), handle);
  if (found != objs.end()) {
    objs.erase(found);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Destroys the components of an object, saving its rebuild info first when it is rebuilt. Single user: GfObjManager::checkTerminate (0x71005a56d0, 405 instructions). With the two statements in that
// function the reload of the handle is shared by the two paths and the branch of the rebuild test skips it (one row).
static void destroyObjComponent(mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it, const GFOBJ_INFO *info) {
  if (info->unknown38.test(OBJ_FLAG_UNKNOWN_6)) {
    GfObjUtil::saveRebuildInfo(*it);
  }
  GfObjFactory::destroyComponent(*it);
}

void GfObjManager::checkLoadingAndCreate(GF_OBJ_HANDLE *handle) {
  GfAssetManager *assetManager = GfAssetManager::get();
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> loaded;
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> destroyed;
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end();) {
    GfObjAcc acc(*it);
    if (handle != unknown020 && *it != handle) {
      ++it;
      continue;
    }
    if (!acc.isValid()) {
      it = m_loadingObj.erase(it);
      continue;
    }
    if (!acc.testFlag(OBJ_FLAG_UNKNOWN_0) && GfManager::isDestroyNow()) {
      GfObjUtil::destroy(*it);
    }
    mm::mtl::FixStr<128> name;
    if (acc.testFlag(OBJ_FLAG_UNKNOWN_0) || acc.testFlag(OBJ_FLAG_UNKNOWN_17) || GfAssetManager::isDestroy(acc.getAssetHandle())) {
      destroyed.push_back(*it);
      it = m_loadingObj.erase(it);
      continue;
    }
    if (assetManager->isLoaded(acc.getAssetHandle(), &name)) {
      assetManager->setupStreamObject(acc.getAssetHandle());
      if (isFinishLoadState(acc, handle != unknown020)) {
        loaded.push_back(*it);
        it = m_loadingObj.erase(it);
        if (!acc.isDisp(OBJDISP_UNKNOWN_2)) {
          unknown45f2c0.push_back(acc.getHandle());
        }
        continue;
      }
    }
    ++it;
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024>::iterator it = destroyed.begin(); it != destroyed.end(); ++it) {
    GFOBJ_INFO *info = getObjInfo(*it);
    GfAssetManager::destroy(info->m_GF_ASSET_HANDLE);
    info->m_GF_ASSET_HANDLE = unknown018;
    setStateDestroy(*it);
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024>::iterator it = loaded.begin(); it != loaded.end();) {
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(*it);
    if (GfObjFactory::loadedAsset(*it)) {
      setStateLoading(*it);
      it = loaded.erase(it);
    } else {
      GfAssetManager::enableGameResource(asset);
      ++it;
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024>::iterator it = loaded.begin(); it != loaded.end(); ++it) {
    GfObjAcc acc(*it);
    GfObjFactory::createComponent(*it);
    setStateUpdate(*it);
    callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_2, *it);
    if (acc.isRebuild()) {
      acc.setFlag(OBJ_FLAG_UNKNOWN_6, false);
    }
    if (acc.testFlag(OBJ_FLAG_UNKNOWN_9)) {
      acc.setFlag(OBJ_FLAG_UNKNOWN_9, false);
    }
    // The game makes this call and does not read the result.
    GfObjUtil::getAssetHandle(*it);
  }
}

void GfObjManager::checkTerminate() {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown4712e0.begin(); it != unknown4712e0.end(); ++it) {
    GFOBJ_INFO *info = unknown001(*it);
    destroyObjComponent(it, info);
    GfAssetManager::disableGameResource(info->m_GF_ASSET_HANDLE);
    unloadedMultiBind(*it, info->unknown00);
    unknown043(unknown432260, *it);
    if (info->unknown38.test(OBJ_FLAG_UNKNOWN_6)) {
      GfObjFactory::rebuildAssetHandle(*it);
      setStateLoading(*it);
    } else {
      setStateDestroy(*it);
    }
  }
  unknown4712e0.clear();
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_destroyObj.begin(); it != m_destroyObj.end(); ++it) {
    GfObj *obj = GfObjUtil::getObj(*it);
    if (obj != nullptr) {
      m_objectNum[obj->unknown28]--;
    }
    GfObjFactory::destroyObjHandle(*it);
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_destroyObj.begin(); it != m_destroyObj.end(); ++it) {
    GF_OBJ_HANDLE *handle = *it;
    unknown043(unknown483320, handle);
    GFOBJ_INFO *info = getObjInfo(handle);
    if (info != nullptr) {
      destroyMultiBind(handle, info->unknown00);
      info->~GFOBJ_INFO();
      unknown18.unknown004(info);
    }
  }
  m_destroyObj.clear();
}

void GfObjManager::applyModelLayerPauseSpeed() {
  bool isRequest = false;
  for (u32 layer = 0; layer < fw::Framework::LAYER_UNKNOWN_32; layer++) {
    if (GfObjLayerSpeed::isRequest(layer)) {
      isRequest = true;
      break;
    }
  }
  if (isRequest) {
    for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
      GfObjAcc acc(*it);
      if (GfObjLayerSpeed::isRequest(acc.getLayer())) {
        acc.setFrameSpeed(GfObjLayerSpeed::getSpeed(acc.getLayer()));
      }
    }
  }
}

void GfObjManager::getObjListForDebug(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &objs) {
  objs.clear();
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048>::iterator it = unknown432260.begin(); it != unknown432260.end(); ++it) {
    objs.push_back(*it);
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
    objs.push_back(*it);
  }
}

void GfObjManager::addDestroyObj(GF_OBJ_HANDLE *handle, bool flag) {
  GfObjAcc acc(handle);
  if (acc.isValid()) {
    if (mm::mtl::find(unknown4712e0.begin(), unknown4712e0.end(), handle) == unknown4712e0.end()) {
      if (mm::mtl::find(m_destroyObj.begin(), m_destroyObj.end(), handle) == m_destroyObj.end()) {
        unknown4712e0.push_back(handle);
        GfAssetManager::isReload(acc.getAssetHandle());
        if (!acc.isRebuild()) {
          checkDeleteFollowObj(handle);
        }
        if (flag) {
          GfAssetMultiBind *multiBind = getMultiBinder(handle);
          if (multiBind != nullptr && !multiBind->unknown494) {
            for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 32>::iterator bound = multiBind->unknown08.begin(); bound != multiBind->unknown08.end(); ++bound) {
              GfObjUtil::destroy(*bound);
            }
          }
        }
      }
    }
  }
}

void GfObjManager::checkDeleteFollowObj(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  GFOBJ_INFO *info = getObjInfo(handle);
  bool isReload = GfAssetManager::isReload(acc.getAssetHandle());
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 256>::iterator it = unknown483320.begin(); it != unknown483320.end(); ++it) {
    GFOBJ_INFO *follow = getObjInfo(*it);
    if (follow->unknown88 == handle && info->unknown18 != GfObjUtil::getParentObj(follow->unknown18) && !isReload) {
      GfObjUtil::destroy(*it);
    }
  }
}

void GfObjManager::updateLayerPauseObjects(const fw::UpdateInfo &) {
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = unknown45f2c0.begin(); it != unknown45f2c0.end();) {
    GfObjAcc acc(*it);
    if (!acc.isValid()) {
      it = unknown45f2c0.erase(it);
    } else if (acc.hasParent()) {
      ++it;
    } else if (acc.isLayerPause()) {
      ++it;
    } else {
      acc.setDisp(OBJDISP_UNKNOWN_2, true);
      acc.applyDisp();
      it = unknown45f2c0.erase(it);
    }
  }
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096>::iterator it = unknown45f2c0.begin(); it != unknown45f2c0.end();) {
    GfObjAcc acc(*it);
    if (acc.hasParent() && !acc.isLayerPause()) {
      acc.setDisp(OBJDISP_UNKNOWN_2, true);
      acc.applyDisp();
      it = unknown45f2c0.erase(it);
      continue;
    }
    ++it;
  }
}

} // namespace gf

template class ml::fixed_size_alloc_inside<gf::GFOBJ_INFO, 4096>;
template mm::mtl::PtrSingleton<gf::GfObjManager>::~PtrSingleton();
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 4096>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 4096>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 4096>::iterator);
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 2048>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 2048>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 2048>::iterator);
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 1024>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 1024>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 1024>::iterator);
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 256>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 256>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 256>::iterator);
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 64>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 64>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 64>::iterator);
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 32>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 32>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, 32>::iterator);
template mm::mtl::FixedList<gf::GfAssetMultiBind *, 64>::iterator mm::mtl::FixedList<gf::GfAssetMultiBind *, 64>::erase(mm::mtl::FixedList<gf::GfAssetMultiBind *, 64>::iterator);
