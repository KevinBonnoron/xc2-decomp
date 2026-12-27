#pragma once
#include <functional>
#include <stddef.h>
#include <string.h>
#include <string>
#include <unordered_map>
#include <utility>

#include "dr/dr_draw_callback.h"
#include "framework/effect/effect_caster.h" // IWYU pragma: keep
#include "framework/manager_object.h"
#include "framework/render/rim_bloom_calc.h"
#include "ml/stl_custom_allocator.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h" // IWYU pragma: keep
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "ptlib/forcefield/particle_force_field.h"
#include "scn/scn_render_callback.h"
#include "types.h"

namespace mm {
struct Mat44;
struct Col4;

namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace ml {
class DrMdlObj;
struct DrMdlAfterImageParams;
struct VolumeFadeParams;
struct MdlVtxParticle;
class IDrDrawWorkInfo;
class Scn;
} // namespace ml

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace effect {
struct SendParam;
} // namespace effect

namespace fw {

struct VolumeFadeParams;
struct UpdateInfo;
class EffectData;
class EffectPack;
class RenderResource;
enum EF_CATEGORY : int;

struct AddForceParam : public ptlib::AddForceParam {};

class EffectManager : public mm::mtl::PtrSingleton<EffectManager>, public ManagerObject, public ml::IDrDrawCallback, public ml::IScnRender {
public:
  static const u32 LAYER_MAX = 32;
  static const u32 COMMON_EFFECT_MAX = 128;
  static const u32 unknown002 = 8;   // Inferred role: kizuna line slot count, slot 0 is unused; original name unknown.
  static const u32 unknown003 = 128; // Inferred role: kizuna line texture resource capacity; original name unknown.
  static const u32 unknown004 = 32;  // Inferred role: kizuna line texture capacity; original name unknown.
  static const u32 unknown005 = 32;  // Inferred role: volume fade param table size; original name unknown.

  struct CasterGroup {
    mm::mtl::IntrusiveList<EffectCasterSend> unknown00; // Inferred role: casters; original member name unknown.
  };

  // Inferred role: common effect; original type name unknown.
  struct unknown008 {
    RenderResource *unknown00; // Inferred role: resource; original member name unknown.
    EffectPack *unknown08;     // Inferred role: pack; original member name unknown.
  };

  // Inferred role: common effect file and the way it is handled once loaded (0 pack, 1 texture, 2 model); original type name unknown.
  struct unknown015 {
    const char *unknown00; // Inferred role: path; original member name unknown.
    int unknown08;         // Inferred role: kind; original member name unknown.
  };

  // Inferred role: parameters of one kizuna line level, read from EFF_KizunaLink; original type name unknown.
  struct unknown006 {
    f32 unknown00; // Inferred role: WaveSpeed / 100; original member name unknown.
    f32 unknown04; // Inferred role: WavePower / 100; original member name unknown.
    f32 unknown08; // Inferred role: WaveInterval / 100; original member name unknown.
    f32 unknown0c; // Inferred role: UTiling / 100; original member name unknown.
    f32 unknown10; // Inferred role: VTiling / 100; original member name unknown.
    f32 unknown14; // Inferred role: UScroll / 100; original member name unknown.
    f32 unknown18; // Inferred role: VScroll / 100; original member name unknown.
    f32 unknown1c; // Inferred role: Bloom / 100; original member name unknown.
    u8 unknown20;  // Inferred role: Red1; original member name unknown.
    u8 unknown21;  // Inferred role: Green1; original member name unknown.
    u8 unknown22;  // Inferred role: Blue1; original member name unknown.
    u8 unknown23;  // Inferred role: Alpha1; original member name unknown.
    u8 unknown24;  // Inferred role: Red2; original member name unknown.
    u8 unknown25;  // Inferred role: Green2; original member name unknown.
    u8 unknown26;  // Inferred role: Blue2; original member name unknown.
    u8 unknown27;  // Inferred role: Alpha2; original member name unknown.
  };

  class KizunaWork {
  public:
    static const u32 unknown001 = 20; // Inferred role: rope point count; original name unknown.
    static const u32 unknown002 = 8;  // Inferred role: effect handle count; original name unknown.

    KizunaWork();
    ~KizunaWork();
    void term();
    void init();
    void update();

    f32 unknown00; // Inferred role: gravity; original member name unknown.
    u32 unknown04; // Inferred role: line level; original member name unknown.
    u8 _08[0x10 - 0x08];
    mm::Vec3 unknown10;              // Inferred role: start position; original member name unknown.
    mm::Vec3 unknown20;              // Inferred role: end position; original member name unknown.
    mm::Vec3 unknown30[unknown001];  // Inferred role: rope points; original member name unknown.
    mm::Vec3 unknown170[unknown001]; // Inferred role: previous rope points; original member name unknown.
    mm::Vec3 unknown2b0[unknown001]; // Inferred role: rope velocities; original member name unknown.
    u32 unknown3f0[unknown002];      // Inferred role: effect handles; original member name unknown.
    mm::Vec3 unknown410;             // Inferred role: previous start position; original member name unknown.
    mm::Vec3 unknown420;             // Inferred role: previous end position; original member name unknown.
    u8 _430[0x440 - 0x430];
    mm::Vec3 unknown440;                                        // Inferred role: default offset; original member name unknown.
    f32 unknown450;                                             // Inferred role: rope length; original member name unknown.
    f32 unknown454;                                             // Inferred role: phase; original member name unknown.
    u8 unknown458;                                              // Inferred role: counter; original member name unknown.
    u8 unknown459;                                              // Role and original member name unknown.
    u8 unknown45a;                                              // Role and original member name unknown.
    u8 unknown45b;                                              // Inferred role: reset flag; original member name unknown.
    mm::mtl::IntrusivePtr<mm::mtl::ReferenceObject> unknown460; // Inferred role: unknown reference object; original type and member name unknown.
    ml::DrMdlObj *unknown468;                                   // Inferred role: model; original member name unknown.
  };

  typedef std::unordered_map<std::string, EffectPack *, std::hash<std::string>, std::equal_to<std::string>, ml::StlCustomAllocator<std::pair<const std::string, EffectPack *>>> PackMap;
  typedef std::unordered_map<std::string, EffectData *, std::hash<std::string>, std::equal_to<std::string>, ml::StlCustomAllocator<std::pair<const std::string, EffectData *>>> DataMap;

  static const unknown015 s_loadFileName[4]; // Game symbol fw::EffectManager::s_loadFileName (_ZN2fw13EffectManager14s_loadFileNameE).
  static bool s_bEFP;                        // Game symbol fw::EffectManager::s_bEFP (_ZN2fw13EffectManager6s_bEFPE).
  static bool s_bDispCost;                   // Game symbol fw::EffectManager::s_bDispCost (_ZN2fw13EffectManager11s_bDispCostE).

  EffectManager(mm::mtl::IAllocator *allocator, u32 count, ml::Scn *scn);
  ~EffectManager() override;
  bool initialize() override;
  bool finalize() override;
  virtual void update(const UpdateInfo &info);
  virtual void updateLayer(const UpdateInfo &info, u32 layer);
  virtual void updateLayerPost(const UpdateInfo &info, u32 layers);
  virtual void tail(const UpdateInfo &info, bool flag);
  bool isCommonLoaded();
  bool getAfterImageParams(u32 headIndex, u32 tailIndex, ml::DrMdlAfterImageParams &params);
  bool commonLoaded();
  void getNum(u32 &emitterNum, u32 &particleNum, u32 &drawNum);
  void es_clearall(bool isForce);
  static void efSystemEnd();
  void addPack(EffectPack *pack);
  void removePack(EffectPack *pack);
  EffectPack *findPack(const char *name);
  void addData(EffectData *data);
  void removeData(EffectData *data);
  EffectData *findData(const char *name);
  EffectData *searchData(const char *name);
  void setMasterPause(bool isPause);
  bool isMasterPause() const;
  void addCaster(EffectCasterBase *caster);
  void removeCaster(EffectCasterBase *caster);
  EffectCasterSend *getCaster(EffectCasterBase *caster);
  void remove(EffectCasterBase *caster);
  void changeLayerCaster(EffectCasterBase *caster, u32 layer, u32 newLayer);
  void sendCaster(EffectCasterBase *caster, mm::Mat44 &matrix, const char *name, int index);
  void sendCaster(EffectCasterBase *caster, f32 scale);
  void sendCasterFrame(EffectCasterBase *caster, f32 frame);
  void sendCasterStateName(EffectCasterBase *caster, const char *name);
  EffectCasterSend *getCasterCB(EffectCasterBase *caster);
  void addForce(const AddForceParam *param);
  bool getVolumeFadeParam(u32 index, ml::VolumeFadeParams &params);
  void setIBLSaturation(f32 saturation);
  void setDirScale(f32 scale);
  void setSpecScale(f32 scale);
  void setResponsiveAA(f32 responsiveAA);
  void setAllDisp(bool isDisp);
  void setDisableCollision(bool isDisable);
  u32 create(const char *name, EffectPack *pack, bool isLoop);
  void *search(const char *name, EffectPack *pack);
  u32 create(const char *name, EffectPack *pack, const effect::SendParam *param, bool isLoop);
  u32 create(void *data, bool isLoop);
  u32 create(void *data, const effect::SendParam *param, bool isLoop);
  u32 create(void *data, const mm::Mat44 &matrix, const mm::Vec3 &scale, bool isLoop);
  void create(void *data, EffectCasterBase *caster, int category, f32 scale, bool isLoop);
  void create(void *data, const effect::SendParam *param, EffectCasterBase *caster, int category, bool isLoop);
  void kill(u32 handle);
  void remove(u32 handle);
  void dead(u32 handle);
  u32 createKizunaLine();
  void destroyKizunaLine(u32 handle);
  void setDispAllKizunaLine(bool isDisp);
  void updateKizunaLine(u32 handle, const mm::Vec3 &start, const mm::Vec3 &end, u32 level);
  void fadeOutDead(u32 handle);
  void fadeOutDead(u32 handle, u32 frame);
  void setDisp(u32 handle, bool isDisp);
  void setAlpha(u32 handle, f32 alpha);
  void setSpeed(u32 handle, f32 speed);
  void setCategory(u32 handle, EF_CATEGORY category);
  void setViewnum(u32 handle, u32 viewnum);
  void setParamPosOnly(u32 handle, const effect::SendParam *param);
  void setParamPosOnly2(u32 handle, const effect::SendParam *param);
  // Inferred role: stores the root matrix of a caster; original name unknown.
  void unknown020(const mm::Mat44 &matrix) { memcpy(unknown760, &matrix, sizeof(unknown760)); }
  void setParam(u32 handle, const effect::SendParam *param);
  void setParam(u32 handle, const mm::Mat44 &matrix, const mm::Vec3 &scale, u8 unknown);
  void setParam(u32 handle, const mm::Vec3 &position, f32 scale);
  void setParam(u32 handle, EffectCasterBase *caster, int category, f32 scale);
  void setParam(u32 handle, EffectCasterBase *caster, const mm::Mat44 &matrix);
  void setParam(u32 handle, EffectCasterBase *caster, const mm::Vec3 &position);
  void setMatrix(u32 handle, const mm::Mat44 &matrix);
  void setParam(u32 handle, EffectCasterBase *caster, f32 scale);
  void setParam(u32 handle, const mm::Vec3 &position, const mm::Vec3 &scale);
  void setParam(u32 handle, const mm::Vec3 &position, const mm::Vec3 &rotation, const mm::Vec3 &scale);
  void setSignal(u32 handle);
  bool isExist(u32 handle);
  int getDeadFlag(u32 handle);
  bool isLoop(void *data) const;
  bool isLoop(const char *name, EffectPack *pack) const;
  bool containsCamAxis(void *data) const;
  bool containsCamAxis(const char *name, EffectPack *pack) const;
  void *seachAssetEffectHandle(const char *name);
  void efSystemStart(const ml::IDrDrawWorkInfo *info);
  static void *effectAllocSys(void *user, u32 size, u32 alignment, const char *name, u32 line);
  static void effectFreeSys(void *user, void *pointer);
  static void *effectAllocRes(void *user, u32 size, u32 alignment, const char *name, u32 line);
  static void effectFreeRes(void *user, void *pointer);
  static mtl::ALLOC_HANDLE effectSysHandle();
  static mtl::ALLOC_HANDLE effectResHandle();
  static void *debugReadFile(const char *path, int &size);
  static void debugReadFileEnd(void *data);
  static void debugOutputString(const char *string);
  static void warnOutputString(const char *string);
  static void *createMdl(const void *data, const char *name, int index, const void *group, int groupIndex);
  static void deleteMdl(void *model);
  static void *createLgt(u32 type, int index);
  static void deleteLgt(u32 type, void *light);
  static void setMdlPos(void *model, void *position);
  static void setMdlMatrix(void *model, void *matrix);
  static void setMdlAlpha(void *model, f32 alpha);
  static void setMdlColor(void *model, void *color);
  static void setMdlSpeed(void *model, void *speed);
  static void setLgtPos(u32 type, void *light, void *position);
  static void setLgtMatrix(u32 type, void *light, void *matrix);
  static void setLgtParam(u32 type, void *light, void *param);
  static void debugRenderer(void *work);
  static void *createGroup(int num, int flags);
  static void destroyGroup(void *group);
  static bool isEfSystemValid();
  u32 getEmitterForm(u32 handle);
  void getNumDetail(u32 &emitterNum, u32 &particleNum, u32 &drawNum, u32 &workNum);
  bool *getDispPTex();
  bool *getWorkTex();
  bool getDispEmitter();
  void setDispEmitter(bool isDisp);
  bool isOldVersion();
  void setOldVersion(bool isOldVersion);
  bool isDebugShader();
  void setDebugShader(bool isDebugShader);
  bool isPerfMonitoring();
  static void memoryDump();
  u32 createHateRing();
  bool updateHateRing(u32 handle, const mm::Vec3 &position, const f32 &rotation, bool isEnable, const f32 &scale);
  void destroyHateRing(u32 handle);
  u32 createHateRingVec();
  bool updateHateRingVec(u32 handle, const mm::Vec3 &position, const f32 &rotation, const f32 &scale, const mm::Col4 &color);
  void destroyHateRingVec(u32 handle);
  u32 createHateArrow();
  void destroyHateArrow(u32 handle);
  bool updateHateArrow(u32 handle, const mm::Vec3 &position, const f32 &rotation, const f32 &scale, const mm::Col4 &color);
  u32 createComboBall(u32 level);
  bool updateComboBall(u32 handle, const mm::Vec3 &position, const f32 &scale);
  void destroyComboBall(u32 handle);
  void setPerfLoggingCsv(bool isLogging);
  void begin() override;
  void end() override;
  void apply(const ml::IDrDrawWorkInfo *info) override;
  void opacityRender(const ml::IDrDrawWorkInfo *info) override;
  void alphaRender(const ml::IDrDrawWorkInfo *info) override;
  void lastRender(const ml::IDrDrawWorkInfo *info) override;
  void blurRender(const ml::IDrDrawWorkInfo *info) override;
  void finalRender(const ml::IDrDrawWorkInfo *info) override;

  mtl::ALLOC_HANDLE unknown28; // Inferred role: top handle; original member name unknown.
  mtl::ALLOC_HANDLE unknown2c; // Inferred role: sys handle; original member name unknown.
  mtl::ALLOC_HANDLE unknown30; // Inferred role: res handle; original member name unknown.
  u8 _34[0x38 - 0x34];
  mm::mtl::IAllocator *unknown38;                        // Inferred role: allocator; original member name unknown.
  ml::Scn *unknown40;                                    // Inferred role: scn; original member name unknown.
  mm::mtl::FixedArray<CasterGroup, LAYER_MAX> unknown48; // Inferred role: caster groups; original member name unknown.
  PackMap *unknown348;                                   // Inferred role: pack map; original member name unknown.
  DataMap *unknown350;                                   // Inferred role: data map; original member name unknown.
  f32 unknown358;                                        // Inferred role: unknown, one from the constructor; original member name unknown.
  bool unknown35c;                                       // Inferred role: unknown, false from the constructor; original member name unknown.
  u8 _35d[0x75c - 0x35d];
  u32 unknown75c; // Inferred role: unknown, zero from the constructor; original member name unknown.
  // Inferred role: identity matrix copied by the constructor; original member name and type unknown. Not an mm::Mat44: the empty constructor call of that member makes the compiler compute its
  // address at the start of the constructor, which takes one of the registers the game keeps for offset constants (704 instructions against 707); the game computes it next to the memcpy.
  f32 unknown760[16];
  mm::mtl::FixedVector<unknown008, COMMON_EFFECT_MAX> unknown7a0;  // Inferred role: resource lists released by the destructor and finalize; original member name unknown.
  mm::mtl::FixedVector<unknown008, COMMON_EFFECT_MAX> unknownfa8;  // Inferred role: resource lists released by the destructor and finalize; original member name unknown.
  mm::mtl::FixedVector<unknown008, COMMON_EFFECT_MAX> unknown17b0; // Inferred role: resource lists released by the destructor and finalize; original member name unknown.
  mm::mtl::FixedVector<unknown008, COMMON_EFFECT_MAX> unknown1fb8; // Inferred role: common effects; original member name unknown.
  u32 unknown27c0;                                                 // Inferred role: common effect load step, switched on by commonLoaded; original member name unknown.
  u8 _27c4[0x27c8 - 0x27c4];
  mm::mtl::FixedVector<unknown008, unknown003> unknown27c8; // Inferred role: kizuna line texture resources; original member name unknown.
  u32 unknown2fd0;                                          // Inferred role: kizuna line texture load step; original member name unknown.
  bool unknown2fd4;                                         // Inferred role: unknown, false from the constructor; original member name unknown.
  bool m_masterPause;
  bool unknown2fd6; // Inferred role: finalizing; original member name unknown.
  bool unknown2fd7; // Inferred role: resources not yet released by finalize, set by the constructor; original member name unknown.
  u8 unknown2fd8;   // Inferred role: caster buffer index flipped every tail; original member name unknown.
  u8 unknown2fd9;   // Inferred role: finalize step counter, nonzero once finalize has cleared the effect system; original member name unknown.
  u8 _2fda[0x2fe0 - 0x2fda];
  const VolumeFadeParams *m_volumeFadeParam[unknown005]; // Inferred role: volume fade params per effect type, read by getVolumeFadeParam; original member name unknown.
  RimBloomCalc m_rimBloomCalc[64];                       // Inferred role: rim bloom curves; original member name unknown (type-derived).
  // Layout evidence: gf::GfObjUtil::setDeadParticle (0x71005b450c) reads a pointer at 0x352e0 + 8 * attribute and copies the particle params it points to; the table ends at the kizuna lines.
  const ml::MdlVtxParticle *m_mdlVtxParticle[32];                             // Inferred role: dead particle params per attribute; original member name unknown (type-derived).
  KizunaWork unknown353e0[unknown002];                                        // Inferred role: kizuna lines; original member name unknown.
  mm::mtl::FixedVector<grlib::CGLibTextureBuffer *, unknown004> unknown37760; // Inferred role: kizuna line textures; original member name unknown.
  unknown006 unknown37868[6];                                                 // Inferred role: kizuna line level parameters; original member name unknown.
  f32 unknown37958[8]; // Inferred role: speed of each effect category, passed to effect::SystemManager::setCategorySpd; original member name unknown.
  u8 _37978[0x37980 - 0x37978];
};

static_assert(offsetof(EffectManager::KizunaWork, unknown10) == 0x10, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown30) == 0x30, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown170) == 0x170, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown2b0) == 0x2b0, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown3f0) == 0x3f0, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown410) == 0x410, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown440) == 0x440, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown450) == 0x450, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown458) == 0x458, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown460) == 0x460, "");
static_assert(offsetof(EffectManager::KizunaWork, unknown468) == 0x468, "");
static_assert(sizeof(EffectManager::KizunaWork) == 0x470, "");
static_assert(sizeof(EffectManager::CasterGroup) == 0x18, "");
static_assert(sizeof(RimBloomCalc) == 0xc88, "");
static_assert(offsetof(EffectManager, unknown28) == 0x28, "");
static_assert(offsetof(EffectManager, unknown2c) == 0x2c, "");
static_assert(offsetof(EffectManager, unknown38) == 0x38, "");
static_assert(offsetof(EffectManager, unknown48) == 0x48, "");
static_assert(offsetof(EffectManager, unknown348) == 0x348, "");
static_assert(offsetof(EffectManager, unknown350) == 0x350, "");
static_assert(offsetof(EffectManager, unknown75c) == 0x75c, "");
static_assert(offsetof(EffectManager, unknown760) == 0x760, "");
static_assert(offsetof(EffectManager, unknown7a0) == 0x7a0, "");
static_assert(offsetof(EffectManager, unknownfa8) == 0xfa8, "");
static_assert(offsetof(EffectManager, unknown17b0) == 0x17b0, "");
static_assert(offsetof(EffectManager, unknown1fb8) == 0x1fb8, "");
static_assert(offsetof(EffectManager, unknown27c0) == 0x27c0, "");
static_assert(offsetof(EffectManager, unknown27c8) == 0x27c8, "");
static_assert(offsetof(EffectManager, unknown2fd0) == 0x2fd0, "");
static_assert(offsetof(EffectManager, m_masterPause) == 0x2fd5, "");
static_assert(offsetof(EffectManager, unknown2fd6) == 0x2fd6, "");
static_assert(offsetof(EffectManager, unknown2fd7) == 0x2fd7, "");
static_assert(offsetof(EffectManager, unknown2fd8) == 0x2fd8, "");
static_assert(offsetof(EffectManager, unknown2fd9) == 0x2fd9, "");
static_assert(offsetof(EffectManager, m_volumeFadeParam) == 0x2fe0, "");
static_assert(offsetof(EffectManager, m_rimBloomCalc) == 0x30e0, "");
static_assert(offsetof(EffectManager, m_mdlVtxParticle) == 0x352e0, "");
static_assert(offsetof(EffectManager, unknown353e0) == 0x353e0, "");
static_assert(offsetof(EffectManager, unknown37760) == 0x37760, "");
static_assert(offsetof(EffectManager, unknown37958) == 0x37958, "");
static_assert(sizeof(EffectManager) == 0x37980, "");

} // namespace fw
