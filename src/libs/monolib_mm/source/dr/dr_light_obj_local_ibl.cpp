#include "dr/dr_light_obj_local_ibl.h"

#include <math.h>

#include "dr/irrvol.h"
#include "grlib/cglib_texture_buffer.h"

namespace ml {

DrLightObjLocalIBL::DrLightObjLocalIBL()
    : unknown30(0.0f, 0.0f, 0.0f), unknown40(nullptr), unknown48(0), unknown110(0.0f, 0.0f, 0.0f), unknown120(0.0f), unknown124(2), unknown128(0), unknown1c0(2), unknown240(nullptr) {}

DrLightObjLocalIBL::~DrLightObjLocalIBL() {}

void DrLightObjLocalIBL::updateIBL() {}

void DrLightObjLocalIBL::setup(const DrLocalIBLSetting &setting) {
  unknown40 = setting.unknowne0;
  int level = static_cast<u16>(unknown40->getMipmap()) - 2;
  unknown48 = level > 0 ? level : 0;
  irrvol::convertSHMatrix(unknown50[0], setting.unknownc8[0]);
  irrvol::convertSHMatrix(unknown50[1], setting.unknownc8[1]);
  irrvol::convertSHMatrix(unknown50[2], setting.unknownc8[2]);
  unknown140 = setting.unknown20;
  unknown180.unknown014(unknown140);
  unknown110 = unknown140.unknown004();
  unknown130 = setting.unknowna0;
  unknown128 = setting.unknown14;
  unknown124 = setting.unknown10;
  switch (unknown124) {
  case 0:
    unknown120 = sqrtf(unknown130.x * unknown130.x + unknown130.y * unknown130.y + unknown130.z * unknown130.z);
    break;
  case 1:
    unknown120 = unknown130.x;
    break;
  }
  unknown230 = setting.unknown00;
  unknown1c4 = (setting.unknownc4 & 0x40) != 0;
  if (unknown1c4) {
    unknown1c0 = setting.unknownc0;
    unknown1d0.unknown014(setting.unknown60);
    switch (unknown1c0) {
    case 0:
      unknown210 = mm::Vec4(80000.0f / setting.unknownb0.x, 80000.0f / setting.unknownb0.y, 80000.0f / setting.unknownb0.z, 0.0f);
      unknown220 = mm::Vec4(-unknown210.x, -unknown210.y, -unknown210.z, -unknown210.w);
      if (setting.unknownc4 & 0x01) {
        unknown210.x = 1.0f;
      }
      if (setting.unknownc4 & 0x02) {
        unknown210.y = 1.0f;
      }
      if (setting.unknownc4 & 0x04) {
        unknown210.z = 1.0f;
      }
      if (setting.unknownc4 & 0x08) {
        unknown220.x = -1.0f;
      }
      if (setting.unknownc4 & 0x10) {
        unknown220.y = -1.0f;
      }
      if (setting.unknownc4 & 0x20) {
        unknown220.z = -1.0f;
      }
      break;
    case 1:
      unknown210.x = setting.unknownb0.x;
      break;
    }
  }
  unknown240 = setting.unknowne8;
}

} // namespace ml
