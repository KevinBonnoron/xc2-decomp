#include "gf/field/gf_field_tbox.h"

#include <math.h>
#include <string.h>

#include "bdat.h"
#include "framework/reference_frame.h"
#include "framework/sound/sound_manager.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_field_skill.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/gimmick/gf_com_behavior_gmk.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_salvage.h"
#include "gmk/gmk_tbox.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"

namespace fw {
enum SoundCategory : int;
} // namespace fw

namespace gf {

GfFieldTbox::GfFieldTbox(const GfSetupParam &param)
    : unknown08(0.0f), unknown0c(0.0f), unknown10(false), unknown11(false), unknown12(false), m_GF_OBJ_HANDLE(unknown020), unknown20(-1), unknown24(false), unknown28(nullptr), unknown38(0.0f),
      m_dropitemEmitter() {
  create(param);
}

void GfFieldTbox::create(const GfSetupParam &) { unknown10 = true; }

GfFieldTbox::~GfFieldTbox() {}

bool GfFieldTbox::isDropitemsEmitted() const { return m_dropitemEmitter.m_dropitemsEmitted; }

void GfFieldTbox::gevMapjump(GEV event, const MapjumpCallbackInfo &) {
  if (event == GEV_UNKNOWN_1) {
    end();
  }
}

void GfFieldTbox::end() {
  unknown38 = 0.0f;
  m_dropitemEmitter.dispose();
  unknown20 = -1;
  unknown24 = false;
  unknown28 = nullptr;
  m_GF_OBJ_HANDLE = unknown020;
}

void GfFieldTbox::dispose() {
  unknown38 = 0.0f;
  m_dropitemEmitter.dispose();
  unknown24 = false;
  unknown20 = -1;
  unknown28 = nullptr;
  m_GF_OBJ_HANDLE = unknown020;
  if (unknown10) {
    unknown10 = false;
  }
}

void GfFieldTbox::createDropitemEmitter(const GfDropitemEmitter::CreateInfo &info) { m_dropitemEmitter.create(info); }

void GfFieldTbox::update(f32 deltaTime) {
  if (unknown28) {
    (this->*unknown28)(deltaTime);
  }
  m_dropitemEmitter.update(deltaTime);
}

void GfFieldTbox::build(const GfSetupParam &param) { new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfFieldTbox(param); }

void GfFieldTbox::destroy() {
  GfFieldTbox *tbox = get();
  tbox->dispose();
  delete tbox;
}

void GfFieldTbox::update(const fw::UpdateInfo &info) {
  if (get() != nullptr && get()->unknown10) {
    get()->update(info.unknown04);
  }
}

void GfFieldTbox::start(GF_OBJ_HANDLE *handle) {
  unknown38 = 0.0f;
  m_dropitemEmitter.dispose();
  unknown24 = false;
  unknown28 = nullptr;
  unknown20 = -1;
  unknown11 = false;
  unknown12 = false;
  m_GF_OBJ_HANDLE = handle;
  gmk::AGmkBase *gmk = gmk::getBindedGmkInst(handle);
  if (gmk != nullptr) {
    gmk::GmkType type = gmk->getGmkType();
    if (type == gmk::GMK_TYPE_TBOX) {
      gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmk);
      unknown20 = Bdat::getValCheck(tbox->getBindedBdatFp(), "RSC_ID", tbox->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2) & 0xffff;
      unknown24 = tbox->getBdatInfo()->unknown02 && tbox->getProgress() == gmk::GmkTbox::PROGRESS_UNKNOWN_0;
    } else if (type == gmk::GMK_TYPE_SALVAGE_LOCATOR) {
      unknown20 = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_SALVAGE_ITEM_SET), "RSC_ID", static_cast<gmk::GmkSalvageLocator *>(gmk)->unknowne8, gmk::BDAT_TYPE_UNKNOWN_2) & 0xffff;
    }
    u8 *bdat = GfDataBdat::getFP(BDAT_RSC_TBOX_LIST);
    unknown08 = gmk::toBdatF32(Bdat::getValCheck(bdat, "FS_starttime", unknown20, gmk::BDAT_TYPE_UNKNOWN_8));
    unknown0c = gmk::toBdatF32(Bdat::getValCheck(bdat, "TBOX_open_starttime", unknown20, gmk::BDAT_TYPE_UNKNOWN_8));
    unknown28 = &GfFieldTbox::seqWaitCheckFs;
  }
}

void GfFieldTbox::seqWaitCheckFs(f32 deltaTime) {
  unknown38 += deltaTime;
  if (unknown38 < unknown08) {
    return;
  }
  unknown38 = 0.0f;
  unknown28 = &GfFieldTbox::seqCheckFs;
}

// 0x71002ed5a4, 88 instructions. `bdat` and `id` are read before the select of the column name: the game loads the id (ldr w2) before the flag byte of unknown24 is used by the
// select of "FSID2" and "FSID" (both addresses are formed before the flag is read, measured: with the call, the flag select and the id in one expression the flag takes w9 and "FSID2" x10 where
// the game has w10 and x9; the `bdat` local alone gives the same 5 differing lines, the `id` local alone 15).
// The shared achievement block of the two gimmick types is reached through `isCount` (the second type test written TBOX first: salvage first becomes a switch that tests 9 first).
void GfFieldTbox::seqCheckFs(f32) {
  gmk::AGmkBase *gmk = gmk::getBindedGmkInst(m_GF_OBJ_HANDLE);
  if (gmk == nullptr) {
    end();
    return;
  }
  gmk::GmkType type = gmk->getGmkType();
  if (type == gmk::GMK_TYPE_TBOX) {
    gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmk);
    u8 *bdat = tbox->getBindedBdatFp();
    u32 id = tbox->m_createInfo.unknown18;
    u16 fsId = Bdat::getValCheck(bdat, unknown24 ? "FSID2" : "FSID", id, gmk::BDAT_TYPE_UNKNOWN_2);
    if (fsId) {
      u32 nameId = 0;
      int fs = fsId;
      GfGameUtil::getNameMsId(nameId, m_GF_OBJ_HANDLE);
      unknown12 = GfGameUtil::evalSumFs(fs, 0);
      if (!unknown12) {
        unknown38 = 0.0f;
        unknown28 = &GfFieldTbox::seqWaitUIEnd;
        return;
      }
    } else {
      unknown12 = true;
    }
  } else {
    unknown12 = true;
  }
  type = gmk->getGmkType();
  bool isCount = false;
  if (type == gmk::GMK_TYPE_TBOX) {
    gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmk);
    tbox->successToAccess();
    tbox->setTargetable(false);
    isCount = !unknown24;
  } else if (type == gmk::GMK_TYPE_SALVAGE_LOCATOR) {
    static_cast<gmk::GmkSalvageLocator *>(gmk)->setTargetable(false);
    isCount = true;
  }
  if (isCount) {
    SCOM_ACHIEV_INC::addTotalCount(37, 1);
    SCOM_ACHIEV_INC::create(37, 1, 0);
  }
  unknown38 = 0.0f;
  unknown28 = &GfFieldTbox::seqWaitUIEnd;
}

void GfFieldTbox::seqWaitUIEnd(f32) {
  if (GfMenuFieldSkill::isRunning()) {
    return;
  }
  unknown11 = true;
  unknown001(2, 0.0f);
  unknown28 = unknown12 ? &GfFieldTbox::seqWaitOpenFieldTbox : nullptr;
  unknown38 = 0.0f;
}

void GfFieldTbox::seqWaitOpenFieldTbox(f32 deltaTime) {
  gmk::AGmkBase *gmk = gmk::getBindedGmkInst(m_GF_OBJ_HANDLE);
  if (gmk == nullptr) {
    end();
    return;
  }
  unknown38 += deltaTime;
  if (unknown38 < unknown0c) {
    return;
  }
  unknown38 = 0.0f;
  GfObjAcc acc(m_GF_OBJ_HANDLE);
  GfComAsm *comAsm = acc.getObj()->getComponent<GfComAsm>();
  if (comAsm != nullptr) {
    comAsm->execCmd(unknown24 ? "C_excavation" : "C_open", ANIM_LAYER_UNKNOWN_0);
    fw::SoundManager::get()->playSe("se006", nullptr, 1.0f, static_cast<fw::SoundCategory>(0));
    if (unknown24) {
      GfObjAcc tboxAcc(m_GF_OBJ_HANDLE);
      tboxAcc.setAlphaNormal(1.0f);
      GfComBehaviorGmk *behavior = tboxAcc.getObj()->getComponent<GfComBehaviorGmk>();
      if (behavior != nullptr) {
        behavior->setActivateCollison(true);
      }
    }
  }
  GfComBehaviorGmk *behavior = acc.getObj()->getComponent<GfComBehaviorGmk>();
  if (behavior != nullptr) {
    behavior->disposeMenuObj();
  }
  if (!unknown24) {
    GfDropitemEmitter::CreateInfo info;
    GfObjAcc tboxAcc(m_GF_OBJ_HANDLE);
    info.unknown00 = tboxAcc.getObj()->getComponent<GfComTransform>()->getPosition();
    const mm::Mat44 &matrix = tboxAcc.getObj()->getComponent<GfComTransform>()->unknown001()->getSyncedWorldMatrix();
    info.unknown10 = atan2f(matrix.rows[2][0], matrix.rows[2][2]);
    gmk::GmkType type = gmk->getGmkType();
    if (type == gmk::GMK_TYPE_TBOX) {
      gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmk);
      if (tbox->getData()->unknown00 == 1) {
        info.unknown14 = 3.1415927f;
      } else if (tbox->getData()->unknown00 == 2) {
        info.unknown14 = 1.5707964f;
      }
      info.unknown28 = tbox->getBindedBdatFp();
      info.unknown30 = tbox->m_createInfo.unknown18;
      if (tbox->getBdatInfo()->unknown05) {
        tbox->unknown58 = 0.0f;
        tbox->unknown54 = 5.0f;
      }
    } else if (type == gmk::GMK_TYPE_SALVAGE_LOCATOR) {
      gmk::GmkSalvageLocator *locator = static_cast<gmk::GmkSalvageLocator *>(gmk);
      info.unknown14 = 1.5707964f;
      info.unknown28 = GfDataBdat::getFP(BDAT_FLD_SALVAGE_ITEM_SET);
      info.unknown30 = locator->unknowne8;
      locator->reqDisposeTboxGobInst(5.0f);
    }
    u8 *bdat = GfDataBdat::getFP(BDAT_RSC_TBOX_LIST);
    info.unknown00.y += gmk::toBdatF32(Bdat::getValCheck(bdat, "baseHeight", unknown20, gmk::BDAT_TYPE_UNKNOWN_8));
    info.unknown18 += gmk::toBdatF32(Bdat::getValCheck(bdat, "box_distance", unknown20, gmk::BDAT_TYPE_UNKNOWN_8));
    info.unknown20 = gmk::toBdatF32(Bdat::getValCheck(bdat, "initWaitTime", unknown20, gmk::BDAT_TYPE_UNKNOWN_8));
    info.unknown24 = gmk::toBdatF32(Bdat::getValCheck(bdat, "initWaitTimeRand", unknown20, gmk::BDAT_TYPE_UNKNOWN_8));
    m_dropitemEmitter.create(info);
    gmk::AGmkBase *tbox = gmk::getBindedGmkInst(m_GF_OBJ_HANDLE);
    if (tbox != nullptr) {
      gmk::GmkType type = tbox->getGmkType();
      u32 gimmick = tbox->m_createInfo.unknown18;
      if (GfQuestUtil::getGimmickTaskEndCheck(type, gimmick) == 0) {
        SCOM_QUEST_GIMMICK::createTresure(gimmick, info.unknown20);
      }
    }
  }
  unknown28 = unknown24 ? &GfFieldTbox::seqWaitDigEnd : &GfFieldTbox::seqWaitDropBegin;
}

void GfFieldTbox::seqWaitDigEnd(f32) {
  GfObjAcc acc(m_GF_OBJ_HANDLE);
  GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    GfComAsm *comAsm = obj->getComponent<GfComAsm>();
    if (comAsm != nullptr) {
      const char *state = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
      if (state != nullptr && strcmp(state, "S_open_00") != 0) {
        return;
      }
    }
    gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmk::getBindedGmkInst(m_GF_OBJ_HANDLE));
    if (tbox != nullptr) {
      tbox->setTargetable(true);
      GfObjAcc tboxAcc(m_GF_OBJ_HANDLE);
      GfComBehaviorGmk *behavior = tboxAcc.getObj()->getComponent<GfComBehaviorGmk>();
      if (behavior != nullptr) {
        behavior->createMenuObj();
      }
      unknown28 = nullptr;
      return;
    }
  }
  end();
}

void GfFieldTbox::seqWaitDropBegin(f32) {
  if (!m_dropitemEmitter.m_dropitemsEmitted) {
    return;
  }
  unknown001(1, 0.0f);
  unknown28 = nullptr;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfFieldTbox>::~PtrSingleton();
