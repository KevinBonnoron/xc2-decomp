#include "event/chara_play_facial.h"

#include "bdat.h"
#include "event/chara_facial_util.h"
#include "event/chara_obj.h"
#include "event/chara_weight_item.h"
#include "event/chara_weight_player.h"
#include "event/cmd_variable.h"
#include "event/curve.h"
#include "event/frame_manager.h"
#include "event/skip_manager.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/gf_obj_util.h"
#include "mm_mtl/singleton.h"

namespace gf {
class GfObj;
} // namespace gf

namespace event {

void CharaPlayFacial::play(int type, f32 life, int browType, f32 browWeight, int eyeType, f32 eyeWeight, int lipType, f32 lipWeight, f32 blendIn, f32 blendOut) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj != nullptr) {
    u32 isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    const char *bdatName = CharaFacialUtil::getFacialBdat(obj);
    if (*bdatName == '\0') {
      return;
    }
    unsigned char *bdat = Bdat::getFP(bdatName);
    const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "name", type, 7));
    if (browType < 0) {
      browType = static_cast<s16>(Bdat::getValCheck(bdat, "brow_type", type, 5));
    }
    if (browWeight < 0.0f) {
      browWeight = Bdat::unknown008(bdat, "brow_weight", type);
    }
    if (eyeType < 0) {
      eyeType = static_cast<s16>(Bdat::getValCheck(bdat, "eye_type", type, 5));
    }
    if (eyeWeight < 0.0f) {
      eyeWeight = Bdat::unknown008(bdat, "eye_weight", type);
    }
    if (lipType < 0) {
      lipType = static_cast<s16>(Bdat::getValCheck(bdat, "lip_type", type, 5));
    }
    if (lipWeight < 0.0f) {
      lipWeight = Bdat::unknown008(bdat, "lip_weight", type);
    }
    if (blendIn < 0.0f) {
      blendIn = static_cast<s16>(Bdat::getValCheck(bdat, "facial_blend", type, 5));
    }
    if (blendOut < 0.0f) {
      blendOut = static_cast<s16>(Bdat::getValCheck(bdat, "facial_blend", type, 5));
    }
    const char *browStat = CharaFacialUtil::browType2stat(browType);
    const char *eyeStat = CharaFacialUtil::eyeType2stat(eyeType);
    const char *lipStat = CharaFacialUtil::lipType2stat(lipType);
    bool isDisableTalkLip = CharaFacialUtil::lipType2disableTalkLip(lipType);
    bool isDisableWink = CharaFacialUtil::lipType2disableWink(eyeType);
    if (*browStat != '\0') {
      m_charaWeightPlayer->easeIn(gf::ANIM_LAYER_UNKNOWN_5, browStat, isSkip == 0 ? blendIn : 0.0f, browWeight, 1.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    }
    if (*eyeStat != '\0') {
      m_charaWeightPlayer->easeIn(gf::ANIM_LAYER_UNKNOWN_3, eyeStat, isSkip == 0 ? blendIn : 0.0f, eyeWeight, 1.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    }
    if (*lipStat != '\0') {
      m_charaWeightPlayer->easeIn(gf::ANIM_LAYER_UNKNOWN_4, lipStat, isSkip == 0 ? blendIn : 0.0f, lipWeight, 1.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    }
    unknown20 = type;
    unknown24 = life;
    setFlag(FLAG_UNKNOWN_2, isDisableTalkLip);
    unknown28 = bdatName;
    unknown30 = name;
    unknown38 = browStat;
    setFlag(FLAG_UNKNOWN_3, isDisableWink);
    unknown48 = eyeStat;
    unknown58 = lipStat;
    unknown40 = browWeight;
    unknown50 = eyeWeight;
    unknown60 = lipWeight;
    unknown64 = blendIn;
    unknown68 = blendOut;
  }
  unknown08 |= FLAG_UNKNOWN_0;
  setFlag(FLAG_UNKNOWN_1, life <= 0.0f);
}

void CharaPlayFacial::init() { unknown08 = 0; }

void CharaPlayFacial::idle() {
  if (gf::GfObjUtil::getObj(unknown10) != nullptr && (unknown08 & FLAG_UNKNOWN_0) != 0) {
    u32 isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    // Ruling 6: the layer argument of easeOut is erased (the callee is defined in this unit and never reads it; the game never sets w1 before the three calls,
    // first call at 0x71000d4b40); the layers of the matching easeIn calls of play are passed, the original expressions cannot be checked.
    if (unknown38[0] != '\0') {
      m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_5, unknown38, isSkip == 0 ? unknown68 : 0.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    }
    if (unknown48[0] != '\0') {
      m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_3, unknown48, isSkip == 0 ? unknown68 : 0.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    }
    if (unknown58[0] != '\0') {
      m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_4, unknown58, isSkip == 0 ? unknown68 : 0.0f, CV_TYPE_UNKNOWN_1, WEIGHT_LAYER_UNKNOWN_0);
    }
    unknown20 = 0;
    unknown24 = -1.0f;
    unknown08 &= ~(FLAG_UNKNOWN_2 | FLAG_UNKNOWN_3);
  }
  unknown08 = 0;
}

ICmd::RESULT CharaPlayFacial::update(const Param &param) {
  if (gf::GfObjUtil::getObj(unknown10) == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  f32 delta = static_cast<CharaObj *>(param.val(0).getUserdata())->getFrameInfo().unknown04;
  if (param.getFrame() <= 0) {
    play(param.val(1).getS32(),
         param.val(2).getF32(),
         param.val(3).getS32(),
         param.val(4).getF32(),
         param.val(5).getS32(),
         param.val(6).getF32(),
         param.val(7).getS32(),
         param.val(8).getF32(),
         param.val(9).getF32(),
         param.val(10).getF32());
  }
  if ((unknown08 & FLAG_UNKNOWN_1) == 0) {
    unknown24 -= delta;
    if (unknown24 < 0.0f) {
      idle();
      return RESULT_UNKNOWN_1;
    }
  }
  return RESULT_UNKNOWN_2;
}

void CharaPlayFacial::term() { idle(); }

} // namespace event
