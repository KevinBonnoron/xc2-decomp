#pragma once
#include <stddef.h>

#include "framework/pointer_map.h"
#include "gf/event/gf_event.h"
#include "gf/object/gf_append_info.h"
#include "ml/fixed_size_alloc.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
class UpdatableObject;
} // namespace fw

namespace gf {

struct GF_ASSET_HANDLE;
struct GF_MOUNT_HANDLE;
struct GF_OBJ_HANDLE;
class GfAssetMultiBind;
class GfComModel;
class GfInitParam;
class GfObj;
class GfObjAcc;
class GfObjProperty;
class GfObjSetup;
struct GfSetupParam;
class GfVolumeFade;

enum GFATTACH {
  GFATTACH_UNKNOWN_0 = 0, // Inferred role: gfattach weapon; original name unknown.
  GFATTACH_UNKNOWN_1 = 1, // Inferred role: gfattach append; original name unknown.
  GFATTACH_UNKNOWN_2 = 2, // Inferred role: gfattach belonging; original name unknown.
  GFATTACH_UNKNOWN_3 = 3, // Inferred role: gfattach weapon extra; original name unknown.
};

enum {
  GFOBJ_STATE_UNKNOWN_1 = 1, // Inferred role: gfobj state loading; original name unknown.
  GFOBJ_STATE_UNKNOWN_2 = 2, // Inferred role: gfobj state update; original name unknown.
  GFOBJ_STATE_UNKNOWN_3 = 3, // Inferred role: gfobj state destroy, set by setStateDestroy; original name unknown.
};

struct GFOBJ_MOUNT {
  GFOBJ_MOUNT();
  ~GFOBJ_MOUNT();

  GF_MOUNT_HANDLE *m_GF_MOUNT_HANDLE; // Inferred role: handle; original member name unknown.
  u32 unknown08;                      // Inferred role: append index; original member name unknown.
  GfAppendInfo m_appendInfo;          // Inferred role: append info; original member name unknown.
};

static_assert(offsetof(GFOBJ_MOUNT, unknown08) == 0x08, "");
static_assert(offsetof(GFOBJ_MOUNT, m_appendInfo) == 0x10, "");
static_assert(sizeof(GFOBJ_MOUNT) == 0xc8, "");

struct GFOBJ_INFO {
  GFOBJ_INFO();
  ~GFOBJ_INFO();
  void createVolumeFade(GfComModel *model);

  u16 unknown00;                                // Inferred role: multi bind unique id; original member name unknown.
  u16 unknown02;                                // Inferred role: view; original member name unknown.
  u16 unknown04;                                // Inferred role: object type; original member name unknown.
  u16 unknown06;                                // Inferred role: state; original member name unknown.
  GF_OBJ_HANDLE *unknown08;                     // Inferred role: handle; original member name unknown.
  GF_ASSET_HANDLE *m_GF_ASSET_HANDLE;           // Inferred role: asset handle; original member name unknown.
  GfObj *unknown18;                             // Inferred role: object; original member name unknown.
  fw::HandlePtr<fw::UpdatableObject> unknown20; // Inferred role: object handle; original member name unknown.
  GfObjSetup *unknown30;                        // Inferred role: setup; original member name unknown.
  mm::mtl::unknown027<64> unknown38;            // Inferred role: flags; original member name unknown.
  mm::mtl::unknown027<64> unknown40;            // Inferred role: previous flags; original member name unknown.
  u32 unknown48;                                // Inferred role: disp flags; original member name unknown.
  u8 _4c[0x50 - 0x4c];
  mm::Vec3 unknown50;                            // Inferred role: world position saved when the object is reloaded; original member name unknown.
  mm::Quat unknown60;                            // Inferred role: world rotation saved when the object is reloaded; original member name unknown.
  u64 unknown70[3];                              // Inferred role: user data; original member name unknown.
  GF_OBJ_HANDLE *unknown88;                      // Inferred role: master; original member name unknown.
  GF_OBJ_HANDLE *unknown90;                      // Inferred role: owner; original member name unknown.
  GfObjProperty *m_objProperty;                  // Inferred role: property; original member name unknown.
  mm::Vec3 unknowna0;                            // Inferred role: model scale; original member name unknown.
  int unknownb0;                                 // Inferred role: coli priority; original member name unknown.
  mm::mtl::FixedArray<GFOBJ_MOUNT, 4> unknownb8; // Inferred role: mounts; original member name unknown.
  GfVolumeFade *m_volumeFade;                    // Inferred role: volume fade; original member name unknown.
  mm::mtl::FixStr<32> unknown3e0;                // Inferred role: mount bone name; original member name unknown.
  mm::mtl::FixStr<16> unknown404;                // Inferred role: model base name; original member name unknown.
};

static_assert(offsetof(GFOBJ_INFO, unknown02) == 0x02, "");
static_assert(offsetof(GFOBJ_INFO, unknown04) == 0x04, "");
static_assert(offsetof(GFOBJ_INFO, unknown06) == 0x06, "");
static_assert(offsetof(GFOBJ_INFO, unknown08) == 0x08, "");
static_assert(offsetof(GFOBJ_INFO, m_GF_ASSET_HANDLE) == 0x10, "");
static_assert(offsetof(GFOBJ_INFO, unknown18) == 0x18, "");
static_assert(offsetof(GFOBJ_INFO, unknown20) == 0x20, "");
static_assert(offsetof(GFOBJ_INFO, unknownb0) == 0xb0, "");
static_assert(offsetof(GFOBJ_INFO, unknown30) == 0x30, "");
static_assert(offsetof(GFOBJ_INFO, unknown50) == 0x50, "");
static_assert(offsetof(GFOBJ_INFO, unknown60) == 0x60, "");
static_assert(offsetof(GFOBJ_INFO, unknown38) == 0x38, "");
static_assert(offsetof(GFOBJ_INFO, unknown40) == 0x40, "");
static_assert(offsetof(GFOBJ_INFO, unknown48) == 0x48, "");
static_assert(offsetof(GFOBJ_INFO, unknown70) == 0x70, "");
static_assert(offsetof(GFOBJ_INFO, unknown88) == 0x88, "");
static_assert(offsetof(GFOBJ_INFO, unknown90) == 0x90, "");
static_assert(offsetof(GFOBJ_INFO, m_objProperty) == 0x98, "");
static_assert(offsetof(GFOBJ_INFO, unknowna0) == 0xa0, "");
static_assert(offsetof(GFOBJ_INFO, unknownb8) == 0xb8, "");
static_assert(offsetof(GFOBJ_INFO, m_volumeFade) == 0x3d8, "");
static_assert(offsetof(GFOBJ_INFO, unknown3e0) == 0x3e0, "");
static_assert(offsetof(GFOBJ_INFO, unknown404) == 0x404, "");
static_assert(sizeof(GFOBJ_INFO) == 0x420, "");

class IGfObjListener {
public:
  enum OBJEVT {
    OBJEVT_UNKNOWN_0, // Inferred role: objevt all; original name unknown.
    OBJEVT_UNKNOWN_1, // Inferred role: objevt entry; original name unknown.
    OBJEVT_UNKNOWN_2, // Inferred role: objevt loaded; original name unknown.
    OBJEVT_UNKNOWN_3, // Inferred role: objevt destroy; original name unknown.
    OBJEVT_UNKNOWN_4, // Inferred role: objevt remove; original name unknown.
  };

  virtual void listenerGfObj(OBJEVT event, GF_OBJ_HANDLE *handle, u32 objectType) = 0;
};

class GfObjManager : public mm::mtl::PtrSingleton<GfObjManager>, public IGfEvent {
public:
  struct ObjListener {
    IGfObjListener *m_iGfObjListener; // Inferred role: listener; original member name unknown.
    IGfObjListener::OBJEVT unknown08; // Inferred role: event; original member name unknown.
  };

  static GfObjManager *s_pThis;
  static mm::mtl::FixedList<ObjListener, 256> m_aListenerObj;

  GfObjManager(const GfSetupParam &param);
  ~GfObjManager();
  static void build(const GfSetupParam &param);
  static void destroy();
  void initialize(const GfSetupParam &param);
  void finalize();
  void update(const fw::UpdateInfo &info);
  void postUpdate(const fw::UpdateInfo &info);
  void updateLayerPauseObjects(const fw::UpdateInfo &info);
  void updateFirstObjects(const fw::UpdateInfo &info);
  void updateChangeParamObjects(const fw::UpdateInfo &info);
  void checkTerminate();
  void applyModelLayerPauseSpeed();
  static bool reloadForDebug(GF_OBJ_HANDLE *handle, bool isReload);
  void gevMapjump(GEV event, const MapjumpCallbackInfo &info) override;
  static GFOBJ_INFO *getObjInfo(GF_OBJ_HANDLE *handle);
  static void addListener(IGfObjListener *listener, IGfObjListener::OBJEVT event);
  static void removeListener(IGfObjListener *listener);
  static int getGfObjCapacity(u32 objectType);
  static int getObjectNum(u32 objectType);
  GF_OBJ_HANDLE *getExistFixedObj(int index) const;
  bool isValidMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId) const;
  GfAssetMultiBind *getAssetMultiBind(u32 uniqId) const;
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 32> *getMultiBindList(GF_OBJ_HANDLE *handle) const;
  GfAssetMultiBind *getMultiBinder(GF_OBJ_HANDLE *handle);
  void loadedMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId);
  void unloadedMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId);
  void addDestroyObj(GF_OBJ_HANDLE *handle, bool isImmediate);
  void destroyAssetObj(GF_OBJ_HANDLE *handle);
  void addApplyParam(GF_OBJ_HANDLE *handle);
  bool isSuspendUpdate() const;
  bool hasReloadObjForDebug();
  static void enterStayObject(GF_OBJ_HANDLE *handle);
  void addHandle(GF_OBJ_HANDLE *handle);
  void setStateLoading(GF_OBJ_HANDLE *handle);
  bool getFollowObj(mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> &objs, GF_OBJ_HANDLE *handle);
  static bool isInitialized();
  void requestDestroyAll();
  void callGfObjListener(IGfObjListener::OBJEVT event, GF_OBJ_HANDLE *handle);
  void addApplyParamObj(GfObj *obj);
  void checkLoadingAndCreate(GF_OBJ_HANDLE *handle);
  bool isEmptyObj() const;
  void destroyLayerObj(u32 layer);
  void destroyAllObj(bool isIgnoreMap);
  void getObjList(mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> &objs);
  bool isExistGfObj(bool isIgnoreMap) const;
  bool isExistLayerObj(u32 layer) const;
  const mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> *getLoadingObj() const;
  const mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> *getDestroyObj() const;
  u32 createGfObjHandle(const GFOBJ_INFO *info, u32 index, int multiBind);
  GF_OBJ_HANDLE *createGfObj(u32 objectType, const GfInitParam &param);
  void addFollowObj(GF_OBJ_HANDLE *handle);
  void setStateDestroy(GF_OBJ_HANDLE *handle);
  void destroyObjAsset(GF_ASSET_HANDLE *asset);
  void getObjListForDebug(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &objs);
  void checkDeleteFollowObj(GF_OBJ_HANDLE *handle);
  bool getWaitingMultiBindObj(mm::mtl::FixedList<GF_OBJ_HANDLE *, 768> &objs, u32 uniqId) const;
  void setMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId, u32 count, bool flag);
  void setStateUpdate(GF_OBJ_HANDLE *handle);
  bool isFinishLoadState(GfObjAcc &acc, bool unknown);
  void destroyMultiBind(GF_OBJ_HANDLE *handle, u32 uniqId);
  void createGfObjProperty(GF_OBJ_HANDLE *handle);

  bool unknown10; // Inferred role: initialized; original member name unknown.
  u32 unknown14;  // Inferred role: handle generation; original member name unknown.
  // Inferred role: pool of the object infos; original member name unknown. Its vtable pointer sits at 0x18 (set by the constructor).
  ml::fixed_size_alloc_inside<GFOBJ_INFO, 4096> unknown18;
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> m_loadingObj;   // Inferred role: loading objects; named after the game accessor gf::GfObjManager::getLoadingObj.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048> unknown432260;  // Inferred role: destroying objects; original member name unknown.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> unknown43b280;  // Inferred role: updating objects; original member name unknown.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> m_destroyObj;   // Inferred role: objects to destroy; named after the game accessor gf::GfObjManager::getDestroyObj.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 4096> unknown45f2c0;  // Inferred role: object handles; original member name unknown.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048> unknown4712e0;  // Inferred role: object handles; original member name unknown.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 2048> unknown47a300;  // Inferred role: object handles; original member name unknown.
  mm::mtl::FixedList<GF_OBJ_HANDLE *, 256> unknown483320;   // Inferred role: object handles; original member name unknown.
  s16 m_objectNum[16];                                      // Inferred role: object count per type; named after the game accessor gf::GfObjManager::getObjectNum.
  mm::mtl::FixedList<GfAssetMultiBind *, 64> unknown484560; // Inferred role: multi binds; original member name unknown.
  u8 unknown4849c0[0x68];                                   // Inferred role: filled with 0xff by the constructor; original member name unknown.
  bool m_suspendUpdate;                                     // Inferred role: update suspended; named after the game accessor gf::GfObjManager::isSuspendUpdate.
  int unknown484a2c;                                        // Inferred role: capacity of the effect objects; original member name unknown.
};

static_assert(offsetof(GfObjManager, unknown18) == 0x18, "");
static_assert(offsetof(GfObjManager, m_loadingObj) == 0x420240, "");
static_assert(offsetof(GfObjManager, unknown432260) == 0x432260, "");
static_assert(offsetof(GfObjManager, unknown43b280) == 0x43b280, "");
static_assert(offsetof(GfObjManager, m_destroyObj) == 0x44d2a0, "");
static_assert(offsetof(GfObjManager, unknown45f2c0) == 0x45f2c0, "");
static_assert(offsetof(GfObjManager, unknown4712e0) == 0x4712e0, "");
static_assert(offsetof(GfObjManager, unknown47a300) == 0x47a300, "");
static_assert(offsetof(GfObjManager, unknown483320) == 0x483320, "");
static_assert(offsetof(GfObjManager, m_objectNum) == 0x484540, "");
static_assert(offsetof(GfObjManager, unknown484560) == 0x484560, "");
static_assert(offsetof(GfObjManager, unknown4849c0) == 0x4849c0, "");
static_assert(offsetof(GfObjManager, m_suspendUpdate) == 0x484a28, "");
static_assert(offsetof(GfObjManager, unknown484a2c) == 0x484a2c, "");
static_assert(sizeof(GfObjManager) == 0x484a30, "");

} // namespace gf
