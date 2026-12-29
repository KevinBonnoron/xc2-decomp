#include "gmk/gmk_squad.h"
#include "framework/debug/debug_draw.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"

#include "fw/fw_transform.h"
#include "gf/object/gf_obj_acc.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"

#include "framework/memory/framework_memory.h"
#include "gmk/gmk_set.h"
#include "ml/rand.h"
#include "mm_math/mm_quat.h"
#include <math.h>

namespace gmk {

template bool TGmkList<GmkSquadLeader, GmkSquadLeader::BdatInfo, 1145852243u, 2u, GmkSquadLeaderGobCustom>::initGmkBdatInfo(GmkSquadLeader::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkSquadMember, GmkSquadMember::BdatInfo, 1112363347u, 1u, GmkSquadMemberGobCustom>::initGmkBdatInfo(GmkSquadMember::BdatInfo &, int &, const AGmkBase &);

GmkType GmkSquadLeader::getGmkType() const { return GMK_TYPE; }

bool GmkSquadLeader::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

void GmkSquadLeader::create(const CreateInfo &info) { AGmkBase::create(info); }

void GmkSquadLeader::dispose() { AGmkBase::dispose(); }

void GmkSquadLeader::debugDraw() const {}

void GmkSquadLeader::debugUpdateMmf() {}

const IGmkList *GmkSquadLeader::getBindedSquadMemberList() const { return m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[GMK_TYPE_SQUAD_MEMBER]; }

GmkType GmkSquadMember::getGmkType() const { return GMK_TYPE; }

bool GmkSquadMember::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

void GmkSquadMember::create(const CreateInfo &info) { AGmkBase::create(info); }

void GmkSquadMember::dispose() { AGmkBase::dispose(); }

void GmkSquadMember::debugUpdateMmf() {}

bool GmkSquad::isValid() const {
  if (unknown003() == nullptr) {
    return false;
  }
  if (!unknown003()->isValid()) {
    return false;
  }
  const IGmkList *list = unknown003()->getBindedSquadMemberList();
  if (list == nullptr || list->getInstNum() == 0) {
    return false;
  }
  return unknown70 != 0;
}

void GmkSquad::update(f32 deltaTime) {
  if (unknown78) {
    (this->*unknown78)(deltaTime);
  }
}

void GmkSquad::getPosRotY(mm::Vec3 &position, f32 &rotY, u32 index) const {
  position = unknowna0[index];
  rotY = unknownc8[index];
}

const GmkSquadLeader *GmkSquad::getBindedGmkSquadLeader() const {
  if (unknown003() == nullptr) {
    return nullptr;
  }
  if (!unknown003()->isValid()) {
    return nullptr;
  }
  const IGmkList *list = unknown003()->getBindedSquadMemberList();
  if (list == nullptr || list->getInstNum() == 0 || unknown70 == 0) {
    return nullptr;
  }
  return unknown003();
}

void GmkSquad::addGmkSquadNavi(GmkSquadNavi *navi) {
  if (unknown88.end() != unknown88.unknown002(unknown88.begin(), unknown88.end(), navi)) {
    return;
  }
  for (size_t i = 0; i < unknownf0.size(); i++) {
    if (!unknownf0[i]) {
      unknownf0[i] = true;
      navi->unknown28 = static_cast<int>(i);
      bool isInserted = false;
      for (mm::mtl::IntrusiveList<GmkSquadNavi>::iterator it = unknown88.begin(); it != unknown88.end(); ++it) {
        if (navi->unknown28 < it.get()->unknown28) {
          unknown88.insert(it, navi);
          isInserted = true;
          break;
        }
      }
      if (!isInserted) {
        unknown88.push_back(navi);
      }
      if (navi->unknown001() && navi->unknown28 == 0) {
        updatePosRotY(true);
      }
      return;
    }
  }
}

void GmkSquad::removeGmkSquadNavi(GmkSquadNavi *navi) {
  if (navi != nullptr && navi->intoNode()) {
    unknownf0[navi->unknown28] = false;
    unknown88.erase(navi);
    navi->unknown002();
  }
}

void GmkSquadNavi::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  m_createInfo.m_gmkSquad->addGmkSquadNavi(this);
}

void GmkSquadNavi::dispose() {
  if (m_createInfo.m_gmkSquad != nullptr && m_createInfo.unknown08 != gf::unknown020) {
    m_createInfo.m_gmkSquad->removeGmkSquadNavi(this);
    unknown002();
  }
}

u32 GmkSquadNavi::getMemberDefType() const {
  const GmkSquadLeader *leader = m_createInfo.m_gmkSquad->getBindedGmkSquadLeader();
  if (leader == nullptr) {
    return 0;
  }
  return leader->getData()->unknown00;
}

bool GmkSquadNavi::getPosRotY(mm::Vec3 &position, f32 &rotY) const {
  if (unknown001() && m_createInfo.m_gmkSquad->isValid()) {
    m_createInfo.m_gmkSquad->getPosRotY(position, rotY, unknown28);
    position += unknown30;
    return true;
  }
  return false;
}

bool GmkSquadNavi::isArrived(const mm::Vec3 &position) const {
  mm::Vec3 naviPosition;
  f32 rotY;
  if (!getPosRotY(naviPosition, rotY)) {
    return false;
  }
  f32 height = naviPosition.y - position.y;
  if (m_createInfo.unknown14 < height) {
    return false;
  }
  f32 x = naviPosition.x - position.x;
  f32 z = naviPosition.z - position.z;
  f32 distSq = x * x + z * z;
  return !(m_createInfo.unknown10 * m_createInfo.unknown10 < distSq);
}

bool GmkSquad::updatePosRotY(bool isImmediate) {
  if (!isValid()) {
    return false;
  }
  if (unknown88.empty()) {
    return false;
  }
  mm::Vec3 position;
  mm::Mat44 matrix;
  mm::Vec3 previous;
  {
    gf::GfObjAcc acc(unknown88.begin().get()->m_createInfo.unknown08);
    if (!acc.isValidTransform()) {
      return false;
    }
    const fw::Transform &transform = acc.getWorldTransform();
    position = transform.unknown00;
    mm::quatToMatrix(matrix, transform.unknown10);
    matrix.setTrans(position);
    previous = unknowna0[0];
    unknowna0[0] = position;
  }
  const mm::Vec3 delta = position - previous;
  mm::Vec3 forward(matrix.rows[2][0], matrix.rows[2][1], matrix.rows[2][2]);
  if (forward.unknown003()) {
    return false;
  }
  forward.unknown001();
  unknownc8[0] = atan2f(forward.x, forward.z);
  const GmkSquadLeader *leader = unknown003();
  switch (leader->getData()->unknown00) {
  case 1:
    if (isImmediate) {
      for (u32 i = 1; i < unknown70; i++) {
        const IGmkList *list = leader->getBindedSquadMemberList();
        if (list != nullptr) {
          u32 memberIndex = leader->getData()->unknown08 + i - 1;
          if (list->getInstNum() > memberIndex) {
            const AGmkBase *inst = list->getInst(memberIndex);
            if (inst != nullptr) {
              const GmkSquadMember::Data *member = static_cast<const GmkSquadMember::Data *>(inst->m_createInfo.unknown08);
              unknowna0[i] = matrix.unknown023(mm::Vec3(unknown2c * member->unknown00, unknown2c * member->unknown04, unknown2c * member->unknown08));
              unknownc8[i] = mm::unknown003(member->unknown0c + unknownc8[0]);
            }
          }
        }
      }
    } else {
      for (mm::mtl::IntrusiveList<GmkSquadNavi>::iterator it = unknown88.begin(); it != unknown88.end(); ++it) {
        GmkSquadNavi *navi = it.get();
        if (navi->unknown001() && navi->unknown28 != 0) {
          int index = navi->unknown28;
          const IGmkList *list = leader->getBindedSquadMemberList();
          if (list != nullptr) {
            u32 memberIndex = index + leader->getData()->unknown08 - 1;
            if (list->getInstNum() > memberIndex) {
              const AGmkBase *inst = list->getInst(memberIndex);
              if (inst != nullptr) {
                const GmkSquadMember::Data *member = static_cast<const GmkSquadMember::Data *>(inst->m_createInfo.unknown08);
                unknowna0[index] = matrix.unknown023(mm::Vec3(unknown2c * member->unknown00, unknown2c * member->unknown04, unknown2c * member->unknown08));
                unknownc8[index] = mm::unknown003(member->unknown0c + unknownc8[0]);
              }
            }
          }
        }
      }
    }
    break;
  case 2:
    if (isImmediate) {
      for (u32 i = 1; i < unknown70; i++) {
        updateMemberPosRotY_MemberDef_Circle(i);
      }
    } else {
      for (u32 i = 1; i < unknown70; i++) {
        unknowna0[i] += delta;
      }
    }
    break;
  }
  return true;
}

void GmkSquad::updateMemberPosRotY_MemberDef_Circle(u32 index) {
  const GmkSquadLeader::Data *data = unknown003()->getData();
  const mm::Vec3 &center = unknowna0[0];
  f32 rotY = unknownc8[0];
  f32 halfAngle = ml::mtRandf1() * 6.2831855f * 0.5f;
  mm::Quat rotation;
  rotation.unknown001(halfAngle);
  f32 distance = ml::mtRandf1(0.5f, 1.0f) * data->unknown04;
  mm::Vec3 offset = rotation.rotate(mm::Vec3::unitZ) * (distance * unknown2c);
  unknowna0[index] = offset + center;
  unknownc8[index] = rotY;
}

void GmkSquadNavi::update(const UpdateInfo &info) {
  GmkSquad *squad = m_createInfo.m_gmkSquad;
  if (!unknown001() || !squad->isValid()) {
    return;
  }
  if (squad->unknown003() != nullptr && squad->unknown003()->getData()->unknown00 == 2 && unknown28 != 0 && isArrived(info.position)) {
    m_createInfo.m_gmkSquad->updateMemberPosRotY_MemberDef_Circle(unknown28);
  }
}

GmkSquad::GmkSquad(const CreateInfo *info) : unknown2c(1.0f), unknown70(0), unknown78(nullptr) {
  if (info != nullptr) {
    create(*info);
  }
}

void GmkSquad::create(const CreateInfo &info) {
  dispose();
  if (GmkManager::get()->findGmkSet(info.unknown00) == nullptr) {
    return;
  }
  m_createInfo = info;
  GmkAcc::CreateInfo accInfo;
  accInfo.unknown00 = info.unknown00;
  accInfo.unknown04 = GMK_TYPE_SQUAD_LEADER;
  accInfo.unknown08 = info.unknown04;
  m_bindedGmkSquadLeader.create(accInfo);
  unknown78 = &GmkSquad::seqInit;
  GmkSquadManager::get()->addGmkSquad(this);
}

void GmkSquad::dispose() {
  while (!unknown88.empty()) {
    unknown88.begin().get()->dispose();
  }
  GmkSquadManager::get()->removeGmkSquad(this);
  unknownf0.destroy();
  unknownc8.destroy();
  unknowna0.destroy();
  unknown70 = 0;
  unknown78 = nullptr;
  m_bindedGmkSquadLeader.dispose();
  m_createInfo = CreateInfo();
}

void GmkSquad::seqInit(f32 deltaTime) {
  if (unknown003() == nullptr || !unknown003()->isValid()) {
    return;
  }
  const GmkSquadLeader *leader = unknown003();
  if (leader == nullptr) {
    return;
  }
  const IGmkList *list = leader->getBindedSquadMemberList();
  if (list == nullptr || list->getInstNum() == 0) {
    return;
  }
  const GmkSquadLeader::Data *data = leader->getData();
  switch (data->unknown00) {
  case 1:
    unknown70 = data->unknown0c + 1 - data->unknown08;
    break;
  case 2:
    unknown70 = m_createInfo.unknown08;
    break;
  }
  unknowna0.destroy();
  unknowna0.setAllocator(fw::FrameworkMemory::getAllocator(5));
  unknowna0.reserve(unknown70, 16);
  for (u32 i = 0; i < unknown70; i++) {
    unknowna0.push_back(mm::Vec3::zero);
  }
  unknownc8.destroy();
  unknownc8.setAllocator(fw::FrameworkMemory::getAllocator(5));
  unknownc8.reserve(unknown70);
  for (u32 i = 0; i < unknown70; i++) {
    unknownc8.push_back(0.0f);
  }
  updatePosRotY(false);
  unknownf0.destroy();
  unknownf0.setAllocator(fw::FrameworkMemory::getAllocator(5));
  unknownf0.reserve(unknown70);
  for (u32 i = 0; i < unknown70; i++) {
    unknownf0.push_back(false);
  }
  unknown78 = &GmkSquad::seqUpdate;
}

void GmkSquad::seqUpdate(f32 deltaTime) {
  if (isValid()) {
    updatePosRotY(false);
  } else {
    unknown78 = &GmkSquad::seqInit;
  }
}

// The two arrows use component stores like GmkWarp::debugDraw. A shared arrow lambda with position, angle and colour gives 279 instructions instead of 281.
void GmkSquad::debugDraw() const {
  if (!isValid()) {
    return;
  }
  mm::Vec3 offset(0.0f, 0.1f, 0.0f);
  const mm::Vec3 &origin = unknowna0[0];
  {
    mm::Vec3 start;
    mm::Vec3 end;
    mm::Col4 color;
    mm::Mat44 matrix;
    matrix.setRotY(unknownc8[0]);
    start = origin + offset;
    end = origin + matrix.unknown023(mm::Vec3::unitZ) + offset;
    color.r = mm::Col3::yellow.r;
    color.g = mm::Col3::yellow.g;
    color.b = mm::Col3::yellow.b;
    color.a = 1.0f;
    fw::debug::drawArrow(start, end, color);
  }
  const GmkSquadLeader::Data *data = unknown003()->getData();
  if (data->unknown00 == 1) {
    u32 count = unknown88.size();
    if (unknown70 < count) {
      count = unknown70;
    }
    for (u32 i = 1; i < count; i++) {
      const mm::Vec3 &member = unknowna0[i];
      {
        mm::Vec3 start;
        mm::Vec3 end;
        mm::Col4 color;
        mm::Mat44 matrix;
        matrix.setRotY(unknownc8[i]);
        start = member + offset;
        end = member + matrix.unknown023(mm::Vec3::unitZ) + offset;
        color.r = mm::Col3::cyan.r;
        color.g = mm::Col3::cyan.g;
        color.b = mm::Col3::cyan.b;
        color.a = 1.0f;
        fw::debug::drawArrow(start, end, color);
      }
      {
        mm::Vec3 start = origin + offset;
        mm::Vec3 end = member + offset;
        mm::Col4 color(mm::Col3::white.r, mm::Col3::white.g, mm::Col3::white.b, 1.0f);
        fw::debug::drawLine(start, end, color);
      }
    }
  } else if (data->unknown00 == 2) {
    mm::Vec3 position = origin;
    mm::Mat44 matrix;
    matrix.unknown007(position);
    fw::debug::drawCircleLine(matrix, data->unknown04 * unknown2c, mm::Col4::cyan);
  }
}

void GmkSquadManager::update(f32 deltaTime) {
  for (mm::mtl::IntrusiveList<GmkSquad>::iterator it = unknown08.begin(); it != unknown08.end(); ++it) {
    it->update(deltaTime);
  }
}

void GmkSquadManager::addGmkSquad(GmkSquad *squad) {
  if (unknown08.end() == unknown08.unknown002(unknown08.begin(), unknown08.end(), squad)) {
    unknown08.push_back(squad);
  }
}

void GmkSquadManager::removeGmkSquad(GmkSquad *squad) {
  if (squad == nullptr) {
    return;
  }
  mm::mtl::IntrusiveList<GmkSquad>::iterator last = unknown08.end();
  for (mm::mtl::IntrusiveList<GmkSquad>::iterator it = unknown08.begin(); it != last; ++it) {
    if (it.get() == squad) {
      // The game tests the found squad against the end of the list again (cmp, b.eq at 0x71006158d0), although the loop condition already excludes it.
      if (last.get() != squad) {
        unknown08.erase(squad);
      }
      break;
    }
  }
}

void GmkSquadManager::clearGmkSquads() {
  for (mm::mtl::IntrusiveList<GmkSquad>::iterator it = unknown08.begin(); it != unknown08.end(); ++it) {
    it->release();
  }
  unknown08.clear();
}

void GmkSquadManager::debugDraw() const {
  for (mm::mtl::IntrusiveList<GmkSquad>::iterator it = unknown08.begin(); it != unknown08.end(); ++it) {
    it->debugDraw();
  }
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkSquadLeader::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadLeader::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadLeader::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkSquadLeader>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadMember::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadMember::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadMember::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkSquadMember>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadLeader>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadLeader>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkSquadMember>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkSquadMember>::resize(size_t);
template mm::mtl::PtrSingleton<gmk::GmkSquadManager>::~PtrSingleton();
