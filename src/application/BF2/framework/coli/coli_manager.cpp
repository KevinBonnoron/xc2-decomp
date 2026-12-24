#include "framework/coli/coli_manager.h"

#include "framework/coli/coli_object.h"
#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "fw/fw_coli_check.h"
#include "idcoli/idcoli.h"
#include "ml/work_cpu.h"
#include "mtl/alloc_handle.h"

namespace fw {

ColiManager::Impl::Impl(mm::mtl::IAllocator *allocator, u32 capacity) : m_groundObject(nullptr), m_interface(nullptr), unknown28(1), unknown30(allocator) {
  m_pointerMap.reserve(allocator, capacity);
  m_pointerMap.setRange(1, HANDLE_ID_UNKNOWN_2147483647, HANDLE_ID_UNKNOWN_2147483647);
  initializeContact();
}

void ColiManager::Impl::initializeContact() { unknown70.clear(); }

bool ColiManager::Impl::initialize() {
  if (m_interface == nullptr) {
    // __LINE__ of the game: it is the line argument of the operator new.
#line 248
    m_interface = new (Framework::getAllocator(), 16, __FILE__, __LINE__) idcoli::IDColiManager(Framework::get()->unknown58, FrameworkMemory::getMem(5), 0x80000);
  }

  return true;
}

bool ColiManager::Impl::finalize() {
  destroyContactTable();
  updateRelease();
  m_groundObject = nullptr;
  if (m_interface != nullptr) {
    delete m_interface;
    m_interface = nullptr;
  }

  return true;
}

void ColiManager::Impl::finalizeContact() { destroyContactTable(); }

void ColiManager::Impl::updateRelease() {
  for (mm::mtl::IntrusiveList<ColiObject>::iterator it = unknown00.begin(); it != unknown00.end();) {
    ColiObject *object = it.get();
    ++it;
    if (object != nullptr && object->getRefCount() == 1) {
      object->release();
    }
  }
}

void ColiManager::Impl::update() {
  if (m_interface != nullptr) {
    m_interface->update();
    unknown28++;
    updateContact();
    sendContactEvent();
  }

  for (mm::mtl::IntrusiveList<ColiObject>::iterator it = unknown00.begin(); it != unknown00.end(); ++it) {
    it->update();
  }
}

void ColiManager::Impl::updateContact() {
  TColiCheckResult<256> result;
  for (mm::mtl::IntrusiveList<ColiObject>::iterator it = unknown00.begin(); it != unknown00.end(); ++it) {
    ColiObject *object = it.get();
    if (!object->isChar()) {
      continue;
    }

    mm::mtl::List<ContactParam> *contacts = getContactList(object->m_coliObjUserData.unknown08);
    if (object->getRefCount() == 1) {
      if (contacts != nullptr) {
        for (mm::mtl::List<ContactParam>::iterator contact = contacts->begin(); contact != contacts->end(); ++contact) {
          ContactParam &param = *contact;
          if ((param.unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_3) != 0) {
            param.unknown38.unknown00 |= CONTACT_FLAG_UNKNOWN_2;
          }
          param.unknown38.unknown00 &= ~(CONTACT_FLAG_UNKNOWN_1 | CONTACT_FLAG_UNKNOWN_3);
        }
      }
    } else {
      ColiCheckConfig config;
      config.unknown14 = true;
      config.unknown04 = CONTACT_ATTRIBUTE_MASK_UNKNOWN_4293918719;
      config.unknown08 = 0.0f;
      config.unknown15 = false;
      config.unknown10 = 2;
      config.unknown00 = 2;
      config.unknown0c = 0.1f;
      result.clear();
      if (ColiCheck::testObjectChara(result, object, config)) {
        makeContactList(object, result, contacts);
      }

      result.clear();
      if (ColiCheck::testObjectPhantom(result, object, config)) {
        makeContactList(object, result, contacts);
      }
    }
  }
}

void ColiManager::Impl::sendContactEvent() {
  for (ContactTable::iterator it = unknown70.begin(); it != unknown70.end(); ++it) {
    mm::mtl::List<ContactParam> *contacts = it->unknown08;
    ColiObject *object = static_cast<ColiObject *>(m_pointerMap.getPtr(it->unknown00));
    for (mm::mtl::List<ContactParam>::iterator contact = contacts->begin(); contact != contacts->end();) {
      ContactParam &param = *contact;
      ColiObject *other = static_cast<ColiObject *>(m_pointerMap.getPtr(param.unknown34));
      if (other == nullptr) {
        contact = contacts->erase(contact);
        continue;
      }

      IColiEventListener::EnterInfo enterInfo = {object, other, param.unknown00, param.unknown20};
      IColiEventListener::EnterInfo otherEnterInfo = {other, object, param.unknown00, param.unknown20};
      IColiEventListener::LeaveInfo leaveInfo = {object, other};
      IColiEventListener::LeaveInfo otherLeaveInfo = {other, object};
      if ((param.unknown38.unknown00 & (CONTACT_FLAG_UNKNOWN_0 | CONTACT_FLAG_UNKNOWN_2)) == CONTACT_FLAG_UNKNOWN_0) {
        param.unknown38.unknown00 |= CONTACT_FLAG_UNKNOWN_4;
      }

      if ((param.unknown38.unknown00 & (CONTACT_FLAG_UNKNOWN_4 | CONTACT_FLAG_UNKNOWN_3 | CONTACT_FLAG_UNKNOWN_1)) == (CONTACT_FLAG_UNKNOWN_4 | CONTACT_FLAG_UNKNOWN_3)) {
        param.unknown38.unknown00 |= CONTACT_FLAG_UNKNOWN_2;
      }

      if ((param.unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_0) != 0) {
        object->enter(enterInfo);
        if (!other->isChar()) {
          other->enter(otherEnterInfo);
        }
      }

      if ((param.unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_1) != 0) {
        object->contact(enterInfo);
        if (!other->isChar()) {
          other->contact(otherEnterInfo);
        }
      }

      if ((param.unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_2) != 0) {
        object->leave(leaveInfo);
        if (!other->isChar()) {
          other->leave(otherLeaveInfo);
        }
      }

      if ((param.unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_1) != 0) {
        param.unknown38.unknown00 |= CONTACT_FLAG_UNKNOWN_3;
      } else {
        param.unknown38.unknown00 &= ~CONTACT_FLAG_UNKNOWN_3;
      }

      param.unknown38.unknown00 &= ~CONTACT_FLAG_UNKNOWN_0;
      if ((param.unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_2) != 0) {
        contact = contacts->erase(contact);
      } else {
        ++contact;
      }

      param.unknown38.unknown00 &= ~(CONTACT_FLAG_UNKNOWN_0 | CONTACT_FLAG_UNKNOWN_1 | CONTACT_FLAG_UNKNOWN_2);
    }
  }
}

void ColiManager::Impl::postUpdate() {
  updateRelease();
  for (mm::mtl::IntrusiveList<ColiObject>::iterator it = unknown00.begin(); it != unknown00.end(); ++it) {
    it->postUpdate();
  }

  if (m_interface != nullptr) {
    m_interface->consistentUpdate();
  }
}

void ColiManager::Impl::tail() {
  if (m_interface != nullptr) {
    m_interface->tail();
  }
}

u32 ColiManager::Impl::getFrameCount() const { return ml::WorkCpu::getFrameCount(); }

void ColiManager::Impl::destroyContactTable() {
  for (ContactTable::iterator it = unknown70.begin(); it != unknown70.end(); ++it) {
    mm::mtl::List<ContactParam> *contacts = it->unknown08;
    contacts->clear();
    delete contacts;
  }

  unknown70.clear();
}

mm::mtl::List<ColiManager::Impl::ContactParam> *ColiManager::Impl::getContactList(u32 handle) {
  for (ContactTable::iterator it = unknown70.begin(); it != unknown70.end(); ++it) {
    if (it->unknown00 == handle) {
      return it->unknown08;
    }
  }

  return nullptr;
}

void ColiManager::Impl::addContactList(ColiObject *object, ColiObject *other, const ContactParam &param) {
  if (object->isChar() && other->isChar()) {
    // The contact list of a character exists, so the search has no end test.
    u32 handle = object->m_coliObjUserData.unknown08;
    ContactTable::iterator table = unknown70.begin();
    while (table->unknown00 != handle) {
      ++table;
    }

    mm::mtl::List<ContactParam> *contacts = table->unknown08;
    mm::mtl::List<ContactParam>::iterator contact = contacts->begin();
    for (; contact != contacts->end(); ++contact) {
      ContactParam &found = *contact;
      if (found.unknown34 == other->m_coliObjUserData.unknown08) {
        if (found.unknown10 == unknown28) {
          return;
        }

        found.unknown38.unknown00 |= CONTACT_FLAG_UNKNOWN_1;
        found.unknown00 = param.unknown00;
        found.unknown20 = param.unknown20;
        found.unknown10 = param.unknown10;
        return;
      }
    }

    ContactParam added;
    added.unknown00 = param.unknown00;
    added.unknown20 = param.unknown20;
    added.unknown10 = unknown28;
    added.unknown30 = object->m_coliObjUserData.unknown08;
    added.unknown34 = other->m_coliObjUserData.unknown08;
    added.unknown38 = CONTACT_FLAG_UNKNOWN_0 | CONTACT_FLAG_UNKNOWN_1;
    contacts->insert(contacts->end(), added);
  }
}

void ColiManager::Impl::makeContactList(ColiObject *object, TColiCheckResult<256> &result, mm::mtl::List<ContactParam> *contacts) {
  u32 count = result.getCount();
  for (u32 i = 0; i < count; i++) {
    ContactParam param(object->m_coliObjUserData.unknown08);
    u32 handle = result.getHandle(i);
    param.unknown34 = handle;
    ColiObject *other = static_cast<ColiObject *>(m_pointerMap.getPtr(handle));
    if (other == nullptr || other == object || other->getRefCount() == 1) {
      continue;
    }

    bool isContact = false;
    for (mm::mtl::List<ContactParam>::iterator contact = contacts->begin(); contact != contacts->end(); ++contact) {
      ContactParam &found = *contact;
      if (found.unknown34 == handle) {
        if (found.unknown10 != unknown28) {
          found.unknown38.unknown00 |= CONTACT_FLAG_UNKNOWN_1;
          found.unknown00 = result.getPosition(i);
          found.unknown20 = result.getNormal(i);
          found.unknown10 = unknown28;
          addContactList(other, object, found);
        }
        isContact = true;
        break;
      }
    }

    if (!isContact) {
      param.unknown38 = CONTACT_FLAG_UNKNOWN_0 | CONTACT_FLAG_UNKNOWN_1;
      param.unknown00 = result.getPosition(i);
      param.unknown20 = result.getNormal(i);
      param.unknown10 = unknown28;
      contacts->push_back(param);
      addContactList(other, object, param);
    }
  }
}

ColiObject *ColiManager::Impl::getObject(u32 handle, bool isCheck) const {
  if (isCheck && !m_pointerMap.isValid(handle)) {
    return nullptr;
  }

  return static_cast<ColiObject *>(m_pointerMap.getPtr(handle));
}

bool ColiManager::Impl::isContactList(mm::mtl::List<ContactParam> &contacts, u32 handle) {
  for (mm::mtl::List<ContactParam>::iterator contact = contacts.begin(); contact != contacts.end(); ++contact) {
    if ((*contact).unknown34 == handle) {
      return true;
    }
  }

  return false;
}

void ColiManager::Impl::sendRemoveEvent(u32 handle) {
  ColiObject *object = static_cast<ColiObject *>(m_pointerMap.getPtr(handle));
  if (object == nullptr) {
    return;
  }

  for (ContactTable::iterator it = unknown70.begin(); it != unknown70.end(); ++it) {
    mm::mtl::List<ContactParam> *contacts = it->unknown08;
    if (it->unknown00 == handle) {
      for (mm::mtl::List<ContactParam>::iterator contact = contacts->begin(); contact != contacts->end(); ++contact) {
        ColiObject *other = static_cast<ColiObject *>(m_pointerMap.getPtr((*contact).unknown34));
        IColiEventListener::LeaveInfo leaveInfo = {object, other};
        IColiEventListener::LeaveInfo otherLeaveInfo = {other, object};
        if (((*contact).unknown38.unknown00 & CONTACT_FLAG_UNKNOWN_0) != 0) {
          object->leave(leaveInfo);
          other->leave(otherLeaveInfo);
        }
      }
      return;
    }

    ColiObject *owner = static_cast<ColiObject *>(m_pointerMap.getPtr(it->unknown00));
    for (mm::mtl::List<ContactParam>::iterator contact = contacts->begin(); contact != contacts->end();) {
      if ((*contact).unknown34 == handle) {
        IColiEventListener::LeaveInfo leaveInfo = {owner, object};
        IColiEventListener::LeaveInfo otherLeaveInfo = {object, owner};
        owner->leave(leaveInfo);
        object->leave(otherLeaveInfo);
        contact = contacts->erase(contact);
      } else {
        ++contact;
      }
    }
  }
}

bool ColiManager::Impl::isValidObject(u32 handle) { return m_pointerMap.isValid(handle); }

void ColiManager::Impl::registObject(ColiObject *object) {
  object->setHandle(m_pointerMap.regist(object) | HANDLE_FLAG_UNKNOWN_31);
  object->addRef();
  unknown00.push_back(object);
  if (object->isGrand()) {
    m_groundObject = object;
  }

  if (object->isChar()) {
    // __LINE__ of the game: it is the line argument of the operator new.
#line 771
    mm::mtl::List<ContactParam> *contacts = new (unknown30, 16, __FILE__, __LINE__) mm::mtl::List<ContactParam>(unknown30);
    contacts->reserve(CONTACT_LIST_RESERVE_UNKNOWN_8);
    unknown70.push_back(ListParam(object->m_coliObjUserData.unknown08, contacts));
  }
}

void ColiManager::Impl::removeObject(ColiObject *object) {
  for (ContactTable::iterator it = unknown70.begin(); it != unknown70.end(); ++it) {
    if (it->unknown00 == object->m_coliObjUserData.unknown08) {
      mm::mtl::List<ContactParam> *contacts = it->unknown08;
      unknown70.erase(it);
      contacts->clear();
      delete contacts;
      break;
    }
  }

  if (object->m_coliObjUserData.unknown08 != 0) {
    m_pointerMap.remove(object->m_coliObjUserData.unknown08);
  }

  unknown00.erase(object);
  if (m_groundObject == object) {
    m_groundObject = nullptr;
  }
}

void ColiManager::Impl::cleanupObject(ColiObject *object) { sendRemoveEvent(object->m_coliObjUserData.unknown08); }

void ColiManager::Impl::openDebugWindow() {
  if (m_interface != nullptr) {
    m_interface->openDebugWindow(Framework::get()->unknown50);
  }
}

bool ColiManager::Impl::isGblId(u32 id) {
  if (m_interface == nullptr) {
    return false;
  }

  return m_interface->isGblId(id) == 0;
}

void ColiManager::Impl::setGblId(u32 id, bool isGlobal) {
  if (m_interface != nullptr) {
    m_interface->setGblId(id, isGlobal);
  }
}

void *ColiManager::Impl::getGblIdTbl() {
  if (m_interface != nullptr) {
    return m_interface->getGblIdTbl();
  }

  return nullptr;
}

ColiManager::ColiManager(mm::mtl::IAllocator *allocator, u32 capacity)
// __LINE__ of the game: it is the line argument of the operator new.
#line 884
    : unknown18(new (allocator, 8, __FILE__, __LINE__) Impl(allocator, capacity)) {
}

ColiManager::~ColiManager() {}

bool ColiManager::initialize() { return unknown18->initialize(); }

bool ColiManager::finalize() { return unknown18->finalize(); }

void ColiManager::update() {
  if (isFinalized()) {
    return;
  }

  unknown18->update();
}

void ColiManager::postUpdate() {
  if (isFinalized()) {
    return;
  }

  unknown18->postUpdate();
}

void ColiManager::tail() {
  if (isFinalized()) {
    return;
  }

  unknown18->tail();
}

void ColiManager::registObject(ColiObject *object) { unknown18->registObject(object); }

void ColiManager::removeObject(ColiObject *object) { unknown18->removeObject(object); }

void ColiManager::cleanupObject(ColiObject *object) { unknown18->cleanupObject(object); }

const idcoli::IDColiManager *ColiManager::getInterface() const { return unknown18->m_interface; }

idcoli::IDColiManager *ColiManager::getInterface() { return unknown18->m_interface; }

void ColiManager::openDebugWindow() { unknown18->openDebugWindow(); }

ColiObject *ColiManager::getGroundObject() { return unknown18->m_groundObject; }

ColiObject *ColiManager::getObject(u32 handle) const {
  const PointerMap &objectMap = unknown18->m_pointerMap;
  if (objectMap.isValid(handle)) {
    return static_cast<ColiObject *>(objectMap.getPtr(handle));
  }

  return nullptr;
}

bool ColiManager::isGblId(u32 id) { return unknown18->isGblId(id); }

void ColiManager::setGblId(u32 id, bool isGlobal) { unknown18->setGblId(id, isGlobal); }

void *ColiManager::getGblIdTbl() { return unknown18->getGblIdTbl(); }

} // namespace fw
