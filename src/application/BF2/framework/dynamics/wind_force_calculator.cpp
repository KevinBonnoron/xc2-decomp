#include "anm/anm_array-inl.h"
#include "framework/dynamics/force_calculator.h"
#include "framework/memory/framework_memory.h"
#include "framework/wind/wind_probe.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "skd/skd_dynamics.h"
#include "types.h"
#include "wnd/wnd_probe.h"
#include "wnd/wnd_shape.h"
#include "wnd/wnd_wind.h"

namespace fw {

mm::mtl::IntrusivePtr<WindForceCalculator> WindForceCalculator::create() {
#line 31
  return new (FrameworkMemory::getAllocator(5), 16, __FILE__, __LINE__) WindForceCalculator();
}

WindForceCalculator::WindForceCalculator() : m_windProbe(nullptr), unknown20(1.0f) {}

WindForceCalculator::~WindForceCalculator() { unbindProbe(); }

void WindForceCalculator::unbindProbe() { mm::mtl::safeRelease(m_windProbe); }

void WindForceCalculator::bindProbe(WindProbe &probe) {
  unbindProbe();
  m_windProbe = &probe;
  probe.addRef();
}

void WindForceCalculator::calcForce(f32 deltaTime, const skd::DynamicsSolver &solver, mm::mtl::Vector<mm::Vec3> *forces) {
  if (m_windProbe == nullptr) {
    return;
  }
  const wnd::WindProbe *probe = m_windProbe->unknown20;
  if (probe == nullptr || probe->unknown180 == nullptr) {
    return;
  }
  const mm::Vec3 &sample = probe->unknown90.unknown10[(probe->unknown88 + solver.unknown78) % 12];
  mm::Quat inverse = probe->unknown30.unknown10;
  mm::Quat::inverse(inverse);
  mm::Vec3 wind = inverse.rotate(sample);
  for (u32 i = 0; i < forces->size(); i++) {
    const skd::ResNode &node = (*solver.unknown10.unknown00)[i];
    (*forces)[i] = wind * node.unknown1c * unknown20;
  }
  if (probe->unknown190.size() != 0) {
    for (u32 i = 0; i < forces->size(); i++) {
      const skd::ResNode &node = (*solver.unknown10.unknown00)[i];
      const skd::Node &particle = solver.unknown10.unknown10[i];
      mm::Vec3 position;
      probe->unknown30.unknown10.unknown006(particle.unknown00, position);
      for (const wnd::LocalWindHitCache &hit : probe->unknown190) {
        mm::Vec3 localWind;
        hit.m_localWind->calcEffectiveWind(position, &localWind);
        mm::Vec3 effective = inverse.rotate(localWind);
        (*forces)[i] += effective * node.unknown1c * unknown20;
      }
    }
  }
}

const mm::mtl::RTTI *WindForceCalculator::getRTTI() const { return &m_rtti; }

} // namespace fw
