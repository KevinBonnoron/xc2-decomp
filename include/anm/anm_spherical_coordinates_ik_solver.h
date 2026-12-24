#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace anm {

struct QsTransform;

// The missing "Coordinates" letters are the game's: _ZN3anm25SphericalrdinatesIkSolver5solveERKNS0_5LimitERKN2mm4Vec3EfPNS_11QsTransformE.
class SphericalrdinatesIkSolver {
public:
  // Layout evidence: solve (1.0.0: 0x710094e820) reads two vectors it asserts not to be zero at 0x0 and 0x10, the byte at 0x30 and the floats at 0x20 to 0x2c;
  // fw::SphericalCoordinatesIkSolver::resetLimit and resetLimitParam fill them.
  struct Limit {
    mm::Vec3 fwdLS;    // Name from the assert "!limit.fwdLS.isZero()" of solve (0x710094e894). Inferred role: forward axis in bone space.
    mm::Vec3 upAxisMS; // Name from the assert "!limit.upAxisMS.isZero()" of solve (0x710094e8dc).
    f32 unknown20;     // Inferred role: limit angle up; original member name unknown.
    f32 unknown24;     // Inferred role: limit angle down; original member name unknown.
    f32 unknown28;     // Inferred role: limit angle left; original member name unknown.
    f32 unknown2c;     // Inferred role: limit angle right; original member name unknown.
    bool unknown30;    // Inferred role: limit initialised; original member name unknown.
  };

  static void solve(const Limit &limit, const mm::Vec3 &target, f32 weight, QsTransform *transform);
};

static_assert(offsetof(SphericalrdinatesIkSolver::Limit, unknown20) == 0x20, "");
static_assert(offsetof(SphericalrdinatesIkSolver::Limit, unknown30) == 0x30, "");
static_assert(sizeof(SphericalrdinatesIkSolver::Limit) == 0x40, "");

} // namespace anm
