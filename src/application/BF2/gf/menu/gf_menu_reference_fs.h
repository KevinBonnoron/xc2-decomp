#pragma once
#include <stddef.h>

#include "gf/gf_allocator.h"
#include "gf/menu/list/gf_menu_field_skill_list.h"
#include "mm_mtl/reference_object.h"

namespace gf {

class GfMenuReferenceFs : public mm::mtl::ReferenceObject {
public:
  virtual void getFs(MenuFieldSkill &fs) const;

  MenuFieldSkill m_menuFieldSkill; // Inferred role: field skill; original member name unknown.
};

static_assert(offsetof(GfMenuReferenceFs, m_menuFieldSkill) == 0x0c, "");

// Inferred role: creates an empty field skill reference; original name unknown (game assert lines name gf_menu_reference_fs.h).
#line 57
inline GfMenuReferenceFs *unknown291() { return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuReferenceFs; }

} // namespace gf
