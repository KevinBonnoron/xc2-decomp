#include "dr/dr_res_mdo_seam_wrk_inst.h"

#include <math.h>
#include <new>
#include <string.h>

#include "dr/dr_calc_clip_man.h"
#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_anim.h"
#include "dr/dr_mdo_ctl_seam.h"
#include "dr/dr_mdo_ctl_seam_inst_map.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_occ_query.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_pixl_shadow_cache_obj.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_etc_uniform_obj.h"
#include "dr/dr_res_mdo_inst_anm_obj.h"
#include "dr/dr_res_mdo_pnt_alpha.h"
#include "dr/dr_res_mdo_pos.h"
#include "dr/dr_res_mdo_pos_add_list.h"
#include "dr/dr_res_mdo_seam_parm_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_seam_wrk_base.h"
#include "dr/dr_res_mdo_seam_wrk_pos_inst.h"
#include "dr/dr_res_mdo_vertex.h"
#include "dr/dr_res_occ_uniform_obj.h"
#include "grlib/cglib_vtx_instans.h"
#include "grlib/shd_util.h"
#include "ml/align.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {

namespace {

// Inferred role: header of the position tree work; original type name unknown.
struct unknown406 {
  u32 unknown00; // Inferred role: tree offset; original member name unknown.
  s32 unknown04; // Inferred role: tree num; original member name unknown.
};

// Inferred role: box of the read off collision table; original type name unknown.
struct unknown407 {
  f32 unknown00[3][4]; // Inferred role: axes, one per row; original member name unknown.
  f32 unknown30[3];    // Inferred role: center; original member name unknown.
  u32 unknown3c;       // Inferred role: bit of the parm read table; original member name unknown.
  f32 unknown40[3];    // Inferred role: half extents; original member name unknown.
  u32 unknown4c;       // Inferred role: shadow flag bit; original member name unknown.
};

static_assert(sizeof(unknown407) == 0x50, "");

// Inferred role: header of the read off collision box table; original type name unknown.
struct unknown408 {
  s32 unknown00; // Inferred role: box count; original member name unknown.
  u32 unknown04; // Inferred role: offset of the boxes; original member name unknown.
};

// Inferred role: texture list of a model of the position data at the offset unknown38 of unknown404 (stride 0x10); original type name unknown.
struct unknown411 {
  u32 unknown00; // Inferred role: offset of the texture indices (u16) from the position data; original member name unknown.
  s32 unknown04; // Inferred role: texture index count; original member name unknown.
  u8 _08[0x10 - 0x08];
};

} // namespace

u16 *DrResMdoSeamWrkPosInst::s_pVertexTbl;
u16 *DrResMdoSeamWrkPosInst::s_pTextureTbl;
DrResMdoSeamVertex *DrResMdoSeamWrkPosInst::s_pSeamVertex;
DrResMdoSeamTexture *DrResMdoSeamWrkPosInst::s_pSeamTexture;
DrResMdoSeamParmRead *DrResMdoSeamWrkPosInst::s_pParmRead;

f32 DrResMdoSeamWrkInst::SEAM_INSTMAP_READ_ADD_CHECK = 20.0f;
f32 DrResMdoSeamWrkInst::SEAM_INSTMAP_READ_IN_CHECK = 5.0f;

DrResMdoSeamWrkInst::DrResMdoSeamWrkInst()
    : m_mdoWrkMatRes(nullptr), unknown58(nullptr), m_drResMdoVertex(nullptr), unknown70(0), unknown74(0), unknown84(0), unknown88(0), unknown8a(0), unknown98(0), m_drResMdoSeamMemObj(nullptr),
      unknown118(nullptr), unknown128(nullptr), m_drResMdoSeamWrkInst(nullptr), unknown140(0), unknown144(0), unknown156(0), unknown158(0), unknown1b0(nullptr), unknown1b8(nullptr) {}

DrResMdoSeamWrkInst::~DrResMdoSeamWrkInst() { release(); }

void DrResMdoSeamWrkInst::release() {
  if (unknown118 != nullptr) {
    // The game reads the count once, before the loop (0x71008808dc).
    int num = m_mdsSeamInstMapHead->unknown3c + 1;
    for (int i = 0; i < num; i++) {
      unknown118[i].releaseBaseInstPos();
    }
    unknown118 = nullptr;
    unknown140 = 0;
  }
  if (m_drResMdoSeamWrkInst != nullptr) {
    m_drResMdoSeamWrkInst->m_drResMdoSeamWrkInst = nullptr;
  }
  m_drResMdoSeamWrkInst = nullptr;
  for (int i = 0; i < unknown98; i++) {
    MTL_SAFE_FREE(unknown90[i]);
  }
  unknown98 = 0;
  MTL_SAFE_FREE(m_mdoWrkMatRes);
  MTL_SAFE_FREE(unknown58);
  MTL_SAFE_DELETE(m_drResMdoVertex);
  m_drResMdoSeamMemObj = nullptr;
  unknown158 = 0;
}

void DrResMdoSeamWrkInst::releaseCache(DrMdoCtlSeamInstMap *ctl) {
  // The game reads the count once, before the loop (0x7100880a7c).
  int num = m_mdsSeamInstMapHead->unknown3c;
  for (int i = 0; i < num; i++) {
    if (ML_BIT_TEST(unknowne8, i) != 0) {
      if (unknown118[i + 1].m_drResMdoSeamMemObj != nullptr) {
        ctl->releaseFreeSeamMemObj(unknown118[i + 1].m_drResMdoSeamMemObj);
      }
      unknown118[i + 1].releaseBaseInstPos();
    }
  }
  release();
}

// 0x7100880bd8. Inlines DrResMdoPntAlphaMan::setWrk (0x7100872204), the DrResMdoVertex constructor and the DrResMdoSeamWrkPosInst constructor. The size chain adds the point alpha block
// before the alignment that follows the texture list table: the game's order of the first terms (0x7100880d04 to 0x7100880d4c) only appears with the block added first.
void DrResMdoSeamWrkInst::setupWork(MdoWrkMatRes *matRes, grlib::CGLibTriUniformArray *uniforms, mtl::ALLOC_HANDLE handle, DrMdoCtlSeamInstMap *ctl, const MdsSeamInstMapHead *head,
                                    const u32 *hideBits, u32 max, const DrResMdoInstAnmObj *anm) {
  unknown40 = hideBits;
  unknown70 = 0;
  unknown74 = 0;
  unknown78 = 0;
  unknown154 = 0;
  unknown156 = 0;
  unknown152 = 0;
  unknown144 = 0;
  m_drResMdoSeamWrkInst = nullptr;
  unknown88 = 0;
  unknown8a = 0;
  unknown1b0 = nullptr;
  matRes->unknowna0 = uniforms;
  m_mdoWrkMatRes = matRes;
  m_mdsSeamInstMapHead = head;
  const unknown404 *data = reinterpret_cast<const unknown404 *>(reinterpret_cast<const u8 *>(head) + head->unknown18);
  unknown28 = data;
  unknown30 = reinterpret_cast<const DrMdoCtlPos::unknown018 *>(reinterpret_cast<const u8 *>(data) + data->unknown08);
  unknown38 = reinterpret_cast<const DrMdoCtlPos::unknown019 *>(reinterpret_cast<const u8 *>(data) + data->unknown10);
  if (head->unknown1c != 0) {
    m_drResMdoVertex = new (DrMan::getIns()->unknown10) DrResMdoVertex(reinterpret_cast<const u8 *>(head) + m_mdsSeamInstMapHead->unknown1c);
  } else {
    m_drResMdoVertex = nullptr;
  }
  u32 size = (m_mdsSeamInstMapHead->unknown3c + 1) * (sizeof(DrResMdoSeamWrkPosInst) + sizeof(DrResMdoSeamWrkPosInst *));
  unknown98 = matRes->unknown30 / max;
  if (matRes->unknown30 % max != 0) {
    unknown98++;
  }
  size += unknown98 * sizeof(void *);
  size += m_mdsSeamInstMapHead->unknown4c * sizeof(DrResMdoSeamTexList *);
  size += DrResMdoPntAlphaMan::getWrkSize(15);
  size = unknown991<32>(size);
  size += matRes->unknown170 * 0x30;
  size += matRes->unknown170 * 2;
  size = unknown991<32>(size);
  size += matRes->unknown170 * (sizeof(unknown002) + sizeof(void *));
  size = unknown991<32>(size);
  unknown7c = size;
  size += (matRes->unknown30 / 16 + 1) * 4;
  size += (matRes->unknown30 / 32 + 1) * 4;
  size += (matRes->unknown170 / 16 + 1) * 4;
  size += (matRes->unknown170 / 32 + 1) * 4;
  size += (head->unknown24 / 16 + 1) * 4;
  size += (data->unknown3c / 32 + 1) * 4;
  size += ((head->unknown2c + data->unknown3c) / 32 + 1) * 4;
  size = unknown991<32>(size);
  size += 0x80;
  unknown7c = size - unknown7c;
  size += (head->unknown24 / 32 + 1) * 4;
  size = unknown991<32>(size);
  size += (head->unknown24 / 16 + 1) * 4;
  size = unknown991<32>(size);
  size += (head->unknown3c / 16 + 1) * 4;
  size = unknown991<32>(size);
  unknown58 = static_cast<u8 *>(mtl::MemManager::allocate(handle, size, 0x20, false, "no name", 0));
  unknown118 = reinterpret_cast<DrResMdoSeamWrkPosInst *>(unknown58);
  u32 offset = (m_mdsSeamInstMapHead->unknown3c + 1) * sizeof(DrResMdoSeamWrkPosInst);
  unknown120 = reinterpret_cast<DrResMdoSeamWrkPosInst **>(unknown58 + offset);
  offset += (m_mdsSeamInstMapHead->unknown3c + 1) * sizeof(DrResMdoSeamWrkPosInst *);
  unknown90 = reinterpret_cast<void **>(unknown58 + offset);
  offset += unknown98 * sizeof(void *);
  for (int i = 0; i < unknown98; i++) {
    unknown90[i] = nullptr;
  }
  if (m_mdsSeamInstMapHead->unknown4c != 0) {
    unknown110 = reinterpret_cast<DrResMdoSeamTexList **>(unknown58 + offset);
    offset += m_mdsSeamInstMapHead->unknown4c * sizeof(DrResMdoSeamTexList *);
    for (int i = 0; i < m_mdsSeamInstMapHead->unknown4c; i++) {
      unknown110[i] = nullptr;
    }
  }
  u32 pntAlphaSize = DrResMdoPntAlphaMan::setWrk(m_drResMdoPntAlphaMan, 15, unknown58 + offset);
  offset = unknown991<32>(offset);
  offset += pntAlphaSize;
  unknown160[0] = reinterpret_cast<DrResMdoPos **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  unknown160[1] = reinterpret_cast<DrResMdoPos **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  unknown160[2] = reinterpret_cast<DrResMdoPos **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  unknown178[0] = reinterpret_cast<DrResMdoPos **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  unknown178[1] = reinterpret_cast<DrResMdoPos **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  unknown178[2] = reinterpret_cast<DrResMdoPos **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  unknown190 = reinterpret_cast<u16 *>(unknown58 + offset);
  offset += matRes->unknown170 * 2;
  offset = unknown991<32>(offset);
  unknown1a0 = reinterpret_cast<unknown002 *>(unknown58 + offset);
  offset += matRes->unknown170 * 0x20;
  unknown1a8 = reinterpret_cast<unknown002 **>(unknown58 + offset);
  offset += matRes->unknown170 * 8;
  offset = unknown991<32>(offset);
  unknowna0 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (matRes->unknown30 / 16 + 1) * 4;
  unknowna8 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (matRes->unknown30 / 32 + 1) * 4;
  unknownb0 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (matRes->unknown170 / 16 + 1) * 4;
  unknownb8 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (matRes->unknown170 / 32 + 1) * 4;
  unknownc0 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (head->unknown24 / 16 + 1) * 4;
  unknownc8 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (data->unknown3c / 32 + 1) * 4;
  unknownd0 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += ((head->unknown2c + data->unknown3c) / 32 + 1) * 4;
  unknownf8 = reinterpret_cast<u32 *>(unknown58 + offset);
  unknown100 = reinterpret_cast<u32 *>(unknown58 + (offset + 0x40));
  offset = unknown991<32>(offset);
  offset += 0x80;
  unknownd8 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (head->unknown24 / 32 + 1) * 4;
  offset = unknown991<32>(offset);
  unknowne0 = reinterpret_cast<u32 *>(unknown58 + offset);
  offset += (head->unknown24 / 16 + 1) * 4;
  offset = unknown991<32>(offset);
  unknowne8 = reinterpret_cast<u32 *>(unknown58 + offset);
  int posSize = (head->unknown3c / 16 + 1) * 4;
  int clearSize = (head->unknown24 / 32 + 1) * 4;
  clearSize = unknown990<32>(clearSize);
  clearSize += (head->unknown24 / 16 + 1) * 4;
  clearSize = unknown990<32>(clearSize);
  clearSize += posSize;
  clearSize = unknown990<32>(clearSize);
  memset(unknownd8, 0, clearSize);
  int count = m_mdsSeamInstMapHead->unknown3c;
  for (int i = 0; i <= count; i++) {
    new (&unknown118[i]) DrResMdoSeamWrkPosInst();
  }
  unknown140 = 1;
  unknown118->setupBaseInstPos(reinterpret_cast<const u8 *>(unknown28), handle, anm);
  unknown120[0] = unknown118;
  if (m_mdsSeamInstMapHead->unknown4c == 0) {
    unknown8a |= 2;
    grlib::CGLibTextureBuffer *dummy = DrMan::getIns()->m_drPixlMan->getDammyTexObj();
    for (int i = 0; i < m_mdsSeamInstMapHead->unknown24; i++) {
      m_mdoWrkMatRes->unknowne8[i] = dummy;
    }
  }
  unknown138 = ctl->m_drResMdoPosAddList;
  unknown1c0 = DrMan::getIns()->m_drCalcMan->m_drCalcViewWork;
}

void DrResMdoSeamWrkInst::changeMemCall() {
  const MdsSeamInstMapHead *head = reinterpret_cast<const MdsSeamInstMapHead *>(m_drResMdoSeamMemObj->m_buffer);
  m_mdsSeamInstMapHead = head;
  unknown28 = reinterpret_cast<const unknown404 *>(reinterpret_cast<const u8 *>(head) + head->unknown18);
  unknown30 = reinterpret_cast<const DrMdoCtlPos::unknown018 *>(reinterpret_cast<const u8 *>(unknown28) + unknown28->unknown08);
  unknown38 = reinterpret_cast<const DrMdoCtlPos::unknown019 *>(reinterpret_cast<const u8 *>(unknown28) + unknown28->unknown10);
  if (head->unknown1c != 0 && m_drResMdoVertex != nullptr) {
    m_drResMdoVertex->changeMemVertex(reinterpret_cast<const u8 *>(head) + head->unknown1c);
  }
  unknown118->changeMemBaseInstPos(reinterpret_cast<const u8 *>(unknown28));
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// In update (0x7100881a68), advancing the count directly or resetting it inside this helper gives 171 instructions but tbz instead of cbz at 0x7100881cf0.
// Returning the next count instead gives 174 instructions.
static inline bool advanceInstReadCount(DrResMdoSeamWrkInst *wrk, const DrResMdoSeamParmRead *parmRead, u32 flags) {
  const unknown721 *map = wrk->unknown18;
  auto isInRange = [map](const mm::Vec3 &position) {
    f32 range = map->unknown30 + DrResMdoSeamWrkInst::SEAM_INSTMAP_READ_ADD_CHECK;
    if (range + map->unknown00[0] < position.x || map->unknown0c[0] - range > position.x) {
      return false;
    }
    if (range + map->unknown00[1] < position.y || map->unknown0c[1] - range > position.y) {
      return false;
    }
    if (range + map->unknown00[2] < position.z || map->unknown0c[2] - range > position.z) {
      return false;
    }
    return true;
  };

  bool isNear = isInRange(parmRead->unknown50);
  for (int i = 0; !isNear && i < parmRead->unknown40; i++) {
    isNear = isInRange(parmRead->unknown10[i]);
  }
  if (isNear) {
    bool isFar = false;
    if (flags & 0x100) {
      mm::Vec3 offset = mm::Vec3(map->unknown18[0], map->unknown18[1], map->unknown18[2]) - parmRead->unknown50;
      isFar = offset.unknown005(offset) >= 4000000.0f;
    }
    if ((flags & 0x10) && (map->unknown3e & 8)) {
      isFar = true;
    }
    if ((flags & 0x100) && (map->unknown3e & 4)) {
      isFar = true;
    }
    if (!isFar) {
      return false;
    }
  }
  wrk->unknown88 = isNear ? wrk->unknown88 + 1 : 23;
  return true;
}

bool DrResMdoSeamWrkInst::update(const DrResMdoSeamParmRead *parmRead, bool isOpen, u32 flags) {
  unknown8a &= ~0x40;
  if (m_mdoWrkMatRes == nullptr) {
    unknown88 = 0;
    return false;
  }
  if (m_drResMdoSeamMemObj->unknown24 & 2) {
    unknown8a |= 0x40;
    changeMemCall();
  }
  if (unknown88 >= 20 || isOpen || (unknown8a & 4)) {
    unknown8a |= 4;
    unknown88++;
    if (unknown88 >= 23) {
      unknown88 = 23;
    }
    if ((unknown8a & 0x21) == 1) {
      return true;
    }
    unknown8a &= ~0x20;
    return false;
  }
  unknown8a &= ~0x20;
  if (unknown18->unknown3e & 1) {
    if (m_drResMdoSeamWrkInst != nullptr) {
      unknown88++;
      return false;
    }
    unknown88 = 23;
    return false;
  }
  if (!advanceInstReadCount(this, parmRead, flags)) {
    unknown88 = 0;
  }
  return false;
}

void DrResMdoSeamWrkInst::calcEtcInstPos(DrMdoCtlSeamInstMap *) {
  if (unknown88 > 0x16) {
    for (int i = 0; i < unknown140; i++) {
      unknown120[i]->delCall();
    }
    unknown8a |= 1;
  }
  unknown8a &= 0xfe6f;
  unknown156 = 0;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: distance test along one axis of a box of callReadOffColiTest (0x71008822bc), called three times. Forms tried without the helper: the extent written inline
// (`extent >= fabsf(...)`) loads it before the dot product and gives 33 differing lines, `fabsf(...) <= extent` gives `fcmp distance, extent; b.hi`; the call form puts the load of
// the extent after the dot product, which is the game's schedule of the first test (0x7100882324) and its `fcmp extent, distance` (0x7100882358).
static bool isWithinAxis(const unknown407 *box, int axis, f32 distance) { return box->unknown40[axis] >= fabsf(distance); }

bool DrResMdoSeamWrkInst::callReadOffColiTest(const mm::Vec3 &position, const DrResMdoSeamParmRead *parmRead) {
  const MdsSeamInstMapHead *head = m_mdsSeamInstMapHead;
  if (head->unknown54 != 0) {
    const unknown408 *table = reinterpret_cast<const unknown408 *>(reinterpret_cast<const u8 *>(head) + head->unknown54);
    s32 count = table->unknown00;
    // The explicit count guard puts the `ret` of the guard behind the found block (0x71008823fc); the plain loop (no guard) jumps to the loop exit instead.
    if (count > 0) {
      const unknown407 *box = reinterpret_cast<const unknown407 *>(reinterpret_cast<const u8 *>(head) + table->unknown04);
      for (s32 i = 0; i < count; i++, box++) {
        if (ML_BIT_TEST(parmRead->unknown60, box->unknown3c)) {
          continue;
        }
        f32 x = position.x - box->unknown30[0];
        f32 y = position.y - box->unknown30[1];
        f32 z = position.z - box->unknown30[2];
        if (isWithinAxis(box, 0, x * box->unknown00[0][0] + y * box->unknown00[1][0] + z * box->unknown00[2][0]) &&
            isWithinAxis(box, 2, x * box->unknown00[0][2] + y * box->unknown00[1][2] + z * box->unknown00[2][2]) &&
            isWithinAxis(box, 1, x * box->unknown00[0][1] + y * box->unknown00[1][1] + z * box->unknown00[2][1])) {
          unknown156 |= 0x80 << box->unknown4c;
          return false;
        }
      }
    }
    return true;
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: distance test along one axis of a box of callReadColiTest (0x7100882400) with a margin, called three times. Forms tried without the helper: the expression written
// in isInAddBox gives other registers and schedule (83 of 87 instructions aligned, 8 differing blocks).
static bool isWithinAddAxis(const unknown407 *box, int axis, f32 add, f32 distance) { return add + box->unknown40[axis] >= fabsf(distance); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: tells whether the position lies in one of the boxes, user callReadColiTest (0x7100882400). Forms tried without the helper: the loop written in the function is
// unrolled (136 to 137 instructions against 87, 6 forms).
static bool isInAddBox(const unknown407 *box, s32 count, const mm::Vec3 &position, f32 add) {
  for (s32 i = 0; i < count; i++, box++) {
    f32 x = position.x - box->unknown30[0];
    f32 y = position.y - box->unknown30[1];
    f32 z = position.z - box->unknown30[2];
    if (isWithinAddAxis(box, 0, add, x * box->unknown00[0][0] + y * box->unknown00[1][0] + z * box->unknown00[2][0]) &&
        isWithinAddAxis(box, 2, add, x * box->unknown00[0][2] + y * box->unknown00[1][2] + z * box->unknown00[2][2]) &&
        isWithinAddAxis(box, 1, add, x * box->unknown00[0][1] + y * box->unknown00[1][1] + z * box->unknown00[2][1])) {
      return true;
    }
  }
  return false;
}

bool DrResMdoSeamWrkInst::callReadColiTest(const mm::Vec3 &position, bool isFirst) {
  const MdsSeamInstMapHead *head = m_mdsSeamInstMapHead;
  if (head->unknown50 != 0) {
    const unknown408 *table = reinterpret_cast<const unknown408 *>(reinterpret_cast<const u8 *>(head) + head->unknown50);
    const unknown407 *box = reinterpret_cast<const unknown407 *>(reinterpret_cast<const u8 *>(head) + table->unknown04);
    f32 add = isFirst ? ((unknown8a & 8) == 0 ? 0.0f : 10.0f) : 0.0f;
    // Both returns are needed: with one common tail behind the count guard, or without the guard, the branch of a missing table goes to the return of the found box.
    if (table->unknown00 > 0) {
      if (isInAddBox(box, table->unknown00, position, add)) {
        if (isFirst) {
          unknown8a |= 8;
        }
        return false;
      }
      if (isFirst) {
        unknown8a &= ~8;
      }
      return true;
    }
    if (isFirst) {
      unknown8a &= ~8;
    }
    return true;
  }
  return false;
}

// Same body as DrResMdoSeamWrkBase::callTexReadUpdate (0x710087d080) on the instance map header, plus the release mode (0x710088255c); setStockTexList is inlined (0x71008792cc).
bool DrResMdoSeamWrkInst::callTexReadUpdate(u16 *textureListFlags, DrResMdoSeamTexList *texLists, DrMdoCtlSeamInstMap *ctl, bool isRelease) {
  if (m_mdsSeamInstMapHead->unknown4c != 0) {
    if (isRelease) {
      if ((unknown8a & 2) == 0) {
        return true;
      }
      unknown8a &= ~2;
      for (s32 i = 0; i < m_mdsSeamInstMapHead->unknown4c; i++) {
        unknown110[i] = nullptr;
      }
      s32 count = m_mdsSeamInstMapHead->unknown24;
      for (s32 i = 0; i < count; i++) {
        ML_BIT_CLEAR(unknowne0, i);
        ML_BIT_CLEAR(unknowne0, count + i);
      }
      return true;
    }
    if (m_mdsSeamInstMapHead->unknown4c > 0) {
      const u16 *index = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown48);
      bool isRead = false;
      for (s32 i = 0; i < m_mdsSeamInstMapHead->unknown4c; i++, index++) {
        u16 list = textureListFlags[*index];
        if (list == 0) {
          ctl->m_drResMdoSeamParmRead.setStockTexList(*index);
          isRead = true;
        } else {
          texLists[list - 1].unknown3a = 0;
          unknown110[i] = &texLists[list - 1];
        }
      }
      if (isRead) {
        return true;
      }
    }
    if ((unknown8a & 2) == 0) {
      unknown8a |= 2;
      grlib::CGLibTextureBuffer *dummy = DrMan::getIns()->m_drPixlMan->getDammyTexObj();
      const unknown401 *entry = reinterpret_cast<const unknown401 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown20);
      for (s32 i = 0; i < m_mdsSeamInstMapHead->unknown24; i++, entry++) {
        unknown963(m_mdoWrkMatRes, i, entry, unknown110, dummy);
      }
    }
  }
  return false;
}

void DrResMdoSeamWrkInst::calcCacheInfo() {
  for (int i = 1; i < unknown140; i++) {
    DrResMdoSeamWrkPosInst *pos = unknown120[i];
    if ((pos->m_drResMdoSeamMemObj->unknown24 & 2) != 0) {
      pos->changeMemEtcInstPos();
    }
  }
}

void DrResMdoSeamWrkInst::calcEtcInstPosUpdate(DrMdoCtlSeamInstMap *ctl) {
  // The game reads the speed before the position updates (0x71008828ac).
  f32 speed = ctl->m_frameSpd * DrMan::getIns()->unknown1c8c;
  for (int i = 0; i < unknown140; i++) {
    unknown120[i]->update();
  }
  m_drResMdoPntAlphaMan->update(speed);
}

void DrResMdoSeamWrkInst::seachCheckStreamList(u16 *textureFlags, DrResMdoSeamTexture *textures) {
  s32 count = m_mdsSeamInstMapHead->unknown24;
  int size = (count / 32 + 1) * 4;
  size = unknown990<32>(size);
  memset(unknownd8, 0, size);
  const unknown401 *entry = reinterpret_cast<const unknown401 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown20);
  for (int i = 0; i < count; i++, entry++) {
    if ((entry->unknown06 & 2) != 0 && textureFlags[entry->unknown04] != 0) {
      if (textures[textureFlags[entry->unknown04] - 1].unknowna1) {
        ML_BIT_SET(unknownd8, i);
      }
    } else if ((entry->unknown06 & 1) != 0) {
      if (unknown110[entry->unknown02]->unknown3b) {
        ML_BIT_SET(unknownd8, i);
      }
    }
  }
}

// Inferred role: moves the loaded bit of a height texture entry of the work to the wanted state and marks the entry as kept when the bit changed; original name unknown.
// Same helper as unknown300 of dr_res_mdo_seam_wrk_base.cpp on the instance tables. One shared helper taking the two bit tables as pointers does not match (414 and 559
// instructions instead of the game's 399 and 549, measured), so each work class has its own, taking the work.
static void unknown301(DrResMdoSeamWrkInst *wrk, s32 bit, s32 i, bool on) {
  if (on) {
    if (ML_BIT_TEST(wrk->unknowne0, bit) == 0) {
      ML_BIT_SET(wrk->unknowne0, bit);
      ML_BIT_SET(wrk->unknownd8, i);
    }
  } else if (ML_BIT_TEST(wrk->unknowne0, bit)) {
    ML_BIT_CLEAR(wrk->unknowne0, bit);
    ML_BIT_SET(wrk->unknownd8, i);
  }
}

// 0x7100884c20. Inlines DrResMdoSeamParmRead::setStockHeightTexture (defined earlier in this unit, dr_res_mdo_lod_parts.cpp). The game never reads the vertex table and the seam vertices
// (x1 and x2 are unused). The texture entry loop has the shape of DrResMdoSeamWrkBase::calcStaemBaseMapMdl (0x710087db04) on the instance map tables, without the stock texture and the height
// bits of the textures; the height bit handling is the same helper. The not requested block is written out as in calcStaemBaseMapMdl (ruling 8: the helper form of that block gives 357
// instructions against 399 there, measured). The count of the materials of the second loop is read before its test (the loop guard shares the compare chain with the bit test: ccmp), so it is a local
// declared before the bit.
void DrResMdoSeamWrkInst::seachNewStreamList(u16 *vertexTbl, DrResMdoSeamVertex *seamVertex, u16 *textureTbl, DrResMdoSeamTexture *seamTexture, DrResMdoSeamParmRead *parmRead,
                                             const MdsSeamOfsTexTblData *table, bool isHeight) {
  s32 mdlCount = m_mdoWrkMatRes->unknown170;
  const MdsMdlTopHeader *mdls = m_mdoWrkMatRes->m_mdsMdlTopHeader;
  for (s32 i = 0; i < mdlCount; i++) {
    if (ML_BIT_TEST(unknownb0, i)) {
      const MdsMdlTopHeader *mdl = &mdls[i];
      s32 num = mdl->unknown04;
      const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(m_mdoWrkMatRes->unknown18 + mdl->unknown00);
      s32 bit = m_mdoWrkMatRes->unknown170 + i;
      if (ML_BIT_TEST(unknownb0, bit) && isHeight) {
        for (s32 j = 0; j < num; j++, info++) {
          ML_BIT_SET(unknowna0, info->unknown0e);
          s32 heightBit = m_mdoWrkMatRes->unknown30 + info->unknown0e;
          ML_BIT_SET(unknowna0, heightBit);
        }
      } else {
        for (s32 j = 0; j < num; j++, info++) {
          ML_BIT_SET(unknowna0, info->unknown0e);
        }
      }
    }
  }
  s32 count = m_mdsSeamInstMapHead->unknown24;
  s32 matCount = m_mdoWrkMatRes->unknown30;
  for (s32 i = 0; i < matCount; i++) {
    if (ML_BIT_TEST(unknowna0, i)) {
      MdoWrkMatRes *matRes = m_mdoWrkMatRes;
      const MdsMatInfoHeader *mat = &matRes->unknown28[i];
      s32 num = mat->unknown24;
      s32 bit = matRes->unknown30 + i;
      if (ML_BIT_TEST(unknowna0, bit)) {
        const MdsMatTextureInfo *info = reinterpret_cast<const MdsMatTextureInfo *>(matRes->unknown10 + mat->unknown20);
        for (s32 j = 0; j < num; j++, info++) {
          ML_BIT_SET(unknownc0, info->unknown00);
        }
      }
    }
  }
  s32 size = (count / 32 + 1) * 4;
  size = unknown990<32>(size);
  memset(unknownd8, 0, size);
  grlib::CGLibTextureBuffer *dummy = DrMan::getIns()->m_drPixlMan->getDammyTexObj();
  const MdsSeamInstMapHead *head = m_mdsSeamInstMapHead;
  const unknown401 *entry = reinterpret_cast<const unknown401 *>(reinterpret_cast<const u8 *>(head) + head->unknown20);
  for (s32 i = 0; i < count; i++, entry++) {
    if ((entry->unknown06 & 2) == 0) {
      if ((entry->unknown06 & 1) && unknown110[entry->unknown02]->unknown3b) {
        ML_BIT_SET(unknownd8, i);
      }
    } else if (textureTbl[entry->unknown04] == 0) {
      if (ML_BIT_TEST(unknowne0, i)) {
        ML_BIT_CLEAR(unknowne0, i);
        s32 heightBit = i + count;
        ML_BIT_CLEAR(unknowne0, heightBit);
        ML_BIT_SET(unknownd8, i);
        unknown963(m_mdoWrkMatRes, i, entry, unknown110, dummy);
      } else if ((entry->unknown06 & 1) && unknown110[entry->unknown02]->unknown3b) {
        ML_BIT_SET(unknownd8, i);
      }
    } else {
      DrResMdoSeamTexture *texture = &seamTexture[textureTbl[entry->unknown04] - 1];
      if (texture->unknowna1) {
        ML_BIT_SET(unknownd8, i);
      }
      if (ML_BIT_TEST(unknowne0, i) == 0) {
        ML_BIT_SET(unknowne0, i);
        ML_BIT_SET(unknownd8, i);
        m_mdoWrkMatRes->unknowne8[i] = &texture->m_cGLibTextureBuffer;
      }
      if (table[entry->unknown04].unknown0c != 0) {
        s32 bit = i + count;
        if (ML_BIT_TEST(unknownc0, i) == 0) {
          unknown301(this, bit, i, texture->unknowna3 == 1);
        } else if (texture->unknowna3 == 1) {
          texture->unknowna2 = 0;
          unknown301(this, bit, i, true);
        } else {
          parmRead->setStockHeightTexture(entry->unknown04 + 1);
          unknown301(this, bit, i, false);
        }
      }
    }
  }
  const u8 *entries = reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown20;
  for (s32 i = 0; i < matCount; i++) {
    const MdsMatInfoHeader *mat = &m_mdoWrkMatRes->unknown28[i];
    const MdsMatTextureInfo *infos = reinterpret_cast<const MdsMatTextureInfo *>(m_mdoWrkMatRes->unknown10 + mat->unknown20);
    s32 num = mat->unknown24;
    for (s32 j = 0; j < num; j++) {
      const unknown401 *texEntry = reinterpret_cast<const unknown401 *>(entries + infos[j].unknown00 * 8);
      if ((texEntry->unknown06 & 2) && textureTbl[texEntry->unknown04] == 0) {
        ML_BIT_SET(unknowna8, i);
        break;
      }
    }
  }
  for (s32 i = 0; i < mdlCount; i++) {
    const MdsMdlTopHeader *mdl = &mdls[i];
    const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(m_mdoWrkMatRes->unknown18 + mdl->unknown00);
    s32 num = mdl->unknown04;
    for (s32 j = 0; j < num; j++) {
      if (ML_BIT_TEST(unknowna8, infos[j].unknown0e)) {
        ML_BIT_SET(unknownb8, i);
        break;
      }
    }
  }
}

u32 DrResMdoSeamWrkInst::isSubMdl(u32 index) {
  u32 bit = m_mdsSeamInstMapHead->unknown2c + index;
  return ML_BIT_TEST(unknownd0, bit);
}

// 0x71008854b4. The game multiplies the model count unsigned (`50u`) and keeps the size in 32 bits (`sxtw x2, w8`); the signed multiply widens to 64 bits (measured). The data of the texture
// lists is addressed from the member unknown28, which the game loads again after the bit stores, while the count and the offset come from the pointer read before them.
void DrResMdoSeamWrkInst::beginRenderList(u16 *textureFlags) {
  unknown144 = 0;
  unknown148 = 0;
  for (int i = 0; i < unknown140; i++) {
    DrResMdoSeamMemObj *memObj = unknown120[i]->m_drResMdoSeamMemObj;
    if (memObj != nullptr && memObj->m_size != 0) {
      unknown144 += memObj->m_size;
      unknown148++;
    }
  }
  unknown14c = 0;
  unknown154 = 0;
  unknown70 = 0;
  unknown74 = 0;
  unknown1b0 = nullptr;
  unknown152 = 0;
  memset(unknowna0, 0, unknown7c);
  int size = m_mdoWrkMatRes->unknown170 * 50u;
  size = unknown990<32>(size);
  memset(unknown160[0], 0, size);
  const MdsSeamInstMapHead *head = m_mdsSeamInstMapHead;
  const unknown404 *pos = unknown28;
  s32 headCount = head->unknown2c;
  const u32 *index = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(head) + head->unknown28);
  for (int i = 0; i < headCount; i++) {
    if (index[i] == 0xffff || textureFlags[index[i]] != 0) {
      ML_BIT_SET(unknownd0, i);
    }
  }
  s32 count = pos->unknown3c;
  if (!(unknown18->unknown3e & 2)) {
    const unknown411 *lists = reinterpret_cast<const unknown411 *>(reinterpret_cast<const u8 *>(unknown28) + pos->unknown38);
    for (int i = 0; i < count; i++) {
      const u16 *textures = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(unknown28) + lists[i].unknown00);
      bool isRead = true;
      for (s32 j = 0; j < lists[i].unknown04; j++, textures++) {
        if (textureFlags[*textures] == 0) {
          isRead = false;
          break;
        }
      }
      if (isRead) {
        ML_BIT_SET(unknownd0, i + headCount);
      }
    }
  } else if (m_drResMdoSeamWrkInst != nullptr) {
    m_drResMdoSeamWrkInst->beginRenderList(textureFlags);
    for (int i = 0; i < count; i++) {
      if (m_drResMdoSeamWrkInst->isSubMdl(i)) {
        ML_BIT_SET(unknownd0, headCount + i);
      }
    }
  }
}

void DrResMdoSeamWrkInst::linkReadMdl() { unknown88 = 0; }

void DrResMdoSeamWrkInst::linkReadMdl(u32 index) {
  unknown88 = 0;
  ML_BIT_SET(unknownc8, index);
}

void DrResMdoSeamWrkInst::beginMdl() { unknown150 = 0; }

DrResMdoSeamWrkInst::unknown002 *DrResMdoSeamWrkInst::getMdlInfo() {
  u16 index = unknown150;
  if (index < unknown14c) {
    unknown150 = index + 1;
    return &unknown1a0[index];
  }
  return nullptr;
}

void DrResMdoSeamWrkInst::callShadowCacheInstUpdate(u64 mask) {
  for (int i = 0; i < 0x24; i++) {
    if ((1ull << i) & mask) {
      for (int j = 0; j < unknown140; j++) {
        unknown120[j]->clearShwBitTbl(i);
      }
    }
  }
  unknown158 &= ~mask;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: renders the child chunks of a range tree node and returns whether one of them was drawn. The game masks the accumulated byte at the loop exit only
// (0x7100886450); the same code written in chankRenderMdl has 85 instructions against 86.
static u8 renderChildChunks(DrResMdoSeamWrkInst *self, const MdsPosRangeTreeData *tree, MdoArgSeamInst &arg) {
  u32 count = tree->unknown1c;
  if (count == 0) {
    return 0;
  }
  u8 flag = 0;
  const u16 *child = reinterpret_cast<const u16 *>(self->unknown128->unknown00 + tree->unknown14);
  for (u32 i = 0; i < count; i++) {
    flag |= self->chankRenderMdl(self->unknown128->m_mdsPosRangeTreeData + *child++, arg);
  }
  return flag & 1;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: renders the sub model of a lod here or through the linked instance, used by objPartsRenderMdl (0x71008864ac). Written in place, as an `if` or a
// conditional, the function has 573 instructions against 574.
static bool renderSubMdl(DrResMdoSeamWrkInst *self, const u16 &index, MdoArgSeamInst &arg) {
  if ((self->unknown18->unknown3e & 2) == 0) {
    return self->chankRenderMdl(self->unknown128->m_mdsPosRangeTreeData + self->unknown128->unknown10[index], arg);
  }
  return self->m_drResMdoSeamWrkInst->linkRenderMdlList(index, arg);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: sets the per lod values of a sub model argument, used by objPartsRenderMdl (0x71008864ac). The assignments written in place give 2 differing blocks.
static void setLodArg(MdoArgSeamInst &sub, f32 range, s32 alpha, bool render) {
  sub.unknown00 = alpha;
  sub.unknown04 = render;
  sub.unknown08 = range;
}

bool DrResMdoSeamWrkInst::chankRenderMdl(const MdsPosRangeTreeData *tree, MdoArgSeamInst &arg) {
  DrCalcViewWork *viewWork = unknown1c0;
  mm::Vec3 diff = viewWork->unknown400 - *reinterpret_cast<const mm::Vec3 *>(tree->unknown00);
  if (diff.unknown005(diff) > tree->unknown10) {
    return false;
  }
  if (!viewWork->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(tree->unknown00), tree->unknown0c)) {
    return false;
  }
  u8 isRender = renderChildChunks(this, tree, arg);
  bool result = isRender != 0;
  if (tree->unknown1e != 0) {
    result = clipRenderMdl(tree, arg) | isRender;
  }
  return result;
}

bool DrResMdoSeamWrkInst::objPartsRenderMdl(const MdsPosKeepData *keep, DrResMdoPos *pos, const MdoArgSeamInst &arg) {
  const DrMdoCtlPos::unknown018 *range = unknown30 + keep->unknown5c;
  const DrMdoCtlPos::unknown019 *lods = unknown38 + (range->unknown00 & 0x0fffffff);
  s32 count = range->unknown04;
  if (count > 0) {
    bool found = false;
    bool isFar = true;
    DrCalcViewWork *view = unknown1c0;
    const DrMdoCtlPos::unknown019 *lod = lods;
    f32 dx = view->unknown400.x - keep->unknown00.rows[3][0];
    f32 dy = view->unknown400.y - keep->unknown00.rows[3][1];
    f32 dz = view->unknown400.z - keep->unknown00.rows[3][2];
    f32 distance = dx * dx + dy * dy + dz * dz;
    for (s32 i = 0; i < count; i++, lod++) {
      f32 limit = lod->unknown04;
      if (!(distance <= limit * limit)) {
        continue;
      }
      isFar = false;
      found = true;
      u32 mdl = lod->unknown08;
      if (mdl & 0x80000000) {
        if (!isSubMdl(mdl & 0x7fffffff)) {
          continue;
        }
        const mm::Vec3 &center = *reinterpret_cast<const mm::Vec3 *>(keep->unknown50);
        if (!view->m_drCalcClipWorkViewPlane.clipTest(center, keep->unknown4c)) {
          return true;
        }
        MdoArgSeamInst sub;
        u32 flags = pos->unknown1e;
        if (!(flags & 0x200) || unknown1c0->unknown9aa) {
          pos->unknown22 = i;
        } else if (!(flags & 0x100) && pos->unknown22 != i) {
          flags |= 0x100;
          pos->unknown1e = flags;
          pos->unknown21 = 0;
        }
        s32 alpha = 0;
        bool isFade = false;
        if (flags & 0x100) {
          if (unknown1c0->unknown9aa) {
            pos->setAddAlphaCnt(0xff);
          } else {
            pos->setAddAlphaCnt(0xf);
          }
          if (pos->unknown21 == 0xff) {
            alpha = 0;
          } else {
            isFade = true;
            alpha = pos->unknown21;
          }
        }
        setLodArg(sub, limit, alpha, true);
        sub.unknown0c = arg.unknown0c;
        sub.m_drResMdoInstAnmObj = arg.m_drResMdoInstAnmObj;
        sub.m_drCalcClipMan = arg.m_drCalcClipMan;
        if (unknown18->unknown3e & 2) {
          m_drResMdoSeamWrkInst->linkRenderMdlList(keep->unknown60, sub);
        } else {
          chankRenderMdl(unknown128->m_mdsPosRangeTreeData + unknown128->unknown10[keep->unknown60], sub);
        }
        if (isFade) {
          const DrMdoCtlPos::unknown019 *old = unknown38 + range->unknown00 + pos->unknown22;
          u32 oldMdl = old->unknown08;
          if (!(oldMdl & 0x80000000) && (unknownd0[oldMdl >> 5] & (1 << (oldMdl & 31)))) {
            unknownb0[oldMdl >> 5] |= 1 << (oldMdl & 31);
            pos->unknown1c = old->unknown08;
            pos->unknown1e &= ~0x400;
            if (unknown160[0][old->unknown08] == nullptr) {
              unknown160[0][old->unknown08] = pos;
            } else {
              unknown178[0][old->unknown08]->m_drResMdoPos = pos;
            }
            unknown178[0][old->unknown08] = pos;
            unknown190[old->unknown08]++;
            unknown74++;
            pos->m_drResMdoPos = nullptr;
            pos->unknown1e |= 0x200;
            return true;
          }
          pos->unknown22 = i;
          pos->unknown1e &= ~0x100;
          pos->unknown21 = 0xff;
        } else {
          pos->unknown21 = 0xff;
          pos->unknown22 = i;
          pos->unknown1e &= ~0x100;
        }
        pos->unknown1e |= 0x200;
        return true;
      }
      if (!(unknownd0[mdl >> 5] & (1 << (mdl & 31)))) {
        continue;
      }
      if (!view->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c) ||
          !arg.m_drCalcClipMan->testPlaneClip(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c)) {
        if (arg.unknown00 == 0) {
          if (count - 1 == i && !(distance <= unknown949(limit) * unknown949(limit))) {
            pos->unknown21 = 0;
          } else {
            pos->unknown21 = 0xff;
          }
        } else {
          pos->unknown21 = 0xff;
        }
        pos->unknown22 = i;
        pos->unknown1e &= ~0x300;
        return true;
      }
      unknownb0[lod->unknown08 >> 5] |= 1 << (lod->unknown08 & 31);
      if (i == 0) {
        u32 bit = m_mdoWrkMatRes->unknown170 + lod->unknown08;
        unknownb0[bit >> 5] |= 1 << (bit & 31);
      }
      bool isFull = true;
      if (count - 1 == i && arg.unknown00 == 0) {
        if (distance <= unknown949(limit) * unknown949(limit)) {
          if (!unknown1c0->unknown9aa) {
            pos->setAddAlphaCnt(0xf);
            isFull = pos->unknown21 == 0xff;
          } else {
            pos->unknown1e &= ~0x300;
          }
        } else if (pos->setSubAlphaCnt(0xf) && !unknown1c0->unknown9aa) {
          isFull = false;
        } else {
          pos->unknown1e &= ~0x300;
          return true;
        }
      }
      u32 flags = pos->unknown1e;
      if (arg.unknown00 == 0 && (flags & 0x200) && !unknown1c0->unknown9aa) {
        if (!(flags & 0x100) && pos->unknown22 != i) {
          flags |= 0x100;
          pos->unknown1e = flags;
          pos->unknown21 = 0;
        }
      } else {
        flags &= ~0x100;
        pos->unknown22 = i;
        pos->unknown1e = flags;
      }
      bool isSet = true;
      if (flags & 0x100) {
        if (unknown1c0->unknown9aa) {
          pos->setAddAlphaCnt(0xff);
        } else {
          pos->setAddAlphaCnt(0xf);
        }
        if (pos->unknown21 == 0xff) {
          flags = pos->unknown1e & ~0x100;
          pos->unknown1e = flags;
          pos->unknown22 = i;
          pos->unknown1c = lod->unknown08;
        } else {
          isSet = false;
          MdoArgSeamInst sub;
          s32 last = pos->unknown22;
          pos->unknown1c = lod->unknown08;
          flags = pos->unknown1e;
          if (last == -1) {
            isFull = false;
            pos->unknown1e = flags & ~0x400;
          } else {
            pos->unknown1e = flags | 0x400;
            const DrMdoCtlPos::unknown019 *old = lods + last;
            bool release = false;
            u32 oldMdl = old->unknown08;
            if (oldMdl & 0x80000000) {
              if (!isSubMdl(oldMdl & 0x7fffffff)) {
                release = true;
              } else {
                setLodArg(sub, old->unknown04, pos->unknown21, false);
                sub.unknown0c = arg.unknown0c;
                sub.m_drResMdoInstAnmObj = arg.m_drResMdoInstAnmObj;
                release = !renderSubMdl(this, keep->unknown60, sub);
                isFull = false;
              }
            } else if (!(unknownd0[oldMdl >> 5] & (1 << (oldMdl & 31)))) {
              release = true;
            } else {
              DrResMdoPos *add = unknown138->createAdd();
              if (add == nullptr) {
                release = true;
              } else {
                unknownb0[old->unknown08 >> 5] |= 1 << (old->unknown08 & 31);
                add->copy(pos);
                add->unknown1c = old->unknown08;
                if (unknown160[0][old->unknown08] == nullptr) {
                  unknown160[0][old->unknown08] = add;
                } else {
                  unknown178[0][old->unknown08]->m_drResMdoPos = add;
                }
                unknown178[0][old->unknown08] = add;
                add->m_drResMdoPos = nullptr;
                unknown190[old->unknown08]++;
                unknown74++;
                add->unknown1e = (add->unknown1e & 63999) | 0x200;
                isFull = false;
              }
            }
            if (release) {
              pos->unknown1e &= ~0x500;
              pos->unknown22 = i;
              pos->unknown21 = 0xff;
              isFull = true;
            }
          }
        }
      } else {
        pos->unknown22 = i;
        if (isFull) {
          pos->unknown21 = 0xff;
        }
        pos->unknown1c = lod->unknown08;
      }
      if (isSet) {
        pos->unknown1e = flags & ~0x400;
      }
      int list;
      if (arg.unknown00 == 0) {
        list = !isFull || !(arg.unknown0c >= distance) ? 1 : 2;
      } else {
        if (arg.unknown04) {
          pos->unknown21 = arg.unknown00;
          list = 2;
        } else {
          pos->unknown21 = arg.unknown00;
          list = 0;
        }
      }
      if (unknown160[list][lod->unknown08] == nullptr) {
        unknown160[list][lod->unknown08] = pos;
      } else {
        unknown178[list][lod->unknown08]->m_drResMdoPos = pos;
      }
      pos->m_drResMdoPos = nullptr;
      unknown178[list][lod->unknown08] = pos;
      unknown190[lod->unknown08]++;
      unknown74++;
      pos->unknown1e |= 0x200;
      return true;
    }
    if (isFar) {
      pos->unknown21 = 0;
      pos->unknown1e &= ~0x300;
      pos->unknown22 = -1;
    }
    return found;
  }
  pos->unknown21 = 0;
  pos->unknown1e &= ~0x300;
  pos->unknown22 = -1;
  return false;
}

bool DrResMdoSeamWrkInst::clipRenderMdl(const MdsPosRangeTreeData *tree, MdoArgSeamInst &arg) {
  DrMan::getIns();
  bool isRender = false;
  u32 count = tree->unknown1e;
  const u32 *index = reinterpret_cast<const u32 *>(unknown128->unknown00 + tree->unknown18);
  for (u32 i = 0; i < count; i++, index++) {
    const MdsPosKeepData *keep = unknown128->m_mdsPosKeepData + *index;
    if (keep->unknown66 != 0 && unknown128->clipCheck(keep->unknown66 - 1)) {
      continue;
    }
    u32 gbl = keep->unknown62;
    if (gbl == 0) {
      isRender |= objPartsRenderMdl(keep, &unknown128->m_drResMdoPos[*index], arg);
      continue;
    }
    if (ML_BIT_TEST(unknown40, gbl) == 0) {
      DrResMdoPos *pos = &unknown128->m_drResMdoPos[*index];
      f32 objAlpha = arg.m_drResMdoInstAnmObj->unknown001(pos->unknown18);
      if (objAlpha > 0.0f) {
        s32 alpha = arg.unknown00;
        if (objAlpha < 1.0f) {
          arg.unknown00 = objAlpha * 255.0f;
        } else {
          arg.unknown00 = 0;
        }
        isRender |= objPartsRenderMdl(keep, pos, arg);
        arg.unknown00 = alpha;
      }
    }
  }
  return isRender;
}

bool DrResMdoSeamWrkInst::linkRenderMdlList(u32 index, MdoArgSeamInst &arg) {
  unknown128 = unknown120[0];
  return chankRenderMdl(unknown128->m_mdsPosRangeTreeData + unknown128->unknown10[index], arg);
}

void DrResMdoSeamWrkInst::seachShadowCheck(DrResMdoInstAnmObj *anm) {
  for (int i = 0; i < unknown140; i++) {
    if (unknown120[i]->unknown68 != 0) {
      DrMan::get();
      DrResMdoSeamWrkPosInst *pos = unknown120[i];
      for (int j = 0; j < pos->unknown68; j++) {
        DrResMdoPosInstAnm *posAnm = anm->m_drResMdoInstPartsAnm[pos->unknown64 + j].m_drResMdoPosInstAnm;
        if (posAnm != nullptr && (posAnm->unknown150 & 0x38) != 0) {
          unknown8a |= 0x80;
          return;
        }
      }
    }
  }
}

void DrResMdoSeamWrkInst::seachRenderMdlList(MdoArgSeamUpdate &update) {
  MdoArgSeamInst arg;
  arg.unknown04 = true;
  arg.unknown00 = 0;
  arg.unknown08 = 999999.0f;
  DrMan *man = DrMan::getIns();
  f32 range = man->unknown1cd0[man->unknown1ccc];
  arg.unknown0c = range * range;
  arg.m_drResMdoInstAnmObj = update.m_drResMdoInstAnmObj;
  arg.m_drCalcClipMan = update.m_drCalcClipMan;
  unknown128 = unknown120[0];
  const unknown404 *data = unknown28;
  for (int i = 0; i < data->unknown2c; i++) {
    chankRenderMdl(unknown128->m_mdsPosRangeTreeData + i, arg);
  }
  for (int i = 1; i < unknown140; i++) {
    unknown128 = unknown120[i];
    const unknown405 *etcData = reinterpret_cast<const unknown405 *>(unknown128->unknown00);
    for (int j = 0; j < etcData->unknown18; j++) {
      chankRenderMdl(unknown128->m_mdsPosRangeTreeData + j, arg);
    }
  }
  for (int i = 0; i < unknown140; i++) {
    unknown128 = unknown120[i];
    int count = unknown128->unknown68;
    u32 index = unknown128->unknown64;
    if (count > 0) {
      for (; count != 0; index++, count--) {
        DrResMdoInstAnmObj *anm = update.m_drResMdoInstAnmObj;
        DrResMdoInstPartsAnm *parts = anm->unknown002(index);
        if (parts->m_drResMdoPosInstAnm == nullptr || (parts->m_drResMdoPosInstAnm->unknown150 & 4) != 0) {
          DrResMdoPos *pos = parts->m_drResMdoPos;
          u32 gbl = pos->m_mdsPosKeepData->unknown62;
          if (gbl == 0 || ML_BIT_TEST(unknown40, gbl) == 0) {
            f32 objAlpha = anm->unknown001(pos->unknown18);
            if (objAlpha > 0.0f) {
              if (objAlpha < 1.0f) {
                arg.unknown00 = objAlpha * 255.0f;
              } else {
                arg.unknown00 = 0;
              }
              objPartsRenderMdl(pos->m_mdsPosKeepData, pos, arg);
            }
          }
        }
      }
    }
  }
}

void DrResMdoSeamWrkInst::seachReadMdlList(u16 *vertexTbl, u16 *textureTbl, DrResMdoSeamVertex *seamVertex, DrResMdoSeamTexture *seamTexture, DrMdoCtlSeamInstMap *ctl) {
  unknown128 = unknown120[0];
  DrResMdoSeamWrkPosInst::seachCalcTbl(vertexTbl, textureTbl, seamVertex, seamTexture, &ctl->m_drResMdoSeamParmRead);
  unknown128->seachReadTreeMdl(unknown156);
  if ((unknown128->unknown74 & 1) != 0) {
    if (m_drResMdoSeamWrkInst == nullptr) {
      unknown70 = unknown18->unknown3c + 1;
    } else {
      m_drResMdoSeamWrkInst->unknown88 = 0;
    }
  }
  for (int i = 1; i < unknown140; i++) {
    unknown128 = unknown120[i];
    unknown128->seachReadTreeMdl(unknown156);
  }
}

// Inferred helper: true when the main read position and every other read position are outside the read collision boxes; original name unknown.
static inline bool unknown933(DrResMdoSeamWrkInst *wrk, const DrResMdoSeamParmRead *parmRead) {
  if (!wrk->callReadColiTest(parmRead->unknown50, true)) {
    return false;
  }
  for (int i = 0; i < parmRead->unknown40; i++) {
    if (!wrk->callReadColiTest(parmRead->unknown10[i], false)) {
      return false;
    }
  }
  return true;
}

u32 DrResMdoSeamWrkInst::updateRenderList(MdoArgSeamUpdate &arg) {
  bool isHeight = (arg.unknown40 & 0x20) == 0;
  if (arg.unknown40 & 0x80) {
    isHeight = (m_mdsSeamInstMapHead->unknown00 & 1) && isHeight;
  }
  calcEtcInstPos(arg.m_drMdoCtlSeamInstMap);
  DrResMdoSeamParmRead *parmRead = &arg.m_drMdoCtlSeamInstMap->m_drResMdoSeamParmRead;
  callReadOffColiTest(parmRead->unknown50, parmRead);
  bool isChange;
  bool isTex;
  if ((unknown18->unknown3e & 1) == 0) {
    beginRenderList(arg.unknown08);
    bool isOut = unknown933(this, parmRead);
    isTex = callTexReadUpdate(arg.unknown28, arg.m_drResMdoSeamTexList, arg.m_drMdoCtlSeamInstMap, isOut);
    isChange = unknown88 > 0x13 || isOut || isTex;
    seachEtcInstPos(parmRead, arg.m_drMdoCtlSeamInstMap, isChange);
    if (unknown88 > 0x13) {
      return 0;
    }
    calcCacheInfo();
    calcEtcInstPosUpdate(arg.m_drMdoCtlSeamInstMap);
    if (!isChange) {
      u64 id = unknown18->unknown24;
      if (id == 0 || ML_BIT_TEST(parmRead->unknown60, id) == 0) {
        unknown8a |= 0x10;
        seachRenderMdlList(arg);
        if (unknown74 != 0) {
          createRenderList(arg);
        }
      }
      seachReadMdlList(arg.unknown08, arg.unknown18, arg.m_drResMdoSeamVertex, arg.m_drResMdoSeamTexture, arg.m_drMdoCtlSeamInstMap);
      seachNewStreamList(arg.unknown08, arg.m_drResMdoSeamVertex, arg.unknown18, arg.m_drResMdoSeamTexture, parmRead, arg.m_mdsSeamOfsTexTblData, isHeight);
    }
  } else {
    bool isOut = unknown933(this, parmRead);
    isTex = callTexReadUpdate(arg.unknown28, arg.m_drResMdoSeamTexList, arg.m_drMdoCtlSeamInstMap, isOut);
    isChange = isOut || isTex;
    if (unknown88 > 0x13) {
      return 0;
    }
    calcCacheInfo();
    calcEtcInstPosUpdate(arg.m_drMdoCtlSeamInstMap);
    if (unknown74 != 0 && !isChange) {
      createRenderList(arg);
    }
    if (!isChange) {
      u64 id = unknown18->unknown24;
      if (id == 0 || ML_BIT_TEST(parmRead->unknown60, id) == 0) {
        unknown8a |= 0x10;
      }
      DrResMdoSeamWrkPosInst::seachCalcTbl(arg.unknown08, arg.unknown18, arg.m_drResMdoSeamVertex, arg.m_drResMdoSeamTexture, parmRead);
      for (int i = 0; i < unknown140; i++) {
        unknown128 = unknown120[i];
        unknown128->seachReadTreeMdl(unknown156);
      }
      seachNewStreamList(arg.unknown08, arg.m_drResMdoSeamVertex, arg.unknown18, arg.m_drResMdoSeamTexture, parmRead, arg.m_mdsSeamOfsTexTblData, isHeight);
    }
  }
  if (isChange && !isTex) {
    seachCheckStreamList(arg.unknown18, arg.m_drResMdoSeamTexture);
  }
  seachShadowCheck(arg.m_drResMdoInstAnmObj);
  return unknown74 != 0;
}

bool DrResMdoSeamWrkInst::linkShadowRenderMdl(u32 index, DrPixlShadowCacheObj &cache, DrMdoCtlSeamInstMap *ctl, f32 range) {
  unknown128 = unknown120[0];
  unknown48 = unknown128->getShwBitTbl(cache.unknown8f2);
  unknown80 = range;
  ctl->beginResAll(m_mdoWrkMatRes);
  bool isRender = seachShadowInstMapRenderChild(cache, ctl, unknown128->m_mdsPosRangeTreeData + unknown128->unknown10[index]);
  ctl->endResAll();
  return isRender;
}

void DrResMdoSeamWrkInst::linkDefShadowRenderMdl(u32 index, DrPixlShadowObj *shadow, DrMdoCtlSeamInstMap *ctl) {
  unknown128 = unknown120[0];
  ctl->beginResAll(m_mdoWrkMatRes);
  seachDefShadowInstMapRenderChild(shadow, ctl, unknown128->m_mdsPosRangeTreeData + unknown128->unknown10[index]);
  ctl->endResAll();
}

void DrResMdoSeamWrkInst::seachDefShadowInstMapRenderChild(DrPixlShadowObj *shadow, DrMdoCtlSeamInstMap *ctl, const MdsPosRangeTreeData *tree) {
  if (shadow->clipTypeChk(*reinterpret_cast<const mm::Vec3 *>(tree->unknown00), tree->unknown0c) == 0) {
    return;
  }
  u32 childCount = tree->unknown1c;
  if (childCount != 0) {
    const u16 *children = reinterpret_cast<const u16 *>(unknown128->unknown00 + tree->unknown14);
    for (u32 i = 0; i < childCount; i++, children++) {
      seachDefShadowInstMapRenderChild(shadow, ctl, unknown128->m_mdsPosRangeTreeData + *children);
    }
  }
  u32 count = tree->unknown1e;
  if (count != 0) {
    const u32 *index = reinterpret_cast<const u32 *>(unknown128->unknown00 + tree->unknown18);
    for (u32 i = 0; i < count; i++, index++) {
      const MdsPosKeepData *keep = unknown128->m_mdsPosKeepData + *index;
      const mm::Mat44 &world = keep->unknown00;
      u32 gbl = keep->unknown62;
      if (gbl != 0 && ML_BIT_TEST(unknown40, gbl) != 0) {
        continue;
      }
      const DrMdoCtlPos::unknown018 *range = unknown30 + keep->unknown5c;
      if ((shadow->unknown50 & 4) != 0 && !(range->unknown00 & 0x80000000)) {
        continue;
      }
      int lodCount = range->unknown04;
      mm::Vec3 diff = unknown1c0->unknown400 - *reinterpret_cast<const mm::Vec3 *>(keep->unknown40);
      f32 distance = diff.unknown005(diff);
      const DrMdoCtlPos::unknown019 *lod = unknown38 + (range->unknown00 & 0x0fffffff);
      for (int j = 0; j < lodCount; j++, lod++) {
        if (distance <= lod->unknown04 * lod->unknown04) {
          u32 mdl = lod->unknown08;
          if (mdl & 0x80000000) {
            if (isSubMdl(mdl & 0x7fffffff)) {
              if ((unknown18->unknown3e & 2) == 0) {
                if (shadow->clipTypeChk(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c) != 0) {
                  seachDefShadowInstMapRenderChild(shadow, ctl, unknown128->m_mdsPosRangeTreeData + unknown128->unknown10[keep->unknown60]);
                }
              } else {
                m_drResMdoSeamWrkInst->linkDefShadowRenderMdl(keep->unknown60, shadow, ctl);
              }
            }
          } else if (ML_BIT_TEST(unknownd0, mdl) != 0 && shadow->clipTypeChk(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c) != 0) {
            const u32 *vertices = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown28);
            mm::Mat44 matrix;
            matrix.unknown009(world, shadow->unknowna0);
            shadow->renderSetup();
            ctl->renderInstShadowCacheRender(this, matrix, vertices[lod->unknown08], m_mdoWrkMatRes->m_mdsMdlTopHeader + lod->unknown08);
          }
        }
      }
    }
  }
}

bool DrResMdoSeamWrkInst::setEtcPosCache(mtl::ALLOC_HANDLE handle, int index, DrResMdoSeamMemObj *memObj, const DrResMdoInstAnmObj *anm) {
  if ((unknown8a & 5) == 0) {
    const MdsSeamInstMapHead *head = m_mdsSeamInstMapHead;
    const unknown400 *entry = reinterpret_cast<const unknown400 *>(reinterpret_cast<const u8 *>(head) + head->unknown38);
    for (int i = 0; i < head->unknown3c; i++, entry++) {
      if (entry->unknown00 == index) {
        ML_BIT_SET(unknowne8, i);
        unknown118[i + 1].setupEtcInstPos(i, memObj, handle, anm);
        unknown120[unknown140] = &unknown118[i + 1];
        unknown140++;
        unknown158 = 0;
        return true;
      }
    }
  }
  return false;
}

// Inferred role: tests whether the main read position or one of the read request positions lies in the box of an etc position entry; original name unknown.
// The game's code holds the box test (x, z, y order) four times, twice for each use of this helper.
static bool unknown302(const unknown400 *entry, const DrResMdoSeamParmRead *parmRead) {
  const mm::Vec3 &main = parmRead->unknown50;
  if (entry->unknown08 >= main.x && entry->unknown14 <= main.x && entry->unknown10 >= main.z && entry->unknown1c <= main.z && entry->unknown0c >= main.y && entry->unknown18 <= main.y) {
    return true;
  }
  for (int i = 0; i < parmRead->unknown40; i++) {
    const mm::Vec3 &pos = parmRead->unknown10[i];
    if (entry->unknown08 >= pos.x && entry->unknown14 <= pos.x && entry->unknown10 >= pos.z && entry->unknown1c <= pos.z && entry->unknown0c >= pos.y && entry->unknown18 <= pos.y) {
      return true;
    }
  }
  return false;
}

void DrResMdoSeamWrkInst::seachEtcInstPos(DrResMdoSeamParmRead *parmRead, DrMdoCtlSeamInstMap *ctl, bool isFirst) {
  int count = m_mdsSeamInstMapHead->unknown3c;
  const unknown400 *entry = reinterpret_cast<const unknown400 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown38);
  for (int i = 0; i < count; i++, entry++) {
    int del = i + count;
    if (ML_BIT_TEST(unknowne8, del)) {
      unknown118[i + 1].delCall();
      ML_BIT_CLEAR(unknowne8, i);
      ML_BIT_CLEAR(unknowne8, del);
      ctl->releaseFreeSeamMemObj(unknown118[i + 1].m_drResMdoSeamMemObj);
      unknown118[i + 1].releaseBaseInstPos();
      for (int j = 1; j < unknown140; j++) {
        if (unknown120[j] == &unknown118[i + 1]) {
          unknown140--;
          for (int k = j; k < unknown140; k++) {
            unknown120[k] = unknown120[k + 1];
          }
          break;
        }
      }
    } else if (ML_BIT_TEST(unknowne8, i)) {
      if (isFirst || !unknown302(entry, parmRead)) {
        ML_BIT_SET(unknowne8, del);
        unknown118[i + 1].delCall();
      }
    } else if (!isFirst && unknown302(entry, parmRead)) {
      parmRead->setStockInstPos(entry->unknown00, this);
    }
  }
}

bool DrResMdoSeamWrkInst::seachShadowInstMapRenderChild(DrPixlShadowCacheObj &cache, DrMdoCtlSeamInstMap *ctl, const MdsPosRangeTreeData *tree) {
  if (!cache.clipTest(*reinterpret_cast<const mm::Vec3 *>(tree->unknown00), tree->unknown0c)) {
    return false;
  }
  u8 isRender = 0;
  u32 childCount = tree->unknown1c;
  if (childCount != 0) {
    const u16 *child = reinterpret_cast<const u16 *>(unknown128->unknown00 + tree->unknown14);
    for (u32 i = 0; i < childCount; i++) {
      isRender |= seachShadowInstMapRenderChild(cache, ctl, unknown128->m_mdsPosRangeTreeData + *child++);
    }
  }
  u32 count = tree->unknown1e;
  if (count != 0) {
    const u32 *index = reinterpret_cast<const u32 *>(unknown128->unknown00 + tree->unknown18);
    mm::Mat44 matrix;
    for (u32 i = 0; i < count; i++, index++) {
      if (ML_BIT_TEST(unknown48, *index) != 0) {
        continue;
      }
      const MdsPosKeepData *keep = unknown128->m_mdsPosKeepData + *index;
      const mm::Mat44 &world = keep->unknown00;
      u32 gbl = keep->unknown62;
      if (gbl != 0 && ML_BIT_TEST(unknown40, gbl) != 0) {
        continue;
      }
      f32 range = unknown80;
      if (range >= keep->unknown4c) {
        continue;
      }
      const DrMdoCtlPos::unknown018 *lodRange = unknown30 + keep->unknown5c;
      const DrMdoCtlPos::unknown019 *lod = unknown38 + (lodRange->unknown00 & 0x0fffffff);
      if (cache.unknown8f0 > 1) {
        if (cache.unknown8f0 == 3) {
          if (lodRange->unknown04 > 1u) {
            lod += 1;
          }
        } else {
          lod += lodRange->unknown04 - 1u;
        }
      }
      u32 mdl = lod->unknown08;
      if (mdl & 0x80000000) {
        if (!isSubMdl(mdl & 0x7fffffff)) {
          isRender = true;
          continue;
        }
        f32 subRange = cache.unknown8f0 > 0 ? 0.5f : 0.0f;
        unknown80 = subRange;
        if ((unknown18->unknown3e & 2) != 0) {
          if (!m_drResMdoSeamWrkInst->linkShadowRenderMdl(keep->unknown60, cache, ctl, subRange)) {
            ML_BIT_SET(unknown48, *index);
          } else {
            isRender = true;
          }
        } else if (cache.clipTest(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c)) {
          if (!seachShadowInstMapRenderChild(cache, ctl, unknown128->m_mdsPosRangeTreeData + unknown128->unknown10[keep->unknown60])) {
            ML_BIT_SET(unknown48, *index);
          } else {
            isRender = true;
          }
        }
        unknown80 = range;
      } else if (ML_BIT_TEST(unknownd0, mdl) == 0 || ML_BIT_TEST(unknownb8, mdl) != 0) {
        isRender = true;
      } else if (cache.clipTest(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c)) {
        const u32 *vertices = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown28);
        matrix.unknown009(world, cache.unknown850);
        ctl->renderInstShadowCacheRender(this, matrix, vertices[lod->unknown08], m_mdoWrkMatRes->m_mdsMdlTopHeader + lod->unknown08);
        ML_BIT_SET(unknown48, *index);
      }
    }
  }
  return isRender & 1;
}

// 0x7100888b48. The id is loaded with ldrsh (0x7100888bb8) and the table indexed through an unsigned register (`ldr w8, [x8, w9, uxtw #2]`, 0x7100888bbc), so
// it goes through a u32 local: indexing with `cache.unknown8f0` directly gives `x9, lsl #2`.
bool DrResMdoSeamWrkInst::seachShadowInstMapRender(DrPixlShadowCacheObj &cache, DrMdoCtlSeamInstMap *ctl) {
  if (unknown18->unknown3e & 1) {
    return false;
  }
  if ((unknown158 & cache.unknown8e8) != 0) {
    return false;
  }
  if ((m_mdsSeamInstMapHead->unknown00 & 4) == 0) {
    u32 id = cache.unknown8f0;
    unknown80 = DrPixlShadowCacheMan::SHADOW_CHECK_RANGE_TBL[id];
    bool isRender = false;
    if (cache.unknown8f0 != 0 && (cache.unknown808 & 8) != 0) {
      isRender = true;
      unknown80 = 15.0f;
    }
    unknown128 = unknown120[0];
    unknown48 = unknown128->getShwBitTbl(cache.unknown8f2);
    const unknown404 *data = unknown28;
    for (int i = 0; i < data->unknown2c; i++) {
      isRender |= seachShadowInstMapRenderChild(cache, ctl, unknown128->m_mdsPosRangeTreeData + i);
    }
    for (int i = 1; i < unknown140; i++) {
      unknown128 = unknown120[i];
      unknown48 = unknown128->getShwBitTbl(cache.unknown8f2);
      const unknown405 *etcData = reinterpret_cast<const unknown405 *>(unknown128->unknown00);
      for (int j = 0; j < etcData->unknown18; j++) {
        isRender |= seachShadowInstMapRenderChild(cache, ctl, unknown128->m_mdsPosRangeTreeData + j);
      }
    }
    if (isRender) {
      return true;
    }
  }
  unknown158 |= cache.unknown8e8;
  return false;
}

void DrResMdoSeamWrkInst::seachDefShadowInstMapRender(DrPixlShadowObj *shadow, DrMdoCtlSeamInstMap *ctl) {
  if ((unknown18->unknown3e & 1) == 0 && (m_mdsSeamInstMapHead->unknown00 & 4) == 0) {
    unknown128 = unknown120[0];
    const unknown404 *data = unknown28;
    for (int i = 0; i < data->unknown2c; i++) {
      seachDefShadowInstMapRenderChild(shadow, ctl, unknown128->m_mdsPosRangeTreeData + i);
    }
    for (int i = 1; i < unknown140; i++) {
      unknown128 = unknown120[i];
      const unknown405 *etcData = reinterpret_cast<const unknown405 *>(unknown128->unknown00);
      for (int j = 0; j < etcData->unknown18; j++) {
        seachDefShadowInstMapRenderChild(shadow, ctl, unknown128->m_mdsPosRangeTreeData + j);
      }
    }
  }
}

void DrResMdoSeamWrkInst::renderShadowPosAnime(DrMdoCtlSeamInstMap *ctl, DrResMdoInstAnmObj *anm, u32 index) {
  for (int i = 0; i < unknown140; i++) {
    if (unknown120[i]->unknown68 != 0) {
      DrPixlShadowCacheMan *cache = DrMan::get()->m_drPixlMan->m_drPixlShadowCacheMan;
      const u32 *vertices = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown28);
      u32 partIndex = unknown120[i]->unknown64;
      int count = unknown120[i]->unknown68;
      for (int j = 0; j < count; j++, partIndex++) {
        DrResMdoInstPartsAnm *part = anm->unknown002(partIndex);
        if (part->m_drResMdoPosInstAnm == nullptr || (part->m_drResMdoPosInstAnm->unknown150 & (8u << index)) == 0) {
          continue;
        }
        DrResMdoPos *pos = part->m_drResMdoPos;
        const MdsPosKeepData *keep = pos->m_mdsPosKeepData;
        u32 gbl = keep->unknown62;
        if (gbl != 0 && ML_BIT_TEST(unknown40, gbl) != 0) {
          continue;
        }
        f32 alpha = anm->unknown001(pos->unknown18);
        if (!(alpha > 0.0f)) {
          continue;
        }
        const DrMdoCtlPos::unknown018 *range = unknown30 + keep->unknown5c;
        if (range->unknown04 > 0) {
          f32 dx = unknown1c0->unknown400.x - keep->unknown00.rows[3][0];
          f32 dy = unknown1c0->unknown400.y - keep->unknown00.rows[3][1];
          f32 dz = unknown1c0->unknown400.z - keep->unknown00.rows[3][2];
          f32 distSq = dx * dx + dy * dy + dz * dz;
          const DrMdoCtlPos::unknown019 *lod = unknown38 + (range->unknown00 & 0x0fffffff);
          for (int k = 0; k < range->unknown04; k++, lod++) {
            if (distSq <= lod->unknown04 * lod->unknown04 && ML_BIT_TEST(unknownd0, lod->unknown08) != 0) {
              mm::Mat44 matrix;
              matrix.unknown009(keep->unknown00, cache->m_SHCACHE_WORK_TBL[cache->unknown187a8].unknown5870);
              ctl->renderInstShadowCacheRender(this, matrix, vertices[lod->unknown08], m_mdoWrkMatRes->m_mdsMdlTopHeader + lod->unknown08);
              break;
            }
          }
        }
      }
    }
  }
}

// 0x71008896d0. The game holds the body for the two render lists (unknown160[1] at 0x7100889744, unknown160[2] at 0x7100889824) twice; the loop over the list type
// is unrolled by Clang 3.9.1 and matches. DrMdoCtlPos::occRender (0x710081828c) has the same body.
void DrResMdoSeamWrkInst::occRender() {
  if (unknown1b0 != nullptr) {
    DrPixlOccQuery *query = DrMan::getIns()->m_drPixlMan->m_drPixlOccQuery;
    DrResOccUniformObj *uniform = DrMan::getIns()->m_drMdlMan->m_drResOccUniformObj;
    for (unknown002 *info = unknown1b0; info != nullptr; info = info->unknown18) {
      u32 index = info->unknown0c;
      const s16 *posNum = &m_mdoWrkMatRes->m_mdsMdlTopHeader[index].unknown28;
      for (int type = 1; type < 3; type++) {
        for (DrResMdoPos *pos = unknown160[type][index]; pos != nullptr; pos = pos->m_drResMdoPos) {
          u16 flags = pos->unknown1e;
          if ((flags & 0xf) != 0) {
            u32 bits = 0;
            int count = 0;
            for (int i = 0; i < *posNum; i++) {
              if ((1 << i) & flags) {
                bits |= 1 << i;
                count++;
              }
            }
            query->occRenderPosAABB(&pos->unknown00_1, uniform->getMatTbl(pos->unknown20), &bits, count);
          }
        }
      }
    }
  }
}

void DrResMdoSeamWrkPosInst::releaseBaseInstPos() {
  if (unknown6c != 0) {
    for (int i = 0; i < unknown6c; i++) {
      m_drResMdoPos[i].release();
    }
    unknown6c = 0;
  }
  m_drResMdoSeamMemObj = nullptr;
  MTL_SAFE_FREE(unknown78);
}

void DrResMdoSeamWrkPosInst::changeMemBaseInstPos(const u8 *data) {
  const unknown404 *header = reinterpret_cast<const unknown404 *>(data);
  unknown00 = data;
  m_mdsPosKeepData = reinterpret_cast<const MdsPosKeepData *>(data + header->unknown18);
  m_mdsPosRangeTreeData = reinterpret_cast<const MdsPosRangeTreeData *>(data + header->unknown28);
  unknown10 = reinterpret_cast<const u32 *>(data + header->unknown20);
  if (header->unknown4c != 0) {
    unknown20 = reinterpret_cast<const unknown003 *>(data + header->unknown4c);
    m_mdsPosReadTreeData = reinterpret_cast<const MdsPosReadTreeData *>(data + unknown20->unknown10);
    unknown30 = reinterpret_cast<const u16 *>(data + unknown20->unknown00);
    unknown38 = reinterpret_cast<const u16 *>(data + unknown20->unknown08);
  }
  for (int i = 0; i < unknown6c; i++) {
    m_drResMdoPos[i].m_mdsPosKeepData = m_mdsPosKeepData + i;
  }
  u32 treeOffset = header->unknown54;
  if (treeOffset != 0) {
    unknown001 *work = unknown40;
    const u8 *base = unknown00;
    work->unknown00 = base;
    work->unknown08 = reinterpret_cast<const unknown409 *>(base + reinterpret_cast<const unknown406 *>(base + treeOffset)->unknown00);
  }
}

void DrResMdoSeamWrkPosInst::seachReadTreeMdl(u32 flags) {
  unknown74 &= 0xfffffffe;
  if (unknown20 != nullptr) {
    for (int i = 0; i < unknown20->unknown18; i++) {
      if ((m_mdsPosReadTreeData[i].unknown2a & flags) == 0) {
        chankReadTreeMdl(&m_mdsPosReadTreeData[i], s_pParmRead->unknown50);
      }
    }
    for (int j = 0; j < s_pParmRead->unknown40; j++) {
      for (int i = 0; i < unknown20->unknown18; i++) {
        if ((m_mdsPosReadTreeData[i].unknown2a & flags) == 0) {
          chankReadTreeMdl(&m_mdsPosReadTreeData[i], s_pParmRead->unknown10[j]);
        }
      }
    }
  }
}

void DrResMdoSeamWrkPosInst::seachCalcTbl(u16 *vertexTbl, u16 *textureTbl, DrResMdoSeamVertex *seamVertex, DrResMdoSeamTexture *seamTexture, DrResMdoSeamParmRead *parmRead) {
  s_pVertexTbl = vertexTbl;
  s_pTextureTbl = textureTbl;
  s_pSeamVertex = seamVertex;
  s_pSeamTexture = seamTexture;
  s_pParmRead = parmRead;
}

void DrResMdoSeamWrkPosInst::delCall() { unknown74 |= 2; }

void DrResMdoSeamWrkPosInst::update() {
  if (unknown74 & 2) {
    return;
  }
  unknown001 *work = unknown40;
  if (work == nullptr) {
    return;
  }
  DrCalcClipMan *clipMan = DrMan::getIns()->m_drCalcMan->m_drCalcClipMan;
  memset(work->unknown18, 0, work->unknown14);
  if (clipMan->unknown70 == nullptr) {
    return;
  }
  const unknown409 *node = work->unknown08;
  for (int i = 0; i < work->unknown10; i++, node++) {
    int rank = 0;
    bool isSet = false;
    const unknown410 *key = reinterpret_cast<const unknown410 *>(work->unknown00 + node->unknown00);
    for (int j = 0; j < node->unknown04; j++, key++) {
      u32 kind = key->unknown02;
      if (rank > key->unknown04) {
        break;
      }
      if (ML_BIT_TEST(clipMan->unknown70, key->unknown00)) {
        rank = key->unknown04;
        isSet = kind == 0;
      } else {
        isSet |= kind == 1;
      }
    }
    if (isSet) {
      ML_BIT_SET(work->unknown18, i);
    }
  }
}

static void unknown303(DrResMdoSeamWrkPosInst *wrk, const MdsPosReadTreeData *tree, f32 level) {
  if (tree->unknown26 != 0) {
    s16 count = tree->unknown26;
    const u16 *list = reinterpret_cast<const u16 *>(wrk->unknown00 + tree->unknown1c);
    for (int i = 0; i < count; i++, list++) {
      u32 index = wrk->unknown30[*list];
      u16 slot = DrResMdoSeamWrkPosInst::s_pVertexTbl[index];
      if (slot != 0) {
        DrResMdoSeamWrkPosInst::s_pSeamVertex[slot - 1].unknown2a = 0;
      } else {
        DrResMdoSeamWrkPosInst::s_pParmRead->setStockVertex(level, index);
      }
    }
  }
}

static void unknown304(DrResMdoSeamWrkPosInst *wrk, const MdsPosReadTreeData *tree, f32 level) {
  if (tree->unknown28 != 0) {
    s16 count = tree->unknown28;
    const u16 *list = reinterpret_cast<const u16 *>(wrk->unknown00 + tree->unknown20);
    for (int i = 0; i < count; i++, list++) {
      u32 index = wrk->unknown38[*list];
      u16 slot = DrResMdoSeamWrkPosInst::s_pTextureTbl[index];
      if (slot != 0) {
        DrResMdoSeamWrkPosInst::s_pSeamTexture[slot - 1].unknowna0 = 0;
      } else {
        DrResMdoSeamWrkPosInst::s_pParmRead->setStockTexture(level, index);
      }
    }
  }
}

template <typename Recurse> static void unknown305(DrResMdoSeamWrkPosInst *wrk, const MdsPosReadTreeData *tree, Recurse recurse) {
  int childCount = tree->unknown24;
  if (childCount != 0) {
    const u16 *children = reinterpret_cast<const u16 *>(wrk->unknown00 + tree->unknown0c);
    for (int i = 0; i < childCount; i++) {
      recurse(wrk->m_mdsPosReadTreeData + children[i]);
    }
  }
}

static bool unknown306(const MdsPosReadTreeData *tree, const mm::Vec3 &position, f32 scale) {
  f32 dx = fabsf(position.x - tree->unknown00);
  f32 dy = fabsf(position.y - tree->unknown04);
  f32 dz = fabsf(position.z - tree->unknown08);
  return tree->unknown10 * scale < dx || tree->unknown14 * scale < dy || tree->unknown18 * scale < dz;
}

void DrResMdoSeamWrkPosInst::chankReadTreeMdl(const MdsPosReadTreeData *tree, const mm::Vec3 &position) {
  if (unknown306(tree, position, 1.0f)) {
    return;
  }
  if (tree->unknown2a & 3) {
    unknown303(this, tree, 0.0f);
    unknown304(this, tree, 0.0f);
  }
  if (tree->unknown2a & 4) {
    unknown74 |= 1;
  }
  unknown305(this, tree, [&](const MdsPosReadTreeData *child) { chankReadTreeMdl(child, position); });
}

void DrResMdoSeamWrkPosInst::chankReadTreeTextureOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position) {
  if (unknown306(tree, position, 1.0f)) {
    return;
  }
  if (tree->unknown2a & 1) {
    unknown304(this, tree, 0.0f);
  }
  unknown305(this, tree, [&](const MdsPosReadTreeData *child) { chankReadTreeTextureOnly(child, position); });
}

void DrResMdoSeamWrkPosInst::chankReadTreeMdlOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position) {
  if (unknown306(tree, position, 1.0f)) {
    return;
  }
  if (tree->unknown2a & 2) {
    unknown303(this, tree, 0.0f);
  }
  if (tree->unknown2a & 4) {
    unknown74 |= 1;
  }
  unknown305(this, tree, [&](const MdsPosReadTreeData *child) { chankReadTreeMdlOnly(child, position); });
}

// The box test stays written out (ruling 8, measured): with unknown306 (the helper of chankReadTreeMdl, 0x710088ca50) for the box test and again with `range` for the second test, this function has
// 112 instructions where the game has 114; the other four functions match with the helper.
void DrResMdoSeamWrkPosInst::chankReadTreeMdlRangeOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position, f32 range) {
  f32 dx = fabsf(position.x - tree->unknown00);
  f32 dy = fabsf(position.y - tree->unknown04);
  f32 dz = fabsf(position.z - tree->unknown08);
  if (tree->unknown10 < dx || tree->unknown14 < dy || tree->unknown18 < dz) {
    return;
  }
  if ((tree->unknown2a & 2) && tree->unknown10 * range >= dx && tree->unknown14 * range >= dy && tree->unknown18 * range >= dz) {
    unknown303(this, tree, range);
  }
  if (tree->unknown2a & 4) {
    unknown74 |= 1;
  }
  unknown305(this, tree, [&](const MdsPosReadTreeData *child) { chankReadTreeMdlRangeOnly(child, position, range); });
}

void DrResMdoSeamWrkPosInst::chankReadTreeTextureRangeOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position, f32 range) {
  if (unknown306(tree, position, range)) {
    return;
  }
  if (tree->unknown2a & 1) {
    unknown304(this, tree, range);
  }
  unknown305(this, tree, [&](const MdsPosReadTreeData *child) { chankReadTreeTextureRangeOnly(child, position, range); });
}

void DrResMdoSeamWrkPosInst::changeMemEtcInstPos() {
  const u8 *data = m_drResMdoSeamMemObj->m_buffer;
  const unknown405 *header = reinterpret_cast<const unknown405 *>(data);
  unknown00 = data;
  m_mdsPosKeepData = reinterpret_cast<const MdsPosKeepData *>(data + header->unknown04);
  m_mdsPosRangeTreeData = reinterpret_cast<const MdsPosRangeTreeData *>(data + header->unknown14);
  unknown10 = reinterpret_cast<const u32 *>(data + header->unknown0c);
  if (header->unknown2c != 0) {
    unknown20 = reinterpret_cast<const unknown003 *>(data + header->unknown2c);
    m_mdsPosReadTreeData = reinterpret_cast<const MdsPosReadTreeData *>(data + unknown20->unknown10);
    unknown30 = reinterpret_cast<const u16 *>(data + unknown20->unknown00);
    unknown38 = reinterpret_cast<const u16 *>(data + unknown20->unknown08);
  }
  for (int i = 0; i < unknown6c; i++) {
    m_drResMdoPos[i].m_mdsPosKeepData = m_mdsPosKeepData + i;
  }
  u32 treeOffset = header->unknown34;
  if (treeOffset != 0) {
    unknown001 *work = unknown40;
    const u8 *base = unknown00;
    work->unknown00 = base;
    work->unknown08 = reinterpret_cast<const unknown409 *>(base + reinterpret_cast<const unknown406 *>(base + treeOffset)->unknown00);
  }
}

u32 DrResMdoSeamWrkPosInst::getDataSize() const {
  if (m_drResMdoSeamMemObj != nullptr) {
    return m_drResMdoSeamMemObj->m_size;
  }
  return 0;
}

u32 DrResMdoSeamWrkPosInst::clipCheck(u32 index) {
  const u32 *bits = unknown40->unknown18;
  return ML_BIT_TEST(bits, static_cast<s32>(index));
}

u32 *DrResMdoSeamWrkPosInst::getShwBitTbl(u32 index) {
  if (unknown60 != 0) {
    return unknown58[index];
  }
  return nullptr;
}

void DrResMdoSeamWrkPosInst::clearShwBitTbl(u32 index) {
  if (unknown60 != 0) {
    memset(unknown58[index], 0, unknown60);
  }
}

void DrResMdoSeamWrkPosInst::clearAllShwBitTbl() {
  if (unknown60 != 0) {
    memset(unknown58[0], 0, unknown60 * 0x24);
  }
}

DrResMdoSeamWrkPosInst::DrResMdoSeamWrkPosInst() : unknown20(nullptr), unknown40(nullptr), m_drResMdoSeamMemObj(nullptr), unknown60(0), unknown6c(0), unknown74(0), unknown78(nullptr) {}

DrResMdoSeamWrkPosInst::~DrResMdoSeamWrkPosInst() { releaseBaseInstPos(); }

// Inferred role: binds the read tables of the position data, if it has any; original name unknown.
// Users: setupBaseInstPos, setupEtcInstPos.
inline void DrResMdoSeamWrkPosInst::unknown983(const u8 *data, u32 readOffset) {
  if (readOffset != 0) {
    unknown20 = reinterpret_cast<const unknown003 *>(data + readOffset);
    m_mdsPosReadTreeData = reinterpret_cast<const MdsPosReadTreeData *>(data + unknown20->unknown10);
    unknown30 = reinterpret_cast<const u16 *>(data + unknown20->unknown00);
    unknown38 = reinterpret_cast<const u16 *>(data + unknown20->unknown08);
  } else {
    unknown20 = nullptr;
  }
}

// Inferred role: adds the size of the position tree work and of its bit table; original name unknown.
// Users: setupBaseInstPos, setupEtcInstPos.
inline void DrResMdoSeamWrkPosInst::unknown984(u32 &size, const u8 *data, u32 treeOffset) {
  if (treeOffset != 0) {
    s32 num = reinterpret_cast<const unknown406 *>(data + treeOffset)->unknown04;
    size = unknown991<32>(size);
    size += sizeof(unknown001);
    size += unknown990<32>((num / 32) * 4 + 4);
  }
}

// Inferred role: adds the size of the shadow bit tables and sets the size of one; original name unknown.
// Users: setupBaseInstPos, setupEtcInstPos.
inline void DrResMdoSeamWrkPosInst::unknown986(u32 &size) {
  if (unknown6c != 0) {
    size += 0x24 * sizeof(u32 *);
    size = unknown991<32>(size);
    u32 shadowSize = unknown6c / 8;
    shadowSize -= shadowSize % 32 - 32;
    size += shadowSize * 0x24;
    unknown60 = shadowSize;
  }
}

// Inferred role: places the shadow bit tables in the work and clears them; original name unknown.
// Users: setupBaseInstPos, setupEtcInstPos.
inline void DrResMdoSeamWrkPosInst::unknown987(u32 offset) {
  if (unknown6c != 0) {
    unknown58 = reinterpret_cast<u32 **>(static_cast<u8 *>(unknown78) + offset);
    offset = unknown991<32>(offset);
    offset += 0x24 * sizeof(u32 *);
    for (s32 i = 0; i < 0x24; i++) {
      unknown58[i] = reinterpret_cast<u32 *>(static_cast<u8 *>(unknown78) + offset);
      offset += unknown60;
    }
    clearAllShwBitTbl();
  }
}

void DrResMdoSeamWrkPosInst::setupBaseInstPos(const u8 *data, mtl::ALLOC_HANDLE handle, const DrResMdoInstAnmObj *anm) {
  releaseBaseInstPos();
  const unknown404 *header = reinterpret_cast<const unknown404 *>(data);
  unknown70 = 0;
  unknown74 = 0;
  m_drResMdoSeamMemObj = nullptr;
  unknown60 = 0;
  unknown40 = nullptr;
  unknown00 = data;
  unknown6c = header->unknown14;
  m_mdsPosKeepData = reinterpret_cast<const MdsPosKeepData *>(data + header->unknown18);
  m_mdsPosRangeTreeData = reinterpret_cast<const MdsPosRangeTreeData *>(data + header->unknown28);
  unknown10 = reinterpret_cast<const u32 *>(data + header->unknown20);
  if (anm->unknown00 == nullptr || anm->unknown00->unknown04 == 0) {
    unknown64 = 0;
    unknown68 = 0;
  } else {
    unknown64 = header->unknown58;
    unknown68 = header->unknown5c;
  }
  u32 size = unknown6c * sizeof(DrResMdoPos);
  unknown983(data, header->unknown4c);
  unknown984(size, data, header->unknown54);
  unknown986(size);
  if (size != 0) {
    unknown78 = mtl::MemManager::allocate(handle, size, 0x20, false, "no name", 0);
    u32 offset = 0;
    if (unknown6c != 0) {
      m_drResMdoPos = static_cast<DrResMdoPos *>(unknown78);
      for (s32 i = 0; i < unknown6c; i++) {
        new (&m_drResMdoPos[i]) DrResMdoPos(m_mdsPosKeepData + i);
      }
      offset = unknown6c * sizeof(DrResMdoPos);
    }
    if (anm->unknown00 != nullptr && anm->unknown00->unknown04 != 0) {
      if (header->unknown48 != 0 || header->unknown64 != 0) {
        anm->setupLink(m_drResMdoPos, header->unknown44, header->unknown48, header->unknown60, header->unknown64);
      }
    }
    if (header->unknown54 != 0) {
      unknown40 = reinterpret_cast<unknown001 *>(static_cast<u8 *>(unknown78) + offset);
      offset = unknown991<32>(offset);
      offset += sizeof(unknown001);
      offset += unknown40->unknown982(unknown00, header->unknown54, static_cast<u8 *>(unknown78) + offset);
    }
    unknown987(offset);
  }
}

// Ruling 8: the rest of setupBaseInstPos and of this function is written out in both. With a shared helper, against 281 and 285 instructions:
// - the whole `size != 0` block stays a call (134 and 138);
// - its position construction, returning or filling the offset: 281 and 285, 3 rows each;
// - its tree work binding, returning or filling the offset: 280 and 284, 61 and 32 rows;
// - the range of the inst anm objects at the top: 279 and 283.
void DrResMdoSeamWrkPosInst::setupEtcInstPos(int index, DrResMdoSeamMemObj *memObj, mtl::ALLOC_HANDLE handle, const DrResMdoInstAnmObj *anm) {
  const u8 *data = memObj->m_buffer;
  releaseBaseInstPos();
  const unknown405 *header = reinterpret_cast<const unknown405 *>(data);
  m_drResMdoSeamMemObj = memObj;
  unknown70 = index;
  unknown74 = 0;
  unknown40 = nullptr;
  unknown60 = 0;
  unknown00 = data;
  unknown6c = header->unknown00;
  m_mdsPosKeepData = reinterpret_cast<const MdsPosKeepData *>(data + header->unknown04);
  m_mdsPosRangeTreeData = reinterpret_cast<const MdsPosRangeTreeData *>(data + header->unknown14);
  unknown10 = reinterpret_cast<const u32 *>(data + header->unknown0c);
  if (anm->unknown00 == nullptr || anm->unknown00->unknown04 == 0) {
    unknown64 = 0;
    unknown68 = 0;
  } else {
    unknown64 = header->unknown38;
    unknown68 = header->unknown3c;
  }
  u32 size = unknown6c * sizeof(DrResMdoPos);
  unknown983(data, header->unknown2c);
  unknown984(size, data, header->unknown34);
  unknown986(size);
  if (size != 0) {
    unknown78 = mtl::MemManager::allocate(handle, size, 0x20, false, "no name", 0);
    u32 offset = 0;
    if (unknown6c != 0) {
      m_drResMdoPos = static_cast<DrResMdoPos *>(unknown78);
      for (s32 i = 0; i < unknown6c; i++) {
        new (&m_drResMdoPos[i]) DrResMdoPos(m_mdsPosKeepData + i);
      }
      offset = unknown6c * sizeof(DrResMdoPos);
    }
    if (anm->unknown00 != nullptr && anm->unknown00->unknown04 != 0) {
      if (header->unknown28 != 0 || header->unknown44 != 0) {
        anm->setupLink(m_drResMdoPos, header->unknown24, header->unknown28, header->unknown40, header->unknown44);
      }
    }
    if (header->unknown34 != 0) {
      unknown40 = reinterpret_cast<unknown001 *>(static_cast<u8 *>(unknown78) + offset);
      offset = unknown991<32>(offset);
      offset += sizeof(unknown001);
      offset += unknown40->unknown982(unknown00, header->unknown34, static_cast<u8 *>(unknown78) + offset);
    }
    unknown987(offset);
  }
}

// Inferred role: sets the instance counts of a model info after the positions of one of its lists; original name unknown.
static inline void unknown906(DrResMdoSeamWrkInst::unknown002 *info, int type, int instanceCount) {
  switch (type) {
  case 0:
    info->unknown06 = instanceCount;
    break;
  case 1:
    info->unknown02 = instanceCount - info->unknown04;
    break;
  }
}

// Inferred role: writes the matrix of a position with its alpha; original name unknown.
static inline void unknown913(DrResMdoSeamWrkInst::unknown002 *info, DrResMdoPos *pos, const mm::Mat44 &matrix, f32 *&back) {
  back -= 13;
  grlib::ShdInstancePosMatrix3x4Set(back, matrix, pos->unknown21 * (1.0f / 255.0f));
  info->unknown04++;
  pos->unknown1e |= DrResMdoPos::FLAG_UNKNOWN_11;
}

void DrResMdoSeamWrkInst::createRenderList(MdoArgSeamUpdate &arg) {
  DrResEtcUniformObj *etcUniform = DrMan::getIns()->m_drMdlMan->m_drResEtcUniformObj;
  u8 *buffer = static_cast<u8 *>(arg.unknown48->getNextInstansBuff());
  u32 offset = arg.unknown48->unknown08;
  if (offset % 0x20 != 0) {
    u32 pad = (0x20 - offset % 0x20) % 0x20;
    buffer += pad;
    offset += pad;
    arg.unknown48->unknown08 = offset;
  }
  int infoSize = unknown990<32>(static_cast<int>(m_mdoWrkMatRes->unknown170 * 0x28u));
  memset(unknown1a0, 0, infoSize);
  mm::Mat44 matrix;
  mm::Mat44 hidden(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 20000.0f, 20000.0f, -20000.0f, 1.0f);
  const u32 *vertexIndices = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(m_mdsSeamInstMapHead) + m_mdsSeamInstMapHead->unknown28);
  int count = m_mdoWrkMatRes->unknown170;
  u32 base = 0;
  for (int i = 0; i < count; i++) {
    if (unknown190[i] == 0) {
      continue;
    }
    f32 *front = reinterpret_cast<f32 *>(buffer) + base;
    unknown002 *info = &unknown1a0[unknown14c];
    info->unknown0e = vertexIndices[i];
    info->unknown0c = i;
    info->unknown14 = offset + base * 4;
    const MdsMdlTopHeader *top = m_mdoWrkMatRes->m_mdsMdlTopHeader + info->unknown0c;
    f32 *back = front + unknown190[i] * 13;
    bool isFlag = false;
    int instanceCount = 0;
    if (top->unknown08 & 4) {
      for (int type = 0; type < 3; type++) {
        for (DrResMdoPos *pos = unknown160[type][i]; pos != nullptr; pos = pos->m_drResMdoPos) {
          matrix.unknown009(pos->m_mdsPosKeepData->unknown00, unknown1c0->unknown40);
          if (pos->unknown21 == 0xff) {
            grlib::ShdInstancePosMatrix3x4Set(front, matrix, 0.5f);
            front += 13;
            pos->unknown1e &= ~DrResMdoPos::FLAG_UNKNOWN_11;
          } else {
            unknown913(info, pos, matrix, back);
          }
          instanceCount++;
        }
        unknown906(info, type, instanceCount);
      }
      if (instanceCount != info->unknown02 || info->unknown04 != 0) {
        unknown152 += instanceCount - info->unknown02;
      }
      const MdsMdlNodeAnmList *list = reinterpret_cast<const MdsMdlNodeAnmList *>(m_mdoWrkMatRes->unknown148->unknown18) + top->unknown2c;
      mm::Mat44 *matrices = static_cast<mm::Mat44 *>(etcUniform->unknown18);
      info->unknown12 = etcUniform->unknown08;
      s32 nodeNum = list->unknown0c;
      u32 floats = nodeNum * 0xc * instanceCount;
      f32 *nodes = static_cast<f32 *>(etcUniform->createUniformBuff((floats >> 2) << 5 | 0x10));
      nodes[0] = list->unknown0c;
      nodes[1] = list->unknown0c * instanceCount;
      f32 *newFront = nodes + 4;
      f32 *newBack = newFront + static_cast<s32>(floats);
      f32 *oldFront = newBack;
      f32 *oldBack = newFront + static_cast<s32>(floats) * 2;
      for (int type = 0; type < 3; type++) {
        DrResMdoPos *pos = unknown160[type][i];
        for (; pos != nullptr; pos = pos->m_drResMdoPos) {
          if (pos->unknown21 == 0xff) {
            arg.m_drMdoCtlSeamInstMap->calcNodeAnim(arg.m_drResMdoInstAnmObj->unknown002(pos->unknown18), matrices, newFront, list, false);
            newFront += nodeNum * 0xc;
            arg.m_drMdoCtlSeamInstMap->calcNodeAnim(arg.m_drResMdoInstAnmObj->unknown002(pos->unknown18), matrices, oldFront, list, true);
            oldFront += nodeNum * 0xc;
          } else {
            newBack -= nodeNum * 0xc;
            arg.m_drMdoCtlSeamInstMap->calcNodeAnim(arg.m_drResMdoInstAnmObj->unknown002(pos->unknown18), matrices, newBack, list, false);
            oldBack -= nodeNum * 0xc;
            arg.m_drMdoCtlSeamInstMap->calcNodeAnim(arg.m_drResMdoInstAnmObj->unknown002(pos->unknown18), matrices, oldBack, list, true);
          }
        }
      }
      unknown1a8[unknown154] = info;
      unknown154++;
    } else {
      if (top->unknown08 & 8) {
        f32 radius = top->unknown30;
        f32 range = radius * 1.3f;
        f32 inner = radius * 0.5f;
        f32 radiusSq = radius * radius;
        f32 rangeSq = range * range;
        f32 innerSq = inner * inner;
        for (int type = 0; type < 3; type++) {
          for (DrResMdoPos *pos = unknown160[type][i]; pos != nullptr; pos = pos->m_drResMdoPos) {
            const MdsPosKeepData *keep = pos->m_mdsPosKeepData;
            matrix.unknown009(keep->unknown00, unknown1c0->unknown40);
            f32 dx = unknown1c0->unknown400.x - keep->unknown50[0];
            f32 dz = unknown1c0->unknown400.z - keep->unknown50[2];
            f32 distance = dx * dx + dz * dz;
            if (distance <= rangeSq) {
              if (keep->unknown001(unknown1c0->unknown400)) {
                f32 alpha;
                if (distance <= radiusSq) {
                  if (unknown1c0->unknown9aa == 0) {
                    alpha = m_drResMdoPntAlphaMan->getAlphaObj(pos->m_mdsPosKeepData, false);
                  } else {
                    m_drResMdoPntAlphaMan->setAlphaReset(pos->m_mdsPosKeepData, false);
                    alpha = 0.0f;
                  }
                  if (distance <= innerSq) {
                    alpha = 0.0f;
                  }
                } else if (unknown1c0->unknown9aa == 0) {
                  alpha = m_drResMdoPntAlphaMan->getAlphaObj(pos->m_mdsPosKeepData, true);
                } else {
                  m_drResMdoPntAlphaMan->setAlphaReset(pos->m_mdsPosKeepData, true);
                  alpha = 1.0f;
                }
                back -= 13;
                if (alpha != 0.0f) {
                  grlib::ShdInstancePosMatrix3x4Set(back, matrix, alpha);
                } else {
                  grlib::ShdInstancePosMatrix3x4Set(back, hidden, alpha);
                }
                info->unknown04++;
                pos->unknown1e |= DrResMdoPos::FLAG_UNKNOWN_11;
              } else if (pos->unknown21 != 0xff) {
                unknown913(info, pos, matrix, back);
              } else {
                grlib::ShdInstancePosMatrix3x4Set(front, matrix, 1.0f);
                const u16 flags = pos->unknown1e & ~DrResMdoPos::FLAG_UNKNOWN_11;
                front += 13;
                pos->unknown1e = flags;
              }
            } else {
              if (pos->unknown21 != 0xff) {
                back -= 13;
                grlib::ShdInstancePosMatrix3x4Set(back, matrix, pos->unknown21 * (1.0f / 255.0f));
                info->unknown04++;
              } else {
                grlib::ShdInstancePosMatrix3x4Set(front, matrix, 1.0f);
                front += 13;
                pos->unknown1e |= DrResMdoPos::FLAG_UNKNOWN_11;
              }
            }
            instanceCount++;
            if (pos->unknown1e & DrResMdoPos::FLAG_UNKNOWN_10) {
              isFlag = true;
            }
          }
          unknown906(info, type, instanceCount);
        }
      } else {
        for (int type = 0; type < 3; type++) {
          DrResMdoPos *pos = unknown160[type][i];
          if (pos == nullptr) {
            continue;
          }
          for (; pos != nullptr; pos = pos->m_drResMdoPos) {
            matrix.unknown009(pos->m_mdsPosKeepData->unknown00, unknown1c0->unknown40);
            if (pos->unknown21 == 0xff) {
              grlib::ShdInstancePosMatrix3x4Set(front, matrix, 1.0f);
              front += 13;
              pos->unknown1e &= ~DrResMdoPos::FLAG_UNKNOWN_11;
            } else {
              unknown913(info, pos, matrix, back);
            }
            if (pos->unknown1e & DrResMdoPos::FLAG_UNKNOWN_10) {
              isFlag = true;
            }
            instanceCount++;
          }
          unknown906(info, type, instanceCount);
        }
      }
      if (instanceCount != info->unknown02 || info->unknown04 != 0) {
        unknown152 += instanceCount - info->unknown02;
      }
    }
    info->unknown00 = instanceCount;
    if (isFlag) {
      info->unknown08 |= 1;
    }
    unknown14c++;
    base += instanceCount * 13;
    if (top->unknown08 & 0x20) {
      info->unknown0a = etcUniform->unknown08;
      u32 matFloats = instanceCount << 4;
      f32 *oldFront = static_cast<f32 *>(etcUniform->createUniformBuff(instanceCount << 6));
      f32 *oldBack = oldFront + matFloats;
      if (top->unknown08 & 8) {
        f32 range = top->unknown30 * 1.3f;
        const MdsPosKeepData *keep;
        for (int type = 0; type < 3; type++) {
          for (DrResMdoPos *pos = unknown160[type][i]; pos != nullptr;) {
            keep = pos->m_mdsPosKeepData;
            matrix.unknown009(keep->unknown00, unknown1c0->unknown40);
            if (keep->unknown002(unknown1c0->unknown400, range)) {
              oldBack -= 16;
              arg.m_drResMdoInstAnmObj->getUniformOldMat(oldBack, pos, unknown1c0->unknown280);
              pos = pos->m_drResMdoPos;
              continue;
            }
            if (pos->unknown21 != 0xff) {
              oldBack -= 16;
              arg.m_drResMdoInstAnmObj->getUniformOldMat(oldBack, pos, unknown1c0->unknown280);
            } else {
              arg.m_drResMdoInstAnmObj->getUniformOldMat(oldFront, pos, unknown1c0->unknown280);
              oldFront += 16;
            }
            pos = pos->m_drResMdoPos;
          }
        }
      } else {
        for (int type = 0; type < 3; type++) {
          for (DrResMdoPos *pos = unknown160[type][i]; pos != nullptr; pos = pos->m_drResMdoPos) {
            if (pos->unknown21 == 0xff) {
              arg.m_drResMdoInstAnmObj->getUniformOldMat(oldFront, pos, unknown1c0->unknown280);
              oldFront += 16;
            } else {
              oldBack -= 16;
              arg.m_drResMdoInstAnmObj->getUniformOldMat(oldBack, pos, unknown1c0->unknown280);
            }
          }
        }
      }
    }
    if (top->unknown28 != 0) {
      if (unknown1b0 == nullptr) {
        unknown1b0 = info;
      } else {
        unknown1b8->unknown18 = info;
      }
      info->unknown18 = nullptr;
      unknown1b8 = info;
      info->unknown10 = arg.m_drMdoCtlSeamInstMap->createInstanceOccBuff(top, info->unknown00, unknown160[1][i], unknown160[2][i]);
    }
  }
  if (base != 0) {
    arg.unknown48->unknown08 += base * 4;
  }
}

} // namespace ml
