#pragma once
#include <stddef.h>

#include "dr/dr_mdo_mat.h"
#include "types.h"

namespace grlib {
class CGLibEtcUniformBlock;
} // namespace grlib

namespace mm {
struct Mat44;
} // namespace mm

namespace ml {

// Inferred role: node table header of the model data; original type name unknown.
struct unknown740 {
  u32 unknown00; // Inferred role: first value, copied to DrMdoNode::unknown182; original member name unknown.
  u32 unknown04; // Inferred role: node count; original member name unknown.
  u32 unknown08; // Inferred role: offset of the node infos; original member name unknown.
  u32 unknown0c; // Inferred role: offset of the node matrices; original member name unknown.
};

static_assert(offsetof(unknown740, unknown08) == 0x08, "");

// Inferred role: node info of the model data; original type name unknown.
struct unknown741 {
  u32 unknown00; // Inferred role: name offset from the node table; original member name unknown.
  u8 _04[0x18 - 0x04];
};

static_assert(sizeof(unknown741) == 0x18, "");

class DrMdoNode : public DrMdoMat {
public:
  DrMdoNode(int viewNum);

  void updateMdlPos();
  void nodeInfoSetup(u32 &size);
  void nodeInfoWorkSetup(u8 *work, u32 &size);
  void calcOfsMat();
  const char *getNodeName(int index) const;
  int getNodeIdx(const char *name) const;
  void setNodeMatrix(int index, const mm::Mat44 &matrix);
  const mm::Mat44 &getNodeMatrix(int index) const;
  mm::Mat44 *getNodeMatrixPtr(int index);
  int getNodeWorkSize();
  void calcNodeWorkSetup(u8 *work);

  u8 _16c[0x170 - 0x16c];
  grlib::CGLibEtcUniformBlock *unknown170; // Inferred role: etc uniform; original member name unknown.
  u8 unknown178;                           // Inferred role: setup flags; original member name unknown.
  u8 unknown179;                           // Inferred role: seam flag; original member name unknown.
  s16 unknown17a;                          // Inferred role: uniform index; original member name unknown.
  s16 unknown17c;                          // Inferred role: material index; original member name unknown.
  s16 unknown17e;                          // Inferred role: previous material index; original member name unknown.
  s16 m_nodeMax;
  s16 unknown182; // Inferred role: first value of the node table, stored by DrMdoNode::nodeInfoSetup; original member name unknown.
  s16 unknown184; // Inferred role: unknown, cleared by the constructor together with m_nodeMax and unknown182 (one 64 bit store, 0x710082b03c); original member name unknown.
  s16 unknown186; // Inferred role: unknown, cleared by the constructor with unknown184 (0x710082b03c); original member name unknown.
  s32 unknown188; // Inferred role: unknown, cleared by the constructor (0x710082b03c); original member name unknown.
  u8 _18c[0x190 - 0x18c];
};

static_assert(offsetof(DrMdoNode, unknown170) == 0x170, "");
static_assert(offsetof(DrMdoNode, unknown178) == 0x178, "");
static_assert(offsetof(DrMdoNode, unknown17a) == 0x17a, "");
static_assert(offsetof(DrMdoNode, unknown17c) == 0x17c, "");
static_assert(offsetof(DrMdoNode, m_nodeMax) == 0x180, "");
static_assert(sizeof(DrMdoNode) == 0x190, "");

} // namespace ml
