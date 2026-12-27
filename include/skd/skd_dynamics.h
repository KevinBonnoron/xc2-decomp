#pragma once
#include <stddef.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_job.h"
#include "anm/anm_reference_object.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/vector.h"
#include "skd/skd_packet.h"
#include "types.h"

namespace anm {
class Pose;
class ThreadPool;
class XmlInterface;
class JobQueue;
struct ElementHandle;
struct QsTransform;
} // namespace anm

namespace skd {

class CollionArray;
class CollisionObject;
class ForceInterface;
struct ResHingeConstraint;
struct ResNode;
struct ResNodeCollision;
struct ResSpringConstraint;
struct ResStickConstraint;
struct DetectInfo;
struct DetectInfoBuffer;

struct ResSolver {
  // Leaves the arrays unset: importXML stores nothing in its local before the node group is read (0x710097736c).
  explicit ResSolver(const anm::SerialiseArg &arg) : unknown08(arg), unknown18(arg), unknown28(arg), unknown38(arg), unknown48(arg) {}

  const char *unknown00;                     // Inferred role: name; original member name unknown.
  anm::Array<ResNode> unknown08;             // Inferred role: nodes; original member name unknown.
  anm::Array<ResNodeCollision> unknown18;    // Inferred role: node collisions; original member name unknown.
  anm::Array<ResStickConstraint> unknown28;  // Inferred role: stick constraints; original member name unknown.
  anm::Array<ResSpringConstraint> unknown38; // Inferred role: spring constraints; original member name unknown.
  anm::Array<ResHingeConstraint> unknown48;  // Inferred role: hinge constraints; original member name unknown.
};

static_assert(offsetof(ResSolver, unknown08) == 0x08, "");
static_assert(offsetof(ResSolver, unknown18) == 0x18, "");
static_assert(offsetof(ResSolver, unknown28) == 0x28, "");
static_assert(offsetof(ResSolver, unknown38) == 0x38, "");
static_assert(offsetof(ResSolver, unknown48) == 0x48, "");
static_assert(sizeof(ResSolver) == 0x58, "");

// Layout evidence for the resource structs below: setResCollision (0x710097570c), setResConstraint (0x7100976094) and
// DynamicsImporter::importXML (0x7100976704) fill them, and the copies of their Vector push_back and expand show which
// members are copied one by one (the Vec4 members) and which are copied as raw bytes.

// Collision shape read from the dynamics xml; the shapes derive from it (setResCollision takes a ResCollision *).
struct ResCollision {
  u32 unknown00;         // Inferred role: shape type (0 sphere, 1 capsule, 2 plane); original member name unknown.
  const char *unknown08; // Inferred role: name; original member name unknown.
  const char *unknown10; // Inferred role: bound joint name ("bind_joint"); original member name unknown.
  u32 unknown18;         // Inferred role: collision type ("col_type"); original member name unknown.
  mm::Vec4 unknown20;    // Inferred role: local translation, w = 1; original member name unknown.
  mm::Quat unknown30;    // Inferred role: local rotation; original member name unknown.
};

static_assert(offsetof(ResCollision, unknown08) == 0x08, "");
static_assert(offsetof(ResCollision, unknown10) == 0x10, "");
static_assert(offsetof(ResCollision, unknown18) == 0x18, "");
static_assert(offsetof(ResCollision, unknown20) == 0x20, "");
static_assert(offsetof(ResCollision, unknown30) == 0x30, "");
static_assert(sizeof(ResCollision) == 0x40, "");

struct ResCollisionShpere : ResCollision {
  f32 unknown40; // Inferred role: radius; original member name unknown.
};

static_assert(offsetof(ResCollisionShpere, unknown40) == 0x40, "");
static_assert(sizeof(ResCollisionShpere) == 0x50, "");

struct ResCollisionCapsule : ResCollision {
  f32 unknown40; // Inferred role: radius; original member name unknown.
  f32 unknown44; // Inferred role: height; original member name unknown.
};

static_assert(offsetof(ResCollisionCapsule, unknown40) == 0x40, "");
static_assert(offsetof(ResCollisionCapsule, unknown44) == 0x44, "");
static_assert(sizeof(ResCollisionCapsule) == 0x50, "");

struct ResCollisionPlane : ResCollision {};

static_assert(sizeof(ResCollisionPlane) == 0x40, "");

// Layout evidence: CollionArray::CollionArray (0x710097bb08) reads three anm::Array members from this object through
// the array asserts: spheres at 0x0, capsules at 0x10 and planes at 0x20 (element sizes sphere 0x50 at 0x710097bc94,
// capsule 0x50 at 0x710097bfb4, plane 0x40 at 0x710097c344). DynamicsImporter::importXML allocates 0x50 bytes for it
// (0x7100976920); nothing reads or writes past +0x2f.
struct ResCollisionArray {
  anm::Array<ResCollisionShpere> unknown00;  // Inferred role: spheres; original member name unknown.
  anm::Array<ResCollisionCapsule> unknown10; // Inferred role: capsules; original member name unknown.
  anm::Array<ResCollisionPlane> unknown20;   // Inferred role: planes; original member name unknown.
  u8 _30[0x20];
};

static_assert(offsetof(ResCollisionArray, unknown10) == 0x10, "");
static_assert(offsetof(ResCollisionArray, unknown20) == 0x20, "");
static_assert(sizeof(ResCollisionArray) == 0x50, "");

struct ResNode {
  const char *unknown00; // Inferred role: name; original member name unknown.
  const char *unknown08; // Inferred role: bound joint name ("bind_joint"); original member name unknown.
  f32 unknown10;         // Inferred role: model space restore rate ("restoreMS"); original member name unknown.
  f32 unknown14;         // Inferred role: local space restore rate ("restoreLS"); original member name unknown.
  f32 unknown18;         // Inferred role: damping ("damping"); original member name unknown.
  f32 unknown1c;         // Inferred role: power gain ("powergain"); original member name unknown.
  f32 unknown20;         // Inferred role: mass, CalcUtil::applyAccel divides the force by it; original member name unknown.
  u16 unknown24;         // Inferred role: flag set from an integer attribute; original member name unknown.
};

static_assert(offsetof(ResNode, unknown20) == 0x20, "");
static_assert(offsetof(ResNode, unknown24) == 0x24, "");
static_assert(sizeof(ResNode) == 0x28, "");

struct ResNodeCollision {
  u16 unknown00; // Inferred role: first node index; original member name unknown.
  u16 unknown02; // Inferred role: second node index; original member name unknown.
  f32 unknown04; // Inferred role: position ratio between the two nodes; original member name unknown.
  f32 unknown08; // Inferred role: radius ("radius"); original member name unknown.
  u32 unknown0c; // Inferred role: attribute copied from the constraint xml; original member name unknown.
};

static_assert(offsetof(ResNodeCollision, unknown0c) == 0x0c, "");
static_assert(sizeof(ResNodeCollision) == 0x10, "");

// Constraint between two nodes; the constraints derive from it (setResConstraint takes a ResConstraint *).
struct ResConstraint {
  const char *unknown00; // Inferred role: name; original member name unknown.
  f32 unknown08;         // Inferred role: distance ("distance"); original member name unknown.
  u16 unknown0c;         // Inferred role: first node index ("bind_node0"); original member name unknown.
  u16 unknown0e;         // Inferred role: second node index ("bind_node1"); original member name unknown.
};

static_assert(offsetof(ResConstraint, unknown0c) == 0x0c, "");
static_assert(offsetof(ResConstraint, unknown0e) == 0x0e, "");
static_assert(sizeof(ResConstraint) == 0x10, "");

// Angle limit; the name comes from skd::limitCone(ResConstraint const &, ResConeLimit const &, NodeArray *), which
// applyStickConstraints calls with the member at 0x10 of each ResStickConstraint. The 8-byte copy at 0x20 in
// Vector<ResHingeConstraint>::push_back shows the hinge constraint holds one too.
struct ResConeLimit {
  f32 unknown00; // Inferred role: limit angle in radians ("angle"); original member name unknown.
  // Inferred role: flag word, bit 0 is limit enabled ("use_limit"); original member name unknown. The game tests the bit with tbz, where a bool gives cbz, and
  // DynamicsImporter::importXML stores the whole word (0x7100977a8c).
  u32 unknown04;
};

static_assert(offsetof(ResConeLimit, unknown04) == 0x04, "");
static_assert(sizeof(ResConeLimit) == 0x08, "");

struct ResStickConstraint : ResConstraint {
  ResConeLimit unknown10; // Inferred role: angle limit; original member name unknown.
};

static_assert(offsetof(ResStickConstraint, unknown10) == 0x10, "");
static_assert(sizeof(ResStickConstraint) == 0x18, "");

struct ResSpringConstraint : ResConstraint {
  f32 unknown10; // Inferred role: spring rate ("spring"); original member name unknown.
  f32 unknown14; // Inferred role: maximum extension ("extendMax"); original member name unknown.
  f32 unknown18; // Inferred role: maximum shrink ("shrinkMax"); original member name unknown.
};

static_assert(offsetof(ResSpringConstraint, unknown18) == 0x18, "");
static_assert(sizeof(ResSpringConstraint) == 0x20, "");

struct ResHingeConstraint : ResConstraint {
  mm::Vec4 unknown10;     // Inferred role: hinge axis, w = 1; original member name unknown.
  ResConeLimit unknown20; // Inferred role: angle limit; original member name unknown.
};

static_assert(offsetof(ResHingeConstraint, unknown10) == 0x10, "");
static_assert(offsetof(ResHingeConstraint, unknown20) == 0x20, "");
static_assert(sizeof(ResHingeConstraint) == 0x30, "");

// Simulated node, one per ResNode: NodeArray::NodeArray (0x710098234c) resizes its Vector<Node> to the ResNode count.
// Layout evidence: the element copy of Vector<Node>::extend (copy_construct_n at 0x71009825b8) copies the Vec3 members
// one by one and the Quat members as raw bytes, and resize zero-fills new nodes; applySpringConstraints reads and
// moves the position at 0x50.
struct Node {
  mm::Vec3 unknown00; // Inferred role: translation; original member name unknown.
  mm::Quat unknown10; // Inferred role: rotation; original member name unknown.
  mm::Vec3 unknown20; // Inferred role: vector, use not determined; original member name unknown.
  mm::Vec3 unknown30; // Inferred role: vector, use not determined; original member name unknown.
  mm::Quat unknown40; // Inferred role: rotation; original member name unknown.
  mm::Vec3 unknown50; // Inferred role: current position; original member name unknown.
  mm::Vec3 unknown60; // Inferred role: acceleration, written by CalcUtil::applyAccel; original member name unknown.
  mm::Vec3 unknown70; // Inferred role: blended position target; original member name unknown.
  mm::Vec3 unknown80; // Inferred role: vector, use not determined; original member name unknown.
  mm::Vec3 unknown90; // Inferred role: vector, use not determined; original member name unknown.
  u16 unknowna0;      // Inferred role: index, use not determined; original member name unknown.
};

static_assert(offsetof(Node, unknown10) == 0x10, "");
static_assert(offsetof(Node, unknown40) == 0x40, "");
static_assert(offsetof(Node, unknown50) == 0x50, "");
static_assert(offsetof(Node, unknowna0) == 0xa0, "");
static_assert(sizeof(Node) == 0xb0, "");

// Layout evidence: NodeArray::NodeArray (0x710098234c) stores the two resource arrays at 0x0 and 0x8 and constructs
// the node vector at 0x10 with the allocator at 0x30; DynamicsSolver stores it at 0x10.
class NodeArray {
public:
  NodeArray(mm::mtl::IAllocator *allocator, const anm::Array<ResNode> &resNodes, const anm::Array<ResNodeCollision> &resNodeCollisions);

  const anm::Array<ResNode> *unknown00;          // Inferred role: resource nodes; original member name unknown.
  const anm::Array<ResNodeCollision> *unknown08; // Inferred role: resource node collisions; original member name unknown.
  mm::mtl::Vector<Node> unknown10;               // Inferred role: simulated nodes; original member name unknown.
};

static_assert(offsetof(NodeArray, unknown08) == 0x08, "");
static_assert(offsetof(NodeArray, unknown10) == 0x10, "");
static_assert(sizeof(NodeArray) == 0x38, "");

// Solver for one ResSolver. Layout evidence: the constructor at 0x710097d378 stores the resource at 0x8, constructs
// the NodeArray at 0x10, the force vector at 0x50 and the blend weight at 0x7c; the resource member has no proven
// name, and the vtable at 0x71011b9b18 lists the destructor then solve and solveMT.
class DynamicsSolver {
public:
  DynamicsSolver(mm::mtl::IAllocator *allocator, const ResSolver &resSolver, u32 index);
  // Inline default; the vtable, D2 and D0 are emitted in skd_solver.cpp with solve (the first out-of-line virtual).
  virtual ~DynamicsSolver() = default;
  virtual void solve(f32 deltaTime, const CollionArray &collisions, const Packet &packet);
  virtual void solveMT(f32 deltaTime, const CollionArray &collisions, const Packet &packet, anm::ThreadPool &threadPool);

  void init(const Packet &packet);
  void convertCoordinateSystem(const anm::QsTransform &transform);
  void resetNodes(const Packet &packet);

  const ResSolver *unknown08;
  NodeArray unknown10;                 // Inferred role: simulated nodes; original member name unknown.
  f32 unknown48;                       // Inferred role: last delta time; original member name unknown.
  mm::mtl::Vector<mm::Vec3> unknown50; // Inferred role: forces; original member name unknown.
  u32 unknown78;                       // Inferred role: solver index; original member name unknown.
  f32 m_solverBlendWeight;             // Name from Dynamics::getSolverBlendWeight/setSolverBlendWeight.
  bool unknown80;                      // Inferred role: initialized; original member name unknown.
};

static_assert(offsetof(DynamicsSolver, unknown08) == 0x08, "");
static_assert(offsetof(DynamicsSolver, unknown10) == 0x10, "");
static_assert(offsetof(DynamicsSolver, unknown48) == 0x48, "");
static_assert(offsetof(DynamicsSolver, unknown50) == 0x50, "");
static_assert(offsetof(DynamicsSolver, unknown78) == 0x78, "");
static_assert(offsetof(DynamicsSolver, m_solverBlendWeight) == 0x7c, "");
static_assert(offsetof(DynamicsSolver, unknown80) == 0x80, "");
static_assert(sizeof(DynamicsSolver) == 0x88, "");

// The hit list is a FixedVector of 32 pointers: the destructor of a local job clears its size (addApplyDetectJobs, 0x710097def4).
class ApplyDetectJob : public anm::Job {
public:
  static const char *_TYPE_NAME;

  ApplyDetectJob(u16 index, NodeArray *nodes);

  u16 unknown10; // Inferred role: node index; original member name unknown.
  u8 _12[0x06];
  mm::mtl::FixedVector<DetectInfo *, 0x20> unknown18; // Inferred role: hits of the node; original member name unknown.
  NodeArray *unknown120;                              // Inferred role: simulated nodes; original member name unknown.
};

static_assert(offsetof(ApplyDetectJob, unknown10) == 0x10, "");
static_assert(offsetof(ApplyDetectJob, unknown18) == 0x18, "");
static_assert(offsetof(ApplyDetectJob, unknown120) == 0x120, "");
static_assert(sizeof(ApplyDetectJob) == 0x128, "");

class DetectSphereJob : public anm::Job {
public:
  static const char *_TYPE_NAME;

  DetectSphereJob(const class ShpereCollObj *object, const ResNodeCollision *nodeCollision, const mm::Vec3 &position, DetectInfo *unknown30, DetectInfo *unknown38);

  const class ShpereCollObj *unknown10; // Inferred role: collision shape; original member name unknown.
  const ResNodeCollision *unknown18;    // Inferred role: node collision; original member name unknown.
  mm::Vec3 unknown20;                   // Inferred role: detection position; original member name unknown.
  DetectInfo *unknown30;                // Inferred role: first hit output; original member name unknown.
  DetectInfo *unknown38;                // Inferred role: second hit output; original member name unknown.
};

static_assert(offsetof(DetectSphereJob, unknown18) == 0x18, "");
static_assert(offsetof(DetectSphereJob, unknown20) == 0x20, "");
static_assert(offsetof(DetectSphereJob, unknown30) == 0x30, "");
static_assert(offsetof(DetectSphereJob, unknown38) == 0x38, "");
static_assert(sizeof(DetectSphereJob) == 0x40, "");

class DetectCapsuleJob : public anm::Job {
public:
  static const char *_TYPE_NAME;

  DetectCapsuleJob(const class CapsuleCollObj *object, const ResNodeCollision *nodeCollision, const mm::Vec3 &position, DetectInfo *unknown30, DetectInfo *unknown38);

  const class CapsuleCollObj *unknown10; // Inferred role: collision shape; original member name unknown.
  const ResNodeCollision *unknown18;     // Inferred role: node collision; original member name unknown.
  mm::Vec3 unknown20;                    // Inferred role: detection position; original member name unknown.
  DetectInfo *unknown30;                 // Inferred role: first hit output; original member name unknown.
  DetectInfo *unknown38;                 // Inferred role: second hit output; original member name unknown.
};

static_assert(offsetof(DetectCapsuleJob, unknown18) == 0x18, "");
static_assert(offsetof(DetectCapsuleJob, unknown20) == 0x20, "");
static_assert(offsetof(DetectCapsuleJob, unknown30) == 0x30, "");
static_assert(offsetof(DetectCapsuleJob, unknown38) == 0x38, "");
static_assert(sizeof(DetectCapsuleJob) == 0x40, "");

class DetectPlaneJob : public anm::Job {
public:
  static const char *_TYPE_NAME;

  DetectPlaneJob(const class PlaneCollObj *object, const ResNodeCollision *nodeCollision, const mm::Vec3 &position, DetectInfo *unknown30, DetectInfo *unknown38);

  const class PlaneCollObj *unknown10; // Inferred role: collision shape; original member name unknown.
  const ResNodeCollision *unknown18;   // Inferred role: node collision; original member name unknown.
  mm::Vec3 unknown20;                  // Inferred role: detection position; original member name unknown.
  DetectInfo *unknown30;               // Inferred role: first hit output; original member name unknown.
  DetectInfo *unknown38;               // Inferred role: second hit output; original member name unknown.
};

static_assert(offsetof(DetectPlaneJob, unknown18) == 0x18, "");
static_assert(offsetof(DetectPlaneJob, unknown20) == 0x20, "");
static_assert(offsetof(DetectPlaneJob, unknown30) == 0x30, "");
static_assert(offsetof(DetectPlaneJob, unknown38) == 0x38, "");
static_assert(sizeof(DetectPlaneJob) == 0x40, "");

// Layout evidence: import (0x71009756a4) placement-constructs the object the header points to, whose constructor only
// sets the vptr (the serialized data keeps its members); the game's DynamicResDynamics destructor reads the allocator
// at 0x10 (ReferenceObject::m_pAllocator) and CollionArray reads the collisions and solvers at 0x18 and 0x20. The
// destructor is trivial, so clang aliases its D2 to ReferenceObject's, as the game's vtable does.
class ResDynamics : public anm::ReferenceObject {
public:
  explicit ResDynamics(const anm::SerialiseArg &arg) : ReferenceObject(arg) {}
  explicit ResDynamics(mm::mtl::IAllocator *allocator) : ReferenceObject(allocator) {}
  ~ResDynamics() override {}

  ResCollisionArray *unknown18;     // Inferred role: collisions; original member name unknown.
  anm::Array<ResSolver> *unknown20; // Inferred role: solvers; original member name unknown.
};

static_assert(offsetof(ResDynamics, unknown18) == 0x18, "");
static_assert(offsetof(ResDynamics, unknown20) == 0x20, "");
static_assert(sizeof(ResDynamics) == 0x28, "");

// Resource built from the dynamics xml, which owns the blocks its resource structs point to. Layout evidence: DynamicsImporter::importXML (0x7100976704) allocates 0x50 bytes and constructs the vector
// at 0x28, and the destructor (0x7100978d54) frees each of its entries.
class DynamicResDynamics : public ResDynamics {
public:
  explicit DynamicResDynamics(mm::mtl::IAllocator *allocator) : ResDynamics(allocator), unknown28(allocator) {
    unknown28.reserve(1);
    addRef();
  }
  ~DynamicResDynamics() override {
    mm::mtl::IAllocator *allocator = m_pAllocator;
    for (u32 i = 0; i < unknown28.size(); ++i) {
      allocator->deallocate(unknown28[i]);
    }
  }

  mm::mtl::Vector<void *> unknown28; // Inferred role: allocated blocks; original member name unknown.
};

static_assert(offsetof(DynamicResDynamics, unknown28) == 0x28, "");
static_assert(sizeof(DynamicResDynamics) == 0x50, "");

class DynamicsImporter {
public:
  // Inferred role: header of a resolved dynamics binary; original type name unknown.
  struct unknown001 {
    u32 unknown00;          // Inferred role: version; original member name unknown.
    char unknown04[4];      // Inferred role: magic "SKDY"; original member name unknown.
    ResDynamics *unknown08; // Inferred role: resolved resource; original member name unknown.
  };

  static ResDynamics *import(void *data);
  static bool restore(void *data);
  static DynamicResDynamics *importXML(const char *path, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator);
};

static_assert(offsetof(DynamicsImporter::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(DynamicsImporter::unknown001, unknown08) == 0x08, "");
// The game reads the version word at +0x0, the magic at +0x4 and the whole pointer at +0x8, so the size is fixed by those reads.
static_assert(sizeof(DynamicsImporter::unknown001) == 0x10, "");

class Dynamics : public anm::ReferenceObject {
public:
  Dynamics(CollisionObject &collisionObject, const anm::Array<ResSolver> &solvers, anm::Pose &pose, ForceInterface *force, mm::mtl::IAllocator *allocator);
  ~Dynamics() override;

  void createSolver();
  void destroySolver();
  void update(f32 deltaTime);
  void updateMT(f32 deltaTime, anm::ThreadPool &threadPool);
  void notifyMovement(const mm::Vec3 &position, const mm::Quat &rotation, const mm::Vec3 &previousPosition, const mm::Quat &previousRotation);
  void resetDynamics();
  s32 getSolverIndex(const char *name) const;
  f32 getSolverBlendWeight(u32 index) const;
  void setSolverBlendWeight(u32 index, f32 weight);

  const anm::Array<ResSolver> *m_pResSolver;   // Name from the "m_pResSolver" assertion in skd_dynamics.cpp.
  mm::mtl::Vector<DynamicsSolver *> m_solvers; // Name from the "m_solvers[i]" assertion in skd_dynamics.cpp.
  Packet unknown48;                            // Inferred role: packet; original member name unknown.
  CollisionObject *unknown190;                 // Inferred role: collision object; original member name unknown.
  f32 unknown198;                              // Inferred role: max move distance; original member name unknown.
  f32 unknown19c;                              // Inferred role: max rotation; original member name unknown.
};

static_assert(offsetof(Dynamics, m_pResSolver) == 0x18, "");
static_assert(offsetof(Dynamics, m_solvers) == 0x20, "");
static_assert(offsetof(Dynamics, unknown48) == 0x48, "");
static_assert(offsetof(Dynamics, unknown190) == 0x190, "");
static_assert(offsetof(Dynamics, unknown198) == 0x198, "");
static_assert(offsetof(Dynamics, unknown19c) == 0x19c, "");
static_assert(sizeof(Dynamics) == 0x1a0, "");

class CalcUtil {
public:
  static bool initNodes(anm::Pose &pose, NodeArray *nodes);
  static void cacheNode(anm::Pose &pose, NodeArray *nodes);
  static void addForceTransform(const NodeArray &nodes, mm::mtl::Vector<mm::Vec3> *forces);
  static void addForceSpring(const NodeArray &nodes, const anm::Array<ResSpringConstraint> &constraints, mm::mtl::Vector<mm::Vec3> *forces);
  static void applyAccel(mm::mtl::Vector<mm::Vec3> &forces, NodeArray *nodes);
  static void integrate(f32 prevDeltaTime, f32 deltaTime, NodeArray *nodes);
  static void applyStickConstraints(const anm::Array<ResStickConstraint> &constraints, NodeArray *nodes);
  static void applySpringConstraints(const anm::Array<ResSpringConstraint> &constraints, NodeArray *nodes);
  static void applyHingeConstraints(const anm::Array<ResHingeConstraint> &constraints, NodeArray *nodes);
  static void detectCollision(const CollionArray &collisions, NodeArray *nodes);
  static void buildDetectCollisionJobs(const CollionArray &collisions, const NodeArray &nodes, DetectInfoBuffer *buffer, anm::JobQueue *queue);
  static void blendNode(f32 weight, NodeArray *nodes);
  static void applyPose(NodeArray &nodes, anm::Pose *pose);
  static void writeBackNode(anm::Pose &pose, NodeArray *nodes);
  static void convertCoordinateSystem(const anm::QsTransform &transform, NodeArray *nodes);
};

void limitCone(const ResConstraint &constraint, const ResConeLimit &limit, NodeArray *nodes);
void limitDistance(const ResConstraint &constraint, NodeArray *nodes);
void limitHinge(const ResHingeConstraint &constraint, NodeArray *nodes);
void detectCollisionSpheres(const ResNodeCollision &nodeCollision, const CollionArray &collisions, u32 mask, NodeArray *nodes);
void detectCollisionCapsules(const ResNodeCollision &nodeCollision, const CollionArray &collisions, u32 mask, NodeArray *nodes);
void detectCollisionPlanes(const ResNodeCollision &nodeCollision, const CollionArray &collisions, u32 mask, NodeArray *nodes);

void setResCollision(anm::ElementHandle element, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics, ResCollision *collision);
void setResConstraint(anm::ElementHandle element, anm::XmlInterface &xml, mm::mtl::IAllocator *allocator, DynamicResDynamics *dynamics, const ResSolver &resSolver, ResConstraint *constraint,
                      mm::mtl::Vector<ResNodeCollision> *nodeCollisions);

void executeApplyDetectJob(anm::Job &job);
void executeDetectSphereJob(anm::Job &job);
void executeDetectCapsuleJob(anm::Job &job);
void executeDetectPlaneJob(anm::Job &job);
void registerApplyDetectJobExecuter(anm::JobQueue *queue);
void registerDetectSphereJobExecuter(anm::JobQueue *queue);
void registerDetectCapsuleJobExecuter(anm::JobQueue *queue);
void registerDetectPlaneJobExecuter(anm::JobQueue *queue);
void addApplyDetectJobs(DetectInfoBuffer &buffer, NodeArray *nodes, anm::JobQueue *queue);
void addDetectSphereJob(const class ShpereCollObj *object, const ResNodeCollision *nodeCollision, const NodeArray *nodes, const mm::Vec3 &position, DetectInfoBuffer *buffer, anm::JobQueue *queue);
void addDetectCapsuleJob(const class CapsuleCollObj *object, const ResNodeCollision *nodeCollision, const NodeArray *nodes, const mm::Vec3 &position, DetectInfoBuffer *buffer, anm::JobQueue *queue);
void addDetectPlaneJob(const class PlaneCollObj *object, const ResNodeCollision *nodeCollision, const NodeArray *nodes, const mm::Vec3 &position, DetectInfoBuffer *buffer, anm::JobQueue *queue);

} // namespace skd
