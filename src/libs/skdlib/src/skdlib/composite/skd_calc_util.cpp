// Original file name from the game string C:/Monolithsoft/BF2/prog/libs/skdlib/src/skdlib/composite/skd_calc_util.cpp.
#include <float.h>
#include <math.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_array.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/vector.h"
#include "skd/skd_collision_object.h"
#include "skd/skd_dynamics.h"
#include "types.h"

namespace anm {
class JobQueue;
} // namespace anm

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace skd {
struct DetectInfoBuffer;

bool CalcUtil::initNodes(anm::Pose &pose, NodeArray *nodes) {
  const anm::Skeleton *skeleton = pose.unknown18;
  bool result = true;
  u32 count = nodes->unknown10.size();
  for (u32 i = 0; i < count; i++) {
    const ResNode &resNode = (*nodes->unknown00)[i];
    Node &node = nodes->unknown10[i];
    const char *name = resNode.unknown08;
    u16 bone = anm::Skeleton::INVALID_BONE;
    if (name != nullptr) {
      bone = skeleton->getBoneID(name);
    }
    if (bone == anm::Skeleton::INVALID_BONE) {
      result = false;
      node.unknown00 = mm::Vec3::zero;
      node.unknown10 = mm::Quat::identity;
      node.unknown50 = mm::Vec3::zero;
      node.unknown20 = mm::Vec3::zero;
      node.unknown60 = mm::Vec3::zero;
      node.unknown70 = mm::Vec3::zero;
      node.unknown80 = mm::Vec3::zero;
      node.unknown90 = mm::Vec3::zero;
      node.unknown30 = mm::Vec3::zero;
      node.unknown40 = mm::Quat::identity;
      node.unknowna0 = anm::Skeleton::INVALID_BONE;
      continue;
    }
    const anm::QsTransform &transform = pose.getBoneModelSpace(bone);
    const anm::QsTransform &localTransform = pose.getBoneLocalSpace(bone);
    node.unknown00 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
    node.unknown10 = transform.unknown10;
    node.unknown70 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
    node.unknown80 = mm::Vec3(localTransform.unknown00.x, localTransform.unknown00.y, localTransform.unknown00.z);
    node.unknown50 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
    node.unknown20 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
    u16 parent = skeleton->unknown20[bone];
    if (parent == anm::Skeleton::INVALID_BONE) {
      node.unknown30 = mm::Vec3::zero;
      node.unknown40 = mm::Quat::identity;
    } else {
      const anm::QsTransform &parentTransform = pose.getBoneModelSpace(parent);
      node.unknown30 = mm::Vec3(parentTransform.unknown00.x, parentTransform.unknown00.y, parentTransform.unknown00.z);
      node.unknown40 = parentTransform.unknown10;
    }
    node.unknown60 = mm::Vec3::zero;
    node.unknowna0 = bone;
  }
  return result;
}

void CalcUtil::addForceTransform(const NodeArray &nodes, mm::mtl::Vector<mm::Vec3> *forces) {
  u32 count = nodes.unknown10.size();
  for (u32 i = 0; i < count; i++) {
    const ResNode &resNode = (*nodes.unknown00)[i];
    const Node &node = nodes.unknown10[i];
    mm::Vec3 offset = node.unknown00 - node.unknown30;
    mm::Quat inverse = mm::Quat::unknown002(mm::Quat(node.unknown40));
    mm::Vec3 local = inverse.rotate(offset);
    mm::Vec3 delta = (node.unknown80 - local) * resNode.unknown14;
    mm::Vec3 force = node.unknown40.rotate(delta);
    (*forces)[i] += force;
  }
  for (u32 i = 0; i < count; i++) {
    const ResNode &resNode = (*nodes.unknown00)[i];
    const Node &node = nodes.unknown10[i];
    mm::Vec3 delta = (node.unknown70 - node.unknown00) * resNode.unknown10;
    (*forces)[i] += delta;
  }
}

void CalcUtil::applyAccel(mm::mtl::Vector<mm::Vec3> &forces, NodeArray *nodes) {
  u32 count = nodes->unknown10.size();
  for (u32 i = 0; i < count; i++) {
    const ResNode &resNode = (*nodes->unknown00)[i];
    Node &node = nodes->unknown10[i];
    node.unknown60 = forces[i] * (1.0f / resNode.unknown20);
  }
}

#line 229
void CalcUtil::integrate(f32 prevDeltaTime, f32 deltaTime, NodeArray *nodes) {
  MM_ASSERT(prevDeltaTime > 1.1920928955078125e-07F);
  u32 count = nodes->unknown10.size();
  f32 deltaTimeSquared = deltaTime * deltaTime;
  f32 ratio = deltaTime / prevDeltaTime;
  for (u32 i = 0; i < count; i++) {
    const ResNode &resNode = (*nodes->unknown00)[i];
    Node &node = nodes->unknown10[i];
    if ((resNode.unknown24 & 1) == 0) {
      node.unknown50 = node.unknown00 + (node.unknown00 - node.unknown20) * (1.0f - resNode.unknown18) * ratio + node.unknown60 * deltaTimeSquared;
    } else {
      node.unknown50 = node.unknown70;
    }
  }
}

void CalcUtil::detectCollision(const CollionArray &collisions, NodeArray *nodes) {
  const anm::Array<ResNodeCollision> &nodeCollisions = *nodes->unknown08;
  const ResNodeCollision *end = nodeCollisions.m_pElements + nodeCollisions.size();
  for (const ResNodeCollision *it = nodeCollisions.m_pElements; it != end; it++) {
    const ResNodeCollision &nodeCollision = *it;
    // The game (CalcUtil::detectCollision, 0x7100980968) indexes both resource nodes (with the anm::Array asserts) and ignores them, then passes mask 0.
    MM_VERIFY((*nodes->unknown00)[nodeCollision.unknown00]);
    MM_VERIFY((*nodes->unknown00)[nodeCollision.unknown02]);
    detectCollisionSpheres(nodeCollision, collisions, 0, nodes);
    detectCollisionCapsules(nodeCollision, collisions, 0, nodes);
    detectCollisionPlanes(nodeCollision, collisions, 0, nodes);
  }
}

// Inferred role: shared body of the three detect functions, which are identical apart from the shape container; original
// name unknown. Numbered 002 because skd::unknown001 is the layout struct in skd_collision_object.h.
template <typename ShapeArray> static void unknown002(const ResNodeCollision &nodeCollision, const ShapeArray &shapes, u32 mask, NodeArray *nodes) {
  for (const auto &shape : shapes) {
    if ((nodeCollision.unknown0c & (1u << shape.unknown00->unknown18)) == 0) {
      continue;
    }
    Node &node0 = nodes->unknown10[nodeCollision.unknown00];
    Node &node1 = nodes->unknown10[nodeCollision.unknown02];
    mm::Vec3 position = node0.unknown50 * (1.0f - nodeCollision.unknown04) + node1.unknown50 * nodeCollision.unknown04;
    mm::Vec3 normal;
    if (!shape.detect(nodeCollision.unknown08, position, &normal)) {
      continue;
    }
    if ((mask & 1) == 0) {
      node0.unknown50 += normal * (1.0f - nodeCollision.unknown04);
    }
    if ((mask & 2) == 0) {
      node1.unknown50 += normal * nodeCollision.unknown04;
    }
  }
}

void detectCollisionSpheres(const ResNodeCollision &nodeCollision, const CollionArray &collisions, u32 mask, NodeArray *nodes) { unknown002(nodeCollision, collisions.unknown08, mask, nodes); }

void detectCollisionCapsules(const ResNodeCollision &nodeCollision, const CollionArray &collisions, u32 mask, NodeArray *nodes) { unknown002(nodeCollision, collisions.unknown30, mask, nodes); }

void detectCollisionPlanes(const ResNodeCollision &nodeCollision, const CollionArray &collisions, u32 mask, NodeArray *nodes) { unknown002(nodeCollision, collisions.unknown58, mask, nodes); }

void CalcUtil::cacheNode(anm::Pose &pose, NodeArray *nodes) {
  const anm::Skeleton *skeleton = pose.unknown18;
  u32 count = nodes->unknown10.size();
  for (u32 i = 0; i < count; i++) {
    Node &node = nodes->unknown10[i];
    const anm::QsTransform &transform = pose.getBoneModelSpace(node.unknowna0);
    node.unknown70 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
    const anm::QsTransform &localTransform = pose.getBoneLocalSpace(node.unknowna0);
    node.unknown80 = mm::Vec3(localTransform.unknown00.x, localTransform.unknown00.y, localTransform.unknown00.z);
    u16 parent = skeleton->unknown20[node.unknowna0];
    if (parent != anm::Skeleton::INVALID_BONE) {
      const anm::QsTransform &parentTransform = pose.getBoneModelSpace(parent);
      node.unknown90 = mm::Vec3(transform.unknown00.x - parentTransform.unknown00.x, transform.unknown00.y - parentTransform.unknown00.y, transform.unknown00.z - parentTransform.unknown00.z);
      if (node.unknown90.unknown003()) {
        node.unknown90 = -mm::Vec3::unitY;
      } else {
        node.unknown90.unknown001();
      }
    } else {
      // By component: `= -mm::Vec3::unitY` as above pairs the stores of x and y (155 instructions against 156).
      mm::Vec3 up = mm::Vec3::unitY;
      node.unknown90.x = -up.x;
      node.unknown90.y = -up.y;
      node.unknown90.z = -up.z;
    }
  }
}

void CalcUtil::writeBackNode(anm::Pose &pose, NodeArray *nodes) {
  const anm::Skeleton *skeleton = pose.unknown18;
  u32 count = nodes->unknown10.size();
  for (u32 i = 0; i < count; i++) {
    Node &node = nodes->unknown10[i];
    u16 bone = node.unknowna0;
    node.unknown20 = node.unknown00;
    node.unknown00 = node.unknown50;
    u16 modelBone = skeleton->unknown20[bone];
    if (modelBone != anm::Skeleton::INVALID_BONE) {
      const anm::QsTransform &transform = pose.getBoneModelSpace(modelBone);
      node.unknown30 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
      node.unknown40 = transform.unknown10;
    }
  }
}

void CalcUtil::applyPose(NodeArray &nodes, anm::Pose *pose) {
  const anm::Skeleton *skeleton = pose->unknown18;
  u32 count = nodes.unknown10.size();
  for (u32 i = 1; i < count; i++) {
    Node &node = nodes.unknown10[i];
    anm::QsTransform transform = pose->getBoneModelSpace(node.unknowna0);
    transform.unknown00 = mm::Vec4(node.unknown50, 1.0f);
    u16 parent = skeleton->unknown20[node.unknowna0];
    if (parent != anm::Skeleton::INVALID_BONE) {
      mm::Vec3 axis = node.unknown90;
      axis.unknown001();
      const anm::QsTransform &parentTransform = pose->getBoneModelSpace(parent);
      mm::Vec3 direction = node.unknown50 - mm::Vec3(parentTransform.unknown00.x, parentTransform.unknown00.y, parentTransform.unknown00.z);
      if (direction.unknown003()) {
        direction = axis;
      } else {
        direction.unknown001();
      }
      mm::Quat rotation;
      anm::TransformUtil::calcShortestRotation(axis, direction, &rotation);
      transform.unknown10 = mm::Quat::mul(transform.unknown10, rotation);
      node.unknown10 = transform.unknown10;
    }
    pose->setBoneModelSpace(node.unknowna0, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_0);
  }
}

void CalcUtil::blendNode(f32 weight, NodeArray *nodes) {
  u32 count = nodes->unknown10.size();
  for (u32 i = 0; i < count; i++) {
    Node &node = nodes->unknown10[i];
    node.unknown50 = node.unknown50 * (1.0f - weight) + node.unknown70 * weight;
  }
}

void CalcUtil::addForceSpring(const NodeArray &nodes, const anm::Array<ResSpringConstraint> &constraints, mm::mtl::Vector<mm::Vec3> *forces) {
  u32 count = constraints.size();
  for (u32 i = 0; i < count; i++) {
    const ResSpringConstraint &constraint = constraints[i];
    const Node &node0 = nodes.unknown10[constraint.unknown0c];
    const Node &node1 = nodes.unknown10[constraint.unknown0e];
    mm::Vec3 direction = node0.unknown00 - node1.unknown00;
    f32 distance = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    if (distance > FLT_EPSILON) {
      direction *= 1.0f / distance;
    }
    mm::Vec3 impulse = direction * ((distance - constraint.unknown08) * constraint.unknown10);
    (*forces)[constraint.unknown0c] -= impulse;
    (*forces)[constraint.unknown0e] += impulse;
  }
}

// Inferred role: rotation about an axis, normalised here, by an angle; original name unknown. Used by limitCone (0x710097f70c) and limitHinge (0x7100980478); the
// normalisation is written out because Vec3::unknown001, unknown002 and unknown006 each swap the operands of one component product (measured).
static mm::Quat unknown003(mm::Vec3 axis, f32 angle) {
  f32 length = sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
  mm::Vec3 unit;
  if (length <= 0.000001f) {
    unit = mm::Vec3::zero;
  } else {
    unit.x = axis.x * (1.0f / length);
    unit.y = axis.y * (1.0f / length);
    unit.z = axis.z * (1.0f / length);
  }
  f32 sine = sinf(angle * 0.5f);
  f32 cosine = cosf(angle * 0.5f);
  mm::Quat rotation = {unit.x * sine, unit.y * sine, unit.z * sine, cosine};
  return rotation;
}

void limitCone(const ResConstraint &constraint, const ResConeLimit &limit, NodeArray *nodes) {
  if ((limit.unknown04 & 1) != 0) {
    MM_VERIFY((*nodes->unknown00)[constraint.unknown0c]);
    if (((*nodes->unknown00)[constraint.unknown0e].unknown24 & 1) == 0) {
      Node &node0 = nodes->unknown10[constraint.unknown0c];
      Node &node1 = nodes->unknown10[constraint.unknown0e];
      mm::Vec3 direction = node1.unknown50 - node0.unknown50;
      f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
      if (length > FLT_EPSILON) {
        direction *= 1.0f / length;
      }
      f32 limitCosine = cosf(limit.unknown00);
      mm::Vec3 rest = node1.unknown90;
      if (direction.unknown005(rest) < limitCosine) {
        mm::Vec3 axis;
        axis.unknown004(rest, direction);
        if (axis.unknown003()) {
          axis.unknown004(rest, mm::Vec3::unitZ);
          if (axis.unknown003()) {
            axis.unknown004(rest, mm::Vec3::unitX);
          }
        }
        axis.unknown001();
        mm::Quat rotation = unknown003(axis, limit.unknown00);
        node1.unknown50 = node0.unknown50 + rotation.rotate(rest) * length;
      }
    }
  }
}

void limitDistance(const ResConstraint &constraint, NodeArray *nodes) {
  const ResNode &resNode0 = (*nodes->unknown00)[constraint.unknown0c];
  const ResNode &resNode1 = (*nodes->unknown00)[constraint.unknown0e];
  Node &node0 = nodes->unknown10[constraint.unknown0c];
  Node &node1 = nodes->unknown10[constraint.unknown0e];
  mm::Vec3 direction = node0.unknown50 - node1.unknown50;
  f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  if (length > FLT_EPSILON) {
    direction *= 1.0f / length;
  }
  bool fixed0 = (resNode0.unknown24 & 1) != 0;
  bool fixed1 = (resNode1.unknown24 & 1) != 0;
  if (!fixed0 || !fixed1) {
    direction *= length - constraint.unknown08;
    if (fixed1) {
      node0.unknown50 -= direction;
    } else if (fixed0) {
      node1.unknown50 += direction;
    } else {
      direction *= 0.5f;
      node0.unknown50 -= direction;
      node1.unknown50 += direction;
    }
  }
}

void CalcUtil::applySpringConstraints(const anm::Array<ResSpringConstraint> &constraints, NodeArray *nodes) {
  u32 count = constraints.size();
  for (u32 i = 0; i < count; i++) {
    const ResSpringConstraint &constraint = constraints[i];
    const ResNode &resNode0 = (*nodes->unknown00)[constraint.unknown0c];
    const ResNode &resNode1 = (*nodes->unknown00)[constraint.unknown0e];
    Node &node0 = nodes->unknown10[constraint.unknown0c];
    Node &node1 = nodes->unknown10[constraint.unknown0e];
    mm::Vec3 direction = node0.unknown50 - node1.unknown50;
    f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    if (length > FLT_EPSILON) {
      direction *= 1.0f / length;
    }
    f32 amount = mm::clamp(length - constraint.unknown08, -constraint.unknown18, constraint.unknown10);
    bool fixed0 = (resNode0.unknown24 & 1) != 0;
    bool fixed1 = (resNode1.unknown24 & 1) != 0;
    if (!fixed0 || !fixed1) {
      if (fixed1) {
        node0.unknown50 -= direction * amount;
      } else if (fixed0) {
        node1.unknown50 += direction * amount;
      } else {
        mm::Vec3 half = direction * (amount * 0.5f);
        node0.unknown50 -= half;
        node1.unknown50 += half;
      }
    }
  }
}

void limitHinge(const ResHingeConstraint &constraint, NodeArray *nodes) {
  MM_VERIFY((*nodes->unknown00)[constraint.unknown0c]);
  if (((*nodes->unknown00)[constraint.unknown0e].unknown24 & 1) == 0) {
    Node &node0 = nodes->unknown10[constraint.unknown0c];
    Node &node1 = nodes->unknown10[constraint.unknown0e];
    mm::Vec3 axis = node1.unknown40.rotate(mm::Vec3(constraint.unknown10.x, constraint.unknown10.y, constraint.unknown10.z));
    f32 distance = (node1.unknown50 - node0.unknown50).unknown005(axis);
    node1.unknown50 -= axis * distance;
    if ((constraint.unknown20.unknown04 & 1) != 0) {
      mm::Vec3 direction = node1.unknown50 - node0.unknown50;
      f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
      if (length > FLT_EPSILON) {
        direction *= 1.0f / length;
      }
      f32 limitCosine = cosf(constraint.unknown20.unknown00);
      mm::Vec3 rest = node1.unknown90;
      if (direction.unknown005(rest) < limitCosine) {
        mm::Quat rotation = unknown003(axis, constraint.unknown20.unknown00);
        node1.unknown50 = node0.unknown50 + rotation.rotate(rest) * length;
      }
    }
  }
}

void CalcUtil::applyStickConstraints(const anm::Array<ResStickConstraint> &constraints, NodeArray *nodes) {
  u32 count = constraints.size();
  for (u32 i = 0; i < count; i++) {
    const ResStickConstraint &constraint = constraints[i];
    limitCone(constraint, constraint.unknown10, nodes);
  }
  for (u32 i = 0; i < count; i++) {
    limitDistance(constraints[i], nodes);
  }
}

void CalcUtil::applyHingeConstraints(const anm::Array<ResHingeConstraint> &constraints, NodeArray *nodes) {
  u32 count = constraints.size();
  for (u32 i = 0; i < count; i++) {
    limitHinge(constraints[i], nodes);
  }
  for (u32 i = 0; i < count; i++) {
    limitDistance(constraints[i], nodes);
  }
}

void CalcUtil::buildDetectCollisionJobs(const CollionArray &collisions, const NodeArray &nodes, DetectInfoBuffer *buffer, anm::JobQueue *queue) {
  anm::ArrayIterartor<const ResNodeCollision> end = nodes.unknown08->end();
  for (anm::ArrayIterartor<const ResNodeCollision> it = nodes.unknown08->begin(); it != end; ++it) {
    const ResNodeCollision &nodeCollision = *it;
    const Node &node0 = nodes.unknown10[nodeCollision.unknown00];
    const Node &node1 = nodes.unknown10[nodeCollision.unknown02];
    mm::Vec3 position = node0.unknown50 * (1.0f - nodeCollision.unknown04) + node1.unknown50 * nodeCollision.unknown04;
    for (const ShpereCollObj &sphere : collisions.unknown08) {
      addDetectSphereJob(&sphere, &*it, &nodes, position, buffer, queue);
    }
    for (const CapsuleCollObj &capsule : collisions.unknown30) {
      addDetectCapsuleJob(&capsule, &*it, &nodes, position, buffer, queue);
    }
    for (const PlaneCollObj &plane : collisions.unknown58) {
      addDetectPlaneJob(&plane, &*it, &nodes, position, buffer, queue);
    }
  }
}

NodeArray::NodeArray(mm::mtl::IAllocator *allocator, const anm::Array<ResNode> &resNodes, const anm::Array<ResNodeCollision> &resNodeCollisions)
    : unknown00(&resNodes), unknown08(&resNodeCollisions), unknown10(allocator) {
  unknown10.resize(resNodes.size());
}

// Inferred helper: moves a point into the coordinate system of the transform; original name unknown.
static inline void unknown004(const anm::QsTransform &transform, mm::Vec3 &point) {
  mm::unknown010(transform.unknown10, point);
  point += mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
}

void CalcUtil::convertCoordinateSystem(const anm::QsTransform &transform, NodeArray *nodes) {
  u32 count = nodes->unknown10.size();
  for (u32 i = 0; i < count; i++) {
    Node &node = nodes->unknown10[i];
    unknown004(transform, node.unknown00);
    unknown004(transform, node.unknown20);
    unknown004(transform, node.unknown30);
    node.unknown40 = mm::Quat::mul(transform.unknown10, node.unknown40);
  }
}

} // namespace skd
