#include "dr/dr_mdo_vertex_man.h"

#include "dr/dr_calc_stm_list_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_res_mdo_vertex.h"
#include "grlib/cglib_vtx_instans.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

s32 DrMdoVertexMan::s_nInstansBuffSize = 0x600000;

DrMdoVertexMan::DrMdoVertexMan() : unknown00(), unknown10(nullptr) {
  unknown10 = new (DrMan::getIns()->unknown0c) grlib::CGLibVtxInstans();
  unknown10->createInstansBuffer(s_nInstansBuffSize);
}

DrMdoVertexMan::~DrMdoVertexMan() {
  unknown00.unknown005();
  MTL_SAFE_DELETE(unknown10);
}

DrResMdoVertex *DrMdoVertexMan::createVertexObj(const u8 *resource) {
  for (DrResMdoVertex *vertex = unknown00.unknown00; vertex != nullptr; vertex = vertex->unknown08) {
    if (vertex->unknown10 == resource) {
      vertex->unknown18++;
      return vertex;
    }
  }
  DrResMdoVertex *vertex = new (DrMan::getIns()->unknown10) DrResMdoVertex(resource);
  if (vertex != nullptr) {
    unknown00.unknown004(vertex);
  }
  return vertex;
}

DrResMdoVertex *DrMdoVertexMan::createVertexObj(DrCalcStmListObj *list) {
  for (DrResMdoVertex *vertex = unknown00.unknown00; vertex != nullptr; vertex = vertex->unknown08) {
    if (reinterpret_cast<const DrCalcStmListObj *>(vertex->unknown10) == list) {
      vertex->unknown18++;
      return vertex;
    }
  }
  unknown035 *res = list->getResVertexObj();
  DrResMdoVertex *vertex = new (DrMan::getIns()->unknown10) DrResMdoVertex(res->unknown00);
  vertex->m_drCalcStmListObj = list;
  if (vertex != nullptr) {
    unknown00.unknown004(vertex);
  }
  return vertex;
}

void DrMdoVertexMan::releaseVertexObj(DrResMdoVertex *vertex) {
  int count = vertex->unknown18 - 1;
  if (vertex->unknown18 < 1) {
    count = 0;
  }
  vertex->unknown18 = count;
  if (count > 0) {
    return;
  }
  unknown00.unknown001(vertex);
  delete vertex;
}

void DrMdoVertexMan::update() {
  for (DrResMdoVertex *vertex = unknown00.unknown00; vertex != nullptr; vertex = vertex->unknown08) {
    vertex->update();
  }
}

void DrMdoVertexMan::begin() { unknown10->beginInstansBuff(); }

void DrMdoVertexMan::end() { unknown10->updateInstansBuff(); }

} // namespace ml
