#include "cloud/cloud_obj_man.h"

#include "cloud/cloud_calc_params.h"
#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"
#include "cloud/cloud_obj.h"
#include "cloud/cloud_obj_flow.h"
#include "cloud/cloud_obj_mdl.h"
#include "cloud/cloud_obj_plane.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_obj_sky.h"
#include "mtl/alloc_handle.h"

// setMainRenderTarget is inlined by the game in alphaRender; keep its definition visible in this unit.
#include "cloud_calc_params.cpp"
// The game builds the cloud object files in one unit (0x71007b68b4 to 0x71007c1694), in this order: CloudCalcParams, CloudObjFlow (0x71007b761c), CloudObjMan (0x71007b87e0), the other objects,
// CloudObjReduction (0x71007bfe10) and CloudUniform (0x71007c0c9c). Functions of the last two also sit after their first callers earlier in the unit (CloudUniform::createUniform at 0x71007b6ce8).
#include "cloud_obj_flow.cpp"

namespace cloud {

namespace {

// Inferred role: links an object into the manager object list; original name unknown.
void unknown002(CloudObjMan *man, CloudObj *obj) {
  if (man->unknown08 != nullptr) {
    man->unknown08->unknown10 = obj;
    obj->unknown08 = man->unknown08;
    man->unknown08 = obj;
  } else {
    man->unknown00 = obj;
    man->unknown08 = obj;
    obj->unknown08 = nullptr;
  }
  obj->unknown10 = nullptr;
  obj->unknown18 = man;
}

} // namespace

CloudObjMan::CloudObjMan()
    : m_cloudObjFlow(nullptr), m_cloudObjMdl(nullptr), m_cloudObjPlane(nullptr), unknown58(true), unknown59(false), unknown5a(false), unknown5b(false), unknown5c(false), unknown5d(false),
      unknown5e(false), _5f{}, unknown61(false), unknown62(false), unknown63(false), _64{} {
  unknown67 = false;
  unknown68 = false;
  unknown69 = true;
  unknown66 = false;
  unknown10 = 0;
  unknown00 = nullptr;
  unknown08 = nullptr;
  unknown28 = 0;
  unknown18 = nullptr;
  unknown20 = nullptr;
  unknown38 = new (CloudMan::get()->unknown10) CloudCalcParams();
  unknown40 = new (CloudMan::get()->unknown10) CloudObjReduction();
}

void CloudObjMan::allRelease() {
  CloudMdlDataObj *data = unknown18;
  while (data != nullptr) {
    CloudMdlDataObj *next = data->unknown08;
    delete data;
    data = next;
  }
  unknown28 = 0;
  unknown18 = nullptr;
  unknown20 = nullptr;
  CloudObj *object = unknown00;
  while (object != nullptr) {
    CloudObj *next = object->unknown10;
    delete object;
    object = next;
  }
  unknown10 = 0;
  unknown00 = nullptr;
  unknown08 = nullptr;
}

CloudObjMan::~CloudObjMan() {
  allRelease();
  if (unknown40 != nullptr) {
    delete unknown40;
    unknown40 = nullptr;
  }
  if (unknown38 != nullptr) {
    delete unknown38;
    unknown38 = nullptr;
  }
}

void CloudObjMan::releaseMdlData(CloudMdlDataObj *mdlData) {
  CloudMdlDataObj *prev = mdlData->unknown00;
  CloudMdlDataObj *next = mdlData->unknown08;
  if (prev != nullptr) {
    if (next != nullptr) {
      prev->unknown08 = next;
      mdlData->unknown08->unknown00 = mdlData->unknown00;
    } else {
      unknown20 = prev;
      prev->unknown08 = nullptr;
    }
  } else if (next != nullptr) {
    unknown18 = next;
    next->unknown00 = nullptr;
  } else {
    unknown18 = nullptr;
    unknown20 = nullptr;
  }
  mdlData->unknown00 = nullptr;
  mdlData->unknown08 = nullptr;
  mdlData->unknown10 = nullptr;
  unknown28--;
  delete mdlData;
}

bool CloudObjMan::update(const ml::IDrDrawWorkInfo *workInfo) {
  unknown61 = false;
  unknown5e = false;
  unknown68 = false;
  unknown69 = true;
  unknown66 = false;
  unknown38->apply(workInfo);
  if (!isRender()) {
    return false;
  }
  unknown40->imgUpdate();
  for (CloudMdlDataObj *data = unknown18; data != nullptr;) {
    bool alive = data->update();
    CloudMdlDataObj *next = data->unknown08;
    if (!alive) {
      releaseMdlData(data);
    }
    data = next;
  }
  for (CloudObj *object = unknown00; object != nullptr; object = object->unknown10) {
    object->update();
  }
  if (!unknown61 && unknown5e && unknown68 && unknown69) {
    return false;
  }
  unknown38->parmUpdate();
  unknown40->update();
  return true;
}

CloudObjPlane *CloudObjMan::createPlane() {
  CloudObjPlane *plane = new (CloudMan::get()->unknown10) CloudObjPlane();
  m_cloudObjPlane = plane;
  unknown002(this, plane);
  unknown10++;
  return m_cloudObjPlane;
}

CloudObjMdl *CloudObjMan::createMdl() {
  CloudObjMdl *mdl = new (CloudMan::get()->unknown10) CloudObjMdl();
  m_cloudObjMdl = mdl;
  unknown002(this, mdl);
  unknown10++;
  return m_cloudObjMdl;
}

void CloudObjMan::creataFastSetup() {
  createFlow();
  createSky();
  createPlane();
  createMdl();
}

CloudObjSky *CloudObjMan::createSky() {
  CloudObjSky *sky = new (CloudMan::get()->unknown10) CloudObjSky();
  unknown002(this, sky);
  unknown10++;
  return sky;
}

CloudObjFlow *CloudObjMan::createFlow() {
  CloudObjFlow *flow = new (CloudMan::get()->unknown10) CloudObjFlow();
  m_cloudObjFlow = flow;
  unknown002(this, flow);
  unknown10++;
  return m_cloudObjFlow;
}

CloudMdlDataObj *CloudObjMan::createMdlData(const void *data) {
  CloudMdlDataObj *obj = new (CloudMan::get()->unknown10) CloudMdlDataObj();
  obj->create(data);
  CloudMdlDataObj **head = &unknown18;
  if (unknown20 != nullptr) {
    unknown20->unknown08 = obj;
    obj->unknown00 = unknown20;
    unknown20 = obj;
  } else {
    unknown18 = obj;
    unknown20 = obj;
    obj->unknown00 = nullptr;
  }
  obj->unknown08 = nullptr;
  obj->unknown10 = head;
  unknown28++;
  return obj;
}

bool CloudObjMan::isRender() const {
  if (unknown38->unknown420 == nullptr) {
    return false;
  }
  return unknown58;
}

void CloudObjMan::alphaRender(const ml::IDrDrawWorkInfo *workInfo) {
  unknown40->alphaFastRender();
  for (CloudObj *object = unknown00; object != nullptr; object = object->unknown10) {
    object->alphaRender();
  }
  for (CloudObj *object = unknown00; object != nullptr; object = object->unknown10) {
    object->alphaRenderSec();
  }
  unknown38->setMainRenderTarget();
}

} // namespace cloud

#include "cloud_obj_mdl.cpp"
#include "cloud_obj_plane.cpp"
#include "cloud_obj_reduction.cpp"
#include "cloud_obj_sky.cpp"
#include "cloud_uniform.cpp"
