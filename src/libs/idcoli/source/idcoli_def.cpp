#include "idcoli/idcoli.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace idcoli {

IDColiDef::IDColiDef() {
  unknown00 = false;
  unknown04 = 0.0f;
  unknown01 = true;
  unknown02 = true;
  m_iDColiCallBack = nullptr;
}

bool IDColiDef::testLine(const mm::Vec3 &start, const mm::Vec3 &end) {
  IDColiInput input;
  IDColiInputUtil::getLine(input, start, end, true);
  if (input.unknown98 <= 0.0001f) {
    return false;
  }
  input.unknowna0 = unknown04;
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = m_iDColiCallBack;
  if (unknown10.unknown00 == 0 && m_iDColiCallBack == nullptr) {
    if (unknown01) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrand *>(object)->unknown051(unknown10, input)) {
          return true;
        }
      }
    }
    if (unknown02) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrdChar *>(object)->testLine(unknown10, input)) {
          return true;
        }
      }
    }
    if (unknown00) {
      IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
      tree.startTreeAaBbMode(input.unknown00, input.unknown10);
      ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          if (object->testCheckLine(unknown10, input)) {
            return true;
          }
        }
      }
    }
    return false;
  }

  bool isHit = false;
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      unknown10.unknownf8 = object;
      unknown10.unknownf0 = object->m_userData;
      isHit |= static_cast<IDColiObjGrand *>(object)->unknown051(unknown10, input);
    }
  }
  if (unknown02) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
      IDColiObj *owner = static_cast<IDColiObjGrdChar *>(object)->m_iDColiObj;
      unknown10.unknownf8 = owner;
      unknown10.unknownf0 = owner->m_userData;
      isHit |= static_cast<IDColiObjGrdChar *>(object)->testLine(unknown10, input);
    }
  }
  if (unknown00) {
    IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
    tree.startTreeAaBbMode(input.unknown00, input.unknown10);
    ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
    if (unknown10.unknown00 == 0) {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testCheckLine(unknown10, input);
        }
      }
    } else {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testResultLine(unknown10, input);
        }
      }
    }
  }
  if (!isHit) {
    return false;
  }
  if (unknown10.unknown00 == 1 && m_iDColiCallBack != nullptr) {
    m_iDColiCallBack->coli_param_callback(unknown10.unknown98, unknown10.unknown10);
  }
  return true;
}

bool IDColiDef::testRay(const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength) {
  IDColiInput input;
  IDColiInputUtil::getRay(input, start, direction, length, -backLength, true);
  input.unknowna0 = unknown04;
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = m_iDColiCallBack;
  if (unknown10.unknown00 == 0 && m_iDColiCallBack == nullptr) {
    if (unknown01) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrand *>(object)->unknown052(unknown10, input)) {
          return true;
        }
      }
    }
    if (unknown02) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrdChar *>(object)->testRay(unknown10, input)) {
          return true;
        }
      }
    }
    if (unknown00) {
      IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
      tree.startTreeAaBbMode(input.unknown00, input.unknown10);
      ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          if (object->testCheckRay(unknown10, input)) {
            return true;
          }
        }
      }
    }
    return false;
  }

  bool isHit = false;
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      unknown10.unknownf8 = object;
      unknown10.unknownf0 = object->m_userData;
      isHit |= static_cast<IDColiObjGrand *>(object)->unknown052(unknown10, input);
    }
  }
  if (unknown02) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
      IDColiObj *owner = static_cast<IDColiObjGrdChar *>(object)->m_iDColiObj;
      unknown10.unknownf8 = owner;
      unknown10.unknownf0 = owner->m_userData;
      isHit |= static_cast<IDColiObjGrdChar *>(object)->testRay(unknown10, input);
    }
  }
  if (unknown00) {
    IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
    tree.startTreeAaBbMode(input.unknown00, input.unknown10);
    ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
    if (unknown10.unknown00 == 0) {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testCheckRay(unknown10, input);
        }
      }
    } else {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testResultRay(unknown10, input);
        }
      }
    }
  }
  if (!isHit) {
    return false;
  }
  if (unknown10.unknown00 == 1 && m_iDColiCallBack != nullptr) {
    if (unknown10.unknownb0) {
      m_iDColiCallBack->coli_param_callback(unknown10.unknown98, unknown10.unknown10);
    }
    if (unknown10.unknownb1) {
      m_iDColiCallBack->coli_param_callback(unknown10.unknowna8, unknown10.unknown50);
    }
  }
  return true;
}

bool IDColiDef::testSphere(const mm::Vec3 &center, f32 radius) {
  IDColiInput input;
  IDColiInputUtil::getSphere(input, center, radius, true);
  input.unknowna0 = unknown04;
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = m_iDColiCallBack;
  if (unknown10.unknown00 == 0 && m_iDColiCallBack == nullptr) {
    if (unknown01) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrand *>(object)->unknown053(unknown10, input, false)) {
          return true;
        }
      }
    }
    if (unknown02) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrdChar *>(object)->testSphere(unknown10, input)) {
          return true;
        }
      }
    }
    if (unknown00) {
      IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
      tree.startTreeAaBbMode(input.unknown00, input.unknown10);
      ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          if (object->testCheckSphere(unknown10, input)) {
            return true;
          }
        }
      }
    }
    return false;
  }

  bool isHit = false;
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      unknown10.unknownf8 = object;
      unknown10.unknownf0 = object->m_userData;
      isHit |= static_cast<IDColiObjGrand *>(object)->unknown053(unknown10, input, false);
    }
  }
  if (unknown02) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
      IDColiObj *owner = static_cast<IDColiObjGrdChar *>(object)->m_iDColiObj;
      unknown10.unknownf8 = owner;
      unknown10.unknownf0 = owner->m_userData;
      isHit |= static_cast<IDColiObjGrdChar *>(object)->testSphere(unknown10, input);
    }
  }
  if (unknown00) {
    IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
    tree.startTreeAaBbMode(input.unknown00, input.unknown10);
    ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
    if (unknown10.unknown00 == 0) {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testCheckSphere(unknown10, input);
        }
      }
    } else {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testResultSphere(unknown10, input);
        }
      }
    }
  }
  if (!isHit) {
    return false;
  }
  if (unknown10.unknown00 == 1 && m_iDColiCallBack != nullptr) {
    m_iDColiCallBack->coli_param_callback(unknown10.unknown98, unknown10.unknown10);
  }
  return true;
}

bool IDColiDef::testCapsule(const mm::Vec3 &start, const mm::Vec3 &end, f32 radius) {
  IDColiInput input;
  IDColiInputUtil::getCapsule(input, start, end, radius, true);
  input.unknowna0 = unknown04;
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = m_iDColiCallBack;
  if (unknown10.unknown00 == 0 && m_iDColiCallBack == nullptr) {
    if (unknown01) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrand *>(object)->unknown054(unknown10, input, false)) {
          return true;
        }
      }
    }
    if (unknown02) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        if (static_cast<IDColiObjGrdChar *>(object)->testCapsule(unknown10, input)) {
          return true;
        }
      }
    }
    if (unknown00) {
      IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
      tree.startTreeAaBbMode(input.unknown00, input.unknown10);
      ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          if (object->testCheckCapsule(unknown10, input)) {
            return true;
          }
        }
      }
    }
    return false;
  }

  bool isHit = false;
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      unknown10.unknownf8 = object;
      unknown10.unknownf0 = object->m_userData;
      isHit |= static_cast<IDColiObjGrand *>(object)->unknown054(unknown10, input, false);
    }
  }
  if (unknown02) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
      IDColiObj *owner = static_cast<IDColiObjGrdChar *>(object)->m_iDColiObj;
      unknown10.unknownf8 = owner;
      unknown10.unknownf0 = owner->m_userData;
      isHit |= static_cast<IDColiObjGrdChar *>(object)->testCapsule(unknown10, input);
    }
  }
  if (unknown00) {
    IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
    tree.startTreeAaBbMode(input.unknown00, input.unknown10);
    ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
    if (unknown10.unknown00 == 0) {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testCheckCapsule(unknown10, input);
        }
      }
    } else {
      for (; list != nullptr; list = tree.unknown033()) {
        for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
          IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
          unknown10.unknownf8 = object;
          unknown10.unknownf0 = object->m_userData;
          isHit |= object->testResultCapsule(unknown10, input);
        }
      }
    }
  }
  if (!isHit) {
    return false;
  }
  if (unknown10.unknown00 == 1 && m_iDColiCallBack != nullptr) {
    m_iDColiCallBack->coli_param_callback(unknown10.unknown98, unknown10.unknown10);
  }
  return true;
}

bool IDColiDef::testAaBb(const mm::Vec3 &max, const mm::Vec3 &min) {
  IDColiInput input;
  IDColiInputUtil::getAaBb(input, max, min);
  input.unknowna0 = unknown04;
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = nullptr;
  unknown10.unknown030();
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      if (static_cast<IDColiObjGrand *>(object)->unknown034(unknown10, input)) {
        return true;
      }
    }
  }
  return false;
}

// 0x71008c96ac. Each case is testSphere or testCapsule written out (ruling 8), with the walk of the character tree replaced by a walk of the sweep lists of the object:
// the game shares none of it. Measured against the game's 1007 instructions: a static helper holding one case gives 1078, one holding only the walk of the hit pass 1044.
bool IDColiDef::testCharColiObj(IDColiObj *object, f32 range) {
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = m_iDColiCallBack;
  unknown10.unknown108 = object;
  IDColiObjBase *base = static_cast<IDColiObjBase *>(object);
  switch (base->unknownc4) {
  case IDColiBaseType_UNKNOWN_0:
  case IDColiBaseType_UNKNOWN_4: {
    const CLSphereWork *sphere = reinterpret_cast<const CLSphereWork *>(base->unknownd0);
    IDColiInput input;
    IDColiInputUtil::getSphere(input, sphere->unknown00, sphere->unknown10 + range, true);
    input.unknowna0 = unknown04;
    if (unknown10.unknown00 == 0 && m_iDColiCallBack == nullptr) {
      if (unknown01) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
          if (static_cast<IDColiObjGrand *>(object)->unknown053(unknown10, input, false)) {
            return true;
          }
        }
      }
      if (unknown02) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
          if (static_cast<IDColiObjGrdChar *>(object)->testSphere(unknown10, input)) {
            return true;
          }
        }
      }
      if (unknown00) {
        IDColiObjBase *prev = base->unknown188[0];
        IDColiObjBase *next = base->unknown198[0];
        for (IDColiObjBase *node = unknown172(base, range, prev); node != nullptr; node = unknown172(base, range, prev)) {
          if (static_cast<IDColiObjCharCheck *>(node)->testCheckSphere(unknown10, input)) {
            return true;
          }
        }
        for (IDColiObjBase *node = unknown173(base, range, next); node != nullptr; node = unknown173(base, range, next)) {
          if (static_cast<IDColiObjCharCheck *>(node)->testCheckSphere(unknown10, input)) {
            return true;
          }
        }
      }
      break;
    }

    bool isHit = false;
    if (unknown01) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        unknown10.unknownf8 = object;
        unknown10.unknownf0 = object->m_userData;
        isHit |= static_cast<IDColiObjGrand *>(object)->unknown053(unknown10, input, false);
      }
    }
    if (unknown02) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        IDColiObj *owner = static_cast<IDColiObjGrdChar *>(object)->m_iDColiObj;
        unknown10.unknownf8 = owner;
        unknown10.unknownf0 = owner->m_userData;
        isHit |= static_cast<IDColiObjGrdChar *>(object)->testSphere(unknown10, input);
      }
    }
    if (unknown00) {
      IDColiObjBase *prev = base->unknown188[0];
      IDColiObjBase *next = base->unknown198[0];
      if (unknown10.unknown00 == 0) {
        for (IDColiObjBase *node = unknown172(base, range, prev); node != nullptr; node = unknown172(base, range, prev)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testCheckSphere(unknown10, input);
        }
        for (IDColiObjBase *node = unknown173(base, range, next); node != nullptr; node = unknown173(base, range, next)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testCheckSphere(unknown10, input);
        }
      } else {
        for (IDColiObjBase *node = unknown172(base, range, prev); node != nullptr; node = unknown172(base, range, prev)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testResultSphere(unknown10, input);
        }
        for (IDColiObjBase *node = unknown173(base, range, next); node != nullptr; node = unknown173(base, range, next)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testResultSphere(unknown10, input);
        }
      }
    }
    if (!isHit) {
      return false;
    }
    if (unknown10.unknown00 == 1 && m_iDColiCallBack != nullptr) {
      m_iDColiCallBack->coli_param_callback(unknown10.unknown98, unknown10.unknown10);
    }
    return true;
  }
  case IDColiBaseType_UNKNOWN_2:
  case IDColiBaseType_UNKNOWN_3: {
    const CLCapsuleWork *capsule = reinterpret_cast<const CLCapsuleWork *>(base->unknownd0);
    IDColiInput input;
    IDColiInputUtil::getCapsule(input, capsule->unknown00, capsule->unknown10, capsule->unknown50 + range, true);
    input.unknowna0 = unknown04;
    if (unknown10.unknown00 == 0 && m_iDColiCallBack == nullptr) {
      if (unknown01) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
          if (static_cast<IDColiObjGrand *>(object)->unknown054(unknown10, input, false)) {
            return true;
          }
        }
      }
      if (unknown02) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
          if (static_cast<IDColiObjGrdChar *>(object)->testCapsule(unknown10, input)) {
            return true;
          }
        }
      }
      if (unknown00) {
        IDColiObjBase *prev = base->unknown188[0];
        IDColiObjBase *next = base->unknown198[0];
        for (IDColiObjBase *node = unknown172(base, range, prev); node != nullptr; node = unknown172(base, range, prev)) {
          if (static_cast<IDColiObjCharCheck *>(node)->testCheckCapsule(unknown10, input)) {
            return true;
          }
        }
        for (IDColiObjBase *node = unknown173(base, range, next); node != nullptr; node = unknown173(base, range, next)) {
          if (static_cast<IDColiObjCharCheck *>(node)->testCheckCapsule(unknown10, input)) {
            return true;
          }
        }
      }
      break;
    }

    bool isHit = false;
    if (unknown01) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        unknown10.unknownf8 = object;
        unknown10.unknownf0 = object->m_userData;
        isHit |= static_cast<IDColiObjGrand *>(object)->unknown054(unknown10, input, false);
      }
    }
    if (unknown02) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        IDColiObj *owner = static_cast<IDColiObjGrdChar *>(object)->m_iDColiObj;
        unknown10.unknownf8 = owner;
        unknown10.unknownf0 = owner->m_userData;
        isHit |= static_cast<IDColiObjGrdChar *>(object)->testCapsule(unknown10, input);
      }
    }
    if (unknown00) {
      IDColiObjBase *prev = base->unknown188[0];
      IDColiObjBase *next = base->unknown198[0];
      if (unknown10.unknown00 == 0) {
        for (IDColiObjBase *node = unknown172(base, range, prev); node != nullptr; node = unknown172(base, range, prev)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testCheckCapsule(unknown10, input);
        }
        for (IDColiObjBase *node = unknown173(base, range, next); node != nullptr; node = unknown173(base, range, next)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testCheckCapsule(unknown10, input);
        }
      } else {
        for (IDColiObjBase *node = unknown172(base, range, prev); node != nullptr; node = unknown172(base, range, prev)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testResultCapsule(unknown10, input);
        }
        for (IDColiObjBase *node = unknown173(base, range, next); node != nullptr; node = unknown173(base, range, next)) {
          unknown10.unknownf8 = node;
          unknown10.unknownf0 = node->m_userData;
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testResultCapsule(unknown10, input);
        }
      }
    }
    if (!isHit) {
      return false;
    }
    if (unknown10.unknown00 == 1 && m_iDColiCallBack != nullptr) {
      m_iDColiCallBack->coli_param_callback(unknown10.unknown98, unknown10.unknown10);
    }
    return true;
  }
  default:
    break;
  }
  return false;
}

bool IDColiDef::getAaBbPoliAaBb(mm::Vec3 &max, mm::Vec3 &min, const mm::Vec3 &inputMax, const mm::Vec3 &inputMin) {
  IDColiInput input;
  IDColiInputUtil::getAaBb(input, inputMax, inputMin);
  input.unknowna0 = unknown04;
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = nullptr;
  unknown10.unknown030();
  unknown10.unknown50.unknown00 = inputMin;
  unknown10.unknown50.unknown10 = inputMax;
  bool isHit = false;
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      isHit |= static_cast<IDColiObjGrand *>(object)->unknown035(unknown10, input);
    }
  }
  if (isHit) {
    max = unknown10.unknown50.unknown00;
    min = unknown10.unknown50.unknown10;
    max.x = max.x < inputMax.x ? max.x : inputMax.x;
    max.y = max.y < inputMax.y ? max.y : inputMax.y;
    max.z = max.z < inputMax.z ? max.z : inputMax.z;
    min.x = min.x > inputMin.x ? min.x : inputMin.x;
    min.y = min.y > inputMin.y ? min.y : inputMin.y;
    min.z = min.z > inputMin.z ? min.z : inputMin.z;
    return true;
  }
  max = inputMax;
  min = inputMin;
  return false;
}

} // namespace idcoli
