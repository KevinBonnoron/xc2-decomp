#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_bit_tbl.h"
#include "mtl/mem_release.h"

#include <math.h>
#include <new>
#include <string.h>

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_sampler_man.h"
#include "dr/dr_mdo_shd_set.h"
#include "dr/dr_mdo_texture_man.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_pixl_deferred.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_tex_list.h"
#include "dr/dr_res_mdo_uniform_block.h"
#include "dr/dr_res_mdo_vertex.h"
#include "dr/dr_res_mpf_sampler.h"
#include "dr/dr_res_query_acc.h"
#include "dr/dr_shd_man.h"
#include "dr/dr_shd_mdo_dec_shd_obj.h"
#include "dr/dr_shd_mdo_ext_tbl_obj.h"
#include "dr/dr_shd_mdo_man.h"
#include "dr/dr_shd_uniform_block_man.h"
#include "grlib/cglib_dbl_uniform_block.h" // IWYU pragma: keep
#include "grlib/cglib_mem_handle.h"
#include "grlib/cglib_one_uniform_block.h" // IWYU pragma: keep
#include "grlib/cglib_tri_uniform_block.h" // IWYU pragma: keep
#include "grlib/cglib_uniform_array.h"
#include "ml/align.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

const f32 DrMdoMat::MDL_SCALE_PARAMS = 0.57735055f;

// 0x71008283a4, 59 instructions, matched with the stores of the game in this order. The game stores the members in an order that the machine scheduler reorders freely (the
// stores are independent), so the order of the statements below is the one measured to give the game's schedule: the two zero pointers of the avatar tables sit together (the
// char mk texture count 0x16a next to them), the other four pointers come last and become the second memset (the game's `stp xzr, xzr` at 0x40 is the first pair, 0x60 and
// 0x50 the memset), the box is set after the flag words. The four derived constructors (DrMdoNode, DrMdoAnim, DrMdoSetup, DrMdoCtl) inline this one.
DrMdoMat::DrMdoMat(int viewNum) : DrMdlBase(viewNum) {
  unknown30 = nullptr;
  m_matrix = mm::Mat44::identity;
  m_offsetPos = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknownc0 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknownd0[0] = 1.0f;
  unknownd0[1] = 1.0f;
  m_bloom = 1.0f;
  m_frameSpd = 1.0f;
  unknown168 = 0;
  unknownf4 = 0;
  unknownf8 = 0;
  unknownfc = 0;
  m_avatarMapColor = nullptr;
  m_mdsMatCharMkTexTbl = nullptr;
  unknown16a = 0;
  m_AABBMax = mm::Vec3(0.5f, 0.5f, 0.5f);
  m_AABBMin = mm::Vec3(-0.5f, -0.5f, -0.5f);
  unknown140 = mm::Vec3(1.0f, 1.0f, 1.0f);
  m_center = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown150 = mm::Vec3(0.0f, 0.0f, 0.0f);
  m_length = 0.0f;
  unknown164 = 0.0f;
  unknowne0 = 1.0f;
  unknowne4 = 0.0f;
  unknowne8 = 1.0f;
  unknownec = 0;
  m_gpuRender = false;
  unknown16b = 0;
  unknown100 = 0;
  unknown50 = nullptr;
  m_drMdoSmlShadowObj = nullptr;
  unknown60[0] = nullptr;
  unknown60[1] = nullptr;
}

void DrMdoMat::initMdlInfo(const u8 *data, MdoWrkMatRes *matRes) {
  const unknown022 *header = reinterpret_cast<const unknown022 *>(data);
  matRes->unknown18 = data;
  matRes->unknown20 = header;
  matRes->unknown170 = header->unknown20;
  matRes->m_mdsMdlTopHeader = reinterpret_cast<const MdsMdlTopHeader *>(data + header->unknown1c);
  if (header->unknown34 != 0) {
    matRes->unknown178 = data + header->unknown30;
  }
}

int DrMdoMat::getNodeAnmWrkRes(const u8 *data, u8 *work, MdoWrkMatRes *matRes) {
  const unknown022 *header = reinterpret_cast<const unknown022 *>(data);
  if (!(header->unknown00 & unknown022::FLAG_UNKNOWN_3)) {
    return 0;
  }
  if (work != nullptr) {
    const unknown701 *table = reinterpret_cast<const unknown701 *>(data + header->unknown78);
    unknown702 *nodeAnm = reinterpret_cast<unknown702 *>(work);
    const u8 *body = reinterpret_cast<const u8 *>(table) + table->unknown04;
    nodeAnm->unknown00 = table;
    nodeAnm->unknown08 = table;
    nodeAnm->unknown10 = table->unknown00;
    nodeAnm->unknown18 = body;
    matRes->unknown148 = nodeAnm;
  }
  return sizeof(unknown702);
}

// 0x71008287f0, 26 instructions. The game builds the 0x50 term as `lsl #30; and w0, w11, w10, asr #31`: the flag bit sign extended and masked. Every select form
// (`flags & 2 ? 0x50 : 0`, `* 0x50`, `-(bit) & 0x50`) gives a csel or one more instruction; the shift pair is the only form measured that matches. The table offset is read before the
// mask, so the table is formed first.
u32 DrMdoMat::calcBillMdlInfo(const u8 *data, int, bool isInstance) {
  const unknown022 *header = reinterpret_cast<const unknown022 *>(data);
  if (!(header->unknown00 & (unknown022::FLAG_UNKNOWN_1 | unknown022::FLAG_UNKNOWN_2))) {
    return 0;
  }
  const unknown714 *table = reinterpret_cast<const unknown714 *>(data + header->unknown74);
  u32 size = static_cast<s32>(header->unknown00 << 30) >> 31 & 0x50;
  if (header->unknown00 & unknown022::FLAG_UNKNOWN_2) {
    if (isInstance) {
      return size + 0x18;
    }
    s32 count = table->unknown14;
    size = (size + 0x40 | 0x28) + count * 0x40 + (count + count / 32) * 4 + 0xc;
  }
  return size;
}

void DrMdoMat::resetNodeAnmWrkRes(const u8 *data, MdoWrkMatRes *matRes) {
  const unknown022 *header = reinterpret_cast<const unknown022 *>(data);
  if (header->unknown00 & unknown022::FLAG_UNKNOWN_3) {
    const unknown701 *table = reinterpret_cast<const unknown701 *>(data + header->unknown78);
    matRes->unknown148->unknown00 = table;
    matRes->unknown148->unknown08 = table;
    matRes->unknown148->unknown18 = reinterpret_cast<const u8 *>(table) + table->unknown04;
  }
}

void DrMdoMat::resetBillMdlInfo(MdoWrkMatRes *matRes, const u8 *data, bool isInstance) {
  const unknown022 *header = reinterpret_cast<const unknown022 *>(data);
  if (header->unknown00 & (unknown022::FLAG_UNKNOWN_1 | unknown022::FLAG_UNKNOWN_2)) {
    const unknown714 *table = reinterpret_cast<const unknown714 *>(data + header->unknown74);
    if (header->unknown00 & unknown022::FLAG_UNKNOWN_1) {
      matRes->unknown120->unknown18 = reinterpret_cast<const unknown719 *>(data + table->unknown00);
      matRes->unknown120->unknown20 = reinterpret_cast<const unknown720 *>(data + table->unknown08);
    }
    if (header->unknown00 & unknown022::FLAG_UNKNOWN_2) {
      if (isInstance) {
        matRes->unknown160_1->unknown08 = data + table->unknown10;
        return;
      }
      matRes->unknown160->unknown10 = reinterpret_cast<const unknown850 *>(data + table->unknown10);
    }
  }
}

void DrMdoMat::resetMpfMaterial(MdoWrkMatRes *matRes, const u8 *matData, const u8 *vertexData, const u8 *mdlData, const u8 *texData) {
  matRes->unknown10 = matData;
  matRes->unknown08 = texData;
  matRes->unknown00 = vertexData;
  matRes->unknown28 = reinterpret_cast<const MdsMatInfoHeader *>(matData + reinterpret_cast<const MdsMatTopHeader *>(matData)->unknown00);
  if (matRes->unknownf0 != 0) {
    matRes->m_drResMdoTexList->changeMemTexList(texData);
  }
  initMdlInfo(mdlData, matRes);
  if (matRes->unknown00 != nullptr && matRes->m_drResMdoVertex != nullptr) {
    matRes->m_drResMdoVertex->changeMemVertex(matRes->unknown00);
  }
}

void DrMdoMat::resetBaseMapMaterial(MdoWrkMatRes *matRes, const u8 *matData, const u8 *mdlData, const u8 *vertexData, const u8 *shaderData, const u8 *texData, int skipTexList) {
  const MdsMatTopHeader *header = reinterpret_cast<const MdsMatTopHeader *>(matData);
  const MdsMatTechnique *techniques = reinterpret_cast<const MdsMatTechnique *>(matData + header->unknown28);
  initMdlInfo(mdlData, matRes);
  matRes->unknown10 = matData;
  matRes->unknown08 = texData;
  matRes->unknown00 = vertexData;
  matRes->m_mdsMatTechnique = techniques;
  matRes->unknown78 = matData;
  matRes->unknown28 = reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00);
  if (header->unknown20 != 0) {
    matRes->unknown40 = reinterpret_cast<const unknown010 *>(matData + header->unknown20);
  }
  DrResMdoMat *names = matRes->m_materialRes;
  const MdsMatInfoHeader *infos = matRes->unknown28;
  for (int i = 0; i < matRes->unknown30; i++) {
    names->setName(reinterpret_cast<const char *>(matRes->unknown10 + infos->unknown00));
    names++;
    infos++;
  }
  if (header->unknown14 != 0) {
    matRes->unknown38 = reinterpret_cast<const f32 *>(matRes->unknown10 + header->unknown10);
  }
  if (header->unknown34 != 0) {
    matRes->unknown128->unknown00 = matData + header->unknown34;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    resetDispCallRes(matData, header->unknown4c, matRes);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    resetFurShaderRes(matData, header->unknown50, matRes);
  }
  resetNodeAnmWrkRes(mdlData, matRes);
  resetBillMdlInfo(matRes, mdlData, false);
  if (skipTexList == 0 && matRes->unknownf0 != 0) {
    matRes->m_drResMdoTexList->changeMemTexList(matRes->unknown08);
  }
  if (matRes->unknown00 != nullptr && matRes->m_drResMdoVertex != nullptr) {
    matRes->m_drResMdoVertex->changeMemVertex(matRes->unknown00);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_3) {
    matRes->unknown48 = matData + reinterpret_cast<const unknown718 *>(matData + header->unknown54)->unknown00;
  }
  matRes->m_drShdMdoDecShdObj->changeMemShader(shaderData, matData, techniques);
}

void DrMdoMat::initBaseMapMaterial(MdoWrkMatRes *&matRes, const u8 *matData, const u8 *mdlData, const u8 *vertexData, const u8 *shaderData, const u8 *texData, int skipTexList) {
  const MdsMatTopHeader *header = reinterpret_cast<const MdsMatTopHeader *>(matData);
  const MdsMatTechnique *techniques = reinterpret_cast<const MdsMatTechnique *>(matData + header->unknown28);
  int size = sizeof(MdoWrkMatRes) + header->unknown04 * sizeof(DrResMdoMat) + header->unknown14 * sizeof(f32) + header->unknown0c * sizeof(f32);
  if (header->unknown34 != 0) {
    size += sizeof(unknown717);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    size += getDispCallRes(matData, header->unknown4c, nullptr, nullptr);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    size += getFurShaderRes(matData, header->unknown50, nullptr, nullptr);
  }
  int texCount = skipTexList;
  if (texCount == 0) {
    texCount = texData != nullptr ? DrResMdoTexList::calcTextureMax(texData) : 0;
  }
  size += texCount * 8;
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_0) {
    size += sizeof(unknown024);
  }
  int decSize = DrShdMdoExtTblObj::getDecWorkSize(header->unknown08, shaderData);
  int nodeAnmSize = getNodeAnmWrkRes(mdlData, nullptr, nullptr);
  int billSize = calcBillMdlInfo(mdlData, header->unknown08, false);
  size += decSize + nodeAnmSize + billSize + 56;
  u8 *work = static_cast<u8 *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0));
  matRes = static_cast<MdoWrkMatRes *>(static_cast<void *>(work));
  memset(matRes, 0, sizeof(MdoWrkMatRes));
  initMdlInfo(mdlData, matRes);
  matRes->unknown10 = matData;
  matRes->unknown00 = vertexData;
  matRes->unknown08 = texData;
  matRes->unknownf0 = texCount;
  matRes->m_mdsMatTechnique = techniques;
  matRes->unknown78 = matData;
  matRes->unknown30 = header->unknown04;
  matRes->unknown34 = header->unknown38;
  matRes->unknown28 = reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00);
  if (header->unknown20 != 0) {
    matRes->unknown40 = reinterpret_cast<const unknown010 *>(matData + header->unknown20);
  }
  int offset = sizeof(MdoWrkMatRes);
  if (matRes->unknown30 != 0) {
    matRes->m_materialRes = static_cast<DrResMdoMat *>(static_cast<void *>(work + offset));
    offset += matRes->unknown30 * sizeof(DrResMdoMat);
    const MdsMatInfoHeader *info = matRes->unknown28;
    DrResMdoMat *mat = matRes->m_materialRes;
    for (int i = 0; i < matRes->unknown30; i++, info++, mat++) {
      mat->setColor(info->unknown0c, info->unknown10, info->unknown14, info->unknown18);
      mat->unknown18 = info->unknown1c;
      mat->setName(reinterpret_cast<const char *>(matRes->unknown10 + info->unknown00));
    }
  }
  if (header->unknown14 != 0) {
    matRes->unknownf8 = static_cast<f32 *>(static_cast<void *>(work + offset));
    matRes->unknownf4 = header->unknown14;
    offset += header->unknown14 * sizeof(f32);
    matRes->unknown38 = reinterpret_cast<const f32 *>(matRes->unknown10 + header->unknown10);
    memcpy(matRes->unknownf8, matRes->unknown38, header->unknown14 * sizeof(f32));
  }
  if (header->unknown0c != 0) {
    matRes->unknown100 = static_cast<f32 *>(static_cast<void *>(work + offset));
    offset += header->unknown0c * sizeof(f32);
    memset(matRes->unknown100, 0, header->unknown0c * sizeof(f32));
  }
  if (header->unknown34 != 0) {
    matRes->unknown128 = static_cast<unknown717 *>(static_cast<void *>(work + offset));
    offset += sizeof(unknown717);
    matRes->unknown128->unknown00 = matData + header->unknown34;
    matRes->unknown128->unknown08 = 0;
    matRes->unknown128->unknown0c = 0;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    offset += getDispCallRes(matData, header->unknown4c, work + offset, matRes);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    offset += getFurShaderRes(matData, header->unknown50, work + offset, matRes);
  }
  if (matRes->unknownf0 != 0) {
    matRes->unknowne8 = static_cast<grlib::CGLibTextureBuffer **>(static_cast<void *>(work + offset));
    offset += matRes->unknownf0 * 8;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_0) {
    matRes->unknown118 = static_cast<unknown024 *>(static_cast<void *>(work + offset));
    offset += sizeof(unknown024);
    for (int i = 0; i < 4; i++) {
      matRes->unknown118->unknown00[i] = mm::Col3(1.0f, 1.0f, 1.0f);
      matRes->unknown118->unknown30[i] = 1.0f;
    }
  }
  matRes->m_drShdMdoDecShdObj = new (m_drMan->unknown10) DrShdMdoDecShdObj(shaderData, matData, techniques);
  matRes->m_drShdMdoExtTblObj = static_cast<DrShdMdoExtTblObj *>(static_cast<void *>(work + offset));
  offset += sizeof(DrShdMdoExtTblObj);
  offset += matRes->m_drShdMdoExtTblObj->setDecObj(matRes->m_drShdMdoDecShdObj, work + offset, matData, header->unknown08, techniques, shaderData);
  offset += getNodeAnmWrkRes(mdlData, work + offset, matRes);
  createBillMdlInfo(matRes, work + offset, mdlData, header->unknown08, false);
  offset += billSize;
  matRes->unknown90 = static_cast<grlib::CGLibDblUniformArray *>(static_cast<void *>(work + offset));
  DrShdUniformBlockMan::createUniformMaterialObj(matRes->unknown90, techniques, matData, matData, reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00), header->unknown04);
  if (skipTexList == 0 && matRes->unknownf0 != 0) {
    matRes->m_drResMdoTexList = new (m_drMan->unknown10) DrResMdoTexList(matRes->unknown08);
    for (int i = 0; i < matRes->m_drResMdoTexList->unknown68; i++) {
      matRes->unknowne8[i] = matRes->m_drResMdoTexList->getTexObj(i);
    }
  }
  if (matRes->unknown00 == nullptr) {
    matRes->m_drResMdoVertex = nullptr;
  } else {
    matRes->m_drResMdoVertex = new (m_drMan->unknown10) DrResMdoVertex(matRes->unknown00);
  }
  if (header->unknown5c != 0) {
    matRes->m_drResMdoSampler = m_drMan->m_drMdlMan->m_drMdoSamplerMan->createSamplerSeamObj(matData + header->unknown5c);
  }
  if (matRes->unknown120 != nullptr) {
    grlib::CGLibUniformArray<grlib::CGLibDblUniformBlock> *uniforms = matRes->unknown120->unknown08;
    for (u32 i = 0; i < uniforms->unknown08; i++) {
      (*uniforms)[i].updateData();
    }
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_3) {
    matRes->unknown48 = matData + reinterpret_cast<const unknown718 *>(matData + header->unknown54)->unknown00;
  }
  unknownfc |= unknown027_24;
}

void DrMdoMat::initInstMapMaterial(MdoWrkMatRes *&matRes, const u8 *matData, const u8 *mdlData, const u8 *shaderData, const u8 *texData, int skipTexList) {
  const MdsMatTopHeader *header = reinterpret_cast<const MdsMatTopHeader *>(matData);
  const MdsMatTechnique *techniques = reinterpret_cast<const MdsMatTechnique *>(matData + header->unknown28);
  int size = sizeof(MdoWrkMatRes) + header->unknown04 * sizeof(DrResMdoMat) + header->unknown14 * sizeof(f32) + header->unknown0c * sizeof(f32);
  if (header->unknown34 != 0) {
    size += sizeof(unknown717);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    size += getDispCallRes(matData, header->unknown4c, nullptr, nullptr);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    size += getFurShaderRes(matData, header->unknown50, nullptr, nullptr);
  }
  int texCount = skipTexList;
  if (texCount == 0) {
    texCount = texData != nullptr ? DrResMdoTexList::calcTextureMax(texData) : 0;
  }
  size += texCount * 8;
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_0) {
    size += sizeof(unknown024);
  }
  int decSize = DrShdMdoExtTblObj::getDecWorkSize(header->unknown08, shaderData);
  int nodeAnmSize = getNodeAnmWrkRes(mdlData, nullptr, nullptr);
  int billSize = calcBillMdlInfo(mdlData, header->unknown08, true);
  size += decSize + nodeAnmSize + billSize + 56;
  u8 *work = static_cast<u8 *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0));
  matRes = static_cast<MdoWrkMatRes *>(static_cast<void *>(work));
  memset(matRes, 0, sizeof(MdoWrkMatRes));
  initMdlInfo(mdlData, matRes);
  matRes->unknown10 = matData;
  matRes->unknown08 = texData;
  matRes->unknownf0 = texCount;
  matRes->unknown30 = header->unknown04;
  matRes->unknown34 = header->unknown38;
  matRes->m_mdsMatTechnique = techniques;
  matRes->unknown78 = matData;
  matRes->unknown28 = reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00);
  if (header->unknown20 != 0) {
    matRes->unknown40 = reinterpret_cast<const unknown010 *>(matData + header->unknown20);
  }
  int offset = sizeof(MdoWrkMatRes);
  if (matRes->unknown30 != 0) {
    matRes->m_materialRes = static_cast<DrResMdoMat *>(static_cast<void *>(work + offset));
    offset += matRes->unknown30 * sizeof(DrResMdoMat);
    const MdsMatInfoHeader *info = matRes->unknown28;
    DrResMdoMat *mat = matRes->m_materialRes;
    for (int i = 0; i < matRes->unknown30; i++, info++, mat++) {
      mat->setColor(info->unknown0c, info->unknown10, info->unknown14, info->unknown18);
      mat->unknown18 = info->unknown1c;
      mat->setName(reinterpret_cast<const char *>(matRes->unknown10 + info->unknown00));
    }
  }
  if (header->unknown14 != 0) {
    matRes->unknownf8 = static_cast<f32 *>(static_cast<void *>(work + offset));
    matRes->unknownf4 = header->unknown14;
    offset += header->unknown14 * sizeof(f32);
    matRes->unknown38 = reinterpret_cast<const f32 *>(matRes->unknown10 + header->unknown10);
    memcpy(matRes->unknownf8, matRes->unknown38, header->unknown14 * sizeof(f32));
  }
  if (header->unknown0c != 0) {
    matRes->unknown100 = static_cast<f32 *>(static_cast<void *>(work + offset));
    offset += header->unknown0c * sizeof(f32);
    memset(matRes->unknown100, 0, header->unknown0c * sizeof(f32));
  }
  if (header->unknown34 != 0) {
    matRes->unknown128 = static_cast<unknown717 *>(static_cast<void *>(work + offset));
    offset += sizeof(unknown717);
    matRes->unknown128->unknown00 = matData + header->unknown34;
    matRes->unknown128->unknown08 = 0;
    matRes->unknown128->unknown0c = 0;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    offset += getDispCallRes(matData, header->unknown4c, work + offset, matRes);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    offset += getFurShaderRes(matData, header->unknown50, work + offset, matRes);
  }
  if (matRes->unknownf0 != 0) {
    matRes->unknowne8 = static_cast<grlib::CGLibTextureBuffer **>(static_cast<void *>(work + offset));
    offset += matRes->unknownf0 * 8;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_0) {
    matRes->unknown118 = static_cast<unknown024 *>(static_cast<void *>(work + offset));
    offset += sizeof(unknown024);
    for (int i = 0; i < 4; i++) {
      matRes->unknown118->unknown00[i] = mm::Col3(1.0f, 1.0f, 1.0f);
      matRes->unknown118->unknown30[i] = 1.0f;
    }
  }
  matRes->m_drShdMdoDecShdObj = new (m_drMan->unknown10) DrShdMdoDecShdObj(shaderData, matData, techniques);
  matRes->m_drShdMdoExtTblObj = static_cast<DrShdMdoExtTblObj *>(static_cast<void *>(work + offset));
  offset += sizeof(DrShdMdoExtTblObj);
  offset += matRes->m_drShdMdoExtTblObj->setDecObj(matRes->m_drShdMdoDecShdObj, work + offset, matData, header->unknown08, techniques, shaderData);
  offset += getNodeAnmWrkRes(mdlData, work + offset, matRes);
  createBillMdlInfo(matRes, work + offset, mdlData, header->unknown08, true);
  offset += billSize;
  matRes->unknown90 = static_cast<grlib::CGLibDblUniformArray *>(static_cast<void *>(work + offset));
  DrShdUniformBlockMan::createUniformMaterialObj(matRes->unknown90, techniques, matData, matData, reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00), header->unknown04);
  if (skipTexList == 0 && matRes->unknownf0 != 0) {
    matRes->m_drResMdoTexList = new (m_drMan->unknown10) DrResMdoTexList(matRes->unknown08);
    for (int i = 0; i < matRes->m_drResMdoTexList->unknown68; i++) {
      matRes->unknowne8[i] = matRes->m_drResMdoTexList->getTexObj(i);
    }
  }
  if (header->unknown5c != 0) {
    matRes->m_drResMdoSampler = m_drMan->m_drMdlMan->m_drMdoSamplerMan->createSamplerSeamObj(matData + header->unknown5c);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_3) {
    matRes->unknown48 = matData + reinterpret_cast<const unknown718 *>(matData + header->unknown54)->unknown00;
  }
  if (matRes->unknown120_1 != nullptr) {
    grlib::CGLibUniformArray<grlib::CGLibOneUniformBlock> *uniforms = matRes->unknown120_1->unknown08;
    for (u32 i = 0; i < uniforms->unknown08; i++) {
      (*uniforms)[i].updateData();
    }
  }
  unknownfc |= unknown027_24;
}

void DrMdoMat::initMaterial(const u8 *matData, const u8 *vertexData, const u8 *mdlData, const u8 *texData, bool isStm) {
  const MdsMatTopHeader *header = reinterpret_cast<const MdsMatTopHeader *>(matData);
  const unknown851 *modelHeader = static_cast<const unknown851 *>(unknown50);
  const MdsMatTechnique *techniques = reinterpret_cast<const MdsMatTechnique *>(matData + header->unknown28);
  int size = sizeof(MdoWrkMatRes) + header->unknown04 * sizeof(DrResMdoMat) + header->unknown14 * sizeof(f32) + header->unknown0c * sizeof(f32);
  if (header->unknown34 != 0) {
    size += sizeof(unknown717);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    size += getDispCallRes(matData, header->unknown4c, nullptr, nullptr);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    size += getFurShaderRes(matData, header->unknown50, nullptr, nullptr);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_6) {
    size += getFlagWaveRes(matData, header->unknown60, nullptr, nullptr);
    unknownfc |= unknown027_6;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_3) {
    size += 16 * sizeof(mm::Col3);
  }
  int texCount = 0;
  if (texData != nullptr) {
    texCount = DrResMdoTexList::calcTextureMax(texData);
    size += texCount * 8;
  }
  if (header->unknown40 != 0) {
    size += sizeof(unknown023);
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_0) {
      size += sizeof(grlib::CGLibOneUniformBlock);
    }
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_1) {
      size += sizeof(grlib::CGLibOneUniformBlock);
    }
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_0) {
    size += sizeof(unknown024);
  }
  size += getNodeAnmWrkRes(mdlData, nullptr, nullptr);
  size = unknown990<32>(size);
  size += (static_cast<u32>(header->unknown04) / 32 + 1) * 4;
  size = unknown990<32>(size);
  int billSize = calcBillMdlInfo(mdlData, 0, isStm);
  size += billSize + sizeof(grlib::CGLibDblUniformArray);
  u8 *work = static_cast<u8 *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0));
  unknown30 = static_cast<MdoWrkMatRes *>(static_cast<void *>(work));
  memset(unknown30, 0, sizeof(MdoWrkMatRes));
  initMdlInfo(mdlData, unknown30);
  unknown30->unknown10 = matData;
  if (modelHeader->unknown14 != 0) {
    unknown30->unknown00 = vertexData;
  }
  unknown30->unknown08 = texData;
  unknown30->unknownf0 = texCount;
  unknown30->unknown30 = header->unknown04;
  unknown30->unknown34 = header->unknown38;
  unknown30->unknown28 = reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00);
  unknown30->m_mdsMatTechnique = techniques;
  unknown30->unknown78 = matData;
  if (header->unknown24 != 0) {
    const unknown852 *charMk = reinterpret_cast<const unknown852 *>(matData + header->unknown24);
    unknown16a = charMk->unknown00;
    m_mdsMatCharMkTexTbl = reinterpret_cast<const MdsMatCharMkTexTbl *>(matData + charMk->unknown04);
  }
  if (header->unknown20 != 0) {
    unknown30->unknown40 = reinterpret_cast<const unknown010 *>(matData + header->unknown20);
  }
  int offset;
  if (unknown30->unknown30 == 0) {
    offset = sizeof(MdoWrkMatRes);
  } else {
    unknown30->m_materialRes = static_cast<DrResMdoMat *>(static_cast<void *>(work + sizeof(MdoWrkMatRes)));
    offset = unknown30->unknown30 * sizeof(DrResMdoMat) + sizeof(MdoWrkMatRes);
    const MdsMatInfoHeader *info = unknown30->unknown28;
    DrResMdoMat *material = unknown30->m_materialRes;
    for (int i = 0; i < unknown30->unknown30; i++, info++, material++) {
      material->setColor(info->unknown0c, info->unknown10, info->unknown14, info->unknown18);
      material->unknown18 = info->unknown1c;
      material->setName(reinterpret_cast<const char *>(unknown30->unknown10 + info->unknown00));
    }
  }
  if (header->unknown14 != 0) {
    unknown30->unknownf8 = static_cast<f32 *>(static_cast<void *>(work + offset));
    unknown30->unknownf4 = header->unknown14;
    offset += header->unknown14 * sizeof(f32);
    unknown30->unknown38 = reinterpret_cast<const f32 *>(unknown30->unknown10 + header->unknown10);
    memcpy(unknown30->unknownf8, unknown30->unknown38, header->unknown14 * sizeof(f32));
  }
  if (header->unknown0c != 0) {
    unknown30->unknown100 = static_cast<f32 *>(static_cast<void *>(work + offset));
    offset += header->unknown0c * sizeof(f32);
    memset(unknown30->unknown100, 0, header->unknown0c * sizeof(f32));
  }
  if (header->unknown34 != 0) {
    unknown30->unknown128 = static_cast<unknown717 *>(static_cast<void *>(work + offset));
    offset += sizeof(unknown717);
    unknown30->unknown128->unknown00 = matData + header->unknown34;
    unknown30->unknown128->unknown08 = 0;
    unknown30->unknown128->unknown0c = 0;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    offset += getDispCallRes(matData, header->unknown4c, work + offset, unknown30);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    offset += getFurShaderRes(matData, header->unknown50, work + offset, unknown30);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_6) {
    offset += getFlagWaveRes(matData, header->unknown60, work + offset, unknown30);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_3) {
    const mm::Col3 *colors = m_drMan->m_drIniSys->unknown8a8;
    m_avatarMapColor = static_cast<mm::Col3 *>(static_cast<void *>(work + offset));
    for (int i = 0; i < 16; i++) {
      m_avatarMapColor[i] = colors[i];
    }
    unknown30->unknown48 = matData + reinterpret_cast<const unknown718 *>(matData + header->unknown54)->unknown00;
    offset += 16 * sizeof(mm::Col3);
  }
  if (unknown30->unknownf0 != 0) {
    unknown30->unknowne8 = static_cast<grlib::CGLibTextureBuffer **>(static_cast<void *>(work + offset));
    offset += unknown30->unknownf0 * 8;
  }
  if (header->unknown40 != 0) {
    unknown30->unknown110 = static_cast<unknown023 *>(static_cast<void *>(work + offset));
    unknown30->unknown110->unknown00 = header->unknown40;
    unknown30->unknown110->unknown40 = nullptr;
    unknown30->unknown110->unknown48 = nullptr;
    unknown30->unknown110->m_avatarDollMat = false;
    unknown30->unknown110->unknown08[0] = m_drMan->m_drPixlMan->getDammyTexObj();
    unknown30->unknown110->unknown18[0] = nullptr;
    unknown30->unknown110->unknown08[1] = m_drMan->m_drPixlMan->getDammyTexObj();
    unknown30->unknown110->unknown18[1] = nullptr;
    unknown30->unknown110->unknown30 = nullptr;
    offset += sizeof(unknown023);
    unknown30->unknown110->unknown28 = m_drMan->m_drPixlMan->getDammyTexObj();
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_0) {
      unknown30->unknown110->unknown40 = static_cast<grlib::CGLibOneUniformBlock *>(static_cast<void *>(work + offset));
      new (unknown30->unknown110->unknown40) grlib::CGLibOneUniformBlock();
      offset += sizeof(grlib::CGLibOneUniformBlock);
    }
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_1) {
      unknown30->unknown110->unknown48 = static_cast<grlib::CGLibOneUniformBlock *>(static_cast<void *>(work + offset));
      new (unknown30->unknown110->unknown48) grlib::CGLibOneUniformBlock();
      offset += sizeof(grlib::CGLibOneUniformBlock);
    }
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_0) {
    unknown30->unknown118 = static_cast<unknown024 *>(static_cast<void *>(work + offset));
    offset += sizeof(unknown024);
    for (int i = 0; i < 4; i++) {
      unknown30->unknown118->unknown00[i] = mm::Col3(1.0f, 1.0f, 1.0f);
      unknown30->unknown118->unknown30[i] = 1.0f;
    }
  }
  offset += getNodeAnmWrkRes(mdlData, work + offset, unknown30);
  offset = unknown990<32>(offset);
  unknown30->unknown108 = static_cast<u32 *>(static_cast<void *>(work + offset));
  offset += static_cast<u32>(header->unknown04) / 32 * 4;
  offset += 4;
  offset = unknown990<32>(offset);
  createBillMdlInfo(unknown30, work + offset, mdlData, header->unknown08, isStm);
  unknown30->unknown90 = static_cast<grlib::CGLibDblUniformArray *>(static_cast<void *>(work + (offset + billSize)));
  DrShdUniformBlockMan::createUniformMaterialObj(unknown30->unknown90, techniques, matData, matData, reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00), header->unknown04);
  if (header->unknown40 != 0) {
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_0) {
      unknown30->unknown110->unknown40->setup(0x100);
    }
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_1) {
      unknown30->unknown110->unknown48->setup(0x100);
    }
    setupAvatarTbl(header);
  }
}

void DrMdoMat::resetInstMapMaterial(MdoWrkMatRes *matRes, const u8 *matData, const u8 *mdlData, const u8 *shaderData, const u8 *texData, int skipTexList) {
  const MdsMatTopHeader *header = reinterpret_cast<const MdsMatTopHeader *>(matData);
  const MdsMatTechnique *techniques = reinterpret_cast<const MdsMatTechnique *>(matData + header->unknown28);
  initMdlInfo(mdlData, matRes);
  matRes->unknown08 = texData;
  matRes->unknown10 = matData;
  matRes->m_mdsMatTechnique = techniques;
  matRes->unknown78 = matData;
  matRes->unknown28 = reinterpret_cast<const MdsMatInfoHeader *>(matData + header->unknown00);
  if (header->unknown20 != 0) {
    matRes->unknown40 = reinterpret_cast<const unknown010 *>(matData + header->unknown20);
  }
  DrResMdoMat *names = matRes->m_materialRes;
  const MdsMatInfoHeader *infos = matRes->unknown28;
  for (int i = 0; i < matRes->unknown30; i++) {
    names->setName(reinterpret_cast<const char *>(matRes->unknown10 + infos->unknown00));
    names++;
    infos++;
  }
  if (header->unknown14 != 0) {
    matRes->unknown38 = reinterpret_cast<const f32 *>(matRes->unknown10 + header->unknown10);
  }
  if (header->unknown34 != 0) {
    matRes->unknown128->unknown00 = matData + header->unknown34;
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_1) {
    resetDispCallRes(matData, header->unknown4c, matRes);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_2) {
    resetFurShaderRes(matData, header->unknown50, matRes);
  }
  resetNodeAnmWrkRes(mdlData, matRes);
  resetBillMdlInfo(matRes, mdlData, true);
  if (skipTexList == 0 && matRes->unknownf0 != 0) {
    matRes->m_drResMdoTexList->changeMemTexList(matRes->unknown08);
  }
  if (header->unknown44 & MdsMatTopHeader::FLAG_UNKNOWN_3) {
    matRes->unknown48 = matData + reinterpret_cast<const unknown718 *>(matData + header->unknown54)->unknown00;
  }
  if (matRes->m_drShdMdoDecShdObj != nullptr) {
    matRes->m_drShdMdoDecShdObj->changeMemShader(shaderData, matData, techniques);
  }
}

int DrMdoMat::getDispCallRes(const u8 *data, u32 offset, u8 *work, MdoWrkMatRes *matRes) {
  const unknown704 *table = reinterpret_cast<const unknown704 *>(data + offset);
  if (work != nullptr) {
    unknown703 *dispCall = reinterpret_cast<unknown703 *>(work);
    dispCall->unknown00 = table->unknown00;
    dispCall->m_mdsMatDispCCData = reinterpret_cast<const MdsMatDispCCData *>(data + table->unknown04);
    dispCall->m_mdoWrkDispCallTemp = reinterpret_cast<_MdoWrkDispCallTemp *>(work + sizeof(unknown703));
    memset(dispCall->m_mdoWrkDispCallTemp, 0, static_cast<u64>(table->unknown00) * 8);
    matRes->unknown130 = dispCall;
  }
  return table->unknown00 * 8 + sizeof(unknown703);
}

void DrMdoMat::resetDispCallRes(const u8 *data, u32 offset, MdoWrkMatRes *matRes) {
  const unknown704 *table = reinterpret_cast<const unknown704 *>(data + offset);
  matRes->unknown130->m_mdsMatDispCCData = reinterpret_cast<const MdsMatDispCCData *>(data + table->unknown04);
}

// One allocation holds the work (0x180 bytes), the texture table, the material bit table, the uniform array and the samplers, each part aligned to 32 bytes (0x71007f8388).
// The game computes the sizes twice: once for the allocation and once to place the parts. The allocation size is a signed int (sxtw), hence the int sampler count.
void DrMdoMat::initMpfMaterial(const u8 *matData, const u8 *vertexData, const u8 *mdlData, const u8 *texData, bool isStm) {
  const MdsMpfMatTopHeader *header = reinterpret_cast<const MdsMpfMatTopHeader *>(matData);
  int texCount = 0;
  int size = 0x180;
  if (texData != nullptr) {
    texCount = DrResMdoTexList::calcTextureMax(texData);
    size = texCount * 8 + 0x180;
  }
  size = unknown990<32>(size);
  size += (header->unknown04 / 32 + 1) * 4;
  size = unknown990<32>(size);
  if (header->unknown14 != 0) {
    size += 0x28;
  }
  int samplerCount = header->unknown04;
  if (samplerCount == 0) {
    samplerCount = reinterpret_cast<const unknown022 *>(mdlData)->unknown20;
  }
  void *block = mtl::MemManager::allocate(m_drMan->unknown14, size + samplerCount * 0x20, 0x10, false, "no name", 0);
  u8 *work = static_cast<u8 *>(block);
  unknown30 = static_cast<MdoWrkMatRes *>(block);
  memset(unknown30, 0, sizeof(MdoWrkMatRes));
  unknown30->unknown10 = matData;
  unknown30->unknown00 = vertexData;
  unknown30->unknown08 = texData;
  unknown30->unknownf0 = texCount;
  unknown30->unknown30 = header->unknown04;
  unknown30->unknown34 = header->unknown0c;
  unknown30->unknown28_1 = reinterpret_cast<const MdsMpfMatInfoHeader *>(matData + header->unknown00);
  size = sizeof(MdoWrkMatRes);
  if (unknown30->unknownf0 != 0) {
    unknown30->unknowne8 = static_cast<grlib::CGLibTextureBuffer **>(static_cast<void *>(work + sizeof(MdoWrkMatRes)));
    size = unknown30->unknownf0 * 8 + sizeof(MdoWrkMatRes);
    if (isStm) {
      unknown30->m_drResMdoTexList = new (m_drMan->unknown10) DrResMdoTexList(unknown30->unknown08);
      for (s32 i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
        unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getTexObj(i);
      }
    } else {
      for (s32 i = 0; i < unknown30->unknownf0; i++) {
        unknown30->unknowne8[i] = m_drMan->m_drPixlMan->getDammyTexObj();
      }
    }
  }
  size = unknown990<32>(size);
  unknown30->unknown108 = static_cast<u32 *>(static_cast<void *>(work + size));
  size += (header->unknown04 / 32 + 1) * 4;
  size = unknown990<32>(size);
  if (header->unknown14 != 0) {
    unknown30->unknown90 = static_cast<grlib::CGLibDblUniformArray *>(static_cast<void *>(work + size));
    size += 0x28;
    DrShdUniformBlockMan::createUniformMpfMaterialObj(unknown30->unknown90, header);
  }
  if (samplerCount != 0) {
    unknown30->m_drResMpfSampler = static_cast<DrResMpfSampler *>(static_cast<void *>(work + size));
    for (u32 i = 0; i < samplerCount; i++) {
      // Ruling 2: the game loads the material info pointer before the sampler address (0x71007f86b4); inline the call form puts the sampler address first.
      const MdsMpfMatInfoHeader *info = &unknown30->unknown28_1[i];
      new (&unknown30->m_drResMpfSampler[i]) DrResMpfSampler(info);
    }
  }
  initMdlInfo(mdlData, unknown30);
  if (isStm) {
    unknown30->m_drResMdoVertex = new (m_drMan->unknown10) DrResMdoVertex(unknown30->unknown00);
  }
}

void DrMdoMat::setupResource(bool isStm) {
  if (unknown30 == nullptr) {
    return;
  }
  const MdsMatTopHeader *matHeader = reinterpret_cast<const MdsMatTopHeader *>(unknown30->unknown10);
  if (unknown30->unknown120 != nullptr && unknown30->unknown120->unknown00 != 0) {
    grlib::CGLibUniformArray<grlib::CGLibOneUniformBlock> *uniforms = unknown30->unknown120_1->unknown08;
    for (u32 i = 0; i < uniforms->unknown08; i++) {
      (*uniforms)[i].updateData();
    }
  }
  if (matHeader->unknown5c != 0) {
    unknown30->m_drResMdoSampler = m_drMan->m_drMdlMan->m_drMdoSamplerMan->createSamplerObj(unknown30->unknown10 + matHeader->unknown5c);
  }
  if (isStm) {
    return;
  }
  if (unknown30->unknown00 != nullptr) {
    unknown30->m_drResMdoVertex = m_drMan->m_drMdlMan->m_drMdoVertexMan->createVertexObj(unknown30->unknown00);
  }
  const unknown789 *modelHeader = reinterpret_cast<const unknown789 *>(unknown50);
  if (modelHeader->unknown18 != 0) {
    u32 size = DrShdMdoExtTblObj::getDecWorkSize(matHeader->unknown08, reinterpret_cast<const u8 *>(modelHeader) + modelHeader->unknown18) + 0x10;
    unknown30->m_drShdMdoExtTblObj = static_cast<DrShdMdoExtTblObj *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0));
    const MdsMatTechnique *technique = reinterpret_cast<const MdsMatTechnique *>(unknown30->unknown10 + matHeader->unknown28);
    unknown30->m_drShdMdoDecShdObj = m_drMan->m_drShdMan->m_drShdMdoMan->createShaderObj(static_cast<const u8 *>(unknown50) + modelHeader->unknown18, unknown30->unknown10, technique);
    unknown30->m_drShdMdoExtTblObj->setDecObj(unknown30->m_drShdMdoDecShdObj,
                                              reinterpret_cast<u8 *>(unknown30->m_drShdMdoExtTblObj + 1),
                                              unknown30->unknown10,
                                              matHeader->unknown08,
                                              technique,
                                              static_cast<const u8 *>(unknown50) + modelHeader->unknown18);
  }
}

void DrMdoMat::oneTextureStream() {
  if ((unknownfc & (unknown027_0 | unknown027_1)) != (unknown027_0 | unknown027_1)) {
    return;
  }
  if (unknown30->m_drResMdoTexList == nullptr) {
    return;
  }
  if (((static_cast<f32>(unknownec) / static_cast<f32>(m_drMan->unknown5b8->unknown30) >= 0.01f && unknowne4 >= 0.1f) || (unknownfc & unknown027_2)) && !m_drMan->m_mdlHeightTexSkip &&
      !m_drMan->m_heightTexSkip) {
    unknown30->m_drResMdoTexList->callStmRead(2);
  } else if (0.007f <= unknowne4 || (unknownfc & unknown027_17)) {
    unknown30->m_drResMdoTexList->callStmRead(1);
  }
  u32 state = unknown30->m_drResMdoTexList->unknown70;
  if (!(state & 1)) {
    if ((state & 2) && !(unknownfc & unknown027_5)) {
      unknownfc |= unknown027_5;
      for (s32 i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
        unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getStmTexObj(i);
      }
      m_disp &= ~0x60;
    }
  } else if (unknownfc & unknown027_5) {
    unknownfc &= ~unknown027_5;
    if (unknown30->m_drResMdoTexList != nullptr) {
      for (s32 i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
        unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getTexObj(i);
      }
      m_disp &= ~0x60;
    }
  }
  if (!(state & 4)) {
    if (unknownfc & unknown027_13) {
      unknownfc &= ~unknown027_13;
      m_disp &= ~0x60;
    }
  } else if (!(unknownfc & unknown027_13)) {
    unknownfc |= unknown027_13;
    m_disp &= ~0x60;
  }
}

void DrMdoMat::updateMatFstCallBack() {
  const unknown010 *callBack = unknown30->unknown40;
  if (callBack == nullptr) {
    return;
  }
  s32 count = callBack->unknown14;
  if (count == 0) {
    return;
  }
  const unknown011 *calls = reinterpret_cast<const unknown011 *>(unknown30->unknown10 + callBack->unknown00);
  const unknown012 *entry = reinterpret_cast<const unknown012 *>(unknown30->unknown10 + callBack->unknown10);
  for (s32 i = 0; i < count; i++, entry++) {
    const MdsMatInfoHeader *header = &unknown30->unknown28[entry->unknown00];
    u32 num = entry->unknown04;
    if (num != 0) {
      const unknown011 *call = &calls[entry->unknown06];
      for (u32 j = 0; j < num; j++, call++) {
        (this->*s_pCallFstMatVal[call->unknown00])(header, call->unknown02, entry->unknown00);
      }
    }
  }
}

void DrMdoMat::updateMatCallBack(const u32 *flags) {
  const unknown010 *callBack = unknown30->unknown40;
  if (callBack == nullptr) {
    return;
  }
  s32 count = callBack->unknown0c;
  if (count == 0) {
    return;
  }
  const unknown011 *calls = reinterpret_cast<const unknown011 *>(unknown30->unknown10 + callBack->unknown00);
  const u16 *matIndices = reinterpret_cast<const u16 *>(unknown30->unknown10 + callBack->unknown08);
  for (s32 i = 0; i < count; i++) {
    u16 matIndex = matIndices[i];
    if (ML_BIT_TEST(flags, matIndex)) {
      const MdsMatInfoHeader *header = &unknown30->unknown28[matIndex];
      u32 num = header->unknown5a;
      if (num != 0) {
        const unknown011 *call = &calls[unknown30->unknown28[matIndex].unknown58];
        for (u32 j = 0; j < num; j++, call++) {
          (this->*s_pCallMatVal[call->unknown00])(header, call->unknown02, matIndices[i]);
        }
      }
    }
  }
}

bool DrMdoMat::checkCallBackParam(_MdoWrkDispCallTemp *temp, const MdsMatDispCCData *data) {
  bool isChanged = false;
  if (data->unknown00 & 0x8f) {
    if (data->unknown00 & 0x80) {
      bool isSet = (temp->unknown00 & 0x80) != 0;
      if (temp->unknown001(0x80, isSet, (m_drMan->unknown440[0].unknown38 & 8) != 0)) {
        isChanged = true;
      }
    } else {
      for (int i = 0; i < 4; i++) {
        int bit = 1 << i;
        if (data->unknown00 & bit) {
          bool isSet = (temp->unknown00 & bit) != 0;
          if (temp->unknown001(bit, isSet, m_drMan->unknown059(i + 1))) {
            isChanged = true;
          }
          break;
        }
      }
    }
  }
  if (data->unknown00 & 0xf00) {
    for (int i = 0; i < 4; i++) {
      int bit = 0x100 << i;
      if (data->unknown00 & bit) {
        bool isSet = (temp->unknown00 & bit) != 0;
        if (temp->unknown001(bit, isSet, DrPixlMan::get()->unknown808[i] != nullptr)) {
          isChanged = true;
        }
        break;
      }
    }
  }
  if (data->unknown00 & 0x10) {
    bool isSet = (temp->unknown00 & 0x10) != 0;
    if (temp->unknown001(0x10, isSet, DrPixlMan::get()->isRefractionMap())) {
      isChanged = true;
    }
    u16 check = m_drMan->unknown120[m_drMan->unknown1c98]->unknownfc8;
    if (temp->unknown06 != check) {
      temp->unknown06 = check;
      isChanged = true;
    }
    DrPixlDeferred *deferred = DrPixlMan::get()->unknown7f0->m_drPixlDeferred;
    if (temp->unknown02 != deferred->unknown38 || temp->unknown04 != deferred->unknown3a) {
      temp->unknown02 = deferred->unknown38;
      temp->unknown04 = deferred->unknown3a;
      isChanged = true;
    }
  } else if (data->unknown00 & 0x20) {
    u16 check = m_drMan->unknown120[m_drMan->unknown1c98]->unknownfc8;
    DrPixlDeferred *deferred = DrPixlMan::get()->unknown7f0->m_drPixlDeferred;
    if (temp->unknown02 != deferred->unknown38 || temp->unknown04 != deferred->unknown3a || temp->unknown06 != check) {
      temp->unknown06 = check;
      temp->unknown02 = deferred->unknown38;
      temp->unknown04 = deferred->unknown3a;
      isChanged = true;
    }
  } else if (data->unknown00 & 0x40) {
    u16 check = m_drMan->unknown120[m_drMan->unknown1c98]->unknownfc8;
    if (temp->unknown06 != check) {
      temp->unknown06 = check;
      isChanged = true;
    }
  }
  return isChanged;
}

void DrMdoMat::updateDispCall() {
  unknown703 *dispCall = unknown30->unknown130;
  if (dispCall != nullptr && dispCall->unknown00 > 0) {
    _MdoWrkDispCallTemp *temp = dispCall->m_mdoWrkDispCallTemp;
    const MdsMatDispCCData *data = dispCall->m_mdsMatDispCCData;
    for (s32 i = 0; i < dispCall->unknown00; i++, data++, temp++) {
      if (checkCallBackParam(temp, data)) {
        m_disp &= ~0x60;
      }
    }
  }
}

bool DrMdoMat::updateDispEnvCall(MdoWrkMatRes *matRes) {
  unknown703 *dispCall = matRes->unknown130;
  if (dispCall == nullptr || dispCall->unknown00 < 1) {
    return false;
  }
  _MdoWrkDispCallTemp *temp = dispCall->m_mdoWrkDispCallTemp;
  const MdsMatDispCCData *data = dispCall->m_mdsMatDispCCData;
  s32 i = 0;
  u8 result = 0;
  do {
    result = checkCallBackParam(temp, data) | result;
    i++;
    data++;
    temp++;
  } while (i < dispCall->unknown00);
  return result != 0;
}

void DrMdoMat::updateSeamDispCall(MdoWrkMatRes *matRes, u32 *flags, const u32 *seamFlags) {
  unknown703 *dispCall = matRes->unknown130;
  if (dispCall != nullptr && dispCall->unknown00 > 0) {
    _MdoWrkDispCallTemp *temp = dispCall->m_mdoWrkDispCallTemp;
    const MdsMatDispCCData *data = dispCall->m_mdsMatDispCCData;
    for (s32 i = 0; i < dispCall->unknown00; i++, data++, temp++) {
      if (ML_BIT_TEST(seamFlags, data->unknown04) && checkCallBackParam(temp, data)) {
        flags[data->unknown04 >> 4] |= 1 << ((data->unknown04 & 0xf) << 1);
        flags[data->unknown04 >> 4] |= 1 << (((data->unknown04 & 0xf) << 1) | 1);
      }
    }
  }
}

int DrMdoMat::getFurShaderRes(const u8 *data, u32 offset, u8 *work, MdoWrkMatRes *matRes) {
  const unknown008 *table = reinterpret_cast<const unknown008 *>(data + offset);
  if (work != nullptr) {
    unknown007 *furShader = reinterpret_cast<unknown007 *>(work);
    furShader->unknown08 = reinterpret_cast<const unknown005 *>(data + table->unknown04);
    const u16 *first = reinterpret_cast<const u16 *>(data + table->unknown00);
    furShader->unknown10 = reinterpret_cast<unknown006 *>(work + sizeof(unknown007));
    furShader->unknown00 = first;
    for (int i = 0; i < table->unknown08; i++) {
      furShader->unknown10[i].unknown00 = furShader->unknown08[i].unknown00;
      furShader->unknown10[i].unknown04 = furShader->unknown08[i].unknown00;
      furShader->unknown10[i].unknown08 = furShader->unknown08[i].unknown04;
      furShader->unknown10[i].unknown0c = furShader->unknown08[i].unknown08;
      furShader->unknown10[i].unknown10 = furShader->unknown08[i].unknown0c;
      furShader->unknown10[i].unknown14 = furShader->unknown08[i].unknown10;
    }
    matRes->unknown138 = furShader;
  }
  return table->unknown08 * sizeof(unknown006) + 0x18;
}

void DrMdoMat::resetFurShaderRes(const u8 *data, u32 offset, MdoWrkMatRes *matRes) {
  const unknown008 *table = reinterpret_cast<const unknown008 *>(data + offset);
  matRes->unknown138->unknown08 = reinterpret_cast<const unknown005 *>(data + table->unknown04);
  matRes->unknown138->unknown00 = reinterpret_cast<const u16 *>(data + table->unknown00);
}

// Inferred helpers of the uniform arrays (original names unknown): the game works through the array pointer it loads once per call, which the members of
// CGLibUniformArray do not give (getFlagWaveRes 0x71008285e0; the billboard setup of createBillMdlInfo 0x7100828888 does the same).
template <typename T> static void unknown901(grlib::CGLibUniformArray<T> *array) {
  grlib::CGLibMemHandle::free(array->unknown18);
  if (array->unknown0c != 0) {
    grlib::CGLibMemHandle::allocUniform(array->unknown18, array->unknown0c);
    array->unknown10 = array->unknown0c;
    array->unknown0c = 0;
  }
}

template <typename T> static void unknown902(grlib::CGLibUniformArray<T> *array, u32 index, int size) { array->unknown0c += (*array)[index].setupArray(size, array->unknown18, array->unknown0c); }

// 0x71008285e0, 109 instructions. `s64 uniformOffset = size;` is declared before the null test: the game sign extends the offset on the work path only, and the add of
// the size stays above the test (written inside the test, the add is sunk below it and the three first instructions are in another order).
int DrMdoMat::getFlagWaveRes(const u8 *data, u32 offset, u8 *work, MdoWrkMatRes *matRes) {
  const unknown019 *table = reinterpret_cast<const unknown019 *>(data + offset);
  u32 count = table->unknown08;
  int size = count * 4 + 0x28;
  int total = size + 0x28;
  s64 uniformOffset = size;
  if (work != nullptr) {
    unknown009 *flagWave = reinterpret_cast<unknown009 *>(work);
    flagWave->unknown08 = reinterpret_cast<const unknown705 *>(data + table->unknown04);
    flagWave->unknown00 = reinterpret_cast<const u16 *>(data + table->unknown00);
    flagWave->unknown10 = table->unknown08;
    flagWave->unknown14 = 1;
    flagWave->unknown20 = reinterpret_cast<f32 *>(work + 0x28);
    for (int i = 0; i < table->unknown08; i++) {
      flagWave->unknown20[i] = mtRandf1(0.0f, 100.0f);
    }
    flagWave->unknown18 = static_cast<grlib::CGLibUniformArray<grlib::CGLibTriUniformBlock> *>(static_cast<void *>(work + uniformOffset));
    new (flagWave->unknown18) grlib::CGLibTriUniformArray;
    flagWave->unknown18->setupArray(table->unknown08);
    flagWave->unknown18->unknown0c = 0;
    for (int i = 0; i < table->unknown08; i++) {
      flagWave->unknown18->unknown0c += 0x300;
    }
    unknown901(flagWave->unknown18);
    flagWave->unknown18->unknown0c = 0;
    for (int i = 0; i < table->unknown08; i++) {
      unknown902(flagWave->unknown18, i, 0x30);
    }
    matRes->unknown140 = flagWave;
  }
  return total;
}

// Inferred role: counts an item of a uniform array with num buffers, padded to 256 bytes; original name unknown. Used by createBillMdlInfo
// (0x7100828888) for the one buffer and the two buffer arrays; with the two statements written in the loops it has 340 of 345 aligned instructions
// and two wrong branch targets.
template <int num, typename T> static void unknown903(grlib::CGLibUniformArray<T> *array, u32 size) { array->unknown0c += unknown990<256>(size) * num; }

void DrMdoMat::createBillMdlInfo(MdoWrkMatRes *matRes, u8 *work, const u8 *mdlData, int declarationNum, bool isInstance) {
  const unknown022 *header = reinterpret_cast<const unknown022 *>(mdlData);
  if (!(header->unknown00 & (unknown022::FLAG_UNKNOWN_1 | unknown022::FLAG_UNKNOWN_2))) {
    return;
  }
  const unknown714 *table = reinterpret_cast<const unknown714 *>(mdlData + header->unknown74);
  unknown712 *billboard = static_cast<unknown712 *>(static_cast<void *>(work));
  unknown724 *matrices;
  size_t offset = 0;
  if (header->unknown00 & unknown022::FLAG_UNKNOWN_1) {
    matRes->unknown120 = billboard;
    billboard->unknown10 = table->unknown04;
    billboard->unknown18 = reinterpret_cast<const unknown719 *>(mdlData + table->unknown00);
    billboard->unknown20 = reinterpret_cast<const unknown720 *>(mdlData + table->unknown08);
    billboard->unknown00 = isInstance;
    billboard->unknown08 = static_cast<grlib::CGLibUniformArray<grlib::CGLibDblUniformBlock> *>(static_cast<void *>(work + 0x28));
    new (work + 0x28) grlib::CGLibDblUniformArray;
    offset = 0x50;
  }
  if (header->unknown00 & unknown022::FLAG_UNKNOWN_2) {
    if (isInstance) {
      matRes->unknown160_1 = static_cast<unknown716 *>(static_cast<void *>(work + offset));
      matRes->unknown160_1->unknown00 = 1;
      matRes->unknown160_1->unknown10 = table->unknown14;
      matRes->unknown160_1->unknown08 = mdlData + table->unknown10;
    } else {
      matrices = static_cast<unknown724 *>(static_cast<void *>(work + offset));
      matRes->unknown160 = matrices;
      matrices->unknown08 = 0;
      matrices->unknown00 = static_cast<grlib::CGLibUniformArray<grlib::CGLibDblUniformBlock> *>(static_cast<void *>(work + offset + 0x40));
      new (work + (offset + 0x40)) grlib::CGLibDblUniformArray;
      matrices->m_drResQueryAcc = static_cast<DrResQueryAcc *>(static_cast<void *>(work + offset + 0x68));
      new (work + offset + 0x68) DrResQueryAcc;
      size_t head = offset + 0x70;
      matrices->unknown18 = table->unknown14;
      const u8 *source = mdlData + table->unknown10;
      matrices->unknown20 = static_cast<mm::Mat44 *>(static_cast<void *>(work + head));
      matrices->unknown10 = reinterpret_cast<const unknown850 *>(source);
      int next = head + table->unknown14 * sizeof(mm::Mat44);
      matrices->unknown28 = static_cast<f32 *>(static_cast<void *>(work + next));
      s32 count = table->unknown14;
      next += count * sizeof(u32);
      u32 *flags = static_cast<u32 *>(static_cast<void *>(work + next));
      s32 words = count / 32;
      matrices->unknown30 = flags;
      for (s32 i = 0; i < table->unknown14; i++, source += 0x60) {
        memcpy(&matrices->unknown20[i], source, sizeof(mm::Mat44));
        matrices->unknown28[i] = 0;
      }
      for (s32 i = 0; i <= words; i++) {
        matrices->unknown30[i] = 0;
      }
    }
  }
  if (header->unknown00 & unknown022::FLAG_UNKNOWN_1) {
    const unknown719 *entries = billboard->unknown18;
    if (isInstance) {
      unknown713 *uniforms = static_cast<unknown713 *>(static_cast<void *>(work));
      uniforms->unknown08->setupArray(table->unknown04);
      uniforms->unknown08->unknown0c = 0;
      for (s32 i = 0; i < table->unknown04; i++) {
        unknown903<1>(uniforms->unknown08, entries[i].unknown04 * 0x10);
      }
      unknown901(uniforms->unknown08);
      uniforms->unknown08->unknown0c = 0;
      for (s32 i = 0; i < table->unknown04; i++) {
        unknown902(uniforms->unknown08, i, entries[i].unknown04 * 0x10);
      }
      const unknown719 *entry = billboard->unknown18;
      for (s32 i = 0; i < table->unknown04; i++, entry++) {
        f32 *buffer = static_cast<f32 *>((*uniforms->unknown08)[i].m_mapping);
        const unknown720 *position = &matRes->unknown120->unknown20[entry->unknown00];
        for (s32 j = 0; j < entry->unknown04; j++) {
          buffer[j * 4 + 0] = position[j].x;
          buffer[j * 4 + 1] = position[j].y;
          buffer[j * 4 + 2] = position[j].z;
          buffer[j * 4 + 3] = 1.0f;
        }
      }
    } else {
      billboard->unknown08->setupArray(table->unknown04);
      billboard->unknown08->unknown0c = 0;
      for (s32 i = 0; i < table->unknown04; i++) {
        unknown903<2>(billboard->unknown08, entries[i].unknown04 * 0x10);
      }
      unknown901(billboard->unknown08);
      billboard->unknown08->unknown0c = 0;
      for (s32 i = 0; i < table->unknown04; i++) {
        unknown902(billboard->unknown08, i, entries[i].unknown04 * 0x10);
      }
    }
  }
  if ((header->unknown00 & unknown022::FLAG_UNKNOWN_2) && !isInstance) {
    matrices->unknown00->setupArray(table->unknown14);
    matrices->unknown00->unknown0c = 0;
    for (s32 i = 0; i < table->unknown14; i++) {
      matrices->unknown00->unknown0c += 0x200;
    }
    unknown901(matrices->unknown00);
    // The game clears the billboard array here (0x7100828d78), not the matrix array that the loop fills.
    billboard->unknown08->unknown0c = 0;
    for (s32 i = 0; i < table->unknown14; i++) {
      unknown902(matrices->unknown00, i, 0x10);
    }
  }
}

void DrMdoMat::releaseBaseMapSeamMat(MdoWrkMatRes *matRes) {
  MTL_SAFE_DELETE(matRes->m_drResMdoVertex);
  MTL_SAFE_DELETE(matRes->m_drResMdoTexList);
  matRes->unknowne8 = nullptr;
  if (matRes->m_drResMdoSampler != nullptr) {
    m_drMan->m_drMdlMan->m_drMdoSamplerMan->releaseSamplerSeamObj(matRes->m_drResMdoSampler);
    matRes->m_drResMdoSampler = nullptr;
  }
  MTL_SAFE_DELETE(matRes->m_drShdMdoDecShdObj);
  matRes->m_drShdMdoExtTblObj = nullptr;
  if (matRes->unknown90 != nullptr) {
    matRes->unknown90->unknown001();
    matRes->unknown90 = nullptr;
  }
  if (matRes->unknownb0 != nullptr) {
    matRes->unknownb0->unknown001();
    matRes->unknownb0 = nullptr;
  }
  if (matRes->unknownb8 != nullptr) {
    matRes->unknownb8->unknown001();
    matRes->unknownb8 = nullptr;
  }
  if (matRes->unknown120 != nullptr && matRes->unknown120->unknown08 != nullptr) {
    matRes->unknown120->unknown08->unknown001();
    matRes->unknown120->unknown08 = nullptr;
  }
}

void DrMdoMat::releaseInstMapSeamMat(MdoWrkMatRes *matRes) {
  MTL_SAFE_DELETE(matRes->m_drResMdoTexList);
  matRes->unknowne8 = nullptr;
  if (matRes->m_drResMdoSampler != nullptr) {
    m_drMan->m_drMdlMan->m_drMdoSamplerMan->releaseSamplerSeamObj(matRes->m_drResMdoSampler);
    matRes->m_drResMdoSampler = nullptr;
  }
  MTL_SAFE_DELETE(matRes->m_drShdMdoDecShdObj);
  matRes->m_drShdMdoExtTblObj = nullptr;
  if (matRes->unknown90 != nullptr) {
    matRes->unknown90->unknown001();
    matRes->unknown90 = nullptr;
  }
  if (matRes->unknownb0 != nullptr) {
    matRes->unknownb0->unknown001();
    matRes->unknownb0 = nullptr;
  }
  if (matRes->unknownb8 != nullptr) {
    matRes->unknownb8->unknown001();
    matRes->unknownb8 = nullptr;
  }
  if (matRes->unknown120_1 != nullptr && matRes->unknown120_1->unknown08 != nullptr) {
    matRes->unknown120_1->unknown08->unknown001();
    matRes->unknown120_1->unknown08 = nullptr;
  }
}

void DrMdoMat::releaseMpfMapSeamMat(MdoWrkMatRes *matRes) {
  MTL_SAFE_DELETE(matRes->m_drResMdoVertex);
  if (matRes->m_drResMpfSampler != nullptr) {
    for (u32 i = 0; i < matRes->unknown30; i++) {
      matRes->m_drResMpfSampler[i].~DrResMpfSampler();
    }
    matRes->m_drResMpfSampler = nullptr;
  }
  if (matRes->m_drResMdoSampler != nullptr) {
    m_drMan->m_drMdlMan->m_drMdoSamplerMan->releaseSamplerSeamObj(matRes->m_drResMdoSampler);
    matRes->m_drResMdoSampler = nullptr;
  }
  MTL_SAFE_DELETE(matRes->m_drResMdoTexList);
  if (matRes->unknown90 != nullptr) {
    matRes->unknown90->unknown001();
    matRes->unknown90 = nullptr;
  }
  matRes->unknowne8 = nullptr;
}

// A matrix parameter is stored in place in the float array of the material values (0x71008297ac, 0x710082a370); without the local `base`, matCall_MatxView differs in 6 instructions.
void DrMdoMat::matCall_MatxView(const MdsMatInfoHeader *header, int valueIndex, int) {
  u32 index = header->unknown40 + valueIndex;
  mm::Mat44 *value = reinterpret_cast<mm::Mat44 *>(unknown30->unknownf8 + index);
  const mm::Mat44 &base = *reinterpret_cast<const mm::Mat44 *>(unknown30->unknown38 + index);
  value->unknown009(m_drMan->m_drCalcMan->m_drCalcViewWork->unknown00, base);
}

void DrMdoMat::matCall_MatxInvView(const MdsMatInfoHeader *header, int valueIndex, int) {
  mm::Mat44 *value = reinterpret_cast<mm::Mat44 *>(unknown30->unknownf8 + (header->unknown40 + valueIndex));
  value->unknown009(*reinterpret_cast<const mm::Mat44 *>(unknown30->unknown38 + (header->unknown40 + valueIndex)), m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40);
}

void DrMdoMat::matCall_BaseColor(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  DrResMdoMat *mat = &unknown30->m_materialRes[matIndex];
  mat->unknown08.r = unknown30->unknown118->unknown00[valueIndex].r;
  mat->unknown08.g = unknown30->unknown118->unknown00[valueIndex].g;
  mat->unknown08.b = unknown30->unknown118->unknown00[valueIndex].b;
}

void DrMdoMat::matCall_BaseVal(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  DrResMdoMat *mat = &unknown30->m_materialRes[matIndex];
  mat->unknown08.r = unknown30->unknown118->unknown30[valueIndex];
  mat->unknown08.g = unknown30->unknown118->unknown30[valueIndex];
  mat->unknown08.b = unknown30->unknown118->unknown30[valueIndex];
}

void DrMdoMat::matCall_TransVal(const MdsMatInfoHeader *, int valueIndex, int matIndex) { unknown30->m_materialRes[matIndex].setAlpha(unknown30->unknown118->unknown30[valueIndex]); }

void DrMdoMat::matCall_CalcColor(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  unknown30->m_materialRes[matIndex].setColor(header->unknown0c * m_bloom, m_bloom * header->unknown10, m_bloom * header->unknown14, header->unknown18);
}

void DrMdoMat::matCall_OutLineVal(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  u32 offset = header->unknown40 + valueIndex;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 rangeEnd = postParm->unknown2cc;
  f32 rangeStart = postParm->unknown2d0;
  f32 rangeMax = rangeEnd > rangeStart ? rangeEnd : rangeStart;
  f32 range = fmaxf(rangeMax - rangeStart, 0.01f);
  f32 ratio = (unknowne4 - rangeStart) / range;
  ratio = mm::clamp(ratio, 0.0f, 1.0f);
  values[offset] = postParm->unknown2c4 * ratio;
}

void DrMdoMat::setDrMan(DrMan *drMan) { m_drMan = drMan; }

void DrMdoMat::updateAlphaCall() {
  if (unknown100 & unknown029_18) {
    unknown100 &= ~(unknown029_16 | unknown029_16 << 1);
    return;
  }
  int index = DrMan::s_nDblIdx;
  u32 flag = unknown029_16 << index;
  if (unknown100 & flag) {
    unknown100 &= ~flag;
    unknowne0 = unknownd0[index];
  }
}

bool DrMdoMat::isBloomMdl() const { return (unknownf8 & unknown028_15) != 0; }

bool DrMdoMat::isAlphaBloomMdl() const { return (unknownf8 & unknown028_16) != 0; }

u32 DrMdoMat::getVanishEffectMax() const {
  if (unknown30 == nullptr) {
    return 0;
  }
  const unknown022 *header = unknown30->unknown20;
  if (header == nullptr) {
    return 0;
  }
  if (!(header->unknown00 & unknown022::FLAG_UNKNOWN_13)) {
    return 0;
  }
  return mm::max<int>(1, header->unknown94);
}

bool DrMdoMat::isFullScreenShadowMdl() const { return (unknownf8 & unknown028_18) != 0; }

MdoWrkVanishEffect *DrMdoMat::getVanishEffectWrk(u32 index, u32 bufferIndex) {
  if (unknown30 == nullptr) {
    return nullptr;
  }
  if (unknown30->unknown20 == nullptr) {
    return nullptr;
  }
  if (unknown30->m_mdoWrkVanishEffect == nullptr) {
    return nullptr;
  }
  return &unknown30->m_mdoWrkVanishEffect[index * 3 + bufferIndex];
}

bool DrMdoMat::isVolumeMdl() const { return (unknownf8 & unknown028_17) != 0; }

void DrMdoMat::setFlagWaveOn(bool isOn) {
  if (isOn) {
    unknownfc |= unknown027_6;
  } else {
    unknownfc &= ~unknown027_6;
  }
}

void DrMdoMat::setExtraShaderSetup(const void *shader) {}

void DrMdoMat::releaseExtraShader() {}

void DrMdoMat::matCall_EmissiveTime(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  u32 offset = header->unknown40;
  f32 *value = &values[offset + valueIndex];
  const f32 *baseValue = &unknown30->unknown38[offset + valueIndex];
  const f32 *time = &values[header->unknown64 + offset];
  *value = *baseValue * *time;
}

void DrMdoMat::matCall_RgbTime(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  u32 offset = header->unknown40;
  f32 *value = &values[offset + valueIndex];
  const f32 *baseValue = &unknown30->unknown38[offset + valueIndex];
  const f32 *time = &values[header->unknown64 + offset];
  value[0] = baseValue[0] * *time;
  value[1] = baseValue[1] * *time;
  value[2] = baseValue[2] * *time;
}

void DrMdoMat::matCall_RTime(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  u32 offset = header->unknown40;
  f32 *value = &values[offset + valueIndex];
  const f32 *baseValue = &unknown30->unknown38[offset + valueIndex];
  const f32 *time = &values[header->unknown64 + offset];
  *value = *baseValue * *time;
}

void DrMdoMat::matCall_AccRgb1(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[0].r;
  value[1] = unknown30->unknown118->unknown00[0].g;
  value[2] = unknown30->unknown118->unknown00[0].b;
}

void DrMdoMat::matCall_AccRgb2(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[1].r;
  value[1] = unknown30->unknown118->unknown00[1].g;
  value[2] = unknown30->unknown118->unknown00[1].b;
}

void DrMdoMat::matCall_AccRgb3(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[2].r;
  value[1] = unknown30->unknown118->unknown00[2].g;
  value[2] = unknown30->unknown118->unknown00[2].b;
}

void DrMdoMat::matCall_AccRgb4(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[3].r;
  value[1] = unknown30->unknown118->unknown00[3].g;
  value[2] = unknown30->unknown118->unknown00[3].b;
}

void DrMdoMat::matCall_AccMulRgb1(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[0].r * value[0];
  value[1] = unknown30->unknown118->unknown00[0].g * value[1];
  value[2] = unknown30->unknown118->unknown00[0].b * value[2];
}

void DrMdoMat::matCall_AccMulRgb2(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[1].r * value[0];
  value[1] = unknown30->unknown118->unknown00[1].g * value[1];
  value[2] = unknown30->unknown118->unknown00[1].b * value[2];
}

void DrMdoMat::matCall_AccMulRgb3(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[2].r * value[0];
  value[1] = unknown30->unknown118->unknown00[2].g * value[1];
  value[2] = unknown30->unknown118->unknown00[2].b * value[2];
}

void DrMdoMat::matCall_AccMulRgb4(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown00[3].r * value[0];
  value[1] = unknown30->unknown118->unknown00[3].g * value[1];
  value[2] = unknown30->unknown118->unknown00[3].b * value[2];
}

void DrMdoMat::matCall_AccVal1(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  values[header->unknown40 + valueIndex] = unknown30->unknown118->unknown30[0];
}

void DrMdoMat::matCall_AccVal2(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  values[header->unknown40 + valueIndex] = unknown30->unknown118->unknown30[1];
}

void DrMdoMat::matCall_AccVal3(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  values[header->unknown40 + valueIndex] = unknown30->unknown118->unknown30[2];
}

void DrMdoMat::matCall_AccVal4(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  values[header->unknown40 + valueIndex] = unknown30->unknown118->unknown30[3];
}

void DrMdoMat::matCall_AccMulVal1(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown30[0] * value[0];
  value[1] = unknown30->unknown118->unknown30[0] * value[1];
  value[2] = unknown30->unknown118->unknown30[0] * value[2];
}

void DrMdoMat::matCall_AccMulVal2(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown30[1] * value[0];
  value[1] = unknown30->unknown118->unknown30[1] * value[1];
  value[2] = unknown30->unknown118->unknown30[1] * value[2];
}

void DrMdoMat::matCall_AccMulVal3(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown30[2] * value[0];
  value[1] = unknown30->unknown118->unknown30[2] * value[1];
  value[2] = unknown30->unknown118->unknown30[2] * value[2];
}

void DrMdoMat::matCall_AccMulVal4(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = unknown30->unknown118->unknown30[3] * value[0];
  value[1] = unknown30->unknown118->unknown30[3] * value[1];
  value[2] = unknown30->unknown118->unknown30[3] * value[2];
}

void DrMdoMat::matCall_WaterFog(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  const f32 *baseValue = unknown30->unknown38 + (header->unknown40 + valueIndex);
  value[0] = baseValue[0];
  value[1] = baseValue[1];
  value[2] = baseValue[2];
  value[4] = baseValue[4];
  value[5] = baseValue[5];
  value[6] = baseValue[6];
  f32 fog = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 + -0.05f;
  fog = mm::max(0.0f, fog);
  fog = fog / 0.95f;
  value[9] = mm::clamp(fog, 0.0f, 1.0f);
}

void DrMdoMat::matCall_FurShader(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  unknown007 *furShader = unknown30->unknown138;
  unknown006 *entry = &furShader->unknown10[furShader->unknown00[matIndex]];
  s32 prevCount = entry->unknown04;
  mm::Vec3 delta = m_center - m_drMan->m_drCalcMan->m_drCalcViewWork->unknown400;
  f32 distanceSq = delta.unknown005(delta);
  if (distanceSq <= entry->unknown08 * entry->unknown08) {
    f32 distance = sqrtf(distanceSq);
    f32 nearDistance = entry->unknown08 * 0.2f;
    s32 count;
    if (!(nearDistance >= distance)) {
      count = static_cast<s32>(mm::max((distance - nearDistance) / (entry->unknown08 * -0.8f) + 1.0f, 0.0f) * (entry->unknown00 + 1));
    } else {
      count = entry->unknown00;
    }
    entry->unknown04 = count;
    f32 invCount = 1.0f / count;
    mm::Vec3 length(0.0f, entry->unknown0c * entry->unknown10, 0.0f);
    mm::Vec3 scale(sqrtf(m_matrix.rows[0][0] * m_matrix.rows[0][0] + m_matrix.rows[0][1] * m_matrix.rows[0][1] + m_matrix.rows[0][2] * m_matrix.rows[0][2]),
                   sqrtf(m_matrix.rows[1][0] * m_matrix.rows[1][0] + m_matrix.rows[1][1] * m_matrix.rows[1][1] + m_matrix.rows[1][2] * m_matrix.rows[1][2]),
                   sqrtf(m_matrix.rows[2][0] * m_matrix.rows[2][0] + m_matrix.rows[2][1] * m_matrix.rows[2][1] + m_matrix.rows[2][2] * m_matrix.rows[2][2]));
    mm::Mat44 matrix = mm::Mat44::unknown036(mm::Vec3::zero);
    matrix.unknown012();
    mm::Vec3 direction = mm::unknown019(matrix, length);
    value[0] = direction.x;
    value[1] = direction.y;
    value[2] = direction.z;
    value[3] = invCount;
    value[4] = invCount * entry->unknown0c;
    value[5] = invCount * (1.0f - entry->unknown14);
  } else {
    entry->unknown04 = 0;
  }
  if (entry->unknown04 != prevCount) {
    m_disp &= ~(unknown038_5 | unknown038_6);
  }
}

void DrMdoMat::matCall_CalcBloom(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *values = unknown30->unknownf8;
  u32 offset = header->unknown40;
  f32 *value = &values[offset + valueIndex];
  const f32 *baseValue = &unknown30->unknown38[offset + valueIndex];
  *value = *baseValue * m_bloom;
}

void DrMdoMat::matCall_ToonId(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {
  f32 *value = unknown30->unknownf8 + (header->unknown40 + valueIndex);
  value[0] = value[1] / 255.0f;
}

void DrMdoMat::matCall_VolumeTest(const MdsMatInfoHeader *header, int valueIndex, int matIndex) {}

// Measured forms (1.0.0: 0x71007f937c, 397 instructions): the game inlines the release functions of the sampler, texture, vertex and shader managers and the uniform array release
// (unknown001). The billboard uniforms (unknown120) are read once into a local and, in the instance map branch, into a second local for the other view of the union (unknown120_1),
// because the game keeps the pointer in a register and clears the array pointer through it once, after the tail shared by the two loops (stride 0x38 and 0x28): reading
// `unknown30->unknown120` again after the calls reloads it and gives no shared store. The occlusion view (unknown160) is read before the matrices (unknown160) and read again after
// the store that clears their array (a null array reuses the first load). The pointer of the shader extension tables is cleared twice and the texture array pointer (unknowne8) is
// cleared in place of the texture list pointer (m_drResMdoTexList) in the game.
void DrMdoMat::releaseMat() {
  if (unknown30 == nullptr) {
    return;
  }
  if (unknown30->m_drResMpfSampler != nullptr) {
    for (u32 i = 0; i < unknown30->unknown30; i++) {
      unknown30->m_drResMpfSampler[i].~DrResMpfSampler();
    }
    unknown30->m_drResMpfSampler = nullptr;
  }
  if (unknown30->m_drResMdoSampler != nullptr) {
    m_drMan->m_drMdlMan->m_drMdoSamplerMan->releaseSamplerObj(unknown30->m_drResMdoSampler);
    unknown30->m_drResMdoSampler = nullptr;
  }
  if (unknown30->unknown98 != nullptr) {
    unknown30->unknown98->release();
    unknown30->unknown98 = nullptr;
  }
  if (unknown30->unknown90 != nullptr) {
    unknown30->unknown90->unknown001();
    unknown30->unknown90 = nullptr;
  }
  if (unknown30->unknowna0 != nullptr) {
    unknown30->unknowna0->unknown001();
    unknown30->unknowna0 = nullptr;
  }
  if (unknown30->unknowna8 != nullptr) {
    unknown30->unknowna8->unknown001();
    unknown30->unknowna8 = nullptr;
  }
  if (unknown30->unknownb0 != nullptr) {
    unknown30->unknownb0->unknown001();
    unknown30->unknownb0 = nullptr;
  }
  if (unknown30->unknownb8 != nullptr) {
    unknown30->unknownb8->unknown001();
    unknown30->unknownb8 = nullptr;
  }
  unknown712 *billboard = unknown30->unknown120;
  if (billboard != nullptr) {
    if (billboard->unknown00 == 0) {
      if (billboard->unknown08 != nullptr) {
        billboard->unknown08->unknown001();
        billboard->unknown08 = nullptr;
      }
    } else {
      unknown713 *instBillboard = unknown30->unknown120_1;
      if (instBillboard->unknown08 != nullptr) {
        instBillboard->unknown08->unknown001();
        instBillboard->unknown08 = nullptr;
      }
    }
  }
  if (unknown30->unknown140 != nullptr && unknown30->unknown140->unknown18 != nullptr) {
    unknown30->unknown140->unknown18->unknown001();
    unknown30->unknown140->unknown18 = nullptr;
  }
  unknown724 *occlusion = unknown30->unknown160;
  if (unknown30->unknown160 != nullptr && unknown30->unknown160->unknown08 == 0) {
    if (unknown30->unknown160->unknown00 != nullptr) {
      unknown30->unknown160->unknown00->unknown001();
      unknown30->unknown160->unknown00 = nullptr;
      occlusion = unknown30->unknown160;
    }
    occlusion->m_drResQueryAcc->releaseQuery();
  }
  if (unknown30->m_drShdMdoExtTblObj != nullptr) {
    mtl::MemManager::deallocate(unknown30->m_drShdMdoExtTblObj, 0, false);
    unknown30->m_drShdMdoExtTblObj = nullptr;
    unknown30->m_drShdMdoExtTblObj = nullptr;
  }
  if (unknown30->m_drResMdoTexList != nullptr) {
    m_drMan->m_drMdlMan->m_drMdoTextureMan->releaseTextureObj(unknown30->m_drResMdoTexList);
    unknown30->unknowne8 = nullptr;
  }
  if (unknown30->m_drResMdoVertex != nullptr) {
    m_drMan->m_drMdlMan->m_drMdoVertexMan->releaseVertexObj(unknown30->m_drResMdoVertex);
    unknown30->m_drResMdoVertex = nullptr;
  }
  if (unknown30->m_drShdMdoDecShdObj != nullptr) {
    m_drMan->m_drShdMan->m_drShdMdoMan->releaseShaderObj(unknown30->m_drShdMdoDecShdObj);
    unknown30->m_drShdMdoDecShdObj = nullptr;
  }
  MTL_SAFE_FREE(unknown30);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: writes a position to three floats of the billboard uniforms. User: updateBillTbl (0x710080971c, 172 instructions). Written out in both arms, the loads and stores are paired differently
// (167 aligned instructions, 7 blocks).
static void writeBillPosition(f32 &x, f32 &y, f32 &z, const mm::Vec3 &value) {
  x = value.x;
  y = value.y;
  z = value.z;
}

void DrMdoMat::updateBillTbl() {
  unknown712 *bill = unknown30->unknown120;
  if (bill != nullptr && bill->unknown10 != 0) {
    const mm::Mat44 *matrices = unknown60[DrMan::s_nDblMemIdx];
    mm::Vec3 axis = mm::unknown019(m_matrix, mm::Vec3(0.0f, 0.0f, 1.0f));
    f32 scale = axis.unknown007();
    const unknown719 *entry = bill->unknown18;
    for (int i = 0, count = bill->unknown10; i < count; i++, entry++) {
      f32 *work = static_cast<f32 *>((*bill->unknown08)[i].getBuff());
      const unknown720 *positions = &bill->unknown20[entry->unknown00];
      for (int j = 0; j < entry->unknown04; j++) {
        const unknown720 &position = positions[j];
        int index = j * 4;
        if (position.unknown0e & 1) {
          mm::Vec3 point = matrices[position.unknown0c].unknown023(position);
          writeBillPosition(work[index], work[index + 1], work[index + 2], point);
          f32 &radius = work[index + 3];
          mm::Vec3 axis = mm::unknown019(matrices[position.unknown0c], mm::Vec3(0.0f, 0.0f, 1.0f));
          radius = scale * axis.unknown007();
        } else {
          writeBillPosition(work[index], work[index + 1], work[index + 2], position);
          work[index + 3] = scale;
        }
      }
      (*bill->unknown08)[i].updateData();
    }
  }
}

// The colour tables are written as u32 bit patterns and the chain unknown30->unknown110 is read again in each block: with f32/Col4 stores (or
// a local for the chain) clang fully unrolls the 16-entry loops (98 instructions against 66); the u32 words keep them rolled like the game
// (0x7100828dec). The `current` local before the header copy is measured: without it the copy swaps x8/x9 (66 = 66, 14 rows).
void DrMdoMat::setupAvatarTbl(const MdsMatTopHeader *header) {
  if (unknown30->unknown110 == nullptr) {
    return;
  }
  if (unknown30->unknown110->unknown40 != nullptr) {
    u32 *words = static_cast<u32 *>(unknown30->unknown110->unknown40->m_mapping);
    for (int i = 0; i < 16; i++) {
      words[i * 4] = 0x3f000000;
      words[i * 4 + 1] = 0x3f000000;
      words[i * 4 + 2] = 0x3f000000;
      words[i * 4 + 3] = 0x3f800000;
    }
    words[4] = 0x3f3db22d;
    words[5] = 0x3f2a7efa;
    words[6] = 0x3f0d4fdf;
    words[7] = 0x3f800000;
    words[8] = 0x3eac8b44;
    words[9] = 0x3eac8b44;
    words[10] = 0x3eac8b44;
    words[11] = 0x3f800000;
    if (header->unknown40 & MdsMatTopHeader::AVATAR_FLAG_UNKNOWN_2) {
      unknown023 *current = unknown30->unknown110;
      const u8 *base = reinterpret_cast<const u8 *>(header);
      const u32 *source = reinterpret_cast<const u32 *>(base + header->unknown48);
      u32 *destination = static_cast<u32 *>(current->unknown40->m_mapping);
      destination[0] = source[0];
      destination[1] = source[1];
      destination[2] = source[2];
      destination[3] = source[3];
    }
  }
  if (unknown30->unknown110->unknown48 != nullptr) {
    u32 *words = static_cast<u32 *>(unknown30->unknown110->unknown48->m_mapping);
    for (int i = 0; i < 16; i++) {
      words[i * 4] = 0x3f000000;
      words[i * 4 + 1] = 0x3f000000;
      words[i * 4 + 2] = 0x3f000000;
      words[i * 4 + 3] = 0x3f800000;
    }
  }
}

void DrMdoMat::updateAvatarTbl() {
  unknown023 *avatar = unknown30->unknown110;
  if (avatar == nullptr) {
    return;
  }
  if (avatar->unknown40 != nullptr) {
    DrResMdoUniformBlock::getAVACharUniformBlockSize();
    avatar->unknown40->updateData();
  }
  if (avatar->unknown48 != nullptr) {
    mm::Col4 *colors = static_cast<mm::Col4 *>(avatar->unknown48->m_mapping);
    for (int i = 0; i < 4; i++) {
      colors[i].a = !avatar->m_avatarDollMat ? 1.0f : 0.0f;
    }
    for (int i = 4; i < 6; i++) {
      // Named r, g, b (decision 61): `*=` 8 differing rows, `x = x * m_bloom` 3, helpers by reference 8 and 3, a Col3 copy 64 of 70 instructions (0x7100809604).
      f32 r = colors[i].r * m_bloom;
      colors[i].r = r;
      f32 g = colors[i].g * m_bloom;
      colors[i].g = g;
      f32 b = colors[i].b * m_bloom;
      colors[i].b = b;
      colors[i].a = !avatar->m_avatarDollMat ? 1.0f : 0.0f;
    }
    avatar->unknown48->updateData();
  }
}

void DrMdoMat::updateFlagWaveTbl() {
  unknown009 *flagWave = unknown30->unknown140;
  if (flagWave == nullptr || (unknown168 & 0x400)) {
    return;
  }
  unknown168 |= 0x400;
  flagWave = unknown30->unknown140;
  if (flagWave->unknown10 == 0) {
    return;
  }
  f32 frameTime = m_frameSpd * m_drMan->unknown1c8c;
  f32 time = frameTime * 0.033333335f;
  for (u32 i = 0; i < static_cast<u32>(flagWave->unknown10); i++) {
    f32 *buff = static_cast<f32 *>((*flagWave->unknown18)[i].getBuff());
    f32 random = flagWave->unknown20[i];
    const unknown705 *data = &flagWave->unknown08[i];
    flagWave->unknown20[i] = time + random;
    f32 base = data->unknown08 * mm::DEG_TO_RAD;
    f32 angle = base + sinf(random * 0.1f) * 0.01f;
    f32 cosine = cosf(angle);
    f32 sine = sinf(angle);
    f32 width = data->unknown04;
    f32 height = data->unknown00;
    f32 quarter = height * 0.25f;
    f32 cosWidth = cosine * width;
    f32 slope = random * height;
    f32 offset = random * quarter;
    f32 sinWidth = sine * width;
    buff[0] = cosWidth;
    buff[1] = -sinWidth;
    buff[4] = cosWidth;
    buff[5] = sinWidth;
    buff[6] = slope;
    buff[2] = offset;
    buff[3] = 0.0f;
    buff[7] = (unknownfc & 0x40) ? data->unknown0c[0] : 0.0f;
    buff[8] = data->unknown0c[1];
    buff[9] = data->unknown0c[2];
    buff[10] = data->unknown0c[3];
    buff[11] = 0.0f;
    if (flagWave->unknown14) {
      memcpy((*flagWave->unknown18)[i].getOldBuff(), buff, 0x30);
      flagWave->unknown14 = 0;
    }
    (*flagWave->unknown18)[i].updateData();
  }
}

// Inferred role: frames left of the weather transition after this frame; original name unknown.
inline const f32 &unknown865(unknown717 *timer, s32 weather, const DrPixlPostParm *postParm, f32 frameSpd, const DrMan *drMan) {
  if (timer->unknown0c == weather) {
    timer->unknown08 -= frameSpd * drMan->unknown1c8c;
    if (timer->unknown08 < 0.0f) {
      timer->unknown08 = 0.0f;
      timer->unknown0c = weather;
      return timer->unknown08;
    }
  } else {
    timer->unknown08 = postParm->getWeatherFrame();
    timer->unknown0c = weather;
    return timer->unknown08;
  }
  timer->unknown0c = weather;
  return timer->unknown08;
}

// Inferred role: value of the timer keys at a time of day; original name unknown.
inline f32 unknown867(const u8 *data, const unknown862 &entry, s32 weather, const f32 &time) {
  const unknown863 *lists = reinterpret_cast<const unknown863 *>(data + entry.unknown10);
  const s32 listCount = entry.unknown0c;
  const unknown863 *list = lists;
  if (weather != 0) {
    for (int i = 0; i < listCount; i++) {
      if (lists[i].unknown00 & (1 << weather)) {
        list = &lists[i];
        break;
      }
    }
  }
  const s32 count = list->unknown04;
  const unknown864 *keys = reinterpret_cast<const unknown864 *>(data + list->unknown08);
  const unknown864 *key = keys;
  const unknown864 *prev = &keys[count - 1];
  f32 now = time;
  if (time < keys[0].unknown08) {
    key = &keys[count - 1];
    prev = key - 1;
    now = time + 1.0f;
  } else if (time >= keys[count - 1].unknown08) {
    key = &keys[count - 1];
    prev = key - 1;
  } else {
    for (s32 i = 1; i < count; i++) {
      if (keys[i].unknown08 >= time) {
        s32 index = count - 1;
        if (i != 1) {
          index = i - 2;
          key = &keys[i - 1];
        }
        prev = &keys[index];
        break;
      }
    }
  }
  const f32 elapsed = now - key->unknown08;
  f32 value;
  if (key->unknown04 > elapsed) {
    const f32 ratio = elapsed / key->unknown04;
    value = ratio * key->unknown00 + (1.0f - ratio) * prev->unknown00;
  } else {
    value = key->unknown00;
  }
  return value;
}

// Inferred role: the share of the way to the new value taken this frame; original name unknown.
inline f32 unknown869(const f32 &remain) {
  f32 blend = 1.0f;
  if (remain != 0.0f) {
    blend = 1.0f / remain;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
  }
  return blend;
}

void DrMdoMat::updateTimerCalc(const u32 *flags) {
  unknown717 *timer = unknown30->unknown128;
  if (timer == nullptr) {
    return;
  }
  const DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  const f32 time = m_drMan->m_timerVal;
  const s32 weather = postParm->m_weather;
  const f32 &remain = unknown865(timer, weather, postParm, m_frameSpd, m_drMan);
  const f32 blend = unknown869(remain);
  const unknown861 *table = reinterpret_cast<const unknown861 *>(timer->unknown00);
  const s32 count = table->unknown00;
  if (count <= 0) {
    return;
  }
  const unknown862 *entries = reinterpret_cast<const unknown862 *>(unknown30->unknown10 + table->unknown04);
  const unknown862 *entry = entries;
  for (int i = 0; i < count; i++, entry++) {
    const u32 matIndex = entry->unknown04;
    if (ML_BIT_TEST(flags, matIndex)) {
      const MdsMatInfoHeader &info = unknown30->unknown28[matIndex];
      f32 *values = unknown30->unknownf8 + (info.unknown40 + entry->unknown08);
      f32 value = unknown867(unknown30->unknown10, *entry, weather, time);
      if (remain != 0.0f) {
        value = *values + blend * (value - *values);
      }
      *values = value;
      if (info.unknown08 != 0) {
        DrResMdoMat &mat = unknown30->m_materialRes[entry->unknown04];
        if (info.unknown08 & 1) {
          mat.unknown08.r = value * info.unknown0c;
          mat.unknown08.g = value * info.unknown10;
          mat.unknown08.b = value * info.unknown14;
        }
        if (info.unknown08 & 2) {
          mat.setAlpha(value * info.unknown18);
        }
      }
    }
  }
}

// A shared helper for the loop body of the function above is not inlined (78 against 190 and 80 against 200 instructions).
void DrMdoMat::updateTimerCalc() {
  unknown717 *timer = unknown30->unknown128;
  if (timer == nullptr) {
    return;
  }
  const DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  const f32 time = m_drMan->m_timerVal;
  const s32 weather = postParm->m_weather;
  const f32 &remain = unknown865(timer, weather, postParm, m_frameSpd, m_drMan);
  const f32 blend = unknown869(remain);
  const unknown861 *table = reinterpret_cast<const unknown861 *>(timer->unknown00);
  const s32 count = table->unknown00;
  if (count <= 0) {
    return;
  }
  const unknown862 *entries = reinterpret_cast<const unknown862 *>(unknown30->unknown10 + table->unknown04);
  const unknown862 *entry = entries;
  for (int i = 0; i < count; i++, entry++) {
    const u32 matIndex = entry->unknown04;
    const MdsMatInfoHeader &info = unknown30->unknown28[matIndex];
    f32 *values = unknown30->unknownf8 + (info.unknown40 + entry->unknown08);
    f32 value = unknown867(unknown30->unknown10, *entry, weather, time);
    if (remain != 0.0f) {
      value = *values + blend * (value - *values);
    }
    *values = value;
    if (info.unknown08 != 0) {
      DrResMdoMat &mat = unknown30->m_materialRes[entry->unknown04];
      if (info.unknown08 & 1) {
        mat.unknown08.r = value * info.unknown0c;
        mat.unknown08.g = value * info.unknown10;
        mat.unknown08.b = value * info.unknown14;
      }
      if (info.unknown08 & 2) {
        mat.setAlpha(value * info.unknown18);
      }
    }
  }
}

void DrMdoMat::setupMpfResource() {
  if (unknown30 == nullptr) {
    return;
  }
  unknown30->m_drResMdoVertex = m_drMan->getMdlMan()->m_drMdoVertexMan->createVertexObj(unknown30->unknown00);
  if (unknown30->unknownf0 != 0) {
    unknown30->m_drResMdoTexList = m_drMan->getMdlMan()->m_drMdoTextureMan->createTextureObj(unknown30->unknown08);
    for (int i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
      unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getTexObj(i);
    }
  }
}

} // namespace ml

// The game instantiates these in this file, where the uniform block constructors and release() are out of line.
template void grlib::CGLibUniformArray<grlib::CGLibOneUniformBlock>::setupArray(u32 count);
template void grlib::CGLibUniformArray<grlib::CGLibDblUniformBlock>::setupArray(u32 count);
template void grlib::CGLibUniformArray<grlib::CGLibTriUniformBlock>::setupArray(u32 count);
