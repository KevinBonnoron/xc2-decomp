#pragma once
#include <stddef.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_asm_state.h"
#include "anm/anm_res_clip_data.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {

class AsmClip;
class Variable;
class ResStateData;

struct ResLerpAddNode {
  f32 unknown00; // Inferred role: variable value of the node; original member name unknown.
  u8 _04[0x08 - 0x04];
  ResClipInfo unknown08; // Inferred role: clip; original member name unknown.
};

struct CompLerpAddNode {
  bool operator()(const ResLerpAddNode &node, f32 value) const { return node.unknown00 < value; }
};

struct ResLerpAddTree {
  u8 _00[0x4];
  u32 variableIndex;
  Array<ResClipInfo> unknown08;    // Inferred role: base clips; original member name unknown.
  Array<ResLerpAddNode> unknown18; // Inferred role: additive nodes, sorted by ascending value; original member name unknown.
};

static_assert(offsetof(ResLerpAddTree, unknown08) == 0x08, "");
static_assert(offsetof(ResLerpAddTree, unknown18) == 0x18, "");
static_assert(sizeof(ResLerpAddNode) == 0x28, "");

class LerpAddBlendTree : public AsmState {
public:
  LerpAddBlendTree(const ResStateData *pResStateData, const ResLerpAddTree *pResTree, mm::mtl::Vector<Variable> &variables, mm::mtl::IAllocator &allocator);
  ~LerpAddBlendTree() override;
  void attach(AsmBlender *blender) override;
  void dettach(AsmBlender *blender) override;
  void onEnter(AsmListener *listener) override;
  void onLeave(AsmListener *listener) override;
  void update(f32 deltaTime, AsmListener *listener) override;
  void adjustWeight();
  void setLocalTime(f32 time) override;
  f32 getLocalTime() const override;
  void onSetSpeed() override;
  void onSetWeight() override;
  u32 searchIndex(f32 value) const;
  const AsmClip *getBaseClip() const override;

  const ResLerpAddTree *unknown30; // Inferred role: p res tree; original member name unknown.
  AsmClip *m_baseClip;
  u32 unknown40; // Inferred role: clip num; original member name unknown.
  Variable *m_pVariable;
};

static_assert(offsetof(LerpAddBlendTree, unknown30) == 0x30, "");
static_assert(offsetof(LerpAddBlendTree, m_pVariable) == 0x48, "");

} // namespace anm
