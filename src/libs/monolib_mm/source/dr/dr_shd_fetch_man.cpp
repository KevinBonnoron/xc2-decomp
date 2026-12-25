#include "dr/dr_shd_fetch_man.h"

#include "dr/dr_shd_fetch_obj.h"

namespace ml {

DrShdFetchMan::DrShdFetchMan(DrMan *drMan) : unknown00(), m_drMan(drMan), unknown18(0) {}

DrShdFetchMan::~DrShdFetchMan() { unknown00.unknown005(); }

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
