#include "gmk/gmk_form.h"

#include "bdat.h"
#include "fw/fw_coli_check.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_party.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/scom/gf_scom_obj.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_form_impl.h" // IWYU pragma: keep
#include "gmk/gmk_form_pc.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_set.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include <math.h>

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

template bool GmkForm::create<GmkFormPcEv, GmkFormPcnpcEv>(const GmkFormPcEv &);

GmkForm::GmkForm(const CreateInfo *info) : unknown00(0) {
  for (u32 i = 0; i < MAX_UNKNOWN_6; i++) {
    unknown10[i] = mm::Vec3::zero;
    unknown70[i] = 0.0f;
  }
  if (info != nullptr) {
    create(*info);
  }
}

void GmkForm::validatePosRotY() {
  mm::Vec3 position;
  f32 rotationY;
  getPosRotY(position, rotationY, 0);
  if (unknown00 < 3) {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_SYS_BASIC_FORMATION);
    int id = Bdat::getIdTop(bdat);
    mm::Vec3 offsets[2];
    f32 rotations[2];
    offsets[0].x = toBdatF32(Bdat::getValCheck(bdat, "OffsetDr1X", id, BDAT_TYPE_UNKNOWN_8));
    offsets[0].y = 0.0f;
    offsets[0].z = toBdatF32(Bdat::getValCheck(bdat, "OffsetDr1Z", id, BDAT_TYPE_UNKNOWN_8));
    rotations[0] = toBdatF32(Bdat::getValCheck(bdat, "OffsetDr1RotY", id, BDAT_TYPE_UNKNOWN_8)) * mm::DEG_TO_RAD;
    offsets[1].x = toBdatF32(Bdat::getValCheck(bdat, "OffsetDr2X", id, BDAT_TYPE_UNKNOWN_8));
    offsets[1].y = 0.0f;
    offsets[1].z = toBdatF32(Bdat::getValCheck(bdat, "OffsetDr2Z", id, BDAT_TYPE_UNKNOWN_8));
    rotations[1] = toBdatF32(Bdat::getValCheck(bdat, "OffsetDr2RotY", id, BDAT_TYPE_UNKNOWN_8)) * mm::DEG_TO_RAD;
    mm::Mat44 matrix;
    matrix.setRotY(rotationY);
    for (u32 i = unknown00; i < 3; i++) {
      mm::Vec3 &target = unknown10[i];
      mm::Vec3 point = mm::unknown019(matrix, offsets[i - unknown00]);
      target.x = point.x + position.x;
      target.y = point.y + position.y;
      target.z = point.z + position.z;
      unknown70[i] = rotationY + rotations[i - unknown00];
    }
  }
  if (unknown00 < 6) {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_SYS_BLADE_OFFSET);
    int id = Bdat::getIdTop(bdat);
    f32 x = toBdatF32(Bdat::getValCheck(bdat, "OffsetBlX", id, BDAT_TYPE_UNKNOWN_8));
    f32 z = toBdatF32(Bdat::getValCheck(bdat, "OffsetBlZ", id, BDAT_TYPE_UNKNOWN_8));
    f32 rotation = toBdatF32(Bdat::getValCheck(bdat, "OffsetBlRotY", id, BDAT_TYPE_UNKNOWN_8)) * mm::DEG_TO_RAD;
    for (u32 i = unknown00 < 3 ? 3 : unknown00; i < 6; i++) {
      u32 driver = i - 3;
      mm::Vec3 driverPosition;
      f32 driverRotationY;
      getPosRotY(driverPosition, driverRotationY, driver);
      mm::Mat44 matrix;
      matrix.setRotY(driverRotationY);
      bool isMirror = false;
      if (i != 3) {
        mm::Vec3 direction = driverPosition - position;
        f32 length = direction.unknown007();
        if (length > 0.000001f) {
          direction *= 1.0f / length;
          isMirror = mm::unknown003(atan2f(direction.x, direction.z) - rotationY) < 0.0f;
        }
      }
      if (isMirror) {
        mm::Vec3 offset(-x, 0.0f, z);
        unknown10[i] = mm::unknown019(matrix, offset) + driverPosition;
        unknown70[i] = driverRotationY - rotation;
      } else {
        mm::Vec3 offset(x, 0.0f, z);
        unknown10[i] = mm::unknown019(matrix, offset) + driverPosition;
        unknown70[i] = driverRotationY + rotation;
      }
    }
  }
}

bool GmkForm::create(const CreateInfo &info) {
  GmkSet *set = info.m_gmkSet;
  bool isEvent = info.unknown0c;
  u32 index = info.unknown08;
  if (!isEvent) {
    const IGmkList *list = set->unknown1b8[GMK_TYPE_FORM_PC];
    if (list != nullptr && list->getInstNum() > index) {
      const GmkFormPc *formPc = static_cast<const GmkFormPc *>(list->getInst(index));
      if (formPc != nullptr && create<GmkFormPc, GmkFormPcnpc>(*formPc)) {
        validatePosRotY();
        return true;
      }
    }
  } else {
    const IGmkList *list = set->unknown1b8[GMK_TYPE_UNKNOWN_26];
    if (list != nullptr && list->getInstNum() > index) {
      const GmkFormPcEv *formPc = static_cast<const GmkFormPcEv *>(list->getInst(index));
      if (formPc != nullptr && create<GmkFormPcEv, GmkFormPcnpcEv>(*formPc)) {
        validatePosRotY();
        return true;
      }
    }
  }
  return false;
}

bool GmkForm::create(const mm::Vec3 &position, f32 rotationY) {
  unknown00 = 1;
  unknown10[0] = position;
  unknown70[0] = rotationY;
  validatePosRotY();
  return true;
}

void GmkForm::getPosRotY(mm::Vec3 &position, f32 &rotationY, u32 index) const {
  position = unknown10[index];
  rotationY = unknown70[index];
}

void GmkForm::dispose() { unknown00 = 0; }

void GmkForm::apply(f32 snapDistance) {
  for (u32 i = 0; i < 3; i++) {
    gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(i);
    if (driver != gf::unknown020) {
      gf::GfObjSetupDriver *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupDriver>(driver);
      mm::Vec3 position;
      f32 rotationY;
      getPosRotY(position, rotationY, i);
      position.y += snapDistance * 0.5f;
      mm::Vec3 snapped;
      if (fw::ColiCheck::getSnapPos(snapped, position, snapDistance, 0xffffffff)) {
        setup->unknown20 = snapped;
        setup->unknown30 = mm::Vec3(0.0f, rotationY, 0.0f);
        gf::SCOM_OBJ_WARP_POS::create(driver, setup->unknown20, setup->unknown30, false);
      } else {
        setup->unknown20 = position;
        setup->unknown30 = mm::Vec3(0.0f, rotationY, 0.0f);
      }
    }
    gf::GF_OBJ_HANDLE *blade = gf::GfGameParty::getHandleBlade(i, -1);
    if (blade != gf::unknown020) {
      gf::GfObjSetupBlade *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupBlade>(blade);
      mm::Vec3 position;
      f32 rotationY;
      getPosRotY(position, rotationY, i + 3);
      position.y += snapDistance * 0.5f;
      mm::Vec3 snapped;
      if (fw::ColiCheck::getSnapPos(snapped, position, snapDistance, 0xffffffff)) {
        setup->unknown20 = snapped;
        setup->unknown30 = mm::Vec3(0.0f, rotationY, 0.0f);
        gf::SCOM_OBJ_WARP_POS::create(blade, setup->unknown20, setup->unknown30, false);
      } else {
        setup->unknown20 = position;
        setup->unknown30 = mm::Vec3(0.0f, rotationY, 0.0f);
      }
    }
  }
}

} // namespace gmk
