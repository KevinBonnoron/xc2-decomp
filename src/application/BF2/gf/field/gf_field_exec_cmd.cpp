#include "gf/field/gf_field_exec_cmd.h"

#include <string.h>

#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/animation/gf_com_evt_anim.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gmk/gmk_manager.h"

namespace gmk {
class AGmkBase;
} // namespace gmk

namespace gf {

template <typename T> void TFieldExecCmd<T>::create(const CreateInfo &info) {
  dispose();
  unknown00 = info.unknown00;
  unknown08 = info.unknown08;
  unknown2c = info.unknown2c;
}

template <typename T> void TFieldExecCmd<T>::update(f32 deltaTime) {
  unknown35 = false;
  if (!isArmed() || unknown34) {
    return;
  }

  GfObjAcc acc(unknown00);
  GfObj *obj = acc.getObj();
  if (obj == nullptr) {
    dispose();
    return;
  }

  T *comAsm = obj->getComponent<T>();
  bool isExec = true;
  if (comAsm != nullptr && obj->getComponent<GfComModel>() != nullptr) {
    isExec = execCmd(*comAsm, unknown08.c_str());
  }
  unknown34 = isExec;
  unknown35 = isExec;
  unknown30 += deltaTime;
  if (unknown2c < unknown30) {
    comAsm->getStateName();
    gmk::AGmkBase *gmk = gmk::getBindedGmkInst(unknown00);
    if (gmk != nullptr) {
      gmk::debugGetGmkBdatSheetName(*gmk);
      gmk::debugGetGmkBdatRowName(*gmk);
    }
    mm::mtl::FixStr<32> state = unknown08;
    state.unknown002(0) = 'S';
    comAsm->setState(state.c_str());
    unknown34 = true;
    unknown35 = true;
  }
}

template <typename T> bool TFieldExecCmd<T>::execCmd(T &comAsm, const char *command) const {
  const char *stateName = comAsm.getStateName();
  if (stateName == nullptr) {
    return false;
  }

  mm::mtl::FixStr<32> state = comAsm.getStateName();
  if (strcmp(command + 1, state.c_str() + 1) == 0) {
    return true;
  }

  return comAsm.execCmd(command);
}

template class TFieldExecCmd<GfComAsm>;
template class TFieldExecCmd<GfComEvtAnim>;

} // namespace gf
