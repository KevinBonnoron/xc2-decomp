#include "gf/menu/call/gf_menu_call_manager.h"

#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "mm_mtl/reference_object.h"
#include "ui/event/ui_event_data.h"
#include "ui/ui_manager.h"

namespace gf {

GfMenuCallManager::GfMenuCallManager(const GfSetupParam &param) : unknown08(), m_menuStrLinker(getAllocator(ALLOCATOR_UNKNOWN_0)), unknown1108() { reset(); }

void GfMenuCallManager::reset() {
  for (u32 i = 0; i < CALL_UNKNOWN_135; i++) {
    unknown08[i] = 0;
  }
}

GfMenuCallManager::~GfMenuCallManager() {
  for (unknown001 *info = unknown1108.begin(); info != unknown1108.end(); ++info) {
    if (info->m_menuCallContext != nullptr) {
      info->m_menuCallContext->release();
      info->m_menuCallContext = nullptr;
    }
  }
  unknown1108.clear();
}

bool GfMenuCallManager::canCall(u32 call) const {
  if (call < CALL_UNKNOWN_135) {
    return unknown08[call] != 0;
  }
  return false;
}

void GfMenuCallManager::build(const GfSetupParam &param) { new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfMenuCallManager(param); }

void GfMenuCallManager::destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

bool GfMenuCallManager::isInitialized() { return true; }

void GfMenuCallManager::postUpdate(const fw::UpdateInfo &) {
  GfMenuCallManager *self = get();
  if (self != nullptr) {
    for (unknown001 *info = self->unknown1108.begin(); info != self->unknown1108.end();) {
      if (info->m_menuCallContext->isTerm()) {
        mm::mtl::safeRelease(info->m_menuCallContext);
        info = self->unknown1108.erase(info);
      } else {
        ++info;
      }
    }
  }
}

void GfMenuCallManager::attachCall(u32 call, u32 object) { unknown08[call] = object; }

void GfMenuCallManager::detachCall(u32 call) {
  if (call < CALL_UNKNOWN_135 && unknown08[call] != 0) {
    unknown08[call] = 0;
  }
}

u32 GfMenuCallManager::getAttachedObject(u32 call) {
  if (call < CALL_UNKNOWN_135) {
    return unknown08[call];
  }
  return 0;
}

void GfMenuCallManager::reciveUIEvent(const ui::EventData &event, u32 handle) {
  mm::mtl::FixedVector<unknown001, CONTEXT_UNKNOWN_256> &contexts = get()->unknown1108;
  switch (event.unknown00) {
  case 9:
    for (unknown001 *info = contexts.begin(); info != contexts.end(); ++info) {
      if (info->m_menuCallContext->unknown14 == handle) {
        if (info->unknown08 != 0) {
          ui::EventData reply;
          reply.unknown00 = 0x42;
          reply.unknown08 = info->m_menuCallContext->unknown0c;
          reply.unknown0c = info->m_menuCallContext->unknown10;
          ui::UIManager::get()->requestObjectEvent(info->unknown08, reply, 0.0f);
        }
        info->m_menuCallContext->terminate();
        mm::mtl::safeRelease(info->m_menuCallContext);
        contexts.erase(info);
        break;
      }
    }
    break;
  case 8:
    for (unknown001 *info = contexts.begin(); info != contexts.end(); ++info) {
      if (info->m_menuCallContext->unknown14 == handle) {
        GfMenuCallContext::GfMenuResult result;
        result.unknown04 = event.unknown08;
        result.unknown00 = event.unknown0c;
        info->m_menuCallContext->addResult(result);
        if (info->unknown08 != 0) {
          ui::EventData reply;
          reply.unknown00 = 0x41;
          reply.unknown08 = info->m_menuCallContext->unknown0c;
          reply.unknown0c = info->m_menuCallContext->unknown10;
          reply.unknown10 = result.unknown04;
          reply.unknown14 = result.unknown00;
          ui::UIManager::get()->requestObjectEvent(info->unknown08, reply, 0.0f);
        }
      }
    }
    break;
  }
}

u16 GfMenuCallManager::registString(const ui::UIStr &string) { return m_menuStrLinker.addString(string); }

void GfMenuCallManager::releaseString(u16 id) { m_menuStrLinker.delString(id); }

const ui::UIStr &GfMenuCallManager::getString(u16 id) { return m_menuStrLinker.getString(id); }

void GfMenuCallManager::startCallContext(GfMenuCallContext *context, u32 menu, u32 object) {
  if (unknown1108.size() == unknown1108.capacity()) {
    return;
  }
  if (context->isActive() && !context->isTerm()) {
    return;
  }
  for (unknown001 *info = unknown1108.begin(); info != unknown1108.end(); ++info) {
    if (info->m_menuCallContext->unknown0c == context->unknown0c) {
      context->setup(object, menu);
      return;
    }
  }
  context->setup(object, menu);
  context->addRef();
  unknown001 info;
  info.m_menuCallContext = context;
  info.unknown08 = 0;
  unknown1108.push_back(info);
}

void GfMenuCallManager::nextCallContext(GfMenuCallContext *context, u32 menu) {
  if (context->isActive()) {
    context->callNext(menu);
  }
}

void GfMenuCallManager::setCallContextEventHandler(GfMenuCallContext *context, u32 handler) {
  for (unknown001 *info = unknown1108.begin(); info != unknown1108.end(); ++info) {
    if (info->m_menuCallContext->unknown0c == context->unknown0c) {
      info->unknown08 = handler;
      return;
    }
  }
}

} // namespace gf
