#include "cloud/cloud_mdl_list_man.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_parts.h"
#include "mtl/alloc_handle.h"

namespace cloud {

CloudMdlListMan::CloudMdlListMan() : unknown00(nullptr), unknown08(nullptr) {}

CloudMdlListMan::~CloudMdlListMan() { releaseAll(); }

void CloudMdlListMan::releaseAll() {
  CloudMdlParts *object = unknown00;
  while (object != nullptr) {
    CloudMdlParts *next = object->unknownc0;
    delete object;
    object = next;
  }
  unknown00 = nullptr;
  unknown08 = nullptr;
}

void CloudMdlListMan::update() {}

void CloudMdlListMan::calcZSort() {
  CloudMdlParts *object = unknown00;
  unknown00 = nullptr;
  unknown08 = object;
  if (object == nullptr) {
    return;
  }
  for (CloudMdlParts *next = object->unknownc0; next != nullptr; object = next, next = next->unknownc0) {
    if (object->unknown72 > next->unknown72) {
      unknown08 = object;
      changeObj(object, next);
      if (unknown00 == nullptr) {
        unknown00 = next;
      }
    } else {
      unknown08 = next;
      if (unknown00 == nullptr) {
        unknown00 = object;
      }
    }
  }
  if (unknown00 == nullptr) {
    unknown00 = object;
  }
}

// Keep the nullptr arms: with one store of prev/next after each test, calcZSort exchanges x10 and x11 (17 rows).
void CloudMdlListMan::changeObj(CloudMdlParts *oldObj, CloudMdlParts *newObj) {
  CloudMdlParts *prev = oldObj->unknownc8;
  CloudMdlParts *next = newObj->unknownc0;
  if (prev != nullptr) {
    prev->unknownc0 = newObj;
    newObj->unknownc8 = prev;
  } else {
    newObj->unknownc8 = nullptr;
  }
  if (next != nullptr) {
    next->unknownc8 = oldObj;
    oldObj->unknownc0 = next;
  } else {
    oldObj->unknownc0 = nullptr;
  }
  oldObj->unknownc8 = newObj;
  newObj->unknownc0 = oldObj;
}

CloudMdlParts *CloudMdlListMan::createObj() {
  CloudMdlParts *object = new (CloudMan::get()->unknown10) CloudMdlParts();
  if (unknown08 != nullptr) {
    unknown08->unknownc0 = object;
    object->unknownc8 = unknown08;
  } else {
    unknown00 = object;
  }
  unknown08 = object;
  return object;
}

void CloudMdlListMan::releaseObj(CloudMdlParts *&obj) {
  CloudMdlParts *next = obj->unknownc0;
  CloudMdlParts *prev = obj->unknownc8;
  if (prev == nullptr) {
    if (next == nullptr) {
      unknown00 = nullptr;
      unknown08 = nullptr;
    } else {
      unknown00 = next;
      next->unknownc8 = nullptr;
    }
  } else if (next == nullptr) {
    unknown08 = prev;
    prev->unknownc0 = nullptr;
  } else {
    prev->unknownc0 = next;
    // The game reloads obj here; keep the link stores through obj rather than the next/prev locals.
    obj->unknownc0->unknownc8 = obj->unknownc8;
  }
  if (obj != nullptr) {
    delete obj;
    obj = nullptr;
  }
}

} // namespace cloud

#include "cloud_mdl_data_obj.cpp"
#include "cloud_mdl_parts.cpp"
