#include "dr/dr_mdo_node.h"

#include <math.h>
#include <string.h>

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_shd_uniform_block_man.h"
#include "ml/align.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"

namespace grlib {
class CGLibTriUniformBlock;
} // namespace grlib

namespace ml {

// 0x710082b03c, 65 instructions: DrMdoMat's constructor inlined and the zero run 0x180..0x18b (one memset of 12 bytes, stored after the vtable). The chain is DrMdoMat, DrMdoNode,
// DrMdoAnim, DrMdoSetup, DrMdoCtl: this constructor ends with `str x8, [x19]` before the run, while DrMdoAnim and the derived constructors inline it before their own vtable store.
// With DrMdoAnim as the base of DrMdoNode the run sits in the wrong constructor (the pattern of DrMdoNode and DrMdoAnim swaps).
DrMdoNode::DrMdoNode(int viewNum) : DrMdoMat(viewNum), m_nodeMax(0), unknown182(0), unknown184(0.0f), unknown188(0), unknown18a(0) {}

// Inferred role: node table of the model data; original name unknown.
static const unknown740 *unknown067(const MdoWrkMatRes *matRes) { return reinterpret_cast<const unknown740 *>(reinterpret_cast<const u8 *>(matRes->unknown20) + matRes->unknown20->unknown28); }

// Inferred role: node infos of the node table; original name unknown.
static const unknown741 *unknown065(const unknown740 *table) { return reinterpret_cast<const unknown741 *>(reinterpret_cast<const u8 *>(table) + table->unknown08); }

void DrMdoNode::updateMdlPos() {
  mm::Vec3 axis(m_matrix.rows[0][0] + m_matrix.rows[1][0] + m_matrix.rows[2][0],
                m_matrix.rows[0][1] + m_matrix.rows[1][1] + m_matrix.rows[2][1],
                m_matrix.rows[0][2] + m_matrix.rows[1][2] + m_matrix.rows[2][2]);
  f32 scale = axis.unknown007() * MDL_SCALE_PARAMS;
  unknowne8 = scale;
  mm::Aabb box;
  box.max = mm::Vec3(-100000.0f, -100000.0f, -100000.0f);
  box.min = mm::Vec3(100000.0f, 100000.0f, 100000.0f);
  if (m_nodeMax == 0) {
    mm::mtl::FixedArray<mm::Vec3, 8> corners;
    const unknown022 *mesh = unknown30->unknown20;
    corners[0] = mm::Vec3(mesh->unknown04.x, mesh->unknown04.y, mesh->unknown04.z);
    corners[1] = mm::Vec3(mesh->unknown04.x, mesh->unknown04.y, mesh->unknown10.z);
    corners[2] = mm::Vec3(mesh->unknown10.x, mesh->unknown04.y, mesh->unknown04.z);
    corners[3] = mm::Vec3(mesh->unknown10.x, mesh->unknown04.y, mesh->unknown10.z);
    corners[4] = mm::Vec3(mesh->unknown04.x, mesh->unknown10.y, mesh->unknown04.z);
    corners[5] = mm::Vec3(mesh->unknown04.x, mesh->unknown10.y, mesh->unknown10.z);
    corners[6] = mm::Vec3(mesh->unknown10.x, mesh->unknown10.y, mesh->unknown04.z);
    corners[7] = mm::Vec3(mesh->unknown10.x, mesh->unknown10.y, mesh->unknown10.z);
    for (int i = 0; i < 8; i++) {
      mm::Vec3 position = m_matrix.unknown023(corners[i]);
      box.max.x = box.max.x > position.x ? box.max.x : position.x;
      box.max.y = box.max.y > position.y ? box.max.y : position.y;
      box.max.z = box.max.z > position.z ? box.max.z : position.z;
      box.min.x = box.min.x < position.x ? box.min.x : position.x;
      box.min.y = box.min.y < position.y ? box.min.y : position.y;
      box.min.z = box.min.z < position.z ? box.min.z : position.z;
    }
  } else {
    f32 nodeScale = scale * MDL_SCALE_PARAMS;
    const unknown740 *table = unknown067(unknown30);
    const mm::Mat44 *nodes = unknown60[DrMan::s_nDblMemIdx];
    const unknown742 *boxes = reinterpret_cast<const unknown742 *>(reinterpret_cast<const u8 *>(table) + table->unknown14);
    const unknown741 *infos = unknown065(table);
    for (int i = 0; i < m_nodeMax; i++, nodes++, infos++) {
      if (infos->unknown04 <= 0.0f) {
        continue;
      }
      const mm::Mat44 &node = *nodes;
      mm::Vec3 local;
      if ((infos->unknown08 & unknown741::FLAG_UNKNOWN_1) == 0) {
        local = node.unknown004();
      } else {
        node.unknown031(local, mm::Vec3(boxes[infos->unknown0c].unknown00.x, boxes[infos->unknown0c].unknown00.y, boxes[infos->unknown0c].unknown00.z));
      }
      mm::Vec3 position = m_matrix.unknown023(local);
      mm::Vec3 nodeAxis(node.rows[0][0] + node.rows[1][0] + node.rows[2][0], node.rows[0][1] + node.rows[1][1] + node.rows[2][1], node.rows[0][2] + node.rows[1][2] + node.rows[2][2]);
      f32 radius = nodeScale * nodeAxis.unknown007() * infos->unknown04;
      mm::Vec3 lo(position.x - radius, position.y - radius, position.z - radius);
      mm::Vec3 hi(position.x + radius, position.y + radius, position.z + radius);
      box.max.x = box.max.x > hi.x ? box.max.x : hi.x;
      box.max.y = box.max.y > hi.y ? box.max.y : hi.y;
      box.max.z = box.max.z > hi.z ? box.max.z : hi.z;
      box.min.x = box.min.x < lo.x ? box.min.x : lo.x;
      box.min.y = box.min.y < lo.y ? box.min.y : lo.y;
      box.min.z = box.min.z < lo.z ? box.min.z : lo.z;
    }
  }
  m_AABBMax = box.max;
  m_AABBMin = box.min;
  unknown140 = box.max;
  unknown140 -= box.min;
  unknown140 *= 0.5f;
  mm::Vec3 half = unknown140;
  f32 length = half.unknown007();
  mm::Vec3 center = unknown140 + m_AABBMin;
  mm::Vec3 delta = m_center - center;
  m_length = length;
  if (delta.unknown005(delta) >= length * length) {
    unknown168 |= 1;
  }
  m_center = center;
  if (m_nodeMax == 0) {
    unknown150 = center;
    unknown164 = m_length;
  } else {
    unknown164 = half.unknown007();
    unknown150 = half;
    unknown150 += box.min;
  }
  calcMdlNodeCheck();
}

// The node count is stored first and the work size read from it before the size is read again (0x7100805384..0x71008053b8): with `size += getNodeWorkSize() + 0x48` the reload of
// the size ranks below the sum and the game's `add w8, w8, w9` (sum first) comes out as `add w8, w9, w8`.
void DrMdoNode::nodeInfoSetup(u32 &size) {
  size = unknown991<16>(size);
  const unknown740 *table = unknown067(unknown30);
  m_nodeMax = table->unknown04;
  unknown182 = table->unknown00;
  int workSize = getNodeWorkSize();
  size = size + workSize + 0x48;
}

int DrMdoNode::getNodeWorkSize() { return m_nodeMax << 7; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: copies a node matrix from the model data element by element; with the loops in the caller the destination is indexed again for each element (371 instructions against 347).
static void copyNodeMatrix(mm::Mat44 &matrix, const mm::Mat44 &source) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      matrix.rows[i][j] = source.rows[i][j];
    }
  }
}

void DrMdoNode::nodeInfoWorkSetup(u8 *work, u32 &size) {
  size = unknown991<16>(size);
  calcNodeWorkSetup(work + size);
  const unknown740 *table = unknown067(unknown30);
  const mm::Mat44 *matrices = reinterpret_cast<const mm::Mat44 *>(reinterpret_cast<const u8 *>(table) + table->unknown0c);
  for (int i = 0; i < m_nodeMax; i++) {
    copyNodeMatrix(unknown60[0][i], matrices[i]);
    unknown60[0][i].unknown012();
    memcpy(&unknown60[1][i], &unknown60[0][i], sizeof(mm::Mat44));
  }
  size += m_nodeMax * 0x80;
  unknown30->unknown98 = reinterpret_cast<grlib::CGLibTriUniformBlock *>(work + size);
  size += 0x48;
  DrShdUniformBlockMan::createUniformBoneObj(unknown30->unknown98, unknown182);
  unknownfc |= 0x2000000;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: sets or clears the visible flag of the node and restarts its frames while the camera is inside. User: DrMdoNode::calcMdlNodeCheck (0x710082ce64). Written in the function
// (30 forms: nested ifs, a kept flag, one test behind the join) it gives 928 instructions with `cbnz w10` for the game's `tbnz w10, #0` at 0x710082d004: only an early return keeps the last
// store away from that test.
static inline void updateStayFrames(DrMdoNode *node, bool isInside) {
  if (node->unknown18a >= 0) {
    node->unknownfc |= DrMdoNode::unknown027_29;
    if (!isInside) {
      return;
    }
  } else {
    node->unknown18a = 0;
    if (isInside) {
      node->unknownfc |= DrMdoNode::unknown027_29;
    } else {
      node->unknownfc &= ~DrMdoNode::unknown027_29;
      return;
    }
  }
  node->unknown18a = 30;
}

void DrMdoNode::calcMdlNodeCheck() {
  if (!(unknownfc & unknown027_14)) {
    unknown184 = 0.0f;
    unknown188 = 0;
    if (!(unknownfc & unknown027_28)) {
      unknown18a = 0;
      unknownfc &= ~unknown027_29;
      return;
    }
  }
  const DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  f32 margin = view->unknown4c8;
  bool isInside = false;
  bool isInBox = false;
  if (!(margin + m_AABBMax.x < view->unknown400.x || m_AABBMin.x - margin > view->unknown400.x || margin + m_AABBMax.z < view->unknown400.z || m_AABBMin.z - margin > view->unknown400.z ||
        margin + m_AABBMax.y < view->unknown400.y || m_AABBMin.y - margin > view->unknown400.y)) {
    if (m_nodeMax == 0) {
      isInside = true;
    } else {
      int inside = 0;
      u8 inBox = 0;
      const mm::Mat44 *matrices = unknown60[DrMan::s_nDblMemIdx];
      const unknown740 *table = unknown067(unknown30);
      const unknown741 *infos = unknown065(table);
      if (table->unknown14 != 0) {
        const unknown742 *boxes = reinterpret_cast<const unknown742 *>(reinterpret_cast<const u8 *>(table) + table->unknown14);
        mm::Mat44 world;
        const unknown741 *info = infos;
        const mm::Mat44 *matrix = matrices;
        for (int i = 0; i < m_nodeMax; i++, info++, matrix++) {
          if (info->unknown04 <= 0.0f) {
            continue;
          }
          world.unknown009(*matrix, m_matrix);
          // The three terms of the determinant, one local each: the game computes all of them before the sum, and each product is minor * element (its operand order at 0x710082d6e0).
          f32 term0 = (world.rows[1][1] * world.rows[2][2] - world.rows[1][2] * world.rows[2][1]) * world.rows[0][0];
          f32 term1 = (world.rows[1][0] * world.rows[2][2] - world.rows[1][2] * world.rows[2][0]) * world.rows[0][1];
          f32 term2 = (world.rows[1][0] * world.rows[2][1] - world.rows[2][0] * world.rows[1][1]) * world.rows[0][2];
          if (term0 - term1 + term2 <= 0.001f) {
            continue;
          }
          world.unknown012();
          const mm::Vec3 point = world.unknown023(view->unknown400);
          const unknown742 &box = boxes[info->unknown0c];
          f32 localX = point.x - box.unknown00.x;
          f32 extentX = box.unknown10.x;
          if (margin + extentX >= localX && -extentX - margin <= localX) {
            f32 localZ = point.z - box.unknown00.z;
            f32 extentZ = box.unknown10.z;
            if (margin + extentZ >= localZ && -extentZ - margin <= localZ) {
              f32 localY = point.y - box.unknown00.y;
              f32 extentY = box.unknown10.y;
              if (margin + extentY >= localY && -extentY - margin <= localY) {
                inside = 1;
                if (extentX >= localX && localX >= -extentX && extentZ >= localZ && localZ >= -extentZ && extentY >= localY && localY >= -extentY) {
                  inBox = 1;
                }
                break;
              }
            }
          }
        }
      } else {
        const unknown741 *info = infos;
        const mm::Mat44 *matrix = matrices;
        for (int i = 0; i < m_nodeMax; i++, info++, matrix++) {
          if (info->unknown04 <= 0.0f) {
            continue;
          }
          // The game computes the length of this sum and never uses it (`fsqrt` and the call of sqrtf at 0x710082dbe8).
          f32 x = matrix->rows[0][0] + matrix->rows[1][0] + matrix->rows[2][0];
          f32 y = matrix->rows[0][1] + matrix->rows[1][1] + matrix->rows[2][1];
          f32 z = matrix->rows[0][2] + matrix->rows[1][2] + matrix->rows[2][2];
          sqrtf(x * x + y * y + z * z);
          if (m_AABBMax.x >= view->unknown400.x && m_AABBMin.x <= view->unknown400.x && m_AABBMax.z >= view->unknown400.z && m_AABBMin.z <= view->unknown400.z && m_AABBMax.y >= view->unknown400.y &&
              m_AABBMin.y <= view->unknown400.y) {
            inside = 1;
            break;
          }
        }
      }
      isInside = inside != 0;
      isInBox = inBox != 0;
    }
  }
  if (!(unknownfc & unknown027_28)) {
    unknown18a = 0;
    unknownfc &= ~unknown027_29;
  } else {
    if (margin + m_AABBMax.x + 1.0f < view->unknown400.x || m_AABBMin.x - margin - 1.0f > view->unknown400.x || margin + m_AABBMax.z + 1.0f < view->unknown400.z ||
        m_AABBMin.z - margin - 1.0f > view->unknown400.z || margin + m_AABBMax.y + 1.0f < view->unknown400.y || m_AABBMin.y - margin - 1.0f > view->unknown400.y) {
      unknown18a -= 10;
    } else {
      unknown18a--;
    }
    updateStayFrames(this, isInside);
  }
  if (unknownfc & unknown027_14) {
    if (isInside) {
      unknown168 |= 0x100;
      if (isInBox) {
        unknown184 = 1.0f;
      }
      unknown184 += 0.2f;
      if (unknown184 < 0.5f) {
        unknown184 = 0.5f;
      }
      if (unknown184 > 1.0f) {
        unknown184 = 1.0f;
      }
    } else {
      unknown184 -= 0.2f;
      if (unknown184 <= 0.0f) {
        unknown184 = 0.0f;
      } else {
        unknown168 |= 0x100;
      }
    }
  }
}

void DrMdoNode::calcNodeWorkSetup(u8 *work) {
  unknown60[0] = reinterpret_cast<mm::Mat44 *>(work);
  unknown60[1] = reinterpret_cast<mm::Mat44 *>(work + (m_nodeMax << 6));
}

const char *DrMdoNode::getNodeName(int index) const {
  const unknown740 *table = unknown067(unknown30);
  return reinterpret_cast<const char *>(table) + unknown065(table)[index].unknown00;
}

int DrMdoNode::getNodeIdx(const char *name) const {
  if (m_nodeMax != 0) {
    const unknown740 *table = unknown067(unknown30);
    const unknown741 *infos = unknown065(table);
    for (int index = 0; index < m_nodeMax; index++) {
      if (strcmp(name, reinterpret_cast<const char *>(table) + infos[index].unknown00) == 0) {
        return index;
      }
    }
  }
  return -1;
}

void DrMdoNode::setNodeMatrix(int index, const mm::Mat44 &matrix) {
  if (m_nodeMax != 0) {
    memcpy(&unknown60[DrMan::s_nDblStockIdx][index], &matrix, sizeof(mm::Mat44));
  }
}

const mm::Mat44 &DrMdoNode::getNodeMatrix(int index) const { return unknown60[DrMan::s_nDblStockIdx][index]; }

mm::Mat44 *DrMdoNode::getNodeMatrixPtr(int index) { return &unknown60[DrMan::s_nDblStockIdx][index]; }

} // namespace ml
