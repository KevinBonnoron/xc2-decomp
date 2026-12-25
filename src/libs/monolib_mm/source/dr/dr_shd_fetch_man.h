#pragma once
#include <stddef.h>

#include "dr/dr_res_list_head.h"
#include "types.h"

namespace ml {

class DrMan;
class DrShdFetchObj;
struct MdsMatVertexInfo;

class DrShdFetchMan {
public:
  DrShdFetchMan(DrMan *drMan);
  ~DrShdFetchMan();
  DrShdFetchObj *createFetchObj(int num, const MdsMatVertexInfo *infos);
  void releaseFetchObj(DrShdFetchObj *obj);

  unknown198<DrShdFetchObj> unknown00; // Inferred role: fetch objects; original member name unknown.
  DrMan *m_drMan;                      // Inferred role: dr manager; original member name unknown.
  s32 unknown18;                       // Inferred role: fetch object count; original member name unknown.
};

static_assert(offsetof(DrShdFetchMan, m_drMan) == 0x10, "");
static_assert(offsetof(DrShdFetchMan, unknown18) == 0x18, "");

} // namespace ml
