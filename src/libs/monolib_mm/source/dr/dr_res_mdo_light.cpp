#include "dr/dr_res_mdo_light.h"

#include <new>

#include "dr/dr_light_man.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_res_etc_params.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"

namespace ml {

DrResMdoLight::DrResMdoLight() : unknown00(nullptr), unknown18(0), unknown1a(2) {}

DrResMdoLight::~DrResMdoLight() { release(); }

void DrResMdoLight::release(DrResMdoLight *&light) {
  if (light != nullptr) {
    light->~DrResMdoLight();
    light = nullptr;
  }
}

void DrResMdoLight::release() {
  if (unknown00 != nullptr) {
    DrMan *man = DrMan::getIns();
    if (unknown18 > 0) {
      DrLightMan *lightMan = man->unknown588;
      for (s32 i = 0; i < unknown18; i++) {
        DrLightObj *light = unknown00[i];
        if (light != nullptr) {
          if (light->isPnt()) {
            lightMan->releasePntLight(static_cast<DrLightObjPnt *>(unknown00[i]));
          } else {
            lightMan->releaseSptLight(static_cast<DrLightObjSpt *>(unknown00[i]));
          }
        }
      }
    }
    unknown18 = 0;
    unknown00 = nullptr;
  }
}

int DrResMdoLight::setup(u8 *work, const u8 *resource, const u8 *lightResource) {
  const unknown001 *header = reinterpret_cast<const unknown001 *>(resource);
  const unknown003 *lightHeader = reinterpret_cast<const unknown003 *>(lightResource);
  unknown08 = reinterpret_cast<const unknown002 *>(resource + header->unknown2c);
  unknown10 = lightResource + lightHeader->unknown30;
  unknown00 = reinterpret_cast<DrLightObj **>(work);
  unknown18 = 0;
  return unknown08->unknown00 * 8 + sizeof(DrResMdoLight);
}

int DrResMdoLight::calcWorkSize(const u8 *resource) {
  const unknown001 *header = reinterpret_cast<const unknown001 *>(resource);
  const unknown002 *table = reinterpret_cast<const unknown002 *>(resource + header->unknown2c);
  return table->unknown00 * 8 + sizeof(DrResMdoLight);
}

int DrResMdoLight::create(u8 *work, const u8 *resource, const u8 *lightResource) {
  DrResMdoLight *light = new (work) DrResMdoLight();
  return light->setup(work + sizeof(DrResMdoLight), resource, lightResource);
}

void DrResMdoLight::lgtCreate() {
  if (unknown1a & 1) {
    return;
  }
  DrLightMan *lightMan = DrMan::getIns()->unknown588;
  if (lightMan == nullptr) {
    return;
  }
  const unknown004 *header = reinterpret_cast<const unknown004 *>(unknown10);
  unknown1a |= 1;
  const unknown005 *data = reinterpret_cast<const unknown005 *>(unknown10 + header->unknown08);
  const mm::Mat44 *matrix = reinterpret_cast<const mm::Mat44 *>(unknown10 + header->unknown0c);
  unknown18 = header->unknown04;
  // s64 counter: s32 and int swap the two offset adds of the latch (2 rows of 110), size_t gives 109 instructions, u32 61 rows, a matrix pointer walk 113 instructions.
  for (s64 i = 0; i < header->unknown04; i++, data++) {
    if (data->unknown06 == 0) {
      DrLightObjPnt *light = lightMan->createInstantPntLight();
      mm::Col3 color = data->unknown08;
      color.r *= data->unknown14;
      color.g *= data->unknown14;
      color.b *= data->unknown14;
      light->unknown90 = color;
      light->unknowna4 = data->unknown20 == 0.0f ? 1.0f : data->unknown20;
      if (data->unknown04 & 2) {
        light->setSubtractOn(true);
      }
      if (data->unknown2c != 0.0f) {
        light->m_size = data->unknown2c;
      }
      light->unknownb4[0] = data->unknown1c;
      light->unknownb4[1] = data->unknown18;
      light->setMat(matrix[i]);
      unknown00[i] = light;
    } else {
      DrLightObjSpt *light = lightMan->createInstantSptLight();
      mm::Col3 color = data->unknown08;
      color.r *= data->unknown14;
      color.g *= data->unknown14;
      color.b *= data->unknown14;
      light->unknownb0 = color;
      light->unknownc8 = data->unknown20 == 0.0f ? 1.0f : data->unknown20;
      if (data->unknown2c != 0.0f) {
        light->m_size = data->unknown2c;
      }
      if (data->unknown04 & 2) {
        light->setSubtractOn(true);
      }
      light->unknowndc = data->unknown1c;
      light->unknowne4 = data->unknown18;
      light->unknowne0 = data->unknown24;
      light->unknownbc = data->unknown28;
      light->setMat(matrix[i]);
      unknown00[i] = light;
    }
  }
}

void DrResMdoLight::setDisp(bool isDisp) {
  if (isDisp) {
    unknown1a |= 2;
  } else {
    unknown1a &= ~2;
  }
}

void DrResMdoLight::lgtCall_col_r(f32 *color, DrResEtcParams *params) { color[0] = params->m_params; }

void DrResMdoLight::lgtCall_col_g(f32 *color, DrResEtcParams *params) { color[1] = params->m_params; }

void DrResMdoLight::lgtCall_col_b(f32 *color, DrResEtcParams *params) { color[2] = params->m_params; }

void DrResMdoLight::lgtCall_col_inv(f32 *color, DrResEtcParams *params) { color[3] = params->m_params; }

} // namespace ml
