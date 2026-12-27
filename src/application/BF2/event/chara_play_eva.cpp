#include "event/chara_play_eva.h"

#include "event/chara_manager.h"
#include "event/chara_obj.h"
#include "event/cmd_variable.h"
#include "event/extend.h"
#include "event/frame_manager.h"
#include "event/motstm_manager.h"
#include "event/res_manager.h"
#include "gf/event/gf_evt_model.h"
#include "gf/object/gf_obj_util.h"
#include "mm_mtl/singleton.h"

namespace event {

ICmd::RESULT CharaPlayEva::update(const Param &param) {
  if (unknown10 != nullptr && gf::GfObjUtil::getObj(unknown10->m_GF_OBJ_HANDLE) != nullptr) {
    CharaObj *chara = static_cast<CharaObj *>(param.val(0).getUserdata());
    f32 delta = chara->getFrameInfo().unknown0c;
    if (param.getFrame() <= 0) {
      const char *name = param.val(1).getStr();
      void *data;
      void *weaponData;
      u64 size;
      if (!mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
        data = mm::mtl::Singleton<ResManager>::getPtr()->adr(mm::mtl::Singleton<Extend>::getPtr()->eva(name), &size);
        weaponData = mm::mtl::Singleton<ResManager>::getPtr()->adr(mm::mtl::Singleton<Extend>::getPtr()->anm(name), &size);
      } else {
        data = mm::mtl::Singleton<MotstmManager>::getPtr()->adr(mm::mtl::Singleton<Extend>::getPtr()->eva(name), &size);
        weaponData = mm::mtl::Singleton<MotstmManager>::getPtr()->adr(mm::mtl::Singleton<Extend>::getPtr()->anm(name), &size);
      }
      if (data == nullptr) {
        return RESULT_UNKNOWN_1;
      }
      m_charaEvaPlayer.play(chara, unknown10, m_charaDysUpdater, data, weaponData, (unknown08 & FLAG_UNKNOWN_0) != 0, (unknown08 & FLAG_UNKNOWN_1) != 0, name, m_charaEvaPlayer.unknown001());
      f32 life = param.val(2).getF32();
      unknown20 = data;
      unknown28 = weaponData;
      unknown08 |= FLAG_UNKNOWN_2;
      unknown30 = life;
      if (life <= 0.0f) {
        unknown08 |= FLAG_UNKNOWN_3;
      } else {
        unknown08 &= ~FLAG_UNKNOWN_3;
      }
    }
    m_charaEvaPlayer.update(delta * param.val(3).getF32());
    if ((unknown08 & FLAG_UNKNOWN_3) != 0) {
      return RESULT_UNKNOWN_2;
    }
    unknown30 -= delta;
    if (!(unknown30 < 0.0f)) {
      return RESULT_UNKNOWN_2;
    }
    m_charaEvaPlayer.stop();
  }
  // Written out (ruling 8): term() without its flag test. As one helper called by both, update does not inline it (455 instructions against 611).
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && unknown20 != nullptr) {
    mm::mtl::Singleton<MotstmManager>::getPtr()->free(unknown20);
  }
  unknown20 = nullptr;
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && unknown28 != nullptr) {
    mm::mtl::Singleton<MotstmManager>::getPtr()->free(unknown28);
  }
  unknown28 = nullptr;
  unknown08 &= ~FLAG_UNKNOWN_2;
  return RESULT_UNKNOWN_1;
}

void CharaPlayEva::term() {
  if ((unknown08 & FLAG_UNKNOWN_2) != 0) {
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && unknown20 != nullptr) {
      mm::mtl::Singleton<MotstmManager>::getPtr()->free(unknown20);
    }
    unknown20 = nullptr;
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && unknown28 != nullptr) {
      mm::mtl::Singleton<MotstmManager>::getPtr()->free(unknown28);
    }
    unknown28 = nullptr;
    unknown08 &= ~FLAG_UNKNOWN_2;
  }
}

} // namespace event
