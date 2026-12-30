#include "dr/dr_res_mdo_inst_anm_obj.h"

#include <new>
#include <string.h>

#include "dr/dr_anm_hermite.h"
#include "dr/dr_calc_clip_man.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_res_mdo_pos.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace ml {

DrResMdoPosInstAnm::DrResMdoPosInstAnm(const MdsInstAnmObj *anm, const u8 *data, const MdsPosKeepData *keep) : m_mdsInstAnmObj(anm), unknown08(data), m_mdsPosKeepData(keep) {
  unknown150 = 0;
  unknown154 = 0;
  unknown152 = anm->unknown3e;
}

void DrResMdoPosInstAnm::setup(f32 frame) {
  unknown20 = *m_mdsPosKeepData;
  getAnmMatrix(&unknown110, frame);
  memcpy(&unknown90[0], &unknown110, sizeof(mm::Mat44));
  memcpy(&unknown90[1], &unknown110, sizeof(mm::Mat44));
  unknown150 = 0;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      unknown20.unknown00.rows[i][j] = unknown110.rows[i][j];
    }
  }
  mm::Vec3 center = unknown110.unknown023(*reinterpret_cast<const mm::Vec3 *>(m_mdsPosKeepData->unknown50));
  unknown20.unknown50[2] = center.z;
  unknown20.unknown50[1] = center.y;
  unknown20.unknown50[0] = center.x;
  mm::Vec3 axis = mm::unknown019(unknown110, mm::Vec3(0.0f, 0.0f, 1.0f));
  unknown20.unknown4c = axis.unknown007() * m_mdsPosKeepData->unknown4c;
}

void DrResMdoPosInstAnm::update() {
  if (unknown150 & (1 << DrMan::s_nDblMemIdx)) {
    memcpy(&unknown110, &unknown20.unknown00, sizeof(mm::Mat44));
    unknown150 |= 0x80;
    memcpy(&unknown20.unknown00, &unknown90[DrMan::s_nDblMemIdx], sizeof(mm::Mat44));
    mm::Vec3 center = unknown90[DrMan::s_nDblMemIdx].unknown023(*reinterpret_cast<const mm::Vec3 *>(m_mdsPosKeepData->unknown50));
    // Written z first: in address order the game's single store of x and pair of y and z come out as a pair of x and y and a single store of z.
    unknown20.unknown50[2] = center.z;
    unknown20.unknown50[1] = center.y;
    unknown20.unknown50[0] = center.x;
    mm::Vec3 axis = mm::unknown019(unknown90[DrMan::s_nDblMemIdx], mm::Vec3(0.0f, 0.0f, 1.0f));
    unknown20.unknown4c = axis.unknown007() * m_mdsPosKeepData->unknown4c;
    unknown150 &= ~(1 << DrMan::s_nDblMemIdx);
  } else if (unknown150 & 0x80) {
    unknown150 &= ~0x80;
    memcpy(&unknown110, &unknown20.unknown00, sizeof(mm::Mat44));
  }
  if (DrMan::get()->m_drCalcMan->m_drCalcClipMan->testObjectClip(*reinterpret_cast<const mm::Vec3 *>(unknown20.unknown50), unknown20.unknown4c)) {
    unknown150 &= 0xff83;
  } else {
    unknown150 = (unknown150 & 0xff83) | 4;
    u32 shadow = DrMan::get()->m_drPixlMan->m_drPixlShadowCacheMan->clipDirShadowChk(*reinterpret_cast<const mm::Vec3 *>(unknown20.unknown50), unknown20.unknown4c, false);
    if (shadow & 0x800) {
      unknown150 |= 8;
    }
    if (shadow & 0x1000) {
      unknown150 |= 0x10;
    }
    if (shadow & 0x2000) {
      unknown150 |= 0x20;
    }
  }
}

void DrResMdoPosInstAnm::setMatrix(const mm::Mat44 &matrix) {
  memcpy(&unknown90[DrMan::s_nDblStockIdx], &matrix, sizeof(mm::Mat44));
  unknown150 |= 1 << DrMan::s_nDblStockIdx;
}

void DrResMdoPosInstAnm::getMatrix(mm::Mat44 &matrix) const {
  if (unknown150 & (1 << DrMan::s_nDblStockIdx)) {
    memcpy(&matrix, &unknown90[DrMan::s_nDblStockIdx], sizeof(mm::Mat44));
  } else if (unknown150 & (1 << DrMan::s_nDblMemIdx)) {
    memcpy(&matrix, &unknown90[DrMan::s_nDblMemIdx], sizeof(mm::Mat44));
  } else {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        matrix.rows[i][j] = unknown20.unknown00.rows[i][j];
      }
    }
  }
}

void DrResMdoPosInstAnm::setAnmFrame(u16 startFrame, u16 maxFrame) {
  unknown154 = startFrame;
  unknown152 = maxFrame;
}

f32 DrResMdoPosInstAnm::getHermiteAttr(const MdsInstAnmInf *inf, f32 frame) const {
  const unknown095 *keys = reinterpret_cast<const unknown095 *>(unknown08 + inf->unknown00);
  if (frame <= inf->unknown08) {
    return keys[0].unknown08;
  }
  if (frame >= inf->unknown0a) {
    return keys[inf->unknown06 - 1].unknown08;
  }
  for (u32 i = 1; i < inf->unknown06; i++) {
    const unknown095 *key = &keys[i];
    f32 keyFrame = key->unknown0c;
    if (frame < keyFrame) {
      const unknown095 *prev = &keys[i - 1];
      if (prev->unknown0f & 1) {
        return prev->unknown08;
      }
      return unknown201(prev, key, frame);
    }
  }
  return 0.0f;
}

void DrResMdoPosInstAnm::getAnmMatrix(mm::Mat44 *matrix, f32 frame) const {
  mm::Vec3 transform[3] = {mm::unknown036(m_mdsInstAnmObj->unknown00), mm::unknown036(m_mdsInstAnmObj->unknown0c), mm::unknown036(m_mdsInstAnmObj->unknown18)};
  f32 time = unknown154 + frame;
  if (m_mdsInstAnmObj->unknown38 != 0) {
    const MdsInstAnmInf *inf = reinterpret_cast<const MdsInstAnmInf *>(unknown08 + m_mdsInstAnmObj->unknown34);
    for (u32 i = 0; i < m_mdsInstAnmObj->unknown38; i++, inf++) {
      s_pCallAnmInsPos[inf->unknown04](transform, getHermiteAttr(inf, time));
    }
  }
  matrix->unknown010(transform[2].x, transform[2].y, transform[2].z);
  if (m_mdsInstAnmObj->unknown30 & 0xe) {
    mm::Mat44 rotation;
    if (transform[1].z != 0.0f) {
      rotation.unknown017(transform[1].z);
      matrix->unknown002(rotation, *matrix);
    }
    if (transform[1].y != 0.0f) {
      rotation.setRotY(transform[1].y);
      matrix->unknown002(rotation, *matrix);
    }
    if (transform[1].x != 0.0f) {
      rotation.unknown016(transform[1].x);
      matrix->unknown002(rotation, *matrix);
    }
  }
  // The game stores y and z as a pair and then x: setTrans(transform[0]) gives 636 of 640.
  mm::Vec3 position = transform[0];
  matrix->rows[3][2] = position.z;
  matrix->rows[3][1] = position.y;
  matrix->rows[3][0] = position.x;
  matrix->unknown002(*matrix, m_mdsPosKeepData->unknown00);
}

void DrResMdoPosInstAnm::anmInsPosParm_TranX(mm::Vec3 *transform, f32 value) { transform[0].x = value; }

void DrResMdoPosInstAnm::anmInsPosParm_TranY(mm::Vec3 *transform, f32 value) { transform[0].y = value; }

void DrResMdoPosInstAnm::anmInsPosParm_TranZ(mm::Vec3 *transform, f32 value) { transform[0].z = value; }

void DrResMdoPosInstAnm::anmInsPosParm_RotX(mm::Vec3 *transform, f32 value) { transform[1].x = value; }

void DrResMdoPosInstAnm::anmInsPosParm_RotY(mm::Vec3 *transform, f32 value) { transform[1].y = value; }

void DrResMdoPosInstAnm::anmInsPosParm_RotZ(mm::Vec3 *transform, f32 value) { transform[1].z = value; }

void DrResMdoPosInstAnm::anmInsPosParm_SclX(mm::Vec3 *transform, f32 value) { transform[2].x = value; }

void DrResMdoPosInstAnm::anmInsPosParm_SclY(mm::Vec3 *transform, f32 value) { transform[2].y = value; }

void DrResMdoPosInstAnm::anmInsPosParm_SclZ(mm::Vec3 *transform, f32 value) { transform[2].z = value; }

// Inferred layout of a simple animation key: value at 0x00, frame at 0x04, 8-byte stride.
struct unknown788 {
  f32 unknown00; // Inferred role: key value; original member name unknown.
  u16 unknown04; // Inferred role: key frame; original member name unknown.
  u8 _06[2];
};
static_assert(sizeof(unknown788) == 8, "");

DrResMdoInstPartsObj::DrResMdoInstPartsObj(const u8 *data, const MdsInstObjPosData *info)
    : unknown10(reinterpret_cast<const char *>(data)), m_mdsInstObjPosData(info), unknown20(nullptr), m_alpha(1.0f) {
  unknown08.unknown00 = 0;
  unknown08.isLoop = info->flags & MdsInstObjPosData::FLAG_UNKNOWN_0;
  if (info->flags & MdsInstObjPosData::FLAG_UNKNOWN_9 && info->m_iD != 0) {
    DrMan::getIns()->setGblIdx(m_mdsInstObjPosData->m_iD);
  }
}

f32 DrResMdoInstPartsObj::getSimpleParamAttr(const MdsInstAnmParamInfo *param, f32 frame) const {
  const unknown788 *keys = reinterpret_cast<const unknown788 *>(unknown10 + param->unknown00);
  if (frame <= param->unknown08) {
    return keys[0].unknown00;
  }
  if (frame >= param->unknown0a) {
    return keys[param->unknown06 - 1].unknown00;
  }
  for (u32 i = 1; i < param->unknown06; i++, keys++) {
    f32 keyFrame = keys[1].unknown04;
    if (frame < keyFrame) {
      return keys->unknown00;
    }
  }
  return 0.0f;
}

void DrResMdoInstPartsObj::setDisp(bool disp) {
  if (m_mdsInstObjPosData->m_iD != 0) {
    if (disp) {
      DrMan::getIns()->offGblIdx(m_mdsInstObjPosData->m_iD);
    } else {
      DrMan::getIns()->setGblIdx(m_mdsInstObjPosData->m_iD);
    }
  }
}

void DrResMdoInstPartsObj::getMatrix(mm::Mat44 &matrix) const {
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_5) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        matrix.rows[i][j] = unknown20->rows[i][j];
      }
    }
  }
}

bool DrResMdoInstPartsObj::isDisp() const {
  if (m_mdsInstObjPosData->m_iD == 0) {
    return false;
  }
  return DrMan::getIns()->isGblIdx(m_mdsInstObjPosData->m_iD);
}

DrResMdoInstPartsAnm::DrResMdoInstPartsAnm(const u8 *data, const MdsInstObjPosData *info)
    : DrResMdoInstPartsObj(data, info), m_drResMdoPosInstAnm(nullptr), m_posFrame(0.0f), unknown44(0.0f), unknown48(0.0f), unknown4c(), unknown54(1.0f), unknown58(1.0f), unknown5c(0), unknown5e(0),
      m_mdsInstAnmParamInfo(nullptr), unknown68(nullptr), m_switchMax(0) {
  m_switchID = 1;
  if (info->unknown0d != 0) {
    unknown54 = info->unknown0d * (1.0f / 255.0f) * 2.0f;
    unknown58 = 1.0f / unknown54;
  }
}

DrResMdoInstPartsAnm::~DrResMdoInstPartsAnm() {}

void DrResMdoInstPartsAnm::setNodeFrame(f32 frame) {
  unknown4c[DrMan::s_nDblStockIdx] = frame;
  unknown08.unknown00 |= 1 << DrMan::s_nDblStockIdx;
}

f32 DrResMdoInstPartsAnm::getNodeFrame() const {
  if (unknown08.unknown00 & (1 << DrMan::s_nDblStockIdx)) {
    return unknown4c[DrMan::s_nDblStockIdx];
  }
  if (unknown08.unknown00 & (1 << DrMan::s_nDblMemIdx)) {
    return unknown4c[DrMan::s_nDblMemIdx];
  }
  return unknown44;
}

void DrResMdoInstPartsAnm::setSwitchID(u8 id) {
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_7 && m_switchID != id) {
    m_switchID = id;
    updateSwitch();
  }
}

void DrResMdoInstPartsAnm::updateSwitch() {
  int index = -1;
  u8 switchMax = m_switchMax;
  for (int i = 0; i < switchMax; i++) {
    if (unknown68[i].unknown02 == m_switchID) {
      index = i;
      break;
    }
  }
  const unknown044 &entry = unknown68[index == -1 ? 0 : index];
  unknown08.unknown00 = (entry.unknown00 & unknown044::FLAG_UNKNOWN_1) == 0 ? unknown08.unknown00 & ~FLAG_UNKNOWN_2 : unknown08.unknown00 | FLAG_UNKNOWN_2;
  if (entry.unknown00 & unknown044::FLAG_UNKNOWN_0) {
    u16 startFrame = entry.unknown04_0;
    u16 maxFrame = entry.unknown06_0 - entry.unknown04_0;
    if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_3) {
      unknown5c = startFrame;
      unknown5e = maxFrame;
      if (unknown08.unknown00 & (1 << DrMan::s_nDblStockIdx)) {
        if (getNodeMaxFrame() < unknown4c[DrMan::s_nDblStockIdx]) {
          unknown4c[DrMan::s_nDblStockIdx] = getNodeMaxFrame();
        }
        if (unknown4c[DrMan::s_nDblStockIdx] < 0.0f) {
          unknown4c[DrMan::s_nDblStockIdx] = 0.0f;
        }
        unknown48 = unknown4c[DrMan::s_nDblStockIdx];
      } else {
        if (getNodeMaxFrame() < unknown44) {
          unknown44 = getNodeMaxFrame();
        }
        if (unknown44 < 0.0f) {
          unknown44 = 0.0f;
        }
        unknown48 = unknown44;
      }
    }
    if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_4) {
      m_drResMdoPosInstAnm->setAnmFrame(startFrame, maxFrame);
    }
  }
}

u32 DrResMdoInstPartsAnm::getSwitchIndex(u32 index) const {
  if (index < m_switchMax) {
    return unknown68[index].unknown02;
  }
  return 0;
}

void DrResMdoInstPartsAnm::update() {
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_4) {
    m_drResMdoPosInstAnm->update();
  }
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_3) {
    unknown48 = unknown44;
    if (unknown08.unknown00 & (1 << DrMan::s_nDblMemIdx)) {
      unknown44 = unknown4c[DrMan::s_nDblMemIdx];
      unknown08.unknown00 &= ~(1 << DrMan::s_nDblMemIdx);
      if (m_mdsInstAnmParamInfo != nullptr) {
        // The clear arm is the `<=` side: the game branches with b.ls, so an unordered value sets the flag.
        if (getSimpleParamAttr(m_mdsInstAnmParamInfo, getCalcNodeFrame()) <= 0.001f) {
          unknown08.unknown00 &= ~8;
        } else {
          unknown08.unknown00 |= 8;
        }
      }
    }
  }
}

void DrResMdoInstPartsAnm::getMatrix(mm::Mat44 &matrix) const {
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_4) {
    m_drResMdoPosInstAnm->getMatrix(matrix);
  } else {
    DrResMdoInstPartsObj::getMatrix(matrix);
  }
}

void DrResMdoInstPartsAnm::getAnmMatrix(mm::Mat44 &matrix) const {
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_4) {
    m_drResMdoPosInstAnm->getAnmMatrix(&matrix, m_posFrame * unknown58);
  } else {
    DrResMdoInstPartsObj::getMatrix(matrix);
  }
}

void DrResMdoInstPartsAnm::setMatrix(const mm::Mat44 &matrix) {
  if (m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_4) {
    m_drResMdoPosInstAnm->setMatrix(matrix);
  }
}

void DrResMdoInstPartsAnm::setNodeAnmData(const MdsInstAnmNodeData *data) {
  unknown5e = data->unknown02;
  if (m_mdsInstObjPosData->unknown0c != 0) {
    unknown44 = unknown48 = m_mdsInstObjPosData->unknown0c * (1.0f / 255.0f) * data->unknown02;
  }
  if (data->unknown04 != 0) {
    m_mdsInstAnmParamInfo = reinterpret_cast<const MdsInstAnmParamInfo *>(unknown10 + data->unknown04);
    unknown08.isColiSkipData = true;
  }
}

void DrResMdoInstPartsAnm::setPosAnmData(DrResMdoPosInstAnm *posAnm, DrResMdoPos *pos) {
  m_drResMdoPosInstAnm = posAnm;
  m_drResMdoPos = pos;
  if (m_mdsInstObjPosData->unknown0c != 0) {
    m_posFrame = m_mdsInstObjPosData->unknown0c * (1.0f / 255.0f) * posAnm->unknown152;
  }
  posAnm->setup(m_posFrame);
}

DrResMdoInstPartsGlbID::DrResMdoInstPartsGlbID(const u8 *data, const MdsInstObjPosData *info) : DrResMdoInstPartsObj(data, info) {}

DrResMdoInstPartsGlbID::~DrResMdoInstPartsGlbID() {}

} // namespace ml

namespace ml {

DrResMdoInstAnmObj::DrResMdoInstAnmObj() { release(); }

int DrResMdoInstAnmObj::getWorkSize(const u8 *data) {
  const unknown045 *header = reinterpret_cast<const unknown045 *>(data);
  u32 size = header->unknown08 * 0x78 + header->unknown04 * 8 + (header->unknown28 + header->unknown34) * 0x30 + header->unknown18 * 0x28;
  u32 align = (0x10 - (size & 0xf)) & 0xf;
  return size + header->unknown18 * 0x160 + align;
}

int DrResMdoInstAnmObj::getObjIdx(const char *name) {
  if (unknown00 != nullptr) {
    int count = static_cast<int>(unknown00->unknown04);
    for (int i = 0; i < count; i++) {
      DrResMdoInstPartsObj *object = unknown08[i];
      if (strcmp(object->unknown10 + object->m_mdsInstObjPosData->unknown00, name) == 0) {
        return i;
      }
    }
  }
  return -1;
}

int DrResMdoInstAnmObj::setup(u8 *work, const u8 *data) {
  const unknown045 *header = reinterpret_cast<const unknown045 *>(data);
  unknown00 = header;
  const u8 *top = data + header->unknown00;
  const u32 flags = header->unknown3c;
  unknown08 = reinterpret_cast<DrResMdoInstPartsObj **>(work);
  u32 size = header->unknown04 * sizeof(DrResMdoInstPartsObj *);
  int index = 0;
  // At 0x7100874494 the 0x14 and 0x18 record loops keep a +0x18 base in each GlbID pass.
  // Templating the animated loops gives 619/625 instructions, templating the GlbID loops 617/625.
  if (header->unknown08 != 0) {
    m_drResMdoInstPartsAnm = reinterpret_cast<DrResMdoInstPartsAnm *>(work + size);
    if (flags & 1) {
      const unknown726 *info = reinterpret_cast<const unknown726 *>(top);
      for (int i = 0; i < header->unknown08; i++, index++, info++) {
        new (&m_drResMdoInstPartsAnm[i]) DrResMdoInstPartsAnm(data, info);
        unknown08[index] = &m_drResMdoInstPartsAnm[i];
      }
    } else {
      const MdsInstObjPosData *info = reinterpret_cast<const MdsInstObjPosData *>(top);
      for (int i = 0; i < header->unknown08; i++, index++, info++) {
        new (&m_drResMdoInstPartsAnm[i]) DrResMdoInstPartsAnm(data, info);
        unknown08[index] = &m_drResMdoInstPartsAnm[i];
      }
    }
    size += header->unknown08 * sizeof(DrResMdoInstPartsAnm);
  }

  if (header->unknown28 != 0 || header->unknown34 != 0) {
    m_drResMdoInstPartsGlbID = reinterpret_cast<DrResMdoInstPartsGlbID *>(work + size);
    const int anmMax = header->unknown08;
    if (flags & 1) {
      const unknown726 *info = reinterpret_cast<const unknown726 *>(top + anmMax * sizeof(unknown726));
      for (int i = 0; i < header->unknown28; i++, index++, info++) {
        new (&m_drResMdoInstPartsGlbID[i]) DrResMdoInstPartsGlbID(data, info);
        unknown08[index] = &m_drResMdoInstPartsGlbID[i];
      }
      for (int i = 0, n = header->unknown28; i < header->unknown34; i++, n++, index++, info++) {
        new (&m_drResMdoInstPartsGlbID[n]) DrResMdoInstPartsGlbID(data, info);
        unknown08[index] = &m_drResMdoInstPartsGlbID[n];
      }
    } else {
      const MdsInstObjPosData *info = reinterpret_cast<const MdsInstObjPosData *>(top + anmMax * sizeof(MdsInstObjPosData));
      for (int i = 0; i < header->unknown28; i++, index++, info++) {
        new (&m_drResMdoInstPartsGlbID[i]) DrResMdoInstPartsGlbID(data, info);
        unknown08[index] = &m_drResMdoInstPartsGlbID[i];
      }
      for (int i = 0, n = header->unknown28; i < header->unknown34; i++, n++, index++, info++) {
        new (&m_drResMdoInstPartsGlbID[n]) DrResMdoInstPartsGlbID(data, info);
        unknown08[index] = &m_drResMdoInstPartsGlbID[n];
      }
    }
    size += (header->unknown28 + header->unknown34) * sizeof(DrResMdoInstPartsGlbID);
  }

  if (header->unknown18 != 0) {
    const MdsPosKeepData *keep = reinterpret_cast<const MdsPosKeepData *>(data + header->unknown0c);
    const MdsInstAnmObj *anm = reinterpret_cast<const MdsInstAnmObj *>(data + header->unknown10);
    m_drResMdoPos = reinterpret_cast<DrResMdoPos *>(work + size);
    size += header->unknown18 * sizeof(DrResMdoPos);
    size += -size & 0xf;
    m_drResMdoPosInstAnm = reinterpret_cast<DrResMdoPosInstAnm *>(work + size);
    size += header->unknown18 * sizeof(DrResMdoPosInstAnm);
    for (int i = 0; i < header->unknown18; i++) {
      new (&m_drResMdoPosInstAnm[i]) DrResMdoPosInstAnm(&anm[i], data, &keep[i]);
    }
    for (int i = 0; i < header->unknown18; i++) {
      new (&m_drResMdoPos[i]) DrResMdoPos(&m_drResMdoPosInstAnm[i].unknown20);
      m_drResMdoPos[i].unknown18 = i;
      m_drResMdoPos[i].unknown1e |= DrResMdoPos::FLAG_UNKNOWN_12;
    }
  }

  const mm::Mat44 *matrices = reinterpret_cast<const mm::Mat44 *>(data + header->unknown2c);
  const MdsInstAnmNodeData *nodeData = reinterpret_cast<const MdsInstAnmNodeData *>(data + header->unknown20);
  const unknown727 *ranges = nullptr;
  const unknown044 *switches = nullptr;
  if (header->unknown38 != 0) {
    const unknown728 *table = reinterpret_cast<const unknown728 *>(data + header->unknown38);
    ranges = reinterpret_cast<const unknown727 *>(data + table->unknown00);
    switches = reinterpret_cast<const unknown044 *>(data + table->unknown08);
  }
  for (int i = 0; i < header->unknown08; i++) {
    const MdsInstObjPosData *posData = m_drResMdoInstPartsAnm[i].m_mdsInstObjPosData;
    if (posData->flags & MdsInstObjPosData::FLAG_UNKNOWN_3) {
      m_drResMdoInstPartsAnm[i].setNodeAnmData(&nodeData[posData->unknown10]);
    }
    if (m_drResMdoInstPartsAnm[i].m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_4) {
      u16 posIndex = posData->unknown12;
      m_drResMdoInstPartsAnm[i].setPosAnmData(&m_drResMdoPosInstAnm[posIndex], &m_drResMdoPos[posIndex]);
    }
    if (m_drResMdoInstPartsAnm[i].m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_5) {
      m_drResMdoInstPartsAnm[i].unknown20 = &matrices[posData->unknown0e];
    }
    if (m_drResMdoInstPartsAnm[i].m_mdsInstObjPosData->flags & MdsInstObjPosData::FLAG_UNKNOWN_7) {
      DrResMdoInstPartsAnm &obj = m_drResMdoInstPartsAnm[i];
      const unknown727 &range = ranges[static_cast<const unknown726 *>(posData)->unknown14];
      const unknown044 *first = &switches[range.unknown00];
      const u8 count = range.unknown02;
      obj.unknown68 = first;
      obj.m_switchMax = count;
      obj.m_switchID = obj.unknown68->unknown02;
      obj.updateSwitch();
    }
  }
  for (int i = 0; i < header->unknown28; i++) {
    m_drResMdoInstPartsGlbID[i].unknown20 = &matrices[m_drResMdoInstPartsGlbID[i].m_mdsInstObjPosData->unknown0e];
  }
  for (int i = 0, n = header->unknown28; i < header->unknown34; i++, n++) {
    m_drResMdoInstPartsGlbID[n].unknown20 = &matrices[m_drResMdoInstPartsGlbID[n].m_mdsInstObjPosData->unknown0e];
  }
  return size;
}

void DrResMdoInstAnmObj::release() {
  m_drResMdoPos = nullptr;
  m_drResMdoPosInstAnm = nullptr;
  m_drResMdoInstPartsAnm = nullptr;
  m_drResMdoInstPartsGlbID = nullptr;
  unknown00 = nullptr;
  unknown08 = nullptr;
}

void DrResMdoInstAnmObj::update() {
  if (unknown00 != nullptr) {
    for (int i = 0; i < unknown00->unknown08; i++) {
      m_drResMdoInstPartsAnm[i].update();
    }
  }
}

void DrResMdoInstAnmObj::setupLink(DrResMdoPos *pos) const {
  if (unknown00 != nullptr) {
    int index = unknown00->unknown18;
    for (int i = 0; i < unknown00->unknown1c; i++, index++) {
      pos[unknown08[index]->m_mdsInstObjPosData->unknown04].unknown18 = index;
    }
    index = unknown00->unknown08;
    for (int i = 0; i < unknown00->unknown28; i++, index++) {
      pos[unknown08[index]->m_mdsInstObjPosData->unknown04].unknown18 = index;
    }
  }
}

void DrResMdoInstAnmObj::setupLink(DrResMdoPos *pos, int posStart, int posCount, int switchStart, int switchCount) const {
  if (unknown00 != nullptr) {
    int index = unknown00->unknown18 + posStart;
    for (int i = 0; i < posCount; i++, index++) {
      pos[unknown08[index]->m_mdsInstObjPosData->unknown04].unknown18 = index;
    }
    index = unknown00->unknown08 + switchStart;
    for (int i = 0; i < switchCount; i++, index++) {
      pos[unknown08[index]->m_mdsInstObjPosData->unknown04].unknown18 = index;
    }
  }
}

void DrResMdoInstAnmObj::getUniformOldMat(f32 *work, const DrResMdoPos *pos, const mm::Mat44 &matrix) {
  mm::Mat44 result;
  if (pos->unknown1e & DrResMdoPos::FLAG_UNKNOWN_12) {
    result.unknown009(m_drResMdoPosInstAnm[pos->unknown18].unknown110, matrix);
  } else {
    result.unknown009(pos->m_mdsPosKeepData->unknown00, matrix);
  }
  grlib::ShdMat44TransposeMat44(work, result);
}

void (*const DrResMdoPosInstAnm::s_pCallAnmInsPos[9])(mm::Vec3 *transform, f32 value) = {DrResMdoPosInstAnm::anmInsPosParm_TranX,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_TranY,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_TranZ,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_RotX,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_RotY,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_RotZ,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_SclX,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_SclY,
                                                                                         DrResMdoPosInstAnm::anmInsPosParm_SclZ};

} // namespace ml
