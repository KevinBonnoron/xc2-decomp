#include "cloud/cloud_mdl_parts.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"

namespace cloud {

CloudMdlParts::CloudMdlParts() {
  unknown00 = nullptr;
  unknown08 = 0;
  unknown10 = nullptr;
  unknown18 = 0;
  unknown20 = nullptr;
  unknown28 = 0;
  // The game initialises the next three members in this order: unknown72, unknown78, unknown74.
  unknown72 = 0;
  unknown78 = 0;
  unknown74 = 0;
  unknownc0 = nullptr;
  unknownc8 = nullptr;
  unknown30.createUniform(UNKNOWN001_UNKNOWN_10, 0);
}

CloudMdlParts::~CloudMdlParts() { unknown30.releaseUniform(); }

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
