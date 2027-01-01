#include "ptlib/emitter/particle_emitter_ext.h"

namespace ptlib {
namespace emitter {

ExtObj::ExtObj() {
  unknown22c = 0.0f;
  unknown230 = 0;
  unknown00 = ACTIVE_EXT_ALL;
}

ExtObj::ExtObj(ACTIVE_EXT active) {
  unknown22c = 0.0f;
  unknown230 = 0;
  unknown00 = active;
}

ExtObj::~ExtObj() {}

} // namespace emitter
} // namespace ptlib
