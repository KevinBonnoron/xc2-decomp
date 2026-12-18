#include "cloud/cloud_mdl_parts.h"

#include <math.h>

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_vtx_index.h"

namespace cloud {
struct CMLObjData;
} // namespace cloud

namespace cloud {

CloudMdlParts::CloudMdlParts() {
  unknown00 = 0;
  unknown04 = 0;
  unknown08 = 0;
  unknown10 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown20 = mm::Vec3(0.0f, 0.0f, 0.0f);
  // The game initialises the next three members in this order: unknown72, unknown78, unknown74.
  unknown72 = 0;
  unknown78 = 0;
  unknown74 = 0;
  unknownc0 = nullptr;
  unknownc8 = nullptr;
  unknown30.createUniform(UNKNOWN001_UNKNOWN_10, 0);
}

CloudMdlParts::~CloudMdlParts() { unknown30.releaseUniform(); }

void CloudMdlParts::setMdl(CloudMdlDataObj *mdlData, u32 index) {
  unknown68 = mdlData;
  unknown70 = index;
  const CloudMdlDataObj::unknown001 *src = &mdlData->unknown50[unknown70];
  u32 unknown00 = src->unknown50[0];
  u32 unknown04 = src->unknown50[1];
  u32 unknown08 = src->unknown50[2];
  this->unknown00 = unknown00;
  this->unknown04 = unknown04;
  this->unknown08 = unknown08;
  unknown78 = src->unknown8c;
  unknown7c = src->unknown70;
  unknown80 = src->unknown74;
  unknown84 = src->unknown78;
  unknown88 = src->unknown7c;
  unknown8c = src->unknown80;
  unknown90 = src->unknown84;
  unknown94 = src->unknown88;
  unknown98 = src->unknown90;
  unknown9c = src->unknown94;
  unknowna0 = src->unknown98;
  unknowna4 = src->unknown9c;
  unknowna8 = src->unknowna0;
  unknownac = src->unknowna4;
  unknownb0 = src->unknowna8;
  unknownb8 = src->unknownb6;
  unknown74 = src->unknownac;
  unknownb4 = (src->unknownb7 & 1) + 1;
}

void CloudMdlParts::bindVertex() {
  CloudMdlDataObj::unknown002 *entry = unknown68->unknown58 + unknown68->unknown50[unknown70].unknownb4;
  grlib::CGLibCtlVertex::setVertex(unknown68->unknown68[entry->unknown00].unknown00);
}

void CloudMdlParts::render() {
  CloudMdlDataObj::unknown002 *entry = unknown68->unknown58 + unknown68->unknown50[unknown70].unknownb4;
  unknown68->unknown68[entry->unknown00].unknown28.drawIndex(entry->unknown02, entry->unknown04 * 2);
}

// Advances the two tracked positions by the model position scaled by unknown80 and the per-axis
// factors, wraps them into the part's range and rebuilds the polygon uniform.
void CloudMdlParts::createUniform(const mm::Vec3 &pos) {
  f32 scale = unknown80 * 0.05f;
  unknown10.x += scale * (pos.x * unknowna8);
  unknown10.y += scale * (pos.y * unknownac);
  unknown10.z += scale * (pos.z * unknowna8);
  unknown20.x += scale * (pos.x * unknowna8) * 10.0f;
  unknown20.y += scale * (pos.y * unknownac) * 10.0f;
  unknown20.z += scale * (pos.z * unknowna8) * 10.0f;
  if (unknownb4 == 2) {
    unknown10.x = fmodf(unknown10.x, 256.0f);
    unknown10.y = fmodf(unknown10.y, 256.0f);
    if (unknown10.z >= 4352.0f) {
      unknown10.z -= 4352.0f;
    } else if (unknown10.z <= -4352.0f) {
      unknown10.z += 4352.0f;
    }
  } else {
    unknown10.x = fmodf(unknown10.x, 1.0f);
    unknown10.y = fmodf(unknown10.y, 1.0f);
    unknown10.z = fmodf(unknown10.z, 1.0f);
  }
  unknown20.x = fmodf(unknown20.x, 256.0f);
  unknown20.y = fmodf(unknown20.y, 256.0f);
  if (unknown20.z >= 4352.0f) {
    unknown20.z -= 4352.0f;
  } else if (unknown20.z <= -4352.0f) {
    unknown20.z += 4352.0f;
  }
  unknown30.createMdlPolyUniform(this, unknown10, unknown20, reinterpret_cast<const CMLObjData *>(unknown68->unknown50 + unknown70));
  unknown30.updateData();
}

u32 CloudMdlParts::isDisp() const {
  if ((unknown68->unknown80 & 1) == 0) {
    return false;
  }
  u32 group = unknown74;
  if (group != 0) {
    u32 bits = CloudMan::get()->unknown28[group >> 5];
    if ((bits & (1u << (group & 0x1f))) != 0) {
      return false;
    }
  }
  return true;
}

const char *CloudMdlParts::getName() const {
  const CloudMdlDataObj *data = unknown68;
  return data->unknown48 + data->unknown50[unknown70].unknownb0;
}

} // namespace cloud
