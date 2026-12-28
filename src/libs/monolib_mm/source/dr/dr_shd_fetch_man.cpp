#include "dr/dr_shd_fetch_man.h"

#include "dr/dr_man.h"
#include "dr/dr_res_fetch.h"
#include "dr/dr_shd_fetch_obj.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrShdFetchMan::DrShdFetchMan(DrMan *drMan) : unknown00(), m_drMan(drMan), unknown18(0) {}

DrShdFetchMan::~DrShdFetchMan() { unknown00.unknown005(); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves;
// rename if a sibling build gives a symbol. User: createFetchObj (0x710089ca20). Without it the loop written in createFetchObj gives 93
// instructions of 98 (tried with the bit set passed and copied, 2 forms).
static DrShdFetchObj *findFetchObj(DrShdFetchObj *obj, const unknown203 &bits, u32 size) {
  for (; obj != nullptr; obj = obj->unknown08) {
    if (obj->unknown10.matches(bits, size)) {
      obj->unknown1c++;
      return obj;
    }
  }
  return nullptr;
}

DrShdFetchObj *DrShdFetchMan::createFetchObj(int num, const MdsMatVertexInfo *infos) {
  u32 size = 0;
  unknown203 types;
  for (int i = 0; i < num; i++) {
    types.unknown00[infos[i].type >> 5] |= 1 << (infos[i].type & 0x1f);
    size += infos[i].offset;
  }
  DrShdFetchObj *obj = findFetchObj(unknown00.unknown00, types, size);
  if (obj != nullptr) {
    return obj;
  }
  obj = new (m_drMan->unknown10) DrShdFetchObj(types.unknown00[0], types.unknown00[1], size, num, infos);
  if (obj != nullptr) {
    unknown00.unknown004(obj);
  }
  unknown18++;
  return obj;
}

void DrShdFetchMan::releaseFetchObj(DrShdFetchObj *obj) {
  obj->unknown1c--;
  if (obj->unknown1c < 0) {
    obj->unknown1c = 0;
  }
  if (obj->unknown1c <= 0) {
    unknown00.unknown001(obj);
    delete obj;
    unknown18--;
  }
}

} // namespace ml
