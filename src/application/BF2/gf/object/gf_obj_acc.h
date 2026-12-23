#pragma once
#include "gf/object/gf_obj_manager.h"
#include "types.h"

namespace mm {
struct Aabb;
struct Vec3;
} // namespace mm

namespace fw {
struct Transform;
}

namespace ml {
class ScnObjModel;
}

namespace gf {

struct GF_ASSET_HANDLE;
struct GF_MOUNT_HANDLE;
struct GF_OBJ_HANDLE;
class GfObj;

enum OBJ_ALPHA {
  OBJ_ALPHA_UNKNOWN_0, // Inferred role: obj alpha normal; original name unknown.
  OBJ_ALPHA_UNKNOWN_1, // Inferred role: obj alpha fade; original name unknown.
  OBJ_ALPHA_UNKNOWN_2, // Inferred role: obj alpha camera; original name unknown.
  OBJ_ALPHA_UNKNOWN_3, // Inferred role: obj alpha event; original name unknown.
  OBJ_ALPHA_UNKNOWN_4, // Inferred role: obj alpha life; original name unknown.
  OBJ_ALPHA_UNKNOWN_5, // Inferred role: obj alpha evt disp; original name unknown.
  // OBJ_ALPHA_MAX is the number of enumerators above.
  OBJ_ALPHA_MAX,
};

enum OBJDISP {
  OBJDISP_UNKNOWN_0 = 0x1,
  OBJDISP_UNKNOWN_1 = 0x2,  // Inferred role: objdisp event; original name unknown.
  OBJDISP_UNKNOWN_2 = 0x4,  // Inferred role: hidden while the layer is paused, cleared by GfObjManager::isFinishLoadState; original name unknown.
  OBJDISP_UNKNOWN_3 = 0x8,  // Inferred role: objdisp gmk event; original name unknown.
  OBJDISP_UNKNOWN_4 = 0x10, // Inferred role: hidden by a gimmick camera; original name unknown.
  OBJDISP_UNKNOWN_5 = 0x20, // Inferred role: objdisp kosmos arts 3; original name unknown.
};

enum GfObjUserData {
  OBJ_USER_DATA_UNKNOWN_0 = 0, // Inferred role: obj user data gmk; original name unknown.
  OBJ_USER_DATA_UNKNOWN_1 = 1, // Inferred role: lod anim position info (GfFieldLodColiAnim::PosInfo); original enumerator name unknown.
  OBJ_USER_DATA_UNKNOWN_2 = 2,
};

class GfObjAcc {
public:
  GfObjAcc(GfObj *obj);
  GfObjAcc(GF_OBJ_HANDLE *handle);

  int getBoneIdx(const char *name);
  bool getBoneTransform(fw::Transform &transform, int bone);
  bool getBoneTransform(fw::Transform &transform, const char *name);
  bool getBoneTransformModelSpace(fw::Transform &transform, int bone);
  bool getBoneTransformModelSpace(fw::Transform &transform, const char *name);

  const fw::Transform &getWorldTransformNoSync() const;
  bool getObjPosRot(mm::Vec3 &position, f32 &rotation);

  bool isValid() const { return m_obj != nullptr; }
  bool isValidTransform() const;
  const fw::Transform &getWorldTransform() const;
  f32 getAlpha(OBJ_ALPHA type) const;
  void setAlpha(OBJ_ALPHA type, f32 alpha);
  bool isAlphaChanged() const;
  void addApplyParam();
  void setAlphaEvent(f32 alpha);
  f32 getAlphaEvent() const;
  void setAlphaEvtDisp(f32 alpha);
  f32 getAlphaEvtDisp() const;
  void setAlphaFade(f32 alpha);
  f32 getAlphaFade() const;
  void setAlphaCamera(f32 alpha);
  f32 getAlphaCamera() const;
  void setAlphaLife(f32 alpha);
  f32 getAlphaLife() const;
  void setAlphaNormal(f32 alpha);
  f32 getAlphaNormal() const;
  f32 getAlpha() const;
  ml::ScnObjModel *getScnModel() const;
  f32 getModelAlpha() const;
  f32 getModelRadius() const;
  bool getModelAabb(mm::Aabb &aabb) const;
  void applyAlpha();
  void setFrameSpeed(f32 speed);
  void setCameraFade(bool isEnable);
  void setRenderCameraFade(bool isEnable);
  bool setFlag(u32 flag, bool value);
  bool isCameraFadeEnable() const;
  bool testFlag(u32 flag) const;
  bool isCameraFadeDisableForEvent() const;
  void setCameraFadeDisableForEvent(bool isDisable);
  bool isCameraFadeDisableForBattle() const;
  void setCameraFadeDisableForBattle(bool isDisable);
  bool isCameraFadeAllOK() const;
  void setCollisionChar(bool isEnable);
  bool hasParent() const;
  GfObj *getObj() const;
  GF_OBJ_HANDLE *getHandle() const;
  bool isDisp(OBJDISP disp) const;
  void setDisp(OBJDISP disp, bool isDisp);
  bool isDispChanged() const;
  void applyDisp();
  void setClip(bool isClip);
  void setGpuClip(bool isClip);
  void setModelScaleForMenu(const mm::Vec3 &scale);
  void setModelScale(f32 scale);
  const mm::Vec3 &getModelScaleXYZ() const;
  f32 getModelScale() const;
  void setModelScaleForDebug(f32 scale);
  void setGravity(bool isGravity);
  bool isGravity() const;
  bool isReload() const;
  bool isRebuild() const;
  void setToolMode(bool isToolMode);
  bool isToolMode() const;
  void setAttribute(u32 attribute);
  u32 getAttribute() const;
  void applyClip();
  void applyClipGpu();
  bool isValidProperty() const;
  bool isValidModel() const;
  bool isDestroy() const;
  u32 getType() const;
  void setCalcCameraAlpha();
  u32 getMultiBindUniqId() const;
  bool isMultiBindWaiting() const;
  GF_ASSET_HANDLE *getAssetHandle() const;
  GF_OBJ_HANDLE *getTarget() const;
  GF_OBJ_HANDLE *getMaster() const;
  void setUserData(GfObjUserData type, u64 data);
  u64 getUserData(GfObjUserData type) const;
  u32 getBdatId() const;
  u32 getDriverId() const;
  u32 getBladeId() const;
  bool isEnemyBlade() const;
  u32 getEnArrangeId() const;
  u32 getEnRscId() const;
  u32 getEnParamId() const;
  u32 getNpcRscId() const;
  u32 getMobRscId() const;
  u32 getPcWeaponId() const;
  u32 getUiObjId() const;
  bool isMasterObjValid() const;
  bool isLoadedWaitOK() const;
  // The field is a halfword, but the factory stores the full result at 0x71005a0ac4 and 0x71005a2f70. A u16 return adds an AND #0xffff in both callers.
  u32 getView() const;
  u32 getLayer() const;
  bool isLayerPause() const;
  void setExtMeshAlpha(u32 index, f32 alpha);
  f32 getExtMeshAlpha(u32 index) const;
  int getExtMeshMax() const;
  int getExtMeshIdx(const char *name) const;
  const char *getExtMeshName(int index) const;
  bool isUpdated() const;
  const char *getDebugName() const;
  bool isBattle() const;
  GF_MOUNT_HANDLE *getMountHandle(GFATTACH attach) const;
  void setupExtraParts();
  void setEtcParam(int index, f32 value);
  int getEtcParamIndex(const char *name) const;
  bool isPartyObj() const;
  int getPartyID() const;
  bool isCollideModelClip() const;
  void setEnableCollideModelClip(bool isEnable);
  void setCollisionGround(bool isCollisionGround);

  GFOBJ_INFO *m_GFOBJ_INFO; // Inferred role: info; original member name unknown.

private:
  GfObj *m_obj;
};

static_assert(sizeof(GfObjAcc) == 0x10, "");

} // namespace gf
