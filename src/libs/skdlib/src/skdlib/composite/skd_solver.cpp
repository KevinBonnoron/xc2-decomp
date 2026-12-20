// Original file name from the game string C:/Monolithsoft/BF2/prog/libs/skdlib/src/skdlib/composite/skd_solver.cpp.
#include <float.h>
#include <math.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_thread_pool.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/vector.h"
#include "skd/skd_detect_info.h"
#include "skd/skd_dynamics.h"
#include "skd/skd_force_interface.h"
#include "skd/skd_packet.h"
#include "types.h"

namespace anm {
struct QsTransform;
} // namespace anm
namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace skd {
class CollionArray;

DynamicsSolver::DynamicsSolver(mm::mtl::IAllocator *allocator, const ResSolver &resSolver, u32 index)
    : unknown08(&resSolver), unknown10(allocator, resSolver.unknown08, resSolver.unknown18), unknown48(1.0f / 30.0f), unknown50(allocator), unknown78(index), m_solverBlendWeight(0.0f),
      unknown80(false) {
  unknown50.resize(resSolver.unknown08.size(), mm::Vec3::zero);
}

void DynamicsSolver::init(const Packet &packet) { unknown80 = CalcUtil::initNodes(*packet.m_pBindPose, &unknown10); }

void DynamicsSolver::convertCoordinateSystem(const anm::QsTransform &transform) { CalcUtil::convertCoordinateSystem(transform, &unknown10); }

void DynamicsSolver::resetNodes(const Packet &packet) { CalcUtil::initNodes(*packet.m_pBindPose, &unknown10); }

// Inferred role: clears the force vector; original name unknown.
static void unknown001(mm::mtl::Vector<mm::Vec3> *forces) {
  mm::Vec3 *first = forces->begin();
  mm::Vec3 *last = forces->end();
  for (long n = last - first; n > 0; n--, first++) {
    *first = mm::Vec3::zero;
  }
}

#line 60
void DynamicsSolver::solve(f32 deltaTime, const CollionArray &collisions, const Packet &packet) {
  if (!unknown80) {
    return;
  }
  MM_ASSERT(deltaTime > 1.1920928955078125e-07F);
  CalcUtil::cacheNode(*packet.m_pBindPose, &unknown10);
  unknown001(&unknown50);
  if (packet.unknown08 != nullptr) {
    packet.unknown08->calcForce(deltaTime, *this, &unknown50);
  }
  CalcUtil::addForceTransform(unknown10, &unknown50);
  CalcUtil::addForceSpring(unknown10, unknown08->unknown38, &unknown50);
  CalcUtil::applyAccel(unknown50, &unknown10);
  CalcUtil::integrate(unknown48, deltaTime, &unknown10);
  for (u32 i = 0; i < packet.unknown140; i++) {
    CalcUtil::detectCollision(collisions, &unknown10);
    CalcUtil::applySpringConstraints(unknown08->unknown38, &unknown10);
    CalcUtil::applyHingeConstraints(unknown08->unknown48, &unknown10);
    CalcUtil::applyStickConstraints(unknown08->unknown28, &unknown10);
  }
  if (fabsf(m_solverBlendWeight) > FLT_EPSILON) {
    CalcUtil::blendNode(m_solverBlendWeight, &unknown10);
  }
  CalcUtil::applyPose(unknown10, packet.m_pBindPose);
  CalcUtil::writeBackNode(*packet.m_pBindPose, &unknown10);
  unknown48 = deltaTime;
}

#line 116
void DynamicsSolver::solveMT(f32 deltaTime, const CollionArray &collisions, const Packet &packet, anm::ThreadPool &threadPool) {
  if (!unknown80) {
    return;
  }
  MM_ASSERT(deltaTime > 1.1920928955078125e-07F);
  CalcUtil::cacheNode(*packet.m_pBindPose, &unknown10);
  unknown001(&unknown50);
  if (packet.unknown08 != nullptr) {
    packet.unknown08->calcForce(deltaTime, *this, &unknown50);
  }
  CalcUtil::addForceTransform(unknown10, &unknown50);
  CalcUtil::addForceSpring(unknown10, unknown08->unknown38, &unknown50);
  CalcUtil::applyAccel(unknown50, &unknown10);
  CalcUtil::integrate(unknown48, deltaTime, &unknown10);
  DetectInfoBuffer buffer;
  for (u32 i = 0; i < packet.unknown140; i++) {
    CalcUtil::buildDetectCollisionJobs(collisions, unknown10, &buffer, &packet.unknown10);
    threadPool.processAllJob(packet.unknown10);
    threadPool.waitForCompletion();
    addApplyDetectJobs(buffer, &unknown10, &packet.unknown10);
    threadPool.processAllJob(packet.unknown10);
    threadPool.waitForCompletion();
    buffer.m_size = 0;
    CalcUtil::applySpringConstraints(unknown08->unknown38, &unknown10);
    CalcUtil::applyHingeConstraints(unknown08->unknown48, &unknown10);
    CalcUtil::applyStickConstraints(unknown08->unknown28, &unknown10);
  }
  CalcUtil::applyPose(unknown10, packet.m_pBindPose);
  CalcUtil::writeBackNode(*packet.m_pBindPose, &unknown10);
  unknown48 = deltaTime;
}

} // namespace skd
