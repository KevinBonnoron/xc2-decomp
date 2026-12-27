#pragma once
#include "event/i_cmd.h"
#include "event/manager.h"
#include "framework/debug/debug_draw.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
class GfObj;
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaDysUpdater;

class CharaPlayActionAuto : public ICmd {
  friend class CharaObj;

public:
  CharaPlayActionAuto() : unknown08(0), unknown10(gf::unknown020), m_charaDysUpdater(nullptr), unknown20(-1.0f) {}
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: message flag; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: stanby flag; original name unknown.
    FLAG_UNKNOWN_2 = 1 << 2, // Inferred role: play flag; original name unknown.
  };

  enum {
    ACT_TALK_A = 1, // Name of row 1 of the BDAT table EVT_acttype (column name).
  };

  void render(const mm::Vec3 &position, f32 height) {
    if ((unknown08 & FLAG_UNKNOWN_1) == 0 || gf::GfObjUtil::getObj(unknown10) == nullptr) {
      return;
    }
    mm::Vec3 head;
    head.x = position.x;
    head.y = position.y + height + 0.2f;
    head.z = position.z;
    ml::ScnObjCam *cam = Manager::get()->getScn()->getCam(-1);
    mm::Vec3 screen;
    if (!ml::ScnCamUtil::getScreenPos(screen, cam, head)) {
      return;
    }
    s32 x = screen.x;
    s32 y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<s32>(x - 80, y - 60, 160, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<s32>(x - 80, y - 60, 160, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    s32 titleX = x - 75;
    s32 titleY = y - 55;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(titleX, titleY, "[ACTION_AUTO]");
    fw::debug::drawFont(x, y - 55, "life(%.1f)", unknown20);
    fw::debug::drawFont(x - 70, y - 40, "TALK");
  }
  virtual ~CharaPlayActionAuto();
  void stanby(f32 life);
  void play(gf::GfObj *obj) const;
  void idle();
  virtual void init();
  virtual RESULT update(const Param &param);
  virtual void term();

private:
  u32 unknown08;                      // Inferred role: flags; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;       // Inferred role: handle; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater; // Inferred role: dys; original member name unknown.
  f32 unknown20;                      // Inferred role: life; original member name unknown.
};

static_assert(sizeof(CharaPlayActionAuto) == 0x28, "");

} // namespace event
