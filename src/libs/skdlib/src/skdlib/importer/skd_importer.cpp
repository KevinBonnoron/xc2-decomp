// Original file name from the game string C:/Monolithsoft/BF2/prog/libs/skdlib/src/skdlib/importer/skd_importer.cpp.
#include <algorithm>
#include <new>
#include <stdlib.h>
#include <string.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_array.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_xml_interface.h"
#include "bin/bin_binary_resolver.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"    // IWYU pragma: keep
#include "skd/skd_dynamics.h" // IWYU pragma: keep
#include "types.h"

// The game's copy belongs to anmlib, whose unit is not written; the one compiled here does not match.
extern template void mm::mtl::Vector<mm::mtl::FixStr<32>>::resize(size_t);

namespace skd {

// Inferred helper: copies a string into a block that the resource owns; original name unknown.
static inline void unknown002(const char *&result, const char *string, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics) {
  u32 length = strlen(string) + 1;
  char *buffer = static_cast<char *>(allocator->allocate(length, 8));
  memcpy(buffer, string, length);
  result = buffer;
  dynamics->unknown28.push_back(buffer);
}

// Inferred helper: the rotation of the matrix; original name unknown.
static inline mm::Quat unknown003(const mm::Mat44 &matrix) {
  mm::Quat rotation;
  mm::unknown004(rotation, matrix);
  return mm::Quat(rotation);
}

// Inferred helper: points the array at the elements; original name unknown.
template <typename T> static inline void unknown004(anm::Array<T> &array, T *elements, u32 size) {
  array.m_pElements = elements;
  array.m_size = size;
}

// Inferred helper: hands the elements of a vector to the resource; original name unknown.
template <typename T> static inline void unknown005(anm::Array<T> &array, mm::mtl::Vector<T> &vector, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics) {
  u32 num = vector.size();
  if (num == 0) {
    unknown004<T>(array, nullptr, 0);
  } else {
    T *elements = static_cast<T *>(allocator->allocate(num * sizeof(T), alignof(T)));
    unknown004(array, elements, num);
    dynamics->unknown28.push_back(elements);
    std::copy(vector.begin(), vector.end(), array.begin());
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: reads one row of the matrix from the parsed array, user setResCollision (1.0.0: 0x710097570c). Forms tried: nested loops (474 instructions against
// 610), one loop per row (633), a function taking the row as a parameter (393); the twelve lines written out match, but ruling 8 refuses the repetition while a helper
// matches. A template: each row is then a function of its own with one caller, which is inlined; a shared function is not.
template <u32 row> static inline void readMatrixRow(mm::Mat44 &matrix, const mm::mtl::Vector<mm::mtl::FixStr<32>> &array) {
  matrix.rows[row][0] = atof(array[row * 4].c_str());
  matrix.rows[row][1] = atof(array[row * 4 + 1].c_str());
  matrix.rows[row][2] = atof(array[row * 4 + 2].c_str());
  matrix.rows[row][3] = atof(array[row * 4 + 3].c_str());
}

DynamicResDynamics *DynamicsImporter::importXML(const char *path, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator) {
  if (!xml.parseXML(path)) {
    return nullptr;
  }
  anm::ElementHandle hRoot = xml.getRootElement();
  anm::ElementHandle hVersion = xml.getFirstChildElement(hRoot, "version");
  if (hVersion.pImpl == nullptr || strcmp(xml.getText(hVersion), "1.0") != 0) {
    return nullptr;
  }
  DynamicResDynamics *dynamics = new (allocator->allocate(sizeof(DynamicResDynamics), 8)) DynamicResDynamics(allocator);

  anm::ElementHandle hCollisionGroup = xml.getFirstChildElement(hRoot, "collision_group");
  if (hCollisionGroup.pImpl != nullptr) {
    dynamics->unknown18 = static_cast<ResCollisionArray *>(allocator->allocate(sizeof(ResCollisionArray), alignof(ResCollisionArray)));
    dynamics->unknown28.push_back(dynamics->unknown18);
    // The sphere, capsule, plane and solver blocks repeat the body of unknown005 (ruling 8): calling it gives 2186 instructions instead of 2188 for any one of them,
    // 2180 for all four.
    {
      mm::mtl::Vector<ResCollisionShpere> spheres(allocator);
      for (anm::ElementHandle hCollision = xml.getFirstChildElement(hCollisionGroup, "col_sphere"); hCollision.pImpl != nullptr; hCollision = xml.getNextSiblingElement(hCollision, "col_sphere")) {
        ResCollisionShpere sphere;
        sphere.unknown00 = 0;
        setResCollision(hCollision, xml, allocator, dynamics, &sphere);
        sphere.unknown40 = atof(xml.getAttribute("radius", hCollision));
        spheres.push_back(sphere);
      }
      u32 num = spheres.size();
      if (num == 0) {
        unknown004<ResCollisionShpere>(dynamics->unknown18->unknown00, nullptr, 0);
      } else {
        ResCollisionShpere *elements = static_cast<ResCollisionShpere *>(allocator->allocate(num * sizeof(ResCollisionShpere), alignof(ResCollisionShpere)));
        unknown004(dynamics->unknown18->unknown00, elements, num);
        dynamics->unknown28.push_back(elements);
        std::copy(spheres.begin(), spheres.end(), dynamics->unknown18->unknown00.begin());
      }
    }
    {
      mm::mtl::Vector<ResCollisionCapsule> capsules(allocator);
      for (anm::ElementHandle hCollision = xml.getFirstChildElement(hCollisionGroup, "col_capsule"); hCollision.pImpl != nullptr; hCollision = xml.getNextSiblingElement(hCollision, "col_capsule")) {
        ResCollisionCapsule capsule;
        capsule.unknown00 = 1;
        setResCollision(hCollision, xml, allocator, dynamics, &capsule);
        capsule.unknown40 = atof(xml.getAttribute("radius", hCollision));
        capsule.unknown44 = atof(xml.getAttribute("height", hCollision));
        capsules.push_back(capsule);
      }
      u32 num = capsules.size();
      if (num == 0) {
        unknown004<ResCollisionCapsule>(dynamics->unknown18->unknown10, nullptr, 0);
      } else {
        ResCollisionCapsule *elements = static_cast<ResCollisionCapsule *>(allocator->allocate(num * sizeof(ResCollisionCapsule), alignof(ResCollisionCapsule)));
        unknown004(dynamics->unknown18->unknown10, elements, num);
        dynamics->unknown28.push_back(elements);
        std::copy(capsules.begin(), capsules.end(), dynamics->unknown18->unknown10.begin());
      }
    }
    {
      mm::mtl::Vector<ResCollisionPlane> planes(allocator);
      for (anm::ElementHandle hCollision = xml.getFirstChildElement(hCollisionGroup, "col_plane"); hCollision.pImpl != nullptr; hCollision = xml.getNextSiblingElement(hCollision, "col_plane")) {
        ResCollisionPlane plane;
        plane.unknown00 = 2;
        setResCollision(hCollision, xml, allocator, dynamics, &plane);
        planes.push_back(plane);
      }
      u32 num = planes.size();
      if (num == 0) {
        unknown004<ResCollisionPlane>(dynamics->unknown18->unknown20, nullptr, 0);
      } else {
        ResCollisionPlane *elements = static_cast<ResCollisionPlane *>(allocator->allocate(num * sizeof(ResCollisionPlane), alignof(ResCollisionPlane)));
        unknown004(dynamics->unknown18->unknown20, elements, num);
        dynamics->unknown28.push_back(elements);
        std::copy(planes.begin(), planes.end(), dynamics->unknown18->unknown20.begin());
      }
    }
  } else {
    dynamics->unknown18 = nullptr;
  }

  // Without a solver_group, unknown20 stays unset as in the game (decision 62): the cbz at 0x7100977268 returns without the only store, 0x7100977288. Setting it to
  // nullptr gives 2190 instructions instead of 2188.
  anm::ElementHandle hSolverGroup = xml.getFirstChildElement(hRoot, "solver_group");
  if (hSolverGroup.pImpl != nullptr) {
    dynamics->unknown20 = static_cast<anm::Array<ResSolver> *>(allocator->allocate(sizeof(anm::Array<ResSolver>), alignof(anm::Array<ResSolver>)));
    dynamics->unknown28.push_back(dynamics->unknown20);
    mm::mtl::Vector<ResSolver> solvers(allocator);
    anm::ElementHandle hSolver = xml.getFirstChildElement(hSolverGroup, "solver");
    while (hSolver.pImpl != nullptr) {
      mm::mtl::Vector<ResNode> nodes(allocator);
      anm::SerialiseArg arg;
      ResSolver solver(arg);
      unknown002(solver.unknown00, xml.getAttribute("name", hSolver), allocator, dynamics);
      {
        anm::ElementHandle hNodeGroup = xml.getFirstChildElement(hSolver, "node_group");
// __LINE__ must be 484 as in the original file: it is the line argument of the assert.
#line 484
        MM_ASSERT(hNodeGroup.pImpl);
        for (anm::ElementHandle hNode = xml.getFirstChildElement(hNodeGroup, "node"); hNode.pImpl != nullptr; hNode = xml.getNextSiblingElement(hNode, "node")) {
          ResNode node;
          unknown002(node.unknown00, xml.getAttribute("name", hNode), allocator, dynamics);
          unknown002(node.unknown08, xml.getAttribute("bind_joint", hNode), allocator, dynamics);
          node.unknown10 = atof(xml.getAttribute("restoreMS", hNode));
          node.unknown14 = atof(xml.getAttribute("restoreLS", hNode));
          node.unknown18 = atof(xml.getAttribute("damping", hNode));
          node.unknown1c = atof(xml.getAttribute("powergain", hNode));
          node.unknown20 = atof(xml.getAttribute("mass", hNode));
          node.unknown24 = atoi(xml.getAttribute("fix", hNode)) != 0;
          nodes.push_back(node);
        }
        unknown005(solver.unknown08, nodes, allocator, dynamics);
      }
      {
        mm::mtl::Vector<ResNodeCollision> nodeCollisions(allocator);
        anm::ElementHandle hConstraintGroup = xml.getFirstChildElement(hSolver, "constraint_group");
// __LINE__ must be 569 as in the original file: it is the line argument of the assert.
#line 569
        MM_ASSERT(hConstraintGroup.pImpl);
        mm::mtl::Vector<ResStickConstraint> stickConstraints(allocator);
        anm::ElementHandle hConstraint;
        for (hConstraint = xml.getFirstChildElement(hConstraintGroup, "stick_constraint"); hConstraint.pImpl != nullptr; hConstraint = xml.getNextSiblingElement(hConstraint, "stick_constraint")) {
          ResStickConstraint constraint;
          setResConstraint(hConstraint, xml, allocator, dynamics, solver, &constraint, &nodeCollisions);
          constraint.unknown10.unknown00 = static_cast<f32>(atof(xml.getAttribute("angle", hConstraint))) * mm::DEG_TO_RAD;
          constraint.unknown10.unknown04 = atoi(xml.getAttribute("use_limit", hConstraint)) != 0;
          stickConstraints.push_back(constraint);
        }
        mm::mtl::Vector<ResSpringConstraint> springConstraints(allocator);
        for (hConstraint = xml.getFirstChildElement(hConstraintGroup, "spring_constraint"); hConstraint.pImpl != nullptr; hConstraint = xml.getNextSiblingElement(hConstraint, "spring_constraint")) {
          ResSpringConstraint constraint;
          setResConstraint(hConstraint, xml, allocator, dynamics, solver, &constraint, &nodeCollisions);
          constraint.unknown10 = atof(xml.getAttribute("spring", hConstraint));
          constraint.unknown14 = atof(xml.getAttribute("extendMax", hConstraint));
          constraint.unknown18 = atof(xml.getAttribute("shrinkMax", hConstraint));
          springConstraints.push_back(constraint);
        }
        mm::mtl::Vector<ResHingeConstraint> hingeConstraints(allocator);
        for (hConstraint = xml.getFirstChildElement(hConstraintGroup, "hinge_constraint"); hConstraint.pImpl != nullptr; hConstraint = xml.getNextSiblingElement(hConstraint, "hinge_constraint")) {
          ResHingeConstraint constraint;
          setResConstraint(hConstraint, xml, allocator, dynamics, solver, &constraint, &nodeCollisions);
          {
            const char *text = xml.getText(hConstraint);
            mm::mtl::Vector<mm::mtl::FixStr<32>> axis(allocator);
            axis.resize(3);
            anm::parseArrayStr(text, &axis);
            constraint.unknown10 = mm::Vec4(atof(axis[0].c_str()), atof(axis[1].c_str()), atof(axis[2].c_str()), 1.0f);
          }
          constraint.unknown20.unknown00 = static_cast<f32>(atof(xml.getAttribute("angle", hConstraint))) * mm::DEG_TO_RAD;
          constraint.unknown20.unknown04 = atoi(xml.getAttribute("use_limit", hConstraint)) != 0;
          hingeConstraints.push_back(constraint);
        }
        unknown005(solver.unknown18, nodeCollisions, allocator, dynamics);
        unknown005(solver.unknown28, stickConstraints, allocator, dynamics);
        unknown005(solver.unknown38, springConstraints, allocator, dynamics);
        unknown005(solver.unknown48, hingeConstraints, allocator, dynamics);
      }
      solvers.push_back(solver);
      hSolver = xml.getNextSiblingElement(hSolver, "solver");
    }
    u32 num = solvers.size();
    if (num == 0) {
      unknown004<ResSolver>((*dynamics->unknown20), nullptr, 0);
    } else {
      ResSolver *elements = static_cast<ResSolver *>(allocator->allocate(num * sizeof(ResSolver), alignof(ResSolver)));
      unknown004((*dynamics->unknown20), elements, num);
      dynamics->unknown28.push_back(elements);
      std::copy(solvers.begin(), solvers.end(), (*dynamics->unknown20).begin());
    }
  }
  return dynamics;
}

ResDynamics *DynamicsImporter::import(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "SKDY", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 2) {
    return nullptr;
  }
  anm::SerialiseArg arg;
  return new (binary->unknown08) ResDynamics(arg);
}

bool DynamicsImporter::restore(void *data) { return bin::BinaryResolver::restore(data); }

void setResCollision(anm::ElementHandle element, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics, ResCollision *collision) {
  unknown002(collision->unknown08, xml.getAttribute("name", element), allocator, dynamics);
  unknown002(collision->unknown10, xml.getAttribute("bind_joint", element), allocator, dynamics);
  collision->unknown18 = atoi(xml.getAttribute("col_type", element));

  const char *text = xml.getText(element);
  mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
  array.resize(16);
  anm::parseArrayStr(text, &array);
  mm::Mat44 matrix;
  readMatrixRow<0>(matrix, array);
  readMatrixRow<1>(matrix, array);
  readMatrixRow<2>(matrix, array);
  collision->unknown20 = mm::Vec4(atof(array[12].c_str()), atof(array[13].c_str()), atof(array[14].c_str()), atof(array[15].c_str()));
  collision->unknown20.w = 1.0f;
  mm::Quat rotation = unknown003(matrix);
  collision->unknown30 = rotation;
}

void setResConstraint(anm::ElementHandle element, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics, const ResSolver &resSolver, ResConstraint *constraint,
                      mm::mtl::Vector<ResNodeCollision> *nodeCollisions) {
  unknown002(constraint->unknown00, xml.getAttribute("name", element), allocator, dynamics);
  constraint->unknown08 = atof(xml.getAttribute("distance", element));
  // The node search is written twice: a shared helper (returning the index, or writing the member) gives 411 instructions instead of 412.
  const char *node0 = xml.getAttribute("bind_node0", element);
  auto it0 = std::find_if(resSolver.unknown08.begin(), resSolver.unknown08.end(), [node0](const ResNode &node) { return strcmp(node0, node.unknown00) == 0; });
  if (it0 != resSolver.unknown08.end()) {
    constraint->unknown0c = it0 - resSolver.unknown08.begin();
  } else {
    constraint->unknown0c = 0xffff;
  }
  const char *node1 = xml.getAttribute("bind_node1", element);
  auto it1 = std::find_if(resSolver.unknown08.begin(), resSolver.unknown08.end(), [node1](const ResNode &node) { return strcmp(node1, node.unknown00) == 0; });
  if (it1 != resSolver.unknown08.end()) {
    constraint->unknown0e = it1 - resSolver.unknown08.begin();
  } else {
    constraint->unknown0e = 0xffff;
  }
  u32 divCount = atoi(xml.getAttribute("div_count", element));
  f32 radius = atof(xml.getAttribute("radius", element));
  u32 createStart = atoi(xml.getAttribute("create_start", element));
  u32 createEnd = atoi(xml.getAttribute("create_end", element));
  u32 mask = atoi(xml.getAttribute("mask", element));
  if (divCount != 0) {
    if (createStart != 0) {
      nodeCollisions->push_back({constraint->unknown0c, constraint->unknown0e, 0.0f, radius, mask});
    }
    for (u32 i = 1; i < divCount; ++i) {
      nodeCollisions->push_back({constraint->unknown0c, constraint->unknown0e, 1.0f / divCount * i, radius, mask});
    }
    if (createEnd != 0) {
      nodeCollisions->push_back({constraint->unknown0c, constraint->unknown0e, 1.0f, radius, mask});
    }
  }
}

} // namespace skd

template void mm::mtl::Vector<skd::ResSolver>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionShpere>::push_back(const skd::ResCollisionShpere &);
template void mm::mtl::Vector<skd::ResCollisionCapsule>::push_back(const skd::ResCollisionCapsule &);
template void mm::mtl::Vector<skd::ResCollisionPlane>::push_back(const skd::ResCollisionPlane &);
template void mm::mtl::Vector<skd::ResHingeConstraint>::push_back(const skd::ResHingeConstraint &);
template void mm::mtl::Vector<skd::ResNodeCollision>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionShpere>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionCapsule>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResCollisionPlane>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResNode>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResStickConstraint>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResSpringConstraint>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ResHingeConstraint>::expand(size_t, size_t);
