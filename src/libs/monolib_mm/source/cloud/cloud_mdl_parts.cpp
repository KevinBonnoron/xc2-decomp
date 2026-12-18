#include "cloud/cloud_mdl_parts.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"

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
