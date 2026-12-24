#pragma once

#include "ml/dev_mouse.h"
#include "mm_math/mm_pnt.h"
#include "mm_mtl/fixed_queue.h"
#include "types.h"

namespace ml {
class WorkObj;

class DevMouseNx : public DevMouse {
public:
  DevMouseNx(const char *name, WorkObj *parent);
  ~DevMouseNx() override;
  void updateDevice() override;
  bool createDevice() override;
  void releaseDevice() override;

  struct unknown001 {
    u32 unknown00;    // Inferred role: button state; original member name unknown.
    double unknown08; // Inferred role: time of the update in seconds; original member name unknown.
  };

  mm::mtl::FixedQueue<unknown001, 16> unknown200;  // Inferred role: button state history, newest first; original member name unknown.
  bool unknown310;                                 // Inferred role: left button double click candidate; original member name unknown.
  double unknown318;                               // Inferred role: left button press time; original member name unknown.
  bool unknown320;                                 // Inferred role: right button double click candidate; original member name unknown.
  double unknown328;                               // Inferred role: right button press time; original member name unknown.
  bool unknown330;                                 // Inferred role: middle button double click candidate; original member name unknown.
  double unknown338;                               // Inferred role: middle button press time; original member name unknown.
  mm::mtl::FixedQueue<mm::Pnt<int>, 8> unknown340; // Inferred role: cursor position history, newest first; original member name unknown.
};

} // namespace ml
