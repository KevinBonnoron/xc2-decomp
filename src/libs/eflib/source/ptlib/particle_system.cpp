#include "ptlib/particle_system.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/emitter/particle_emitter_ext.h"
#include "ptlib/emitter/particle_emitter_manager.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/emitter/particle_emitter_particle.h"
#include "ptlib/material/particle_material_manager.h"
#include "ptlib/particle_hash.h"
#include "ptlib/particle_heap_allocater.h"
#include "ptlib/particle_intrusive_list.h"
#include "ptlib/renderer/particle_renderer_manager.h"

namespace ptlib {

ParticleManager::AllocFunc ParticleManager::s_pAllocFuncSys;
ParticleManager::FreeFunc ParticleManager::s_pFreeFuncSys;
ParticleManager::AllocFunc ParticleManager::s_pAllocFuncRes;
ParticleManager::FreeFunc ParticleManager::s_pFreeFuncRes;
ParticleManager::GetHandleFunc ParticleManager::s_pGetSysHandle;
ParticleManager::GetHandleFunc ParticleManager::s_pGetResHandle;
ParticleManager::ReadFunc ParticleManager::s_pReadFunc;
ParticleManager::ReadEndFunc ParticleManager::s_pReadEndFunc;
ParticleManager::OutputStringFunc ParticleManager::s_pOutputDebugStringFunc;
ParticleManager::OutputStringFunc ParticleManager::s_pOutputWarnStringFunc;
ParticleManager::unknown003 ParticleManager::s_pDrFunc;

namespace {
// Inferred role: texture entry of an efb section; original name unknown.
struct unknown006 {
  int unknown00; // Inferred role: material key; original member name unknown.
  int unknown04; // Inferred role: format; original member name unknown.
  int unknown08; // Inferred role: size; original member name unknown.
  u32 unknown0c; // Inferred role: offset of the data from the table, 0 when absent; original member name unknown.
};

static_assert(sizeof(unknown006) == 0x10, "");

// Inferred role: texture table of an efb section, a count followed by entries; original name unknown.
struct unknown007 {
  u32 unknown00;           // Inferred role: entry count; original member name unknown.
  unknown006 unknown04[1]; // Inferred role: entries; original member name unknown.

  // Inferred role: entry of an index, null when out of range; original name unknown.
  unknown006 *entries() { return reinterpret_cast<unknown006 *>(&unknown00 + 1); }
  const unknown006 *entries() const { return reinterpret_cast<const unknown006 *>(&unknown00 + 1); }

  const unknown006 *get(u32 index) const {
    if (index < unknown00) {
      // &unknown04[index] lets clang drop the null test of the entry in parse_efb_model.
      return entries() + index;
    }
    return nullptr;
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // User: ParticleManager::parse_efb_model (0x71009353f8, 48 instructions). Returns the data of an entry, null when the index is out of range or there is no data.
  // With the tests of the entry and then the data written out there, the end of the test is csel/cbnz instead of ccmp/b.ne (48 instructions, 2 lines differ).
  const u8 *getData(u32 index) const {
    const unknown006 *entry = get(index);
    if (entry != nullptr) {
      return unknown002<u8>(this, entry->unknown0c);
    }
    return nullptr;
  }
};

static_assert(offsetof(unknown007, unknown04) == 0x04, "");

// Inferred role: material data of a ground polygon; original name unknown.
struct unknown008 {
  u8 _00[0x18 - 0x00];
  u8 unknown18; // Inferred role: red; original member name unknown.
  u8 unknown19; // Inferred role: green; original member name unknown.
  u8 unknown1a; // Inferred role: blue; original member name unknown.
  u8 unknown1b; // Inferred role: alpha; original member name unknown.
};

static_assert(offsetof(unknown008, unknown18) == 0x18, "");

// Inferred role: sets a collision test of the ground objects only; original name unknown.
inline void unknown009(idcoli::IDColiDef &def) {
  def.unknown10.unknown00 = 1;
  def.unknown00 = false;
  def.unknown01 = true;
}

ParticleManager *s_instance;
f32 s_unknown001;
char s_messageBuffer[0x1000];
} // namespace

bool ParticleManager::isValid() { return getPtr() != nullptr; }

ParticleManager *&ParticleManager::getPtr() { return s_instance; }

ParticleManager *ParticleManager::get() {
#line 40
  MM_ASSERT(getPtr());
  return getPtr();
}

void ParticleManager::setUserAllocFunc(AllocFunc allocSys, FreeFunc freeSys, AllocFunc allocRes, FreeFunc freeRes, GetHandleFunc getSysHandle, GetHandleFunc getResHandle) {
  s_pAllocFuncSys = allocSys;
  s_pFreeFuncSys = freeSys;
  s_pAllocFuncRes = allocRes;
  s_pFreeFuncRes = freeRes;
  s_pGetSysHandle = getSysHandle;
  s_pGetResHandle = getResHandle;
}

void ParticleManager::setUserFileFunc(ReadFunc read, ReadEndFunc readEnd) {
  s_pReadFunc = read;
  s_pReadEndFunc = readEnd;
}

void ParticleManager::setUserOutputString(OutputStringFunc outputDebug, OutputStringFunc outputWarn) {
  s_pOutputDebugStringFunc = outputDebug;
  s_pOutputWarnStringFunc = outputWarn;
}

void ParticleManager::setUserDrFunc(void *(*createMdl)(const void *, const char *, int, const void *, int), void (*deleteMdl)(void *), void *(*createLgt)(u32, int), void (*deleteLgt)(u32, void *),
                                    void (*setMdlPos)(void *, void *), void (*setMdlMatrix)(void *, void *), void (*setMdlColor)(void *, void *), void (*setMdlAlpha)(void *, f32),
                                    void (*setMdlSpd)(void *, void *), void (*setLgtPos)(u32, void *, void *), void (*setLgtMatrix)(u32, void *, void *), void (*setLgtParam)(u32, void *, void *),
                                    void (*debugRenderer)(void *), void *(*createGrp)(int, int), void (*destroyGrp)(void *)) {
  s_pDrFunc.unknown00 = createMdl;
  s_pDrFunc.unknown08 = deleteMdl;
  s_pDrFunc.unknown10 = createLgt;
  s_pDrFunc.unknown18 = deleteLgt;
  s_pDrFunc.unknown20 = setMdlPos;
  s_pDrFunc.unknown28 = setMdlMatrix;
  s_pDrFunc.unknown30 = setMdlColor;
  s_pDrFunc.unknown38 = setMdlAlpha;
  s_pDrFunc.unknown40 = setMdlSpd;
  s_pDrFunc.unknown48 = setLgtPos;
  s_pDrFunc.unknown50 = setLgtMatrix;
  s_pDrFunc.unknown58 = setLgtParam;
  s_pDrFunc.unknown60 = createGrp;
  s_pDrFunc.unknown68 = destroyGrp;
  s_pDrFunc.unknown70 = debugRenderer;
}

void ParticleManager::init(const DrDrawWorkInfoEF *info) {
  HeapAllocaterManager::init();
#line 122
  s_instance = static_cast<ParticleManager *>(sysAlloc(sizeof(ParticleManager), 0x10, __FILE__, __LINE__));
  getPtr()->m_fxParam.unknown001();
  efAstMsg("getPtr()", "particle system cannot create");
  getPtr()->clear();
  getPtr()->unknown168 = true;
  getPtr()->unknown169 = false;
  emitter::EmitterManager::init();
  HashManager::init();
  material::MaterialManager::init();
  getPtr()->m_fxParam.unknown001();
  renderer::RenderManager::init(info, &getPtr()->m_fxParam);
  getPtr()->fxcore_setup_target();
  getPtr()->unknown170[0] = createGrp(0, 11);
  getPtr()->unknown170[1] = createGrp(1, 11);
  getPtr()->unknown170[2] = createGrp(2, 11);
  getPtr()->unknown170[3] = createGrp(3, 11);
}

void ParticleManager::term() {
  HashManager::term();
  material::MaterialManager::term();
  renderer::RenderManager::term();
  emitter::EmitterManager::term();
  destroyGrp(getPtr()->unknown170[0]);
  destroyGrp(getPtr()->unknown170[1]);
  destroyGrp(getPtr()->unknown170[2]);
  destroyGrp(getPtr()->unknown170[3]);
  getPtr()->unknown170[2] = nullptr;
  getPtr()->unknown170[3] = nullptr;
  getPtr()->unknown170[0] = nullptr;
  getPtr()->unknown170[1] = nullptr;
  if (getPtr() != nullptr) {
    sysFree(getPtr());
    getPtr() = nullptr;
  }
  HeapAllocaterManager::term();
}

void ParticleManager::tail() {
  emitter::EmitterManager::get()->moveAfter();
  HashManager::get()->build(nullptr);
  emitter::EmitterManager *emitterManager = emitter::EmitterManager::get();
  emitterManager->unknown1790 = ~emitterManager->unknown1790 & 1;
  get()->getRenderManager();
}

void *ParticleManager::sysAlloc(u32 size, u32 alignment, const char *file, u32 line) {
  void *ptr = s_pAllocFuncSys(nullptr, size, alignment, file, line);
#line 213
  MM_ASSERT(ptr);
  return ptr;
}

void ParticleManager::clear() {
  unknown160 = nullptr;
  unknown15c = 0.0f;
  unknown148 = 0.25f;
  unknown14c = 0.0f;
  unknown150 = 1.0f;
  _154 = 1.0f;
  unknown158 = 1.0f;
  for (int i = 0; i < 4; i++) {
    unknown170[i] = nullptr;
  }
}

CamParam &ParticleManager::getCamParam() { return m_camParam; }

void ParticleManager::update_plight(emitter::ParticleObj *particle, emitter::EmitterObj *emitter) {
  // Inferred role: light parameter handed to setLgtParam; original name unknown. EffectManager::setLgtParam reads it as intensity [0], size [1], color [2..4], spot angle [5], two spot values
  // [6] and [7] and subtract threshold [8]; [9] is never written. A float array of ten is what matches: as a structure the initial stores are not merged into the game's three 64 bit ones, and
  // with nine elements the array starts 4 bytes higher (-0x94 against -0x98 from x29).
  f32 param[10];
  param[0] = -1.0f;
  param[1] = -1.0f;
  param[2] = -1.0f;
  param[3] = -1.0f;
  param[4] = -1.0f;
  param[5] = 2.0f;
  param[6] = 2.0f;
  param[7] = 0.0f;
  param[8] = -1.0f;
  if (emitter->m_param.unknown71 != 0 && emitter->m_param.unknown40.a > 0.0f && get()->unknown168) {
    emitter::EmitterArg *arg = emitter->unknown98;
    if (arg == nullptr) {
      return;
    }
    mm::Mat44 matrix = mm::Mat44::identity;
    mm::Mat44 rotation;
    rotation.setRotXYZ(mm::Vec3(particle->m_particleParam.unknown84.x, particle->m_particleParam.unknown84.y, particle->m_particleParam.unknown84.z));
    matrix = matrix * rotation;
    if (arg->unknown08.unknown01 == 0 && particle->m_particleParam.unknown50.w != 1.0f) {
      mm::Mat44 quatMatrix;
      mm::unknown001(quatMatrix, particle->m_particleParam.unknown50);
      matrix = matrix * quatMatrix;
    }
    matrix.unknown025(particle->m_particleParam.unknown00);
    mm::Mat44 follow;
    emitter::EmitterObj::calc_follow(&follow, emitter, 0);
    matrix = matrix * follow;
    mm::Col3 color(particle->m_extParam->unknown130.x, particle->m_extParam->unknown130.y, particle->m_extParam->unknown130.z);
    if (arg->unknown109 != 0) {
      color.r *= emitter->m_param.unknown40.r;
      color.g *= emitter->m_param.unknown40.g;
      color.b *= emitter->m_param.unknown40.b;
    }
    f32 fade = emitter->calc_fade();
    if (fade > 0.0f) {
      // The four distances of the argument first, then the overrides of the emitter: conditional expressions load the last two argument values later.
      f32 nearStart = arg->unknown10c;
      f32 nearEnd = arg->unknown110;
      f32 farStart = arg->unknown114;
      f32 farEnd = arg->unknown118;
      if (emitter->m_param.unknown80 > 0.0f) {
        nearStart = emitter->m_param.unknown80;
      }
      if (emitter->m_param.unknown84 > 0.0f) {
        nearEnd = emitter->m_param.unknown84;
      }
      if (emitter->m_param.unknown88 > 0.0f) {
        farStart = emitter->m_param.unknown88;
      }
      if (emitter->m_param.unknown8c > 0.0f) {
        farEnd = emitter->m_param.unknown8c;
      }
      if (nearEnd > 0.0f || farEnd > 0.0f) {
        // unknown004 copies the translation with memcpy, so x and y are loaded again from the matrix after the calc_fade call, as in the game.
        f32 distance = fabsf(m_camParam.m_viewMatrix.unknown023(matrix.unknown004()).z);
        if (nearEnd > distance) {
          fade *= (distance - nearStart) / (nearEnd - nearStart);
        }
        if (farEnd > 0.0f && farStart < distance) {
          fade *= (farEnd - distance) / (farEnd - farStart);
        }
      }
    }
    if (fade < 0.0f) {
      fade = 0.0f;
    }
    if (arg->unknown130 > 1.0f) {
      color = (color - mm::Col3(1.0f, 1.0f, 1.0f)) * fade + mm::Col3(1.0f, 1.0f, 1.0f);
    } else {
      color *= fade;
    }
    emitter->getEmitterScale();
    f32 scale = particle->m_particleParam.unknown90.x;
    void *light;
    f32 intensity; // Read before the color is stored, as in the game; without the local the function has 709 instructions against 707.
    switch (particle->m_extParam->unknown110_u8) {
    case 1:
      light = particle->m_extParam->unknown108;
      intensity = arg->unknown120;
      param[2] = color.r * scale;
      param[3] = color.g * scale;
      param[4] = color.b * scale;
      param[1] = particle->m_particleParam.unknown60.x;
      param[0] = intensity;
      param[7] = arg->unknown11c;
      break;
    case 2:
      light = particle->m_extParam->unknown108;
      intensity = arg->unknown120;
      param[2] = color.r * scale;
      param[3] = color.g * scale;
      param[4] = color.b * scale;
      param[1] = particle->m_particleParam.unknown60.x;
      param[0] = intensity;
      param[5] = arg->unknown128 * 6.2831855f / 360.0f;
      param[7] = arg->unknown11c;
      param[6] = arg->unknown124;
      break;
    default:
      return;
    }
    if (arg->unknown130 > 1.0f) {
      param[8] = 1.0f;
    }
    if (light != nullptr) {
      setLgtMatrix(particle->m_extParam->unknown110_u8, light, &matrix);
      setLgtParam(particle->m_extParam->unknown110_u8, light, param);
    }
  } else {
    param[1] = 0.0f;
    u32 type = particle->m_extParam->unknown110_u8;
    if (type == 1 || type == 2) {
      void *light = particle->m_extParam->unknown108;
      if (light != nullptr) {
        setLgtParam(type, light, param);
      }
    }
  }
}

int ParticleManager::convert_key_by_material_index(int key, FxHeader *header) const {
  if (key < 0x10000000) {
    const unknown007 *table = unknown002<unknown007>(header, reinterpret_cast<const unknown001 *>(header)->unknown10);
    if (table != nullptr && key < static_cast<int>(table->unknown00)) {
      const unknown006 *entry = table->get(key);
      key = entry->unknown00;
    }
  }
  return key;
}

material::MaterialBase *ParticleManager::parse_efb_tex(int key, u8 *data, void *owner, bool isResident) {
  if (key >= 0x10000000) {
    return material::MaterialManager::getPtr()->getMaterialByKey(key, nullptr);
  }
  renderer::RenderManager *renderManager = renderer::RenderManager::get();
  unknown007 *table = unknown002<unknown007>(data, reinterpret_cast<const unknown001 *>(data)->unknown10);
  if (table == nullptr) {
    return nullptr;
  }
  if (static_cast<int>(table->unknown00) <= key) {
    return nullptr;
  }
  const unknown006 *entry = table->get(key);
  return renderManager->tex_loadmem(entry->unknown00, unknown002<void>(table, entry->unknown0c), entry->unknown08, entry->unknown04, data, isResident, owner);
}

// Takes a small key as an index into the table of the pack first, then searches the table in unknown160 (set by parse_efb_type0051) for the key.
const u8 *ParticleManager::parse_efb_model(int key, u8 *data) {
  if (key < 0x10000000) {
    unknown007 *table = unknown002<unknown007>(data, reinterpret_cast<const unknown001 *>(data)->unknown10);
    if (table != nullptr && key < static_cast<int>(table->unknown00)) {
      const u8 *model = table->getData(key);
      if (model != nullptr) {
        return model;
      }
    }
  }
  const unknown007 *table = reinterpret_cast<const unknown007 *>(unknown160);
  if (table != nullptr) {
    u32 count = table->unknown00;
    for (u32 i = 0; i < count; i++) {
      const unknown006 *entry = table->get(i);
      if (entry->unknown00 == key) {
        return unknown002<u8>(table, entry->unknown0c);
      }
    }
  }
  return nullptr;
}

int ParticleManager::parse_efb_type0001(u8 *data) {
  FxHeader *header = reinterpret_cast<FxHeader *>(data);
  int count = 0;
  emitter::EmitterGroup *group = header->unknown50;
  emitter::EmitterArg *arg;
  for (; (arg = unknown002<emitter::EmitterArg>(group, group->unknown0c)) != nullptr; group++, count++) {
    if (arg->unknown01 != 2) {
      if (arg->unknown01 != 0) {
        continue;
      }
      arg->unknown01 = 1;
    }
    if (arg->unknown00 != 5 && (arg->unknown108 & 3) == 0) {
      arg->unknown128 = 0.0f;
    }
    if (arg->unknown144 == 0) {
      continue;
    }
    s64 *keys = reinterpret_cast<s64 *>(arg->unknown003(arg->unknown146));
    for (int i = 0; i < 4; i++) {
      switch (arg->unknown00) {
      default:
        if (header->unknown04 >= 0x10000 && keys[i] != -1) {
          parse_efb_tex(keys[i], data, reinterpret_cast<void *>(header->unknown48), false);
        }
        break;
      case 4:
        if (arg->unknown01 == 2) {
          break;
        }
        if (keys[i] != -1) {
          keys[0] = reinterpret_cast<s64>(parse_efb_model(keys[i], data));
          if (i > 0) {
            keys[i] = 0;
          }
        } else {
          keys[i] = 0;
        }
        break;
      case 5:
        break;
      }
    }
  }
  return count;
}

void ParticleManager::parse_efb_type0051(u8 *data) { unknown160 = unknown002<u8>(data, reinterpret_cast<const unknown001 *>(data)->unknown10); }

void ParticleManager::parse_efb_type0050(u8 *data) {
  unknown007 *table = unknown002<unknown007>(data, reinterpret_cast<const unknown001 *>(data)->unknown10);
  renderer::RenderManager *renderManager = renderer::RenderManager::get();
  for (u32 i = 0; i < table->unknown00; i++) {
    unknown006 *entry = &table->entries()[i];
    renderManager->tex_loadmem(entry->unknown00, unknown002<void>(table, entry->unknown0c), entry->unknown08, entry->unknown04, data, true, nullptr);
  }
}

int ParticleManager::parseEfb(ParseEfbParam *param) {
  u8 *data = param->unknown00;
  ParticleManager *manager = getPtr();
  if (reinterpret_cast<const unknown001 *>(data)->unknown08 == 'a') {
    param->unknown10 = data;
    u8 *section = unknown002<u8>(data, reinterpret_cast<const unknown001 *>(data)->unknown0c);
    do {
      manager->parseEfb(section, param->unknown08, reinterpret_cast<u64>(data));
      section = unknown002<u8>(section, reinterpret_cast<const unknown001 *>(section)->unknown0c);
    } while (section != nullptr);
  } else {
    param->unknown10 = manager->parseEfb(data, param->unknown08, 0);
  }
  return 0;
}

u8 *ParticleManager::parseEfb(u8 *data, const char *name, u64 pack) {
  const unknown001 *header = reinterpret_cast<const unknown001 *>(data);
  if (header->unknown00 != 0x30626665) {
    efMsg("corrupted data %10x-", data);
    return nullptr;
  }
  switch (header->unknown08) {
  case 0x01:
    reinterpret_cast<FxHeader *>(data)->unknown48 = pack;
    emitter::EmitterManager::get()->emitter_set_link(reinterpret_cast<FxHeader *>(data));
    parse_efb_type0001(data);
    break;
  case 0x50:
    parse_efb_type0050(data);
    break;
  case 0x51:
    parse_efb_type0051(data);
    break;
  default:
    efAstMsg("0", "illegal EFB format:%04x", header->unknown08);
    break;
  }
  return data;
}

u8 *ParticleManager::parse_efs(const char *name, void *data, u32 size) {
  u8 *pack = static_cast<u8 *>(data);
  if (pack == nullptr) {
    return nullptr;
  }
  const unknown001 *header = reinterpret_cast<const unknown001 *>(pack);
  if (header->unknown00 != 0x30626665) {
    return nullptr;
  }
  ParticleManager *manager = getPtr();
  if (header->unknown08 == 'a') {
    u8 *section = unknown002<u8>(pack, header->unknown0c);
    do {
      manager->parseEfb(section, name, reinterpret_cast<u64>(pack));
      section = unknown002<u8>(section, reinterpret_cast<const unknown001 *>(section)->unknown0c);
    } while (section != nullptr);
  } else {
    return manager->parseEfb(pack, name, 0);
  }
  return pack;
}

void *ParticleManager::getGrp(int index) {
  if (isValid() && static_cast<u32>(index) <= 3) {
    return getPtr()->unknown170[index];
  }
  return nullptr;
}

FxParam *ParticleManager::getFxParam() { return &m_fxParam; }

void ParticleManager::fxcore_setup_target() {
  if (renderer::RenderManager::getPtr() != nullptr) {
    renderer::RenderManager::getPtr()->fxcore_setup_target();
  }
}

void *ParticleManager::createGrp(int index, int count) { return s_pDrFunc.unknown60(index, count); }

void ParticleManager::destroyGrp(void *group) { s_pDrFunc.unknown68(group); }

void ParticleManager::sysFree(void *ptr) { s_pFreeFuncSys(nullptr, ptr); }

void *ParticleManager::resAlloc(u32 size, u32 alignment, const char *file, u32 line) { return s_pAllocFuncRes(nullptr, size, alignment, file, line); }

void ParticleManager::resFree(void *ptr) { s_pFreeFuncRes(nullptr, ptr); }

mtl::ALLOC_HANDLE ParticleManager::getSysHandle() { return s_pGetSysHandle(); }

mtl::ALLOC_HANDLE ParticleManager::getResHandle() { return s_pGetResHandle(); }

void *ParticleManager::readFileBlock(const char *path, int &size) { return s_pReadFunc(path, size); }

void ParticleManager::outputString(const char *text) { s_pOutputDebugStringFunc(text); }

void ParticleManager::outputWarning(const char *text) { s_pOutputWarnStringFunc(text); }

void *ParticleManager::createMdl(const void *model, const char *name, int index, const void *texture, int textureIndex) { return s_pDrFunc.unknown00(model, name, index, texture, textureIndex); }

void ParticleManager::deleteMdl(void *model) { s_pDrFunc.unknown08(model); }

void ParticleManager::setMdlPos(void *model, void *pos) { s_pDrFunc.unknown20(model, pos); }

void ParticleManager::setMdlMatrix(void *model, void *matrix) { s_pDrFunc.unknown28(model, matrix); }

void ParticleManager::setMdlColor(void *model, void *color) { s_pDrFunc.unknown30(model, color); }

void ParticleManager::setMdlAlpha(void *model, f32 alpha) { s_pDrFunc.unknown38(model, alpha); }

void ParticleManager::setMdlSpd(void *model, void *speed) { s_pDrFunc.unknown40(model, speed); }

void *ParticleManager::createLgt(u32 type, int index) { return s_pDrFunc.unknown10(type, index); }

void ParticleManager::deleteLgt(u32 type, void *light) { s_pDrFunc.unknown18(type, light); }

void ParticleManager::setLgtPos(u32 type, void *light, void *pos) { s_pDrFunc.unknown48(type, light, pos); }

void ParticleManager::setLgtMatrix(u32 type, void *light, void *matrix) { s_pDrFunc.unknown50(type, light, matrix); }

void ParticleManager::setLgtParam(u32 type, void *light, void *param) { s_pDrFunc.unknown58(type, light, param); }

void ParticleManager::debugRenderer(void *renderer) { s_pDrFunc.unknown70(renderer); }

int ParticleManager::get_prio_idx(int priority) {
  int index = 0;
  if (priority > 0x20) {
    index++;
  }
  if (priority > 0x40) {
    index++;
  }
  if (priority > 0x60) {
    index++;
  }
  if (priority > 0x7f) {
    index++;
  }
  if (priority > 0x80) {
    index++;
  }
  if (priority > 0xa0) {
    index++;
  }
  if (priority > 0xbf) {
    index++;
  }
  if (priority > 0xe0) {
    index++;
  }
  if (priority > 0xfe) {
    index++;
  }
  return index;
}

renderer::RenderManager &ParticleManager::getRenderManager() { return *renderer::RenderManager::get(); }

u32 ParticleManager::emitter_set_create(FxHeader *header, emitter::EmitterParam *param, u32 key, bool option) {
  if (m_fxParam.unknown10) {
    return -1;
  }
#line 586
  MM_ASSERT(key);
  if (!emitter::EmitterManager::get()->emitter_set_check(header)) {
    efMsg("create miss");
    return 0;
  }
  for (emitter::EmitterGroup *group = header->unknown50;; group++) {
    emitter::EmitterArg *arg = unknown002<emitter::EmitterArg>(group, group->unknown0c);
    if (arg == nullptr) {
      break;
    }
    if (emitter::unknown011(group) == nullptr) {
      emitter::EmitterManager::get()->emitter_alloc01(header, group, key, nullptr, 0, option, param, 1.0f, 1);
      if ((arg->unknown00 | 8) == 9) {
        u8 count = arg->unknown106 & 0xf;
        for (u32 i = 1; i < count; i++) {
          emitter::EmitterManager::get()->emitter_alloc01(header, group, key, nullptr, i, option, param, 1.0f, 1);
        }
      }
    }
  }
  return key;
}

bool ParticleManager::emitter_set_check(FxHeader *header) { return emitter::EmitterManager::get()->emitter_set_check(header); }

void ParticleManager::emitter_set_free_all(bool isForce) { emitter::EmitterManager::get()->emitter_set_free_all_sub(isForce); }

FxHeader *ParticleManager::emitter_set_search(int type, const char *name, void *owner, u32 category) { return emitter::EmitterManager::get()->emitter_set_search(type, name, owner, category); }

void ParticleManager::emitter_set_param_pos_only(u32 handle, emitter::EmitterParam *param) { emitter::EmitterManager::get()->emitter_set_param_pos_only(handle, param); }

void ParticleManager::emitter_set_param_pos_only2(u32 handle, emitter::EmitterParam *param) { emitter::EmitterManager::get()->emitter_set_param_pos_only2(handle, param); }

void ParticleManager::emitter_set_param(u32 handle, emitter::EmitterParam *param) { emitter::EmitterManager::get()->emitter_set_param(handle, param); }

void ParticleManager::emitter_set_param(FxHeader *header, emitter::EmitterParam *param) { emitter::EmitterManager::get()->emitter_set_param(header, param); }

void ParticleManager::emitter_set_casname(u32 handle, const void *model, const char *name, int index, f32 frame, int flags) {
  emitter::EmitterManager::get()->emitter_set_casname(handle, model, name, index, frame, flags);
}

void ParticleManager::emitter_set_casparam(u32 handle, const void *model, emitter::EmitterParam *param) { emitter::EmitterManager::get()->emitter_set_casparam(handle, model, param); }

void ParticleManager::emitter_set_disp(u32 handle, int isDisp) { emitter::EmitterManager::get()->emitter_set_disp(handle, isDisp); }

void ParticleManager::emitter_set_alpha(u32 handle, f32 alpha) { emitter::EmitterManager::get()->emitter_set_alpha(handle, alpha); }

void ParticleManager::emitter_set_speed(u32 handle, f32 speed) { emitter::EmitterManager::get()->emitter_set_speed(handle, speed); }

void ParticleManager::emitter_set_category(u32 handle, u32 category) { emitter::EmitterManager::get()->emitter_set_category(handle, category); }

void ParticleManager::emitter_set_viewnum(u32 handle, int viewnum) { emitter::EmitterManager::get()->emitter_set_viewnum(handle, viewnum); }

void ParticleManager::emitter_set_nowait(u32 handle, int isNoWait) { emitter::EmitterManager::get()->emitter_set_nowait(handle, isNoWait); }

void ParticleManager::emitter_set_fadeout(u32 handle, int frame) { emitter::EmitterManager::get()->emitter_set_fadeout(handle, frame); }

void ParticleManager::emitter_set_fadeout(FxHeader *header, int frame) { emitter::EmitterManager::get()->emitter_set_fadeout(header, frame); }

void ParticleManager::emitter_set_fadeout(void *owner, int frame) { emitter::EmitterManager::get()->emitter_set_fadeout(owner, frame); }

void ParticleManager::set_pause(bool isPause) { m_fxParam.unknown0e = isPause; }

void ParticleManager::emitter_pack_free(u64 pack) { emitter::EmitterManager::get()->emitter_pack_free(pack); }

void ParticleManager::emitter_set_free(FxHeader *header, int frame) { emitter::EmitterManager::get()->emitter_set_free(header, frame); }

void ParticleManager::emitter_alloc01_set_draw(emitter::EmitterObj *emitter, emitter::EmitterArg *arg) { renderer::RenderManager::get()->setEmitterDraw(emitter, arg); }

void ParticleManager::update_pause() {
  m_fxParam.unknown0d = m_fxParam.unknown0e;
  f32 rate = 0.0f;
  if (!m_fxParam.unknown0e) {
    rate = 1.0f;
  }
  emitter::EmitterManager *emitterManager = emitter::EmitterManager::getPtr();
  for (IntrusiveList<emitter::EmitterObj>::iterator emitterIt = emitterManager->getEmitterActiveList().begin(); emitterIt != emitterManager->getEmitterActiveList().end(); ++emitterIt) {
    s_unknown001 = rate * emitterIt->m_param.speed;
    for (IntrusiveList<emitter::ParticleObj>::iterator particleIt = emitterIt->unknown40.begin(); particleIt != emitterIt->unknown40.end(); ++particleIt) {
      if (particleIt->unknown13e != 0 && particleIt->m_extParam->unknown110 != nullptr) {
        setMdlSpd(particleIt->m_extParam->unknown110, &s_unknown001);
      }
    }
  }
}

void ParticleManager::update_model_spd(emitter::EmitterObj *emitter, f32 speed) {
  f32 rate = speed;
  if (m_fxParam.unknown0d) {
    rate = 0.0f;
  }
  if (emitter == nullptr) {
    emitter::EmitterManager *emitterManager = emitter::EmitterManager::getPtr();
    for (IntrusiveList<emitter::EmitterObj>::iterator emitterIt = emitterManager->getEmitterActiveList().begin(); emitterIt != emitterManager->getEmitterActiveList().end(); ++emitterIt) {
      s_unknown001 = rate * emitterIt->m_param.speed;
      for (IntrusiveList<emitter::ParticleObj>::iterator particleIt = emitterIt->unknown40.begin(); particleIt != emitterIt->unknown40.end(); ++particleIt) {
        if (particleIt->unknown13e != 0 && particleIt->m_extParam->unknown110 != nullptr) {
          setMdlSpd(particleIt->m_extParam->unknown110, &s_unknown001);
        }
      }
    }
  } else {
    for (IntrusiveList<emitter::ParticleObj>::iterator particleIt = emitter->unknown40.begin(); particleIt != emitter->unknown40.end(); ++particleIt) {
      s_unknown001 = rate * emitter->m_param.speed;
      if (particleIt->unknown13e != 0 && particleIt->m_extParam->unknown110 != nullptr) {
        setMdlSpd(particleIt->m_extParam->unknown110, &s_unknown001);
      }
    }
  }
}

void ParticleManager::move() {
  if (m_fxParam.unknown10) {
    return;
  }
  if (!m_fxParam.unknown0d) {
    unknown15c += 1.0f;
    if (unknown15c >= 1.0f) {
      do {
        emitter::EmitterManager::get()->emitter_update(0, 1.0f, false);
        unknown15c -= 1.0f;
      } while (unknown15c >= 1.0f);
    } else {
      emitter::EmitterManager::get()->emitter_update(0, 1.0f, true);
    }
  }
  emitter::EmitterManager::get()->move();
}

void ParticleManager::draw(const DrDrawWorkInfoEF *info, int viewIndex, bool isBlur) {
  renderer::RenderManager &renderManager = get()->getRenderManager();
  renderManager.setDrInfo(info);
  emitter::EmitterManager *emitterManager = emitter::EmitterManager::get();
  if (isBlur) {
    renderManager.draw(*emitterManager, m_fxParam, viewIndex, 1);
  } else {
    renderManager.draw(*emitterManager, m_fxParam, viewIndex, 0);
  }
}

void ParticleManager::setDrInfo(const DrDrawWorkInfoEF *info) { get()->getRenderManager().setDrInfo(info); }

bool ParticleManager::testRayGround(mm::Vec3 &outNormal, mm::Vec3 &outPos, const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength) {
  if (unknown169) {
    return false;
  }
  idcoli::IDColiDef def;
  unknown009(def);
  if (!def.testRay(start, direction, length, backLength)) {
    return false;
  }
  if (def.unknown10.unknownb0) {
    outNormal = def.unknown10.unknown10.unknown10;
    outPos = def.unknown10.unknown10.unknown00;
#line 1584
    MM_ASSERT(!outPos.isError());
  } else {
    outNormal = def.unknown10.unknown50.unknown10;
    outPos = def.unknown10.unknown50.unknown00;
#line 1589
    MM_ASSERT(!outPos.isError());
  }
  return true;
}

bool ParticleManager::testLineGround(mm::Vec3 &outNormal, mm::Vec3 &outPos, const mm::Vec3 &start, const mm::Vec3 &end) {
  if (unknown169) {
    return false;
  }
  idcoli::IDColiDef def;
  unknown009(def);
  if (!def.testLine(start, end)) {
    return false;
  }
  outNormal = def.unknown10.unknown10.unknown10;
  outPos = def.unknown10.unknown10.unknown00;
  return true;
}

bool ParticleManager::testLineGroundColor(mm::Col4 &outColor, const mm::Vec3 &start, const mm::Vec3 &end) {
  if (unknown169) {
    return false;
  }
  idcoli::IDColiDef def;
  unknown009(def);
  if (!def.testLine(start, end)) {
    return false;
  }
  const unknown008 *material = reinterpret_cast<const unknown008 *>(def.unknown10.unknown10.unknown30);
  if (material == nullptr) {
    outColor = mm::Col4::white;
  } else {
    outColor.r = material->unknown18 / 255.0f;
    outColor.g = material->unknown19 / 255.0f;
    outColor.b = material->unknown1a / 255.0f;
    outColor.a = material->unknown1b / 255.0f;
  }
  return true;
}

bool ParticleManager::testRayChara(mm::Vec3 &outNormal, mm::Vec3 &outPos, const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength) {
  if (unknown169) {
    return false;
  }
  idcoli::IDColiDef def;
  def.unknown10.unknown00 = 1;
  def.unknown00 = true;
  def.unknown01 = false;
  if (!def.testRay(start, direction, length, backLength)) {
    return false;
  }
  if (def.unknown10.unknownb0) {
    outNormal = def.unknown10.unknown10.unknown10;
    outPos = def.unknown10.unknown10.unknown00;
  } else {
    outNormal = def.unknown10.unknown50.unknown10;
    outPos = def.unknown10.unknown50.unknown00;
  }
  return true;
}

void efAstMsg(const char *cond, const char *format, ...) {
  if (cond != nullptr) {
    return;
  }
  va_list args;
  va_start(args, format);
  vsnprintf(s_messageBuffer, sizeof(s_messageBuffer), format, args);
  va_end(args);
  ParticleManager::s_pOutputDebugStringFunc("_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_");
  ParticleManager::s_pOutputDebugStringFunc(s_messageBuffer);
  ParticleManager::s_pOutputDebugStringFunc("_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_");
  CusAssert();
}

void efMsg(const char *format, ...) {
  va_list args;
  va_start(args, format);
  vsnprintf(s_messageBuffer, sizeof(s_messageBuffer), format, args);
  va_end(args);
  ParticleManager::s_pOutputDebugStringFunc(s_messageBuffer);
}

void efWng(const char *format, ...) {
  va_list args;
  va_start(args, format);
  vsnprintf(s_messageBuffer, sizeof(s_messageBuffer), format, args);
  va_end(args);
  ParticleManager::s_pOutputWarnStringFunc(s_messageBuffer);
}

void CusAssert() { __builtin_debugtrap(); }

u32 Utility::conv_rgba(mm::Vec3 *color, f32 alpha) {
  f32 red = color->x;
  f32 green = color->y;
  f32 blue = color->z;
  if (red < 0.0f) {
    red = 0.0f;
  }
  if (green < 0.0f) {
    green = 0.0f;
  }
  if (blue < 0.0f) {
    blue = 0.0f;
  }
  if (red > 1.0f) {
    red = 1.0f;
  }
  if (green > 1.0f) {
    green = 1.0f;
  }
  if (blue > 1.0f) {
    blue = 1.0f;
  }
  int r = red * 255.0f;
  int g = green * 255.0f;
  int b = blue * 255.0f;
  f32 alpha255 = alpha * 255.0f;
  if (alpha255 < 0.0f) {
    alpha255 = 0.0f;
  }
  if (alpha255 > 255.0f) {
    alpha255 = 255.0f;
  }
  int a = alpha255;
  return a << 24 | (r & 0xff) | (g & 0xff) << 8 | (b & 0xff) << 16;
}

} // namespace ptlib

#include "forcefield/particle_force_field.cpp"
#include "particle_hash.cpp"
