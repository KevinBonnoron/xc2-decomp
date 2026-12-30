#include "dr/dr_environment_man.h"
#include "dr/dr_res_bit_tbl.h"
#include "mtl/mem_release.h"

#include <cstring>
#include <math.h>
#include <new>

#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_env_coli_man.h"
#include "dr/dr_environment_anim.h"
#include "dr/dr_environment_lgt_list.h"
#include "dr/dr_environment_obj.h"
#include "dr/dr_environment_obj_lgt.h"
#include "dr/dr_environment_tex.h"
#include "dr/dr_environment_time.h"
#include "dr/dr_fog_man.h"
#include "dr/dr_fog_obj_gbl.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_light_man.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_light_obj_local_ibl.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_shadow_man.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_pixl_shadow_obj_spt.h"
#include "dr/dr_res_wrk_clip_list.h"
#include "dr/dr_shd_lgt_clustered.h"
#include "dr/dr_shd_lgt_hybrid.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "ml/align.h"
#include "ml/file_res_th.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

// Unit evidence (game 1.0.0): the game builds these files in one unit with this one (0x71007dad8c to 0x71007f0994), in the order of their last
// functions. The animation callbacks come first (0x71007dad8c), the light list (0x71007df6e0) sits between them and this file's functions
// (0x71007df6f8 to 0x71007e61b4); the texture and time files (their first functions are first referenced from this file's: 0x71007e004c and
// 0x71007e0058; texture to 0x71007e1f2c) and the fog manager (0x71007e6eac to 0x71007e76c0) follow, then the light manager (0x71007e76c4 to
// 0x71007e97b0) and the light objects (to 0x71007ea230). The irrvol and DrIBL functions of other hosts (irrvol.cpp, dr_ibl_man.cpp, 0x71007ea388
// to 0x71007f0964) sit between the light objects and the last destructors of the range (0x71007f0980 to 0x71007f0994); not examined here.
// clang-format off
#include "dr_environment_anim.cpp"
#include "dr_environment_lgt_list.cpp"
// clang-format on

namespace ml {

// Inferred role: color of a light scaled by its intensity and by the check weight of its list; original name unknown.
static mm::Col3 unknown1154(f32 scale, const LgtObjData *data) {
  mm::Col3 color(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  f32 intensity = scale * data->unknown18;
  return mm::Col3(color.r * intensity, color.g * intensity, color.b * intensity);
}

// Inferred role: sets a light color, blended from the current one while the time blend runs; original name unknown.
static void unknown1151(mm::Col3 &destination, const mm::Col3 &color, const DrEnvironmentTime &time) {
  if (time.unknown20 != 0.0f) {
    mm::Col3 current = destination;
    mm::Col3 delta = color - current;
    destination = current + time.unknown18 * delta;
  } else {
    destination = color;
  }
}

// Inferred role: gives a spot light a shadow of the given type; original name unknown.
static void unknown1153(DrLightObjSpt *light, int type) {
  light->releaseSpt();
  light->m_drPixlShadowObj = light->m_drPixlMan->unknown7f0->m_drPixlShadowMan->createSptShadow(light, type);
  if (light->m_drPixlShadowObj != nullptr) {
    light->unknown1c |= DrLightObj::FLAG_UNKNOWN_0;
    if (light->isInstSelMapShadow()) {
      light->m_drPixlShadowObj->setInstSelMapShadow(true);
    }
    static_cast<DrPixlShadowObjSpt *>(light->m_drPixlShadowObj)->unknown230 = light->unknownd8;
  }
}

void DrEnvironmentObj::release() { unknown8c |= FLAG_UNKNOWN_30 << DrMan::s_nDblStockIdx; }

DrEnvironmentObj::DrEnvironmentObj(DrMan *drMan, DrLightMan *lightMan, DrFogMan *fogMan)
    : unknown199<DrEnvironmentObj>(), m_drMan(drMan), m_drLightMan(lightMan), m_drFogMan(fogMan), m_offsetPos(0.0f, 0.0f, 0.0f), m_frame(0.0f), m_frameSpd(1.0f), m_maxFrame(0.0f), unknown8c(0),
      m_group(0) {
  m_matrix = mm::Mat44::identity;
}

void DrEnvironmentMan::releaseObj(DrEnvironmentObj *obj) { obj->release(); }

void DrEnvironmentMan::releaseAll() {
  unknown28[0].unknown005();
  unknown28[1].unknown005();
  unknown58.unknown005();
  unknown48.unknown005();
}

DrEnvironmentMan::DrEnvironmentMan(DrMan *drMan, DrLightMan *lightMan, DrFogMan *fogMan, int screen)
    : m_drMan(drMan), m_drLightMan(lightMan), m_drFogMan(fogMan), unknown20(screen), unknown28(), unknown48(), unknown58(), unknown68(nullptr) {
  m_drEnvColiMan = new (drMan->unknown0c) DrEnvColiMan(drMan);
}

DrEnvironmentMan::~DrEnvironmentMan() {
  if (unknown68 != nullptr) {
    FileResTh *res = m_drMan->m_drIniSys->unknown890;
    if (res != nullptr) {
      res->Release();
    }
  }
  MTL_SAFE_DELETE(m_drEnvColiMan);
  releaseAll();
}

// 1.0.0: 0x71007df930. Layout evidence for the retyping of the members: the game indexes the request lists with a 16-byte stride (`add x21, x19, x22, lsl #4`, then
// `ldr x20, [x21, #0x28]!` and `stp xzr, xzr, [x21]`), so unknown28 holds two lists, not four loose pointers, and it links and unlinks objects of the lists at 0x48 and 0x58 with
// the first/last steps of DrResChankList (unknown004, unknown001); DrEnvironmentMan::releaseAll deletes each list with the loop of its unknown005. Measured with clang 3.9:
// written with helpers on loose first/last members the function has 136 instructions against the game's 137 (`add x21, x19, #72` hoisted before
// the first loop, where the game forms the address of unknown48 only for the last loop).
void DrEnvironmentMan::update() {
  updateCameraLight();
  unknown58.unknown005();
  s32 index = DrMan::s_nDblIdx;
  DrEnvironmentObj *obj = unknown28[index].unknown00;
  while (obj != nullptr) {
    if (obj->unknown8c & DrEnvironmentObj::FLAG_UNKNOWN_1) {
      setZoneObj(obj, false);
    }
    obj->resourceInit();
    DrEnvironmentObj *next = obj->unknown10;
    unknown48.unknown004(obj);
    obj = next;
  }
  unknown28[index] = DrResChankList<DrEnvironmentObj>();
  m_drEnvColiMan->update();
  obj = unknown48.unknown00;
  while (obj != nullptr) {
    DrEnvironmentObj *next;
    if (obj->unknown8c & (DrEnvironmentObj::FLAG_UNKNOWN_30 << index)) {
      next = obj->unknown10;
      unknown48.unknown001(obj);
      if (obj->unknown8c & DrEnvironmentObj::FLAG_UNKNOWN_1) {
        setZoneObj(obj, true);
      }
      unknown58.unknown004(obj);
    } else {
      obj->update();
      next = obj->unknown10;
    }
    obj = next;
  }
}

void DrEnvironmentMan::updateCameraLight() {
  if (unknown20 != 0) {
    return;
  }
  if (m_drMan->m_cameraLight) {
    if (unknown68 == nullptr) {
      FileResTh *res = m_drMan->m_drIniSys->unknown890;
      res->AddRef();
      unknown68 = createObj(res->m_glassBreakage);
    }
    unknown68->unknown8c &= ~DrEnvironmentObj::FLAG_UNKNOWN_0;
  } else if (unknown68 != nullptr) {
    unknown68->unknown8c |= DrEnvironmentObj::FLAG_UNKNOWN_0;
  }
}

void DrEnvironmentMan::renderLgt() {
  for (DrEnvironmentObj *obj = unknown48.unknown00; obj != nullptr; obj = obj->unknown10) {
    obj->renderLgt();
  }
}

void DrEnvironmentMan::setZoneObj(DrEnvironmentObj *obj, bool isOn) {
  if (isOn) {
    for (DrEnvironmentObj *current = unknown48.unknown00; current != nullptr; current = current->unknown10) {
      if (current->unknown8c & DrEnvironmentObj::FLAG_UNKNOWN_1) {
        current->unknown8c &= ~DrEnvironmentObj::FLAG_UNKNOWN_0;
      }
    }
  } else {
    for (DrEnvironmentObj *current = unknown48.unknown00; current != nullptr; current = current->unknown10) {
      if (current->unknown8c & DrEnvironmentObj::FLAG_UNKNOWN_1) {
        current->unknown8c |= DrEnvironmentObj::FLAG_UNKNOWN_0;
      }
    }
  }
}

f32 DrEnvironmentObj::getFrame() const { return m_frame; }

f32 DrEnvironmentObj::getMaxFrame() const { return m_maxFrame; }

void DrEnvironmentObj::setFrameSpd(f32 speed) { m_frameSpd = speed; }

f32 DrEnvironmentObj::getFrameSpd() { return m_frameSpd; }

DrEnvironmentObj *DrEnvironmentMan::createObj(const void *data) {
  DrEnvironmentObjLgt *obj = new (m_drMan->unknown10) DrEnvironmentObjLgt(data, m_drMan, m_drLightMan, m_drFogMan, unknown20);
  unknown28[DrMan::s_nDblStockIdx].unknown004(obj);
  m_drLightMan->releaseFastLight();
  return obj;
}

DrEnvironmentObjLgt::DrEnvironmentObjLgt(const void *data, DrMan *drMan, DrLightMan *lightMan, DrFogMan *fogMan, int screen)
    : DrEnvironmentObj(drMan, lightMan, fogMan), unknown150(screen), m_lgtFileHeader(static_cast<const LgtFileHeader *>(data)), m_lgtObjData(nullptr), m_lgtGlbFogObj(nullptr),
      m_lgtPosTreeRange(nullptr), unknown178(nullptr), unknown180(nullptr), m_drResWrkClipList(nullptr), m_drLightObjAmb(nullptr), m_drLightObjDir(nullptr), m_drLightObjPnt(nullptr),
      m_drLightObjSpt(nullptr), m_drLightObjLocalIBL(nullptr), unknown1e8(0), unknown1ec(0), unknown1f0(0), unknown1f4(0), unknown1f8(0), unknown1fc(0), unknown200(0), unknown204(0), unknown208(0),
      m_fromCaptureTool(0) {
  unknown204 = 1;
}

DrEnvironmentObjLgt::~DrEnvironmentObjLgt() { releaseLgt(); }

void DrEnvironmentObjLgt::releaseLgt() {
  if (unknown1fc != 0) {
    if (unknown1e8 != 0 && m_drLightObjAmb != nullptr) {
      for (int i = 0; i < unknown1e8; i++) {
        m_drLightObjAmb[i].~DrLightObjAmb();
      }
    }
    if (unknown1ec != 0 && m_drLightObjDir != nullptr) {
      for (int i = 0; i < unknown1ec; i++) {
        m_drLightObjDir[i].~DrLightObjDir();
      }
    }
    if (unknown1f0 != 0 && m_drLightObjPnt != nullptr) {
      for (int i = 0; i < unknown1f0; i++) {
        m_drLightObjPnt[i].~DrLightObjPnt();
      }
    }
    if (unknown1f4 != 0 && m_drLightObjSpt != nullptr) {
      for (int i = 0; i < unknown1f4; i++) {
        m_drLightObjSpt[i].~DrLightObjSpt();
      }
    }
    if (unknown1f8 != 0 && m_drLightObjLocalIBL != nullptr) {
      for (int i = 0; i < unknown1f8; i++) {
        m_drLightObjLocalIBL[i].~DrLightObjLocalIBL();
      }
    }
    unknown1fc = 0;
  }
  if (unknown200 != 0) {
    for (int i = 0; i < unknown200; i++) {
      m_drFogObjGbl[i].~DrFogObjGbl();
    }
    unknown200 = 0;
  }
  releaseTexture();
  MTL_SAFE_FREE(unknown180);
}

void DrEnvironmentObjLgt::resourceInit() { setupLgt(unknown150); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a
// sibling build gives a symbol.
// Sets the lights of the file up from their objects and positions. User: DrEnvironmentObjLgt::setupLgt (0x71007e0388, 882 instructions). Without it:
// written in setupLgt, 882 instructions with 1 wrong branch target, 4 blocks and 13 rows differing; a private member function is not inlined (715).
static void setupLights(DrEnvironmentObjLgt *self, const LgtFileHeader *header, const DrEnvironmentObjLgt::unknown010 *objTable, int screen) {
  self->m_lgtObjData = reinterpret_cast<const LgtObjData *>(reinterpret_cast<const u8 *>(self->m_lgtFileHeader) + objTable->unknown04);
  const DrEnvironmentObjLgt::unknown011 *posTable = reinterpret_cast<const DrEnvironmentObjLgt::unknown011 *>(reinterpret_cast<const u8 *>(self->m_lgtFileHeader) + header->unknown0c);
  int lightNum = posTable->unknown00;
  const LgtObjData *data = self->m_lgtObjData;
  const LgtPosData *posList = reinterpret_cast<const LgtPosData *>(reinterpret_cast<const u8 *>(self->m_lgtFileHeader) + posTable->unknown04);
  int ambNum = 0;
  int dirNum = 0;
  int pntNum = 0;
  int sptNum = 0;
  int iblNum = 0;
  for (int i = 0; i < lightNum; i++, data++) {
    const LgtPosData *pos = posList++;
    self->unknown198[i].unknown1c = i;
    switch (data->unknown04) {
    case 0:
      self->setupAmbient(&self->unknown198[i], &self->m_drLightObjAmb[ambNum], data, screen);
      ambNum++;
      break;
    case 1:
      self->setupDirectinal(&self->unknown198[i], &self->m_drLightObjDir[dirNum], data, pos);
      dirNum++;
      break;
    case 2:
      self->setupPoint(&self->unknown198[i], &self->m_drLightObjPnt[pntNum], data, pos);
      pntNum++;
      break;
    case 3:
      self->setupSpot(&self->unknown198[i], &self->m_drLightObjSpt[sptNum], data, pos);
      sptNum++;
      break;
    case 6:
      self->setupLocalIBL(&self->unknown198[i], &self->m_drLightObjLocalIBL[iblNum], data, pos);
      iblNum++;
      break;
    }
    self->unknown198[i].m_lgtObjData = data;
    self->unknown198[i].m_lgtPosData = pos;
  }
  self->m_lgtPosTreeRange = reinterpret_cast<const LgtPosTreeRange *>(reinterpret_cast<const u8 *>(self->m_lgtFileHeader) + posTable->unknown0c);
  *self->unknown1a0 = nullptr;
  *self->unknown1a8 = nullptr;
}

void DrEnvironmentObjLgt::setupLgt(int screen) {
  unknown1fc = 0;
  unknown200 = 0;
  const LgtFileHeader *header = m_lgtFileHeader;
  const u8 *base = reinterpret_cast<const u8 *>(header);
  const unknown010 *objTable = reinterpret_cast<const unknown010 *>(base + header->unknown08);
  const unknown001 *fogTable = reinterpret_cast<const unknown001 *>(base + header->unknown14);
  int size = 0;
  if (header->unknown08 != 0) {
    unknown1fc = objTable->unknown00;
    size = objTable->unknown10 * sizeof(DrLightObjAmb) + objTable->unknown14 * sizeof(DrLightObjDir) + objTable->unknown18 * sizeof(DrLightObjPnt) + objTable->unknown1c * sizeof(DrLightObjSpt);
    if (header->unknown28 & LgtFileHeader::FLAG_UNKNOWN_7) {
      size += objTable->unknown2c * sizeof(DrLightObjLocalIBL);
    }
  }
  if (header->unknown14 != 0) {
    unknown200 = fogTable->unknown04;
    size += unknown200 * sizeof(DrFogObjGbl);
  }
  if (header->unknown08 != 0) {
    size += DrEnvironmentTex::getTextureWork(objTable->unknown0c);
    if (header->unknown20 != 0) {
      size += DrEnvironmentAnim::getAnimWork(base, header->unknown20);
    } else {
      size += DrEnvironmentAnim::getAnimWork(base, objTable->unknown28);
    }
    size += objTable->unknown00 * sizeof(DrEnvironmentLgtList);
    size += objTable->unknown00 * sizeof(DrEnvironmentLgtList *) * 2;
    size = unknown990<32>(size);
    int bitSize = (unknown1fc / 32 + 1) * sizeof(u32);
    size += unknown990<32>(bitSize);
  }
  if (header->unknown28 & LgtFileHeader::FLAG_UNKNOWN_16) {
    size += sizeof(DrResWrkClipList);
    size = unknown990<32>(size);
    size += DrResWrkClipList::calcWorkSize(base, header->unknown2c);
  } else {
    m_drResWrkClipList = nullptr;
  }
  if (size != 0) {
    unknown180 = mtl::MemManager::allocate(m_drMan->unknown14, size, 0x20, false, "no name", 0);
  }

  u32 offset = 0;
  if (header->unknown08 != 0) {
    if (objTable->unknown10 != 0) {
      m_drLightObjAmb = reinterpret_cast<DrLightObjAmb *>(static_cast<u8 *>(unknown180) + offset);
      for (u32 i = 0; i < objTable->unknown10; i++) {
        new (&m_drLightObjAmb[i]) DrLightObjAmb(m_drMan->m_drPixlMan);
      }
      offset += objTable->unknown10 * sizeof(DrLightObjAmb);
      offset = unknown990<16>(offset);
    }
    unknown1e8 = objTable->unknown10;
    if (objTable->unknown14 != 0) {
      m_drLightObjDir = reinterpret_cast<DrLightObjDir *>(static_cast<u8 *>(unknown180) + offset);
      for (u32 i = 0; i < objTable->unknown14; i++) {
        new (&m_drLightObjDir[i]) DrLightObjDir(m_drMan->m_drPixlMan);
      }
      offset += objTable->unknown14 * sizeof(DrLightObjDir);
      offset = unknown990<16>(offset);
    }
    unknown1ec = objTable->unknown14;
    if (objTable->unknown18 != 0) {
      m_drLightObjPnt = reinterpret_cast<DrLightObjPnt *>(static_cast<u8 *>(unknown180) + offset);
      for (u32 i = 0; i < objTable->unknown18; i++) {
        new (&m_drLightObjPnt[i]) DrLightObjPnt(m_drMan->m_drPixlMan);
      }
      offset += objTable->unknown18 * sizeof(DrLightObjPnt);
      offset = unknown990<16>(offset);
    }
    unknown1f0 = objTable->unknown18;
    if (objTable->unknown1c != 0) {
      m_drLightObjSpt = reinterpret_cast<DrLightObjSpt *>(static_cast<u8 *>(unknown180) + offset);
      for (u32 i = 0; i < objTable->unknown1c; i++) {
        new (&m_drLightObjSpt[i]) DrLightObjSpt(m_drMan->m_drPixlMan);
      }
      offset += objTable->unknown1c * sizeof(DrLightObjSpt);
      offset = unknown990<16>(offset);
    }
    unknown1f4 = objTable->unknown1c;
    if ((header->unknown28 & LgtFileHeader::FLAG_UNKNOWN_7) && objTable->unknown2c != 0) {
      m_drLightObjLocalIBL = reinterpret_cast<DrLightObjLocalIBL *>(static_cast<u8 *>(unknown180) + offset);
      for (u32 i = 0; i < objTable->unknown2c; i++) {
        new (&m_drLightObjLocalIBL[i]) DrLightObjLocalIBL();
      }
      offset += objTable->unknown2c * sizeof(DrLightObjLocalIBL);
      offset = unknown990<16>(offset);
      unknown1f8 = objTable->unknown2c;
    }
  }
  if (header->unknown14 != 0) {
    m_drFogObjGbl = reinterpret_cast<DrFogObjGbl *>(static_cast<u8 *>(unknown180) + offset);
    for (int i = 0; i < unknown200; i++) {
      new (&m_drFogObjGbl[i]) DrFogObjGbl(m_drMan);
    }
    offset += unknown200 * sizeof(DrFogObjGbl);
    const LgtGlbFogObj *fog = reinterpret_cast<const LgtGlbFogObj *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + fogTable->unknown00);
    m_lgtGlbFogObj = fog;
    for (int i = 0; i < unknown200; i++, fog++) {
      setupFog(&m_drFogObjGbl[i], fog);
    }
  }
  if (header->unknown08 != 0) {
    if (objTable->unknown0c != 0) {
      setupTexture(static_cast<u8 *>(unknown180) + offset, objTable->unknown0c, reinterpret_cast<const u8 *>(m_lgtFileHeader) + objTable->unknown08, reinterpret_cast<const u8 *>(m_lgtFileHeader));
      offset += DrEnvironmentTex::getTextureWork(objTable->unknown0c);
    }
    if (header->unknown20 != 0) {
      m_maxFrame = setupAnim(static_cast<u8 *>(unknown180) + offset, reinterpret_cast<const u8 *>(m_lgtFileHeader), header->unknown20);
      offset += DrEnvironmentAnim::getAnimWork(reinterpret_cast<const u8 *>(m_lgtFileHeader), header->unknown20);
    } else if (objTable->unknown28 != 0) {
      m_maxFrame = setupAnim(static_cast<u8 *>(unknown180) + offset, reinterpret_cast<const u8 *>(m_lgtFileHeader), objTable->unknown28);
      offset += DrEnvironmentAnim::getAnimWork(reinterpret_cast<const u8 *>(m_lgtFileHeader), objTable->unknown28);
    }
    unknown198 = reinterpret_cast<DrEnvironmentLgtList *>(static_cast<u8 *>(unknown180) + offset);
    offset += objTable->unknown00 * sizeof(DrEnvironmentLgtList);
    unknown1a0 = reinterpret_cast<DrEnvironmentLgtList **>(static_cast<u8 *>(unknown180) + offset);
    offset += objTable->unknown00 * sizeof(DrEnvironmentLgtList *);
    unknown1a8 = reinterpret_cast<DrEnvironmentLgtList **>(static_cast<u8 *>(unknown180) + offset);
    offset += objTable->unknown00 * sizeof(DrEnvironmentLgtList *);
    offset = unknown990<32>(offset);
    unknown188 = reinterpret_cast<u32 *>(static_cast<u8 *>(unknown180) + offset);
    int bitSize = (unknown1fc / 32 + 1) * sizeof(u32);
    offset += unknown990<32>(bitSize);

    setupLights(this, header, objTable, screen);
  }
  if (header->unknown28 & LgtFileHeader::FLAG_UNKNOWN_16) {
    m_drResWrkClipList = reinterpret_cast<DrResWrkClipList *>(static_cast<u8 *>(unknown180) + offset);
    offset += sizeof(DrResWrkClipList);
    offset = unknown990<32>(offset);
    m_drResWrkClipList->setupWork(static_cast<u8 *>(unknown180) + offset, reinterpret_cast<const u8 *>(m_lgtFileHeader), header->unknown2c);
  }
  unknown1e0 = 0;
  unknown1e4 = 0;
  setEnvTimeData(header, reinterpret_cast<const u8 *>(m_lgtFileHeader), header->unknown04 == 10008);
  if (header->unknown24 != 0) {
    const u8 *file = reinterpret_cast<const u8 *>(m_lgtFileHeader);
    unknown178 = reinterpret_cast<const unknown008 *>(file + reinterpret_cast<const unknown012 *>(file + header->unknown24)->unknown04);
    unknown8c |= FLAG_UNKNOWN_1;
  }
}

void DrEnvironmentObjLgt::setupFog(DrFogObjGbl *fog, const LgtGlbFogObj *data) {
  fog->unknown20 = mm::Col3(data->unknown00[0], data->unknown00[1], data->unknown00[2]);
  fog->unknown2c = mm::Col3(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  fog->unknown38 = mm::Col3(data->unknown18[0], data->unknown18[1], data->unknown18[2]);
  fog->unknown44 = data->unknown24;
  fog->unknown48 = data->unknown28;
  fog->unknown4c = data->unknown2c;
  fog->unknown50 = data->unknown50;
  fog->unknown4c = data->unknown2c;
  fog->unknown54 = data->unknown30;
  fog->unknown58 = data->unknown34;
  fog->unknown5c = data->unknown38;
  fog->unknown60 = data->unknown3c;
  fog->unknown64 = data->unknown40;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a
// sibling build gives a symbol. Role: stores one value of the global fog in DrFogMan (user: DrEnvironmentObjLgt::callback_Fog_Gbl, 0x71007e6240).
// Tried without it: the nine values assigned in place (356 of 356 instructions, 110 register rows: the value is loaded before m_drFogMan).
// The original was probably one inline setter of DrFogMan per value; none has a symbol.
static void setFogValue(f32 &destination, f32 value) { destination = value; }

void DrEnvironmentObjLgt::callback_Fog_Gbl(DrFogObjGbl *fog, DrCalcViewWork *viewWork, const LgtGlbFogObj *data) {
  if (data->unknown48 & 4) {
    const unknown008 *list = unknown178 + data->unknown4c;
    if (list->unknown08 != unknown208) {
      const unknown013 *variant = reinterpret_cast<const unknown013 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + list->unknown04);
      for (int i = 0; i < list->unknown00; i++, variant++) {
        if (variant->unknown00 == unknown208) {
          data = m_lgtGlbFogObj + variant->unknown02;
          break;
        }
      }
    }
  }
  if (!(data->unknown48 & 0x400)) {
    if (data->unknown48 & 2) {
      calcTimeInfo(fog, data->unknown46, data);
    } else if (data->unknown48 & 1) {
      calcFogFrameUpdate(data, m_frameSpd);
      calcAnimFog(fog, data);
    } else if (unknown1c < 1.0f) {
      mm::Col3 color = fog->unknown20 + (mm::Col3(data->unknown00[0], data->unknown00[1], data->unknown00[2]) - fog->unknown20) * unknown1c;
      mm::Col3 sideColor = fog->unknown2c + (mm::Col3(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]) - fog->unknown2c) * unknown1c;
      mm::Col3 sunColor = fog->unknown38 + (mm::Col3(data->unknown18[0], data->unknown18[1], data->unknown18[2]) - fog->unknown38) * unknown1c;
      f32 nearValue = fog->unknown44 + (data->unknown24 - fog->unknown44) * unknown1c;
      f32 farValue = fog->unknown48 + (data->unknown28 - fog->unknown48) * unknown1c;
      f32 value58 = fog->unknown58 + (data->unknown34 - fog->unknown58) * unknown1c;
      f32 value5c = fog->unknown5c + (data->unknown38 - fog->unknown5c) * unknown1c;
      f32 value60 = fog->unknown60 + (data->unknown3c - fog->unknown60) * unknown1c;
      f32 value64 = fog->unknown64 + (data->unknown40 - fog->unknown64) * unknown1c;
      f32 strength = fog->unknown4c + (data->unknown2c - fog->unknown4c) * unknown1c;
      f32 value50 = fog->unknown50 + (data->unknown50 - fog->unknown50) * unknown1c;
      f32 power = fog->unknown54 + (data->unknown30 - fog->unknown54) * unknown1c;
      fog->unknown20 = color;
      fog->unknown2c = sideColor;
      fog->unknown38 = sunColor;
      fog->unknown44 = nearValue;
      fog->unknown48 = farValue;
      fog->unknown58 = value58;
      fog->unknown5c = value5c;
      fog->unknown60 = value60;
      fog->unknown64 = value64;
      fog->unknown4c = strength;
      fog->unknown50 = value50;
      fog->unknown54 = power;
    } else {
      setupFog(fog, data);
    }
  } else if (data->unknown48 & 1) {
    calcFogFrameUpdate(data, m_frameSpd);
    calcAnimFog(fog, data);
  } else {
    setupFog(fog, data);
  }
  m_drFogMan->unknown18 = fog->unknown20;
  m_drFogMan->unknown24 = fog->unknown2c;
  m_drFogMan->unknown30 = fog->unknown38;
  setFogValue(m_drFogMan->unknown3c, fog->unknown44);
  setFogValue(m_drFogMan->unknown40, fog->unknown48);
  setFogValue(m_drFogMan->unknown44, fog->unknown4c);
  setFogValue(m_drFogMan->unknown48, fog->unknown50);
  setFogValue(m_drFogMan->unknown4c, fog->unknown54);
  setFogValue(m_drFogMan->unknown50, fog->unknown58);
  setFogValue(m_drFogMan->unknown54, fog->unknown5c);
  setFogValue(m_drFogMan->unknown58, fog->unknown60);
  setFogValue(m_drFogMan->unknown5c, fog->unknown64);
}

void DrEnvironmentObjLgt::setupAmbient(DrEnvironmentLgtList *list, DrLightObjAmb *light, const LgtObjData *data, int screen) {
  mm::Col3 color(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  f32 intensity = data->unknown18;
  light->unknown30 = mm::Col3(color.r * intensity, color.g * intensity, color.b * intensity);
  list->m_lightObj = light;
  if (data->unknown00 != 0) {
    const unknown003 *amb = reinterpret_cast<const unknown003 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
    DrPixlPostParm *postParm = m_drMan->unknown120[screen];
    postParm->unknown1064 = amb->unknown00;
  }
}

void DrEnvironmentObjLgt::setupDirectinal(DrEnvironmentLgtList *list, DrLightObjDir *light, const LgtObjData *data, const LgtPosData *pos) {
  const unknown002 *dir = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
  if (data->unknown08 & 0x80000) {
    light->unknown8c = dir->unknown01 * 0.01f;
  }
  if (dir->unknown02 == 1) {
    light->setSoftShadow(true);
  }
  mm::Col3 color(data->unknown18 * data->unknown0c[0], data->unknown18 * data->unknown0c[1], data->unknown18 * data->unknown0c[2]);
  light->unknown80.r = color.r;
  light->unknown80.g = color.g;
  light->unknown80.b = color.b;
  light->setMat(&pos->unknown00.rows[0][0]);
  light->unknown90 = dir->unknown04;
  list->m_lightObj = light;
}

void DrEnvironmentObjLgt::setupPoint(DrEnvironmentLgtList *list, DrLightObjPnt *light, const LgtObjData *data, const LgtPosData *pos) {
  const unknown004 *pnt = reinterpret_cast<const unknown004 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
  mm::Col3 color(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  f32 intensity = data->unknown18;
  light->unknown90 = mm::Col3(color.r * intensity, color.g * intensity, color.b * intensity);
  light->setMat(&pos->unknown00.rows[0][0]);
  light->unknownb0 = pnt->unknown08;
  light->m_size = pos->unknown4c;
  light->unknownac = pnt->unknown0c;
  light->unknowna4 = data->unknown24 == 0.0f ? 1.0f : data->unknown24;
  if (data->unknown08 & 0x10) {
    light->setAmbModeOn(true);
  }
  if (pnt->unknown00 == 1) {
    light->setSoftShadow(true);
  }
  if (data->unknown08 & 0x10000000) {
    light->setSubtractOn(true);
  }
  list->m_lightObj = light;
}

void DrEnvironmentObjLgt::setupSpot(DrEnvironmentLgtList *list, DrLightObjSpt *light, const LgtObjData *data, const LgtPosData *pos) {
  const unknown005 *spt = reinterpret_cast<const unknown005 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
  mm::Col3 color(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
  f32 intensity = data->unknown18;
  light->unknownb0 = mm::Col3(color.r * intensity, color.g * intensity, color.b * intensity);
  light->setMat(&pos->unknown00.rows[0][0]);
  light->m_size = pos->unknown4c;
  light->unknownbc = spt->unknown10;
  light->unknownd0 = spt->unknown0c;
  f32 value = spt->unknown1c;
  if (value <= 0.0f) {
    value = 4.0f;
  }
  light->unknownd8 = value;
  light->unknownc8 = data->unknown24 == 0.0f ? 1.0f : data->unknown24;
  if (data->unknown08 & 0x10) {
    light->setAmbModeOn(true);
  }
  if (spt->unknown00 == 1) {
    light->setSoftShadow(true);
  }
  if (data->unknown08 & 0x1000) {
    light->setCharShadow(true);
  }
  if (data->unknown08 & 0x2000) {
    light->setBaseMapShadow(true);
  }
  if (data->unknown08 & 0x4000) {
    light->setInstMapShadow(true);
  }
  if (data->unknown08 & 0x8000) {
    light->setInstSelMapShadow(true);
  }
  if (data->unknown08 & 0x10000000) {
    light->setSubtractOn(true);
  }
  light->unknowndc = spt->unknown20;
  light->unknowne0 = spt->unknown08;
  light->unknowne4 = spt->unknown14;
  list->m_lightObj = light;
}

void DrEnvironmentObjLgt::changeMemCall(const void *data) {
  m_lgtFileHeader = static_cast<const LgtFileHeader *>(data);
  const LgtFileHeader *header = static_cast<const LgtFileHeader *>(data);
  const u8 *base = static_cast<const u8 *>(data);
  if (header->unknown08 != 0) {
    const unknown010 *objTable = reinterpret_cast<const unknown010 *>(base + header->unknown08);
    const LgtObjData *obj = reinterpret_cast<const LgtObjData *>(base + objTable->unknown04);
    m_lgtObjData = obj;
    if (header->unknown20 != 0) {
      changeMemAnim(base, header->unknown20);
    } else if (objTable->unknown28 != 0) {
      changeMemAnim(base, objTable->unknown28);
    }
    const unknown011 *posTable = reinterpret_cast<const unknown011 *>(base + header->unknown0c);
    const LgtPosData *pos = reinterpret_cast<const LgtPosData *>(base + posTable->unknown04);
    m_lgtPosTreeRange = reinterpret_cast<const LgtPosTreeRange *>(base + posTable->unknown0c);
    int lightNum = posTable->unknown00;
    for (int i = 0; i < lightNum; i++, obj++, pos++) {
      unknown198[i].m_lgtObjData = obj;
      unknown198[i].m_lgtPosData = pos;
    }
  }
  if (header->unknown14 != 0) {
    const u8 *file = reinterpret_cast<const u8 *>(m_lgtFileHeader);
    m_lgtGlbFogObj = reinterpret_cast<const LgtGlbFogObj *>(file + reinterpret_cast<const unknown001 *>(file + header->unknown14)->unknown00);
  }
  if (header->unknown28 & LgtFileHeader::FLAG_UNKNOWN_16) {
    m_drResWrkClipList->changeMemCall(reinterpret_cast<const u8 *>(m_lgtFileHeader), header->unknown2c);
  }
  changeMemEnvTimeData(header, reinterpret_cast<const u8 *>(m_lgtFileHeader));
  if (header->unknown24 != 0) {
    const u8 *file = reinterpret_cast<const u8 *>(m_lgtFileHeader);
    unknown178 = reinterpret_cast<const unknown008 *>(file + reinterpret_cast<const unknown012 *>(file + header->unknown24)->unknown04);
  }
}

void DrEnvironmentObjLgt::setupLocalIBL(DrEnvironmentLgtList *list, DrLightObjLocalIBL *light, const LgtObjData *data, const LgtPosData *pos) {
  const unknown014 *ibl = reinterpret_cast<const unknown014 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
  DrLocalIBLSetting setting;
  setting.unknown00 = mm::Vec3(ibl->unknown00[0], ibl->unknown00[1], ibl->unknown00[2]);
  setting.unknown10 = ibl->unknownd4;
  setting.unknown14 = ibl->unknownd8;
  const mm::Vec3NA size(ibl->unknown0c[0], ibl->unknown0c[1], ibl->unknown0c[2]);
  std::memcpy(&setting.unknowna0, &size, sizeof(size));
  mm::Mat44 matrix;
  matrix = pos->unknown00;
  mm::Mat44 scale;
  scale.unknown010(mm::unknown036(setting.unknowna0));
  setting.unknown20.unknown002(scale, matrix);
  setting.unknownc0 = ibl->unknownd5;
  setting.unknownb0 = mm::Vec3(ibl->unknown18[0], ibl->unknown18[1], ibl->unknown18[2]);
  std::memcpy(&setting.unknown60, ibl->unknown24, sizeof(setting.unknown60));
  setting.unknownc4 = ibl->unknownd0;
  setting.unknownc8[0] = ibl->unknown64;
  setting.unknownc8[1] = ibl->unknown88;
  setting.unknownc8[2] = ibl->unknownac;
  setting.unknowne0 = getTexture(ibl->unknownd6);
  setting.unknowne8 = this;
  light->setup(setting);
  list->m_lightObj = light;
}

void DrEnvironmentObjLgt::setupBox(DrEnvironmentLgtList *list, DrLightObjSpt *light, const LgtObjData *data, const LgtPosData *pos) {}

void DrEnvironmentObjLgt::setupCapsule(DrEnvironmentLgtList *list, DrLightObjSpt *light, const LgtObjData *data, const LgtPosData *pos) {}

void DrEnvironmentObjLgt::setFrame(f32 frame) {
  m_frame = frame;
  DrEnvironmentAnim::setFrame(frame);
}

void DrEnvironmentObjLgt::update() {
  if (unknown8c & FLAG_UNKNOWN_0) {
    unknown007();
    DrEnvironmentLgtList **lists = unknown1a8;
    for (int i = 0; i < unknown1e4; i++, lists++) {
      DrEnvironmentLgtList *list = *lists;
      (this->*s_pCallEnvRelase[list->m_lgtObjData->unknown04])(list->m_lightObj);
    }
  } else {
    DrMan *drMan = m_drMan;
    DrPixlPostParm *postParm = drMan->unknown120[drMan->unknown1c98];
    unknown14 = drMan->m_timerVal;
    int weather = unknown208;
    unknown208 = postParm->m_lightNum;
    setWeatherNum(drMan, weather != unknown208, unknown150);
    unknown204 = 0;
    if (unknown1fc != 0) {
      updatePosLgt();
    }
    if (unknown200 != 0) {
      updateFog();
    }
  }
}

void DrEnvironmentObjLgt::setupOfsPos() {
  const u8 *base = reinterpret_cast<const u8 *>(m_lgtFileHeader);
  const LgtFileHeader *header = m_lgtFileHeader;
  const unknown010 *objTable = reinterpret_cast<const unknown010 *>(base + header->unknown08);
  const unknown011 *posTable = reinterpret_cast<const unknown011 *>(base + header->unknown0c);
  int lightNum = posTable->unknown00;
  const LgtPosData *pos = reinterpret_cast<const LgtPosData *>(base + posTable->unknown04);
  const LgtObjData *data = reinterpret_cast<const LgtObjData *>(base + objTable->unknown04);
  int pntNum = 0;
  int sptNum = 0;
  for (int i = 0; i < lightNum; i++, data++) {
    if (data->unknown04 == 2) {
      mm::Mat44 matrix;
      matrix = pos[i].unknown00;
      matrix.unknown025(m_offsetPos);
      m_drLightObjPnt[pntNum].setMat(&matrix.rows[0][0]);
      pntNum++;
    } else if (data->unknown04 == 3) {
      mm::Mat44 matrix;
      matrix = pos[i].unknown00;
      matrix.unknown025(m_offsetPos);
      m_drLightObjSpt[sptNum].setMat(&matrix.rows[0][0]);
      sptNum++;
    }
  }
}

void DrEnvironmentObjLgt::setupCalcMatrix() {
  const LgtFileHeader *header = m_lgtFileHeader;
  const u8 *base = reinterpret_cast<const u8 *>(header);
  const unknown010 *objTable = reinterpret_cast<const unknown010 *>(base + header->unknown08);
  const unknown011 *posTable = reinterpret_cast<const unknown011 *>(base + header->unknown0c);
  int lightNum = posTable->unknown00;
  const LgtPosData *pos = reinterpret_cast<const LgtPosData *>(base + posTable->unknown04);
  const LgtObjData *data = reinterpret_cast<const LgtObjData *>(base + objTable->unknown04);
  int dirNum = 0;
  int pntNum = 0;
  int sptNum = 0;
  mm::Mat44 matrix;
  for (int i = 0; i < lightNum; i++, data++) {
    if (data->unknown04 == 1) {
      matrix.unknown009(pos[i].unknown00, m_matrix);
      m_drLightObjDir[dirNum].setMat(matrix);
      dirNum++;
    } else if (data->unknown04 == 2) {
      matrix.unknown009(pos[i].unknown00, m_matrix);
      m_drLightObjPnt[pntNum].setMat(matrix);
      pntNum++;
    } else if (data->unknown04 == 3) {
      matrix.unknown009(pos[i].unknown00, m_matrix);
      m_drLightObjSpt[sptNum].setMat(matrix);
      sptNum++;
    }
  }
}

void DrEnvironmentObjLgt::updatePosLgt() {
  u32 size = (unknown1fc / 32 + 1) * sizeof(u32);
  std::memset(unknown188, 0, unknown990<32>(size));
  unknown007();
  if (m_drResWrkClipList != nullptr) {
    m_drResWrkClipList->update(m_drMan->m_drCalcMan->m_drCalcClipMan);
  }
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  m_frame += m_frameSpd;
  if (m_maxFrame < m_frame) {
    m_frame = 0.0f;
  }
  unknown210.x = viewWork->unknown400.x - m_offsetPos.x;
  unknown210.y = viewWork->unknown400.y - m_offsetPos.y;
  unknown210.z = viewWork->unknown400.z - m_offsetPos.z;
  if (unknown8c & FLAG_UNKNOWN_3) {
    setupCalcMatrix();
    calcLgtPos(viewWork);
  } else {
    if (m_offsetPos.x != unknown220.x || m_offsetPos.y != unknown220.y || m_offsetPos.z != unknown220.z) {
      unknown220.x = m_offsetPos.x;
      unknown220.y = m_offsetPos.y;
      unknown220.z = m_offsetPos.z;
      setupOfsPos();
    }
    calcTreePos(m_lgtPosTreeRange, viewWork);
  }
  DrEnvironmentLgtList **lists = unknown1a8;
  for (int i = 0; i < unknown1e4; i++, lists++) {
    DrEnvironmentLgtList *list = *lists;
    if (!ML_BIT_TEST(unknown188, list->unknown1c)) {
      (this->*s_pCallEnvRelase[list->m_lgtObjData->unknown04])(list->m_lightObj);
    }
  }
  if (unknown204 & 2) {
    m_drLightMan->unknown12c = unknown230;
  }
}

void DrEnvironmentObjLgt::updateFog() {
  if (unknown200 > 0) {
    const u8 *data = reinterpret_cast<const u8 *>(m_lgtFileHeader);
    DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
    const unknown001 *table = reinterpret_cast<const unknown001 *>(data + m_lgtFileHeader->unknown14);
    const LgtGlbFogObj *fog = reinterpret_cast<const LgtGlbFogObj *>(data + table->unknown00);
    for (int i = 0; i < unknown200; i++, fog++) {
      (this->*s_pCallFogCall[fog->unknown4a])(&m_drFogObjGbl[i], viewWork, fog);
    }
  }
  m_drFogMan->m_fogOn = true;
}

void DrEnvironmentObjLgt::calcLgtPos(DrCalcViewWork *viewWork) {
  for (int i = 0; i < unknown1fc; i++) {
    calcLgtObj(i, viewWork);
  }
}

void DrEnvironmentObjLgt::calcTreePos(const LgtPosTreeRange *range, DrCalcViewWork *viewWork) {
  int lightNum = range->unknown22;
  const int *lights = reinterpret_cast<const int *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + range->unknown1c);
  for (int i = 0; i < lightNum; i++, lights++) {
    calcLgtObj(*lights, viewWork);
  }
  int childNum = range->unknown20;
  const u16 *children = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + range->unknown18);
  for (int i = 0; i < childNum; i++, children++) {
    const LgtPosTreeRange *child = m_lgtPosTreeRange + *children;
    if (child->unknown00[0] < unknown210.x || child->unknown0c[0] > unknown210.x || child->unknown00[1] < unknown210.y || child->unknown0c[1] > unknown210.y || child->unknown00[2] < unknown210.z ||
        child->unknown0c[2] > unknown210.z) {
      continue;
    }
    calcTreePos(child, viewWork);
  }
}

void DrEnvironmentObjLgt::calcLgtObj(int index, DrCalcViewWork *viewWork) {
  DrEnvironmentLgtList *list = &unknown198[index];
  const LgtObjData *data = list->m_lgtObjData;
  if (data->unknown08 & 0x10000) {
    u16 anim = data->unknown28;
    const DrEnvironmentAnim::unknown001 *animRange = &DrEnvironmentAnim::unknown00[anim];
    f32 &frame = DrEnvironmentAnim::unknown30[anim];
    frame += m_frameSpd;
    if (frame > animRange->unknown0c) {
      frame = animRange->unknown0c - frame + animRange->unknown08;
    }
  }
  if (data->unknown08 & 0x400) {
    list->unknown18 = 1.0f;
  } else if (!(this->*s_pCallEnvChk[data->unknown04])(list, viewWork, data)) {
    return;
  }
  if ((this->*s_pCallCalcEnv[data->unknown04])(list, viewWork)) {
    ML_BIT_SET(unknown188, index);
    list->m_lightObj->update(m_drLightMan);
    unknown1a0[unknown1e0] = list;
    unknown1e0++;
  }
}

void DrEnvironmentObjLgt::renderLgt() {
  if (unknown8c & FLAG_UNKNOWN_0) {
    return;
  }
  if (unknown1fc != 0 && unknown1e0 != 0) {
    DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
    DrEnvironmentLgtList **lists = unknown1a0;
    for (int i = 0; i < unknown1e0; i++, lists++) {
      DrEnvironmentLgtList *list = *lists;
      DrLightObj *light = list->m_lightObj;
      (this->*s_pCallLgtRender[list->m_lgtObjData->unknown04])(light, shdLgtMan);
    }
  }
}

void DrEnvironmentObjLgt::debugRenderLgt() {
  if (unknown1fc != 0 && unknown1e0 != 0) {
    renderLgt();
  }
}

void DrEnvironmentObjLgt::debugRenderLgt2D() {
  if (!(unknown8c & FLAG_UNKNOWN_0) && unknown1fc != 0) {
    DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
    if (unknown8c & FLAG_UNKNOWN_20) {
      for (int i = 0; i < unknown1fc; i++) {
        DrEnvironmentLgtList *list = &unknown198[i];
        DrLightObj *light = list->m_lightObj;
        (this->*s_pCallLgtRender2D[list->m_lgtObjData->unknown04])(light, shdLgtMan);
      }
    }
  }
}

bool DrEnvironmentObjLgt::callback_Chk_Ambinet_Directional(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork, const LgtObjData *data) {
  if (data->unknown08 & 1) {
    const LgtPosData *pos = list->m_lgtPosData;
    if (unknown1155(pos) > pos->unknown5c * pos->unknown5c) {
      return false;
    }
  }
  if (data->unknown22 != 0 && (unknown8c & FLAG_UNKNOWN_2) && m_group != data->unknown22) {
    return false;
  }
  list->unknown18 = 1.0f;
  return true;
}

bool DrEnvironmentObjLgt::callback_Chk_Point(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork, const LgtObjData *data) {
  const LgtPosData *pos = list->m_lgtPosData;
  if (pos->unknown60 != 0) {
    int clipIdx = pos->unknown60 - 1;
    if (ML_BIT_TEST(m_drResWrkClipList->unknown18, clipIdx)) {
      return false;
    }
  }
  if (unknown006(pos->unknown62)) {
    return false;
  }
  if (data->unknown08 & 1) {
    f32 distSq = unknown1155(pos);
    f32 range = pos->unknown5c + pos->unknown4c;
    if (distSq > range * range) {
      return false;
    }
    f32 fadeStart = range * 0.75f;
    if (distSq > fadeStart * fadeStart) {
      list->unknown18 = 1.0f - (sqrtf(distSq) - fadeStart) / (range - fadeStart);
    } else {
      list->unknown18 = 1.0f;
    }
  } else {
    list->unknown18 = 1.0f;
  }
  if (data->unknown22 != 0 && (unknown8c & FLAG_UNKNOWN_2) && m_group != data->unknown22) {
    return false;
  }
  DrLightObjPnt *light = static_cast<DrLightObjPnt *>(list->m_lightObj);
  if (data->unknown08 & 0x40000) {
    calcAnimTransPnt(light, data, m_offsetPos);
  }
  const mm::Vec3 &position = light->m_pos;
  return viewWork->m_drCalcClipWorkViewPlane.clipTest(position, pos->unknown4c);
}

bool DrEnvironmentObjLgt::callback_Chk_Spot(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork, const LgtObjData *data) {
  const LgtPosData *pos = list->m_lgtPosData;
  if (pos->unknown60 != 0) {
    int clipIdx = pos->unknown60 - 1;
    if (ML_BIT_TEST(m_drResWrkClipList->unknown18, clipIdx)) {
      return false;
    }
  }
  if (unknown006(pos->unknown62)) {
    return false;
  }
  if (data->unknown08 & 1) {
    f32 distSq = unknown1155(pos);
    f32 range = pos->unknown5c + pos->unknown4c;
    if (distSq > range * range) {
      return false;
    }
    f32 fadeStart = range * 0.75f;
    if (distSq > fadeStart * fadeStart) {
      list->unknown18 = 1.0f - (sqrtf(distSq) - fadeStart) / (range - fadeStart);
    } else {
      list->unknown18 = 1.0f;
    }
  } else {
    list->unknown18 = 1.0f;
  }
  if (data->unknown22 != 0 && (unknown8c & FLAG_UNKNOWN_2) && m_group != data->unknown22) {
    return false;
  }
  DrLightObjSpt *light = static_cast<DrLightObjSpt *>(list->m_lightObj);
  if (data->unknown08 & 0x40000) {
    calcAnimTransSpt(light, data, m_offsetPos);
  }
  const mm::Vec3 &position = light->m_pos;
  return viewWork->m_drCalcClipWorkViewPlane.clipTest(position, pos->unknown4c);
}

bool DrEnvironmentObjLgt::callback_Chk_non(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork, const LgtObjData *data) { return false; }

bool DrEnvironmentObjLgt::callback_Chk_LocalIBL(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork, const LgtObjData *data) {
  const LgtPosData *pos = list->m_lgtPosData;
  DrLightObjLocalIBL *light = static_cast<DrLightObjLocalIBL *>(list->m_lightObj);
  list->unknown18 = 1.0f;
  if (unknown006(pos->unknown62)) {
    return false;
  }
  const mm::Vec3 &position = light->unknown110;
  return viewWork->m_drCalcClipWorkViewPlane.clipTest(position, light->unknown120);
}

bool DrEnvironmentObjLgt::callback_Calc_Ambient(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) {
  DrLightObjAmb *light = static_cast<DrLightObjAmb *>(list->m_lightObj);
  const LgtObjData *data = unknown1150(list->m_lgtObjData);
  if (data->unknown08 & 0x4000000) {
    if (data->unknown08 & 0x10000) {
      calcAnimAmbient(light, data, list->unknown18);
    } else {
      mm::Col3 color(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
      f32 intensity = list->unknown18 * data->unknown18;
      light->unknown30 = mm::Col3(color.r * intensity, color.g * intensity, color.b * intensity);
    }
  } else if (data->unknown08 & 0x2000000) {
    DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
    f32 value = postParm->unknown1064;
    mm::Col3 color;
    calcTimeInfo(color, value, list->unknown18, data->unknown2c);
    // Ruling 8: unknown1151 written out, its reference parameter makes the game's two direct stores of the copy an address add (225 instructions against 224).
    if (DrEnvironmentTime::unknown20 != 0.0f) {
      mm::Col3 current = light->unknown30;
      mm::Col3 delta = color - current;
      light->unknown30 = current + DrEnvironmentTime::unknown18 * delta;
    } else {
      light->unknown30 = color;
    }
    if (!postParm->unknown1068) {
      postParm->unknown1064 = value;
    }
  } else if (data->unknown08 & 0x10000) {
    calcAnimAmbient(light, data, list->unknown18);
  } else {
    unknown1151(light->unknown30, unknown1154(list->unknown18, data), *this);
  }
  if (!(unknown204 & 2)) {
    unknown204 |= 2;
    unknown230 = light->unknown30;
  }
  return true;
}

// Inferred role: sets a light intensity, moved toward the new value while the time blend runs; original name unknown.
static void unknown1152(f32 &destination, f32 value, const DrEnvironmentTime &time) {
  f32 result = value;
  if (time.unknown20 != 0.0f) {
    f32 current = destination;
    f32 delta = value - current;
    f32 rate = delta > 0.0f ? powf(time.unknown18, 0.5f) : (delta < 0.0f ? powf(time.unknown18, 2.0f) : time.unknown18);
    result = current + delta * rate;
  }
  destination = result;
}

bool DrEnvironmentObjLgt::callback_Calc_Directional(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) {
  DrLightObjDir *light = static_cast<DrLightObjDir *>(list->m_lightObj);
  const LgtObjData *data = unknown1150(list->m_lgtObjData);
  if (data->unknown08 & 0x4000000) {
    if (data->unknown08 & 0x10000) {
      calcAnimDir(light, data, list->unknown18);
    } else {
      mm::Col3 color(data->unknown0c[0], data->unknown0c[1], data->unknown0c[2]);
      f32 intensity = list->unknown18 * data->unknown18;
      const unknown002 *dir = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
      light->unknown80 = mm::Col3(color.r * intensity, color.g * intensity, color.b * intensity);
      light->unknown90 = dir->unknown04;
    }
  } else if (data->unknown08 & 0x2000000) {
    f32 value = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00)->unknown04;
    mm::Col3 color;
    calcTimeInfo(color, value, list->unknown18, data->unknown2c);
    unknown1151(light->unknown80, color, *this);
    unknown1152(light->unknown90, value, *this);
  } else if (data->unknown08 & 0x10000) {
    calcAnimDir(light, data, list->unknown18);
  } else {
    mm::Col3 color = unknown1154(list->unknown18, data);
    const unknown002 *dir = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
    unknown1151(light->unknown80, color, *this);
    unknown1152(light->unknown90, dir->unknown04, *this);
  }
  if ((data->unknown08 & 4) && !light->isShadowLight()) {
    light->setDirShadow(true, 4);
    light->setCharShadow(true);
    if (m_drMan->unknown1c98 == 0) {
      light->setCacheShadow(true);
    }
  }
  if (data->unknown08 & 0x400) {
    mm::Mat44 position(list->m_lgtPosData->unknown00);
    position.rows[3][0] += viewWork->unknown400.x;
    position.rows[3][1] += viewWork->unknown400.y;
    position.rows[3][2] += viewWork->unknown400.z;
    mm::Mat44 matrix;
    matrix.unknown008(position, viewWork->unknown00);
    light->setMat(matrix);
  }
  m_drLightMan->stockDirList(light);
  return true;
}

bool DrEnvironmentObjLgt::callback_Calc_Point(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) {
  const LgtObjData *data = list->m_lgtObjData;
  DrLightObjPnt *light = static_cast<DrLightObjPnt *>(list->m_lightObj);
  const unknown004 *pnt = reinterpret_cast<const unknown004 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
  light->unknownb0 = pnt->unknown08;
  light->unknownb4[0] = pnt->unknown1c;
  light->unknownb4[1] = pnt->unknown10;
  if (data->unknown08 & 0x2000000) {
    f32 value = light->unknowna8;
    mm::Col3 color;
    calcTimeInfo(color, value, list->unknown18, data->unknown2c);
    if (!light->isSubtract()) {
      if (color.r <= 0.0f && color.g <= 0.0f && color.b <= 0.0f) {
        return false;
      }
    } else if (color.r >= 1.0f && color.g >= 1.0f && color.b >= 1.0f) {
      return false;
    }
    unknown1151(light->unknown90, color, *this);
  } else if (data->unknown08 & 0x10000) {
    calcAnimPnt(light, data, list->unknown18);
  } else {
    light->unknown90 = unknown1154(list->unknown18, data);
  }
  if (data->unknown08 & 0x400) {
    mm::Mat44 position(list->m_lgtPosData->unknown00);
    mm::Mat44 matrix;
    matrix.unknown008(position, viewWork->unknown00);
    light->setMat(matrix);
  }
  DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
  if (light->isSubtract()) {
    shdLgtMan->m_drShdLgtClustered->stockPntList(light);
  } else {
    shdLgtMan->m_hybridLight->stockPntList(light);
  }
  return true;
}

bool DrEnvironmentObjLgt::callback_Calc_Spot(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) {
  const LgtObjData *data = list->m_lgtObjData;
  DrLightObjSpt *light = static_cast<DrLightObjSpt *>(list->m_lightObj);
  const unknown005 *spt = reinterpret_cast<const unknown005 *>(reinterpret_cast<const u8 *>(m_lgtFileHeader) + data->unknown00);
  if (data->unknown08 & 0x2000000) {
    f32 value = light->unknowncc;
    mm::Col3 color;
    calcTimeInfo(color, value, list->unknown18, data->unknown2c);
    if (color.r <= 0.0f && color.g <= 0.0f && color.b <= 0.0f) {
      return false;
    }
    unknown1151(light->unknownb0, color, *this);
  } else if (data->unknown08 & 0x10000) {
    calcAnimSpt(light, data, list->unknown18);
  } else {
    light->unknownb0 = unknown1154(list->unknown18, data);
  }
  if (data->unknown08 & 0x404) {
    const LgtPosData *pos = list->m_lgtPosData;
    if (data->unknown08 & 0x400) {
      mm::Mat44 position(pos->unknown00);
      position.rows[3][0] += viewWork->unknown400.x;
      position.rows[3][1] += viewWork->unknown400.y;
      position.rows[3][2] += viewWork->unknown400.z;
      mm::Mat44 matrix;
      matrix.unknown008(position, viewWork->unknown00);
      light->setMat(matrix);
      if (data->unknown08 & 4) {
        if (!light->isShadowLight()) {
          unknown1153(light, s_nShadowTexType[spt->unknown02]);
        }
        light->unknowncc = spt->unknown04;
      }
    } else if (data->unknown08 & 4) {
      f32 distSq = unknown1155(pos);
      f32 range = data->unknown1c;
      if (distSq <= range * range) {
        if (!light->isShadowLight()) {
          unknown1153(light, s_nShadowTexType[spt->unknown02]);
        }
        f32 fadeStart = range * 0.75f;
        f32 value = spt->unknown04;
        if (distSq > fadeStart * fadeStart) {
          value *= 1.0f - (sqrtf(distSq) - fadeStart) / (range - fadeStart);
        }
        light->unknowncc = value;
        return true;
      }
      if (light->isShadowLight()) {
        light->deleteSptShadow();
      }
    }
  }
  DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
  if (light->isSubtract()) {
    shdLgtMan->m_drShdLgtClustered->stockSptList(light);
  } else {
    shdLgtMan->m_hybridLight->stockSptList(light);
  }
  return true;
}

bool DrEnvironmentObjLgt::callback_Calc_Non(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) { return true; }

bool DrEnvironmentObjLgt::callback_Calc_LocalIBL(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) { return true; }

void DrEnvironmentObjLgt::callback_Ren_Non(DrLightObj *light, DrShdLgtMan *shdLgtMan) {}

void DrEnvironmentObjLgt::callback_Ren_Point(DrLightObj *light, DrShdLgtMan *shdLgtMan) {
  DrAPGxType::setupCullingFront();
  DrAPGxType::setupDepthContl(true, true, 3);
  DrAPGxType::setupBlend(0);
  shdLgtMan->renderDebugPnt(static_cast<DrLightObjPnt *>(light));
}

void DrEnvironmentObjLgt::callback_Ren_Spot(DrLightObj *light, DrShdLgtMan *shdLgtMan) {
  DrAPGxType::setupCullingFront();
  DrAPGxType::setupDepthContl(true, true, 3);
  DrAPGxType::setupBlend(0);
  shdLgtMan->renderDebugSpt(static_cast<DrLightObjSpt *>(light));
}

void DrEnvironmentObjLgt::callback_Ren2D_Non(DrLightObj *light, DrShdLgtMan *shdLgtMan) {}

void DrEnvironmentObjLgt::callback_Ren2D_LocalIBL(DrLightObj *light, DrShdLgtMan *shdLgtMan) {
  DrMan *drMan = m_drMan;
  int height = drMan->unknown5b8->unknown1c;
  f32 scale = drMan->unknown120[drMan->unknown1c98]->getToneMapOn() ? m_drMan->m_drPixlMan->unknown7f0->unknown188 : 1.0f;
  const grlib::CGLibTextureBuffer *texture = static_cast<DrLightObjLocalIBL *>(light)->unknown40;
  if (texture != nullptr) {
    for (u32 face = 0; face < 6; face++) {
      m_drMan->m_drPixlMan->debugRenderCube(*texture, face, 0, false, 5 + face * 129, height - 133, 128, 128, false, scale);
    }
  }
}

void DrEnvironmentObjLgt::callback_Relase_Non(DrLightObj *light) {}

void DrEnvironmentObjLgt::callback_Relase_Point(DrLightObj *light) {
  if (light->isShadowLight()) {
    static_cast<DrLightObjPnt *>(light)->deletePntShadow();
  }
}

void DrEnvironmentObjLgt::callback_Relase_Spot(DrLightObj *light) {
  if (light->isShadowLight()) {
    static_cast<DrLightObjSpt *>(light)->deleteSptShadow();
  }
}

int DrEnvironmentObjLgt::s_nShadowTexType[7] = {0, 1, 2, 3, 4, 5, 6};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallEnvRelase[])(DrLightObj *light) = {
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Point,
    &DrEnvironmentObjLgt::callback_Relase_Spot,
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Non,
};

bool (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallEnvChk[])(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork, const LgtObjData *data) = {
    &DrEnvironmentObjLgt::callback_Chk_Ambinet_Directional,
    &DrEnvironmentObjLgt::callback_Chk_Ambinet_Directional,
    &DrEnvironmentObjLgt::callback_Chk_Point,
    &DrEnvironmentObjLgt::callback_Chk_Spot,
    &DrEnvironmentObjLgt::callback_Chk_non,
    &DrEnvironmentObjLgt::callback_Chk_non,
    &DrEnvironmentObjLgt::callback_Chk_LocalIBL,
};

bool (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallCalcEnv[])(DrEnvironmentLgtList *list, DrCalcViewWork *viewWork) = {
    &DrEnvironmentObjLgt::callback_Calc_Ambient,
    &DrEnvironmentObjLgt::callback_Calc_Directional,
    &DrEnvironmentObjLgt::callback_Calc_Point,
    &DrEnvironmentObjLgt::callback_Calc_Spot,
    &DrEnvironmentObjLgt::callback_Calc_Non,
    &DrEnvironmentObjLgt::callback_Calc_Non,
    &DrEnvironmentObjLgt::callback_Calc_LocalIBL,
};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallLgtRender[])(DrLightObj *light, DrShdLgtMan *shdLgtMan) = {
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Point,
    &DrEnvironmentObjLgt::callback_Ren_Spot,
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Non,
};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallLgtRender2D[])(DrLightObj *light, DrShdLgtMan *shdLgtMan) = {
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_LocalIBL,
};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallFogCall[])(DrFogObjGbl *fog, DrCalcViewWork *viewWork, const LgtGlbFogObj *data) = {
    &DrEnvironmentObjLgt::callback_Fog_Gbl,
};

} // namespace ml

// The rest of the unit follows this file's functions.
// clang-format off
#include "dr_environment_tex.cpp"
#include "dr_environment_time.cpp"
#include "dr_fog_man.cpp"
#include "dr_light_man.cpp"
#include "dr_light_obj.cpp"
// The irradiance volumes (0x71007ea388 to 0x71007ed860) and the image based lights (0x71007edd14 to 0x71007f0778) follow the light objects. The tail of
// deferred functions at the end of the unit (0x71007f0960 to 0x71007f0a90) mixes DrEnvironmentObj, DrFogObj and DrLightObj members with the irrvol
// MemHandlebaseAllocator and _ReslistBase destructors, so irrvol.cpp and dr_ibl_man.cpp are built in this unit.
#include "irrvol.cpp"
#include "dr_ibl_man.cpp"
// clang-format on
