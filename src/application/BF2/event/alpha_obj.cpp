#include "event/alpha_obj.h"

#include "framework/debug/debug_draw.h"
#include "gf/game/gf_game_util.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_col4.h"

namespace gf {
class GfObj;
}

namespace event {

AlphaObj::AlphaObj(gf::GF_OBJ_HANDLE *handle) : unknown10(handle), unknown38(1.0f), unknown3c(1.0f), unknown40(0) {
  unknown08 = FLAG_UNKNOWN_0;
  for (u32 i = 0; i < ALPHA_ATTR_UNKNOWN_4; i++) {
    unknown18[i] = 1.0f;
  }
  for (u32 i = 0; i < ALPHA_ATTR_UNKNOWN_4; i++) {
    unknown28[i] = 1.0f;
  }
}

void AlphaObj::update() {
  if (gf::GfObjUtil::getObj(unknown10) != nullptr) {
    if (!(unknown38 >= 1.0f) || !(unknown3c >= 1.0f)) {
      unknown40 = 0;
      return;
    }
    if (unknown40++ < 4) {
      return;
    }
  }
  unknown08 &= ~FLAG_UNKNOWN_0;
}

void AlphaObj::draw(int x, int y) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj == nullptr) {
    return;
  }

  gf::GfObjAcc acc(unknown10);
  mm::Col4 alert;
  mm::Col4 normal;
  const bool faded = !(unknown38 >= 1.0f) || !(unknown3c >= 1.0f);
  if (faded) {
    alert = mm::Col4(1.0f, 0.5f, 0.5f, 1.0f);
    normal = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  } else {
    alert = mm::Col4(0.5f, 0.5f, 0.5f, 1.0f);
    normal = mm::Col4(0.5f, 0.5f, 0.5f, 1.0f);
  }

  // At 0x7100099744 the header has its own color on the stack. Capturing normal instead adds a copy (142 instructions instead of 141).
  auto drawHeader = [color = faded ? mm::Col4(1.0f, 1.0f, 1.0f, 1.0f) : mm::Col4(0.5f, 0.5f, 0.5f, 1.0f)](int x, int y, gf::GfObj *obj, const gf::GfObjAcc &acc) {
    fw::debug::drawFontColor(color);
    fw::debug::drawFont(x + 5, y + 5, "%p %s", static_cast<void *>(obj), acc.getDebugName() != nullptr ? acc.getDebugName() : "");
    fw::debug::drawFont(x + 270, y, "=");
  };
  drawHeader(x, y, obj, acc);

  auto setColor = [&](f32 alpha) {
    if (alpha >= 1.0f) {
      fw::debug::drawFontColor(normal);
    } else {
      fw::debug::drawFontColor(alert);
    }
  };
  setColor(unknown38);
  fw::debug::drawFont(x + 200, y, "%.1f", unknown38);
  setColor(unknown3c);
  fw::debug::drawFont(x + 225, y, "(%.1f)", unknown3c);

  auto drawAlpha = [&](ALPHA_ATTR attr) {
    setColor(unknown18[attr]);
    fw::debug::drawFont(x + 280 + attr * 70, y, "%.1f", unknown18[attr]);
  };
  for (int i = 0; i < ALPHA_ATTR_UNKNOWN_4; i++) {
    drawAlpha(static_cast<ALPHA_ATTR>(i));
    setColor(unknown28[i]);
    fw::debug::drawFont(x + 305 + i * 70, y, "(%.1f)", unknown28[i]);
  }
}

void AlphaObj::setAlpha(ALPHA_ATTR attr, f32 alpha, f32 belongingAlpha) {
  if (gf::GfObjUtil::getObj(unknown10) != nullptr) {
    f32 oldAlpha = unknown38;
    if (unknown18[attr] != alpha) {
      unknown18[attr] = alpha;
      unknown38 = 1.0f;
      for (u32 i = 0; i < ALPHA_ATTR_UNKNOWN_4; i++) {
        unknown38 = unknown18[i] * unknown38;
      }
    }
    f32 oldBelongingAlpha = unknown3c;
    if (unknown28[attr] != belongingAlpha) {
      unknown28[attr] = belongingAlpha;
      unknown3c = 1.0f;
      for (u32 i = 0; i < ALPHA_ATTR_UNKNOWN_4; i++) {
        unknown3c = unknown28[i] * unknown3c;
      }
    }
    if (oldAlpha != unknown38 || oldBelongingAlpha != unknown3c) {
      setEventAlpha(unknown10, unknown38, unknown38 * unknown3c);
    }
    unknown40 = 0;
  }
}

void AlphaObj::setEventAlpha(gf::GF_OBJ_HANDLE *handle, f32 alpha, f32 belongingAlpha) {
  gf::GfObjAcc acc(handle);
  acc.setAlphaEvent(alpha);
  if (gf::GfGameUtil::hasBelonging(handle, 2)) {
    gf::GfGameUtil::changeAlphaBelonging(handle, 2, belongingAlpha, 0.0f);
  }
  if (gf::GfGameUtil::hasBelonging(handle, 1)) {
    gf::GfGameUtil::changeAlphaBelonging(handle, 1, belongingAlpha, 0.0f);
  }
}

} // namespace event
