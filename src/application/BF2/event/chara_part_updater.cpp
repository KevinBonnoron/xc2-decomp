#include "event/chara_part_updater.h"

#include "fw/fw_model_object.h"
#include "gf/event/gf_evt_model.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "scn/scn_obj_acc.h"

namespace event {

CharaPartUpdater::CharaPartUpdater() : unknown08(gf::unknown020), unknown10(nullptr) {}

void CharaPartUpdater::create(gf::GF_OBJ_HANDLE *handle, gf::GfEvtModel *model) {
  this->unknown08 = handle;
  unknown10 = model;
}

void CharaPartUpdater::destroy() {
  unknown08 = gf::unknown020;
  unknown10 = nullptr;
  unknown18.clear();
}

void CharaPartUpdater::update(f32 delta) { updateRequest(); }

void CharaPartUpdater::updateRequest() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
  if (obj == nullptr) {
    return;
  }

  for (size_t i = 0; i < unknown18.size(); i++) {
    unknown001 &request = unknown18[i];
    auto applyMeshAlpha = [&request](gf::GfObjAcc &acc) {
      if (acc.getExtMeshMax() > 0) {
        int index = acc.getExtMeshIdx(request.unknown08);
        if (index >= 0) {
          acc.setExtMeshAlpha(index, request.unknown10);
        }
      }
    };
    switch (request.unknown00) {
    case TYPE_EXT_UNKNOWN_0: {
      gf::GfObjAcc acc(unknown08);
      applyMeshAlpha(acc);
    } break;
    case TYPE_EXT_UNKNOWN_2: {
      gf::GfComModel *model = obj->getComponent<gf::GfComModel>();
      if (model->unknown18->getInterface() != nullptr) {
        ml::ScnObjAccEtcParams etcParams(model->unknown18->getInterface());
        int index = etcParams.getIndex(request.unknown08);
        if (index >= 0) {
          etcParams.setPreParams(index, request.unknown10);
        }
      }
    } break;
    case TYPE_EXT_UNKNOWN_1: {
      // The game copies the pair of invalid handles from 0x7100f688e8; gf::unknown020 initializers become separate stores.
      gf::GF_OBJ_HANDLE *handles[2] = {reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1), reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1)};
      gf::GfEvtModel *model = unknown10;
      auto getWeapons = [&handles, model]() {
        handles[0] = model->getWeaponHandleRight();
        handles[1] = model->getWeaponHandleLeft();
      };
      // Grouping the two weapon cases or the two display cases below loses a compare (195 instructions instead of 196).
      switch (model->unknown18) {
      case gf::GF_EVT_MODEL_UNKNOWN_0:
        getWeapons();
        break;
      case gf::GF_EVT_MODEL_UNKNOWN_1:
        getWeapons();
        break;
      default:
        break;
      }
      for (gf::GF_OBJ_HANDLE *handle : handles) {
        if (handle != gf::unknown020) {
          gf::GfObjAcc acc(handle);
          applyMeshAlpha(acc);
        }
      }
    } break;
    }
  }

  // A range scan in the outer loop recomputes end() for erase (197 instructions at 0x71000bc8f0 instead of 196).
  auto eraseOne = [this]() {
    for (unknown001 &request : unknown18) {
      switch (request.unknown00) {
      case TYPE_EXT_UNKNOWN_0:
        unknown18.erase(&request);
        return true;
      case TYPE_EXT_UNKNOWN_1:
        unknown18.erase(&request);
        return true;
      case TYPE_EXT_UNKNOWN_2:
        if (request.unknown10 == 0.0f) {
          unknown18.erase(&request);
          return true;
        }
        break;
      }
    }
    return false;
  };
  while (eraseOne()) {
  }
}

void CharaPartUpdater::eraseRequest(TYPE type, const char *name) {
  for (unknown001 *it = unknown18.begin(); it != unknown18.end(); ++it) {
    if (it->unknown00 == type && __builtin_strcmp(it->unknown08, name) == 0) {
      unknown18.erase(it);
      return;
    }
  }
}

void CharaPartUpdater::setExtDisp(const char *name, bool isDisp) {
  if (unknown18.size() >= REQUEST_UNKNOWN_8) {
    unknown18.erase(unknown18.begin());
  }
  eraseRequest(TYPE_EXT_UNKNOWN_0, name);
  unknown001 request;
  request.unknown00 = TYPE_EXT_UNKNOWN_0;
  request.unknown08 = name;
  request.unknown10 = isDisp ? 1.0f : 0.0f;
  unknown18.push_back(request);
  updateRequest();
}

void CharaPartUpdater::setExtDispWeapon(const char *name, bool isDisp) {
  if (unknown18.size() >= REQUEST_UNKNOWN_8) {
    unknown18.erase(unknown18.begin());
  }
  eraseRequest(TYPE_EXT_UNKNOWN_0, name);
  unknown001 request;
  request.unknown00 = TYPE_EXT_UNKNOWN_1;
  request.unknown08 = name;
  request.unknown10 = isDisp ? 1.0f : 0.0f;
  unknown18.push_back(request);
  updateRequest();
}

void CharaPartUpdater::setExtParam(const char *name, f32 value) {
  if (unknown18.size() >= REQUEST_UNKNOWN_8) {
    unknown18.erase(unknown18.begin());
  }
  eraseRequest(TYPE_EXT_UNKNOWN_2, name);
  unknown001 request;
  request.unknown00 = TYPE_EXT_UNKNOWN_2;
  request.unknown08 = name;
  request.unknown10 = value;
  unknown18.push_back(request);
  updateRequest();
}

} // namespace event
