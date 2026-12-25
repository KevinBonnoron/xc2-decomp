#include "dr/dr_ibl_obj.h"

#include "dr/dr_ibl_coli_acc.h"
#include "dr/dr_man.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/cache_draw.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep
#include "mtl/alloc_handle.h"

namespace ml {

void (DrIBLObj::*DrIBLObj::s_pRenderColi[5])(const u8 *data) = {
    &DrIBLObj::render_box,
    &DrIBLObj::render_sphere,
    &DrIBLObj::render_cylinder,
    &DrIBLObj::render_notrot_box,
    &DrIBLObj::render_notrot_cylinder,
};

void DrIBLObj::initialize(DrMan *man) {
  if (unknown00->unknown00 != 0x4c424947) {
    return;
  }
  if (unknown00->unknown04 != 10000) {
    return;
  }
  unknown08 = reinterpret_cast<const unknown002 *>(reinterpret_cast<const u8 *>(unknown00) + unknown00->unknown0c);
  unknown10 = reinterpret_cast<const _IBLPrimHeader *>(reinterpret_cast<const u8 *>(unknown00) + unknown00->unknown14);
  m_envColiListTreeData = reinterpret_cast<const _EnvColiListTreeData *>(reinterpret_cast<const u8 *>(unknown00) + unknown00->unknown1c);
  unknown40 = unknown00->unknown08;
  unknown48 = new (man->unknown10) grlib::CGLibTextureBuffer[unknown40];
  unknown50 = new (man->unknown10) grlib::CGLibTextureBuffer[unknown40];
  for (u32 i = 0; i < unknown40; i++) {
    const unknown002 *entry = &unknown08[i];
    grlib::CGLibTexture::createTextureImagePtrs(unknown48[i], reinterpret_cast<const u8 *>(unknown00) + entry->unknown10, entry->unknown14, true, nullptr, true);
    grlib::CGLibTexture::createTextureImagePtrs(unknown50[i], reinterpret_cast<const u8 *>(unknown00) + entry->unknown18, entry->unknown1c, false, nullptr, true);
  }
  m_drIBLColiAcc = new (man->unknown10) DrIBLColiAcc(unknown00, man->unknown10);
  unknown58 |= 1;
}

void DrIBLObj::update() {
  unknown38 = nullptr;
  if ((unknown58 & 3) == 1 && unknown5c != 0) {
    const _IBLPrimHeader *primitive;
    if (m_drIBLColiAcc->testColi(unknown20, 2.0f, primitive)) {
      unknown38 = primitive;
    }
  }
}

DrIBLObj::DrIBLObj(const void *data)
    : unknown00(static_cast<const unknown001 *>(data)), unknown08(nullptr), unknown10(nullptr), m_envColiListTreeData(nullptr), unknown20(0.0f, 0.0f, 0.0f), unknown38(nullptr), unknown40(0),
      unknown48(nullptr), unknown50(nullptr), unknown58(0), unknown5c(1), m_drIBLColiAcc(nullptr) {}

DrIBLObj::~DrIBLObj() {
  if (m_drIBLColiAcc != nullptr) {
    delete m_drIBLColiAcc;
    m_drIBLColiAcc = nullptr;
  }
  for (u32 i = 0; i < unknown40; i++) {
    unknown48[i].release();
    unknown50[i].release();
  }
  if (unknown48 != nullptr) {
    delete[] unknown48;
    unknown48 = nullptr;
  }
  if (unknown50 != nullptr) {
    delete[] unknown50;
    unknown50 = nullptr;
  }
}

bool DrIBLObj::hasValidIBL() const { return unknown38 != nullptr; }

u32 DrIBLObj::getIBLNum() const {
  if (unknown00 != nullptr) {
    return unknown00->unknown08;
  }
  return 0;
}

int DrIBLObj::getPriority() const {
  if (unknown38 != nullptr) {
    return unknown38->unknown08;
  }
  return -1;
}

grlib::CGLibTextureBuffer *DrIBLObj::getAlbedoTexture() const {
  if (unknown38 != nullptr) {
    return &unknown48[unknown38->unknown06];
  }
  return nullptr;
}

grlib::CGLibTextureBuffer *DrIBLObj::getNormalTexture() const {
  if (unknown38 != nullptr) {
    return &unknown50[unknown38->unknown06];
  }
  return nullptr;
}

const char *DrIBLObj::getIBLName(u32 index) const {
  if (unknown08 != nullptr) {
    return reinterpret_cast<const char *>(unknown00) + unknown08[index].unknown0c;
  }
  return nullptr;
}

grlib::CGLibTextureBuffer *DrIBLObj::debug_getAlbedoTexture(u32 index) const {
  if ((unknown58 & 1) == 0) {
    return nullptr;
  }
  if (index < unknown40) {
    return unknown48 + index;
  }
  return nullptr;
}

grlib::CGLibTextureBuffer *DrIBLObj::debug_getNormalTexture(u32 index) const {
  if ((unknown58 & 1) == 0) {
    return nullptr;
  }
  if (index < unknown40) {
    return unknown50 + index;
  }
  return nullptr;
}

void DrIBLObj::debug_renderColli(bool isCurrent) {
  CacheDraw *cacheDraw = DebDraw::getCacheDraw();
  cacheDraw->setMatrix(mm::Mat44::identity);
  cacheDraw->setZComp(false);
  cacheDraw->setZWrite(false);
  const unknown001 *header = unknown00;
  for (int i = 0; i < header->unknown10; i++) {
    const _IBLPrimHeader *primitive = &unknown10[i];
    if (isCurrent && primitive == unknown38) {
      cacheDraw->setCol(mm::Col4(mm::Col3::red.r, mm::Col3::red.g, mm::Col3::red.b, 1.0f));
    } else {
      cacheDraw->setCol(mm::Col4(0.5f, 0.0f, 0.0f, 1.0f));
    }
    (this->*s_pRenderColi[primitive->unknown04])(reinterpret_cast<const u8 *>(unknown00) + primitive->unknown00);
  }
  if (unknown38 != nullptr) {
    const unknown002 *entries = unknown08;
    u32 index = unknown38->unknown06;
    cacheDraw->setCol(mm::Col4(mm::Col3::red.r, mm::Col3::red.g, mm::Col3::red.b, 1.0f));
    const unknown002 &entry = entries[index];
    mm::Vec3 position(entry.unknown00, entry.unknown04, entry.unknown08);
    cacheDraw->setMatrix(mm::Mat44::identity);
    cacheDraw->renderLine(position - mm::Vec3::unitX * 20.0f, position + mm::Vec3::unitX * 20.0f);
    cacheDraw->renderLine(position - mm::Vec3::unitY * 20.0f, position + mm::Vec3::unitY * 20.0f);
    cacheDraw->renderLine(position - mm::Vec3::unitZ * 20.0f, position + mm::Vec3::unitZ * 20.0f);
  }
  cacheDraw->setZComp(true);
}

void DrIBLObj::render_box(const u8 *data) {
  CacheDraw *cacheDraw = DebDraw::getCacheDraw();
  const unknown006 *box = reinterpret_cast<const unknown006 *>(data);
  mm::Mat44 matrix;
  matrix.unknown010(box->unknown40[0], box->unknown40[1], box->unknown40[2]);
  mm::Mat44 rotation;
  rotation.rows[0][0] = box->unknown00[0][0];
  rotation.rows[0][1] = box->unknown00[1][0];
  rotation.rows[0][2] = box->unknown00[2][0];
  rotation.rows[0][3] = box->unknown00[0][3];
  rotation.rows[1][0] = box->unknown00[0][1];
  rotation.rows[1][1] = box->unknown00[1][1];
  rotation.rows[1][2] = box->unknown00[2][1];
  rotation.rows[1][3] = box->unknown00[1][3];
  rotation.rows[2][0] = box->unknown00[0][2];
  rotation.rows[2][1] = box->unknown00[1][2];
  rotation.rows[2][2] = box->unknown00[2][2];
  rotation.rows[2][3] = box->unknown00[2][3];
  rotation.rows[3][0] = 0.0f;
  rotation.rows[3][1] = 0.0f;
  rotation.rows[3][2] = 0.0f;
  rotation.rows[3][3] = 1.0f;
  matrix.unknown009(matrix, rotation);
  matrix.unknown025(mm::Vec3(box->unknown30, box->unknown34, box->unknown38));
  cacheDraw->setMatrix(matrix);
  mm::Vec3 min = -mm::Vec3::unit;
  mm::Vec3NA max = mm::Vec3::unit;
  cacheDraw->renderCube(min, max);
}

void DrIBLObj::render_cylinder(const u8 *data) {
  CacheDraw *cacheDraw = DebDraw::getCacheDraw();
  const unknown007 *cylinder = reinterpret_cast<const unknown007 *>(data);
  mm::Mat44 matrix = mm::Mat44::identity;
  mm::Vec3 axis = cylinder->unknown00;
  matrix.rows[0][0] = axis.x;
  matrix.rows[1][0] = axis.y;
  matrix.rows[2][0] = axis.z;
  axis = cylinder->unknown10;
  matrix.rows[0][1] = axis.x;
  matrix.rows[1][1] = axis.y;
  matrix.rows[2][1] = axis.z;
  axis = cylinder->unknown20;
  matrix.rows[0][2] = axis.x;
  matrix.rows[1][2] = axis.y;
  matrix.rows[2][2] = axis.z;
  mm::Mat44 scale;
  scale.unknown010(cylinder->unknown40, cylinder->unknown44, cylinder->unknown40);
  matrix.unknown009(matrix, scale);
  matrix.unknown025(mm::Vec3(cylinder->unknown30, cylinder->unknown34, cylinder->unknown38));
  cacheDraw->setMatrix(matrix);
  cacheDraw->renderCylinder(2.0f, 1.0f, 8);
}

void DrIBLObj::render_sphere(const u8 *data) {
  CacheDraw *cacheDraw = DebDraw::getCacheDraw();
  const unknown003 *sphere = reinterpret_cast<const unknown003 *>(data);
  cacheDraw->renderSphere(mm::Vec3(sphere->unknown00, sphere->unknown04, sphere->unknown08), sphere->unknown0c, 8);
}

// The game builds the matrix as the identity copy times a scale matrix, then adds the center to the translation row: the center comes first in a Vec3
// sum read from the product's row components (1.0.0: 0x71007f0778, 122 instructions). Adding to the rows one by one, or reading the row through
// Mat44::unknown004 (a memory round trip), gives the same count or more but no `stp` of the translation and another frame.
void DrIBLObj::render_notrot_cylinder(const u8 *data) {
  CacheDraw *cacheDraw = DebDraw::getCacheDraw();
  const unknown004 *cylinder = reinterpret_cast<const unknown004 *>(data);
  mm::Mat44 matrix = mm::Mat44::identity;
  mm::Mat44 scale;
  scale.unknown010(cylinder->unknown0c, cylinder->unknown10, cylinder->unknown0c);
  matrix.unknown009(matrix, scale);
  matrix.setTrans(mm::Vec3(cylinder->unknown00, cylinder->unknown04, cylinder->unknown08) + mm::Vec3(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]));
  cacheDraw->setMatrix(matrix);
  cacheDraw->renderCylinder(2.0f, 1.0f, 8);
}

void DrIBLObj::render_notrot_box(const u8 *data) {
  CacheDraw *cacheDraw = DebDraw::getCacheDraw();
  const unknown005 *box = reinterpret_cast<const unknown005 *>(data);
  mm::Mat44 matrix = mm::Mat44::identity;
  mm::Mat44 scale;
  scale.unknown010(box->unknown10, box->unknown14, box->unknown18);
  matrix.unknown009(matrix, scale);
  matrix.setTrans(mm::Vec3(box->unknown00, box->unknown04, box->unknown08) + mm::Vec3(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]));
  cacheDraw->setMatrix(matrix);
  mm::Vec3 min = -mm::Vec3::unit;
  mm::Vec3NA max = mm::Vec3::unit;
  cacheDraw->renderCube(min, max);
}

} // namespace ml

template mm::mtl::FixedList<ml::DrIBLObj *, 32>::iterator mm::mtl::FixedList<ml::DrIBLObj *, 32>::erase(mm::mtl::FixedList<ml::DrIBLObj *, 32>::iterator);
