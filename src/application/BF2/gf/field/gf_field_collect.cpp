#include "gf/field/gf_field_collect.h"

#include <math.h>

#include "bdat.h"
#include "framework/reference_frame.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_field_skill.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/gimmick/gf_com_behavior_gmk.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_collection.h"
#include "gmk/gmk_manager.h"
#include "ml/rand.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/delegate.h" // IWYU pragma: keep
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {

// Inferred role: achievement statistics ids; original enum and enumerator names unknown.
enum unknown001 {
  unknown001_65 = 0x41,
  unknown001_66 = 0x42,
};

GfFieldCollect::GfFieldCollect(const GfSetupParam &param) : unknown19(false), m_GF_OBJ_HANDLE(unknown020), unknown1c0(0.0f), unknown1c4(0.0f), unknown1c8(0) { create(param); }

void GfFieldCollect::seqEnd(f32) {}

void GfFieldCollect::create(const GfSetupParam &) {
  unknown08 = &GfFieldCollect::seqEnd;
  unknown18 = true;
}

GfFieldCollect::~GfFieldCollect() {}

bool GfFieldCollect::isDropitemsEmitted() const {
  u32 count = unknown30.size();
  for (u32 i = 0; i < count; i++) {
    if (!unknown30[i].m_dropitemsEmitted) {
      return false;
    }
  }
  return true;
}

void GfFieldCollect::gevMapjump(GEV event, const MapjumpCallbackInfo &) {
  if (event == GEV_UNKNOWN_1) {
    end();
  }
}

void GfFieldCollect::end() {
  unknown30.clear();
  m_GF_OBJ_HANDLE = unknown020;
  unknown08 = &GfFieldCollect::seqEnd;
}

void GfFieldCollect::start(GF_OBJ_HANDLE *handle) {
  end();
  // The game (0x71002d5e14) loads the sequence function pointer (GOT) before the store of the handle, and stores `unknown1c0` last: of the 24
  // orders of these four stores only this one gives that schedule (the others differ in 2 to 12 rows).
  unknown19 = false;
  unknown08 = &GfFieldCollect::seqWaitDo;
  m_GF_OBJ_HANDLE = handle;
  unknown1c0 = 0.0f;
  unknown1c4 = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 4, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
}

void GfFieldCollect::createDropitemEmitter(const GfDropitemEmitter::CreateInfo &info) {
  unknown30.push_back(GfDropitemEmitter());
  unknown30.back().create(info);
}

void GfFieldCollect::dispose() {
  end();
  if (unknown18) {
    unknown18 = false;
  }
}

void GfFieldCollect::update(f32 deltaTime) {
  size_t count = get()->unknown30.size();
  for (size_t i = 0; i < count; i++) {
    get()->unknown30[i].update(deltaTime);
  }
  if (unknown08) {
    (this->*unknown08)(deltaTime);
  }
}

void GfFieldCollect::build(const GfSetupParam &param) {
  // __LINE__ must be 185 as in the original file: it is the line argument of operator new.
#line 185
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfFieldCollect(param);
}

void GfFieldCollect::destroy() {
  GfFieldCollect *collect = get();
  collect->dispose();
  delete collect;
}

void GfFieldCollect::update(const fw::UpdateInfo &info) {
  if (get() != nullptr && get()->unknown18) {
    get()->update(info.unknown04);
  }
}

// Inferred role: level of the first field skill of a blade with the id, 1 when the blade has none; original name unknown.
static u32 unknown002(const DataParamAcc &paramAcc, const u16 &skill) {
  for (u32 index = 0; index < 3; index++) {
    u32 id = paramAcc.getFieldSkill(index, false);
    if (skill == id) {
      return paramAcc.getFieldSkillLevel(index, false);
    }
  }
  return 1;
}

// Inferred role: draws whether the field skill of the blade succeeds with the chances per level of the collection point; original name unknown.
static bool unknown003(const DataParamAcc &paramAcc, const u16 &skill, const mm::mtl::FixedArray<u8, 3> &chances) {
  for (u32 index = 0; index < 3; index++) {
    u32 id = paramAcc.getFieldSkill(index, false);
    if (skill == id) {
      u32 level = paramAcc.getFieldSkillLevel(index, false);
      if (level != 0) {
        u32 chance = chances[mm::min(level, 3u) - 1];
        if (chance > static_cast<int>(ml::mtRandf1() * 100.0f)) {
          return true;
        }
      }
    }
  }
  return false;
}

void GfFieldCollect::seqWaitDo(f32 deltaTime) {
  unknown1c0 += deltaTime;
  if (unknown1c0 < unknown1c4) {
    return;
  }
  unknown08 = &GfFieldCollect::seqWaitUIEnd;
  {
    GfObjAcc acc(get()->m_GF_OBJ_HANDLE);
    GfComBehaviorGmk *behavior = acc.getObj()->getComponent<GfComBehaviorGmk>();
    if (behavior != nullptr) {
      behavior->disposeMenuObj();
    }
  }
  gmk::AGmkBase *gmk = gmk::getBindedGmkInst(m_GF_OBJ_HANDLE);
  if (gmk != nullptr) {
    unknown1c8 = Bdat::getValCheck(gmk->getBindedBdatFp(), "FSID", gmk->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2);
    u16 row = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_FIELD_SKILL_LIST), "RandomID", unknown1c8, gmk::BDAT_TYPE_UNKNOWN_2);
    u8 *bdat = GfDataBdat::getFP(BDAT_FLD_FIELD_SKILL_RANDOM);
    mm::mtl::FixedArray<u8, 3> chances;
    chances[0] = Bdat::getValCheck(bdat, "Level1Chance", row, gmk::BDAT_TYPE_UNKNOWN_1);
    chances[1] = Bdat::getValCheck(bdat, "Level2Chance", row, gmk::BDAT_TYPE_UNKNOWN_1);
    chances[2] = Bdat::getValCheck(bdat, "Level3Chance", row, gmk::BDAT_TYPE_UNKNOWN_1);
    unknown1d0.clear();
    mm::mtl::FixedVector<u16, 422> blades;
    GfDataBlade::getListForFieldSkill(blades);
    for (u16 blade : blades) {
      if (unknown1d0.size() > 2) {
        break;
      }
      DataParamAcc paramAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
      if (unknown003(paramAcc, unknown1c8, chances)) {
        unknown1d0.push_back(blade);
      }
    }
  }
  if (!unknown1d0.empty()) {
    GfMenuFieldSkill::StartParam param;
    // Without these stores the zero stores of the constructor come out in another order.
    param.unknown100 = nullptr;
    param.unknown08.clear();
    param.unknown00 = 0;
    for (size_t i = 0, num = unknown1d0.size(); i < num; i++) {
      u32 blade = unknown1d0[i];
      DataParamAcc paramAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
      param.unknown08.push_back({blade, unknown1c8, static_cast<u8>(unknown002(paramAcc, unknown1c8))});
    }
    param.unknown130 = 0;
    GfMenuFieldSkill::start(param);
  }
}

void GfFieldCollect::seqWaitUIEnd(f32) {
  if (GfMenuFieldSkill::isRunning()) {
    return;
  }
  unknown19 = true;
  SCOM_ACHIEV_INC::addTotalCount(unknown001_65, 1);
  SCOM_ACHIEV_INC::create(unknown001_65, 1, 0);
  SCOM_ACHIEV_INC::create(unknown001_66, 1, 0);
  unknown08 = &GfFieldCollect::seqDo;
}

void GfFieldCollect::seqDo(f32) {
  unknown08 = &GfFieldCollect::seqWaitDrop;
  GfDropitemEmitter::CreateInfo info;
  gmk::GmkCollection *collection = static_cast<gmk::GmkCollection *>(gmk::getBindedGmkInst(m_GF_OBJ_HANDLE));
  if (collection != nullptr) {
    GfObjAcc acc(get()->m_GF_OBJ_HANDLE);
    info.unknown00 = acc.getObj()->getComponent<GfComTransform>()->getPosition();
    info.unknown00.y += collection->getData()->unknown04;
    const mm::Mat44 &matrix = acc.getObj()->getComponent<GfComTransform>()->unknown001()->getSyncedWorldMatrix();
    info.unknown10 = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
    if (collection->getData()->unknown00 == 1) {
      info.unknown14 = 3.1415927f;
    } else if (collection->getData()->unknown00 == 2) {
      info.unknown14 = 1.5707964f;
    }
    u8 *collectionBdat = collection->getBindedBdatFp();
    info.unknown28 = collectionBdat;
    info.unknown30 = collection->m_createInfo.unknown18;
    info.unknown20 = gmk::toBdatF32(Bdat::getValCheck(collectionBdat, "initWaitTime", info.unknown30, gmk::BDAT_TYPE_UNKNOWN_8));
    info.unknown24 = gmk::toBdatF32(Bdat::getValCheck(collectionBdat, "initWaitTimeRand", info.unknown30, gmk::BDAT_TYPE_UNKNOWN_8));
  }
  createDropitemEmitter(info);
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA);
  f32 waitTime = Bdat::getValCheck(bdat, 0, 5, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
  f32 distance = Bdat::getValCheck(bdat, 0, 6, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
  for (u32 i = 0; i < unknown1d0.size(); i++) {
    info.unknown1c += waitTime;
    info.unknown18 = distance * (i + 1);
    createDropitemEmitter(info);
  }
}

void GfFieldCollect::seqWaitDrop(f32) {
  if (!isDropitemsEmitted()) {
    return;
  }
  gmk::GmkCollection *collection = static_cast<gmk::GmkCollection *>(gmk::getBindedGmkInst(m_GF_OBJ_HANDLE));
  if (collection != nullptr) {
    collection->disposeIcon(true);
  }
  unknown08 = &GfFieldCollect::seqEnd;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfFieldCollect>::~PtrSingleton();
template float mm::mtl::Delegate<float(float, float, float)>::staticFuncInvoker(const mm::mtl::Delegate<float(float, float, float)> *, float, float, float);
