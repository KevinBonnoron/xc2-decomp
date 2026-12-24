#include "gmk/gmk_base.h"
#include "bdat.h"
#include "fw/fw_coli_check.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_set.h"
#include "ml/rand.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"

namespace gmk {

AGmkBase::AGmkBase() : m_createBaseInfo(), _40() {}

void AGmkBase::disposeBase() {
  m_createBaseInfo.m_ownerGmkEnemyList = nullptr;
  m_createBaseInfo.m_xform = nullptr;
  m_createBaseInfo.unknown10 = nullptr;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Forms tried without it, in Xform::toMatrix (0x71005e1b80): unknown010 on a local with the members, a Vec3 copy, reference or pointer, a helper taking the matrix to fill, and x, z, y locals.
static inline mm::Mat44 makeScaleMatrix(const mm::Vec3 &scale) {
  mm::Mat44 matrix;
  matrix.unknown007(mm::Vec3(0.0f, 0.0f, 0.0f));
  matrix.rows[0][0] = scale.x;
  matrix.rows[1][1] = scale.y;
  matrix.rows[2][2] = scale.z;
  return matrix;
}

mm::Mat44 &Xform::toMatrix(mm::Mat44 &matrix, bool isNoScale) const {
  mm::Vec3 position = unknown00;
  mm::Mat44 rotation;
  rotation.unknown011(unknown10);
  mm::Mat44 translation;
  translation.unknown007(position);
  if (isNoScale) {
    matrix = rotation * translation;
  } else {
    matrix = makeScaleMatrix(unknown20) * rotation * translation;
  }
  return matrix;
}

mm::Mat44 &AGmkBase::getMatrix(mm::Mat44 &matrix, bool isRotation) const {
  switch (m_createBaseInfo.unknown10->unknown0c) {
  case SHAPE_TYPE_UNKNOWN_0:
  case SHAPE_TYPE_UNKNOWN_1:
    matrix.unknown011(m_createBaseInfo.m_xform->unknown10);
    matrix.unknown025(m_createBaseInfo.m_xform->unknown00);
    break;
  case SHAPE_TYPE_UNKNOWN_4: {
    f32 y = 1.0f;
    f32 x = 1.0f;
    if (!isRotation) {
      x = m_createBaseInfo.m_xform->unknown20.x;
      y = m_createBaseInfo.m_xform->unknown20.y;
    }
    matrix.unknown010(x, y, x);
    mm::Mat44 rotation;
    rotation.unknown011(m_createBaseInfo.m_xform->unknown10);
    mm::Mat44 result;
    result.unknown008(matrix, rotation);
    matrix = result;
    matrix.unknown025(m_createBaseInfo.m_xform->unknown00);
    break;
  }
  default:
    matrix.unknown007(m_createBaseInfo.m_xform->unknown00);
    break;
  case SHAPE_TYPE_UNKNOWN_2:
    if (isRotation) {
      matrix.unknown011(m_createBaseInfo.m_xform->unknown10);
      matrix.unknown025(m_createBaseInfo.m_xform->unknown00);
    } else {
      f32 scale = m_createBaseInfo.m_xform->unknown20.x;
      matrix.unknown010(scale, scale, scale);
      mm::Mat44 rotation;
      rotation.unknown011(m_createBaseInfo.m_xform->unknown10);
      mm::Mat44 result;
      result.unknown008(matrix, rotation);
      matrix = result;
      matrix.unknown025(m_createBaseInfo.m_xform->unknown00);
    }
    break;
  case SHAPE_TYPE_UNKNOWN_3:
    m_createBaseInfo.m_xform->toMatrix(matrix, isRotation);
    break;
  }
  return matrix;
}

u8 *AGmkBase::getBindedBdatFp() const { return m_createBaseInfo.m_ownerGmkEnemyList->getBindedBdatFp(); }

bool AGmkBase::canCreateGameEntity() const {
  const GmkSet *set = m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet;
  if (set == nullptr) {
    return true;
  }
  return !set->m_createInfo.unknown24;
}

f32 AGmkBase::getYSnapRayLength() const {
  switch (m_createBaseInfo.unknown10->unknown0c) {
  case SHAPE_TYPE_UNKNOWN_1:
  case SHAPE_TYPE_UNKNOWN_3:
    return m_createBaseInfo.m_xform->unknown20.y;
  case SHAPE_TYPE_UNKNOWN_2:
    return m_createBaseInfo.m_xform->unknown20.x;
  case SHAPE_TYPE_UNKNOWN_4:
    return m_createBaseInfo.m_xform->unknown20.x + m_createBaseInfo.m_xform->unknown20.y;
  default:
    return 1.0f;
  }
}

mm::Vec3 &AGmkBase::getPositionInShape(mm::Vec3 &position, bool isRandom) const {
  switch (m_createBaseInfo.unknown10->unknown0c) {
  case SHAPE_TYPE_UNKNOWN_0:
  case SHAPE_TYPE_UNKNOWN_1:
    position = m_createBaseInfo.m_xform->unknown00;
    break;
  case SHAPE_TYPE_UNKNOWN_2: {
    f32 rotX = isRandom ? ml::mtRandf1(6.2831855f) : 0.0f;
    f32 rotY = ml::mtRandf1(6.2831855f);
    mm::Mat44 rotation;
    rotation.setRotXYZ(mm::Vec3(rotX, rotY, 0.0f));
    mm::Vec3 point(0.0f, 0.0f, ml::mtRandf1(0.5f));
    mm::Vec3 offset = mm::unknown019(rotation, point);
    mm::Mat44 matrix;
    getMatrix(matrix, false);
    position = matrix.unknown023(offset);
    break;
  }
  case SHAPE_TYPE_UNKNOWN_3: {
    const Xform &xform = *m_createBaseInfo.m_xform;
    f32 x = ml::mtRandf1(-xform.unknown20.x, xform.unknown20.x);
    f32 y = isRandom ? ml::mtRandf1(-xform.unknown20.y, xform.unknown20.y) * 0.5f : 0.0f;
    f32 z = ml::mtRandf1(-xform.unknown20.z, xform.unknown20.z);
    mm::Vec3 point(x * 0.5f, y, z * 0.5f);
    mm::Mat44 matrix;
    getMatrix(matrix, true);
    position = matrix.unknown023(point);
    break;
  }
  case SHAPE_TYPE_UNKNOWN_4: {
    f32 rotX = isRandom ? ml::mtRandf1(6.2831855f) : 0.0f;
    f32 rotY = ml::mtRandf1(6.2831855f);
    mm::Mat44 rotation;
    rotation.setRotXYZ(mm::Vec3(rotX, rotY, 0.0f));
    mm::Vec3 point(0.0f, 0.0f, ml::mtRandf1(0.5f));
    mm::Vec3 offset = mm::unknown019(rotation, point);
    f32 height = isRandom ? ml::mtRandf1(-m_createBaseInfo.m_xform->unknown20.y, m_createBaseInfo.m_xform->unknown20.y) : 0.0f;
    mm::Mat44 matrix;
    getMatrix(matrix, false);
    position = matrix.unknown023(mm::Vec3(offset.x, height, offset.z));
    break;
  }
  // The copy of cases 0 and 1 is written again: with the labels grouped, the game's jump table is not reached (270
  // instructions against 264; without this default, 271).
  default:
    position = m_createBaseInfo.m_xform->unknown00;
    break;
  }
  return position;
}

bool AGmkBase::getYSnapPosInShape(mm::Vec3 &position) const {
  fw::ColiCheckConfig config;
  mm::Vec3 shapePosition;
  getPositionInShape(shapePosition, false);
  shapePosition.y += m_createBaseInfo.m_xform->unknown20.y * 0.5f;
  config.unknown08 = 0.0f;
  config.unknown0c = 0.0f;
  config.unknown14 = true;
  config.unknown15 = false;
  config.unknown10 = 2;
  config.unknown04 = 0x80000020;
  config.unknown00 = 9;
  return getYSnapPos(position, shapePosition, m_createBaseInfo.m_xform->unknown20.y, config);
}

bool AGmkBase::getPositionAppliedYSnap(mm::Vec3 &result, const mm::Vec3 &position, bool isXformY) const {
  f32 halfLength = getYSnapRayLength() * 0.5f;
  fw::ColiCheckConfig config;
  mm::Vec3 start;
  start.x = position.x;
  start.y = halfLength + (isXformY ? m_createBaseInfo.m_xform->unknown00 : position).y;
  start.z = position.z;
  config.unknown08 = 0.0f;
  config.unknown0c = 0.0f;
  config.unknown15 = false;
  config.unknown14 = true;
  config.unknown10 = 2;
  config.unknown04 = 0x80000020;
  config.unknown00 = 9;
  return getYSnapPos(result, start, halfLength + halfLength, config);
}

void AGmkBase::createBase(const CreateBaseInfo &info) { m_createBaseInfo = info; }

void AGmkBase::bindToGameObj(gf::GF_OBJ_HANDLE *handle) const {
  gf::GfObjAcc acc(handle);
  acc.setUserData(gf::OBJ_USER_DATA_UNKNOWN_0, reinterpret_cast<u64>(this));
}

void AGmkBase::unbindToGameObj(gf::GF_OBJ_HANDLE *handle) const {
  if (handle == gf::unknown020) {
    return;
  }
  gf::GfObjAcc acc(handle);
  if (acc.isValid()) {
    acc.setUserData(gf::OBJ_USER_DATA_UNKNOWN_0, 0);
  }
}

int AGmkBase::findBdatRowIndex() const {
  u8 *bdat = getBindedBdatFp();
  const char *name = m_createBaseInfo.unknown10->unknown00;
  if (name[0] == '\0') {
    return -1;
  }
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  for (int id = top; id < top + count; id++) {
    const char *rowName = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "name", id, BDAT_TYPE_UNKNOWN_7));
    if (rowName != nullptr && __builtin_strcmp(rowName, name) == 0) {
      return id;
    }
  }
  return -1;
}

void AGmkBase::update(f32 deltaTime) { debugUpdateMmf(); }

void AGmkBase::debugDraw() const {
  if (!isValid()) {
    return;
  }
}

void AGmkBase::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  if (event != gf::IGfObjListener::OBJEVT_UNKNOWN_3) {
    return;
  }
  unbindToGameObj(handle);
}

} // namespace gmk
