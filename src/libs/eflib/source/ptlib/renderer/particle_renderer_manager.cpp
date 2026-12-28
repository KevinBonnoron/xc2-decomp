#include "ptlib/renderer/particle_renderer_manager.h"

#include <new>

#include "mm/mm_std_base.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/particle_stack_allocater.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_eff_state.h"
#include "ptlib/renderer/particle_renderer_obj.h"
// The game executable compiles the RenderGrObj and ShaderManager functions in this translation unit, where they are inlined into the RenderManager functions.
// clang-format off
#include "particle_renderer_obj.cpp"
// clang-format on

namespace ptlib {
namespace renderer {

namespace {
RenderManager *unknown002;
} // namespace

RenderManager *RenderManager::get() {
#line 17
  MM_ASSERT(getPtr());
  return getPtr();
}

RenderManager *&RenderManager::getPtr() { return unknown002; }

void RenderManager::init(const DrDrawWorkInfoEF *info, FxParam *fxParam) {
#line 35
  MM_ASSERT(!getPtr());
  StaticAllocObj *allocator = StaticAllocObj::create(0x19000, __FILE__, 37);
  unknown002 = static_cast<RenderManager *>(allocator->sysAlloc(sizeof(RenderManager), 0x10, nullptr, 0));
  if (unknown002 != nullptr) {
    new (unknown002) RenderManager();
    unknown002->unknown00 = fxParam;
    unknown002->unknown08 = static_cast<RenderGrObj *>(allocator->sysAlloc(sizeof(RenderGrObj), 0x10, nullptr, 0));
    new (unknown002->unknown08) RenderGrObj();
    unknown002->setDrInfo(info);
    RenderGrObj *renderGrObj = unknown002->unknown08;
    renderGrObj->init(allocator);
    unknown002->unknown10 = allocator;
    unknown002->unknown18 = static_cast<EffStateManager *>(allocator->sysAlloc(sizeof(EffStateManager), 0x10, nullptr, 0));
    new (unknown002->unknown18) EffStateManager();
    unknown002->unknown18->init(allocator);
  } else {
    efAstMsg("0", "initialize error");
  }
}

void RenderManager::term() {
  if (unknown002 != nullptr) {
    unknown002->unknown08->term();
    unknown002->unknown08->~RenderGrObj();
    unknown002->unknown18->~EffStateManager();
    unknown002->unknown00 = nullptr;
    StaticAllocObj::destroy(unknown002->unknown10);
    unknown002 = nullptr;
  } else {
    efAstMsg("0", "initialize error");
  }
}

void RenderManager::setDrInfo(const DrDrawWorkInfoEF *info) {
  if (unknown08 != nullptr) {
    unknown08->unknown258 = info;
  }
}

const DrDrawWorkInfoEF *RenderManager::getDrInfo() {
  if (unknown08 != nullptr) {
    return unknown08->unknown258;
  }
  return nullptr;
}

RenderGrObj *RenderManager::getRenderGrObj() { return unknown08; }

void RenderManager::fxcore_setup_target_update(int index) {
  if (unknown08 != nullptr) {
    unknown08->fxcore_setup_target_update(index);
  }
}

void RenderManager::fxcore_setup_target() {
  if (unknown08 != nullptr) {
    unknown08->fxcore_setup_target();
  }
}

void RenderManager::draw(emitter::EmitterManager &emitterManager, FxParam &fxParam, int viewIndex, int isBlur) {
  if (unknown08 != nullptr) {
    unknown08->fxcore_setup_target_update(viewIndex);
    if (unknown08 != nullptr) {
      unknown08->draw(emitterManager, fxParam, viewIndex, isBlur);
    }
  }
}

material::MaterialBase *RenderManager::tex_loadmem(int key, void *data, int size, int format, u8 *userData, bool isResident, void *owner) {
  if (unknown08 == nullptr) {
    return nullptr;
  }
  return unknown08->tex_loadmem(key, data, size, format, userData, isResident, owner);
}

void RenderManager::tex_freemem(int key, void *owner) {
  if (unknown08 != nullptr) {
    unknown08->tex_freemem(key, owner);
  }
}

void RenderManager::tex_freemem(void *material, void *owner) {
  if (unknown08 != nullptr) {
    unknown08->tex_freemem(material, owner);
  }
}

void RenderManager::setEmitterDraw(emitter::EmitterObj *emitter, emitter::EmitterArg *arg) {
  // Inferred role: draw mode selected by the draw type used with an emitter type 0 or 12; original name unknown.
  static const s32 unknown007[48] = {2, 3, 6, 2, 10, 2, 12, 2, 9, 8, 14, 2, 11, 2, 2, 1, 2, 2, 2, 2, 2, 7, 4, 2, 13, 5, 2, 2, 15, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2};
  // Inferred role: draw mode selected by EmitterArg::unknown100 for the draw types that use it; original name unknown.
  static const s32 unknown008[40] = {6, 1, 2, 2, 6, 6, 3, 6, 4, 5, 1, 6, 6, 6, 6, 6, 6, 6, 6, 6, 4, 5, 1, 6, 6, 2, 6, 6, 6, 6, 6, 6, 6, 4, 6, 4, 4, 6, 4, 6};
  int type = -1;
  switch (arg->unknown00) {
  case 0:
  case 12:
    switch (arg->unknown100) {
    case 5:
    case 29:
    case 30:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
      type = 0;
      break;
    case 3:
      type = 2;
      break;
    default:
      type = arg->unknown100;
      break;
    }
    break;
  case 1:
    type = 0x30;
    break;
  case 2:
    type = 0x53;
    break;
  case 4:
    type = 0x50;
    break;
  case 5:
    type = 0x51;
    break;
  case 9:
    type = 0x40;
    break;
  }
  if (arg->unknown00 == 13 || arg->unknown00 == 14) {
    emitter->unknown26e = 0;
    emitter->unknown26f = 0;
    return;
  }
  if (type == -1) {
    efMsg("SHADER ERROR!!!");
    return;
  }
  if (unknown08 == nullptr) {
    return;
  }
  int mode = 2;
  if (type <= 0x2f) {
    mode = unknown007[type];
  }
  u8 draw = 0;
  switch (type) {
  case 0x30:
    draw = 1;
    mode = unknown008[static_cast<u32>(arg->unknown100)];
    break;
  case 0x31:
    draw = 1;
    mode = 1;
    break;
  case 0x32:
    draw = 1;
    mode = 2;
    break;
  case 0x36:
    draw = 1;
    mode = 3;
    break;
  case 0x38:
    draw = 1;
    mode = 4;
    break;
  case 0x39:
    draw = 1;
    mode = 5;
    break;
  case 0x40:
    draw = 9;
    mode = unknown008[static_cast<u32>(arg->unknown100)];
    break;
  case 0x41:
    draw = 2;
    mode = 6;
    break;
  case 0x42:
    draw = 2;
    mode = 2;
    break;
  case 0x46:
    draw = 2;
    mode = 3;
    break;
  case 0x48:
    draw = 2;
    mode = 4;
    break;
  case 0x49:
    draw = 2;
    mode = 5;
    break;
  case 0x53:
    draw = 4;
    mode = 1;
    break;
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5b:
  case 0x5d:
    mode = -1;
    break;
  }
  emitter->unknown26f = mode;
  emitter->unknown26e = draw;
}

} // namespace renderer
} // namespace ptlib
