#include "dr/dr_gpu_check_obj.h"
#include "mm_math/mm_math.h"

#include <math.h>

#include "dr/dr_calc_view_work.h"
#include "dr/dr_gpu_check_render.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "mm_math/mm_vec3.h"

namespace ml {

DrGpuCheckObj::DrGpuCheckObj(int type, bool isWorld) : unknown199<DrGpuCheckObj>(), unknown18(type) {
  unknown38 = 0;
  unknown3c = 0;
  unknown40[0].x = 0;
  unknown40[0].y = 0;
  unknown40[0].z = 0.0f;
  unknown40[0].w = 1.0f;
  unknown40[1].x = 0;
  unknown40[1].y = 0;
  unknown40[1].z = 0.0f;
  unknown40[1].w = 1.0f;
  unknown60.x = 0;
  unknown60.y = 0;
  unknown60.z = 0.0f;
  unknown60.w = 1.0f;
  unknown70 = 3;
  unknown72 = 0;
  if (isWorld) {
    unknown3c = FLAG_UNKNOWN_6;
  }
}

DrGpuCheckObj::~DrGpuCheckObj() { m_cGLibOcclusionQuery.release(); }

void DrGpuCheckObj::release() { unknown3c |= 0x100 << DrMan::s_nDblStockIdx; }

bool DrGpuCheckObj::isRender() const { return (unknown3c & FLAG_UNKNOWN_4) != 0; }

void DrGpuCheckObj::setPause(bool isPause) {
  if (isPause) {
    unknown3c |= FLAG_UNKNOWN_7;
  } else {
    unknown3c &= ~FLAG_UNKNOWN_7;
  }
}

u32 DrGpuCheckObj::isDeleteCall() const { return unknown3c & (0x100 << DrMan::s_nDblIdx); }

// The game reads the x and y of the position with one 64-bit load and z with a second one in setPos (0x710086d0b8) and
// setWorldPos (0x710086d0e0): the position is copied into a local before the components are stored (the whole-vector copy
// is what produces the paired load).
void DrGpuCheckObj::setPos(const mm::Vec3 &position, f32 radius) {
  unknown3c |= 1 << DrMan::s_nDblStockIdx;
  mm::Vec3 pos = position;
  unknown40[DrMan::s_nDblStockIdx].x = pos.x;
  unknown40[DrMan::s_nDblStockIdx].y = pos.y;
  unknown40[DrMan::s_nDblStockIdx].z = pos.z;
  unknown40[DrMan::s_nDblStockIdx].w = radius;
}

void DrGpuCheckObj::setWorldPos(const mm::Vec3 &position, f32 radius) {
  mm::Vec3 pos = position;
  unknown60.x = pos.x;
  unknown60.y = pos.y;
  unknown60.z = pos.z;
  unknown60.w = radius;
  if (DrMan::get()->m_drMdlMan->m_drGpuCheckRender->m_drCalcViewWork->unknown9aa) {
    unknown70 = 3;
    unknown3c |= FLAG_UNKNOWN_4;
  }
}

bool DrGpuCheckObj::update() {
  if (unknown3c & (1 << DrMan::s_nDblIdx)) {
    unknown3c &= ~(1 << DrMan::s_nDblIdx);
    unknown60 = unknown40[DrMan::s_nDblIdx];
  }
  if (!(unknown3c & FLAG_UNKNOWN_7)) {
    DrGpuCheckRender *checkRender = DrMan::get()->m_drMdlMan->m_drGpuCheckRender;
    if (!(unknown3c & FLAG_UNKNOWN_6)) {
      if (checkRender->stockParmPos(unknown38, unknown60)) {
        unknown3c |= FLAG_UNKNOWN_5;
        if (!(unknown3c & (4 << DrMan::s_nDblIdx))) {
          unknown3c = (unknown3c & ~FLAG_UNKNOWN_4) | FLAG_UNKNOWN_5;
          unknown72 = 0;
          return true;
        }
        if (m_cGLibOcclusionQuery.getQueryPixel() != 0) {
          unknown3c |= FLAG_UNKNOWN_4;
          unknown72 = 10;
          return true;
        }
        if (unknown72 > 0) {
          --unknown72;
          unknown72 = mm::max<s16>(unknown72, 0);
          return true;
        }
        unknown3c &= ~FLAG_UNKNOWN_4;
        return true;
      }
    } else {
      DrCalcViewWork *view = checkRender->m_drCalcViewWork;
      if (view->unknown7a8 && !view->unknown7a9 && view->unknown7ac - 4.0f > unknown60.y) {
        unknown70 = 0;
        unknown3c &= ~FLAG_UNKNOWN_4;
        return false;
      }
      f32 range = view->unknown4c8 + 0.1f;
      mm::Vec3 diff(view->unknown400.x - unknown60.x, view->unknown400.y - unknown60.y, view->unknown400.z - unknown60.z);
      range += unknown60.w;
      if (fabsf(diff.x) <= range && fabsf(diff.y) <= range && fabsf(diff.z) <= range) {
        unknown3c |= FLAG_UNKNOWN_4;
        unknown70 = 3;
        return false;
      }
      --unknown70;
      unknown70 = mm::max<s16>(unknown70, 0);
      if (checkRender->stockWroldParmPos(unknown38, unknown60)) {
        unknown3c |= FLAG_UNKNOWN_5;
        if (!(unknown3c & (4 << DrMan::s_nDblIdx))) {
          if (unknown70 == 0) {
            unknown3c &= ~FLAG_UNKNOWN_4;
          }
        } else if (m_cGLibOcclusionQuery.getQueryPixel() != 0 || unknown70 > 0) {
          unknown3c |= FLAG_UNKNOWN_4;
        } else {
          unknown3c &= ~FLAG_UNKNOWN_4;
        }
        if (!view->unknown9aa) {
          return true;
        }
        unknown70 = 3;
        unknown3c |= FLAG_UNKNOWN_4;
        return true;
      }
    }
  }
  unknown72 = 0;
  unknown3c = unknown3c & (~((4 << DrMan::s_nDblIdx) | FLAG_UNKNOWN_4 | FLAG_UNKNOWN_5));
  return false;
}

void DrGpuCheckObj::render() {
  if (unknown3c & FLAG_UNKNOWN_5) {
    DrGpuCheckRender *checkRender = DrMan::get()->m_drMdlMan->m_drGpuCheckRender;
    m_cGLibOcclusionQuery.beginQuery();
    if (unknown3c & FLAG_UNKNOWN_6) {
      checkRender->render(unknown38, 2);
    } else {
      checkRender->render(unknown38, 1);
    }
    m_cGLibOcclusionQuery.endQuery();
    unknown3c |= 4 << DrMan::s_nDblIdx;
  }
}

} // namespace ml
