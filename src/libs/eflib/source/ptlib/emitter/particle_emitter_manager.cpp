#include "ptlib/emitter/particle_emitter_manager.h"

#include <math.h>
#include <new>
#include <string.h>

#include "dr/dr_gpu_check_base.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_shader.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_vector.h"
#include "ptlib/emitter/compute/particle_emitter_compute.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/emitter/particle_emitter_ext.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/emitter/particle_emitter_particle.h"
#include "ptlib/emitter/particle_emitter_set_node.h"
#include "ptlib/forcefield/particle_force_field.h"
#include "ptlib/material/particle_material_manager.h"
#include "ptlib/math/particle_keyframe_ip.h"
#include "ptlib/particle_math.h"
#include "ptlib/particle_noise.h"
#include "ptlib/particle_stack_allocater.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_eff_state.h"
#include "ptlib/renderer/particle_renderer_manager.h"
#include "ptlib/renderer/particle_renderer_obj.h"
#include "ptlib/renderer/particle_renderer_shader.h"
#include "ptlib/renderer/particle_renderer_stream.h"
#include "ptlib/renderer/particle_renderer_stream_kizuna.h"

namespace ptlib {

namespace emitter {

namespace {
EmitterManager *s_instance;

// Inferred role: value of ParticleParam::unknownb8 for each EmitterArg::unknownc4; original name unknown.
// The size is inferred: the last value that is not zero has index 13 (table at 0x7100f84c18), four zero words follow it, and unrelated integers start at 0x7100f84c60.
const f32 unknown018[16] = {0.0f, -1.0f, -2.0f, 0.0f, 3.0f, 2.0f, 1.0f, 4.0f, 2.0f, -3.0f, 0.0f, 0.0f, -3.0f, 2.0f, 0.0f, 0.0f};

// Inferred role: draws three values, each between base - range and base + range; original name unknown.
inline void unknown019(f32 &x, f32 &y, f32 &z, const math::Vec3r &range, u32 &seed) {
  x = range.unknown00 + range.unknown0c * math::unknown001(seed);
  y = range.unknown04 + range.unknown10 * math::unknown001(seed);
  z = range.unknown08 + range.unknown14 * math::unknown001(seed);
}

// Inferred role: the same for two values; original name unknown.
inline void unknown020(vec2f &result, const vec2f &base, const vec2f &range, u32 &seed) {
  result.unknown00 = base.unknown00 + range.unknown00 * math::unknown001(seed);
  result.unknown04 = base.unknown04 + range.unknown04 * math::unknown001(seed);
}

// Sets a flip flag, always for the mode 1 and at random for the mode 2.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: EmitterManager::emitter_create_local_common_rot_pivot_tex_uv1_field (0x71009291a0). A loop over the three modes and switches written in place order the mode comparisons differently.
inline void setFlipFlag(u8 &flags, u8 mode, u8 flag, u32 &seed) {
  switch (mode) {
  case 1:
    flags |= flag;
    break;
  case 2:
    if ((math::unknown009(seed) & 1) != 0) {
      flags |= flag;
    }
    break;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: EmitterManager::emitter_set_search (0x710092852c, 90 instructions). Returns the first emitter set of the pack type with the name, or null. Measured without it: one loop with
// return 88, one loop with a result variable 90 with the result and length registers swapped, two loops written in place 89.
inline FxHeader *searchSetOfType(IntrusiveList<EmitterSetNode> &sets, int type, const char *path, size_t len) {
  for (IntrusiveList<EmitterSetNode>::iterator it = sets.begin(); it != sets.end(); ++it) {
    FxHeader *header = it->unknown18;
    if (header->unknown48 == type && header->unknown0b == len && strncmp(path, header->unknown14, len) == 0) {
      return header;
    }
  }
  return nullptr;
}
} // namespace

int EmitterObj::getParentParticleState() const {
  if (unknown80 == nullptr) {
    return 0;
  }
  if (unknown80->m_extParam->m_emParent != nullptr) {
    if (unknown88 != unknown80->unknown138) {
      return 2;
    }
    return 1;
  }
  return 2;
}

void EmitterObj::emitter_dead(u8 value) {
  unknown188 = value;
  for (IntrusiveList<ParticleObj>::iterator it = unknown40.begin(); it != unknown40.end(); ++it) {
    if (it->m_particleParam.unknownb0 == 0x7fff) {
      it->m_particleParam.unknownb0 = 0;
    }
  }
}

f32 EmitterObj::getCateSpd() {
  EmitterManager *manager = EmitterManager::getPtr();
  return manager->unknown1700[m_param.unknown90];
}

int EmitterObj::move_func(f32 speed, int isMove) {
#line 1933 "ptlib/emitter/particle_emitter.cpp"
  MM_ASSERT(m_move_type < MOVE_TYPE_MAX);
  switch (m_move_type) {
  case MOVE_TYPE_UNKNOWN_1:
    return move01_type0(speed, isMove);
  case MOVE_TYPE_UNKNOWN_2:
    return move01_type1(speed, isMove);
  case MOVE_TYPE_UNKNOWN_3:
    move01_type9(speed, isMove);
    break;
  case MOVE_TYPE_UNKNOWN_4:
    return move01_type_model(speed, isMove);
  case MOVE_TYPE_UNKNOWN_5:
    return move01_type5(speed, isMove);
  case MOVE_TYPE_UNKNOWN_6:
    return move01_type12(speed, isMove);
  }
  return 0;
}

void EmitterManager::clear() {
  unknown1778.clear();
  unknown1790 = 0;
  m_pEmitterArray = nullptr;
  unknown17a8.clear();
  unknown17c0.clear();
  unknown17f0.clear();
  unknown1808.clear();
  unknown1798 = nullptr;
  unknown1770 = nullptr;
  unknown1768 = nullptr;
  unknown1760 = nullptr;
  unknown1758 = nullptr;
  unknown1750 = nullptr;
}

// Inferred macro name; macros leave no trace in the binary. Allocates a pool of the manager and clears it; the message is sent without a test of the pointer, as in the game.
#define ALLOC_CLEARED_POOL(pool, type, count, name, message)                                                                                                                                           \
  pool = static_cast<type *>(m_staticAllocObj->sysAlloc(sizeof(type) * (count), 0x10, nullptr, 0));                                                                                                    \
  efAstMsg(name, message);                                                                                                                                                                             \
  memset(pool, 0, sizeof(type) * (count))

void EmitterManager::init_sub(StaticAllocObj *allocator) {
  clear();
  TurbulenceN::init();
  m_staticAllocObj = allocator;
  unknown1798 = static_cast<EmitterSetNode *>(m_staticAllocObj->sysAlloc(sizeof(EmitterSetNode) * 2000, 0x10, nullptr, 0));
  for (u32 i = 0; i < 2000; i++) {
    new (&unknown1798[i]) EmitterSetNode;
    unknown1808.push_back(&unknown1798[i]);
  }
  unknown1730 = static_cast<unknown002 *>(m_staticAllocObj->sysAlloc(sizeof(unknown002) * 2000, 0x10, nullptr, 0));
  for (u32 i = 0; i < 2000; i++) {
    new (&unknown1730[i]) unknown002;
  }
  ALLOC_CLEARED_POOL(unknown1720, ExtObj, 10000, "m_pEmitterParticle", "emitter_particle ExtObj alloc failed");
  for (u32 i = 0; i < 10000; i++) {
    new (&unknown1720[i]) ExtObj;
  }
  ALLOC_CLEARED_POOL(m_pEmitterParticle, ParticleObj, 10000, "m_pEmitterParticle", "emitter_particle alloc failed");
  for (u32 i = 0; i < 10000; i++) {
    new (&m_pEmitterParticle[i]) ParticleObj;
    // Measured: indexing the pool again here swaps two registers of the game's code.
    ParticleObj *particle = &m_pEmitterParticle[i];
    particle->m_extParam = &unknown1720[i];
  }
  ALLOC_CLEARED_POOL(m_pRenderStreamArray, renderer::StreamObj, 2001, "m_pRenderStreamArray", "emitter alloc failed");
  for (u32 i = 0; i < 2001; i++) {
    new (&m_pRenderStreamArray[i]) renderer::StreamObj;
  }
  ALLOC_CLEARED_POOL(m_pRenderStreamKizunaArray, renderer::StreamObjKizuna, 8, "m_pRenderStreamKizunaArray", "emitter alloc failed");
  for (u32 i = 0; i < 8; i++) {
    new (&m_pRenderStreamKizunaArray[i]) renderer::StreamObjKizuna;
  }
  ALLOC_CLEARED_POOL(m_pEmitterArray, EmitterObj, 2001, "m_pEmitterArray", "emitter alloc failed");
  for (u32 i = 0; i < 2001; i++) {
    EmitterObj *emitter = &m_pEmitterArray[i];
    // The game clears the render stream before the construction; measured: without this store init_sub has 542 instructions against 545.
    emitter->unknown60 = nullptr;
    new (&m_pEmitterArray[i]) EmitterObj;
    emitter->unknown276 = i;
    emitter->unknown60 = &m_pRenderStreamArray[i];
  }
  for (u32 i = 0; i < 2000; i++) {
    m_pEmitterArray[i].unknownc0 = &unknown1730[i];
    addEmitterFree(&m_pEmitterArray[i]);
  }
  unknown1770 = &m_pEmitterArray[2000];
  unknown17f0.clear();
  for (u32 i = 0; i < 2; i++) {
    unknown007 *work = static_cast<unknown007 *>(m_staticAllocObj->sysAlloc(sizeof(unknown007), 0x10, nullptr, 0));
    new (work) unknown007;
    unknown1778.push_back(work);
  }
  for (u32 i = 0; i < 10000; i++) {
    m_pEmitterParticle[i].initUtilObj();
    m_pEmitterParticle[i].unknown13c = i;
    addFreeParticleBack(&m_pEmitterParticle[i]);
  }
}

#undef ALLOC_CLEARED_POOL

void EmitterManager::init() {
// The assertion and StaticAllocObj::create record their line numbers.
#line 44 "ptlib/emitter/particle_emitter_manager.cpp"
  MM_ASSERT(!getPtr());
#line 59
  StaticAllocObj *allocator = StaticAllocObj::create(0xc9ca50, __FILE__, __LINE__);
  getPtr() = static_cast<EmitterManager *>(allocator->sysAlloc(sizeof(EmitterManager), 0x10, nullptr, 0));
  if (getPtr() != nullptr) {
    new (getPtr()) EmitterManager;
    getPtr()->init_sub(allocator);
  }
  forcefield::FfManager::init();
  ComputeManager::init();
}

EmitterManager *EmitterManager::get() {
#line 21 "ptlib/emitter/particle_emitter_manager.cpp"
  MM_ASSERT(getPtr());
  return getPtr();
}

EmitterManager *&EmitterManager::getPtr() { return s_instance; }

void EmitterManager::moveAfter() {}

void EmitterManager::term() {
  // The assertion records its line number.
#line 78
  MM_ASSERT(getPtr());
  ComputeManager::term();
  forcefield::FfManager::term();
  for (u32 i = 0; i < 2; i++) {
    unknown007 *work = getPtr()->unknown1778[i];
    work->unknown13a30.clear();
    work->unknown4008.clear();
    work->_0000.clear();
  }
  for (auto it = getPtr()->unknown17a8.begin(); it != getPtr()->unknown17a8.end(); ++it) {
    EmitterObj &emitter = *it;
    if (emitter.unknown60 != nullptr) {
      emitter.unknown60->release();
    }
    emitter.releaseParticleAll();
  }
  for (u32 i = 0; i < 10000; i++) {
    if (getPtr()->m_pEmitterParticle[i].unknown13e != 0) {
      ParticleManager::get()->deleteMdl(getPtr()->m_pEmitterParticle[i].m_extParam->unknown110);
      getPtr()->m_pEmitterParticle[i].m_extParam->unknown110 = nullptr;
    }
    if (getPtr()->m_pEmitterParticle[i].unknown144 != 0) {
      ParticleManager::get()->deleteLgt(getPtr()->m_pEmitterParticle[i].m_extParam->unknown110_u8, getPtr()->m_pEmitterParticle[i].m_extParam->unknown108);
    }
  }
  for (u32 i = 0; i < 8; i++) {
    getPtr()->m_pRenderStreamKizunaArray[i].~StreamObjKizuna();
  }
  for (u32 i = 0; i < 2001; i++) {
    getPtr()->m_pRenderStreamArray[i].~StreamObj();
  }
  for (u32 i = 0; i < 2001; i++) {
    EmitterObj *emitter = &getPtr()->m_pEmitterArray[i];
    if (emitter->unknown60 != nullptr) {
      emitter->unknown60->release();
    }
    emitter->releaseParticleAll();
  }
  getPtr()->unknown1778.clear();
  StaticAllocObj::destroy(getPtr()->m_staticAllocObj);
  getPtr() = nullptr;
}

void EmitterObj::remove_particle_free_tbl(ParticleObj *particle) {
  unknown40.erase(particle);
  particle->particle_clear_union();
  EmitterManager::get()->addFreeParticleFront(particle);
}

void EmitterObj::releaseParticleAll() {
  IntrusiveList<ParticleObj>::iterator it = unknown40.begin();
  while (it != unknown40.end()) {
    ParticleObj &particle = *it;
    unknown40.erase(it);
    EmitterManager::get()->addFreeParticleFront(&particle);
    it = unknown40.begin();
  }
}

void EmitterObj::emitter_set_param_sub_pos_only2(EmitterParam *param) {
  if (unknown80 == nullptr) {
    m_param.unknown00.unknown30 = mm::Vec3(param->unknown00.unknown30);
  }
  ParticleManager::get()->update_model_spd(this, 1.0f);
}

void EmitterObj::emitter_set_param_sub(EmitterParam *param) {
  u32 type;
  if (unknown80 == nullptr) {
    memcpy(&m_param.unknown00, param, sizeof(unknown001));
    if (unknown98 == nullptr) {
      return;
    }
    type = unknown98->unknown109;
    if (type == 0xff) {
      m_param.unknown40 = param->unknown40;
    } else if (type - 1 < 0xe) {
      m_param.unknown60 = param->unknown60;
    }
    m_param.unknown6c = param->unknown6c;
    m_param.unknown50 = param->unknown50;
    m_param.unknown70 = param->unknown70;
    f32 radius = param->unknown68;
    if (radius > 0.0f && m_pGpuCheck == nullptr) {
      mm::Vec3NA start = unknown98->unknown14;
      mm::Vec3NA end = unknown98->unknown44;
      f32 dy = start.y - end.y;
      f32 dx = start.x - end.x;
      f32 dz = start.z - end.z;
      unknown31c = sqrtf(dx * dx + dy * dy + dz * dz);
      unknown31c = (unknown31c + (unknown98->unknown9c + unknown98->unknowna0)) * 1.5f;
      const DrDrawWorkInfoEF *info = renderer::RenderManager::get()->getRenderGrObj()->unknown258;
      if (unknown31c < radius) {
        unknown318 = radius;
      } else {
        unknown318 = unknown31c;
      }
      m_pGpuCheck = ml::DrGpuCheckBase::createEffGpuCheckObj(info->unknown560);
    }
  } else {
    type = unknown98->unknown109;
  }
  if (type == 0xff) {
    m_param.unknown40 = param->unknown40;
  }
  m_param.unknown71 = param->unknown71;
  m_param.unknown72 = param->unknown72;
  m_param.unknown73 = param->unknown73;
  if (param->speed >= 0.0f) {
    m_param.speed = param->speed;
  }
  if (param->unknown90 != -1) {
    m_param.unknown90 = param->unknown90;
  }
  m_param.unknown7c = param->unknown7c;
  m_param.unknown74 = param->unknown74;
  m_param.unknown76 = param->unknown76;
  m_param.unknown77 = param->unknown77;
  m_param.unknown80 = param->unknown80;
  m_param.unknown84 = param->unknown84;
  m_param.unknown88 = param->unknown88;
  m_param.unknown8c = param->unknown8c;
  m_param.unknown94 = param->unknown94;
}

IntrusiveList<EmitterObj> &EmitterManager::getEmitterActiveList() { return unknown17a8; }

IntrusiveList<EmitterObj>::iterator EmitterManager::getEmitterActiveIt(EmitterObj *emitter) { return unknown17a8.find(emitter); }

EmitterObj *EmitterManager::getEmitterFree() {
  if (unknown17c0.m_size == 0) {
    return nullptr;
  }
  IntrusiveList<EmitterObj>::iterator it = unknown17c0.begin();
  EmitterObj &emitter = *it;
  unknown17c0.erase(it);
  return &emitter;
}

void EmitterManager::addEmitterFree(EmitterObj *emitter) {
  if (emitter->unknown60 != nullptr) {
    emitter->unknown60->release();
  }
  emitter->releaseParticleAll();
  unknown17c0.push_back(emitter);
}

void EmitterManager::removeEmitterActive(EmitterObj *emitter) {
  if (emitter->unknown60 != nullptr) {
    emitter->unknown60->release();
  }
  emitter->releaseParticleAll();
  unknown17a8.erase(getEmitterActiveIt(emitter));
}

void EmitterManager::addEmitterActive(EmitterObj *emitter) { unknown17a8.push_back(emitter); }

void EmitterManager::addEmitterActiveAfterParent(EmitterObj *emitter, EmitterObj *parent) { unknown17a8.push_back(emitter); }

ParticleObj *EmitterManager::particleAlloc(EmitterObj *emitter, bool isFront) {
  ParticleObj *et = getFreeParticle();
  if (et != nullptr) {
    if (isFront) {
      emitter->unknown40.push_front(et);
    } else {
      emitter->unknown40.push_back(et);
    }
    u8 isModel = 1;
    if (emitter->unknown98 == nullptr || emitter->unknown98->unknown00 != 4) {
      isModel = 0;
    }
    et->unknown13e = isModel;
    u8 isLight = 1;
    if (emitter->unknown98 == nullptr || emitter->unknown98->unknown00 != 5) {
      isLight = 0;
    }
    et->unknown144 = isLight;
    et->initUtilObj();
    et->m_particleParam.unknown10 = et->m_particleParam.unknown00;
    et->getExtParam().m_emParent = emitter;
#line 893
    MM_ASSERT(et->getExtParam().getEmParent());
  }
  return et;
}

ParticleObj *EmitterManager::getFreeParticle() {
  if (unknown17d8.m_size < 1) {
    return nullptr;
  }
  IntrusiveList<ParticleObj>::iterator it = unknown17d8.begin();
  if (it == unknown17d8.end()) {
    return nullptr;
  }
  ParticleObj *particle = it.get();
  unknown17d8.erase(it);
  particle->m_particleParam.unknown001();
  return particle;
}

void EmitterManager::addFreeParticleFront(ParticleObj *particle) { unknown17d8.push_front(particle); }

void EmitterManager::addFreeParticleBack(ParticleObj *particle) { unknown17d8.push_back(particle); }

void EmitterManager::emitter_set_param_pos_only(u32 handle, EmitterParam *param) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      if (it->unknown80 == nullptr) {
        memcpy(&it->m_param.unknown00, param, sizeof(unknown001));
      }
      ParticleManager::get()->update_model_spd(it.get(), 1.0f);
    }
  }
}

void EmitterManager::emitter_set_param_pos_only2(u32 handle, EmitterParam *param) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->emitter_set_param_sub_pos_only2(param);
    }
  }
}

void EmitterManager::emitter_set_param(u32 handle, EmitterParam *param) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->emitter_set_param_sub(param);
    }
  }
  f32 skip = param->unknown7c;
  if (skip >= 1.0f) {
    int count = static_cast<int>(skip * 0.5f);
    if (count < 1) {
      count = 1;
    } else {
      skip = 2.0f;
    }
    for (int i = 0; i < count; i++) {
      emitter_update(handle, skip, false);
    }
  }
}

void EmitterManager::emitter_set_param(FxHeader *header, EmitterParam *param) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown58 == header) {
      it->emitter_set_param_sub(param);
    }
  }
}

void EmitterManager::emitter_set_disp(u32 handle, int isDisp) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->m_param.unknown71 = isDisp;
    }
  }
}

void EmitterManager::emitter_set_alpha(u32 handle, f32 alpha) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->m_param.unknown40.a = alpha;
    }
  }
}

void EmitterManager::emitter_set_category(u32 handle, u32 category) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->m_param.unknown90 = category;
    }
  }
}

void EmitterManager::emitter_set_nowait(u32 handle, int isNoWait) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->m_param.unknown72 = isNoWait;
    }
  }
}

void EmitterManager::emitter_set_viewnum(u32 handle, int viewnum) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      it->unknown274 = viewnum;
      it->m_pGrp = ParticleManager::getGrp(viewnum & 0xff);
    }
  }
}

void EmitterManager::emitter_set_link(FxHeader *header) {
  if (unknown1808.m_size < 1) {
#line 908
    MM_ASSERT(0);
    return;
  }
  IntrusiveList<EmitterSetNode>::iterator it = unknown1808.begin();
  EmitterSetNode &node = *it;
  unknown1808.erase(it);
  node.unknown18 = header;
  unknown17f0.push_back(&node);
}

void EmitterManager::emitter_create_local_common_update_kfinit(EmitterObj *emitter, ParticleObj *particle, EmitterArg *arg) {
  if (arg->unknown00 == 4) {
    ParticleManager::get()->update_model(particle, emitter, arg);
  }
  if (arg->unknown00 == 5) {
    ParticleManager::get()->update_plight(particle, emitter);
  }
  memset(particle->getExtParam().unknown190, 0xff, sizeof(particle->getExtParam().unknown190));
  memset(particle->getExtParam().unknown214, 0, sizeof(particle->getExtParam().unknown214));
}

void EmitterManager::emitter_create_local_common_rgba(EmitterObj *emitter, ParticleObj *particle, EmitterArg *arg, mm::Vec3 &color, mm::Vec3 &color2, f32 &scale) {
  f32 colorScale = arg->unknown200;
  u8 hasColor2 = arg->unknown1fc;
  if (arg->unknown204 != 0.0f) {
    colorScale += arg->unknown204 * math::unknown001(emitter->unknown268);
  }
  particle->getExtParam().unknown170 = colorScale;
  color.x = 1.0f;
  color.y = 1.0f;
  color.z = 1.0f;
  color2.x = 1.0f;
  color2.y = 1.0f;
  color2.z = 1.0f;
  EmitterObj::calc_scale_col(&color, &arg->unknown214, colorScale, emitter->unknown268);
  scale = arg->unknown244 + arg->unknown248 * math::unknown001(emitter->unknown268);
  if (hasColor2 != 0) {
    EmitterObj::calc_scale_col(&color2, &arg->unknown22c, scale, emitter->unknown268);
  }
}

void *EmitterManager::create_local01(EmitterObj *emitter, ParticleObj *particle, f32 frame, int param) {
  if (particle == nullptr) {
    particle = createCommon(emitter);
    if (particle == nullptr) {
      return nullptr;
    }
  }
  EmitterArg *arg = emitter->unknown98;
  if (arg == nullptr) {
    return nullptr;
  }
  particle->m_particleParam.setup_keyframe_position(emitter);
  f32 emitterFrame = emitter->unknown18c;
  emitter_create_local_common_life(emitter, particle, arg);
  math::KeyFrameIP keyFrame;
  createSpd(emitter, arg, keyFrame, emitterFrame, particle, true);
  particle->emitter_create_local_common_grav_wind(emitter);
  particle->getExtParam().unknownb0[0] = 0;
  particle->getExtParam().unknownb0[2] = 0;
  particle->getExtParam().unknown50 = mm::Vec3::zero;
  particle->getExtParam().unknownb0[1] = 0;
  particle->getExtParam().unknown70 = mm::Vec3::zero;
  particle->getExtParam().unknown80 = mm::Vec3::zero;
  createScale01(arg, emitter, particle, keyFrame, emitterFrame);
  emitter_create_local_common_rot_pivot_tex_uv1_field(emitter, particle, arg);
  createRGB01(arg, emitter, particle, keyFrame, emitterFrame);
  emitter_create_local_common_child(emitter, particle, frame, param);
  emitter_create_local_common_update_kfinit(emitter, particle, arg);
  return particle;
}

void EmitterManager::createScale01(EmitterArg *arg, EmitterObj *emitter, ParticleObj *particle, math::KeyFrameIP &keyFrame, f32 frame) {
  f32 base = arg->unknown9c;
  if (arg->unknowna0 != 0.0f) {
    base += arg->unknowna0 * math::unknown001(emitter->unknown268);
  }
  particle->m_particleParam.unknownb4 = base;

  f32 scaleX = math::unknown008(emitter->unknown268) * (arg->unknownb8 - 1.0f) + 1.0f;
  f32 scaleY = math::unknown008(emitter->unknown268) * (arg->unknownbc - 1.0f) + 1.0f;
  f32 scaleZ = math::unknown008(emitter->unknown268) * (arg->unknownc0 - 1.0f) + 1.0f;
  switch (arg->unknown98) {
  case 1:
    break;
  case 2:
    scaleY = scaleX;
    break;
  case 3:
    scaleZ = scaleY;
    break;
  case 4:
    scaleZ = scaleX;
    break;
  default:
    scaleX = 1.0f;
    scaleY = 1.0f;
    scaleZ = 1.0f;
    break;
  }
  particle->m_particleParam.unknownbc.x = scaleX;
  particle->m_particleParam.unknownbc.y = scaleY;
  particle->m_particleParam.unknownbc.z = scaleZ;

  mm::Vec3NA direction = arg->unknownac;
  particle->m_particleParam.unknown6c = direction;
  u32 offset = arg->unknowna4;
  if ((offset & 0xffff) != 0 || (offset >>= 16) != 0) {
    arg->get_kf(&keyFrame, offset, 6, frame, emitter->unknown250[4], &emitter->unknown220[1], &particle->m_particleParam.unknownc8[1], emitter->unknown2b8[1]);
    mm::Vec3 random;
    keyFrame.keyrand_get_ip3(&random, &emitter->unknown220[1], emitter->unknown268);
    if ((arg->unknowna4 & 0xffff) != 0) {
      particle->m_particleParam.unknown78 = mm::Vec3NA(random);
    }
    direction.x = direction.x * random.x;
    direction.y = direction.y * random.y;
    direction.z = direction.z * random.z;
  }

  f32 scale = particle->m_particleParam.unknownb4 * emitter->getEmitterScale();
  particle->m_particleParam.unknown60.x = direction.x * scale;
  particle->m_particleParam.unknown60.y = direction.y * scale;
  particle->m_particleParam.unknown60.z = direction.z * scale;
  if (particle->m_particleParam.isValidScale()) {
    particle->m_particleParam.unknown60.x = particle->m_particleParam.unknown60.x * particle->m_particleParam.unknownbc.x;
    particle->m_particleParam.unknown60.y = particle->m_particleParam.unknown60.y * particle->m_particleParam.unknownbc.y;
    particle->m_particleParam.unknown60.z = particle->m_particleParam.unknown60.z * particle->m_particleParam.unknownbc.z;
  }
}

void EmitterManager::createRGB01(EmitterArg *arg, EmitterObj *emitter, ParticleObj *particle, math::KeyFrameIP &keyFrame, f32 frame) {
  u8 hasColor2 = arg->unknown1fc;
  mm::Vec3 color;
  mm::Vec3 color2;
  f32 scale;
  emitter_create_local_common_rgba(emitter, particle, arg, color, color2, scale);

  u32 offset = arg->unknown208;
  if ((offset & 0xffff) != 0 || (offset >>= 16) != 0) {
    arg->get_kf(&keyFrame, offset, hasColor2 == 0 ? 6 : 12, frame, emitter->unknown250[5], &emitter->unknown220[2], &particle->m_particleParam.unknownc8[9], emitter->unknown2b8[9]);
    keyFrame.setup_keyrand(&emitter->unknown220[2], hasColor2 == 0 ? 3 : 6, emitter->unknown268);
    mm::Vec3 key;
    keyFrame.get_ip3_col(&key, 0);
    if ((arg->unknown208 & 0xffff) != 0) {
      particle->getExtParam().unknown150 = key;
    }
    color.x = key.x * color.x;
    color.y = key.y * color.y;
    color.z = key.z * color.z;
    if (hasColor2 != 0) {
      keyFrame.get_ip3_col(&key, 6);
      if ((arg->unknown208 & 0xffff) != 0) {
        particle->getExtParam().unknown160 = key;
      }
      color2.x = key.x * color2.x;
      color2.y = key.y * color2.y;
      color2.z = key.z * color2.z;
    }
  }

  u16 offset2 = arg->unknown20e;
  if (offset2 == 0) {
    offset2 = arg->unknown210;
  }
  if (offset2 != 0) {
    arg->get_kf(&keyFrame, offset2, 2, frame, emitter->unknown250[6], &emitter->unknown220[3], &particle->m_particleParam.unknownc8[10], emitter->unknown2b8[10]);
    f32 factor = keyFrame.keyrand_get_ip1(&emitter->unknown220[3], emitter->unknown268);
    if (arg->unknown20e != 0) {
      particle->getExtParam().unknown178 = factor;
    }
    scale = scale * factor;
  }

  particle->getExtParam().unknown130 = color;
  particle->getExtParam().unknown174 = scale;
  if (arg->unknown109 != 0) {
    color.x = emitter->m_param.unknown40.r * color.x;
    color.y = emitter->m_param.unknown40.g * color.y;
    color.z = emitter->m_param.unknown40.b * color.z;
    scale = scale * emitter->m_param.unknown40.a;
  }
  particle->getExtParam().unknown17c_u32 = Utility::conv_rgba(&color, scale);
  if (hasColor2 != 0) {
    particle->getExtParam().unknown140 = color2;
    particle->getExtParam().unknown180_u32 = Utility::conv_rgba(&color2, scale);
  }
}

ParticleObj *EmitterManager::createCommon(EmitterObj *emitter) {
  ParticleObj *particle;
  if (emitter->unknown261_0 == 1) {
    particle = particleAlloc(emitter, false);
  } else {
    particle = particleAlloc(emitter, true);
  }
  if (particle != nullptr) {
    mm::Vec3 goal;
    EmitterObj::calc_start2goal01(emitter, &particle->m_particleParam.unknown00, &goal);
    particle->m_particleParam.unknown20 = goal;
    particle->m_particleParam.unknownb2 = 0;
    particle->m_particleParam.unknown10 = particle->m_particleParam.unknown00;
    particle->m_particleParam.unknown30 = mm::Vec3::zero;
    particle->m_particleParam.unknown40 = mm::Vec3::zero;
    particle->getExtParam().unknown108 = nullptr;
    particle->getExtParam().unknown110 = nullptr;
    particle->getExtParam().unknown118 = nullptr;
    particle->getExtParam().unknown120 = nullptr;
    particle->getExtParam().unknown110 = nullptr;
  }
  return particle;
}

void EmitterManager::emitter_create_local_common_life(EmitterObj *emitter, ParticleObj *particle, EmitterArg *arg) {
  u16 base = arg->unknown8e;
  u32 life;
  f32 rate;
  if (base == 0) {
    life = 0x7fff;
    rate = 1.0f;
  } else {
    f32 range = arg->unknown90;
    f32 random = math::unknown001(emitter->unknown268);
    life = static_cast<u32>(range * random) + base;
    f32 total = arg->unknown8c;
    rate = total / static_cast<f32>(life);
  }
  particle->m_particleParam.unknownb0 = life;
  particle->m_particleParam.unknownac = rate;
  particle->m_particleParam.unknowna8 = 1.0f;
  particle->m_particleParam.unknownb3 = 0;
}

void EmitterManager::createSpd(EmitterObj *emitter, EmitterArg *arg, math::KeyFrameIP &keyFrame, f32 frame, ParticleObj *particle, bool isKeyframe) {
  unknown006 *speed = emitter->unknown1c0;
  if (speed == nullptr) {
    // y first: the game clears both with one 64-bit store (createSpd +0xec); x first gives two 32-bit stores.
    particle->m_particleParam.unknown9c.y = 0.0f;
    particle->m_particleParam.unknown9c.x = 0.0f;
    return;
  }
  f32 value = speed->unknown00 + speed->unknown04 * math::unknown001(emitter->unknown268);
  if (isKeyframe && (speed->unknown08 != 0 || speed->unknown0a != 0)) {
    u16 offset = speed->unknown08;
    if (offset == 0) {
      offset = speed->unknown0a;
    }
    arg->get_kf(&keyFrame, offset, 2, frame, emitter->unknown250[3], &emitter->unknown220[0], &particle->m_particleParam.unknownc8[0], emitter->unknown2b8[0]);
    f32 factor = keyFrame.keyrand_get_ip1(&emitter->unknown220[0], emitter->unknown268);
    if (speed->unknown08 != 0) {
      particle->m_particleParam.unknown9c.z = factor;
    }
    value = value * factor;
  }
  particle->m_particleParam.unknown9c.y = value;
  particle->m_particleParam.unknown9c.x = value * emitter->getEmitterScale();
}

void EmitterManager::emitter_create_local_common_rot_pivot_tex_uv1_field(EmitterObj *em, ParticleObj *particle, EmitterArg *arg) {
  if (arg->unknown08.unknown01 != 0) {
    particle->m_particleParam.unknown50 = mm::Quat::identity;
  } else {
    particle->m_particleParam.unknown50 = em->unknownc0->unknown50;
  }
  particle->m_particleParam.unknownb8 = unknown018[arg->unknownc4];
  unknown019(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, particle->m_particleParam.unknown84.z, arg->unknownc8, em->unknown268);
  switch (arg->unknownc4) {
  case 8:
  case 9:
  case 12:
    if (em->unknown98 == nullptr || em->unknown98->unknown00 != 4) {
      switch (arg->unknown00) {
      case 1: {
        ParticleObj *top = EmitterObj::move_type1_sort(nullptr, em);
        if (top != nullptr) {
          particle->m_particleParam.unknown84.x = top->m_particleParam.unknown84.x;
          particle->m_particleParam.unknown84.y = top->m_particleParam.unknown84.y;
        }
        break;
      }
      case 9:
        break;
      default:
        if (em->getParentParticleState() == 1 && arg->unknown08.unknown01 != 0) {
          ParticleObj *parent = em->unknown80;
          particle->m_particleParam.unknown84.x = parent->m_particleParam.unknown84.x;
          particle->m_particleParam.unknown84.y = parent->m_particleParam.unknown84.y;
        } else if (particle->m_particleParam.unknown9c.x < 0.0f) {
          mm::Vec3 direction;
          direction.x = particle->m_particleParam.unknown9c.x * particle->m_particleParam.unknown20.x;
          direction.y = particle->m_particleParam.unknown9c.x * particle->m_particleParam.unknown20.y;
          direction.z = particle->m_particleParam.unknown9c.x * particle->m_particleParam.unknown20.z;
          particle->calc_fit(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, &direction);
        } else {
          particle->calc_fit(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, &particle->m_particleParam.unknown20);
        }
        break;
      }
      particle->m_particleParam.unknown50 = mm::Quat::identity;
    }
    break;
  case 13:
    if (em->unknown98 == nullptr || (em->unknown98->unknown00 != 4 && em->unknown98->unknown00 != 5)) {
      particle->m_particleParam.unknown84.x = em->unknown1a8 + particle->m_particleParam.unknown84.x;
      particle->m_particleParam.unknown84.y = em->unknown1ac + particle->m_particleParam.unknown84.y;
      particle->m_particleParam.unknown50 = mm::Quat::identity;
    }
    break;
  }
  particle->m_particleParam.unknownb2 = math::unknown009(em->unknown268) & 7;
  setFlipFlag(particle->m_particleParam.unknownb2, arg->unknown95[0], 0x08, em->unknown268);
  setFlipFlag(particle->m_particleParam.unknownb2, arg->unknown95[1], 0x10, em->unknown268);
  setFlipFlag(particle->m_particleParam.unknownb2, arg->unknown95[2], 0x20, em->unknown268);
  unknown019(particle->m_particleParam.unknown90.x, particle->m_particleParam.unknown90.y, particle->m_particleParam.unknown90.z, arg->unknowne4, em->unknown268);
  for (int i = 0; i < 4; i++) {
    particle->unknown140[i] = arg->unknown148[i];
  }
  switch (arg->unknown00) {
  case 4: {
    // The assertion records its line number.
#line 2508
    MM_ASSERT(em->m_pGrp);
    particle->getExtParam().unknown110 = ParticleManager::createMdl(em->unknowna0[0], nullptr, em->unknown274, em->m_pGrp, em->unknown260 + em->m_param.unknown70);
    break;
  }
  case 5: {
    if (arg->unknown12c < 1.5f) {
      particle->getExtParam().unknown110_u8 = 1;
      particle->getExtParam().unknown108 = ParticleManager::createLgt(1, em->unknown274);
    } else {
      particle->getExtParam().unknown110_u8 = 2;
      particle->getExtParam().unknown108 = ParticleManager::createLgt(2, em->unknown274);
    }
    break;
  }
  default: {
    if (arg->unknown100 == 4 || arg->unknown100 == 0x1c) {
      unknown019(particle->getExtParam().unknown108_f32[0], particle->getExtParam().unknown108_f32[1], particle->getExtParam().unknown108_f32[2], arg->unknown154, em->unknown268);
      unknown019(particle->getExtParam().unknown108_f32[3], particle->getExtParam().unknown108_f32[4], particle->getExtParam().unknown108_f32[5], arg->unknown16c, em->unknown268);
      particle->getExtParam().unknown108_f32[6] = arg->unknown184 + arg->unknown188 * math::unknown001(em->unknown268);
    }
    particle->getExtParam().unknown22c = 0.0f;
    particle->getExtParam().unknown230 = 0;
    const unknown008 &layer1 = arg->unknown18c[0];
    unknown020(particle->getExtParam().unknownc0.unknown00, layer1.unknown08, layer1.unknown10, em->unknown268);
    unknown020(particle->getExtParam().unknownc0.unknown08, layer1.unknown18, layer1.unknown20, em->unknown268);
    particle->getExtParam().unknownc0.unknown10 = layer1.unknown28 + layer1.unknown2c * math::unknown001(em->unknown268);
    particle->getExtParam().unknownc0.unknown14 = layer1.unknown30;
    particle->getExtParam().unknownc0.unknown18 = layer1.unknown34;
    particle->getExtParam().unknownc0.unknown1c = 0.0f;
    particle->getExtParam().unknownc0.unknown20 = 0.0f;
    const unknown008 &layer2 = arg->unknown18c[1];
    unknown020(particle->getExtParam().unknowne4.unknown00, layer2.unknown08, layer2.unknown10, em->unknown268);
    unknown020(particle->getExtParam().unknowne4.unknown08, layer2.unknown18, layer2.unknown20, em->unknown268);
    particle->getExtParam().unknowne4.unknown10 = layer2.unknown28 + layer2.unknown2c * math::unknown001(em->unknown268);
    particle->getExtParam().unknowne4.unknown14 = layer2.unknown30;
    particle->getExtParam().unknowne4.unknown18 = layer2.unknown34;
    particle->getExtParam().unknowne4.unknown1c = 0.0f;
    particle->getExtParam().unknowne4.unknown20 = 0.0f;
    break;
  }
  }
  // The game reads the field state as one word here.
  u32 field;
  memcpy(&field, em->unknown270, sizeof(field));
  if ((field & 0xff) == 0) {
    if (((field >> 16) & 0xff) != 0) {
      if (em->m_param.unknown60 != nullptr) {
        const int index = (field >> 16) & 0xff;
        const mm::Col3 &color = em->m_param.unknown60[index - 1];
        em->m_param.unknown40.r = color.r;
        em->m_param.unknown40.g = color.g;
        em->m_param.unknown40.b = color.b;
      } else {
        mm::Vec3 start = particle->m_particleParam.unknown00;
        start.y += 1.0f;
        EmitterObj::check_ground_col(em, start, 0);
      }
      em->unknown270[2] = 0;
    }
  } else {
    mm::Vec3 start = em->unknownc0->unknown10.unknown004();
    start.y -= em->unknown194 * 0.5f;
    mm::Vec3 end;
    end.x = em->unknown190 * 0.5f;
    end.y = start.y + em->unknown194;
    end.z = em->unknown198 * 0.5f;
    particle->move_field_clip(em, start, end);
  }
}

void EmitterManager::emitter_create_local_common_child(EmitterObj *emitter, ParticleObj *particle, f32 frame, int param) {
  EmitterArg *arg = emitter->unknown98;
  if (arg == nullptr) {
    return;
  }
  FxHeader *header = emitter->unknown58;
  for (EmitterGroup *group = header->unknown50;; group++) {
    EmitterArg *groupArg = ptlib::unknown002<EmitterArg>(group, group->unknown0c);
    if (groupArg == nullptr) {
      break;
    }
    const EmitterGroup *parent = unknown011(group);
    if (parent == nullptr || ptlib::unknown002<EmitterArg>(parent, parent->unknown0c) != arg) {
      continue;
    }
    bool option = emitter->unknown26c_2;
    emitter_alloc01(header, group, emitter->unknown264, particle, 0, option, nullptr, frame, param);
    if ((groupArg->unknown00 | 8) != 9) {
      continue;
    }
    u32 count = groupArg->unknown106 & 0xf;
    if (count < 2) {
      continue;
    }
    for (u32 i = 1; i < count; i++) {
      emitter_alloc01(header, group, emitter->unknown264, particle, i, option, nullptr, frame, param);
    }
  }
}

void EmitterManager::emitter_set_casparam(u32 handle, const void *model, EmitterParam *param) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle && it->unknown80 == nullptr) {
      it->unknownc0->unknown00 = model;
      it->unknownc0->unknown70[0] = 0;
      it->emitter_set_param_sub(param);
    }
  }
}

void *EmitterManager::createFunc(EmitterObj *emitter, ParticleObj *particle, f32 frame, int param) {
  if (emitter->unknownd4 == 1) {
    return create_local01(emitter, particle, frame, param);
  }
  efAstMsg("0", "create func set error !!!");
  return nullptr;
}

void EmitterManager::emitter_set_casname(u32 handle, const void *model, const char *name, int index, f32 frame, int flags) {
  if (name != nullptr && strlen(name) >= 0x10) {
    efAstMsg("0", "emitter_set_casname:too long name[%s]", name);
  }
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle && it->unknown80 == nullptr) {
      if (model == nullptr) {
        it->unknownc0->unknown00 = nullptr;
        it->unknownc0->unknown70[0] = 0;
      } else {
        it->unknownc0->unknown00 = model;
        it->m_param.unknown6c = frame;
        it->m_param.unknown73 = flags;
        if (name != nullptr) {
          strcpy(it->unknownc0->unknown70, name);
        }
      }
    }
  }
}

bool EmitterManager::emitter_set_check(FxHeader *header) {
  for (IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin(); it != unknown17f0.end(); ++it) {
    if (header != nullptr) {
      return true;
    }
  }
  return false;
}

void EmitterManager::emitter_pack_free(u64 pack) {
  int count = 0;
  for (IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin(); it != unknown17f0.end(); ++it) {
    if (it->unknown18->unknown48 == pack) {
      count++;
    }
  }
  if (count > 0) {
    do {
      for (IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin(); it != unknown17f0.end(); ++it) {
        if (it->unknown18->unknown48 == pack) {
          emitter_set_free(it->unknown18, 1);
          count--;
          break;
        }
      }
    } while (count > 0);
  }
}

// Returns the number of updated emitters: the game loads that size into x0 after the last call and keeps it until the return (0x71009250dc). Both callers in the repo ignore it.
size_t EmitterManager::emitter_update(u32 category, f32 speed, bool isSkipDraw) {
  mm::mtl::FixedVector<EmitterObj *, 2001> updateEmitters;
  mm::mtl::FixedVector<EmitterObj *, 2001> freeEmitters;
  emitter_update_sub(ParticleManager::get()->getCamParam(), freeEmitters, category, isSkipDraw, speed, updateEmitters, false);
  for (EmitterObj **it = freeEmitters.begin(); it != freeEmitters.end(); ++it) {
    emitter_free_core(*it);
  }
  for (EmitterObj **it = updateEmitters.begin(); it != updateEmitters.end(); ++it) {
    (*it)->update(speed);
  }
  updateFeedback(updateEmitters, speed);
  TurbulenceN::updateTime(speed);
  return updateEmitters.size();
}

void EmitterManager::emitter_update_sub(CamParam &camParam, mm::mtl::FixedVector<EmitterObj *, 2001> &freeEmitters, u32 handle, bool isNoWait, f32 speed,
                                        mm::mtl::FixedVector<EmitterObj *, 2001> &updateEmitters, bool isUnknown) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    EmitterObj *emitter = it.get();
    if (emitter->unknown274 != camParam.unknown12c) {
      continue;
    }
    if (emitter->unknown26c_4) {
      emitter->unknown10 = 0;
      freeEmitters.push_back(emitter);
      continue;
    }
    if (handle != 0 ? emitter->unknown264 != handle : emitter->unknown264 == 0) {
      continue;
    }
    if (isNoWait && emitter->m_param.unknown72 == 0) {
      continue;
    }
    bool isWait;
    do {
      isWait = false;
      switch (emitter->getParentParticleState()) {
      case 2:
        emitter->emitter_dead(0);
        break;
      case 1:
        if (static_cast<s16>(emitter->unknown80->m_particleParam.unknownb0) < 2) {
          emitter->emitter_dead(0);
        } else if (emitter->unknown261_4 != 0 && emitter->unknown80->unknown13f == 0) {
          // Game bug, reproduced: the wait moves to the next emitter without testing the end of the list nor its view, free, handle and no-wait filters.
          ++it;
          emitter = it.get();
          isWait = true;
        }
        break;
      }
    } while (isWait);
    if (!emitter->unknown26c_0 && emitter->m_param.speed * speed * emitter->getCateSpd() <= 0.0f) {
      continue;
    }
    emitter->unknown268 = emitter->unknown268 * 0x41c64e6d + 0x3039;
    updateEmitters.push_back(emitter);
  }
}

EmitterObj *EmitterManager::emitter_free_core(EmitterObj *emitter) {
  if (emitter->unknown98 == nullptr) {
    efMsg("free type error");
  } else {
    switch (emitter->unknown98->unknown00) {
    case 4:
      for (IntrusiveList<ParticleObj>::iterator it = emitter->unknown40.begin(); it != emitter->unknown40.end(); ++it) {
        (*it).particle_clear_union();
      }
      break;
    case 5:
      for (IntrusiveList<ParticleObj>::iterator it = emitter->unknown40.begin(); it != emitter->unknown40.end(); ++it) {
        *it;
      }
      for (IntrusiveList<ParticleObj>::iterator it = emitter->unknown40.begin(); it != emitter->unknown40.end(); ++it) {
        (*it).particle_clear_union();
      }
      break;
    default:
      for (IntrusiveList<ParticleObj>::iterator it = emitter->unknown40.begin(); it != emitter->unknown40.end(); ++it) {
        (*it).particle_clear_union();
      }
      break;
    }
  }
  if (emitter->m_pGrp != nullptr) {
    emitter->m_pGrp = nullptr;
  }
  EmitterObj *next = static_cast<EmitterObj *>(emitter->unknown00);
  if (emitter->m_pGpuCheck != nullptr) {
    emitter->m_pGpuCheck->release();
    emitter->m_pGpuCheck = nullptr;
  }
  emitter->unknown98 = nullptr;
  removeEmitterActive(emitter);
  addEmitterFree(emitter);
  return next;
}

void EmitterManager::updateFeedback(mm::mtl::FixedVector<EmitterObj *, 2001> &emitters, f32 speed) {
  forcefield::FfManager *ffManager = forcefield::FfManager::getPtr();
  ffManager->update(speed);
  for (EmitterObj **it = emitters.begin(); it != emitters.end(); ++it) {
    EmitterObj *emitter = *it;
    if (emitter->isRenderCheck()) {
      for (IntrusiveList<ParticleObj>::iterator particle = emitter->unknown40.begin(); particle != emitter->unknown40.end(); ++particle) {
        if (emitter->unknown274 == 0) {
          ffManager->moveForce(particle.get());
        }
      }
    }
  }
}

void EmitterManager::move() {
  EmitterObj *lastTop = nullptr;
  EmitterObj *lastSecond = nullptr;
  EmitterObj *lastThird = nullptr;
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    EmitterObj *emitter = it.get();
    EmitterArg *arg = emitter->unknown98;
    bool isRender = emitter->isRenderCheck();
    if (arg != nullptr && isRender && ((arg->unknown00 & 0xfe) == 4 || (emitter->m_param.unknown71 != 0 && 0.0f < emitter->m_param.unknown40.a))) {
      switch (arg->unknown00) {
      case 0:
      case 1:
      case 9:
        if (lastTop == nullptr) {
          unknown1750 = emitter;
        } else {
          lastTop->unknownc8 = emitter;
        }
        lastTop = emitter;
        break;
      case 2:
        if (lastSecond == nullptr) {
          unknown1760 = emitter;
        } else {
          lastSecond->unknownc8 = emitter;
        }
        lastSecond = emitter;
        break;
      case 4:
      case 5:
        if (lastThird == nullptr) {
          unknown1758 = emitter;
        } else {
          lastThird->unknownc8 = emitter;
        }
        lastThird = emitter;
        break;
      case 0xc:
        if (lastTop != nullptr) {
          lastTop->unknownc8 = emitter;
        } else {
          unknown1750 = emitter;
        }
        lastTop = emitter;
        break;
      }
      if (lastTop == nullptr) {
        unknown1750 = nullptr;
      } else {
        lastTop->unknownc8 = nullptr;
      }
      if (lastSecond == nullptr) {
        unknown1760 = nullptr;
      } else {
        lastSecond->unknownc8 = nullptr;
      }
      if (lastThird == nullptr) {
        unknown1758 = nullptr;
      } else {
        lastThird->unknownc8 = nullptr;
      }
      unknown1768 = nullptr;
    }
  }
}

// Moves every emitter set node of header from the set list to the free set list (the list at 0x1808).
void EmitterManager::emitter_set_unlink(FxHeader *header) {
  IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin();
  while (it != unknown17f0.end()) {
    if (it->unknown18 != header) {
      ++it;
      continue;
    }
    IntrusiveList<EmitterSetNode>::iterator current = it;
    it = unknown17f0.erase(it);
    unknown1808.push_back(current.get());
  }
}

// Changes load state 1 of the emitter arguments in the group table to 2 and frees their textures; an argument shared by several groups is handled once.
void EmitterManager::emitter_set_free_arg(FxHeader *header) {
  EmitterGroup *group = header->unknown50;
  for (EmitterArg *arg = ptlib::unknown002<EmitterArg>(group, group->unknown0c); arg != nullptr; group++, arg = ptlib::unknown002<EmitterArg>(group, group->unknown0c)) {
    bool isDone = false;
    for (EmitterGroup *previous = ptlib::unknown002<EmitterGroup>(header, offsetof(FxHeader, unknown50)); previous < group; previous++) {
      if (ptlib::unknown002<EmitterArg>(previous, previous->unknown0c) == arg) {
        isDone = true;
        break;
      }
    }
    if (isDone) {
      continue;
    }
    if (arg->unknown01 == 1) {
      arg->unknown01 = 2;
    }
    if (arg->unknown144 == 0) {
      continue;
    }
    // Entries 1 to 3 are material keys, -1 for none.
    const s64 *keys = reinterpret_cast<const s64 *>(arg->unknown003(arg->unknown146));
    for (int i = 1; i < 4; i++) {
      if ((arg->unknown00 & 0xfe) != 4 && header->unknown04 >= 0x10000 && keys[i] != -1) {
        int key = ParticleManager::get()->convert_key_by_material_index(keys[i], header);
        renderer::RenderManager::getPtr()->tex_freemem(key, reinterpret_cast<void *>(header->unknown48));
      }
    }
  }
}

void EmitterManager::emitter_set_free(FxHeader *header, int frame) {
  if (header == nullptr) {
    return;
  }
  if (unknown17f0.begin() == unknown17f0.end()) {
    return;
  }
  IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin();
  while (it != unknown17a8.end()) {
    if (it->unknown58 == header) {
      EmitterObj *freed = emitter_free_core(it.get());
      it = unknown17a8.find(freed);
    } else {
      ++it;
    }
  }
  if (frame != 0 || header->unknown48 == 0) {
    emitter_set_free_arg(header);
    emitter_set_unlink(header);
  }
}

// Frees every emitter, emitter set and the materials; a pack is freed as a whole.
void EmitterManager::emitter_set_free_all_sub(bool isForce) {
  while (unknown17a8.begin() != unknown17a8.end()) {
    emitter_free_core(unknown17a8.begin().get());
  }
  while (true) {
    IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin();
    if (unknown17f0.end() == it) {
      break;
    }
    FxHeader *header = it->unknown18;
    u64 pack = header->unknown48;
    if (pack == 0) {
      emitter_set_free(header, 1);
    } else {
      emitter_pack_free(pack);
    }
  }
  IntrusiveList<EmitterObj> list; // Never used; the game constructs it (0x71009276c8).
  for (IntrusiveList<EmitterObj>::iterator it = unknown17c0.begin(); it != unknown17c0.end(); ++it) {
    if (it->unknown60 != nullptr) {
      it->unknown60->release();
    }
    it->releaseParticleAll();
  }
  material::MaterialManager::get()->allClear(isForce);
}

FxHeader *EmitterManager::emitter_set_search(int type, const char *name, void *owner, u32 category) {
  if (owner != nullptr) {
    for (IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin(); it != unknown17f0.end(); ++it) {
      FxHeader *header = it->unknown18;
      if (header == owner) {
        return header;
      }
    }
  } else {
    char path[0x100];
    const char *source = name;
    char *destination = path;
    do {
      *destination = *source == '\\' ? '/' : *source;
      source++;
    } while (*destination++ != '\0');
    size_t len = destination - path - 1;
    if (type != 0) {
      return searchSetOfType(unknown17f0, type, path, len);
    }
    for (IntrusiveList<EmitterSetNode>::iterator it = unknown17f0.begin(); it != unknown17f0.end(); ++it) {
      FxHeader *header = it->unknown18;
      if (header->unknown0b == len && strncmp(path, header->unknown14, len) == 0) {
        return header;
      }
    }
  }
  return nullptr;
}

void EmitterManager::emitter_set_speed(u32 handle, f32 speed) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (handle == 0 || it->unknown264 == handle) {
      it->m_param.speed = speed;
    }
  }
}

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: applies the frame count of a fadeout to an emitter, 0 stops its particles and 2 or more starts the fadeout; false for 1, when the emitter is to be freed. Single user:
// unknown014. With the tests written there, in 5 orders, emitter_set_fadeout(u32, int) (0x7100927938) keeps its 70 instructions, but 17 to 43 lines differ.
inline bool startFadeout(EmitterObj *emitter, int frame, u8 value) {
  if (frame == 0) {
    emitter->unknown278 = 1;
    emitter->emitter_dead(value);
    return true;
  }
  if (frame < 2) {
    return false;
  }
  emitter->unknown180 = 2;
  if (emitter->unknown182 == 0) {
    emitter->unknown181 = frame;
    emitter->unknown182 = frame;
  }
  return true;
}

// Original name unknown. Fadeout of one emitter; users: emitter_set_fadeout (0x7100927938, 0x7100927a50, 0x7100927b68).
// The mode of the argument (unknownfd) picks the frame count: 1 frees, 2 stops at once, above 2 gives mode - 1, 0 keeps the caller's.
inline void unknown014(EmitterObj *emitter, int frame) {
  if (frame >= 0) {
    EmitterArg *arg = emitter->unknown98;
    if (arg != nullptr && arg->unknown00 <= 0x3f) {
      u8 mode = arg->unknownfd;
      u8 value = arg->unknownfe;
      switch (mode) {
      case 0:
        break;
      case 1:
        frame = 1;
        break;
      case 2:
        frame = 0;
        break;
      default:
        frame = mode - 1;
        break;
      }
      if (startFadeout(emitter, frame, value)) {
        return;
      }
    }
  }
  emitter->emitter_free();
}

} // namespace

void EmitterManager::emitter_set_fadeout(u32 handle, int frame) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown264 == handle) {
      unknown014(it.get(), frame);
    }
  }
}

void EmitterManager::emitter_set_fadeout(FxHeader *header, int frame) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknown58 == header) {
      unknown014(it.get(), frame);
    }
  }
}

void EmitterManager::emitter_set_fadeout(void *owner, int frame) {
  for (IntrusiveList<EmitterObj>::iterator it = unknown17a8.begin(); it != unknown17a8.end(); ++it) {
    if (it->unknownc0->unknown00 == owner) {
      emitter_set_fadeout(it->unknown264, frame);
      unknown014(it.get(), frame);
    }
  }
}

bool EmitterObj::isRenderCheck() const {
  if (m_pGpuCheck == nullptr || m_pGpuCheck->isRender()) {
    return true;
  }
  return unknown18c < 60.0f;
}

// The game executable compiles ComputeManager::calculateParticle in the translation unit of the EmitterManager functions, where EmitterManager::getPtr is inlined.
void ComputeManager::calculateParticle() {
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibColorCtl::setColorBufferOn();
  grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
  grlib::CGLibPolygon::setCullingOff();
  EmitterManager *emitterManager = EmitterManager::getPtr();
  renderer::RenderGrObj *renderGrObj = renderer::RenderManager::get()->getRenderGrObj();
  const DrDrawWorkInfoEF *info = renderGrObj->unknown258;
  grlib::CGLibDecShader *decShader = renderGrObj->unknownb0.getShaderByIndex(renderer::EFF_SHD_TYPE_UNKNOWN_13);
  grlib::CGLibCtlShader::setShader(*decShader, renderer::EffStateManager::get()->unknown4f0);
  u32 shadowLocation1 = (decShader->unknown38 + decShader->unknown58)->getTextureLocation("shw1");
  u32 shadowLocation2 = (decShader->unknown38 + decShader->unknown58)->getTextureLocation("shw2");
  u32 shadowLocation3 = (decShader->unknown38 + decShader->unknown58)->getTextureLocation("shw3");
  grlib::CGLibCtlTexture::setTexture(*info->unknown090, renderer::EffStateManager::get()->unknown360, shadowLocation1);
  grlib::CGLibCtlTexture::setTexture(*info->unknown098, renderer::EffStateManager::get()->unknown360, shadowLocation2);
  grlib::CGLibCtlTexture::setTexture(*info->unknown0a0, renderer::EffStateManager::get()->unknown360, shadowLocation3);
  u32 commonBuffOffset = (decShader->unknown38 + decShader->unknown58)->getUniformBlockOfs("CommonBuff");
  u32 readBlockOffset = (decShader->unknown38 + decShader->unknown58)->getUniformBlockOfs("ReadBlock");
  unknown108[unknown208].unknown08.setUniformBlock(commonBuffOffset);
  int uniformBlockSize = ComputeUniform::s_nUniformBlockSize[0];
  bool isRasterizerSet = false;
  for (IntrusiveList<EmitterObj>::iterator it = emitterManager->getEmitterActiveList().begin(); it != emitterManager->getEmitterActiveList().end(); ++it) {
    if (it->isRenderCheck() && it->unknown27c != 0) {
      if (!isRasterizerSet) {
        grlib::CGLibPolygon::setRasterizer(true);
      }
      unknown48.unknown08.setUniformBlock(readBlockOffset, it->unknown27e << 9, 0x200);
      grlib::CGLibCtlVertex::setUniformVertex(unknown08.unknown08, uniformBlockSize, it->unknown27a * uniformBlockSize, 0, 0);
      unknown08.unknown08.setStorageBuffer(0);
      grlib::CGLibCtlVertex::renderVertex(GRL_PRIMITIVE_UNKNOWN_0, it->unknown27c);
      isRasterizerSet = true;
    }
  }
  if (isRasterizerSet) {
    grlib::CGLibPolygon::setRasterizer(false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
  }
}

} // namespace emitter
} // namespace ptlib
