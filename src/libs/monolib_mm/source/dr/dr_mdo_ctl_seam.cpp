#include "dr/dr_mdo_ctl_seam.h"

#include <string.h>

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"
#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_clip_obj.h"
#include "dr/dr_calc_cp_plane_obj.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_env_coli_man.h"
#include "dr/dr_env_coli_obj.h"
#include "dr/dr_environment_man.h"
#include "dr/dr_environment_obj.h"
#include "dr/dr_global_ibl_man.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_base.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_ctl.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_res_etc_tex_list.h"
#include "dr/dr_res_mdo_inst_mdl_info.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_pos_add_list.h"
#include "dr/dr_res_mdo_seam_coli.h"
#include "dr/dr_res_mdo_seam_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "dr/dr_res_mdo_sort.h"
#include "dr/dr_shd_uniform_block_man.h"
#include "grlib/cglib_uniform_array.h"
#include "ml/dev_graph.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/mem_manager.h"
// Unit evidence (game 1.0.0): the game builds these files in one unit with this one (0x71007f0b0c, the DrMdoCtl constructor, to 0x7100836bb4),
// in the order of their last functions: dr_mdo_ctl through dr_mdo_ctl_dammy (to 0x7100818588), then this file's own functions (0x710081858c to
// 0x710081c050), then dr_mdo_ctl_seam_all through dr_mdo_zsort (from 0x710081c084, below). dr_mdo_morphing.cpp and dr_mdo_shd_set.cpp (0x7100831910
// to 0x71008362e8) lie inside that range after the sampler manager but are hosts of their own here; not examined. DrMdoMat::s_pCallFstMatVal is
// read through the GOT by DrMdoCtlNom::updateNom and also by DrMdoMat::updateMatFstCallBack, which is defined with the table: every global of
// default visibility goes through the GOT in the game, so the access says nothing about which unit holds the definition (only the hidden
// mm::Cube::m_fHalfLength is read directly). DrMdoMat::updateMatFstCallBack (0x71008078c0) sits right after updateNom (0x7100806a80): first
// reference places it, so dr_mdo_mat.cpp belongs to updateNom's unit.
// clang-format off
#include "dr_mdo_ctl.cpp"
#include "dr_mdo_ctl_cld_mdl.cpp"
#include "dr_mdo_ctl_mpf.cpp"
#include "dr_mdo_ctl_mpf_auto.cpp"
#include "dr_mdo_ctl_mpf_inst.cpp"
#include "dr_mdo_ctl_mpf_work.cpp"
#include "dr_mdo_ctl_nom.cpp"
#include "dr_mdo_ctl_pos.cpp"
#include "dr_mdo_ctl_dammy.cpp"
#include "dr/dr_mdo_mpf_man.h"
#include "grlib/cglib_tri_uniform_block.h"
#include "grlib/shd_util.h"
#include "dr/dr_calc_clip_man.h"
#include "ml/ml_mem.h"
#include "mm_math/mm_col3.h"
#include "mtl/alloc_handle.h"
// clang-format on

namespace ml {

DrMdoCtlSeam::DrMdoCtlSeam(int viewNum)
    : DrMdlObj(viewNum), unknown3e0(nullptr), m_drResMdoSortSeamAll(nullptr), m_drResMdoSortSeamEnvMap(nullptr), m_drEnvironmentObj(nullptr), m_drEnvColiObj(nullptr), m_drCalcClipObj(nullptr),
      m_drCalcClipMan(nullptr), m_drCalcCpPlaneObj(nullptr), m_drResMdoPosAddList(nullptr), m_drResMdoInstMdlInfo(nullptr), m_drResEtcTexList(nullptr), unknown6d8(nullptr), unknownb30(nullptr),
      unknownb40(nullptr), unknownc00(0), unknownc02(0), unknownc04(0), unknownc06(0), unknownc08(0), unknownc0a(0), unknownc0c(0), unknownc0e(0), unknownc10(0), unknownc12(0), unknownc14(0),
      unknownc16(0), unknownc18(0), unknownc1a(0), unknownc1c(0), unknownc1e(0), unknownc20(0), unknownc22(0), unknownc24(0), unknownc26(0), unknownc28(0), unknownc2e(0), unknownc2f(0), unknownc30(0),
      unknownc34(0), unknownc38(0), unknownc3c(0), unknownc40(0), unknownc44(0), unknownc48(0), unknownc4c(0), unknownc50(0), unknownc54(0), unknownc58(0), unknownc5c(0), unknownc60(0), unknownc64(0),
      unknownc68(0), unknownc6c(0), unknownc70(0), unknownc74(0), unknownc78(0), unknownc7c(0), unknownc80(0), unknownc84(0), unknownc88(1), unknownc90(0), unknownc98(0), unknownca0(0), unknownca2(0),
      unknownca4(0), unknownca6(0), unknowncc8(false), unknown14b0(0), unknown14c0(0), unknown14c8(0) {
  m_coliListMax[0] = 0;
  m_coliListMax[1] = 0;
  unknowncac = 0;
  for (int i = 0; i < 4; i++) {
    unknowncae[i] = -1;
    unknowncb8[i] = 0;
  }
  unknown1c = unknown037_3;
  unknown420.clear();
  unknown528.clear();
}

// Inferred helper: address inside the seam work memory; original name unknown.
template <typename T> inline T *unknown763(void *work, int offset) { return static_cast<T *>(static_cast<void *>(static_cast<u8 *>(work) + offset)); }

// Inferred helper: unknown763 with an unsigned offset, for the read bit tables; original name unknown. They differ only by the offset type, and
// setupSeamMapHead needs both: with only one of them it keeps 1453 instructions, but 6 blocks differ with unknown763 alone and 31 with unknown758 alone.
template <typename T> inline T *unknown758(void *work, u32 offset) { return static_cast<T *>(static_cast<void *>(static_cast<u8 *>(work) + offset)); }

// Inferred role: etc position list header of the seam resource; original type name unknown.
struct unknown764 {
  s32 unknown00; // Inferred role: entry count; original member name unknown.
  s32 unknown04; // Inferred role: offset of the entries from this header; original member name unknown.
  s32 unknown08; // Inferred role: entry form, 0 for 0x24 byte entries and 0x40 byte entries otherwise; original member name unknown.
};

// Inferred helper: number of 32 bit words of a bit table; original name unknown.
inline u32 unknown754(u32 count) { return count / 32 + (count % 32 != 0); }

// Inferred role: memory pool size table of the seam resource; original type name unknown.
struct unknown755 {
  u8 _00[0x08];
  u32 unknown08; // Inferred role: first size; original member name unknown.
  u32 unknown0c; // Inferred role: second size; original member name unknown.
};

// Inferred helper: byte size of a bit table; original name unknown.
static inline int unknown762(u32 num) { return unknown754(num) * 4; }

// Inferred helper: a cleared bit table of the seam work memory; original name unknown.
static inline u32 unknown759(u32 *&bits, u32 &size, u32 *work, u32 num) {
  bits = work;
  size = unknown762(num);
  memset(bits, 0, size);
  return size;
}

// Inferred helper: a cleared use flag table of the seam work memory; original name unknown.
static inline int unknown760(u16 *&flags, u32 &count, u16 *work, u32 num) {
  flags = work;
  count = num;
  int size = DrMdoCtlSeam::calcSemaAlignment(num * 2, 4);
  if (num != 0) {
    memset(flags, 0, num * sizeof(u16));
  }
  return size;
}

// Inferred helper: the two parts of the memory pool size wanted for a table size, before the limit; original name unknown.
static inline void unknown757(u32 &head, u32 &tail, u32 size) {
  head = size < 0x1e000000 ? size : 0x1e000000;
  tail = size * 2 < 0x1000000 ? size * 2 : 0x1000000;
}

void DrMdoCtlSeam::setupSeamMapHead(const void *data, const char *path) {
  const u8 *resource = static_cast<const u8 *>(data);
  unknown1a8 = static_cast<const unknown061 *>(data);
  u32 textureNum = unknown1a8->m_seamTextureMax > 0x600 ? 0x600 : unknown1a8->m_seamTextureMax;
  u32 vertexNum = unknown1a8->m_seamVertexMax > 0x200 ? 0x200 : unknown1a8->m_seamVertexMax;
  u32 texListNum = unknown1a8->unknown90 > 0x60 ? 0x60 : unknown1a8->unknown90;
  u32 coliNum = unknown1a8->m_seamColiMax > 2 ? 2 : unknown1a8->m_seamColiMax;
  u32 baseNum = unknown1a8->m_seamBaseMdlMax > 5u ? 5u : unknown1a8->m_seamBaseMdlMax;
  u32 lowNum = unknown1a8->unknownb8 > 8u ? 8u : unknown1a8->unknownb8;
  u32 instNum = unknown1a8->m_seamInstMdlMax > 0x1a ? 0x1a : unknown1a8->m_seamInstMdlMax;
  u32 mpfNum = unknown1a8->m_seamMpfMdlMax > 3 ? 3 : unknown1a8->m_seamMpfMdlMax;
  u32 lightNum = unknown1a8->unknown88 > 8u ? 8u : unknown1a8->unknown88;
  u32 textureCount = textureNum > 1 ? textureNum : 1;
  u32 vertexCount = vertexNum > 1 ? vertexNum : 1;
  u32 texListCount = texListNum > 1 ? texListNum : 1;
  u32 coliCount = coliNum > 1 ? coliNum : 1;
  u32 baseCount = baseNum > 1 ? baseNum : 1;
  u32 lowCount = lowNum > 1 ? lowNum : 1;
  u32 instCount = instNum > 1 ? instNum : 1;
  u32 mpfCount = mpfNum > 1 ? mpfNum : 1;
  u32 lightCount = lightNum > 1 ? lightNum : 1;
  int objNum = textureCount + vertexCount + texListCount + coliCount + baseCount + lowCount + instCount + mpfCount + lightCount + 0x301;
  u32 poolSize;
  if (unknown1a8->unknown38 == 0) {
    poolSize = 0x1e000000;
  } else {
    const unknown755 *table = reinterpret_cast<const unknown755 *>(resource + unknown1a8->unknown38);
    u32 first = table->unknown08;
    u32 second = table->unknown0c;
    u32 head;
    u32 tail;
    if (first > second) {
      unknown757(head, tail, first);
    } else {
      unknown757(head, tail, second);
    }
    u32 size = head + tail;
    poolSize = size > 0x1e000000 ? 0x1e000000 : size;
  }
  poolSize += -poolSize & 0xfff;
  unknownb40 = mtl::MemManager::allocate(MlMem::getProductMem(), poolSize, 0x1000, false, "no name", 0);
  DevGraph::setMemPoolBuffer(unknownb40, poolSize);
  u32 texListOffset = textureCount * sizeof(DrResMdoSeamTexture);
  u32 vertexOffset = texListOffset + texListCount * sizeof(DrResMdoSeamTexList);
  u32 coliOffset = vertexOffset + vertexCount * sizeof(DrResMdoSeamVertex);
  u32 baseOffset = coliOffset + coliCount * sizeof(DrResMdoSeamColi);
  u32 lowOffset = baseOffset + baseCount * sizeof(DrResMdoSeamWrkBase);
  u32 instOffset = lowOffset + lowCount * sizeof(DrResMdoSeamWrkLow);
  u32 mpfOffset = instOffset + instCount * sizeof(DrResMdoSeamWrkInst);
  u32 envOffset = mpfOffset + mpfCount * sizeof(DrResMdoSeamWrkMpf);
  u32 lightOffset = envOffset + sizeof(DrResMdoSeamWrkEnv);
  u32 sortOffset = lightOffset + lightCount * sizeof(DrResMdoSeamWrkLight);
  size_t coliListSize = coliCount * sizeof(void *);
  int workSize = DrResMdoPosAddList::createBuffSize();
  u32 addListOffset = sortOffset + 0x50;
  workSize += sortOffset;
  workSize += 0x50;
  if (unknown1a8->unknownb0 != 0) {
    workSize += (16 - workSize % 16) % 16;
    workSize += DrResMdoInstAnmObj::getWorkSize(resource + unknown1a8->unknownb0);
  }
  if (unknown1a8->unknown40 != 0) {
    workSize += reinterpret_cast<const unknown764 *>(resource + unknown1a8->unknown40)->unknown00 * sizeof(unknown059);
  }
  if (unknown1a8->unknown7c != 0) {
    workSize += DrResMdoInstMdlInfo::calcWorkSize(resource + unknown1a8->unknown7c);
  }
  workSize += unknown762(unknown1a8->m_seamBaseMdlMax) + unknown762(unknown1a8->m_seamBaseMdlMax) + unknown762(unknown1a8->unknownb8) + unknown762(unknown1a8->m_seamInstMdlMax) +
              unknown762(unknown1a8->m_seamMpfMdlMax) + unknown762(unknown1a8->unknown30) + unknown762(unknown1a8->m_seamColiMax) + unknown762(unknown1a8->unknown88) +
              calcSemaAlignment(unknown1a8->m_seamVertexMax * 2, 4) + calcSemaAlignment(unknown1a8->m_seamTextureMax * 2, 4) + calcSemaAlignment(unknown1a8->unknown90 * 2, 4);
  if (unknown1a8->unknownc0 & 1) {
    workSize += 0xc0;
  }
  workSize += coliCount * 0x10;
  workSize += (32 - workSize % 32) % 32;
  unknown660.unknown00 = 0;
  unknown660.unknown00 = (unknown1a8->m_seamVertexMax / 32) * 4 + 4;
  unknown660.unknown00 += (unknown1a8->m_seamTextureMax / 32) * 4 + 4;
  unknown660.unknown00 += (unknown1a8->unknowncc / 32) * 4 + 4;
  unknown660.unknown00 += (unknown1a8->m_seamEtcPosDataMax / 32) * 4 + 4;
  unknown660.unknown00 += (unknown1a8->unknownc4 / 32) * 4 + 4;
  unknown660.unknown00 += (unknown1a8->m_seamMpfPosDataMax / 32) * 4 + 4;
  unknown660.unknown00 += -unknown660.unknown00 & 0x1f;
  workSize += unknown660.unknown00 + 0x28;
  unknownb48 = mtl::MemManager::allocate(m_drMan->unknown14, workSize, 0x10, false, "no name", 0);
  unknown1b0.unknown006(static_cast<DrResMdoSeamTexture *>(unknownb48), textureCount);
  unknown1e8.unknown006(unknown763<DrResMdoSeamTexList>(unknownb48, texListOffset), texListCount);
  unknown220.unknown006(unknown763<DrResMdoSeamVertex>(unknownb48, vertexOffset), vertexCount);
  unknown258.unknown006(unknown763<DrResMdoSeamColi>(unknownb48, coliOffset), coliCount);
  unknown290.unknown007(unknown763<DrResMdoSeamWrkBase>(unknownb48, baseOffset), baseCount);
  unknown2c8.unknown007(unknown763<DrResMdoSeamWrkLow>(unknownb48, lowOffset), lowCount);
  unknown300.unknown007(unknown763<DrResMdoSeamWrkInst>(unknownb48, instOffset), instCount);
  unknown338.unknown007(unknown763<DrResMdoSeamWrkMpf>(unknownb48, mpfOffset), mpfCount);
  unknown370.unknown007(unknown763<DrResMdoSeamWrkEnv>(unknownb48, envOffset), 1);
  unknown3a8.unknown007(unknown763<DrResMdoSeamWrkLight>(unknownb48, lightOffset), lightCount);
  m_drResMdoSortSeamAll = unknown763<DrResMdoSortSeamAll>(unknownb48, sortOffset);
  new (m_drResMdoSortSeamAll) DrResMdoSortSeamAll(this);
  u32 envMapOffset = sortOffset + 0x20;
  m_drResMdoSortSeamEnvMap = unknown763<DrResMdoSortSeamEnvMap>(unknownb48, envMapOffset);
  new (m_drResMdoSortSeamEnvMap) DrResMdoSortSeamEnvMap(this);
  u32 posAddListOffset = sortOffset + 0x40;
  m_drResMdoPosAddList = unknown763<DrResMdoPosAddList>(unknownb48, posAddListOffset);
  int offset = addListOffset + m_drResMdoPosAddList->setupBuff(unknown763<u8>(unknownb48, addListOffset));
  if (unknown1a8->unknownb0 != 0) {
    offset += (16 - offset % 16) % 16;
    offset += m_drResMdoInstAnmObj.setup(unknown763<u8>(unknownb48, offset), resource + unknown1a8->unknownb0);
  }
  if (unknown1a8->unknown40 != 0) {
    const unknown764 *table = reinterpret_cast<const unknown764 *>(resource + unknown1a8->unknown40);
    unknown6c8.m_obj = unknown763<unknown059>(unknownb48, offset);
    unknown6c8.unknown08 = table->unknown00;
    const u8 *entry = reinterpret_cast<const u8 *>(table) + table->unknown04;
    // Two loops as in the game: one loop with the stride in a local gives 1434 instructions against 1453.
    if (table->unknown08 == 0) {
      for (int i = 0; i < unknown6c8.unknown08; i++) {
        unknown059 &obj = unknown6c8.m_obj[i];
        obj.unknown00 = reinterpret_cast<const unknown058 *>(entry);
        obj.unknown08 = true;
        entry += 0x24;
      }
    } else {
      for (int i = 0; i < unknown6c8.unknown08; i++) {
        unknown059 &obj = unknown6c8.m_obj[i];
        obj.unknown00 = reinterpret_cast<const unknown058 *>(entry);
        obj.unknown08 = false;
        entry += 0x40;
      }
    }
    offset += unknown6c8.unknown08 * sizeof(unknown059);
  }
  if (unknown1a8->unknown7c != 0) {
    offset += DrResMdoInstMdlInfo::create(unknown763<u8>(unknownb48, offset), m_drResMdoInstMdlInfo, resource + unknown1a8->unknown7c, path);
  }
  offset += unknown759(unknownb50, unknownb58, unknown763<u32>(unknownb48, offset), unknown1a8->m_seamBaseMdlMax);
  offset += unknown759(m_drResBitTbl.unknown00, m_drResBitTbl.unknown08, unknown763<u32>(unknownb48, offset), unknown1a8->m_seamBaseMdlMax);
  offset += unknown759(unknownb70, unknownb78, unknown763<u32>(unknownb48, offset), unknown1a8->unknownb8);
  offset += unknown759(unknownb80, unknownb88, unknown763<u32>(unknownb48, offset), unknown1a8->m_seamInstMdlMax);
  offset += unknown759(unknownb90, unknownb98, unknown763<u32>(unknownb48, offset), unknown1a8->m_seamMpfMdlMax);
  offset += unknown759(unknownba0, unknownba8, unknown763<u32>(unknownb48, offset), unknown1a8->unknown30);
  offset += unknown759(unknownbb0, unknownbb8, unknown763<u32>(unknownb48, offset), unknown1a8->m_seamColiMax);
  offset += unknown759(unknownbc0, unknownbc8, unknown763<u32>(unknownb48, offset), unknown1a8->unknown88);
  offset += unknown760(unknownbd0, unknownbd8, unknown763<u16>(unknownb48, offset), unknown1a8->m_seamVertexMax);
  offset += unknown760(unknownbe0, unknownbe8, unknown763<u16>(unknownb48, offset), unknown1a8->m_seamTextureMax);
  offset += unknown760(unknownbf0, unknownbf8, unknown763<u16>(unknownb48, offset), unknown1a8->unknown90);
  if (unknown1a8->unknownc0 & 1) {
    m_avatarMapColor = unknown763<mm::Col3>(unknownb48, offset);
    offset += 0xc0;
    for (int i = 0; i < 16; i++) {
      m_avatarMapColor[i] = mm::Col3(0.5f, 0.5f, 0.5f);
    }
  }
  // The local is needed: with unknownb48 read at each use, one row differs (1453 instructions, the operand order of the first table offset sum).
  u8 *work = static_cast<u8 *>(unknownb48);
  m_coliListTbl[0] = unknown763<void>(work, offset);
  offset += static_cast<int>(coliListSize);
  m_coliListTbl[1] = unknown763<void>(work, offset);
  offset += coliListSize;
  offset += (32 - offset % 32) % 32;
  u32 tableOffset = offset;
  unknown660.unknown08 = unknown758<u32>(work, tableOffset);
  tableOffset += (unknown1a8->m_seamVertexMax / 32) * 4 + 4;
  unknown660.unknown10 = unknown758<u32>(work, tableOffset);
  tableOffset += (unknown1a8->m_seamTextureMax / 32) * 4 + 4;
  unknown660.unknown18 = unknown758<u32>(work, tableOffset);
  tableOffset += (unknown1a8->unknowncc / 32) * 4 + 4;
  unknown660.unknown20 = unknown758<u32>(work, tableOffset);
  tableOffset += (unknown1a8->m_seamEtcPosDataMax / 32) * 4 + 4;
  unknown660.unknown28 = unknown758<u32>(work, tableOffset);
  tableOffset += (unknown1a8->unknownc4 / 32) * 4 + 4;
  unknown660.unknown30 = unknown758<u32>(work, tableOffset);
  unknownb28 = unknown763<grlib::CGLibTriUniformArray>(work, unknown660.unknown00 + offset);
  DrShdUniformBlockMan::createUniformMdlObj(unknownb28, 1);
  m_drResMdoSeamMemMan.setupMem(objNum & 0xffff, static_cast<u8 *>(unknownb40), poolSize, 0x200000, 0xa00000);
  if (unknown1a8->unknowne4 != 0) {
    unknown6d8 = reinterpret_cast<const unknown097 *>(resource + unknown1a8->unknowne4);
  }
  m_drCalcClipMan = m_drMan->unknowna0[unknown1a]->m_drCalcClipMan;
  if (unknown1a8->unknownf0 != 0) {
    m_drCalcCpPlaneObj = m_drCalcClipMan->createCpPlaneObj(resource + unknown1a8->unknownf0);
  }
  unknown1550 = path;
  if ((unknown1a8->unknownc0 & 2) != 0) {
    int slash = unknown1550.unknown004('/');
    if (slash == -1) {
      int backslash = unknown1550.unknown004('\\');
      if (backslash != -1) {
        unknown1550.erase(backslash, -1);
      }
    } else {
      unknown1550.erase(slash, -1);
    }
    unknown1550 += "/";
    unknown1550 += reinterpret_cast<const char *>(resource + (unknown1a8->unknown60 + unknown1a8->unknown3c));
  } else {
    int dot = unknown1550.unknown004('.');
    if (dot != -1) {
      unknown1550.erase(dot, -1);
    }
  }
  unknown1550 += ".wismda";
  m_drResMdoSeamRead.setup(unknown1a == 0);
}

void *DrMdoCtlSeam::getColiListTbl() { return m_coliListTbl[DrMan::s_nDblIdx]; }

// The game zero-extends the index (umaddl x0, w1, #0x48, x8 at 0x710081c018) although the symbol takes an int (P1, typed local for a zero-extending access).
DrResMdoSeamColi *DrMdoCtlSeam::getColiRes(int index) {
  u32 coliIndex = index;
  return &unknown258.unknown20[coliIndex];
}

u32 DrMdoCtlSeam::getColiListMax() { return m_coliListMax[DrMan::s_nDblIdx]; }

u32 DrMdoCtlSeam::isRead(int index) const {
  if (((unknownc7c >> 28) & 1) == 0) {
    return m_drResMdoSeamRead.unknown4a & (1 << index);
  }
  return 0;
}

void DrMdoCtlSeam::setErrCode(int code, int param) { unknown004(code, param); }

void DrMdoCtlSeam::releaseFreeSeamTexture(DrResMdoSeamTexture *texture, bool isAll) {
  if (isAll) {
    texture->release();
    unknown1b0.unknown002(texture);
  } else {
    DrResMdoSeamMemObj *mem = texture->unknown88;
    DrResMdoSeamMemObj *heightMem = texture->unknown90;
    unknownbe0[texture->unknown9e] = 0;
    texture->release();
    texture->unknown88 = nullptr;
    unknown1b0.unknown002(texture);
    if (mem != nullptr) {
      m_drResMdoSeamMemMan.releaseFreeObj(mem);
    }
    if (heightMem != nullptr) {
      m_drResMdoSeamMemMan.releaseFreeObj(heightMem);
    }
  }
}

int DrMdoCtlSeam::calcSemaAlignment(u32 size, u32 alignment) { return unknown005(size, alignment); }

void DrMdoCtlSeam::releaseFreeSeamMemObj(DrResMdoSeamMemObj *mem) { m_drResMdoSeamMemMan.releaseFreeObj(mem); }

void DrMdoCtlSeam::releaseFreeSeamTexList(DrResMdoSeamTexList *texList, bool isAll) {
  if (isAll) {
    texList->release();
    unknown1e8.unknown002(texList);
  } else {
    DrResMdoSeamMemObj *mem = texList->m_drResMdoSeamMemObj;
    unknownbf0[texList->unknown3c] = 0;
    texList->release();
    texList->m_drResMdoSeamMemObj = nullptr;
    unknown1e8.unknown002(texList);
    if (mem != nullptr) {
      m_drResMdoSeamMemMan.releaseFreeObj(mem);
    }
  }
}

void DrMdoCtlSeam::releaseSeam() {
  resourceRelease();
  m_drResMdoInstAnmObj.release();
  if (m_drResMdoInstMdlInfo != nullptr) {
    DrResMdoInstMdlInfo::release(m_drResMdoInstMdlInfo);
  }
  if (m_drResMdoPosAddList != nullptr) {
    m_drResMdoPosAddList->release();
    m_drResMdoPosAddList = nullptr;
  }
  if (m_drResMdoSortSeamAll != nullptr) {
    m_drResMdoSortSeamAll->~DrResMdoSortSeamAll();
  }
  if (m_drResMdoSortSeamEnvMap != nullptr) {
    m_drResMdoSortSeamEnvMap->~DrResMdoSortSeamEnvMap();
  }
  m_drResMdoSortSeamAll = nullptr;
  m_drResMdoSortSeamEnvMap = nullptr;
  unknown1b0.unknown003();
  unknown1e8.unknown003();
  unknown220.unknown003();
  unknown258.unknown003();
  unknown290.unknown003();
  unknown2c8.unknown003();
  unknown300.unknown003();
  unknown338.unknown003();
  unknown370.unknown003();
  unknown3a8.unknown003();
  m_drResMdoSeamMemMan.releaseMem();
  if (unknownb28 != nullptr) {
    unknownb28->unknown001();
    unknownb28 = nullptr;
  }
  DevGraph::releaseMemPoolBuffer(unknownb40);
  if (unknownb48 != nullptr) {
    mtl::MemManager::deallocate(unknownb48, 0, false);
    unknownb48 = nullptr;
  }
  if (unknownb40 != nullptr) {
    mtl::MemManager::deallocate(unknownb40, 0, false);
    unknownb40 = nullptr;
  }
  m_drResMdoSeamRead.release();
  m_drMan->m_drMdlMan->delMpfObj();
  if (m_drMan->unknown1e00 != nullptr) {
    m_drMan->unknown1e00->_64 = 1.0f;
  }
}

void DrMdoCtlSeam::resourceRelease() {
  if (m_drResMdoInstMdlInfo != nullptr) {
    m_drResMdoInstMdlInfo->releaseCall();
  }
  if (unknownb30 != nullptr) {
    unknownb30->release();
    unknownb30 = nullptr;
  }
  if (m_drEnvironmentObj != nullptr) {
    m_drEnvironmentObj->release();
    m_drEnvironmentObj = nullptr;
  }
  if (m_drEnvColiObj != nullptr) {
    m_drEnvColiObj->release();
    m_drEnvColiObj = nullptr;
  }
  if (m_drCalcClipObj != nullptr) {
    m_drCalcClipObj->release();
    m_drCalcClipObj = nullptr;
  }
  if (m_drResEtcTexList != nullptr) {
    m_drResEtcTexList->release();
    m_drResEtcTexList = nullptr;
  }
  if (m_drCalcCpPlaneObj != nullptr) {
    m_drCalcCpPlaneObj->release();
    m_drCalcCpPlaneObj = nullptr;
  }
  DrGlobalIBLMan *globalIBLMan = m_drMan->unknown160[unknown1a];
  for (DrGlobalIBLPack *pack : unknown420) {
    globalIBLMan->releaseObj(pack);
  }
  unknown420.clear();
  for (DrEnvironmentObj *environment : unknown528) {
    if (environment != nullptr) {
      environment->release();
    }
  }
  unknown528.clear();
}

bool DrMdoCtlSeam::calcBegin() {
  unknownc7c &= ~0x29441d;
  unknownf8 = 0;
  unknown168 = 0;
  unknownc84 = 0;
  u32 deleteCall = 0x40000000 << DrMan::s_nDblIdx;
  if (deleteCall & unknownc7c) {
    unknownc7c &= ~deleteCall;
    unknownc7c |= 0x10000000;
  }
  bool isCalc = false;
  bool isDisp = false;
  if (((unknownc7c >> 18) & 1) == 0) {
    if (++unknownc18 > 3) {
      unknownc7c |= 0x40000;
    }
  } else if (((unknownc7c >> 28) & 1) == 0) {
    isCalc = true;
    isDisp = true;
  } else {
    isCalc = true;
    unknownc16++;
    if (!m_drResMdoSeamRead.isRead()) {
      m_drResMdoSeamRead.release();
      if (unknownc16 > 3) {
        m_disp |= unknown038_3 | unknown038_3 << 1;
      }
    }
    unknownc7c |= 0x80000;
    if (((unknownc7c >> 12) & 1) == 0) {
      unknownc7c |= 0x1000;
      if (unknown1a == 0) {
        m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->delShadowCacheUpdate();
      }
    }
    if (unknownc16 > 1) {
      unknownc7c |= 0x20000000;
      if (unknownc16 != 2) {
        unknowncc8 = true;
      }
    }
  }
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  if (m_drResMdoInstMdlInfo != nullptr) {
    DrResMdlInstMdlArg arg;
    arg.unknown00 = &viewWork->unknown400;
    arg.unknown10 = isDisp;
    arg.unknown14 = unknown1a;
    arg.unknown18 = m_frameSpd;
    arg.unknown08 = m_drResMdoSeamParmRead.unknown40 == 0 ? nullptr : m_drResMdoSeamParmRead.unknown10;
    m_drResMdoInstMdlInfo->update(arg);
  }
  if (unknownb30 != nullptr) {
    unknownb30->setCallDisp(isDisp);
  }
  if (unknown1a == 0 && ((unknownc7c >> 28) & 1) == 0) {
    f32 first = 1141.0f;
    f32 second = -761.0f;
    f32 third = 0.0f;
    if (unknown1a8->unknown80 != 0) {
      const unknown751 *table = reinterpret_cast<const unknown751 *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown80);
      const unknown750 *area = reinterpret_cast<const unknown750 *>(reinterpret_cast<const u8 *>(table) + table->unknown04);
      for (int i = 0; i < table->unknown00; i++, area++) {
        if (viewWork->unknown400.x > area->unknown08[0] || viewWork->unknown400.y > area->unknown08[1] || viewWork->unknown400.z > area->unknown08[2] || viewWork->unknown400.x < area->unknown14[0] ||
            viewWork->unknown400.y < area->unknown14[1] || viewWork->unknown400.z < area->unknown14[2]) {
          continue;
        }
        first = area->unknown00;
        second = area->unknown04;
        third = area->unknown20;
        break;
      }
    }
    DrMan *drMan = m_drMan;
    if (!drMan->unknown1d8e) {
      DrPixlPostParm *postParm = drMan->unknown120[drMan->unknown1c98];
      postParm->unknown10d4 = first;
      postParm->unknown10d8 = second;
      postParm->unknown10dc = third;
    }
  }
  return isCalc;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: tells whether the seam resource is read piece by piece (open mode, first view). Used by DrMdoCtlSeam::calcFastUpdate
// (0x710081a6e0). Tried without it: the two flags as `int`, `bool` or `u32` locals combined at the call in either order (one row, the operands of
// the `and`), and helpers of the view number alone (the same row).
static bool isReadEachView(const DrMan *drMan, int viewNum) { return (drMan->m_seamMapOpenMode != 0) & (viewNum == 0); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: creates the environment collision object of the seam resource. Used by DrMdoCtlSeam::calcFastUpdate (0x710081a6e0). Tried
// without it: the call written out in the branch (560 instructions against 563).
static void createEnvColiObj(DrMdoCtlSeam *seam, const void *data) { seam->m_drEnvColiObj = seam->m_drMan->unknown100[seam->unknown1a]->m_drEnvColiMan->createObj(data); }

void DrMdoCtlSeam::calcFastUpdate() {
  bool isReadEach = isReadEachView(m_drMan, unknown1a);
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  unknownc54 = 0;
  unknownc58 = 0;
  unknownc5c = 0;
  unknownc60 = 0;
  unknownc64 = 0;
  unknownc68 = 0;
  unknownc70 = 0;
  unknownc74 = 0;
  m_drResMdoPosAddList->begin();
  if (--unknownc26 < 0) {
    unknownc26 = 0;
  }
  m_drResMdoSeamParmRead.begin(&unknown660);
  m_drResMdoSeamParmRead.unknown50 = viewWork->unknown400;
  m_drResMdoSeamParmRead.unknown60 = m_drMan->m_gblIdx;
  if (m_drMan->m_seamMapAddPosMode) {
    m_drResMdoSeamParmRead.addPos(m_drMan->unknown1c70);
  }
  if (viewWork->unknown9ac) {
    unknownc7c |= 0x40;
    unknownc28 = 0;
  }
  if (unknownc7c & 0x8000) {
    m_drResMdoSeamParmRead.unknown00 |= 4;
  }
  if (unknownc7c & 0x80) {
    if (++unknownc22 > 15) {
      unknownc22 = 0;
      unknownc7c &= ~0x80;
    }
  } else {
    unknownc22 = 0;
  }
  unknownc7c = !DrMan::get()->m_seamHeightTexSkip ? unknownc7c & ~0x20 : unknownc7c | 0x20;
  if (unknownc7c & 0x400000) {
    if (--unknownc2a < 0) {
      unknownc2a = 0;
      unknownc7c &= ~0x400000;
    } else {
      unknownc7c |= 0x20;
    }
  }
  if (unknownc7c & 0x40) {
    if (++unknownc28 > 30) {
      unknownc28 = 0;
      unknownc7c &= ~0x40;
    }
  } else {
    unknownc28 = 0;
  }
  if (unknownc7c & 0x100) {
    if (++unknownc24 > 15) {
      unknownc24 = 0;
      unknownc7c &= ~0x100;
    }
  } else {
    unknownc24 = 0;
  }
  if (!(unknownc7c & 0x10000000)) {
    m_drResMdoSeamRead.update(unknown1550.c_str(), isReadEach);
    grlib::CGLibTriUniformBlock &block = (*unknownb28)[0];
    f32 *buffer = static_cast<f32 *>(block.getBuff());
    mm::Mat44 matrix;
    matrix = m_matrix;
    matrix.unknown002(matrix, viewWork->unknown200);
    grlib::ShdMat44TransposeMat44(buffer, matrix);
    grlib::ShdMat44TransposeMat34(buffer + 0x10, m_matrix);
    matrix = m_matrix;
    matrix.unknown002(matrix, viewWork->unknown40);
    grlib::ShdMat44TransposeMat34(buffer + 0x1c, matrix);
    block.updateData();
    unknowncc8 = false;
    if (unknownc7c & 0x1000) {
      unknownc7c &= ~0x1000;
      if (unknown1a == 0) {
        m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->addShadowCacheUpdate(false);
      }
    }
    if (unknown1a8->unknownd4 != 0) {
      if (unknown1a8->unknownc0 & 2) {
        if (m_drEnvColiObj == nullptr) {
          createEnvColiObj(this, reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknownd4);
        }
      } else if (m_drEnvColiObj == nullptr) {
        const unknown753 *table = reinterpret_cast<const unknown753 *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknownd4);
        if (table->unknown08 > 0) {
          const u32 *entry = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(table) + table->unknown0c);
          m_drEnvColiObj = m_drMan->unknown100[unknown1a]->m_drEnvColiMan->createObj(reinterpret_cast<const u8 *>(table) + entry[1]);
        }
      }
    }
    if (m_drMan->m_drMdlMan->m_drMdoMpfMan != nullptr) {
      m_drMan->m_drMdlMan->m_drMdoMpfMan->unknown3d24 = m_frameSpd;
    }
    if (m_drMan->unknown1e00 != nullptr) {
      m_drMan->unknown1e00->_64 = m_frameSpd;
    }
    const unknown752 *box = reinterpret_cast<const unknown752 *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknownd8);
    for (int i = 0; i < unknown1a8->unknowndc; i++, box++) {
      const mm::Vec3 &position = m_drResMdoSeamParmRead.unknown50;
      if (box->unknown00[0] < position.x || box->unknown0c[0] > position.x || box->unknown00[1] < position.y || box->unknown0c[1] > position.y || box->unknown00[2] < position.z ||
          box->unknown0c[2] > position.z) {
        continue;
      }
      unknownc7c |= 0x10;
      break;
    }
    m_drResMdoInstAnmObj.update();
  }
  bool isFull = m_drMan->m_screenDispOff || unknownc14 >= 60;
  m_drResMdoSeamMemMan.calcMemOptimization(unknownc78, isFull);
}

void DrMdoCtlSeam::calcEnd() {
  bool isRenderSafe = false;
  if (unknownc7c & 0x10000) {
    unknownc7c &= ~0x8000;
    unknownc12 = 0;
  } else if (++unknownc12 > 4) {
    unknownc12 = 4;
    unknownc7c |= 0x8000;
    isRenderSafe = true;
  } else {
    unknownc7c &= ~0x8000;
  }
  if (isRenderSafe) {
    unknownc7c &= ~0x20000;
    unknownc14 = 0;
  } else {
    unknownc14++;
    if (unknownc14 >= 900) {
      unknownc14 = 900;
      unknownc7c |= 0x20000;
    } else {
      unknownc7c &= ~0x20000;
    }
  }
  if (unknownc7c & 0x20000) {
    unknownc7c |= 0x8000;
    unknownc12 = 4;
  }
  if (unknownc7c & 0x200000) {
    unknownc7c |= 0x400000;
    unknownc2a = 30;
  }
  bool isReadSafe = false;
  if (unknownc7c & 0x400) {
    unknownc7c &= ~0x800;
    unknownc0e = 0;
  } else if (++unknownc0e > 4) {
    unknownc0e = 4;
    unknownc7c |= 0x800;
    isReadSafe = true;
  } else {
    unknownc7c &= ~0x800;
  }
  if (isReadSafe) {
    unknownc7c &= ~0x100000;
    unknownc10 = 0;
  } else {
    unknownc10++;
    if (unknownc10 >= 900) {
      unknownc10 = 900;
      unknownc7c |= 0x100000;
    } else {
      unknownc7c &= ~0x100000;
    }
  }
  if (unknownc7c & 0x100000) {
    unknownc7c |= 0x800;
    unknownc0e = 4;
  }
  if (unknownc7c & 0x800) {
    m_drMan->setSeamMapStmOk(false);
  } else {
    m_drMan->setSeamMapStmOk(true);
  }
}

void DrMdoCtlSeam::updateTexutreSeam() {
  if (unknowncc8) {
    DrResMdoSeamTexture::SEAMRES_HEIGHT_CNTMAX = 3;
    DrResMdoSeamTexture::SEAMRES_NOM_CNTMAX = 10;
    DrResMdoSeamTexList::setListCnt(10);
  } else {
    if (m_drResMdoSeamParmRead.unknown40 == 0) {
      DrResMdoSeamTexList::setListCnt(60);
      DrResMdoSeamTexture::SEAMRES_NOM_CNTMAX = 120;
    } else {
      DrResMdoSeamTexList::setListCnt(10);
      DrResMdoSeamTexture::SEAMRES_NOM_CNTMAX = 10;
    }
    if (unknownc7c & 0x20) {
      DrResMdoSeamTexture::SEAMRES_HEIGHT_CNTMAX = 3;
    } else {
      DrResMdoSeamTexture::SEAMRES_HEIGHT_CNTMAX = 60;
    }
  }
  DrResMdoSeamTexture *texture = unknown1b0.unknown10.unknown00;
  if (unknowncc8) {
    while (texture != nullptr) {
      DrResMdoSeamTexture *next = texture->unknown08;
      releaseFreeSeamTexture(texture, false);
      texture = next;
    }
    unknownc34 = 0;
  } else {
    while (texture != nullptr) {
      DrResMdoSeamTexture *next;
      if (texture->update()) {
        next = texture->unknown08;
        const MdsSeamOfsTexTblData *table = reinterpret_cast<const MdsSeamOfsTexTblData *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown5c);
        unknownc34 -= table[texture->unknown9e].unknown04;
        if (texture->unknowna3 == 1) {
          unknownc34 -= table[texture->unknown9e].unknown0c;
        }
        releaseFreeSeamTexture(texture, false);
      } else {
        if (texture->unknowna1) {
          const MdsSeamOfsTexTblData *table = reinterpret_cast<const MdsSeamOfsTexTblData *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown5c);
          const MdsSeamOfsTexTblData *data = &table[texture->unknown9e];
          if (texture->unknowna3 == 1) {
            texture->changeMemTexture(calcSemaAlignment(data->unknown0c, 0x1000), data->unknown04);
          } else {
            texture->changeMemTexture(data->unknown04);
          }
        } else if (texture->unknowna3 == 1 && texture->updateHeight()) {
          const MdsSeamOfsTexTblData *table = reinterpret_cast<const MdsSeamOfsTexTblData *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown5c);
          texture->unknowna3 = 0;
          const MdsSeamOfsTexTblData *data = &table[texture->unknown9e];
          u32 heightSize = data->unknown0c;
          int alignedSize = calcSemaAlignment(heightSize, 0x1000);
          unknownc34 -= heightSize;
          DrResMdoSeamMemObj *mem = texture->unknown88;
          texture->unknown88 = m_drResMdoSeamMemMan.createParentFreeObj(mem, alignedSize);
          texture->resetTexture(data->unknown04);
          m_drResMdoSeamMemMan.releaseFreeObj(mem);
        }
        next = texture->unknown08;
      }
      texture = next;
    }
  }
  DrResMdoSeamTexList *texList = unknown1e8.unknown10.unknown00;
  if (unknowncc8) {
    while (texList != nullptr) {
      DrResMdoSeamTexList *next = texList->unknown08;
      releaseFreeSeamTexList(texList, false);
      texList = next;
    }
    unknownc34 = 0;
  } else {
    while (texList != nullptr) {
      bool isEnd = texList->update(&m_drResMdoSeamParmRead);
      DrResMdoSeamTexList *next = texList->unknown08;
      if (isEnd) {
        const unknown136 *table = reinterpret_cast<const unknown136 *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown94);
        unknownc34 -= table[texList->unknown3c].unknown04;
        releaseFreeSeamTexList(texList, false);
      }
      texList = next;
    }
  }
}

void DrMdoCtlSeam::updateVertexSeam() {
  if (unknowncc8) {
    DrResMdoSeamVertex::SEAMRES_CNTMAX = 10;
    DrResMdoSeamVertex *vertex = unknown220.unknown10.unknown00;
    while (vertex != nullptr) {
      DrResMdoSeamVertex *next = vertex->unknown08;
      releaseFreeSeamVertex(vertex, false);
      vertex = next;
    }
    unknownc38 = 0;
  } else {
    if (m_drResMdoSeamParmRead.unknown40 == 0) {
      DrResMdoSeamVertex::SEAMRES_CNTMAX = 60;
    } else {
      DrResMdoSeamVertex::SEAMRES_CNTMAX = 10;
    }
    DrResMdoSeamVertex *vertex = unknown220.unknown10.unknown00;
    while (vertex != nullptr) {
      if (vertex->update()) {
        DrResMdoSeamVertex *next = vertex->unknown08;
        const unknown136 *table = reinterpret_cast<const unknown136 *>(reinterpret_cast<const u8 *>(unknown1a8) + unknown1a8->unknown54);
        unknownc38 -= table[vertex->unknown2c].unknown04;
        releaseFreeSeamVertex(vertex, false);
        vertex = next;
      } else {
        if (vertex->unknown2e != 0) {
          vertex->changeMemVertex();
        }
        vertex = vertex->unknown08;
      }
    }
  }
}

void DrMdoCtlSeam::releaseFreeSeamVertex(DrResMdoSeamVertex *vertex, bool isAll) {
  if (isAll) {
    vertex->release();
    unknown220.unknown002(vertex);
  } else {
    DrResMdoSeamMemObj *mem = vertex->m_drResMdoSeamMemObj;
    unknownbd0[vertex->unknown2c] = 0;
    vertex->release();
    vertex->m_drResMdoSeamMemObj = nullptr;
    unknown220.unknown002(vertex);
    if (mem != nullptr) {
      m_drResMdoSeamMemMan.releaseFreeObj(mem);
    }
  }
}

DrResMdoSeamMemObj *DrMdoCtlSeam::createFreeSeamMemObj4K(u32 size) {
  u32 alignedSize = calcSemaAlignment(size, 0x1000);
  return m_drResMdoSeamMemMan.createFreeObj(alignedSize);
}

DrResMdoSeamMemObj *DrMdoCtlSeam::createFreeSeamMemObjBack4K(u32 size) {
  u32 alignedSize = calcSemaAlignment(size, 0x1000);
  return m_drResMdoSeamMemMan.createBackFreeObj(alignedSize);
}

DrResMdoSeamTexture *DrMdoCtlSeam::createFreeSeamTexture() { return unknown1b0.unknown001(); }

DrResMdoSeamTexList *DrMdoCtlSeam::createFreeSeamTexList() { return unknown1e8.unknown001(); }

DrResMdoSeamVertex *DrMdoCtlSeam::createFreeSeamVertex() { return unknown220.unknown001(); }

DrResMdoSeamColi *DrMdoCtlSeam::createFreeSeamCollision() { return unknown258.unknown001(); }

void DrMdoCtlSeam::releaseFreeSeamCollision(DrResMdoSeamColi *coli, bool isAll) {
  if (isAll) {
    unknown258.unknown002(coli);
  } else {
    DrResMdoSeamMemObj *mem = coli->m_cache;
    unknownbb0[coli->unknown40 >> 5] &= ~(1 << (coli->unknown40 & 0x1f));
    unknownc0a--;
    if ((coli->unknown42 & 0x400) == 0) {
      if ((coli->unknown42 & 0x800) == 0) {
        unknownc30--;
        if (unknownc30 < 0) {
          unknownc30 = 0;
        }
      } else {
        unknownc2e--;
        if (unknownc2e < 0) {
          unknownc2e = 0;
        }
      }
    } else {
      unknownc2f--;
      if (unknownc2f < 0) {
        unknownc2f = 0;
      }
    }
    int size = coli->unknown38;
    coli->release();
    unknown258.unknown002(coli);
    if (mem != nullptr) {
      unknownc3c -= size;
      m_drResMdoSeamMemMan.releaseFreeObj(mem);
    }
  }
}

void DrMdoCtlSeam::seamZPrePassBegin() {
  unknownf2 = 0;
  unknown001();
  m_drMan->m_drAPCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
}

void DrMdoCtlSeam::seamZPrePassEnd() {}

void DrMdoCtlSeam::seamThicknessPassBegin(bool isFirst) {
  unknownf2 = 0;
  unknown001();
  if (isFirst) {
    m_drMan->m_drAPCache->beginThicknessRenderFirst();
  } else {
    m_drMan->m_drAPCache->beginThicknessRenderSecond();
  }
  m_drMan->m_drAPCache->setupCulling(isFirst ? DR_AP_CULL_TYPE_UNKNOWN_1 : DR_AP_CULL_TYPE_UNKNOWN_0);
}

void DrMdoCtlSeam::seamThicknessPassEnd(bool value) {}

bool DrMdoCtlSeam::calcNormSeamMapMaterial(u32 *bits) {
  u32 size = (unknown30->unknown30 / 32) * 4 + 4;
  memset(bits, 0, size);
  bool isChanged = false;
  DrResMdoMat *mat = unknown30->m_materialRes;
  for (int i = 0; i < unknown30->unknown30; i++, mat++) {
    if (mat->unknown08.a <= 0.0f) {
      if ((mat->unknown1c & 1) != 0) {
        mat->unknown1c &= ~1;
        isChanged = true;
      }
    } else {
      bits[i >> 5] |= 1 << (i & 0x1f);
      if ((mat->unknown1c & 1) == 0) {
        mat->unknown1c |= 1;
        isChanged = true;
      }
    }
  }
  return isChanged;
}

void DrMdoCtlSeam::calcSeamMapRender(int renderType, u32 flags) {
  unknownf4 = renderType;
  unknownf2 = unknown098[renderType];
  beginSetup();
  const DrResMdoMat *mats = unknown30->m_materialRes;
  const MdsMdlTopHeader *entry = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, entry++) {
    const MdsMdlInfoHeader *header = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + entry->unknown00);
    int count = entry->unknown04;
    for (int j = 0; j < count; j++, header++) {
      if ((header->unknown04 & flags) != 0 && mats[header->unknown0e].unknown08.a > 0.0f) {
        partsDefRender(header, 0, 0, false);
      }
    }
  }
}

} // namespace ml

// The rest of the unit follows this file's own functions, in the same order of last functions (dr_mdo_ctl_seam_all at 0x710081c084 to dr_mdo_zsort
// at 0x7100831858).
// clang-format off
#include "dr_mdo_ctl_seam_all.cpp"
#include "dr_mdo_ctl_seam_base_map.cpp"
#include "dr_mdo_ctl_seam_env_map.cpp"
#include "dr_mdo_ctl_seam_inst_map.cpp"
#include "dr_mdo_ctl_seam_light.cpp"
#include "dr_mdo_ctl_seam_low_map.cpp"
#include "dr_mdo_ctl_seam_mpf_map.cpp"
#include "dr_mdo_ctl_seam_read.cpp"
#include "dr_mdo_mat.cpp"
#include "dr_mdo_anim.cpp"
#include "dr_mdo_nom_after_image.cpp"
#include "../util/ml_halton.cpp"
#include "dr_mdo_mpf_man.cpp"
#include "dr_mdo_node.cpp"
#include "dr_mdo_setup.cpp"
#include "dr_mdo_sml_shadow_man.cpp"
#include "dr_mdo_tex_simple_man.cpp"
#include "dr_mdo_texture_man.cpp"
#include "dr_mdo_vertex_man.cpp"
#include "dr_mdo_zsort.cpp"
// The sampler manager's constructor, destructor and begin() are at 0x7100831874 to 0x71008318cc, after dr_mdo_zsort.cpp; its create and release functions
// (0x7100828ef4 to 0x7100829650) sit inside the dr_mdo_mat.cpp block, which references them first (the release functions are inlined there). The morphing
// (0x7100831910 to 0x7100831ec4) and the shader set (0x7100831f00 to 0x71008362e8) files follow it, and the unit's deferred tail (DrMdoCtlSeam::~DrMdoCtlSeam
// and the other virtual wrappers, 0x71008366cc and after) comes after them: those files are built in this unit.
#include "dr_mdo_sampler_man.cpp"
#include "dr_mdo_morphing.cpp"
#include "dr_mdo_shd_set.cpp"
// clang-format on
