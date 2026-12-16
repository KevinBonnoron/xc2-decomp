#include "dr/dr_mdo_node.h"

#include <string.h>

#include "dr/dr_man.h"
#include "dr/dr_mdo_mat.h"
#include "mm_math/mm_mat44.h"

namespace ml {

// 0x710082b03c, 65 instructions: DrMdoMat's constructor inlined and the zero run 0x180..0x18b (one memset of 12 bytes, stored after the vtable). The chain is DrMdoMat, DrMdoNode,
// DrMdoAnim, DrMdoSetup, DrMdoCtl: this constructor ends with `str x8, [x19]` before the run, while DrMdoAnim and the derived constructors inline it before their own vtable store.
// With DrMdoAnim as the base of DrMdoNode the run sits in the wrong constructor (the pattern of DrMdoNode and DrMdoAnim swaps).
DrMdoNode::DrMdoNode(int viewNum) : DrMdoMat(viewNum), m_nodeMax(0), unknown182(0), unknown184(0), unknown186(0), unknown188(0) {}

// Inferred role: node table of the model data; original name unknown.
static const unknown740 *unknown067(const MdoWrkMatRes *matRes) { return reinterpret_cast<const unknown740 *>(reinterpret_cast<const u8 *>(matRes->unknown20) + matRes->unknown20->unknown28); }

// Inferred role: node infos of the node table; original name unknown.
static const unknown741 *unknown065(const unknown740 *table) { return reinterpret_cast<const unknown741 *>(reinterpret_cast<const u8 *>(table) + table->unknown08); }

// The node count is stored first and the work size read from it before the size is read again (0x7100805384..0x71008053b8): with `size += getNodeWorkSize() + 0x48` the reload of
// the size ranks below the sum and the game's `add w8, w8, w9` (sum first) comes out as `add w8, w9, w8`.
void DrMdoNode::nodeInfoSetup(u32 &size) {
  size += -size & 0xf;
  const unknown740 *table = unknown067(unknown30);
  m_nodeMax = table->unknown04;
  unknown182 = table->unknown00;
  int workSize = getNodeWorkSize();
  size = size + workSize + 0x48;
}

int DrMdoNode::getNodeWorkSize() { return m_nodeMax << 7; }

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
