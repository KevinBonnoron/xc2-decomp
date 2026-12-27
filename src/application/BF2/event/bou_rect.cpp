#include "event/bou_rect.h"

#include "event/manager.h"
#include "framework/debug/debug_draw.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec3.h"

namespace event {

BouRect::BouRect() : mm::Rect<int>(mm::Rect<int>::zero()) {}

BouRect::~BouRect() {}

void BouRect::render() {
  fw::debug::drawSquare2D(mm::Rect<int>(*this), mm::Col4(0.25f, 0.25f, 1.0f, 0.25f));
  fw::debug::drawLineSquare2D(mm::Rect<int>(*this), mm::Col4(0.25f, 0.25f, 1.0f, 1.0f));
}

bool BouRect::isInside(const mm::Pnt<int> &point) const { return isInsidePoint(point); }

// Written as `if (isInside(point)) { return true; }` and a final `return false;` (1.0.0: 0x7100105b78, 56 instructions): the inlined y range test then branches to a separate true return like the
// game (`ccmp; b.lt` to `orr w0, wzr, #1`). `return isInside(point);` gives 57 instructions: the y test folds into `cset`/`cset`/`and`.
bool BouRect::isInside(const mm::Vec3 &position) const {
  ml::Scn *scn = Manager::get()->getScn();
  if (scn != nullptr) {
    scn->getView(-1);
    mm::Vec3 screen;
    if (ml::ScnCamUtil::getScreenPos(screen, scn->getCam(-1), position)) {
      if (isInside(mm::Pnt<int>(screen.x, screen.y))) {
        return true;
      }
    }
  }
  return false;
}

} // namespace event
