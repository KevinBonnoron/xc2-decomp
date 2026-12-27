#include "ptlib/renderer/particle_renderer_manager.h"

#include <new>

#include "mm/mm_std_base.h"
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

} // namespace renderer
} // namespace ptlib
