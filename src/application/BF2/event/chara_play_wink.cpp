#include "event/chara_play_wink.h"

#include <math.h>

#include "bdat.h"
#include "event/chara_lens_player.h"
#include "event/chara_obj.h"
#include "event/chara_play_facial.h"
#include "event/chara_set_tar.h"
#include "event/chara_wink_player.h"
#include "event/cmd_variable.h"
#include "event/frame_manager.h"
#include "event/i_attach_actor.h"
#include "event/manager.h"
#include "event/object_chara.h"
#include "event/object_manager.h"
#include "event/skip_manager.h"
#include "fw/fw_debug.h"
#include "gf/object/gf_obj_util.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/singleton.h"

namespace gf {
class GfObj;
} // namespace gf

namespace event {

void CharaPlayWink::init() { unknown08 = 0; }

void CharaPlayWink::term() { idle(); }

void CharaPlayWink::play(int type, f32 life, bool isLens, const mm::Vec2 &lens, ObjectChara *target, bool isBlendIn, bool isBlendOut) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj != nullptr) {
    u32 isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    unsigned char *bdat = Bdat::getFP("EVT_winktype");
    const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "name", type, 7));
    switch (type) {
    case 0:
      m_charaWinkPlayer->idle(isSkip);
      break;
    case 1:
      m_charaWinkPlayer->open(isSkip);
      break;
    case 2:
      m_charaWinkPlayer->close(isSkip);
      break;
    }
    bool isBlendLens = !mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && isBlendIn;
    mm::Vec2 value = lens;
    if (isLens) {
      if (target != nullptr) {
        value = calcLensXYFromTarAxis(target->getEyePos());
      }
    }
    m_charaLensPlayer->setManualTarget(isLens, value, !isBlendLens);
    unknown60 = life;
    unknown68 = name;
    setFlag(FLAG_UNKNOWN_0, isLens);
    setFlag(FLAG_UNKNOWN_3, isBlendOut);
    unknown70 = lens;
    m_objectChara = target;
  }
  setFlag(FLAG_UNKNOWN_1, true);
  setFlag(FLAG_UNKNOWN_2, life <= 0.0f);
}

mm::Vec2 CharaPlayWink::calcLensXYFromTarAxis(const mm::Vec3 &target) {
  mm::Vec2 result(0.0f, 0.0f);
  if (m_iAttachActor != nullptr) {
    mm::Mat44 mat;
    if (m_iAttachActor->getBoneMatGlobal(mat, "JU_head")) {
      unknown50 = mat.unknown004();
      if (!(fabsf(unknown50.x - target.x) <= 0.000001f && fabsf(unknown50.y - target.y) <= 0.000001f && fabsf(unknown50.z - target.z) <= 0.000001f)) {
        mm::Vec3 direction = target - unknown50;
        f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        mat.setTrans(mm::Vec3::zero);
        mm::Vec3 axis = unknown40 * length;
        mm::Vec3 from(axis.x * mat.rows[0][0] + axis.y * mat.rows[1][0] + axis.z * mat.rows[2][0] + mat.rows[3][0],
                      axis.x * mat.rows[0][1] + axis.y * mat.rows[1][1] + axis.z * mat.rows[2][1] + mat.rows[3][1],
                      axis.x * mat.rows[0][2] + axis.y * mat.rows[1][2] + axis.z * mat.rows[2][2] + mat.rows[3][2]);
        result = CharaSetTar::calcLensUV(from, direction);
      }
    }
  }
  return result;
}

void CharaPlayWink::update() {
  if ((unknown08 & FLAG_UNKNOWN_0) != 0 && m_objectChara != nullptr) {
    bool isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    mm::Vec2 lens = calcLensXYFromTarAxis(m_objectChara->getEyePos());
    m_charaLensPlayer->setManualTarget(true, lens, isSkip);
  }
}

ICmd::RESULT CharaPlayWink::update(const Param &param) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj == nullptr || m_charaPlayFacial == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  f32 delta = static_cast<CharaObj *>(param.val(0).getUserdata())->getFrameInfo().unknown04;
  if (param.getFrame() <= 0) {
    int type = param.val(1).getS32();
    f32 life = param.val(2).getF32();
    bool isLens = param.val(3).getBool();
    mm::Vec2 lens(param.val(4).getF32(), param.val(5).getF32());
    int index = param.val(6).getS32();
    bool isBlendIn = param.val(7).getBool();
    bool isBlendOut = param.val(8).getBool();
    ObjectChara *target = nullptr;
    if (isLens && index >= 0) {
      if (mm::mtl::Singleton<ObjectManager>::getPtr() != nullptr && static_cast<int>(mm::mtl::Singleton<ObjectManager>::getPtr()->getCharaCount()) <= index) {
        index = mm::mtl::Singleton<ObjectManager>::getPtr()->getCharaCount() - 1;
      }
      target = mm::mtl::Singleton<ObjectManager>::getPtr()->getChara(index);
    }
    play(type, life, isLens, lens, target, isBlendIn, isBlendOut);
  } else {
    update();
  }
  m_charaWinkPlayer->setDisableIdle((m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_3) != 0);
  if ((unknown08 & FLAG_UNKNOWN_2) == 0) {
    unknown60 -= delta;
    if (unknown60 < 0.0f) {
      play(0, -1.0f, false, mm::Vec2::zero, nullptr, (unknown08 & FLAG_UNKNOWN_3) != 0, false);
    }
  }
  return RESULT_UNKNOWN_2;
}

void CharaPlayWink::idle() {
  if (gf::GfObjUtil::getObj(unknown10) != nullptr && (unknown08 & FLAG_UNKNOWN_1) != 0) {
    bool isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    m_charaWinkPlayer->idle(isSkip);
    if ((unknown08 & FLAG_UNKNOWN_0) != 0) {
      m_charaLensPlayer->setManualTarget(false, mm::Vec2::zero, isSkip);
    }
    unknown70 = mm::Vec2::zero;
    m_objectChara = nullptr;
    unknown60 = -1.0f;
  }
  unknown08 = 0;
}

void CharaPlayWink::render(const mm::Vec3 &position, f32 eyeOffset) {
  if (!(unknown08 & FLAG_UNKNOWN_1)) {
    return;
  }
  ml::ScnObjCam *cam = Manager::get()->getScn()->getCam(-1);
  mm::Vec3 screen;
  mm::Vec3 top;
  top.x = position.x;
  top.y = position.y + eyeOffset + 0.2f;
  top.z = position.z;
  if (ml::ScnCamUtil::getScreenPos(screen, cam, top)) {
    s32 x = screen.x;
    s32 y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<s32>(x - 290, y - 90, 190, 80), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<s32>(x - 290, y - 90, 190, 80), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    s32 titleX = x - 285;
    s32 titleY = y - 85;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(titleX, titleY, "WINK");
    if (!(unknown08 & FLAG_UNKNOWN_2)) {
      fw::debug::drawFont(x - 195, titleY, "life(%.1f)", unknown60);
    } else {
      fw::debug::drawFont(x - 195, titleY, "life(∞)");
    }
    s32 labelX = x - 280;
    s32 typeY = y - 65;
    if (m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_3) {
      fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
    }
    fw::debug::drawFont(labelX, typeY, "type:");
    fw::debug::drawFont(x - 220, typeY, unknown68);
    fw::debug::drawFont(x - 210, y - 50, "(%s)", m_charaWinkPlayer->unknown30);
    fw::debug::drawFont(labelX, y - 35, "lens:");
    if (!(unknown08 & FLAG_UNKNOWN_0)) {
      fw::debug::drawFont(x - 220, y - 35, "AUTO");
    } else {
      fw::debug::drawFont(x - 220, y - 35, "%.2f %.2f", unknown70.x, unknown70.y);
    }
    if (m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_3) {
      fw::debug::drawFont(labelX, typeY, "       --------------");
      fw::debug::drawFont(labelX, y - 50, "       --------------");
      fw::debug::drawFont(labelX, y - 35, "       --------------");
      fw::debug::drawFontColor(mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(x - 90, y - 62), mm::Pnt<s32>(x - 65, y - 77), mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(x - 90, y - 62), mm::Pnt<s32>(x + 97, y - 62), mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(x - 90, y - 62), mm::Pnt<s32>(x - 65, y - 47), mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(x + 97, y + 85), mm::Pnt<s32>(x + 97, y - 62), mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(x + 97, y + 85), mm::Pnt<s32>(x + 107, y + 85), mm::Col4::red);
      fw::debug::drawFont(x - 30, y - 78, "WINK BLOCK!!");
    }
  }
}
} // namespace event
