#pragma once
#include "mm/mm_std_base.h"
#include "types.h"

namespace wnd {

// WindManager::buildWorld (0x71001af4a4) asserts at 217/218 on the local array and 231/232 on the
// const resource. Its area index is widened only after the bounds check (0x71001af668).
template <typename T> class Array {
public:
#line 216
  T &operator[](u32 index) {
    MM_ASSERT(m_pElements);
    MM_ASSERT(index < m_size);
    return m_pElements[index];
  }

#line 230
  const T &operator[](u32 index) const {
    MM_ASSERT(m_pElements);
    MM_ASSERT(index < m_size);
    return m_pElements[index];
  }

  u32 size() const { return m_size; }

  T *m_pElements;
  u32 m_size;
};

} // namespace wnd
