#pragma once
#include <stddef.h>

#include "dr/dr_mdo_mat.h"
#include "mm_math/mm_vec3_na.h"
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
  u8 _10[0x14 - 0x10];
  u32 unknown14; // Inferred role: offset of the node boxes, 0 without boxes; original member name unknown.
};

static_assert(offsetof(unknown740, unknown08) == 0x08, "");
static_assert(offsetof(unknown740, unknown14) == 0x14, "");

// Inferred role: box of a node in its own space; original type name unknown.
struct unknown742 {
  mm::Vec3NA unknown00; // Inferred role: center; original member name unknown.
  u8 _0c[0x10 - 0x0c];
  mm::Vec3NA unknown10; // Inferred role: half size; original member name unknown.
  u8 _1c[0x20 - 0x1c];
};

static_assert(offsetof(unknown742, unknown10) == 0x10, "");
static_assert(sizeof(unknown742) == 0x20, "");

// Inferred role: node info of the model data; original type name unknown.
struct unknown741 {
  enum Flag {
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: the node sits at the center of its box; original name unknown.
  };

  u32 unknown00; // Inferred role: name offset from the node table; original member name unknown.
  f32 unknown04; // Inferred role: radius; original member name unknown.
  u32 unknown08; // Inferred role: flags; original member name unknown.
  u16 unknown0c; // Inferred role: index of the box; original member name unknown.
  u8 _0e[0x18 - 0x0e];
};

static_assert(sizeof(unknown741) == 0x18, "");

class DrMdoNode : public DrMdoMat {
public:
  DrMdoNode(int viewNum);

  void updateMdlPos();
  void calcMdlNodeCheck();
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
  f32 unknown184; // Inferred role: read as a float by DrMdoCtlNom::updateEtcMdl (0x71008076b4), cleared by the constructor (0x710082b03c); original member name unknown.
  u16 unknown188; // Role and original member name unknown; cleared by the constructor (0x710082b03c) and by calcMdlNodeCheck.
  s16 unknown18a; // Inferred role: frames for which the node stays visible after the camera left it; original member name unknown.
  u8 _18c[0x190 - 0x18c];
};

static_assert(offsetof(DrMdoNode, unknown170) == 0x170, "");
static_assert(offsetof(DrMdoNode, unknown178) == 0x178, "");
static_assert(offsetof(DrMdoNode, unknown17a) == 0x17a, "");
static_assert(offsetof(DrMdoNode, unknown17c) == 0x17c, "");
static_assert(offsetof(DrMdoNode, m_nodeMax) == 0x180, "");
static_assert(sizeof(DrMdoNode) == 0x190, "");

} // namespace ml
