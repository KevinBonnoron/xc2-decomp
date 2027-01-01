#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/particle_intrusive_list.h"
#include "ptlib/particle_math.h"
#include "types.h"

namespace ptlib {

namespace material {
class MaterialTexture;
} // namespace material

class StaticAllocObj;
namespace renderer {
class StreamObj;
class StreamObjKizuna;
} // namespace renderer
struct CamParam;
struct FxHeader;
namespace math {
class KeyFrameIP;
} // namespace math

namespace emitter {

struct EmitterGroup;
class EmitterSetNode;
class ExtObj;
class ParticleObj;
struct EmitterParam;

class EmitterManager {
public:
  // Inferred role: per-parity kizuna work; the game names the type KizunaWork. The game's
  // FixedArray<KizunaWork, 8> constructor (0x710092dab8) is the inlined KizunaWork() of the eight entries,
  // which calls FixedArray<Vec3, 20>::assign (0x710092dce4) last.
  struct KizunaWork {
    // The store order follows the body order. Each pair of f32 is copied from a vec2f: with scalar f32 members or a
    // constructor of the pair the game's 8-byte stores are not produced (138 instructions against 139).
    KizunaWork() : unknown140(0) {
      unknown151 = 0;
      unknown152 = 1;
      unknown150 = 0xff;
      unknown148 = 0xff;
      unknown149 = 0xff;
      unknown14a = 0xff;
      unknown14b = 0xff;
      unknown14c = 0xff;
      unknown14d = 0xff;
      unknown14e = 0xff;
      unknown14f = 0xff;
      const vec2f one = {1.0f, 1.0f};
      unknown154 = one;
      unknown15c = one;
      unknown164 = vec2f();
      unknown16c = 0x3e99999a;
      unknown000.assign(mm::Vec3::zero);
    }

    // FixedArray<Vec3, 20>::assign writes x/y/z of each Vec3; Vec3's copy assignment reads only x/y/z and
    // ignores the 4-byte padding inside each element.
    mm::mtl::FixedArray<mm::Vec3, 20> unknown000; // Inferred role: 20 Vec3s; original member name unknown.
    // The game's constructor stores 0 at +0x140, 0xff at +0x148..+0x14f, 0xff at +0x150, 0 at +0x151,
    // 1 at +0x152, four 1.0f at +0x154..+0x160 (two vec2f), a zero vec2f at +0x164, and 0.3f at +0x16c.
    // +0x140 is an opaque 8-byte storage view: the constructor, updateKizunaPos and drawKizunaLine all use
    // 8-byte loads or copies. Its original semantic/pointer type is unknown. +0x16c is a 32-bit storage view;
    // u32 versus f32 is unresolved. +0x153 is natural padding before the 4-byte field at +0x154.
    u64 unknown140;   // Opaque 8-byte storage; original semantic/pointer type unknown.
    u8 unknown148;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown149;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown14a;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown14b;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown14c;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown14d;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown14e;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown14f;    // Role and original member name unknown; u8 storage, not proven bool.
    u8 unknown150;    // Role and original member name unknown.
    u8 unknown151;    // Role and original member name unknown.
    u8 unknown152;    // Role and original member name unknown.
    vec2f unknown154; // Inferred role: copied from the source work; original member name unknown.
    vec2f unknown15c; // Inferred role: uv scale of the line; original member name unknown.
    vec2f unknown164; // Inferred role: uv offset of the line, accumulated by updateKizunaPos; original member name unknown.
    u32 unknown16c;   // Role and original member name unknown; 32-bit storage view, u32 versus f32 unresolved.
  };

  // Inferred role: entry of the emitter table of unknown007; original type and member names unknown.
  struct unknown009 {
    u32 m_emitterForm; // Name from getEmitterForm; original member name unknown.
    u8 _04[0x20 - 0x04];
  };

  // Inferred role: entry of the particle table of unknown007; original type and member names unknown.
  // The table fills 0x13a30 to its size at 0xea7b0, which is 0x58 bytes for each of the 10000 particles of the pool.
  struct unknown022 {
    u8 _00[0x58];
  };

  // Inferred role: per-parity update work, allocated by init_sub; original type and member names unknown.
  struct unknown007 {
    // SystemManager::testRender (0x71009183d0) walks 8-byte entries up to the count at +0x4000 and passes the 2D textures to RenderScreenDebug.
    // getNum (draw count) and testRender both match with FixedVector's size at +0x4000.
    mm::mtl::FixedVector<material::MaterialTexture *, 2048> _0000;
    mm::mtl::FixedVector<unknown009, 2001> unknown4008;   // Inferred role: emitter table; original member name unknown.
    mm::mtl::FixedVector<unknown022, 10000> unknown13a30; // Inferred role: particle table; original member name unknown.
    u32 unknownea7b8;                                     // Inferred role: emitter count; original member name unknown.
    u32 unknownea7bc;                                     // Inferred role: particle count; original member name unknown.
    u32 unknownea7c0;                                     // Inferred role: draw count; original member name unknown.
    u32 unknownea7c4;                                     // Inferred role: work count; original member name unknown.
  };

  // Inferred: init calls clear on the object it has just constructed, before reloading the instance pointer for init_sub (0x7100923e18).
  EmitterManager() { clear(); }

  static EmitterManager *get();
  static EmitterManager *&getPtr();
  static void init();
  static void term();
  void clear();
  void init_sub(StaticAllocObj *allocator);
  void moveAfter();
  IntrusiveList<EmitterObj> &getEmitterActiveList();
  IntrusiveList<EmitterObj>::iterator getEmitterActiveIt(EmitterObj *emitter);
  EmitterObj *getEmitterFree();
  void addEmitterFree(EmitterObj *emitter);
  void removeEmitterActive(EmitterObj *emitter);
  void addEmitterActive(EmitterObj *emitter);
  void addEmitterActiveAfterParent(EmitterObj *emitter, EmitterObj *parent);
  ParticleObj *particleAlloc(EmitterObj *emitter, bool isFront);
  ParticleObj *getFreeParticle();
  void addFreeParticleFront(ParticleObj *particle);
  void addFreeParticleBack(ParticleObj *particle);
  void emitter_create_local_core(EmitterObj *emitter, int count, f32 frame, int param);
  size_t emitter_update(u32 category, f32 speed, bool isSkipDraw);
  void emitter_update_sub(CamParam &camParam, mm::mtl::FixedVector<EmitterObj *, 2001> &freeEmitters, u32 handle, bool isNoWait, f32 speed, mm::mtl::FixedVector<EmitterObj *, 2001> &updateEmitters,
                          bool isUnknown);
  void *createFunc(EmitterObj *emitter, ParticleObj *particle, f32 frame, int param);
  void *create_local01(EmitterObj *emitter, ParticleObj *particle, f32 frame, int param);
  ParticleObj *createCommon(EmitterObj *emitter);
  void createSpd(EmitterObj *emitter, EmitterArg *arg, math::KeyFrameIP &keyFrame, f32 frame, ParticleObj *particle, bool isKeyframe);
  void createScale01(EmitterArg *arg, EmitterObj *emitter, ParticleObj *particle, math::KeyFrameIP &keyFrame, f32 frame);
  void createRGB01(EmitterArg *arg, EmitterObj *emitter, ParticleObj *particle, math::KeyFrameIP &keyFrame, f32 frame);
  void emitter_set_param_pos_only(u32 handle, EmitterParam *param);
  void emitter_set_param_pos_only2(u32 handle, EmitterParam *param);
  void emitter_set_param(u32 handle, EmitterParam *param);
  void emitter_set_param(FxHeader *header, EmitterParam *param);
  void emitter_set_casname(u32 handle, const void *model, const char *name, int index, f32 frame, int flags);
  void emitter_set_casparam(u32 handle, const void *model, EmitterParam *param);
  void emitter_set_disp(u32 handle, int isDisp);
  void emitter_set_alpha(u32 handle, f32 alpha);
  void emitter_set_speed(u32 handle, f32 speed);
  void emitter_set_category(u32 handle, u32 category);
  void emitter_set_viewnum(u32 handle, int viewnum);
  void emitter_set_nowait(u32 handle, int isNoWait);
  void emitter_set_free_all_sub(bool isForce);
  void emitter_set_link(FxHeader *header);
  void emitter_create_local_common_life(EmitterObj *emitter, ParticleObj *particle, EmitterArg *arg);
  void emitter_create_local_common_child(EmitterObj *emitter, ParticleObj *particle, f32 frame, int param);
  void emitter_create_local_common_update_kfinit(EmitterObj *emitter, ParticleObj *particle, EmitterArg *arg);
  void emitter_create_local_common_rgba(EmitterObj *emitter, ParticleObj *particle, EmitterArg *arg, mm::Vec3 &color, mm::Vec3 &color2, f32 &scale);
  void emitter_create_local_common_rot_pivot_tex_uv1_field(EmitterObj *em, ParticleObj *particle, EmitterArg *arg);
  void emitter_pack_free(u64 pack);
  EmitterObj *emitter_alloc01(FxHeader *header, EmitterGroup *group, u32 key, ParticleObj *parent, int index, bool option, EmitterParam *param, f32 scale, int flags);
  void emitter_set_free(FxHeader *header, int frame);
  void emitter_set_free_arg(FxHeader *header);
  void emitter_set_unlink(FxHeader *header);
  void emitter_set_fadeout(u32 handle, int frame);
  void emitter_set_fadeout(FxHeader *header, int frame);
  void emitter_set_fadeout(void *owner, int frame);
  bool emitter_set_check(FxHeader *header);
  EmitterObj *emitter_free_core(EmitterObj *emitter);
  void updateFeedback(mm::mtl::FixedVector<EmitterObj *, 2001> &emitters, f32 speed);
  void move();
  FxHeader *emitter_set_search(int type, const char *name, void *owner, u32 category);

  mm::mtl::FixedArray<KizunaWork, 8> unknown00[2];  // Inferred role: kizuna works per update parity; original member name unknown.
  f32 unknown1700[(0x1720 - 0x1700) / sizeof(f32)]; // Inferred role: category speed; original member name unknown.
  ExtObj *unknown1720;                              // Inferred role: extension pool of 10000 entries (stride 0x240); original member name unknown.
  ParticleObj *m_pEmitterParticle;                  // Inferred role: particle pool of 10000 entries (stride 0x150). Evidence: name from the assertion string "m_pEmitterParticle" of init_sub.
  unknown002 *unknown1730;                          // Inferred role: shared data pool of 2000 entries (stride 0x90); original member name unknown.
  renderer::StreamObj *m_pRenderStreamArray;        // Inferred role: render stream pool of 2001 entries (stride 0x70). Evidence: name from the assertion string "m_pRenderStreamArray" of init_sub.
  renderer::StreamObjKizuna
      *m_pRenderStreamKizunaArray; // Inferred role: kizuna render streams, 8 entries (stride 0x40). Evidence: name from the assertion string "m_pRenderStreamKizunaArray" of init_sub.
  EmitterObj *m_pEmitterArray;     // Inferred role: emitter pool of 2001 entries (stride 0x320). Evidence: name from the assertion string "m_pEmitterArray" of init_sub.
  EmitterObj *unknown1750;         // Inferred role: p emitter top; original member name unknown.
  EmitterObj *unknown1758;         // Inferred role: p emitter top of the type 4 and 5 emitters; original member name unknown.
  EmitterObj *unknown1760;         // Inferred role: p emitter top of the type 2 emitters; original member name unknown.
  EmitterObj *unknown1768;         // Inferred role: cleared by move; original member name unknown.
  EmitterObj *unknown1770;         // Inferred role: last entry of the emitter pool; original member name unknown.
  mm::mtl::FixedVector<unknown007 *, 2> unknown1778; // Inferred role: update works; original member name unknown.
  u32 unknown1790;                                   // Inferred role: update parity; original member name unknown.
  u8 _1794[0x1798 - 0x1794];
  EmitterSetNode *unknown1798;               // Inferred role: emitter set pool of 2000 entries (stride 0x20); original member name unknown.
  StaticAllocObj *m_staticAllocObj;          // Inferred role: allocator of the manager's storage; member named after its type.
  IntrusiveList<EmitterObj> unknown17a8;     // Inferred role: active emitters; original member name unknown.
  IntrusiveList<EmitterObj> unknown17c0;     // Inferred role: free emitters; original member name unknown.
  IntrusiveList<ParticleObj> unknown17d8;    // Inferred role: free particles; original member name unknown.
  IntrusiveList<EmitterSetNode> unknown17f0; // Inferred role: emitter sets; original member name unknown.
  IntrusiveList<EmitterSetNode> unknown1808; // Inferred role: free emitter sets; original member name unknown.
};

static_assert(offsetof(EmitterManager::KizunaWork, unknown140) == 0x140, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown148) == 0x148, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown149) == 0x149, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown14a) == 0x14a, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown14b) == 0x14b, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown14c) == 0x14c, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown14d) == 0x14d, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown14e) == 0x14e, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown14f) == 0x14f, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown150) == 0x150, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown151) == 0x151, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown152) == 0x152, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown154) == 0x154, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown15c) == 0x15c, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown164) == 0x164, "");
static_assert(offsetof(EmitterManager::KizunaWork, unknown16c) == 0x16c, "");
static_assert(sizeof(EmitterManager::KizunaWork) == 0x170, "");
static_assert(sizeof(EmitterManager::unknown009) == 0x20, "");
static_assert(offsetof(EmitterManager::unknown007, _0000) == 0, "");
static_assert(offsetof(EmitterManager::unknown007, unknown4008) == 0x4008, "");
static_assert(offsetof(EmitterManager::unknown007, unknown13a30) == 0x13a30, "");
static_assert(offsetof(EmitterManager::unknown007, unknownea7b8) == 0xea7b8, "");
static_assert(sizeof(EmitterManager::unknown007) == 0xea7c8, "");
static_assert(offsetof(EmitterManager, unknown1700) == 0x1700, "");
static_assert(offsetof(EmitterManager, unknown1720) == 0x1720, "");
static_assert(offsetof(EmitterManager, unknown1730) == 0x1730, "");
static_assert(offsetof(EmitterManager, m_pEmitterParticle) == 0x1728, "");
static_assert(offsetof(EmitterManager, m_pRenderStreamArray) == 0x1738, "");
static_assert(offsetof(EmitterManager, m_pRenderStreamKizunaArray) == 0x1740, "");
static_assert(offsetof(EmitterManager, m_pEmitterArray) == 0x1748, "");
static_assert(offsetof(EmitterManager, unknown1750) == 0x1750, "");
static_assert(offsetof(EmitterManager, unknown1758) == 0x1758, "");
static_assert(offsetof(EmitterManager, unknown1760) == 0x1760, "");
static_assert(offsetof(EmitterManager, unknown1768) == 0x1768, "");
static_assert(offsetof(EmitterManager, unknown1770) == 0x1770, "");
static_assert(offsetof(EmitterManager, unknown1778) == 0x1778, "");
static_assert(offsetof(EmitterManager, unknown1790) == 0x1790, "");
static_assert(offsetof(EmitterManager, unknown1798) == 0x1798, "");
static_assert(offsetof(EmitterManager, m_staticAllocObj) == 0x17a0, "");
static_assert(offsetof(EmitterManager, unknown17a8) == 0x17a8, "");
static_assert(offsetof(EmitterManager, unknown17c0) == 0x17c0, "");
static_assert(offsetof(EmitterManager, unknown17d8) == 0x17d8, "");
static_assert(offsetof(EmitterManager, unknown17f0) == 0x17f0, "");
static_assert(offsetof(EmitterManager, unknown1808) == 0x1808, "");
static_assert(sizeof(EmitterManager) == 0x1820, "");

} // namespace emitter
} // namespace ptlib
