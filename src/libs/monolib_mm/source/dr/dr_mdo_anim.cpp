#include "dr/dr_mdo_anim.h"

#include <math.h>
#include <string.h>

#include "dr/dr_anm_hermite.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_etc_params.h"
#include "dr/dr_res_mdo_inst_anm_obj.h"
#include "dr/dr_res_mdo_mat.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"

namespace ml {

// 0x710082af38, 65 instructions: DrMdoNode's constructor inlined, then the vtable of DrMdoAnim.
DrMdoAnim::DrMdoAnim(int viewNum) : DrMdoNode(viewNum) {}

void DrMdoAnim::changeMemFixAnim(MdoWrkMatRes *matRes, const void *data) {
  const unknown025 *anim = static_cast<const unknown025 *>(data);
  const u8 *base = static_cast<const u8 *>(data);
  matRes->unknown50 = base;
  matRes->m_mdsFixAnmInf = reinterpret_cast<const MdsFixAnmInf *>(base + anim->unknown14);
  matRes->unknown60 = reinterpret_cast<const unknown013 *>(base + anim->unknown1c);
  matRes->unknown68 = base + anim->unknown24;
}

void DrMdoAnim::setupFixAnim(const void *data) {
  const unknown025 *anim = static_cast<const unknown025 *>(data);
  unknown30->unknown50 = static_cast<const u8 *>(data);
  unknown30->m_mdsFixAnmInf = reinterpret_cast<const MdsFixAnmInf *>(unknown30->unknown50 + anim->unknown14);
  unknown30->unknown60 = reinterpret_cast<const unknown013 *>(unknown30->unknown50 + anim->unknown1c);
  unknown30->unknown68 = unknown30->unknown50 + anim->unknown24;
}

// Inferred role: runs the animations of a range of categories on the values of a material; original name unknown.
inline void DrMdoAnim::unknown074(const unknown016 &range, const MdsFixAnmCate *cates, int matIndex, DrResEtcPamObj *pamObj, f32 *values, f32 frame) {
  u32 num = range.unknown02;
  const MdsFixAnmCate *cate = &cates[range.unknown00];
  for (u32 j = 0; j < num; j++, cate++) {
    calcAnim(cate, &unknown30->m_materialRes[matIndex], pamObj, values, frame);
  }
}

// Inferred role: same, each category starting from the default values of its material; original name unknown.
inline void DrMdoAnim::unknown075(const unknown016 &range, const MdsFixAnmCate *cates, const MdsMatInfoHeader *matInfo, int matIndex, DrResEtcPamObj *pamObj, f32 *values, f32 frame) {
  u32 num = range.unknown02;
  const MdsFixAnmCate *cate = &cates[range.unknown00];
  for (u32 j = 0; j < num; j++, cate++) {
    f32 *work = values + cate->unknown06;
    memcpy(work, unknown30->unknown38 + (matInfo->unknown40 + cate->unknown06), sizeof(f32) * 8);
    calcAnim(cate, &unknown30->m_materialRes[matIndex], pamObj, work, frame);
  }
}

// Inferred role: same for the plane matrices, computed from a work array; original name unknown.
inline void DrMdoAnim::unknown076(const unknown016 &range, const MdsFixAnmCate *cates, int matIndex, DrResEtcPamObj *pamObj, f32 *values, f32 frame) {
  f32 work[9];
  u32 num = range.unknown02;
  const MdsFixAnmCate *cate = &cates[range.unknown00];
  for (u32 j = 0; j < num; j++, cate++) {
    memcpy(work, unknown30->unknown68 + cate->unknown08 * sizeof(f32), sizeof(work));
    calcAnim(cate, &unknown30->m_materialRes[matIndex], pamObj, work, frame);
    calcPlaneMatrix(reinterpret_cast<mm::Mat44 *>(values + cate->unknown06), work);
  }
}

// Inferred role: advances the frames of a range of categories only; original name unknown.
inline void DrMdoAnim::unknown077(const unknown016 &range, const MdsFixAnmCate *cates, f32 frame) {
  u32 num = range.unknown02;
  const MdsFixAnmCate *cate = &cates[range.unknown00];
  for (u32 j = 0; j < num; j++, cate++) {
    calcAnimFrameOnly(cate, frame);
  }
}

void DrMdoAnim::updateAnim(f32 frame, const u32 *flags, DrResEtcPamObj *pamObj) {
  const u8 *data = unknown30->unknown50;
  if (data == nullptr) {
    return;
  }
  const unknown025 *header = reinterpret_cast<const unknown025 *>(data);
  const unknown016 *ranges = reinterpret_cast<const unknown016 *>(data + header->unknown04);
  const MdsFixAnmCate *cates = reinterpret_cast<const MdsFixAnmCate *>(data + header->unknown0c);
  const MdsMatInfoHeader *matInfo = unknown30->unknown28;
  for (int i = 0; i < unknown30->unknown30; i++, matInfo++) {
    if (matInfo->unknown04 & (MdsMatInfoHeader::unknown015_16 | MdsMatInfoHeader::unknown015_17 | MdsMatInfoHeader::unknown015_18 | MdsMatInfoHeader::unknown015_19)) {
      if (ML_BIT_TEST(flags, i)) {
        f32 *values = unknown30->unknownf8 + matInfo->unknown40;
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_16) {
          unknown075(ranges[matInfo->unknown30], cates, matInfo, i, pamObj, values, frame);
        }
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_18) {
          unknown074(ranges[matInfo->unknown38], cates, i, pamObj, values, frame);
        }
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_19) {
          unknown076(ranges[matInfo->unknown3c], cates, i, pamObj, values, frame);
        }
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_17) {
          unknown074(ranges[matInfo->unknown34], cates, i, pamObj, values, frame);
        }
      } else {
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_16) {
          unknown077(ranges[matInfo->unknown30], cates, frame);
        }
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_18) {
          unknown077(ranges[matInfo->unknown38], cates, frame);
        }
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_19) {
          unknown077(ranges[matInfo->unknown3c], cates, frame);
        }
        if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_17) {
          unknown077(ranges[matInfo->unknown34], cates, frame);
        }
      }
    }
  }
}

void DrMdoAnim::updateAnimFast(f32 frame, DrResEtcPamObj *pamObj) {
  const u8 *data = unknown30->unknown50;
  if (data == nullptr) {
    return;
  }
  const unknown025 *header = reinterpret_cast<const unknown025 *>(data);
  const unknown016 *ranges = reinterpret_cast<const unknown016 *>(data + header->unknown04);
  const MdsFixAnmCate *cates = reinterpret_cast<const MdsFixAnmCate *>(data + header->unknown0c);
  const MdsMatInfoHeader *matInfo = unknown30->unknown28;
  for (int i = 0; i < unknown30->unknown30; i++, matInfo++) {
    if (matInfo->unknown04 & (MdsMatInfoHeader::unknown015_17 | MdsMatInfoHeader::unknown015_19)) {
      f32 *values = unknown30->unknownf8 + matInfo->unknown40;
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_19) {
        unknown076(ranges[matInfo->unknown3c], cates, i, pamObj, values, frame);
      }
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_17) {
        unknown074(ranges[matInfo->unknown34], cates, i, pamObj, values, frame);
      }
    }
  }
}

void DrMdoAnim::updateAnimEnd(f32 frame, const u32 *flags, DrResEtcPamObj *pamObj) {
  const u8 *data = unknown30->unknown50;
  if (data == nullptr) {
    return;
  }
  const unknown025 *header = reinterpret_cast<const unknown025 *>(data);
  const unknown016 *ranges = reinterpret_cast<const unknown016 *>(data + header->unknown04);
  const MdsFixAnmCate *cates = reinterpret_cast<const MdsFixAnmCate *>(data + header->unknown0c);
  const MdsMatInfoHeader *matInfo = unknown30->unknown28;
  for (int i = 0; i < unknown30->unknown30; i++, matInfo++) {
    if (ML_BIT_TEST(flags, i) && (matInfo->unknown04 & (MdsMatInfoHeader::unknown015_16 | MdsMatInfoHeader::unknown015_18))) {
      f32 *values = unknown30->unknownf8 + matInfo->unknown40;
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_16) {
        unknown075(ranges[matInfo->unknown30], cates, matInfo, i, pamObj, values, frame);
      }
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_18) {
        unknown074(ranges[matInfo->unknown38], cates, i, pamObj, values, frame);
      }
    }
  }
}

void DrMdoAnim::calcAnim(const MdsFixAnmCate *cate, DrResMdoMat *mat, DrResEtcPamObj *pamObj, f32 *work, f32 frame) {
  const MdsFixAnmInf *inf = &unknown30->m_mdsFixAnmInf[cate->unknown02];
  f32 *frames = &unknown30->unknown100[cate->unknown02];
  for (int i = 0; i < cate->unknown04; i++, inf++, frames++) {
    f32 value;
    if (inf->unknown00_30) {
      value = pamObj->m_drResEtcParams[inf->unknown04].getParams();
      if (inf->unknown00_29) {
        value = 1.0f - value;
        mm::clampRef(value, 0.0f, 1.0f);
      }
    } else {
      if (inf->unknown00_31) {
        *frames = m_drMan->m_timerVal * 240.0f;
      } else {
        *frames += frame;
        if (*frames > inf->unknown0e - 1) {
          *frames = inf->unknown0e - *frames + inf->unknown0c;
        }
      }
      value = getHermiteAttr(inf, *frames);
    }
    s_pCallAnim[inf->unknown08 & 0xffff](mat, &work[inf->unknown08 >> 16], value);
  }
}

f32 DrMdoAnim::getHermiteAttr(const MdsFixAnmInf *inf, f32 frame) {
  u32 first = inf->unknown00_0;
  f32 startFrame = inf->unknown0c;
  if (frame <= startFrame) {
    return unknown30->unknown60[first].unknown08;
  }
  f32 endFrame = inf->unknown0e;
  int num = inf->unknown04;
  if (frame >= endFrame) {
    return unknown30->unknown60[first + num - 1].unknown08;
  }
  const unknown013 *key = &unknown30->unknown60[first + 1];
  for (int i = 1; i < num; i++, key++) {
    f32 keyFrame = key->unknown0c;
    if (frame < keyFrame) {
      const unknown013 *prev = key - 1;
      if (prev->unknown0e & 1) {
        return prev->unknown08;
      }
      return unknown201(prev, key, frame);
    }
  }
  return 0.0f;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: orthographic projection with the z axis left as it is. With the rows written in the caller: 595 instructions against 588.
static void setOrthographic(mm::Mat44 &projection, f32 top, f32 bottom, f32 left, f32 right) {
  projection = mm::Mat44(
      2.0f / (right - left), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f / (top - bottom), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, -(left + right) / (right - left), -(top + bottom) / (top - bottom), 0.0f, 1.0f);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: rotation about Z with the ones written after the zeros. With Mat44::unknown017, the same matrix written in row order: 588 instructions, one store of calcPlaneMatrix (0x710082b2b0) out of
// place (72 spellings of the caller tried).
static void setRotZ(mm::Mat44 &matrix, f32 rotZ) {
  f32 sinZ = sinf(rotZ);
  f32 cosZ = cosf(rotZ);
  matrix.rows[0][0] = cosZ;
  matrix.rows[0][1] = sinZ;
  matrix.rows[0][2] = 0.0f;
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][0] = -sinZ;
  matrix.rows[1][1] = cosZ;
  matrix.rows[1][2] = 0.0f;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][0] = 0.0f;
  matrix.rows[2][1] = 0.0f;
  matrix.rows[2][3] = 0.0f;
  matrix.rows[3][0] = 0.0f;
  matrix.rows[3][1] = 0.0f;
  matrix.rows[3][2] = 0.0f;
  matrix.rows[2][2] = 1.0f;
  matrix.rows[3][3] = 1.0f;
}

void DrMdoAnim::calcPlaneMatrix(mm::Mat44 *matrix, const f32 *work) {
  setRotZ(*matrix, work[5] * mm::DEG_TO_RAD);
  mm::Mat44 rotation;
  rotation.setRotY(work[4] * mm::DEG_TO_RAD);
  matrix->unknown009(rotation, *matrix);
  rotation.unknown016(work[3] * mm::DEG_TO_RAD);
  matrix->unknown009(rotation, *matrix);
  matrix->rows[3][0] = work[0];
  matrix->rows[3][1] = work[1];
  matrix->rows[3][2] = work[2];
  mm::Mat44 projection;
  setOrthographic(projection, 1.0f / work[7], -1.0f / work[7], -1.0f / work[6], 1.0f / work[6]);
  matrix->unknown009(projection, *matrix);
  matrix->unknown012();
}

void DrMdoAnim::calcAnimFrameOnly(const MdsFixAnmCate *cate, f32 frame) {
  const MdsFixAnmInf *inf = &unknown30->m_mdsFixAnmInf[cate->unknown02];
  f32 *frames = &unknown30->unknown100[cate->unknown02];
  for (int i = 0; i < cate->unknown04; i++, inf++, frames++) {
    if (!inf->unknown00_30 && !inf->unknown00_31) {
      *frames += frame;
      if (*frames > inf->unknown0e - 1) {
        *frames = inf->unknown0e - *frames + inf->unknown0c;
      }
    }
  }
}

void DrMdoAnim::setMatAnimFrame(const MdsFixAnmCate *cate, f32 frame) {
  f32 *frames = &unknown30->unknown100[cate->unknown02];
  for (int i = 0; i < cate->unknown04; i++, frames++) {
    *frames = frame;
  }
}

void DrMdoAnim::setMatAnmFrme(f32 frame) {
  const u8 *data = unknown30->unknown50;
  if (data == nullptr) {
    return;
  }
  const unknown025 *header = reinterpret_cast<const unknown025 *>(data);
  const unknown016 *ranges = reinterpret_cast<const unknown016 *>(data + header->unknown04);
  const MdsFixAnmCate *cates = reinterpret_cast<const MdsFixAnmCate *>(data + header->unknown0c);
  const MdsMatInfoHeader *matInfo = unknown30->unknown28;
  for (int i = 0; i < unknown30->unknown30; i++, matInfo++) {
    if (matInfo->unknown04 & (MdsMatInfoHeader::unknown015_16 | MdsMatInfoHeader::unknown015_17 | MdsMatInfoHeader::unknown015_18 | MdsMatInfoHeader::unknown015_19)) {
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_16) {
        const unknown016 *range = &ranges[matInfo->unknown30];
        u32 num = range->unknown02;
        const MdsFixAnmCate *cate = &cates[range->unknown00];
        for (u32 j = 0; j < num; j++, cate++) {
          setMatAnimFrame(cate, frame);
        }
      }
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_18) {
        const unknown016 *range = &ranges[matInfo->unknown38];
        u32 num = range->unknown02;
        const MdsFixAnmCate *cate = &cates[range->unknown00];
        for (u32 j = 0; j < num; j++, cate++) {
          setMatAnimFrame(cate, frame);
        }
      }
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_19) {
        const unknown016 *range = &ranges[matInfo->unknown3c];
        u32 num = range->unknown02;
        const MdsFixAnmCate *cate = &cates[range->unknown00];
        for (u32 j = 0; j < num; j++, cate++) {
          setMatAnimFrame(cate, frame);
        }
      }
      if (matInfo->unknown04 & MdsMatInfoHeader::unknown015_17) {
        const unknown016 *range = &ranges[matInfo->unknown34];
        u32 num = range->unknown02;
        const MdsFixAnmCate *cate = &cates[range->unknown00];
        for (u32 j = 0; j < num; j++, cate++) {
          setMatAnimFrame(cate, frame);
        }
      }
    }
  }
}

f32 DrMdoAnim::getNodeAnmHermiteAttr(const MdsMdlNodeAnmInfo *info, f32 frame) {
  const unknown014 *keys = reinterpret_cast<const unknown014 *>(reinterpret_cast<const u8 *>(unknown30->unknown148->unknown00) + info->unknown0c);
  if (frame <= info->unknown04) {
    return keys[0].unknown08;
  }
  int num = info->unknown10;
  if (frame >= info->unknown08) {
    return keys[num - 1].unknown08;
  }
  const unknown014 *key = &keys[1];
  for (int i = 1; i < num; i++, key++) {
    f32 keyFrame = key->unknown0c;
    if (frame < keyFrame) {
      const unknown014 *prev = key - 1;
      if (prev->unknown0f & 1) {
        return prev->unknown08;
      }
      return unknown201(prev, key, frame);
    }
  }
  return 0.0f;
}

void DrMdoAnim::animcall_UV_Scr_U(DrResMdoMat *mat, f32 *work, f32 value) { work[0] = value; }

void DrMdoAnim::animcall_UV_Scr_V(DrResMdoMat *mat, f32 *work, f32 value) { work[5] = value; }

void DrMdoAnim::animcall_UV_Trans_U(DrResMdoMat *mat, f32 *work, f32 value) { work[3] = value; }

void DrMdoAnim::animcall_UV_Trans_V(DrResMdoMat *mat, f32 *work, f32 value) { work[7] = value; }

void DrMdoAnim::animcall_UV_Rot(DrResMdoMat *mat, f32 *work, f32 value) {
  f32 rad = value * mm::DEG_TO_RAD;
  f32 scaleU = work[0];
  f32 scaleV = work[5];
  f32 s = sinf(rad);
  f32 c = cosf(rad);
  work[0] = scaleU * c;
  work[1] = scaleV * s;
  work[4] = -(scaleU * s);
  work[5] = scaleV * c;
  work[3] += c * -0.5f - s * 0.5f + 0.5f;
  work[7] += s * 0.5f + c * -0.5f + 0.5f;
}

void DrMdoAnim::animcall_WorkFloat1(DrResMdoMat *mat, f32 *work, f32 value) { work[0] = value; }

void DrMdoAnim::animcall_MatAlpha(DrResMdoMat *mat, f32 *work, f32 value) { mat->setAlpha(value); }

void DrMdoAnim::animcall_MatColorR(DrResMdoMat *mat, f32 *work, f32 value) { mat->unknown08.r = value; }

void DrMdoAnim::animcall_MatColorG(DrResMdoMat *mat, f32 *work, f32 value) { mat->unknown08.g = value; }

void DrMdoAnim::animcall_MatColorB(DrResMdoMat *mat, f32 *work, f32 value) { mat->unknown08.b = value; }

void DrMdoAnim::anmNodeParm_TranX(mm::Vec3 *transform, f32 value) { transform[0].x = value; }

void DrMdoAnim::anmNodeParm_TranY(mm::Vec3 *transform, f32 value) { transform[0].y = value; }

void DrMdoAnim::anmNodeParm_TranZ(mm::Vec3 *transform, f32 value) { transform[0].z = value; }

void DrMdoAnim::anmNodeParm_RotX(mm::Vec3 *transform, f32 value) { transform[1].x = value; }

void DrMdoAnim::anmNodeParm_RotY(mm::Vec3 *transform, f32 value) { transform[1].y = value; }

void DrMdoAnim::anmNodeParm_RotZ(mm::Vec3 *transform, f32 value) { transform[1].z = value; }

void DrMdoAnim::anmNodeParm_SclX(mm::Vec3 *transform, f32 value) { transform[2].x = value; }

void DrMdoAnim::anmNodeParm_SclY(mm::Vec3 *transform, f32 value) { transform[2].y = value; }

void DrMdoAnim::anmNodeParm_SclZ(mm::Vec3 *transform, f32 value) { transform[2].z = value; }

void DrMdoAnim::calcNodeAnim(DrResMdoInstPartsObj *parts, mm::Mat44 *matrices, f32 *work, const MdsMdlNodeAnmList *list, bool isOld) {
  f32 frame = 0.0f;
  if (parts != nullptr) {
    if (isOld) {
      frame = parts->getCalcOldNodeFrame();
    } else {
      frame = parts->getCalcNodeFrame();
    }
  }
  unknown702 *nodeAnm = unknown30->unknown148;
  if (list->unknown04 > 0) {
    const unknown026 *node = reinterpret_cast<const unknown026 *>(reinterpret_cast<const u8 *>(nodeAnm->unknown00) + list->unknown08);
    for (int i = 0; i < list->unknown04; i++, node++) {
      mm::Mat44 rotation;
      mm::Vec3 transform[3];
      transform[0] = mm::Vec3(node->unknown00);
      transform[1] = mm::Vec3(node->unknown10);
      transform[2] = mm::Vec3(node->unknown20);
      const MdsMdlNodeAnmInfo *info = reinterpret_cast<const MdsMdlNodeAnmInfo *>(reinterpret_cast<const u8 *>(nodeAnm->unknown00) + node->unknown84);
      for (int j = 0; j < node->unknown88; j++, info++) {
        s_pCallAnmNode[info->unknown00](transform, getNodeAnmHermiteAttr(info, frame));
      }
      if ((node->unknown82 & 7) != 0) {
        bool isUnset;
        if (node->unknown82 & 8) {
          isUnset = true;
        } else {
          matrices[i].unknown010(transform[2]);
          isUnset = false;
        }
        if (transform[1].z != 0.0f) {
          if (isUnset) {
            matrices[i].unknown017(transform[1].z);
            isUnset = false;
          } else {
            rotation.unknown017(transform[1].z);
            matrices[i].unknown002(rotation, matrices[i]);
          }
        }
        if (transform[1].y != 0.0f) {
          if (isUnset) {
            matrices[i].setRotY(transform[1].y);
            isUnset = false;
          } else {
            rotation.setRotY(transform[1].y);
            matrices[i].unknown002(rotation, matrices[i]);
          }
        }
        if (transform[1].x != 0.0f) {
          if (isUnset) {
            matrices[i].unknown016(transform[1].x);
            isUnset = false;
          } else {
            rotation.unknown016(transform[1].x);
            matrices[i].unknown002(rotation, matrices[i]);
          }
        }
        if (isUnset) {
          matrices[i].unknown010(transform[2]);
        } else if (node->unknown82 & 8) {
          rotation.unknown010(transform[2]);
          matrices[i].unknown002(rotation, matrices[i]);
        }
      } else {
        matrices[i].unknown010(transform[2]);
      }
      if (node->unknown82 & 0x10) {
        transform[0] += node->unknown30 - matrices[i].unknown023(node->unknown30);
      }
      matrices[i].setTrans(mm::Vec3NA(transform[0]));
      if (node->unknown82 & 0x20) {
        matrices[i].unknown002(matrices[i], node->unknown40);
      }
      if (node->unknown80 != -1) {
        matrices[i].unknown002(matrices[i], matrices[node->unknown80]);
      }
    }
  }
  if (list->unknown0c > 0) {
    const u32 *indices = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(nodeAnm->unknown00) + list->unknown10);
    for (int i = 0; i < list->unknown0c; work += 12, i++) {
      grlib::ShdMat44TransposeMat34(work, matrices[indices[static_cast<u32>(i)]]);
    }
  }
}

} // namespace ml
