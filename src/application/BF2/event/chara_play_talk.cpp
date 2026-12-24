#include "event/chara_play_talk.h"

#include "bdat.h"
#include "event/chara_facial_util.h"
#include "event/chara_obj.h"
#include "event/chara_play_facial.h"
#include "event/chara_weight_item.h"
#include "event/chara_weight_player.h"
#include "event/cmd_variable.h"
#include "event/curve.h"
#include "event/frame_manager.h"
#include "event/lipsync_manager.h"
#include "event/manager.h"
#include "event/skip_manager.h"
#include "fw/fw_debug.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/gf_obj_util.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"

namespace gf {
class GfObj;
} // namespace gf

namespace event {

void CharaPlayTalk::init() {
  unknown08 = 0;
  unknown68 = 1.0f;
  unknown6c = 1.0f;
  unknown70 = 0.0f;
  unknown74 = 0.0f;
}

void CharaPlayTalk::idle() {
  if (gf::GfObjUtil::getObj(unknown10) != nullptr && (unknown08 & FLAG_UNKNOWN_0) != 0) {
    u32 isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_5, "S_lip_talk", isSkip == 0 ? unknown58 : 0.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_5, "S_headtalk", isSkip == 0 ? unknown58 : 0.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    // Measured: of the 360 orders of these six stores with unknown60 before unknown64, only this one gives the game's 75 instructions (0x71000d54f8); the order of independent stores is not otherwise
    // known.
    unknown2c = 0;
    unknown30 = 0;
    unknown28 = -1.0f;
    unknown5c = 1.0f;
    unknown60 = 1.0f;
    unknown64 = 1.0f;
  }
  unknown08 = 0;
}

void CharaPlayTalk::play(bool isManual, f32 life, s32 type, bool isBdat, bool isLip, f32 lipWeight, f32 lipSpeed, f32 headWeight, f32 headSpeed) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj != nullptr) {
    u32 isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    const char *bdatName = CharaFacialUtil::getFacialBdat(obj);
    if (*bdatName == '\0') {
      return;
    }
    unsigned char *bdat = Bdat::getFP(bdatName);
    const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "name", type, 7));
    f32 bdatWeight = 1.0f;
    if (lipWeight < 0.0f) {
      lipWeight = Bdat::unknown008(bdat, "talk_lip_weight", type);
    } else if (isBdat) {
      bdatWeight = Bdat::unknown008(bdat, "talk_lip_weight", type);
    }
    if (lipSpeed < 0.0f) {
      lipSpeed = Bdat::unknown008(bdat, "talk_lip_speed", type);
    }
    if (headWeight < 0.0f) {
      headWeight = Bdat::unknown008(bdat, "talk_head_weight", type);
    }
    if (headSpeed < 0.0f) {
      headSpeed = Bdat::unknown008(bdat, "talk_head_speed", type);
    }
    f32 blend = static_cast<s16>(Bdat::getValCheck(bdat, "talk_blend", type, 5));
    m_charaWeightPlayer->easeIn(gf::ANIM_LAYER_UNKNOWN_4, "S_lip_talk", isSkip == 0 ? blend : 0.0f, bdatWeight * lipWeight, lipSpeed, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    m_charaWeightPlayer->easeIn(gf::ANIM_LAYER_UNKNOWN_2, "S_headtalk", isSkip == 0 ? blend : 0.0f, headWeight, headSpeed, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    unknown38 = name;
    unknown2c = type;
    unknown28 = life;
    unknown30 = 0;
    unknown5c = bdatWeight;
    unknown60 = 1.0f;
    unknown64 = bdatWeight * lipWeight;
    unknown40 = isBdat;
    unknown41 = isLip;
    unknown44 = lipWeight;
    unknown48 = lipSpeed;
    unknown4c = headWeight;
    unknown50 = headSpeed;
    unknown54 = blend;
    unknown58 = blend;
  }
  unknown08 = FLAG_UNKNOWN_0;
  setFlag(FLAG_UNKNOWN_1, life <= 0.0f);
  setFlag(FLAG_UNKNOWN_3, isManual);
}

ICmd::RESULT CharaPlayTalk::update(const Param &param) {
  if (gf::GfObjUtil::getObj(unknown10) == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  if (m_charaPlayFacial == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  f32 delta = static_cast<CharaObj *>(param.val(0).getUserdata())->getFrameInfo().unknown08;
  f32 previous = unknown60;
  s32 type = m_charaPlayFacial->getType();
  if (param.getFrame() <= 0) {
    play(param.val(1).getBool(),
         param.val(2).getF32(),
         type,
         param.val(3).getBool(),
         param.val(4).getBool(),
         param.val(5).getF32(),
         param.val(6).getF32(),
         param.val(7).getF32(),
         param.val(8).getF32());
  }
  if (unknown2c != type && unknown28 > 0.0f) {
    f32 life = unknown28;
    bool isManual = param.val(1).getBool();
    bool isBdat = param.val(3).getBool();
    bool isLip = param.val(4).getBool();
    f32 lipWeight = param.val(5).getF32();
    f32 lipSpeed = param.val(6).getF32();
    f32 headWeight = param.val(7).getF32();
    f32 headSpeed = param.val(8).getF32();
    idle();
    play(isManual, life, type, isBdat, isLip, lipWeight, lipSpeed, headWeight, headSpeed);
  }
  if (unknown41) {
    if (mm::mtl::Singleton<LipsyncManager>::getPtr()->isActive()) {
      unknown60 = mm::mtl::Singleton<LipsyncManager>::getPtr()->getVolume(unknown30);
      unknown30 += delta;
      unknown08 |= FLAG_UNKNOWN_2;
    }
  }
  unknown64 = unknown5c * unknown60 * unknown44;
  unknown68 = unknown60;
  f32 volume = unknown60;
  if (unknown6c <= volume) {
    unknown6c = volume;
  } else {
    if (volume < previous) {
      unknown74 = 0.0f;
      unknown70 = unknown6c;
    }
    if (unknown74 < unknown58) {
      unknown74 += delta;
      if (unknown58 < unknown74) {
        unknown74 = unknown58;
      }
    }
    if (unknown74 < unknown58) {
      unknown6c = unknown70 + (volume - unknown70) * (unknown74 / unknown58);
      if (unknown6c < 0.0f) {
        unknown6c = 0.0f;
      } else if (unknown6c > 1.0f) {
        unknown6c = 1.0f;
      }
    } else {
      unknown6c = volume;
    }
  }
  if ((m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_2) != 0) {
    volume = 0.0f;
    unknown64 = 0.0f;
    unknown68 = 0.0f;
    unknown6c = 0.0f;
  }
  m_charaWeightPlayer->setAddWeight("S_lip_talk", volume * 0.5f, WEIGHT_LAYER_UNKNOWN_0);
  m_charaWeightPlayer->setAddWeight("S_headtalk", unknown6c, WEIGHT_LAYER_UNKNOWN_0);
  if ((unknown08 & FLAG_UNKNOWN_1) == 0) {
    unknown28 -= delta;
    if (unknown28 < 0.0f) {
      idle();
      return RESULT_UNKNOWN_1;
    }
  }
  return RESULT_UNKNOWN_2;
}

void CharaPlayTalk::term() { idle(); }

void CharaPlayTalk::render(const mm::Vec3 &position, f32 eyeOffset) {
  if (!(unknown08 & FLAG_UNKNOWN_0)) {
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
    fw::debug::drawSquare2D(mm::Rect<s32>(x - 290, y, 190, 180), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<s32>(x - 290, y, 190, 180), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    s32 titleX = x - 285;
    s32 titleY = y + 5;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(titleX, titleY, "TALK");
    if (!(unknown08 & FLAG_UNKNOWN_1)) {
      fw::debug::drawFont(x - 185, titleY, "life(%.1f)", unknown28);
    } else {
      fw::debug::drawFont(x - 185, titleY, "life(∞)");
    }
    s32 labelX = x - 280;
    fw::debug::drawFont(labelX, y + 25, "priset:");
    s32 valueX = x - 220;
    fw::debug::drawFont(valueX, y + 25, unknown38);
    s32 lipY = y + 45;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(labelX, lipY, "lip:");
    if (m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_2) {
      fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
    }
    if (!unknown40) {
      fw::debug::drawFont(valueX, lipY, "bdat  =off(1.0)");
    } else {
      fw::debug::drawFont(valueX, lipY, "bdat  =on(%.1f)", unknown5c);
    }
    s32 lipValueY = y + 60;
    if (!unknown41) {
      fw::debug::drawFont(valueX, lipValueY, "lip   =off(1.0)");
    } else {
      if (unknown08 & FLAG_UNKNOWN_2) {
        fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
      }
      fw::debug::drawFont(valueX, lipValueY, "lip   =on(%.1f)", unknown60);
    }
    s32 weightY = y + 75;
    if (!(m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_2)) {
      fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    } else {
      fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
    }
    fw::debug::drawFont(valueX, weightY, "weight=%.1f", unknown44);
    s32 weight2Y = y + 90;
    fw::debug::drawFont(valueX, weight2Y, "      =%.1f", unknown64);
    fw::debug::drawFont(valueX, y + 105, "speed =%.1f", unknown48);
    s32 headY = y + 125;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(labelX, headY, "head:");
    if (m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_2) {
      fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
    }
    fw::debug::drawFont(valueX, headY, "weight=%.1f", unknown4c);
    fw::debug::drawFont(valueX, y + 140, "speed =%.1f", unknown50);
    if (m_charaPlayFacial->unknown08 & CharaPlayFacial::FLAG_UNKNOWN_2) {
      fw::debug::drawFont(labelX, lipY, "       --------------");
      fw::debug::drawFont(labelX, lipValueY, "       --------------");
      fw::debug::drawFont(labelX, weightY, "       --------------");
      fw::debug::drawFont(labelX, weight2Y, "       --------------");
      fw::debug::drawFont(labelX, y + 110, "       --------------");
      fw::debug::drawFont(labelX, headY, "       --------------");
      fw::debug::drawFont(labelX, y + 140, "       --------------");
      fw::debug::drawFontColor(mm::Col4::red);
      s32 lineX = x - 90;
      s32 lineY = y + 100;
      fw::debug::drawLine2D(mm::Pnt<s32>(lineX, lineY), mm::Pnt<s32>(x - 65, y + 85), mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(lineX, lineY), mm::Pnt<s32>(x + 107, lineY), mm::Col4::red);
      fw::debug::drawLine2D(mm::Pnt<s32>(lineX, lineY), mm::Pnt<s32>(x - 65, y + 115), mm::Col4::red);
      fw::debug::drawFont(x - 30, y + 80, "LIP BLOCK!!");
    }
    s32 blendY = y + 160;
    fw::debug::drawFontColor(mm::Col4::white);
    fw::debug::drawFont(labelX, blendY, "blend:");
    fw::debug::drawFont(valueX, blendY, "%d>LOOP>%d", static_cast<int>(unknown54), static_cast<int>(unknown58));
  }
  if (ml::ScnCamUtil::getScreenPos(screen, cam, top)) {
    s32 x = screen.x;
    s32 y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<s32>(x - 380, y, 80, 25), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<s32>(x - 380, y, 80, 25), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    s32 textY = y + 5;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    if (!(unknown08 & FLAG_UNKNOWN_3)) {
      fw::debug::drawFont(x - 375, textY, "AUTO");
    } else {
      fw::debug::drawFont(x - 355, textY, "MANUAL");
    }
  }
}

} // namespace event
