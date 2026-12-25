#pragma once
#include <stddef.h>

#include "dr/dr_res_list_head.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace ml {

class DrCalcClipObj;
class DrCalcCpPlaneObj;
class DrCalcViewWork;
class DrMan;

class DrCalcClipMan {
public:
  // Inferred role: links of an element of a list (previous and next element); original type name unknown.
  template <typename T> struct unknown009 {
    T *unknown00; // Inferred role: previous element; original member name unknown.
    T *unknown08; // Inferred role: next element; original member name unknown.
  };

  DrCalcClipMan(DrMan *man, DrCalcViewWork *viewWork);
  ~DrCalcClipMan();
  void release();
  void update();
  void calcBitTbl();
  bool testObjectClip(const mm::Vec3 &position, f32 radius);
  bool testPlaneClip(const mm::Vec3 &position, f32 radius);
  DrCalcClipObj *createClipObj(const void *data);
  DrCalcCpPlaneObj *createCpPlaneObj(const void *data);

  DrMan *m_drMan;                            // Inferred role: dr man; original member name unknown.
  DrCalcViewWork *m_drCalcViewWork;          // Inferred role: view work; original member name unknown.
  unknown198<DrCalcClipObj> unknown10;       // Inferred role: clip objects in use; original member name unknown.
  unknown198<DrCalcClipObj> unknown20[2];    // Inferred role: new clip objects per double buffer index; original member name unknown.
  unknown198<DrCalcCpPlaneObj> unknown40;    // Inferred role: clip plane objects in use; original member name unknown.
  unknown198<DrCalcCpPlaneObj> unknown50[2]; // Inferred role: new clip plane objects per double buffer index; original member name unknown.
  u32 *unknown70;                            // Inferred role: clip flags; original member name unknown.
  s32 unknown78;                             // Inferred role: size of the clip flags; original member name unknown.
  u32 unknown7c;                             // Inferred role: state flags; original member name unknown.
};

static_assert(offsetof(DrCalcClipMan, m_drCalcViewWork) == 0x08, "");
static_assert(offsetof(DrCalcClipMan, unknown10) == 0x10, "");
static_assert(offsetof(DrCalcClipMan, unknown20) == 0x20, "");
static_assert(offsetof(DrCalcClipMan, unknown40) == 0x40, "");
static_assert(offsetof(DrCalcClipMan, unknown50) == 0x50, "");
static_assert(offsetof(DrCalcClipMan, unknown70) == 0x70, "");
static_assert(offsetof(DrCalcClipMan, unknown78) == 0x78, "");
static_assert(offsetof(DrCalcClipMan, unknown7c) == 0x7c, "");
static_assert(sizeof(DrCalcClipMan) == 0x80, "");

} // namespace ml
