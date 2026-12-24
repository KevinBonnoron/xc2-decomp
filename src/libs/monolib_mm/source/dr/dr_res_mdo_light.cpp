#include "dr/dr_res_mdo_light.h"

#include <math.h>
#include <new>

#include "dr/dr_light_man.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_etc_params.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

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
      mm::Col3 color(data->unknown08.r, data->unknown08.g, data->unknown08.b);
      color.r *= data->unknown08.a;
      color.g *= data->unknown08.a;
      color.b *= data->unknown08.a;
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
      mm::Col3 color(data->unknown08.r, data->unknown08.g, data->unknown08.b);
      color.r *= data->unknown08.a;
      color.g *= data->unknown08.a;
      color.b *= data->unknown08.a;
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

// Inferred role: writes the color of a light with its animations applied to color; original name unknown.
static const mm::Col4 &unknown906(const DrResMdoLight::unknown005 *data, const DrResMdoLight::unknown006 *anim, const DrResMdoLight::unknown007 *callbacks, DrResEtcPamObj *pamObj, mm::Col4 &color) {
  color.r = data->unknown08.r;
  color.g = data->unknown08.g;
  color.b = data->unknown08.b;
  color.a = data->unknown08.a;
  const DrResMdoLight::unknown007 *callback = &callbacks[anim->unknown04];
  for (int i = 0; i < anim->unknown02; i++, callback++) {
    DrResMdoLight::s_pCallLgtVal[callback->unknown02](&color.r, &pamObj->m_drResEtcParams[callback->unknown00]);
  }
  return color;
}

void DrResMdoLight::update(const mm::Mat44 *prevMatrix, const mm::Mat44 &matrix, DrResEtcPamObj *pamObj, f32 ratio) {
  // The color statements are written out in both light arms: with a shared helper for them update gets 655 instructions against 671 (ruling 8).
  const unknown002 *table = unknown08;
  const unknown004 *header = reinterpret_cast<const unknown004 *>(unknown10);
  const unknown005 *data = reinterpret_cast<const unknown005 *>(unknown10 + header->unknown08);
  if (ratio == 0.0f && !(unknown1a & 2)) {
    for (int i = 0; i < unknown18; i++) {
      if (data[i].unknown06 == 0) {
        DrLightObjPnt *light = static_cast<DrLightObjPnt *>(unknown00[i]);
        light->unknown90.r = 0.0f;
        light->unknown90.g = 0.0f;
        light->unknown90.b = 0.0f;
      } else {
        DrLightObjSpt *light = static_cast<DrLightObjSpt *>(unknown00[i]);
        light->unknownb0.r = 0.0f;
        light->unknownb0.g = 0.0f;
        light->unknownb0.b = 0.0f;
      }
    }
    return;
  }
  const unknown006 *anim = reinterpret_cast<const unknown006 *>(reinterpret_cast<const u8 *>(table) + table->unknown04);
  const mm::Mat44 *lightMatrix = reinterpret_cast<const mm::Mat44 *>(unknown10 + header->unknown0c);
  const unknown007 *callbacks = reinterpret_cast<const unknown007 *>(reinterpret_cast<const u8 *>(table) + table->unknown0c);
  for (int i = 0; i < unknown18; i++, data++, anim++, lightMatrix++) {
    mm::Mat44 mtx;
    mtx.unknown009(prevMatrix[anim->unknown00], matrix);
    mtx.unknown009(*lightMatrix, mtx);
    mm::Vec3 axis(mtx.rows[0][0] + mtx.rows[1][0] + mtx.rows[2][0], mtx.rows[0][1] + mtx.rows[1][1] + mtx.rows[2][1], mtx.rows[0][2] + mtx.rows[1][2] + mtx.rows[2][2]);
    f32 scale = sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z) * DrMdoMat::MDL_SCALE_PARAMS;
    if (data->unknown06 == 0) {
      DrLightObjPnt *light = static_cast<DrLightObjPnt *>(unknown00[i]);
      light->setMat(mtx);
      light->unknownb4[0] = scale * data->unknown1c;
      if (data->unknown2c != 0.0f) {
        light->m_size = scale * data->unknown2c;
      }
      mm::Col4 buffer;
      mm::Col4 color = anim->unknown02 == 0 ? mm::Col4(data->unknown08.r, data->unknown08.g, data->unknown08.b, data->unknown08.a) : unknown906(data, anim, callbacks, pamObj, buffer);
      mm::Col3 rgb(color.r, color.g, color.b);
      f32 intensity = color.a * ratio;
      light->unknown90 = mm::Col3(rgb.r * intensity, rgb.g * intensity, rgb.b * intensity);
    } else {
      DrLightObjSpt *light = static_cast<DrLightObjSpt *>(unknown00[i]);
      light->setMat(mtx);
      light->unknowndc = scale * data->unknown1c;
      if (data->unknown2c != 0.0f) {
        light->m_size = scale * data->unknown2c;
      }
      mm::Col4 buffer;
      mm::Col4 color = anim->unknown02 == 0 ? mm::Col4(data->unknown08.r, data->unknown08.g, data->unknown08.b, data->unknown08.a) : unknown906(data, anim, callbacks, pamObj, buffer);
      mm::Col3 rgb(color.r, color.g, color.b);
      f32 intensity = color.a * ratio;
      light->unknownb0 = mm::Col3(rgb.r * intensity, rgb.g * intensity, rgb.b * intensity);
    }
  }
}

void (*DrResMdoLight::s_pCallLgtVal[4])(f32 *color, DrResEtcParams *params) = {
    DrResMdoLight::lgtCall_col_r,
    DrResMdoLight::lgtCall_col_g,
    DrResMdoLight::lgtCall_col_b,
    DrResMdoLight::lgtCall_col_inv,
};

} // namespace ml
