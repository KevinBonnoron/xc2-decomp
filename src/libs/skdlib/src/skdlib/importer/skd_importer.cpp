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
  matrix.rows[0][0] = atof(array[0].c_str());
  matrix.rows[0][1] = atof(array[1].c_str());
  matrix.rows[0][2] = atof(array[2].c_str());
  matrix.rows[0][3] = atof(array[3].c_str());
  matrix.rows[1][0] = atof(array[4].c_str());
  matrix.rows[1][1] = atof(array[5].c_str());
  matrix.rows[1][2] = atof(array[6].c_str());
  matrix.rows[1][3] = atof(array[7].c_str());
  matrix.rows[2][0] = atof(array[8].c_str());
  matrix.rows[2][1] = atof(array[9].c_str());
  matrix.rows[2][2] = atof(array[10].c_str());
  matrix.rows[2][3] = atof(array[11].c_str());
  collision->unknown20 = mm::Vec4(atof(array[12].c_str()), atof(array[13].c_str()), atof(array[14].c_str()), atof(array[15].c_str()));
  collision->unknown20.w = 1.0f;
  mm::Quat rotation = unknown003(matrix);
  collision->unknown30 = rotation;
}

void setResConstraint(anm::ElementHandle element, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics, const ResSolver &resSolver, ResConstraint *constraint,
                      mm::mtl::Vector<ResNodeCollision> *nodeCollisions) {
  unknown002(constraint->unknown00, xml.getAttribute("name", element), allocator, dynamics);
  constraint->unknown08 = atof(xml.getAttribute("distance", element));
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
