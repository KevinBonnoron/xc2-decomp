#include "dr/dr_light_obj_global_ibl.h"

#include <math.h>
#include <string.h>

#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_global_ibl_man.h"
#include "dr/dr_man.h"
#include "dr/dr_mem_handle_allocator.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_res_use_query_obj.h"
#include "dr/irrvol.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_texture.h"
#include "mm_math/mm_math.h"
#include "mtl/alloc_handle.h"

namespace ml {
class DrPixlOccQuery;

DrLightObjGlobalIBL::DrLightObjGlobalIBL()
    : m_drGlobalIBLPack(nullptr), m_version(0), unknown10(0), unknown18(0), unknown48(0.0f), unknown50(mm::Vec3::zero), unknown60(mm::Vec3::zero), unknown70(0), unknown390(mm::Vec3::zero),
      unknown3b8(0), unknown3c0(0), unknown3c4(false) {
  unknown20.clear();
  for (int i = 0; i < SH_TERM_UNKNOWN_4; i++) {
    unknown410[i] = mm::Vec4::zero;
  }
}

DrLightObjGlobalIBL::~DrLightObjGlobalIBL() {
  for (u32 i = 0; i < unknown20.size(); i++) {
    MeshData &mesh = unknown20[i];
    mesh.m_cGLibVtxVertex.release();
    mesh.m_cGLibVtxIndex.release();
    if (mesh.m_drResUseQueryObj != nullptr) {
      delete mesh.m_drResUseQueryObj;
      mesh.m_drResUseQueryObj = nullptr;
    }
  }
}

int DrLightObjGlobalIBL::getPriority() const { return m_priority; }

void DrLightObjGlobalIBL::bindVertex(u32 index) {
  unknown70 = index;
  grlib::CGLibCtlVertex::setVertex(unknown20[index].m_cGLibVtxVertex);
}

void DrLightObjGlobalIBL::drawVertex() { unknown20[unknown70].m_cGLibVtxIndex.drawIndex(); }

void DrLightObjGlobalIBL::beginOccQuery() {
  DrPixlOccQuery *occQuery = DrMan::getIns()->m_drPixlMan->m_drPixlOccQuery;
  unknown20[unknown70].m_drResUseQueryObj->begin(occQuery);
}

void DrLightObjGlobalIBL::endOccQuery() { unknown20[unknown70].m_drResUseQueryObj->end(); }

bool DrLightObjGlobalIBL::isInRange(const mm::Vec3 &position) const {
  if (position.x < unknown50.x || position.y < unknown50.y || position.z < unknown50.z || position.x > unknown60.x || position.y > unknown60.y || position.z > unknown60.z) {
    return false;
  }
  for (const MeshData &mesh : unknown20) {
    if (position.x < mesh.unknowne0.x || position.y < mesh.unknowne0.y || position.z < mesh.unknowne0.z || position.x > mesh.unknownf0.x || position.y > mesh.unknownf0.y ||
        position.z > mesh.unknownf0.z) {
      continue;
    }
    mm::Vec3 local = mesh.unknown90.unknown023(position);
    f32 x = local.x;
    f32 y = local.y;
    f32 z = local.z;
    // 0x71007da630, 144 instructions: the cases 1 and 2 end with continue and case 3 with break; that shape gives the game's block layout and return blocks.
    switch (mesh.unknown11b) {
    case 0:
      return true;
    case 1:
      if (z >= -1.0f && z <= 1.0f && y <= 1.0f && y >= -1.0f && x <= 1.0f && x >= -1.0f) {
        return true;
      }
      continue;
    case 2:
      if (x * x + y * y + z * z < 1.0f) {
        return true;
      }
      continue;
    case 3:
      if (x * x + z * z <= 1.0f && y <= 1.0f && y >= -1.0f) {
        return true;
      }
      break;
    }
  }
  return false;
}

void DrLightObjGlobalIBL::update() {
  unknown3c0 = 0;
  for (u32 i = 0; i < unknown20.size(); i++) {
    unknown20[i].m_drResUseQueryObj->update();
    unknown3c0 += unknown20[i].m_drResUseQueryObj->m_pixel;
  }
  DrCalcViewWork *view = DrMan::getIns()->m_drCalcMan->m_drCalcViewWork;
  mm::Vec3 center((unknown50.x + unknown60.x) * 0.5f, (unknown50.y + unknown60.y) * 0.5f, (unknown50.z + unknown60.z) * 0.5f);
  bool isVisible = false;
  if (view->m_drCalcClipWorkViewPlane.clipTest(center, unknown48)) {
    for (MeshData &mesh : unknown20) {
      bool isClipped = view->m_drCalcClipWorkViewPlane.clipTest(mesh.unknown100, mesh.unknownd0);
      mesh.unknown118 = isClipped;
      isVisible = isVisible || isClipped;
      // The game computes the three differences before it squares them (0x71007da36c to 0x71007da390).
      mm::Vec3 difference = view->unknown400 - mesh.unknown100;
      f32 distance = sqrtf(difference.x * difference.x + difference.y * difference.y + difference.z * difference.z);
      f32 sine = sinf(view->unknown4c4 * 0.5f);
      f32 aspect = sine * view->unknown4c0;
      f32 margin = sqrtf(aspect * aspect + 1.0f + sine * sine);
      // The game multiplies by the view distance (fmul at 0x71007da408) before it loads the radius of the mesh (ldr at 0x71007da40c).
      f32 reach = margin * view->unknown4c8;
      mesh.unknown119 = mesh.unknown118 && distance <= mesh.unknownd0 + reach + 0.01f;
    }
  }
  unknown3c4 = isVisible;
  for (MeshData &mesh : unknown20) {
    mm::Vec3 offset = mesh.unknown100 - view->unknown400;
    mesh.unknown140.w = offset.x * view->unknown410.x + offset.y * view->unknown410.y + offset.z * view->unknown410.z + mesh.unknownd0 + 0.01f;
  }
}

f32 DrLightObjGlobalIBL::calcSimilarity(const DrLightObjGlobalIBL &other) const {
  f32 similarity = 0.0f;
  for (int i = 0; i < SH_TERM_UNKNOWN_4; i++) {
    similarity += mm::fabs(unknown410[i].x - other.unknown410[i].x);
    similarity += mm::fabs(unknown410[i].y - other.unknown410[i].y);
    similarity += mm::fabs(unknown410[i].z - other.unknown410[i].z);
    similarity += mm::fabs(unknown410[i].w - other.unknown410[i].w);
  }
  return similarity;
}

// Inferred role: irradiance of an sh matrix towards a direction; original name unknown. The same formula as irrvol::calcIrradiance (0x71007ea56c); the game builds irrvol in the next unit
// (0x71007dad8c and after), so this unit holds its own copy, which both overloads of initializeFromBuffer inline.
static f32 unknown004(const mm::Mat44 &matrix, const mm::Vec4 &normal) {
  mm::Vec4 result;
  result.x = normal.x * matrix.rows[0][0] + normal.y * matrix.rows[1][0] + normal.z * matrix.rows[2][0] + normal.w * matrix.rows[3][0];
  result.y = normal.x * matrix.rows[0][1] + normal.y * matrix.rows[1][1] + normal.z * matrix.rows[2][1] + normal.w * matrix.rows[3][1];
  result.z = normal.x * matrix.rows[0][2] + normal.y * matrix.rows[1][2] + normal.z * matrix.rows[2][2] + normal.w * matrix.rows[3][2];
  result.w = normal.x * matrix.rows[0][3] + normal.y * matrix.rows[1][3] + normal.z * matrix.rows[2][3] + normal.w * matrix.rows[3][3];
  return normal.x * result.x + normal.y * result.y + normal.z * result.z + normal.w * result.w;
}

// Inferred role: directions the irradiance of the sh terms is evaluated for (the table of irrvol::DrIrrVolCascade::updateIrrVolByGlobalProbe, 0x71007eaacc); original name unknown.
static const mm::Vec4 unknown005[4] = {
    mm::Vec4(-0.408248f, 0.5773503f, -0.707107f, 1.0f),
    mm::Vec4(-0.408248f, 0.5773503f, 0.707107f, 1.0f),
    mm::Vec4(0.816497f, 0.5773503f, 0.0f, 1.0f),
    mm::Vec4(0.0f, -1.0f, 0.0f, 1.0f),
};

void DrLightObjGlobalIBL::initializeFromBuffer(DrMan *man, const void *buffer, const _GlobalIBLObjData *data, u32 index, DrGlobalIBLPack *pack) {
  m_drGlobalIBLPack = pack;
  m_version = 1;
  m_priority = data->unknown0c;
  unknown10 = index;
  m_textureNum = 2;
  unknown18 = data->unknown9c;
  unknown20.setAllocator(&man->unknown38);
  unknown20.resize(data->unknown9c);
  for (u32 i = 0; i < data->unknown9c; i++) {
    MeshData &mesh = unknown20[i];
    const unknown001 *meshData = unknown007<unknown001>(buffer, data->unknown98 + i * sizeof(unknown001));
    mesh.m_cGLibVtxVertex.createMemVertexBuff(&pack->m_cGLibVtlMemPool, meshData->unknown5c, meshData->unknown60 * meshData->unknown64, meshData->unknown64);
    mesh.m_cGLibVtxIndex.createMemIndexBuff(
        &pack->m_cGLibVtlMemPool, meshData->unknown68, meshData->unknown6c, GRL_PRIMITIVE_TRIANGLES, meshData->unknown70 == 2 ? GRL_INDEX_FORMAT_U16 : GRL_INDEX_FORMAT_U32);
    memcpy(&mesh.unknown50, meshData->unknown00, sizeof(mesh.unknown50));
    mesh.unknown90.unknown014(mesh.unknown50);
    mesh.unknownd0 = meshData->unknown58;
    memcpy(&mesh.unknowne0, &meshData->unknown40, sizeof(mesh.unknowne0));
    memcpy(&mesh.unknownf0, &meshData->unknown4c, sizeof(mesh.unknownf0));
    mesh.m_drResUseQueryObj = new (man->unknown10) DrResUseQueryObj();
    u8 shape = meshData->unknown75;
    mesh.unknown11b = shape;
    mm::Vec4 value = mm::Vec4::unit;
    if (shape == 3) {
      value.x = value.x * 0.95f;
      value.z = value.z * 0.95f;
    } else if (shape == 2) {
      value.x = value.x * 0.95f;
      value.y = value.y * 0.95f;
      value.z = value.z * 0.95f;
    }
    mesh.unknown120 = value;
    u8 kind = meshData->unknown74;
    mesh.unknown11a = kind;
    if (kind != 0) {
      const unknown002 *params = unknown007<unknown002>(buffer, meshData->unknown78);
      mesh.unknown11c = params->unknown00;
      mesh.unknown11d = params->unknown04 & 1;
      mm::Vec3NA extent = params->unknown14;
      mesh.unknown140 = mm::Vec4::zero;
      mesh.unknown130 = mm::Vec4::zero;
      switch (params->unknown00) {
      case 0: {
        mm::Vec4 bound(extent.x, extent.y, extent.z, 1.0f);
        mm::Vec4 inverse = mm::Vec4::unit / value;
        mm::Vec4 scale = mm::Vec4::unit / (mm::Vec4::unit - bound + mm::Vec4::unit * 0.00001f);
        mesh.unknown130 = inverse * scale;
        mesh.unknown140 = -(bound * scale);
        break;
      }
      case 1: {
        mm::Vec4 bound(extent.x, extent.y, extent.z, 1.0f);
        mm::Vec4 inverse = mm::Vec4::unit / value;
        mm::Vec4 scale = mm::Vec4::unit / (mm::Vec4::unit - bound + mm::Vec4::unit * 0.00001f);
        f32 offset = mesh.unknown11a == 1 ? 0.0f : 0.5f;
        f32 factor = mesh.unknown11a == 1 ? 1.0f : 0.5f;
        mesh.unknown130 = inverse * scale * mm::Vec4(factor, 0.5f, factor, 1.0f);
        mesh.unknown140 = scale * (mm::Vec4(offset, 0.5f, offset, 0.0f) - bound);
        break;
      }
      }
    }
    mesh.unknown150.setup(0x40);
    mesh.unknown188.setup(0xa0);
  }
  unknown48 = data->unknown40;
  memcpy(&unknown50, &data->unknown28, sizeof(unknown50));
  memcpy(&unknown60, &data->unknown34, sizeof(unknown60));
  const void *image0 = unknown007<u8>(buffer, data->unknown88);
  grlib::CGLibTexture::createTextureImagePtrs(m_texture[0], image0, data->unknown8c, true, nullptr, true);
  const void *image1 = unknown007<u8>(buffer, data->unknown90);
  grlib::CGLibTexture::createTextureImagePtrs(m_texture[1], image1, data->unknown94, false, nullptr, true);
  memcpy(&unknown390, &data->unknown00, sizeof(unknown390));
  m_additionalAmbient = data->unknown10;
  m_additionalAmbient *= data->unknown10.unknown0c;
  m_skyIntensity = data->unknown20;
  m_dirLightIntensity = data->unknown24;
  if (data->unknowna0 != 0) {
    for (int i = 0; i < 4; i++) {
      mm::Mat44 matrix;
      irrvol::convertSHMatrix(matrix, unknown007<f32>(buffer, data->unknowna0) + i * 9);
      for (int j = 0; j < 4; j++) {
        (&unknown410[j].x)[i] = unknown004(matrix, unknown005[j]);
      }
    }
  }
  memcpy(&unknown3d0, data->unknown44, sizeof(unknown3d0));
  unknown3d0.unknown012();
}

void DrLightObjGlobalIBL::initializeFromBuffer(DrMan *man, const void *buffer, const _GlobalIBL2ObjData *data, u32 index, DrGlobalIBLPack *pack) {
  m_drGlobalIBLPack = pack;
  m_version = 2;
  m_priority = data->unknown0c;
  unknown10 = index;
  m_textureNum = data->unknown8c;
  unknown18 = data->unknown9c;
  unknown20.setAllocator(&man->unknown38);
  unknown20.resize(data->unknown9c);
  for (u32 i = 0; i < data->unknown9c; i++) {
    MeshData &mesh = unknown20[i];
    const unknown001 *meshData = unknown007<unknown001>(buffer, data->unknown98 + i * sizeof(unknown001));
    mesh.m_cGLibVtxVertex.createMemVertexBuff(&pack->m_cGLibVtlMemPool, meshData->unknown5c, meshData->unknown60 * meshData->unknown64, meshData->unknown64);
    mesh.m_cGLibVtxIndex.createMemIndexBuff(
        &pack->m_cGLibVtlMemPool, meshData->unknown68, meshData->unknown6c, GRL_PRIMITIVE_TRIANGLES, meshData->unknown70 == 2 ? GRL_INDEX_FORMAT_U16 : GRL_INDEX_FORMAT_U32);
    memcpy(&mesh.unknown50, meshData->unknown00, sizeof(mesh.unknown50));
    mesh.unknown90.unknown014(mesh.unknown50);
    mesh.unknownd0 = meshData->unknown58;
    memcpy(&mesh.unknowne0, &meshData->unknown40, sizeof(mesh.unknowne0));
    memcpy(&mesh.unknownf0, &meshData->unknown4c, sizeof(mesh.unknownf0));
    mesh.unknown100 = (mesh.unknowne0 + mesh.unknownf0) * 0.5f;
    mesh.m_drResUseQueryObj = new (man->unknown10) DrResUseQueryObj();
    u8 shape = meshData->unknown75;
    mesh.unknown11b = shape;
    mm::Vec4 value = mm::Vec4::unit;
    if (shape == 3) {
      value.x = value.x * 0.95f;
      value.z = value.z * 0.95f;
    } else if (shape == 2) {
      value.x = value.x * 0.95f;
      value.y = value.y * 0.95f;
      value.z = value.z * 0.95f;
    }
    mesh.unknown120 = value;
    u8 kind = meshData->unknown74;
    mesh.unknown11a = kind;
    if (kind != 0) {
      const unknown002 *params = unknown007<unknown002>(buffer, meshData->unknown78);
      mesh.unknown11c = params->unknown00;
      mesh.unknown11d = params->unknown04 & 1;
      mm::Vec3NA extent = params->unknown14;
      mesh.unknown140 = mm::Vec4::zero;
      mesh.unknown130 = mm::Vec4::zero;
      switch (params->unknown00) {
      case 0: {
        mm::Vec4 bound(extent.x, extent.y, extent.z, 1.0f);
        mm::Vec4 inverse = mm::Vec4::unit / value;
        mm::Vec4 scale = mm::Vec4::unit / (mm::Vec4::unit - bound + mm::Vec4::unit * 0.00001f);
        mesh.unknown130 = inverse * scale;
        mesh.unknown140 = -(bound * scale);
        break;
      }
      case 1: {
        mm::Vec4 bound(extent.x, extent.y, extent.z, 1.0f);
        mm::Vec4 inverse = mm::Vec4::unit / value;
        mm::Vec4 scale = mm::Vec4::unit / (mm::Vec4::unit - bound + mm::Vec4::unit * 0.00001f);
        f32 offset = mesh.unknown11a == 1 ? 0.0f : 0.5f;
        f32 factor = mesh.unknown11a == 1 ? 1.0f : 0.5f;
        mesh.unknown130 = inverse * scale * mm::Vec4(factor, 0.5f, factor, 1.0f);
        mesh.unknown140 = scale * (mm::Vec4(offset, 0.5f, offset, 0.0f) - bound);
        break;
      }
      }
    }
    mesh.unknown150.setup(0x40);
    mesh.unknown188.setup(0xa0);
  }
  unknown48 = data->unknown40;
  memcpy(&unknown50, &data->unknown28, sizeof(unknown50));
  memcpy(&unknown60, &data->unknown34, sizeof(unknown60));
  const unknown003 *textures = unknown007<unknown003>(buffer, data->unknown88);
  for (u32 i = 0; i < data->unknown8c; i++, textures++) {
    const void *image = unknown007<u8>(buffer, textures->unknown00);
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[i], image, textures->unknown04, false, nullptr, true);
  }
  memcpy(&unknown390, &data->unknown00, sizeof(unknown390));
  m_additionalAmbient = data->unknown10;
  m_additionalAmbient *= data->unknown10.unknown0c;
  m_skyIntensity = data->unknown20;
  m_dirLightIntensity = data->unknown24;
  for (u32 i = 0; i < data->unknown8c; i++) {
    const f32 *terms = unknown007<f32>(buffer, data->unknown90) + i * SH_TERM_UNKNOWN_4 * 9;
    for (int j = 0; j < 3; j++) {
      memcpy(unknown450[i][j], terms + j * 9, sizeof(unknown450[i][j]));
      irrvol::convertSHMatrix(unknown840[i * SH_TERM_UNKNOWN_4 + j], unknown450[i][j]);
    }
  }
  for (int j = 0; j < 4; j++) {
    unknown410[j].x = unknown004(unknown840[0], unknown005[j]);
    unknown410[j].y = unknown004(unknown840[1], unknown005[j]);
    unknown410[j].z = unknown004(unknown840[2], unknown005[j]);
    unknown410[j].w = unknown004(unknown840[9], unknown005[j]);
  }
  memcpy(&unknown3d0, data->unknown44, sizeof(unknown3d0));
  unknown3d0.unknown012();
}

} // namespace ml

template void mm::mtl::Vector<ml::DrLightObjGlobalIBL *>::extend(size_t, size_t);
template void mm::mtl::Vector<ml::DrLightObjGlobalIBL *>::resize(size_t);
template void mm::mtl::Vector<ml::DrLightObjGlobalIBL::MeshData>::extend(size_t, size_t);
template void mm::mtl::Vector<ml::DrLightObjGlobalIBL::MeshData>::resize(size_t);
template void mm::mtl::Vector<ml::DrLightObjGlobalIBL::MeshData>::destroy();
