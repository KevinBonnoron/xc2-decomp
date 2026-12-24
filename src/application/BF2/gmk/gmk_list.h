#pragma once
#include "bdat.h"
#include "framework/resource/common_resource.h"
#include "gmk/gmk_acc.h"
#include "gmk/gmk_gob_event_listener.h"
#include "gmk/gmk_manager.h"
#include "ml/attr_transform.h"
#include "ml/scn.h"
#include "ml/threadval.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace gf {
class GfFieldGimmick;
} // namespace gf

namespace gmk {

class GmkSet;
class AGmkBase;
struct unknown072;
struct Xform;

// Inferred role: LVB chunk; original type name unknown.
struct unknown089 {
  u32 unknown00; // Inferred role: magic; original member name unknown.
  u32 unknown04; // Inferred role: size; original member name unknown.
  u32 unknown08; // Inferred role: version; original member name unknown.
  u32 unknown0c; // Inferred role: count; original member name unknown.
  u32 unknown10; // Inferred role: stride; original member name unknown.
  u32 unknown14; // Inferred role: gob info index; original member name unknown.
  u8 unknown18;  // Inferred role: flags; original member name unknown.
  u8 _19[0x20 - 0x19];
};

static_assert(sizeof(unknown089) == 0x20, "");

// Inferred role: LVB header; original type name unknown.
struct unknown090 {
  u32 unknown00; // Inferred role: magic; original member name unknown.
  u32 unknown04; // Inferred role: size; original member name unknown.
  u32 unknown08; // Inferred role: version; original member name unknown.
  u32 unknown0c; // Role and original member name unknown.
  u32 unknown10; // Inferred role: flags; original member name unknown.
  u8 _14[0x20 - 0x14];
};

static_assert(sizeof(unknown090) == 0x20, "");

constexpr u32 LVB_UNKNOWN_1112299084 = 0x424c564c; // Inferred role: LVB magic "LVLB"; original name unknown.
constexpr u32 LVB_UNKNOWN_3 = 3;                   // Inferred role: LVB version; original name unknown.
constexpr u32 LVB_UNKNOWN_1297237592 = 0x4d524658; // Inferred role: xform chunk magic "XFRM"; original name unknown.
constexpr u32 LVB_UNKNOWN_2 = 2;                   // Inferred role: xform chunk version; original name unknown.
constexpr u32 LVB_UNKNOWN_1330007625 = 0x4f464e49; // Inferred role: gob info chunk magic "INFO"; original name unknown.
constexpr u32 LVB_UNKNOWN_4 = 4;                   // Inferred role: gob info chunk version; original name unknown.
constexpr u32 LVB_UNKNOWN_1196577875 = 0x47525453; // Inferred role: string chunk magic "STRG"; original name unknown.

// Inferred role: turns the string offsets of one gimmick record into pointers, nothing for most lists; original name unknown.
template <typename GOB> inline void unknown022(u8 *record, const char *strings) {}

class IGmkList {
public:
  struct CreateInfo {
    CreateInfo() : m_gmkSet(nullptr), unknown140(0.0f, 0.0f, 0.0f), unknown150(0.0f) {}

    // Inferred helper: checks that the list was created with a memory and a file path; original name unknown.
    bool unknown001() const { return m_ALLOC_HANDLE.isValid() && !unknown10.empty(); }

    // Inferred helper: true when the list is rotated or moved from the origin; original name unknown.
    bool unknown002() const { return unknown150 != 0.0f || !unknown140.unknown003(); }

    // Inferred helper: matrix of the rotation and position of the list; original name unknown.
    void unknown003(mm::Mat44 &matrix) const {
      if (!unknown002()) {
        matrix = mm::Mat44::identity;
      } else {
        matrix.setRotY(unknown150);
        mm::Vec3 translation = unknown140;
        matrix.rows[3][0] += translation.x;
        matrix.rows[3][1] += translation.y;
        matrix.rows[3][2] += translation.z;
      }
    }

    mtl::ALLOC_HANDLE m_ALLOC_HANDLE; // Inferred role: memory; original member name unknown.
    GmkSet *m_gmkSet;                 // Inferred role: set; original member name unknown.
    mm::mtl::FixStr<256> unknown10;   // Inferred role: path; original member name unknown.
    mm::mtl::FixStr<32> unknown114;   // Inferred role: bdat name; original member name unknown.
    mm::Vec3 unknown140;              // Inferred role: position; original member name unknown.
    f32 unknown150;                   // Inferred role: rotation; original member name unknown.
  };

  virtual ~IGmkList() {}
  virtual GmkType getGmkType() const = 0;
  virtual bool isValid() const = 0;
  virtual const CreateInfo &getCreateInfo() const = 0;
  virtual u32 getInstNum() const = 0;
  virtual const AGmkBase *getInst(u32 index) const = 0;
  virtual u8 *getBindedBdatFp() const = 0;
  virtual void setUpdateGmkNumPerFrame(u32 num) = 0;
  virtual void create(const CreateInfo &info) = 0;
  virtual void dispose() = 0;
  virtual void update(f32 deltaTime) = 0;
  virtual bool updateImmediate() = 0;
  virtual void debugUpdateMmf() = 0;
  virtual void debugDraw() const = 0;
  virtual u32 debugGetDocId() const { return 0; }
};

template <typename T, typename BDAT_INFO, u32 MAGIC, u32 VERSION, typename GOB> class TGmkList : public IGmkList {
public:
  explicit TGmkList(u32 updateGmkNumPerFrame)
      : resource(nullptr), data(nullptr), xformChunk(nullptr), xforms(nullptr), gobInfoChunk(nullptr), gobInfos(nullptr), gmkChunk(nullptr), gmkData(nullptr), strings(nullptr), bdatFp(nullptr),
        seq(nullptr), updateGmkNumPerFrame(updateGmkNumPerFrame), updateGmkIndex(0) {
    GmkGobEventListener::createInstance();
  }

  ~TGmkList() override {
    dispose();
    GmkGobEventListener::disposeInstance();
  }

  // Inferred name; shared by every gimmick class for the TGmkList templates.
  GmkType getGmkType() const override { return T::GMK_TYPE; }

  bool isValid() const override {
    if (data == nullptr) {
      return false;
    }
    if (!createInfo.unknown114.empty() && bdatFp == nullptr) {
      return false;
    }
    if (gmkChunk == nullptr) {
      return false;
    }
    return gmkChunk->unknown00 == MAGIC;
  }

  const CreateInfo &getCreateInfo() const override { return createInfo; }
  u32 getInstNum() const override { return gmkInsts.size(); }
  const AGmkBase *getInst(u32 index) const override { return &gmkInsts[index]; }
  u8 *getBindedBdatFp() const override { return bdatFp; }
  void setUpdateGmkNumPerFrame(u32 num) override { updateGmkNumPerFrame = num; }

  void create(const CreateInfo &info) override {
    dispose();
    createInfo = info;
    resource = fw::CommonResource::request(info.m_ALLOC_HANDLE, createInfo.unknown10.c_str(), 9, false);
    seq = &TGmkList::seqWaitResourceLoaded;
    if (!createInfo.unknown114.empty()) {
      bdatFp = Bdat::getFP(createInfo.unknown114.c_str());
      if (bdatFp == nullptr) {
        dispose();
      }
    }
  }

  void dispose() override {
    GmkAccManager::invalidateAccs(*this);
    seq = nullptr;
    disposeGmk();
    if (resource != nullptr) {
      resource->release();
      resource = nullptr;
    }
    createInfo = CreateInfo();
  }

  void update(f32 deltaTime) override {
    if (seq) {
      (this->*seq)(deltaTime);
    }
  }

  bool updateImmediate() override {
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
    return isValidList;
  }

  void debugUpdateMmf() override {
    if (!isValid()) {
      return;
    }
    if (ml::Scn::sys() == nullptr || ml::Scn::sys()->getCam(-1) == nullptr) {
      return;
    }
    const mm::Vec3 &cameraPosition = ml::Scn::sys()->getCam(-1)->unknown70.m_front->unknown00.unknown10;
    for (T *gmk = gmkInsts.begin(); gmk != gmkInsts.end(); gmk++) {
      if (gmk->AGmkBase::m_createBaseInfo.m_xform == nullptr) {
        continue;
      }
      f32 x = cameraPosition.x - gmk->AGmkBase::m_createBaseInfo.m_xform->unknown00.x;
      f32 z = cameraPosition.z - gmk->AGmkBase::m_createBaseInfo.m_xform->unknown00.z;
      if (x * x + z * z > unknown005 * unknown005) {
        continue;
      }
      gmk->debugUpdateMmf();
    }
  }

  void debugDraw() const override {
    if (!isValid()) {
      return;
    }
    if (ml::Scn::sys() == nullptr || ml::Scn::sys()->getCam(-1) == nullptr) {
      return;
    }
    const mm::Vec3 &cameraPosition = ml::Scn::sys()->getCam(-1)->unknown70.m_front->unknown00.unknown10;
    for (const T *gmk = gmkInsts.begin(); gmk != gmkInsts.end(); gmk++) {
      if (gmk->AGmkBase::m_createBaseInfo.m_xform == nullptr) {
        continue;
      }
      f32 x = cameraPosition.x - gmk->AGmkBase::m_createBaseInfo.m_xform->unknown00.x;
      f32 z = cameraPosition.z - gmk->AGmkBase::m_createBaseInfo.m_xform->unknown00.z;
      if (x * x + z * z > unknown005 * unknown005) {
        continue;
      }
      gmk->debugDraw();
    }
  }

  // gf::GfFieldGimmick::gevMapjump indexes gmkInsts of the effect lists directly.
  friend class gf::GfFieldGimmick;

protected:
  static constexpr f32 unknown005 = 100.0f; // Inferred role: debug distance; original name unknown.

  virtual void createGmk(void *data);
  bool initGmkBdatInfo(BDAT_INFO &bdatInfo, int &index, const AGmkBase &gmk);

  virtual void disposeGmk() {
    gmkInsts.destroy();
    bdatInfos.destroy();
    data = nullptr;
    xformChunk = nullptr;
    xforms = nullptr;
    gobInfoChunk = nullptr;
    gobInfos = nullptr;
    gmkChunk = nullptr;
    gmkData = nullptr;
    strings = nullptr;
  }

  virtual void onResetUpdateGmkIndex() {}

  void seqWaitResourceLoaded(f32) {
    if (resource->valid()) {
      void *assetData = resource->getAssetData();
      if (assetData == nullptr) {
        dispose();
        return;
      }
      createGmk(assetData);
      seq = &TGmkList::seqUpdate;
    }
  }

  void seqUpdate(f32 deltaTime) {
    if (!isValid() || updateGmkNumPerFrame == 0) {
      return;
    }
    u32 num = gmkInsts.size();
    if (num == 0) {
      return;
    }
    if (num <= updateGmkIndex) {
      updateGmkIndex = 0;
      onResetUpdateGmkIndex();
    }
    u32 updateNum = mm::min(updateGmkNumPerFrame, num);
    if (updateNum == 0) {
      return;
    }
    f32 updateDeltaTime = static_cast<f32>((num + updateNum - 1) / updateNum) * deltaTime;
    for (u32 i = 0; i < updateNum; i++, updateGmkIndex++) {
      if (num <= updateGmkIndex) {
        updateGmkIndex = 0;
        onResetUpdateGmkIndex();
        return;
      }
      gmkInsts[updateGmkIndex].update(updateDeltaTime);
    }
  }
  CreateInfo createInfo;
  fw::CommonResource *resource;
  void *data;
  const unknown089 *xformChunk;
  Xform *xforms;
  const unknown089 *gobInfoChunk;
  unknown072 *gobInfos;
  const unknown089 *gmkChunk;
  u8 *gmkData;
  const char *strings;
  u8 *bdatFp;
  void (TGmkList::*seq)(f32);
  mm::mtl::Vector<BDAT_INFO> bdatInfos;
  mm::mtl::Vector<T> gmkInsts;
  u32 updateGmkNumPerFrame;
  u32 updateGmkIndex;
};

} // namespace gmk
