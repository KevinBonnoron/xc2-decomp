#pragma once
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {

class ASMControl;
class Binding;
class Blender;
class Control;
class ExtraTruckBuffer;
class MirrorMapper;
class Pose;
class SimpleMapper;
class SkeletonMapper;
struct SkeletonMapperData;
class ResASM;
class ResResolver;
struct ResStateArray;
class Skeleton;

// Inferred role: mirror plane of a mirrored animation; original enumerator names unknown.
enum MIRROR_AXIS {
  MIRROR_AXIS_UNKNOWN_0,
};

class Factory {
public:
  static s32 createASMResource(const ResStateArray &stateArray, const ResResolver &resolver, mm::mtl::IAllocator &allocator, ResASM **resAsm);
  static MirrorMapper *createMirrorMapper(const Skeleton *skeleton, s16 *pBonePairTable, MIRROR_AXIS axis, mm::mtl::IAllocator *allocator);
  static Pose *createPose(const Skeleton *skeleton, mm::mtl::IAllocator *allocator);
  static Binding *createReferencePoseAnimation(const Skeleton *skeleton, mm::mtl::IAllocator *allocator);
  static ExtraTruckBuffer *createExtraTruckBuffer(const Skeleton *skeleton, const char *name, mm::mtl::IAllocator *allocator);
  static SimpleMapper *createSimpleMapper(const Skeleton *skeletonA, const Skeleton *skeletonB, mm::mtl::IAllocator *allocator);
  static Binding *createRetargetAnimation(const Binding *binding, const SimpleMapper *mapper, mm::mtl::IAllocator *allocator);
  static Binding *createMirrorAnimation(const Binding *binding, const MirrorMapper *mapper, mm::mtl::IAllocator *allocator);
  static SkeletonMapper *createSkeletonMapper(const Skeleton *skeletonA, const Skeleton *skeletonB, const SkeletonMapperData *data, mm::mtl::IAllocator *allocator);
  static Blender *createBlender(const Skeleton *skeleton, mm::mtl::IAllocator *allocator);
  static Control *createControl(const Binding *binding, mm::mtl::IAllocator *allocator);
  static ASMControl *createASMControl(const ResASM &resAsm, mm::mtl::IAllocator &allocator);
};

} // namespace anm
