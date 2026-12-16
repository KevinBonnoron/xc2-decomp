#include "gf/object/component/pc/plugin/gf_pc_fall_distance_plugin.h"

#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "mm_math/mm_vec3.h"

namespace gf {
namespace pc {

FallDistancePlugin::FallDistancePlugin() : m_comPropertyPc(nullptr), unknown18(0.0f) {}

FallDistancePlugin::~FallDistancePlugin() {}

bool FallDistancePlugin::setup(GfComBehaviorPc &behavior) {
  m_comPropertyPc = behavior.unknown08->getComponent<GfComPropertyPc>();
  return true;
}

void FallDistancePlugin::cleanup(GfComBehaviorPc &) {}

f32 FallDistancePlugin::calcDistance(const mm::Vec3 &position) const {
  if (unknown08) {
    return unknown18 - position.y;
  }
  return 0.0f;
}

void FallDistancePlugin::onActivate() { unknown18 = m_comPropertyPc->unknown160.unknown00.y; }

void FallDistancePlugin::cacheMaxHeight(bool isReset) {
  GfComPropertyPc *property = m_comPropertyPc;
  if (isReset || property->unknown160.unknown00.y > unknown18) {
    unknown18 = property->unknown160.unknown00.y;
  }
}

void FallDistancePlugin::onDeactivate() {}

void FallDistancePlugin::update(GfComBehaviorPc &, const fw::UpdateInfo &) {
  if (m_comPropertyPc->unknown160.unknown00.y > unknown18) {
    unknown18 = m_comPropertyPc->unknown160.unknown00.y;
  }
}

} // namespace pc
} // namespace gf
