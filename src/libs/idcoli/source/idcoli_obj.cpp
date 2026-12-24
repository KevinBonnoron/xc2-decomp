#include <string.h>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_util_coli.h"

namespace idcoli {

IDColiObj::IDColiObj() {
  unknown10 = nullptr;
  unknown1c = 0;
  unknown20 = 9;
  unknown18 = 3;
  m_userData = nullptr;
  unknown08 = nullptr;
  memset(&m_materialData, 0, sizeof(m_materialData));
}

void IDColiObj::release() {
  m_userData = nullptr;
  unknown1c |= 1 << IDColiManager::s_nStkIdx;
}

void IDColiObj::setDeleteCall() { unknown1c |= 1 << IDColiManager::s_nStkIdx; }

bool IDColiObj::isDeleteAll() const { return (unknown1c & 3) != 0; }

} // namespace idcoli
