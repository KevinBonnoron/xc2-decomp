#include "dr/dr_environment_anim.h"

#include "dr/dr_anm_hermite.h"
#include "dr/dr_fog_obj_gbl.h"
#include "dr/dr_light_obj.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace ml {

DrEnvironmentAnim::DrEnvironmentAnim() {
  unknown30 = nullptr;
  unknown28 = 0;
}

u32 DrEnvironmentAnim::getAnimWork(const u8 *data, u32 offset) {
  if (offset != 0) {
    return *reinterpret_cast<const u32 *>(data + offset) * 4;
  }
  return 0;
}

f32 DrEnvironmentAnim::setupAnim(void *frames, const u8 *data, u32 offset) {
  const u32 *header = reinterpret_cast<const u32 *>(data + offset);
  unknown30 = static_cast<f32 *>(frames);
  unknown00 = reinterpret_cast<const unknown001 *>(data + header[1]);
  m_lgtAnimInf = reinterpret_cast<const LgtAnimInf *>(data + header[3]);
  unknown10 = reinterpret_cast<const unknown086 *>(data + header[5]);
  unknown18 = reinterpret_cast<const unknown087 *>(data + header[7]);
  unknown20 = reinterpret_cast<const f32 *>(data + header[9]);
  unknown28 = static_cast<int>(header[0]);
  f32 maxFrame = 0.0f;
  for (int i = 0; i < unknown28; i++) {
    if (maxFrame < unknown00[i].unknown0c) {
      maxFrame = unknown00[i].unknown0c;
    }
  }
  return maxFrame;
}

void DrEnvironmentAnim::changeMemAnim(const u8 *data, u32 offset) {
  const u32 *header = reinterpret_cast<const u32 *>(data + offset);
  unknown00 = reinterpret_cast<const unknown001 *>(data + header[1]);
  m_lgtAnimInf = reinterpret_cast<const LgtAnimInf *>(data + header[3]);
  unknown10 = reinterpret_cast<const unknown086 *>(data + header[5]);
  unknown18 = reinterpret_cast<const unknown087 *>(data + header[7]);
  unknown20 = reinterpret_cast<const f32 *>(data + header[9]);
}

void DrEnvironmentAnim::setFrame(f32 frame) {
  for (int i = 0; i < unknown28; i++) {
    unknown30[i] = unknown00[i].unknown0c < frame ? unknown00[i].unknown0c : frame;
  }
}

void DrEnvironmentAnim::calcFrameUpdate(const LgtObjData *obj, f32 frame) {
  u64 index = obj->unknown28;
  f32 *frames = unknown30;
  const unknown001 *range = &unknown00[index];
  f32 current = frames[index] + frame;
  frames[index] = current;
  if (current > range->unknown0c) {
    frames[index] = range->unknown0c - current + range->unknown08;
  }
}

void DrEnvironmentAnim::calcFogFrameUpdate(const LgtGlbFogObj *obj, f32 frame) {
  u64 index = obj->unknown44;
  f32 *frames = unknown30;
  const unknown001 *range = &unknown00[index];
  f32 current = frames[index] + frame;
  frames[index] = current;
  if (current > range->unknown0c) {
    frames[index] = range->unknown0c - current + range->unknown08;
  }
}

// Inferred helper: runs the animation commands of a light and returns the light intensity scaled by the frame; original name unknown.
template <typename L>
static f32 unknown090(DrEnvironmentAnim *anim, void (DrEnvironmentAnim::*const *table)(L *, const LgtAnimInf *, f32), L *light, const LgtAnimInf *inf, u32 num, const f32 *frame, f32 scale) {
  if (num != 0) {
    for (u32 i = 0; i < num; i++, inf++) {
      (anim->*table[inf->unknown0c])(light, inf, *frame);
    }
  }
  return anim->unknown5c * scale;
}

// The frame pointer is formed before the range: DrEnvironmentObjLgt::callback_Calc_Ambient, which inlines this body, loads the frame table before
// the command table (4 rows differ with the pointer formed after it).
void DrEnvironmentAnim::calcAnimAmbient(DrLightObjAmb *light, const LgtObjData *data, f32 frame) {
  u16 index = data->unknown28;
  const f32 *animFrame = &unknown30[index];
  const unknown001 *range = unknown00 + index;
  const LgtAnimInf *inf = m_lgtAnimInf + range->unknown00;
  unknown38 = mm::Col3(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  unknown5c = data->unknown18;
  u32 num = range->unknown02;
  for (u32 i = 0; i < num; i++, inf++) {
    (this->*s_pCallAmb[inf->unknown0c])(inf, *animFrame);
  }
  f32 intensity = unknown5c * frame;
  mm::Col3 color(unknown38.r * intensity, intensity * unknown38.g, intensity * unknown38.b);
  light->unknown30.r = color.r;
  light->unknown30.g = color.g;
  light->unknown30.b = color.b;
}

// As calcAnimPnt: the same head and the same two locals; the direction light has no bit 18 arm and its color is a Col3 temporary stored
// component-wise; the matrix block inlines DrLightObjDir::setMat (decision 41).
void DrEnvironmentAnim::calcAnimDir(DrLightObjDir *light, const LgtObjData *data, f32 frame) {
  u64 index = data->unknown28;
  const unknown001 *range = &unknown00[index];
  const LgtAnimInf *inf = &m_lgtAnimInf[range->unknown00];
  f32 *frames = unknown30;
  unknown38 = mm::Col3(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  unknown5c = data->unknown18;
  if ((data->unknown08 >> 17 & 1) != 0) {
    setupAnmVal(unknown20 + data->unknown2a);
  }
  u32 num = range->unknown02;
  f32 intensity = unknown090(this, s_pCallDir, light, inf, num, &frames[index], frame);
  mm::Col3 color(unknown38.r * intensity, intensity * unknown38.g, intensity * unknown38.b);
  light->unknown80.r = color.r;
  light->unknown80.g = color.g;
  light->unknown80.b = color.b;
  if ((data->unknown08 >> 17 & 1) != 0) {
    mm::Mat44 matrix;
    calcAnmMatrix(matrix);
    light->setMat(matrix);
  }
}

void DrEnvironmentAnim::calcAnmMatrix(mm::Mat44 &matrix) {
  matrix = mm::Mat44::identity;
  if (unknown60.z != 0.0f) {
    mm::Mat44 rotate;
    rotate.unknown017(unknown60.z * mm::DEG_TO_RAD);
    matrix.unknown009(rotate, matrix);
  }
  if (unknown60.y != 0.0f) {
    mm::Mat44 rotate;
    rotate.setRotY(unknown60.y * mm::DEG_TO_RAD);
    matrix.unknown009(rotate, matrix);
  }
  if (unknown60.x != 0.0f) {
    mm::Mat44 rotate;
    rotate.unknown016(unknown60.x * mm::DEG_TO_RAD);
    matrix.unknown009(rotate, matrix);
  }
}

// Reading each component by reference keeps the position address across the callback loop in calcAnimTransPnt and calcAnimTransSpt
// (ldr x8, [x8] at 0x71007dc0a0 in the former); direct assignments give 75 instructions instead of 77 in each.
void DrEnvironmentAnim::setupAnmVal(const f32 *values) {
  auto read = [&values](f32 &value) { value = *values++; };
  read(unknown60.z);
  read(unknown60.y);
  read(unknown60.x);
}

// The frame table and the first command are read before the color stores (ldr x24, [x20, #48] at 0x71007dba80, ldrh at 0x71007dba8c);
// without the two locals the function has 103 instructions with 37 and 51 differing lines. The rotation values of the second arm are
// addressed as `unknown2a + 3` so that the two arms do not share their first address computation (0x71007dbab4 and 0x71007dbad0).
void DrEnvironmentAnim::calcAnimPnt(DrLightObjPnt *light, const LgtObjData *data, f32 frame) {
  u64 index = data->unknown28;
  const unknown001 *range = &unknown00[index];
  const LgtAnimInf *inf = &m_lgtAnimInf[range->unknown00];
  f32 *frames = unknown30;
  unknown38 = mm::Col3(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  unknown5c = data->unknown18;
  if ((data->unknown08 >> 17 & 1) != 0) {
    if ((data->unknown08 >> 18 & 1) == 0) {
      setupAnmVal(unknown20 + data->unknown2a);
    } else {
      setupAnmVal(unknown20 + (data->unknown2a + 3));
    }
  }
  u32 num = range->unknown02;
  f32 intensity = unknown090(this, s_pCallPnt, light, inf, num, &frames[index], frame);
  light->unknown90 = mm::Col3(unknown38.r * intensity, intensity * unknown38.g, intensity * unknown38.b);
  if ((data->unknown08 >> 17 & 1) != 0) {
    mm::Mat44 matrix;
    calcAnmMatrix(matrix);
    matrix.setTrans(mm::Vec3(light->m_pos));
    light->setMat(matrix);
  }
}

// As calcAnimPnt: the same head, the same two locals; the matrix block inlines DrLightObjSpt::setMat (decision 41).
void DrEnvironmentAnim::calcAnimSpt(DrLightObjSpt *light, const LgtObjData *data, f32 frame) {
  u64 index = data->unknown28;
  const unknown001 *range = &unknown00[index];
  const LgtAnimInf *inf = &m_lgtAnimInf[range->unknown00];
  f32 *frames = unknown30;
  unknown38 = mm::Col3(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  unknown5c = data->unknown18;
  if ((data->unknown08 >> 17 & 1) != 0) {
    if ((data->unknown08 >> 18 & 1) == 0) {
      setupAnmVal(unknown20 + data->unknown2a);
    } else {
      setupAnmVal(unknown20 + (data->unknown2a + 3));
    }
  }
  u32 num = range->unknown02;
  f32 intensity = unknown090(this, s_pCallSpt, light, inf, num, &frames[index], frame);
  light->unknownb0 = mm::Col3(unknown38.r * intensity, intensity * unknown38.g, intensity * unknown38.b);
  if ((data->unknown08 >> 17 & 1) != 0) {
    mm::Mat44 matrix;
    calcAnmMatrix(matrix);
    matrix.setTrans(mm::Vec3(light->m_pos));
    light->setMat(matrix);
  }
}

// Inferred role: initialize a light's translation and select its animation range and frame; original name unknown.
static const DrEnvironmentAnim::unknown001 *unknown091(DrEnvironmentAnim *anim, const LgtObjData *data, const f32 *&animFrame) {
  u16 index = data->unknown28;
  const DrEnvironmentAnim::unknown001 *range = anim->unknown00 + index;
  animFrame = &anim->unknown30[index];
  anim->setupAnmVal(anim->unknown20 + data->unknown2a);
  return range;
}

// Inferred role: run the translation commands and position a point or spot light; original name unknown.
template <typename L> static void unknown092(DrEnvironmentAnim *anim, L *light, const DrEnvironmentAnim::unknown001 *range, const f32 *animFrame, const mm::Vec3 &offset) {
  u32 num = range->unknown06;
  const LgtAnimInf *inf = anim->m_lgtAnimInf + range->unknown04;
  for (u32 i = 0; i < num; i++, inf++) {
    (anim->*DrEnvironmentAnim::s_pTransAnim[inf->unknown0c])(inf, *animFrame);
  }
  anim->unknown60 += offset;
  light->setPos(anim->unknown60);
}

void DrEnvironmentAnim::calcAnimTransPnt(DrLightObjPnt *light, const LgtObjData *data, const mm::Vec3 &offset) {
  const f32 *animFrame;
  const unknown001 *range = unknown091(this, data, animFrame);
  unknown092(this, light, range, animFrame, offset);
}

void DrEnvironmentAnim::calcAnimTransSpt(DrLightObjSpt *light, const LgtObjData *data, const mm::Vec3 &offset) {
  const f32 *animFrame;
  const unknown001 *range = unknown091(this, data, animFrame);
  unknown092(this, light, range, animFrame, offset);
}

void DrEnvironmentAnim::calcAnimFog(DrFogObjGbl *fog, const LgtGlbFogObj *obj) {
  unknown38 = mm::Col3(obj->unknown00[0], obj->unknown00[0], obj->unknown00[0]);
  unknown44 = mm::Col3(obj->unknown0c[0], obj->unknown0c[0], obj->unknown0c[0]);
  unknown50 = mm::Col3(obj->unknown18[0], obj->unknown18[0], obj->unknown18[0]);
  const unknown001 *range = unknown00 + obj->unknown44;
  u64 index = obj->unknown44;
  u32 num = range->unknown02;
  if (num != 0) {
    f32 *frames = unknown30;
    const LgtAnimInf *inf = &m_lgtAnimInf[range->unknown00];
    for (u32 i = 0; i < num; i++, inf++) {
      (this->*s_pFogAnim[inf->unknown0c])(fog, inf, frames[index]);
    }
  }
  fog->unknown20 = unknown38;
  fog->unknown2c = unknown44;
  fog->unknown38 = unknown50;
}

void DrEnvironmentAnim::envlgt_amb_color_R(const LgtAnimInf *inf, f32 frame) { unknown38.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_amb_color_G(const LgtAnimInf *inf, f32 frame) { unknown38.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_amb_color_B(const LgtAnimInf *inf, f32 frame) { unknown38.b = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_amb_color_Intensity(const LgtAnimInf *inf, f32 frame) { unknown5c = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_amb_non(const LgtAnimInf *inf, f32 frame) {}

f32 DrEnvironmentAnim::getHermiteAttr(const LgtAnimInf *inf, f32 frame) {
  if (inf->unknown04 >= frame) {
    return unknown10[inf->unknown00].unknown08;
  }
  if (inf->unknown08 <= frame) {
    return unknown10[inf->unknown00 + inf->unknown0e - 1].unknown08;
  }
  const unknown086 *key = &unknown10[inf->unknown00 + 1];
  int num = inf->unknown0e;
  for (int i = 1; i < num; i++, key++) {
    f32 keyFrame = key->unknown0c;
    if (frame < keyFrame) {
      return unknown201(key - 1, key, frame);
    }
  }
  return 0.0f;
}

void DrEnvironmentAnim::envlgt_dir_color_R(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown38.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_dir_color_G(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown38.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_dir_color_B(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown38.b = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_dir_color_Intensity(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown5c = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_dir_spe_Intensity(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_dir_non(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_dir_texonoff(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_dir_texofsX(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_dir_texofsY(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_dir_size(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_dir_rotz(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown60.z = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_dir_roty(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown60.y = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_dir_rotx(DrLightObjDir *light, const LgtAnimInf *inf, f32 frame) { unknown60.x = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_color_R(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown38.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_color_G(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown38.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_color_B(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown38.b = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_color_Intensity(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown5c = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_spe_Intensity(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { light->unknownb0 = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_non(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_pnt_texonoff(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_pnt_texofsX(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_pnt_texofsY(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_pnt_size(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { light->m_size = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_rotz(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown60.z = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_roty(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown60.y = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_pnt_rotx(DrLightObjPnt *light, const LgtAnimInf *inf, f32 frame) { unknown60.x = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_color_R(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown38.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_color_G(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown38.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_color_B(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown38.b = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_color_Intensity(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown5c = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_spe_Intensity(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { light->unknownd4 = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_angle(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { light->unknownbc = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_texonoff(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_spt_texofsX(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_spt_texofsY(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) {}

void DrEnvironmentAnim::envlgt_spt_size(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { light->m_size = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_rotz(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown60.z = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_roty(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown60.y = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_spt_rotx(DrLightObjSpt *light, const LgtAnimInf *inf, f32 frame) { unknown60.x = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_trans_posx(const LgtAnimInf *inf, f32 frame) { unknown60.x = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_trans_posy(const LgtAnimInf *inf, f32 frame) { unknown60.y = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envlgt_trans_posz(const LgtAnimInf *inf, f32 frame) { unknown60.z = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_R(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown38.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_G(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown38.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_B(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown38.b = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_sideR(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown44.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_sideG(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown44.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_sideB(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown44.b = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_near(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { fog->unknown44 = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_far(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { fog->unknown48 = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_str(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { fog->unknown4c = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_pow(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { fog->unknown54 = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_sunR(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown50.r = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_sunG(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown50.g = getHermiteAttr(inf, frame); }

void DrEnvironmentAnim::envfog_parm_color_sunB(DrFogObjGbl *fog, const LgtAnimInf *inf, f32 frame) { unknown50.b = getHermiteAttr(inf, frame); }

u16 DrEnvironmentAnim::getBitAttr(const LgtAnimInf *inf, f32 frame) {
  if (inf->unknown04 >= frame) {
    return unknown18[inf->unknown00].value;
  }
  if (inf->unknown08 <= frame) {
    return unknown18[inf->unknown00 + inf->unknown0e - 1].value;
  }
  const unknown087 *key = &unknown18[inf->unknown00 + 1];
  for (int i = 1; i < inf->unknown0e; i++, key++) {
    f32 keyFrame = key->frame;
    if (frame < keyFrame) {
      return key[-1].value;
    }
  }
  return 0;
}

} // namespace ml
