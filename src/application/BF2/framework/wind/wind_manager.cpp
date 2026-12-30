#include "framework/wind/wind_manager.h"

#include "arc/arc_data.h"
#include "framework/memory/framework_memory.h"
#include "framework/param/param_builder.h"
#include "framework/reference_frame.h"
#include "framework/render/render_param.h"
#include "framework/resource/common_resource.h"
#include "framework/wind/wind_factory.h"
#include "framework/wind/wind_impluse.h"
#include "framework/wind/wind_probe.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/reference_object.h"
#include "wnd/wnd_array-inl.h"
#include "wnd/wnd_broad_phaze_octree.h"
#include "wnd/wnd_dispatcher.h"
#include "wnd/wnd_global_wind_manager.h"
#include "wnd/wnd_object.h"
#include "wnd/wnd_probe.h"
#include "wnd/wnd_shape.h"
#include "wnd/wnd_wind.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace wnd {
struct Query;
} // namespace wnd

namespace fw {

class ProbeDrawer : public mm::mtl::IntrusiveListNode<ProbeDrawer> {};

WindManager::WindManager() : unknown18(nullptr), m_commonResource(nullptr), unknown80(nullptr) {}

void WindManager::buildWorld(const wnd::ResWind *resWind) {
  if (resWind == nullptr || unknown70.get() == nullptr) {
    return;
  }

  const wnd::ResConpoundWind *winds[20];
  for (u32 i = 0; i < 20; i++) {
    winds[i] = unknown70->unknown007(i).get<wnd::ResConpoundWind>();
  }
  wnd::Array<const wnd::ResConpoundWind *> resWinds = {winds, 20};

  mm::mtl::IAllocator *allocator = FrameworkMemory::getAllocator(5);
  wnd::CollisionInfo collisionInfo = {0.001f};
#line 149
  wnd::Dispatcher *dispatcher = new (allocator, 16, __FILE__, __LINE__) wnd::Dispatcher(collisionInfo);
#line 152
  wnd::BroadPhazeOctree *broadPhaze = new (allocator, 16, __FILE__, __LINE__) wnd::BroadPhazeOctree(*resWind, allocator);
#line 155
  unknown18 = new (allocator, 16, __FILE__, __LINE__) wnd::WindWorld(dispatcher, broadPhaze, resWinds, allocator);
  unknown18->addRef();

  for (u32 i = 0; i < resWind->unknown20.size(); i++) {
    const wnd::ResWind::unknown002 &area = resWind->unknown20[i];
    wnd::AreaWindCreateInfo info;
    info.m_pResWind = resWinds[area.unknown00];
    const wnd::ResWind::unknown001 *shape = area.unknown30;
    switch (shape->unknown00) {
    case wnd::SHAPE_TYPE_UNKNOWN_0:
#line 167
      info.pShape = new (FrameworkMemory::getAllocator(5), 16, __FILE__, __LINE__) wnd::SphereShape(shape->unknown04);
      break;
    case wnd::SHAPE_TYPE_UNKNOWN_1:
#line 172
      info.pShape = new (FrameworkMemory::getAllocator(5), 16, __FILE__, __LINE__) wnd::BoxShape(shape->unknown10);
      break;
    }

    info.pTransform = &area.m_transform;
    info.unknown20 = area.unknown38;
#line 177
    wnd::AreaWind *wind = new (FrameworkMemory::getAllocator(5), 16, __FILE__, __LINE__) wnd::AreaWind(info);
    unknown18->addAreaWind(*wind);
  }

  WindProbe *probe = WindFactory::createProbe(0, 0.0f, mm::mtl::IntrusivePtr<ReferenceFrame>(), false);
  unknown88 = probe;
  mm::mtl::safeRelease(probe);
}

void WindManager::destroyWorld() {
  if (unknown88.get() != nullptr) {
    unknown88 = nullptr;
  }
  if (unknown90.get() != nullptr) {
    unknown90 = nullptr;
  }
  mm::mtl::safeRelease(unknown18);
}

bool WindManager::initialize() {
  if (m_commonResource == nullptr) {
    m_commonResource = CommonResource::request(FrameworkMemory::getAllocator(5), "/param/wind.prm", 10, false);
    if (m_commonResource == nullptr) {
      return false;
    }
  }

  if (!m_commonResource->valid()) {
    return false;
  }

  arc::CArcData archive(m_commonResource->getAssetData());
  unknown70 = ParamBuilder::importBinary(archive.getFileAdr("wind.param"), nullptr);
  return true;
}

void WindManager::update(const UpdateInfo &info) {
  int wind = RenderParam::getWindIndex(CAMERA_TYPE_UNKNOWN_0);
  if (wind != getGlobalWind()) {
    setGlobalWind(wind);
  }

  for (mm::mtl::IntrusiveList<WindProbe>::iterator it = unknown20.begin(); it != unknown20.end(); ++it) {
    it.get()->update();
  }

  {
    mm::mtl::FixedQueue<WindImpluse *, 64> expired;
    for (mm::mtl::IntrusiveList<WindImpluse>::iterator it = unknown50.begin(); it != unknown50.end(); ++it) {
      if (!it.get()->update(info)) {
        expired.push(&*it);
      }
    }

    while (!expired.empty()) {
      expired.front()->release();
      expired.pop_front();
    }
  }

  if (unknown18 != nullptr) {
    unknown18->update(info.unknown04);
  }
}

WindManager::~WindManager() { mm::mtl::safeRelease(m_commonResource); }

const char *WindManager::getName() const { return "WindManager"; }

bool WindManager::isDebugMode() { return false; }

void WindManager::activateDebugWindow(ml::WinProc *window) {}

int WindManager::getGlobalWind() const {
  if (unknown18 != nullptr) {
    return unknown18->unknown10.unknown140;
  }
  return -1;
}

bool WindManager::setGlobalWind(int wind) {
  if (unknown18 != nullptr) {
    return unknown18->unknown10.setCurrentWind(wind);
  }
  return false;
}

const mm::Vec3 &WindManager::getGlobalWindPower() {
  WindManager *manager = get();
  if (manager == nullptr) {
    return mm::Vec3::zero;
  }
  if (manager->unknown90.get() != nullptr) {
    wnd::WindProbe *probe = manager->unknown90->unknown20;
    return probe->unknown90.unknown10[probe->unknown88];
  }
  if (manager->unknown88.get() != nullptr) {
    return manager->unknown88->unknown20->unknown90.unknown10[0];
  }
  return mm::Vec3::zero;
}

void WindManager::addProbe(WindProbe *probe) {
  unknown20.push_back(probe);
  if (unknown18 != nullptr) {
    unknown18->addProbe(*probe->unknown20);
  }
  if (probe->unknown34) {
    unknown90 = probe;
  }
}

void WindManager::removeProbe(WindProbe *probe) {
  if (unknown90.get() == probe) {
    unknown90 = nullptr;
  }
  if (unknown18 != nullptr) {
    unknown18->removeProbe(*probe->unknown20);
  }
  unknown20.erase(probe);
}

void WindManager::addDebugDrawer(ProbeDrawer &drawer) { unknown38.push_back(&drawer); }

void WindManager::removeDebugDrawer(ProbeDrawer &drawer) { unknown38.erase(&drawer); }

void WindManager::addImpluse(WindImpluse *impluse) {
  unknown18->addLocalWind(*impluse->unknown20);
  unknown50.push_back(impluse);
}

void WindManager::removeImpluse(WindImpluse *impluse) {
  unknown18->removeLocalWind(*impluse->unknown20);
  unknown50.erase(impluse);
}

void WindManager::setDebugMode(bool enable, u32 mask) {
  WindManager *manager = get();
  if (manager != nullptr && manager->unknown18 != nullptr) {
    manager->unknown18->setDebugMode(enable, mask);
  }
}

bool WindManager::query(wnd::Query *query) {
  WindManager *manager = get();
  if (manager != nullptr && manager->unknown18 != nullptr) {
    return manager->unknown18->query(query);
  }
  return false;
}

} // namespace fw
