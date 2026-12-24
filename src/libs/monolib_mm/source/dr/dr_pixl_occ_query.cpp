#include "dr/dr_pixl_occ_query.h"

#include <new>

#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_res_query_acc.h"
#include "dr/dr_res_use_query_obj.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_mat44.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

DrPixlOccQuery::DrPixlOccQuery(DrMan *man, DrPixlMan *pixlMan) : unknown00(man), unknown08(pixlMan), unknown28(0) {
  unknown48 = unknown001();
  m_drShdDataList = man->m_drShdMan->m_drShdDataList;
  m_drShdDataObj = m_drShdDataList->getSelectShdObj(4);
  unknown20 = m_drShdDataObj->getDeclarationOfs("OCC_TYPE");
  unknown40 = mtl::MemManager::allocate(DrMan::getIns()->unknown20, 0x20000, 0x40, false, "no name", 0);
  unknown48.unknown20 = static_cast<DrResQueryObj *>(unknown40);
  unknown48.unknown30 = 0x800;
  for (s32 i = 0; i < unknown48.unknown30; i++) {
    new (unknown48.unknown20 + i) DrResQueryObj();
  }
  // Locals measured at 0x710084ca84: reading the members in the linking loop gives 86 instructions against the game's 79 (the loop reloads the array each pass).
  DrResQueryObj *objects = unknown48.unknown20;
  s32 capacity = unknown48.unknown30;
  unknown48.unknown28 = 0;
  unknown48.unknown2c = capacity;
  unknown48.unknown00 = objects;
  unknown48.unknown08 = &objects[capacity - 1];
  for (s32 i = 0; i < capacity - 1; i++) {
    objects[i].unknown00 = &objects[i + 1];
    objects[i + 1].unknown08 = &objects[i];
  }
}

DrPixlOccQuery::~DrPixlOccQuery() {
  unknown48.unknown002();
  if (unknown40 != nullptr) {
    mtl::MemManager::deallocate(unknown40, 0, false);
    unknown40 = nullptr;
  }
}

void DrPixlOccQuery::begin() {
  DrAPGxType::beginOccQuery();
  m_drShdDataList->bindShdBoxVertex();
  unknown28 = 0;
  m_drShdDataObj->setupShader(0u);
  unknown24 = (m_drShdDataObj->unknown38 + m_drShdDataObj->unknown58)->getUniformBlockOfs("U_POST");
}

DrResQueryObj *DrPixlOccQuery::createObj() {
  DrResQueryObj *obj = unknown48.unknown00;
  if (obj != nullptr) {
    DrResQueryObj *next = obj->unknown00;
    if (next == nullptr) {
      unknown48.unknown00 = nullptr;
      unknown48.unknown08 = nullptr;
    } else {
      unknown48.unknown00 = next;
      next->unknown08 = nullptr;
    }
    if (unknown48.unknown18 != nullptr) {
      unknown48.unknown18->unknown00 = obj;
    }
    if (unknown48.unknown10 == nullptr) {
      unknown48.unknown10 = obj;
    }
    DrResQueryObj *last = unknown48.unknown18;
    obj->unknown00 = nullptr;
    obj->unknown08 = last;
    unknown48.unknown18 = obj;
    unknown48.unknown2c--;
    unknown48.unknown28++;
    obj->unknown38 = 0;
    obj->unknown28 = nullptr;
    obj->unknown30 = nullptr;
  }
  return obj;
}

void DrPixlOccQuery::releaseObj(DrResQueryObj *obj) {
  DrResQueryObj *next = obj->unknown00;
  DrResQueryObj *prev = obj->unknown08;
  if (next == nullptr) {
    if (prev != nullptr) {
      prev->unknown00 = nullptr;
    }
  } else {
    if (prev != nullptr) {
      prev->unknown00 = next;
    }
    next->unknown08 = prev;
  }
  if (unknown48.unknown18 == obj) {
    unknown48.unknown18 = prev;
  }
  if (unknown48.unknown10 == obj) {
    unknown48.unknown10 = next;
    if (next != nullptr) {
      next->unknown08 = nullptr;
    }
  }
  if (unknown48.unknown08 == nullptr) {
    unknown48.unknown00 = obj;
    unknown48.unknown08 = obj;
    obj->unknown08 = nullptr;
  } else {
    unknown48.unknown08->unknown00 = obj;
    obj->unknown08 = unknown48.unknown08;
    unknown48.unknown08 = obj;
  }
  obj->unknown00 = nullptr;
  unknown48.unknown2c++;
  unknown48.unknown28--;
}

void DrPixlOccQuery::update() {
  DrResQueryObj *obj = unknown48.unknown10;
  while (obj != nullptr) {
    bool isDone = obj->update();
    DrResQueryObj *next = obj->unknown00;
    if (isDone) {
      releaseObj(obj);
    }
    obj = next;
  }
}

void DrPixlOccQuery::end() { DrAPGxType::endOccQuery(); }

void DrPixlOccQuery::occRenderAABB(DrResQueryAcc *acc, const mm::Vec3 &center, const mm::Vec3 &size) {
  DrResQueryObj *obj = acc->m_drResQueryObj;
  if (obj == nullptr) {
    obj = createObj();
    if (obj == nullptr) {
      return;
    }
    acc->m_drResQueryObj = obj;
    obj->unknown28 = &acc->m_drResQueryObj;
  }
  obj->unknown38 |= DrResUseQueryObj::unknown001_1;
  if (unknown28 != 1) {
    m_drShdDataObj->setDeclarationIdx(unknown20, 1);
    m_drShdDataObj->setupShader(0u);
    unknown28 = 1;
  }
  grlib::CGLibUniformEtcUtility uniform(m_drShdDataObj);
  uniform.setUseUniformBlock(unknown24);
  f32 *work = reinterpret_cast<f32 *>(uniform.getBuff());
  grlib::ShdMat44SetMat44(work, unknown00->m_drCalcMan->m_drCalcViewWork->unknown200);
  grlib::ShdVec3SetVec3(work + 0x10, size);
  grlib::ShdVec3SetVec3(work + 0x14, center);
  uniform.updateData();
  uniform.setUniformBlock();
  obj->begin();
  m_drShdDataList->renderBox();
  obj->end();
}

void DrPixlOccQuery::occRenderPosAABB(DrResQueryAcc *acc, const mm::Mat44 &matrix, const mm::Vec3 &center, const mm::Vec3 &size) {
  DrResQueryObj *obj = acc->m_drResQueryObj;
  if (obj == nullptr) {
    obj = createObj();
    if (obj == nullptr) {
      return;
    }
    acc->m_drResQueryObj = obj;
    obj->unknown28 = &acc->m_drResQueryObj;
  }
  obj->unknown38 |= DrResUseQueryObj::unknown001_1;
  if (unknown28 != 1) {
    m_drShdDataObj->setDeclarationIdx(unknown20, 1);
    m_drShdDataObj->setupShader(0u);
    unknown28 = 1;
  }
  grlib::CGLibUniformEtcUtility uniform(m_drShdDataObj);
  uniform.setUseUniformBlock(unknown24);
  f32 *work = reinterpret_cast<f32 *>(uniform.getBuff());
  grlib::ShdMat44SetMat44(work, matrix);
  grlib::ShdVec3SetVec3(work + 0x10, size);
  grlib::ShdVec3SetVec3(work + 0x14, center);
  uniform.updateData();
  uniform.setUniformBlock();
  obj->begin();
  m_drShdDataList->renderBox();
  obj->end();
}

void DrPixlOccQuery::occRenderPosAABB(DrResQueryAcc *acc, const mm::Mat44 *matrices, const u32 *bits, int count) {
  if (unknown28 != 2) {
    m_drShdDataObj->setDeclarationIdx(unknown20, 2);
    m_drShdDataObj->setupShader(0u);
    unknown28 = 2;
  }
  DrResQueryObj *obj = nullptr;
  for (int i = 0; i < count; i++) {
    if (bits[i >> 5] & (1 << (i & 31))) {
      if (obj == nullptr) {
        obj = acc->m_drResQueryObj;
        if (obj == nullptr) {
          obj = createObj();
          if (obj == nullptr) {
            return;
          }
          acc->m_drResQueryObj = obj;
          obj->unknown28 = &acc->m_drResQueryObj;
        }
      } else {
        DrResQueryObj *next = obj->unknown30;
        if (next == nullptr) {
          next = createObj();
          if (next == nullptr) {
            return;
          }
          obj->unknown30 = next;
        }
        obj = next;
      }
      obj->unknown38 |= DrResUseQueryObj::unknown001_1;
      grlib::CGLibUniformEtcUtility uniform(m_drShdDataObj);
      uniform.setUseUniformBlock(unknown24);
      f32 *work = reinterpret_cast<f32 *>(uniform.getBuff());
      grlib::ShdMat44SetMat44(work, matrices[i]);
      uniform.updateData();
      uniform.setUniformBlock();
      DrAPGxType::setupDepthContl(false, false, 7);
      obj->begin();
      m_drShdDataList->renderBox();
      obj->end();
      DrResQueryObj *next = obj->unknown30;
      if (next == nullptr) {
        next = createObj();
        if (next == nullptr) {
          return;
        }
        obj->unknown30 = next;
      }
      obj = next;
      obj->unknown38 |= DrResUseQueryObj::unknown001_1;
      DrAPGxType::setupDepthContl(true, false, 3);
      obj->begin();
      m_drShdDataList->renderBox();
      obj->end();
    }
  }
}

} // namespace ml
