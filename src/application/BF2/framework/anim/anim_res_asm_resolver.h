#pragma once
#include <stddef.h>

#include "anm/anm_mirror_mapper.h"
#include "anm/anm_res_resolver.h"
#include "anm/anm_simple_mapper.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace arc {
class CArcData;
} // namespace arc

namespace anm {
class Skeleton;
struct ResStateArray;
} // namespace anm

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

class AnimResAsmResolver : public anm::ResResolver {
public:
  AnimResAsmResolver(mm::mtl::IAllocator &allocator);
  ~AnimResAsmResolver();
  const anm::Binding *importBinding(const char *name, u32 id) const override;
  void restoreBinding(const char *name, u32 id) const override;
  const anm::Skeleton *getSkekelton() const override;
  anm::MirrorMapper *getMirrorMapper() const override;
  anm::SimpleMapper *getSimpleMapper() const override;
  void resolvePackFiles(const anm::ResStateArray &stateArray, u32 packNum, arc::CArcData *packs);
  void bindSkeleton(const anm::Skeleton *skeleton, const anm::Skeleton *retargetSkeleton);

  mm::mtl::Vector<arc::CArcData> unknown08; // Inferred role: archives of the animation packs; original member name unknown.
  const anm::Skeleton *m_skekelton;
  anm::MirrorMapper *m_mirrorMapper;
  anm::SimpleMapper *m_simpleMapper;
  mm::mtl::IAllocator *unknown48; // Inferred role: allocator of the mappers; original member name unknown.
};

static_assert(offsetof(AnimResAsmResolver, unknown08) == 0x08, "");
static_assert(offsetof(AnimResAsmResolver, m_skekelton) == 0x30, "");
static_assert(offsetof(AnimResAsmResolver, m_mirrorMapper) == 0x38, "");
static_assert(offsetof(AnimResAsmResolver, m_simpleMapper) == 0x40, "");
static_assert(offsetof(AnimResAsmResolver, unknown48) == 0x48, "");

} // namespace fw
