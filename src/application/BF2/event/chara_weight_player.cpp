#include "event/chara_weight_player.h"

#include "event/manager.h"
#include "framework/debug/debug_draw.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"

namespace event {

CharaWeightPlayer::CharaWeightPlayer() : unknown08(gf::unknown020), m_charaObj(nullptr) {}

void CharaWeightPlayer::create(gf::GF_OBJ_HANDLE *handle, CharaObj *chara) {
  this->unknown08 = handle;
  m_charaObj = chara;
}

void CharaWeightPlayer::easeOut(gf::AnimLayer layer, const char *stat, f32 frame, CV_TYPE cv, WeightLayer weightLayer) {
  CharaWeightItem *item = searchItem(stat);
  if (item != nullptr) {
    item->easeOut(frame, cv, weightLayer);
  }
}

void CharaWeightPlayer::setAddWeight(const char *stat, f32 weight, WeightLayer weightLayer) {
  CharaWeightItem *item = searchItem(stat);
  if (item != nullptr) {
    item->setAddWeight(weight, weightLayer);
  }
}

void CharaWeightPlayer::destroy() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
  for (size_t i = 0; i < unknown18.size(); i++) {
    CharaWeightItem *item = unknown18[i];
    if (obj != nullptr) {
      item->destroy(obj);
    }
    delete item;
  }
  unknown18.clear();
  unknown08 = gf::unknown020;
  m_charaObj = nullptr;
}

void CharaWeightPlayer::update(f32 delta) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
  if (obj == nullptr) {
    return;
  }
  for (size_t i = 0; i < unknown18.size(); i++) {
    unknown18[i]->update(obj, delta);
  }
  while (unknown18.begin() != unknown18.end()) {
    CharaWeightItem **it = unknown18.begin();
    while ((*it)->isActive()) {
      ++it;
      if (it == unknown18.end()) {
        return;
      }
    }
    CharaWeightItem *item = *it;
    item->destroy(obj);
    delete item;
    unknown18.erase(it);
  }
}

CharaWeightItem *CharaWeightPlayer::searchItem(const char *stat) {
  for (CharaWeightItem **it = unknown18.begin(); it != unknown18.end(); ++it) {
    if (__builtin_strcmp((*it)->getStat(), stat) == 0) {
      return *it;
    }
  }
  return nullptr;
}

void CharaWeightPlayer::render(const mm::Vec3 &position, f32 height) {
  if (unknown18.size() != 0 && gf::GfObjUtil::getObj(unknown08) != nullptr) {
    mm::Vec3 head;
    head.x = position.x;
    head.y = position.y + height + 0.2f;
    head.z = position.z;
    ml::ScnObjCam *cam = Manager::get()->getScn()->getCam(-1);
    mm::Vec3 screen;
    if (ml::ScnCamUtil::getScreenPos(screen, cam, head)) {
      s32 y = screen.y;
      s32 x = screen.x;
      s32 boxHeight = static_cast<s32>(unknown18.size()) * 15 + 35;
      s32 boxY = y - 110 - boxHeight;
      fw::debug::drawSquare2D(mm::Rect<s32>(x - 80, boxY, 160, boxHeight), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
      fw::debug::drawLineSquare2D(mm::Rect<s32>(x - 80, boxY, 160, boxHeight), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
      // Both title coordinates are computed before drawFontColor (0x71000bb854). Passing the expressions directly to drawFont gives 111 instructions instead of 113.
      s32 titleX = x - 75;
      s32 titleY = boxY + 5;
      fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
      fw::debug::drawFont(titleX, titleY, "ADD STATE");
      for (size_t i = 0; i < unknown18.size(); i++) {
        unknown18[i]->render(x - 70, boxY + 25 + i * 15);
      }
    }
  }
}

} // namespace event
