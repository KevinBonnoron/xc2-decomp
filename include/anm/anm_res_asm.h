#pragma once
#include <stddef.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_reference_object.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {

class Skeleton;
struct ResVariable;
struct ResState;
class ResStateData;
class ResResolver;
struct AsmAnnotetion;

struct ResAppendix {
  const char *name;
  const void *data;
};

struct ResStateArray {
  u8 _00[0x08];
  // Read by fw::AnimResAsmResolver::resolvePackFiles (0x710014db0c) with the const Array::operator[] (lines 231 and 232 of anm_array-inl.h): pointer at 0x08, count at 0x10.
  Array<const char *> unknown08; // Inferred role: names of the animation packs; original member name unknown.
  Array<ResState *> unknown18;   // Inferred role: states; original member name unknown.
  Array<ResVariable> unknown28;  // Inferred role: variables; original member name unknown.
  u8 _38[0x48 - 0x38];
  const char *unknown48;        // Inferred role: name of the skeleton, read at 0x71005a0418 after AsmImporter::import; original member name unknown.
  Array<ResAppendix> unknown50; // Inferred role: appendices, sorted by name; original member name unknown.
};

static_assert(offsetof(ResStateArray, unknown08) == 0x08, "");
static_assert(offsetof(ResStateArray, unknown18) == 0x18, "");
static_assert(offsetof(ResStateArray, unknown28) == 0x28, "");
static_assert(offsetof(ResStateArray, unknown48) == 0x48, "");
static_assert(offsetof(ResStateArray, unknown50) == 0x50, "");
static_assert(sizeof(ResAppendix) == 0x10, "");

class ResASM : public ReferenceObject {
public:
  ResASM(const ResStateArray &stateArray, const ResResolver &resolver, mm::mtl::IAllocator &allocator);
  ~ResASM() override;
  ResStateData *findStateData(const char *name);
  const ResStateData *findResStateData(const char *name) const;
  bool setAttribute(u32 category, const char *state, u64 attribute);
  bool setEnterAnnotation(u32 type, const char *state, const AsmAnnotetion &annotation);
  bool setLeaveAnnotation(u32 type, const char *state, const AsmAnnotetion &annotation);
  bool setFrameAnnotation(u32 type, const char *state, f32 frame, const AsmAnnotetion &annotation);
  void restore(const ResResolver &resolver);
  void clearAnnotations(u32 type);
  void clearEnterAnnotation(u32 type);
  void clearLeaveAnnotation(u32 type);
  void sortAnnotation(u32 type);
  void clearAttribute(u32 category);
  void clearFrameAnnotation(u32 type);

  const Skeleton *m_pSkeleton;
  const ResStateArray *unknown20; // Inferred role: p res state array; original member name unknown.
  Array<ResStateData> unknown28;  // Inferred role: states, sorted by name; original member name unknown.
  ResStateData *unknown38;        // Inferred role: allocation of the states; original member name unknown.
};

static_assert(offsetof(ResASM, m_pSkeleton) == 0x18, "");
static_assert(offsetof(ResASM, unknown20) == 0x20, "");
static_assert(offsetof(ResASM, unknown28) == 0x28, "");
static_assert(sizeof(ResASM) == 0x40, "");

} // namespace anm
