#pragma once
#include "event/anm_base.h"
#include "event/curve.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include <stddef.h>

namespace event {

class AnmF32 : public AnmBase {
public:
  AnmF32();
  virtual ~AnmF32() {}
  void clear();
  void update(f32 delta);
  f32 calcEvalute(size_t index, f32 alpha) const;
  void replay();
  void append(f32 frame, f32 value, CV_TYPE cv);
  size_t count() const;
  CV_TYPE getCv(size_t index) const;
  f32 getValue(size_t index) const;
  void setValue(size_t index, f32 value);
  f32 getValue() const { return m_value; }

private:
  // Inferred name: reads one key value into an out parameter; original name unknown.
  void unknown002(f32 &value, size_t index) const { value = unknown78[index]; }
  mm::mtl::FixedVector<f32, KEY_UNKNOWN_16> unknown78;     // Inferred role: values; original member name unknown.
  mm::mtl::FixedVector<CV_TYPE, KEY_UNKNOWN_16> unknownc0; // Inferred role: cvs; original member name unknown.
  f32 m_value;                                             // Inferred role: value; named after the game accessor event::AnmF32::getValue.
};

static_assert(sizeof(AnmF32) == 0x110, "");

} // namespace event
