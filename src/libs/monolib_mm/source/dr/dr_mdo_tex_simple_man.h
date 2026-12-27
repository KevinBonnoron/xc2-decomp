#pragma once
#include <stddef.h>

#include "dr/dr_res_list_head.h"

namespace ml {

class DrMan;
class DrResMdoTexSimple;

class DrMdoTexSimpleMan {
public:
  DrMdoTexSimpleMan(DrMan *drMan);
  ~DrMdoTexSimpleMan();
  DrResMdoTexSimple *createTextureObj(const void *data, int size, bool isMiddle);
  void update();

  DrMan *m_drMan;                             // Inferred role: dr manager; original member name unknown.
  unknown198<DrResMdoTexSimple> unknown08[2]; // Inferred role: textures created per buffer, first and last; original member name unknown.
  unknown198<DrResMdoTexSimple> unknown28;    // Inferred role: textures that update has created, first and last; original member name unknown.
  unknown198<DrResMdoTexSimple> unknown38;    // Inferred role: released textures, first and last; original member name unknown.
};

static_assert(offsetof(DrMdoTexSimpleMan, unknown08) == 0x08, "");
static_assert(offsetof(DrMdoTexSimpleMan, unknown28) == 0x28, "");
static_assert(offsetof(DrMdoTexSimpleMan, unknown38) == 0x38, "");
static_assert(sizeof(DrMdoTexSimpleMan) == 0x48, "");

} // namespace ml
