#include "framework/ik/ik_foot_placement_solver.h"

#include <math.h>

#include "anm/anm_foot_placement_ik_solver.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/debug/debug_draw.h"
#include "framework/ik/ik_raycaster.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "framework/reflection.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_vector.h" // IWYU pragma: keep
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"

namespace fw {

void FootPlacementIKSolver::Param::createReflection(Reflection *reflection, const char *name, u32 index) {
#line 26
  ReflectionValueStruct *value = new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueStruct(name, sizeof(Param));
#line 27
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("maxAnkleHeight", offsetof(Param, unknown00), 0.0f, 90.0f, 0.7f));
#line 28
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("raisedAnkleOffset", offsetof(Param, unknown04), 0.0f, 90.0f, 0.3f));
#line 29
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("plantedAnkleOffset", offsetof(Param, unknown08), 0.0f, 90.0f, 0.1f));
  reflection->setReflectionStruct(index, value);
}

FootPlacementIKSolver::FootPlacementIKSolver()
    : unknown20(nullptr), unknown58(0xffff), unknown60(mm::Vec3::zero), unknownb0(mm::Quat::identity), unknownc0(mm::Quat::identity), m_iKFootGroundInterface(nullptr) {}

FootPlacementIKSolver *FootPlacementIKSolver::create(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose, IKFootGroundInterface *ground) {
#line 66
  FootPlacementIKSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) FootPlacementIKSolver();
  solver->addRef();
  if (!solver->createImpl(description, frame, pose, ground)) {
    mm::mtl::safeRelease(solver);
    return nullptr;
  }
  return solver;
}

// Inferred helper: index of a bone of the skeleton, INVALID_BONE without a name; original name unknown.
static u16 unknown048(const anm::Skeleton *skeleton, const char *name) { return name != nullptr ? skeleton->getBoneID(name) : anm::Skeleton::INVALID_BONE; }

bool FootPlacementIKSolver::createImpl(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose, IKFootGroundInterface *ground) {
  m_description = description;
  bind(frame, pose);
  m_iKFootGroundInterface = ground;
  anm::FootPlacementIKSolver::Description desc;
  desc.hipBone = -1;
  desc.kneeBone = -1;
  desc.ankleBone = -1;
  desc.worldUpWS = mm::Vec3::unitY;
  desc.modelUpMS = mm::Vec3::unitY;
  desc.kneeAxisLS = mm::Vec3::zero;
  desc.cosMaxKneeAngle = -1.0f;
  desc.cosMinKneeAngle = 0.8f;
  desc.plantedAnkleHeightMS = 0.0f;
  desc.raisedAnkleHeightMS = 0.0f;
  desc.maxAnkleHeightMS = 0.7f;
  desc.minAnkleHeightMS = -0.1f;
  desc.unknown58 = 0.3f;
  desc.unknown60 = mm::Vec3::zero;
  desc.unknown70 = false;
  const anm::Skeleton *skeleton = unknown18->unknown18;
  desc.pSkeleton = skeleton;
  desc.hipBone = unknown048(skeleton, description.unknown00);
  if (desc.hipBone == -1) {
    return false;
  }

  desc.kneeBone = unknown048(skeleton, description.unknown08);
  if (desc.kneeBone == -1) {
    return false;
  }

  desc.ankleBone = unknown048(skeleton, description.unknown10);
  if (desc.ankleBone == -1) {
    return false;
  }

  u16 index = desc.ankleBone;
  unknown58 = index;
  m_qsTransform = unknown18->getBoneModelSpace(index);
  desc.worldUpWS = mm::Vec3::unitY;
  desc.modelUpMS = desc.worldUpWS;
  mm::Quat rotation = unknown18->getBoneModelSpace(desc.kneeBone).unknown10;
  mm::Quat::inverse(rotation);
  rotation.unknown006(mm::Vec3::unitX, desc.kneeAxisLS);
  desc.kneeAxisLS.unknown001();
  if (description.unknown25) {
    desc.kneeAxisLS = mm::Vec3(-desc.kneeAxisLS.x, -desc.kneeAxisLS.y, -desc.kneeAxisLS.z);
  }

  desc.cosMaxKneeAngle = cosf(description.unknown18 * mm::DEG_TO_RAD);
  desc.cosMinKneeAngle = cosf(description.unknown1c * mm::DEG_TO_RAD);
  const anm::QsTransform &ankle = unknown18->getBoneModelSpace(index);
  desc.minAnkleHeightMS = ankle.unknown00.y - 0.05f;
  buildDescFromParam(m_description.m_paramAdapter, &desc);
  mm::Vec3 target(ankle.unknown00.x, ankle.unknown00.y, ankle.unknown00.z);
  target.z += description.unknown20;
  mm::Quat ankleRotation = ankle.unknown10;
  mm::Quat::inverse(ankleRotation);
  ankleRotation.unknown006(target - mm::Vec3(ankle.unknown00.x, ankle.unknown00.y, ankle.unknown00.z), desc.unknown60);
  desc.unknown70 = description.unknown24;
  unknown20 = anm::FootPlacementIKSolver::create(desc, *Allocator::getProcAllocator());
  return true;
}

FootPlacementIKSolver::~FootPlacementIKSolver() {
  if (unknown20 != nullptr) {
    unknown20->release();
    unknown20 = nullptr;
  }
}

void FootPlacementIKSolver::solve(const UpdateInfo &info) {
  IKFootGroundInterface *ground = m_iKFootGroundInterface;
  if (ground != nullptr) {
    ground->m_planeRayCaster.bind(*ground);
    solveImpl(ground->m_planeRayCaster);
  } else {
    static Raycaster defaultRaycaster;
    solveImpl(defaultRaycaster);
  }
}

void FootPlacementIKSolver::solveImpl(anm::RaycastInterface &raycaster) {
  u16 ankleBone = unknown20->m_desc.ankleBone;
  anm::FootPlacementIKSolver::Input input;
  input.unknown00 = unknown18->getBoneModelSpace(ankleBone);
  const Transform &world = unknown10->unknown40;
  input.unknown30.unknown00 = mm::Vec4(world.unknown00, 1.0f);
  input.unknown30.unknown10 = world.unknown10;
  input.unknown30.unknown20 = mm::Vec4(mm::Vec3::unit, 1.0f);
  mm::Quat::mul(unknownb0, unknownc0).unknown006(mm::Vec3::unitY, input.unknown70);
  input.unknown60 = 0.0f;
  input.unknown80 = unknowna0.test(FLAG_UNKNOWN_0);
  input.pRaycastInterface = &raycaster;
  input.unknown90 = getRaycastUp();
  input.unknown94 = getRaycastDown();

  anm::FootPlacementIKSolver::Output output;
  unknown20->doFootPlacement(input, &output, unknown18);
  unknowna0.set(FLAG_UNKNOWN_1, output.unknown24);
  unknown60 = output.unknown00;
  unknowna0.set(FLAG_UNKNOWN_4, unknown20->unknowna0 >= 1.0f);
}

f32 FootPlacementIKSolver::getRaycastUp() const {
  if (unknowna0.test(FLAG_UNKNOWN_2)) {
    return unknowna4;
  }

  anm::FootPlacementIKSolver *solver = unknown20;
  const anm::QsTransform &ankle = unknown18->getBoneModelSpace(solver->m_desc.ankleBone);
  return __builtin_fmaxf(solver->m_desc.maxAnkleHeightMS - ankle.unknown00.y, 0.0f);
}

f32 FootPlacementIKSolver::getRaycastDown() const {
  if (unknowna0.test(FLAG_UNKNOWN_3)) {
    return unknowna8;
  }

  anm::FootPlacementIKSolver *solver = unknown20;
  const anm::QsTransform &ankle = unknown18->getBoneModelSpace(solver->m_desc.ankleBone);
  return __builtin_fmaxf(ankle.unknown00.y - solver->m_desc.minAnkleHeightMS, 0.0f) + 0.1f;
}

void FootPlacementIKSolver::setGroundAngle(const mm::Vec3 &angle) { unknownb0 = mm::unknown005(angle); }

void FootPlacementIKSolver::drawDebug() {
  if (unknowna0.test(FLAG_UNKNOWN_1)) {
    mm::Vec3 position = unknown60;
    mm::Mat44 matrix;
    matrix.unknown007(position);
    debug::drawAxis(matrix, 1.0f);
  }
}

void buildDescFromParam(ParamAdapter &param, anm::FootPlacementIKSolver::Description *description) {
  const FootPlacementIKSolver::Param *data = param.get<FootPlacementIKSolver::Param>();
  if (data != nullptr) {
    description->maxAnkleHeightMS = data->unknown00;
    description->raisedAnkleHeightMS = description->minAnkleHeightMS + data->unknown04;
    description->plantedAnkleHeightMS = description->minAnkleHeightMS + data->unknown08;
  }
}

const mm::mtl::RTTI *FootPlacementIKSolver::getRTTI() const { return &m_rtti; }

} // namespace fw

template void mm::mtl::FixedVector<mm::mtl::IntrusivePtr<fw::FootPlacementIKSolver>, 6>::resize(size_t, const mm::mtl::IntrusivePtr<fw::FootPlacementIKSolver> &);
