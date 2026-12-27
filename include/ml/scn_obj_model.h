#pragma once
#include <stddef.h>

#include "ml/attr_transform.h"
#include "ml/scn_obj.h"
#include "ml/threadval.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace ml {

class Scn;
class WinProc;

// Inferred role: adds change to scale and keeps every component at least 0.001; original name unknown.
// Evidence: inlined in ScnObjModel::addScl (1.0.0: 0x7100755500) and ScnDebugManipuScale::checkMouseMove (0x710074b964).
inline void unknown905(mm::Vec3 &scale, const mm::Vec3 &change) {
  scale += change;
  if (scale.x < 0.001f) {
    f32 add = 0.001f - scale.x;
    scale += mm::Vec3(add, add, add);
  }
  if (scale.y < 0.001f) {
    f32 add = 0.001f - scale.y;
    scale += mm::Vec3(add, add, add);
  }
  if (scale.z < 0.001f) {
    f32 add = 0.001f - scale.z;
    scale += mm::Vec3(add, add, add);
  }
}

class ScnObjModel : public ScnObj {
public:
  struct RENDER_INFO {
    AttrTransform m_trans; // Inferred role: transform; named after the game accessor ml::ScnObjModel::getTrans.
  };

  struct RENDER_OFFSET_INFO {
    mm::Vec3 unknown00; // Inferred role: offset; original member name unknown.
  };

  enum Flag {
    FLAG_UNKNOWN_0 = 1 << 0,   // Inferred role: disp; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1,   // Inferred role: clip; original name unknown.
    FLAG_UNKNOWN_4 = 1 << 4,   // Inferred role: warp; original name unknown.
    FLAG_UNKNOWN_5 = 1 << 5,   // Inferred role: seam; original name unknown.
    FLAG_UNKNOWN_6 = 1 << 6,   // Inferred role: frame spd; original name unknown.
    FLAG_UNKNOWN_16 = 1 << 16, // Inferred role: disp next; original name unknown.
  };

  ScnObjModel(Scn *scn, const char *name);
  void setDelete() override;
  void setFrameSpd(f32 speed);
  void setDisp(bool isDisp);
  void setClip(bool isClip);
  AttrTransform *getTrans(bool isBack);
  const AttrTransform *getTrans(bool isBack) const;
  RENDER_OFFSET_INFO *getOffsetInfo(bool isBack);
  const RENDER_OFFSET_INFO *getOffsetInfo(bool isBack) const;
  bool isDisp() const;
  bool isClip() const;

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: reads the requested display flag that setDisp stores. Its user is tail (1.0.0: 0x7100753f68, 14 instructions). Forms tried without the helper: the plain test
  // `unknown34c & FLAG_UNKNOWN_16` read twice, held in a `bool` local, or with the operands of `!=` swapped gives 14 instructions with the clear arm laid out first (tbnz/cbnz,
  // InstCombine turns the one-use test into a branch on zero); through the inlined `bool` getter the test stays shared and keeps the game's tbz.
  bool isDispNext() const { return unknown34c & FLAG_UNKNOWN_16; }
  void renderDebug(DebDraw *debDraw) override;
  void tail() override;
  ~ScnObjModel() override {}
  const char *getName() const override { return m_name.c_str(); }

  virtual void setPos(const mm::Vec3 &position) { unknown20.m_back->m_trans.unknown00 = position; }

  virtual void setPosWarp(const mm::Vec3 &position) {
    unknown20.m_back->m_trans.unknown00 = position;
    unknown34c |= FLAG_UNKNOWN_4;
  }

  virtual void addPos(const mm::Vec3 &position) { unknown20.m_back->m_trans.unknown00 += position; }
  virtual void setRot(const mm::Vec3 &rotation) { unknown20.m_back->m_trans.unknownf0 = rotation; }
  virtual void addRot(const mm::Vec3 &rotation) { unknown20.m_back->m_trans.unknownf0 += rotation; }

  virtual void addRot(const mm::Quat &rotation) {
    AttrTransform &transform = unknown20.m_back->m_trans;
    transform.unknown110 = rotation;
    transform.unknown130 |= AttrTransform::FLAG_UNKNOWN_1;
  }

  virtual void setScl(const mm::Vec3 &scale) { unknown20.m_back->m_trans.unknown20 = scale; }

  virtual void addScl(const mm::Vec3 &scale);

  virtual void setMat(const mm::Mat44 &matrix) {
    AttrTransform &transform = unknown20.m_back->m_trans;
    transform.unknown30 = matrix;
    transform.unknown130 |= AttrTransform::FLAG_UNKNOWN_0;
  }

  virtual void setAlpha(f32 alpha) = 0;
  virtual f32 getAlpha() const = 0;
  virtual void setWriteStencil(bool isWriteStencil) = 0;
  virtual void setAlwaysTexStm(bool isAlwaysTexStm) = 0;
  virtual bool isMdlTexStm() const = 0;
  virtual bool isMemTexStm() const = 0;
  virtual const mm::Vec3 &getAABBMax() const = 0;
  virtual const mm::Vec3 &getAABBMin() const = 0;
  virtual const mm::Vec3 &getCenter() const = 0;
  virtual f32 getLength() const = 0;
  virtual void setGroups(int groups) = 0;
  virtual int getGroups() = 0;
  virtual void dispDebugWindow(bool isOpen, const char *title, WinProc *window) {}

  threadval<RENDER_INFO> unknown20;         // Inferred role: render info; original member name unknown.
  threadval<RENDER_OFFSET_INFO> unknown2d0; // Inferred role: offset info; original member name unknown.
  mm::mtl::FixStr<32> m_name;
  f32 m_frameSpd;
  f32 _348;
  u32 unknown34c;                  // Inferred role: flags; original member name unknown.
  mm::mtl::FixStr<128> unknown350; // Inferred role: stream path; original member name unknown.
};

static_assert(offsetof(ScnObjModel, unknown20) == 0x20, "");
static_assert(offsetof(ScnObjModel, unknown2d0) == 0x2d0, "");
static_assert(offsetof(ScnObjModel, m_name) == 0x320, "");
static_assert(offsetof(ScnObjModel, unknown34c) == 0x34c, "");
static_assert(offsetof(ScnObjModel, unknown350) == 0x350, "");

} // namespace ml
