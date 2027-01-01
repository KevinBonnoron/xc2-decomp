#include <math.h>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace idcoli {

// Inferred helper: writes the unit normal of a contact and returns the distance between the centers; original name unknown. Evidence: the same four statements
// start the contact of isSphereSphere, isSphereCapsule, isCapsuleSphere and isCapsuleCapsule. The reciprocal is taken before the normal is copied and scaled in
// place, so the loads inside operator*= are forwarded from the copy (x * inverse, as the game) and the stores interleave with the products. The two arms that
// follow in each test are not in it: a helper that holds them merges them into one fcsel (90 of the 93 instructions of isSphereSphere with the radii as
// `const f32 &`, 83 with the radii by value), where the game keeps two arms (ruling 8).
static f32 unknown083(mm::Vec3 &normal, const mm::Vec3 &delta, f32 lengthSq) {
  f32 length = sqrtf(lengthSq);
  f32 inverse = 1.0f / length;
  normal = delta;
  normal *= inverse;
  return length;
}

bool IDColiUtilColiResult::isSphereSphere(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLSphereWork *sphere = static_cast<const CLSphereWork *>(data);
  f32 x = input.sphere.unknown00.x - sphere->unknown00.x;
  f32 y = input.sphere.unknown00.y - sphere->unknown00.y;
  f32 z = input.sphere.unknown00.z - sphere->unknown00.z;
  f32 range = input.sphere.unknown10 + sphere->unknown10;
  f32 lengthSq = x * x + y * y + z * z;
  if (lengthSq > range * range) {
    return false;
  }

  IDColiCallArg arg;
  f32 distance;
  if (lengthSq <= 0.000001f) {
    arg.unknown10 = mm::Vec3(0.0f, 0.0f, 1.0f);
    arg.unknown00 = arg.unknown10 * (sphere->unknown10 * 0.5f);
    distance = 0.0f;
  } else {
    f32 length = unknown083(arg.unknown10, mm::Vec3(x, y, z), lengthSq);
    // The contact point is the normal scaled by its distance from the center of the tested object: the radius of that object when the centers are further
    // apart, otherwise length less 0.4 times the other radius. The products put the
    // scalar first (the loads of arg.unknown10 rank after the scalar in the radius branch, and the y and z products are shared by both branches).
    if (length > sphere->unknown10) {
      arg.unknown00 = mm::Vec3(sphere->unknown10 * arg.unknown10.x, sphere->unknown10 * arg.unknown10.y, sphere->unknown10 * arg.unknown10.z);
    } else {
      f32 scale = length + input.sphere.unknown10 * -0.4f;
      arg.unknown00 = mm::Vec3(scale * arg.unknown10.x, scale * arg.unknown10.y, scale * arg.unknown10.z);
    }
    distance = length - input.sphere.unknown10;
  }
  arg.unknown00 += sphere->unknown00;
  setStockParms(result, arg, distance, false);
  return true;
}

// 0x71008d7720, 100 instructions. The found flag is set ahead of the distance and the callback argument: with the flag last the store of the distance moves ahead of the material store (10 to 12
// rows).
void IDColiUtilColiResult::setStockParms(IDColiResult &result, IDColiCallArg &arg, f32 distance, bool isBack) {
  if (result.unknown00 == 2) {
    arg.unknown20.x = 0.0f;
    arg.unknown20.y = 0.0f;
    arg.unknown20.z = 0.0f;
    if (result.unknowne4 > result.unknowne0) {
      if (result.unknownb8 != nullptr) {
        result.unknownb8[result.unknowne0] = arg.unknown00;
      }
      if (result.unknownc0 != nullptr) {
        result.unknownc0[result.unknowne0] = arg.unknown10;
      }
      if (result.unknownd0 != nullptr) {
        result.unknownd0[result.unknowne0] = &result.unknownf8->m_materialData;
      }
      result.unknowne0++;
    }
    if (result.m_iDColiCallBack != nullptr) {
      arg.unknown30 = &result.unknownf8->m_materialData;
      result.m_iDColiCallBack->coli_param_callback(result.unknownf0, arg);
    }
  } else {
    if (isBack) {
      if (!(result.unknowna0 > distance)) {
        return;
      }
      result.unknown50.unknown00 = arg.unknown00;
      result.unknown50.unknown10 = arg.unknown10;
      result.unknown50.unknown30 = &result.unknownf8->m_materialData;
      result.unknownb1 = true;
      result.unknowna0 = distance;
      result.unknowna8 = result.unknownf0;
    } else {
      if (!(result.unknown90 > distance)) {
        return;
      }
      result.unknown10.unknown00 = arg.unknown00;
      result.unknown10.unknown10 = arg.unknown10;
      result.unknown10.unknown30 = &result.unknownf8->m_materialData;
      result.unknownb0 = true;
      result.unknown90 = distance;
      result.unknown98 = result.unknownf0;
    }
    if (result.unknownb3) {
      result.unknown50.unknown20.x = 0.0f;
      result.unknown50.unknown20.y = 0.0f;
      result.unknown50.unknown20.z = 0.0f;
    }
  }
}

bool IDColiUtilColiResult::isSphereBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLBoxWork *box = static_cast<const CLBoxWork *>(data);
  const CLSphereWork &sphere = input.sphere;
  if (box->unknown80.x + sphere.unknown10 < sphere.unknown00.x || box->unknown90.x - sphere.unknown10 > sphere.unknown00.x) {
    return false;
  }
  if (box->unknown80.z + sphere.unknown10 < sphere.unknown00.z || box->unknown90.z - sphere.unknown10 > sphere.unknown00.z) {
    return false;
  }
  if (box->unknown80.y + sphere.unknown10 < sphere.unknown00.y || box->unknown90.y - sphere.unknown10 > sphere.unknown00.y) {
    return false;
  }

  mm::Vec3 local = box->unknown001(sphere.unknown00);
  mm::Vec3 near;
  s32 count = calcNearBoxPoint(near, box, local);
  f32 distance = sphere.unknown10 * box->unknowna4;
  mm::Vec3 normal;
  if (count == 3) {
    // distance is both the output and the radius argument: the game holds it in one register (s8, set at 0x71008d7af4 and
    // overwritten at 0x71008d7b98 by the inlined calcBoxInPoint), the same one that the other branch reduces by `length`.
    calcBoxInPoint(normal, distance, box, local, distance);
  } else {
    normal.x = local.x - near.x;
    normal.y = local.y - near.y;
    normal.z = local.z - near.z;
    f32 lengthSq = normal.unknown005(normal);
    if (distance * distance < lengthSq) {
      return false;
    }
    if (lengthSq > 0.000001f) {
      f32 length = sqrtf(lengthSq);
      normal *= 1.0f / length;
      distance -= length;
    } else {
      normal = mm::Vec3(0.0f, 0.0f, 1.0f);
    }
  }
  setStockBox(result, box, normal, distance, sphere.unknown00, sphere.unknown10, false);
  return true;
}

s32 IDColiUtilColiResult::calcNearBoxPoint(mm::Vec3 &near, const CLBoxWork *box, const mm::Vec3 &point) {
  const f32 *halfSize = &box->unknown70.x;
  const f32 *value = &point.x;
  f32 *nearValue = &near.x;
  s32 count = 0;
  for (s32 i = 0; i < 3; i++) {
    if (halfSize[i] < value[i]) {
      nearValue[i] = halfSize[i];
    } else if (value[i] < -halfSize[i]) {
      nearValue[i] = -halfSize[i];
    } else {
      nearValue[i] = value[i];
      count++;
    }
  }
  return count;
}

void IDColiUtilColiResult::calcBoxInPoint(mm::Vec3 &normal, f32 &distance, const CLBoxWork *box, const mm::Vec3 &point, f32 radius) {
  const f32 *halfSize = &box->unknown70.x;
  const f32 *value = &point.x;
  f32 minDepth = 100000.0f;
  f32 sign = 1.0f;
  s32 index = 0;
  for (s32 i = 0; i < 3; i++) {
    f32 depth = halfSize[i] + (value[i] < 0.0f ? value[i] : -value[i]);
    if (minDepth > depth) {
      minDepth = depth;
      sign = value[i] < 0.0f ? -1.0f : 1.0f;
      index = i;
    }
  }
  normal = mm::Vec3(0.0f, 0.0f, 0.0f);
  (&normal.x)[index] = sign;
  distance = radius * 0.9f;
}

bool IDColiUtilColiResult::calcNearInBoxPoint(mm::Vec3 &near, const CLBoxWork *box, const mm::Vec3 &point, f32 range, f32 radius) {
  f32 margin = radius * 0.75f;
  const f32 *halfSize = &box->unknown70.x;
  const f32 *value = &point.x;
  f32 *nearValue = &near.x;
  for (s32 i = 0; i < 3; i++) {
    if (halfSize[i] + range < value[i] || -halfSize[i] - range > value[i]) {
      return false;
    }
    if (value[i] < 0.0f) {
      if (value[i] < -halfSize[i]) {
        nearValue[i] = value[i] - margin;
      } else {
        nearValue[i] = -halfSize[i];
      }
    } else if (halfSize[i] < value[i]) {
      nearValue[i] = value[i] + margin;
    } else {
      nearValue[i] = halfSize[i];
    }
  }
  return true;
}

// 0x71008d7d2c (115 instructions). The three components of the normal are locals (`normalX`, `normalY`, `normalZ`): they live in s13..s15 across the second `sqrtf` and
// are phis of the two arms, which the game stores into `arg.unknown10` in each arm (the zero arm copies `Vec3::zero` as 32-bit words, the other arm stores the three
// products). Locals of a function are promoted before inlining and their phis come out in reverse declaration order, so their ranks in Reassociate are z < y < x:
// the game's sum of squares of the push is `(y * y + x * x)` and then `z * z + sum`. With the vector in memory (`arg.unknown10` read again after the arms, a `Vec3`
// local, a reference, per-component loads in any order) the phis are made later by GVN and the sum is `(x * x + y * y) + z * z`: 115 instructions with 2 differing
// rows in all of them. A callee that is defined in the unit is also what lets the loop of isSphereInBox unroll (its `normal` parameter no longer escapes).
void IDColiUtilColiResult::setStockBox(IDColiResult &result, const CLBoxWork *box, const mm::Vec3 &vector, f32 distance, const mm::Vec3 &point, f32 radius, bool isIn) {
  mm::Vec3 local(vector.unknown005(box->unknown00), vector.unknown005(box->unknown10), vector.unknown005(box->unknown20));
  IDColiCallArg arg;
  f32 length = local.unknown007();
  f32 normalX;
  f32 normalY;
  f32 normalZ;
  if (length <= 0.000001f) {
    arg.unknown10 = mm::Vec3::zero;
    normalX = arg.unknown10.x;
    normalY = arg.unknown10.y;
    normalZ = arg.unknown10.z;
  } else {
    f32 scale = 1.0f / length;
    normalX = local.x * scale;
    normalY = local.y * scale;
    normalZ = local.z * scale;
    arg.unknown10 = mm::Vec3(normalX, normalY, normalZ);
  }
  mm::Vec3 push = mm::Vec3(normalX, normalY, normalZ) * radius - local * distance;
  f32 pushLength = push.unknown007();
  arg.unknown00.x = point.x - push.x;
  arg.unknown00.y = point.y - push.y;
  arg.unknown00.z = point.z - push.z;
  if (isIn) {
    arg.unknown10 = mm::Vec3(-arg.unknown10.x, -arg.unknown10.y, -arg.unknown10.z);
  }
  setStockParms(result, arg, pushLength, false);
}

// 0x71008d7ef8 (292 instructions). The bounds test of the three axes is written out as in isSphereBox and the Simple tests (ruling 8): a helper `bool outside(center,
// radius)` of the box for the three tests keeps the instruction counts (292, 297, 208, 175, 129, 170) but none of the six users matches with it. `near` is declared before
// `radius` (a Reassociate rank tie of `halfSize + range` against `range + halfSize` in the inlined calcNearInBoxPoint), `normal` is built from `pointValue[0..2]` so that
// InstCombine forwards the stored component of the unrolled copy, and setStockBox must be defined above for the loop to unroll (292 here, 229 with it only declared).
bool IDColiUtilColiResult::isSphereInBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLBoxWork *box = static_cast<const CLBoxWork *>(data);
  const CLSphereWork &sphere = input.sphere;
  if (box->unknown80.x + sphere.unknown10 < sphere.unknown00.x || box->unknown90.x - sphere.unknown10 > sphere.unknown00.x) {
    return false;
  }
  if (box->unknown80.z + sphere.unknown10 < sphere.unknown00.z || box->unknown90.z - sphere.unknown10 > sphere.unknown00.z) {
    return false;
  }
  if (box->unknown80.y + sphere.unknown10 < sphere.unknown00.y || box->unknown90.y - sphere.unknown10 > sphere.unknown00.y) {
    return false;
  }

  mm::Vec3 local = box->unknown001(sphere.unknown00);
  mm::Vec3 near;
  f32 radius = sphere.unknown10 * box->unknowna4;
  if (!calcNearInBoxPoint(near, box, local, box->unknowna4 * 4.0f, radius)) {
    return false;
  }
  f32 radiusSq = radius * radius;
  bool isHit = false;
  mm::Vec3 normal;
  mm::Vec3 point;
  for (s32 i = 0; i < 3; i++) {
    point = local;
    (&point.x)[i] = (&near.x)[i];
    const f32 *pointValue = &point.x;
    normal.x = local.x - pointValue[0];
    normal.y = local.y - pointValue[1];
    normal.z = local.z - pointValue[2];
    f32 lengthSq = normal.unknown005(normal);
    if (radiusSq < lengthSq) {
      continue;
    }
    if (lengthSq > 0.000001f) {
      f32 length = sqrtf(lengthSq);
      normal *= 1.0f / length;
      setStockBox(result, box, normal, radius - length, sphere.unknown00, sphere.unknown10, false);
      isHit = true;
    }
  }
  return isHit;
}

bool IDColiUtilColiResult::isSphereCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  const CLSphereWork &sphere = input.sphere;
  if (capsule->unknown30.x + sphere.unknown10 < sphere.unknown00.x || capsule->unknown40.x - sphere.unknown10 > sphere.unknown00.x) {
    return false;
  }
  if (capsule->unknown30.z + sphere.unknown10 < sphere.unknown00.z || capsule->unknown40.z - sphere.unknown10 > sphere.unknown00.z) {
    return false;
  }
  if (capsule->unknown30.y + sphere.unknown10 < sphere.unknown00.y || capsule->unknown40.y - sphere.unknown10 > sphere.unknown00.y) {
    return false;
  }

  mm::Vec3 delta = sphere.unknown00 - capsule->unknown00;
  f32 rate = capsule->unknown001(delta);
  mm::Vec3 offset = capsule->unknown20 * rate;
  mm::Vec3 normal = delta - offset;
  f32 range = sphere.unknown10 + capsule->unknown50;
  f32 lengthSq = normal.unknown005(normal);
  if (lengthSq > range * range) {
    return false;
  }

  IDColiCallArg arg;
  f32 distance;
  if (lengthSq <= 0.000001f) {
    arg.unknown10 = mm::Vec3(0.0f, 0.0f, 1.0f);
    arg.unknown00 = arg.unknown10 * (capsule->unknown50 * 0.5f);
    distance = 0.0f;
  } else {
    f32 length = unknown083(arg.unknown10, normal, lengthSq);
    if (length > capsule->unknown50) {
      arg.unknown00 = mm::Vec3(capsule->unknown50 * arg.unknown10.x, capsule->unknown50 * arg.unknown10.y, capsule->unknown50 * arg.unknown10.z);
    } else {
      f32 scale = length + sphere.unknown10 * -0.4f;
      arg.unknown00 = mm::Vec3(scale * arg.unknown10.x, scale * arg.unknown10.y, scale * arg.unknown10.z);
    }
    distance = length - sphere.unknown10;
  }
  arg.unknown00 += offset;
  arg.unknown00 += capsule->unknown00;
  setStockParms(result, arg, distance, false);
  return true;
}

// 0x71008d8728 (182 instructions). Same recipe as isSphereCapsule (contact block of the sphere and capsule family). `range` is declared before `normal` as in the
// sibling tests: the load of capsule->unknown50 comes before the squares of the normal (0x71008d8824) and the add of 4.0f after two of them (0x71008d8838).
bool IDColiUtilColiResult::isSphereInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  const CLSphereWork &sphere = input.sphere;
  if (capsule->unknown002(sphere)) {
    return false;
  }

  mm::Vec3 delta = sphere.unknown00 - capsule->unknown00;
  f32 rate = capsule->unknown001(delta);
  mm::Vec3 offset = capsule->unknown20 * rate;
  f32 range = capsule->unknown50 + 4.0f;
  mm::Vec3 normal = delta - offset;
  f32 lengthSq = normal.unknown005(normal);
  if (lengthSq > range * range) {
    return false;
  }

  IDColiCallArg arg;
  f32 distance;
  if (lengthSq > capsule->unknown50 * capsule->unknown50) {
    f32 length = sqrtf(lengthSq);
    f32 inverse = 1.0f / length;
    mm::Vec3 direction = normal * inverse;
    arg.unknown10 = mm::Vec3(-direction.x, -direction.y, -direction.z);
    distance = sphere.unknown10 * 0.75f;
    // `shift` holds the three products (0x71008d88a8 to 0x71008d88c4): those of y and z come before the load of their center component, each pair followed by the
    // store (the center x is loaded first, 0x71008d88a4). Measured: `arg.unknown00 = direction * distance; arg.unknown00 += sphere.unknown00` swaps the operands of
    // the x sum only (1 line), `sphere.unknown00 + shift` groups the loads and the stores (31 lines), the per component form without `shift` loads y and z before their product.
    mm::Vec3 shift = direction * distance;
    arg.unknown00.x = sphere.unknown00.x + shift.x;
    arg.unknown00.y = sphere.unknown00.y + shift.y;
    arg.unknown00.z = sphere.unknown00.z + shift.z;
  } else {
    if (lengthSq <= 0.000001f) {
      return false;
    }
    f32 length = sqrtf(lengthSq);
    f32 inverse = 1.0f / length;
    mm::Vec3 direction = normal * inverse;
    arg.unknown00 = offset + direction * capsule->unknown50;
    arg.unknown00 += capsule->unknown00;
    mm::Vec3 gap = sphere.unknown00 - arg.unknown00;
    f32 gapSq = gap.unknown005(gap);
    if (gapSq <= 0.000001f || gapSq > sphere.unknown10 * sphere.unknown10) {
      return false;
    }
    f32 gapLength = sqrtf(gapSq);
    f32 gapInverse = 1.0f / gapLength;
    arg.unknown10 = gap;
    arg.unknown10 *= gapInverse;
    distance = gapLength - sphere.unknown10;
  }
  setStockParms(result, arg, distance, false);
  return true;
}

bool IDColiUtilColiResult::isSpherePoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiResult::isCapsuleSphere(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLSphereWork *sphere = static_cast<const CLSphereWork *>(data);
  const CLCapsuleWork &capsule = input.capsule;
  if (capsule.unknown30.x + sphere->unknown10 < sphere->unknown00.x || capsule.unknown40.x - sphere->unknown10 > sphere->unknown00.x) {
    return false;
  }
  if (capsule.unknown30.z + sphere->unknown10 < sphere->unknown00.z || capsule.unknown40.z - sphere->unknown10 > sphere->unknown00.z) {
    return false;
  }
  if (capsule.unknown30.y + sphere->unknown10 < sphere->unknown00.y || capsule.unknown40.y - sphere->unknown10 > sphere->unknown00.y) {
    return false;
  }

  mm::Vec3 delta = sphere->unknown00 - capsule.unknown00;
  f32 rate = capsule.unknown001(delta);
  mm::Vec3 normal = capsule.unknown20 * rate - delta;
  f32 range = sphere->unknown10 + capsule.unknown50;
  f32 lengthSq = normal.unknown005(normal);
  if (lengthSq > range * range) {
    return false;
  }

  IDColiCallArg arg;
  f32 distance;
  if (lengthSq <= 0.000001f) {
    arg.unknown10 = mm::Vec3(0.0f, 0.0f, 1.0f);
    arg.unknown00 = arg.unknown10 * (sphere->unknown10 * 0.5f);
    distance = 0.0f;
  } else {
    f32 length = unknown083(arg.unknown10, normal, lengthSq);
    if (length > sphere->unknown10) {
      arg.unknown00 = mm::Vec3(sphere->unknown10 * arg.unknown10.x, sphere->unknown10 * arg.unknown10.y, sphere->unknown10 * arg.unknown10.z);
    } else {
      f32 scale = length + capsule.unknown50 * -0.4f;
      arg.unknown00 = mm::Vec3(scale * arg.unknown10.x, scale * arg.unknown10.y, scale * arg.unknown10.z);
    }
    distance = length - capsule.unknown50;
  }
  arg.unknown00 += sphere->unknown00;
  setStockParms(result, arg, distance, false);
  return true;
}

// 0x71008d943c (297 instructions): isSphereInBox with the lower end point of the input capsule as the sphere (csel of the two addresses) and its radius (+0x50).
bool IDColiUtilColiResult::isCapsuleInBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLBoxWork *box = static_cast<const CLBoxWork *>(data);
  const mm::Vec3 &center = input.capsule.unknown00.y > input.capsule.unknown10.y ? input.capsule.unknown10 : input.capsule.unknown00;
  if (box->unknown80.x + input.capsule.unknown50 < center.x || box->unknown90.x - input.capsule.unknown50 > center.x) {
    return false;
  }
  if (box->unknown80.z + input.capsule.unknown50 < center.z || box->unknown90.z - input.capsule.unknown50 > center.z) {
    return false;
  }
  if (box->unknown80.y + input.capsule.unknown50 < center.y || box->unknown90.y - input.capsule.unknown50 > center.y) {
    return false;
  }

  mm::Vec3 local = box->unknown001(center);
  mm::Vec3 near;
  f32 radius = input.capsule.unknown50 * box->unknowna4;
  if (!calcNearInBoxPoint(near, box, local, box->unknowna4 * 4.0f, radius)) {
    return false;
  }
  f32 radiusSq = radius * radius;
  bool isHit = false;
  mm::Vec3 normal;
  mm::Vec3 point;
  for (s32 i = 0; i < 3; i++) {
    point = local;
    (&point.x)[i] = (&near.x)[i];
    const f32 *pointValue = &point.x;
    normal.x = local.x - pointValue[0];
    normal.y = local.y - pointValue[1];
    normal.z = local.z - pointValue[2];
    f32 lengthSq = normal.unknown005(normal);
    if (radiusSq < lengthSq) {
      continue;
    }
    if (lengthSq > 0.000001f) {
      f32 length = sqrtf(lengthSq);
      normal *= 1.0f / length;
      setStockBox(result, box, normal, radius - length, center, input.capsule.unknown50, false);
      isHit = true;
    }
  }
  return isHit;
}

bool IDColiUtilColiResult::isCapsuleBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLBoxWork *box = static_cast<const CLBoxWork *>(data);
  const CLCapsuleWork &capsule = input.capsule;
  if (capsule.unknown30.x < box->unknown90.x || capsule.unknown40.x > box->unknown80.x) {
    return false;
  }
  if (capsule.unknown30.z < box->unknown90.z || capsule.unknown40.z > box->unknown80.z) {
    return false;
  }
  if (capsule.unknown30.y < box->unknown90.y || capsule.unknown40.y > box->unknown80.y) {
    return false;
  }

  mm::Vec3 local[2];
  mm::Vec3 delta0(capsule.unknown00.x - box->unknown60.x, capsule.unknown00.y - box->unknown60.y, capsule.unknown00.z - box->unknown60.z);
  mm::Vec3 delta1(capsule.unknown10.x - box->unknown60.x, capsule.unknown10.y - box->unknown60.y, capsule.unknown10.z - box->unknown60.z);
  local[0] = mm::Vec3(delta0.unknown005(box->unknown30), delta0.unknown005(box->unknown40), delta0.unknown005(box->unknown50));
  local[1] = mm::Vec3(delta1.unknown005(box->unknown30), delta1.unknown005(box->unknown40), delta1.unknown005(box->unknown50));
  f32 radius = capsule.unknown50 * box->unknowna4;
  f32 distance = radius;
  for (s32 i = 0; i < 2; i++) {
    mm::Vec3 normal;
    mm::Vec3 near;
    s32 count = calcNearBoxPoint(near, box, local[i]);
    if (count != 3) {
      normal.x = local[i].x - near.x;
      normal.y = local[i].y - near.y;
      normal.z = local[i].z - near.z;
      f32 lengthSq = normal.unknown005(normal);
      if (radius * radius >= lengthSq) {
        if (lengthSq > 0.000001f) {
          f32 length = sqrtf(lengthSq);
          normal *= 1.0f / length;
          distance -= length;
        } else {
          normal = mm::Vec3(0.0f, 0.0f, 1.0f);
        }
        if (i == 0) {
          setStockBox(result, box, normal, distance, capsule.unknown00, capsule.unknown50, false);
        } else {
          setStockBox(result, box, normal, distance, capsule.unknown10, capsule.unknown50, false);
        }
        return true;
      }
    } else {
      calcBoxInPoint(normal, distance, box, local[i], radius);
      if (i == 0) {
        setStockBox(result, box, normal, distance, capsule.unknown00, capsule.unknown50, false);
      } else {
        setStockBox(result, box, normal, distance, capsule.unknown10, capsule.unknown50, false);
      }
      return true;
    }
  }

  mm::Vec3 direction = local[1];
  direction -= local[0];
  f32 length = sqrtf(direction.unknown005(direction));
  s32 step = static_cast<s32>(length / radius) - 1;
  for (s32 j = 0; j < step; j++) {
    local[0] += direction * (1.0f / step);
    mm::Vec3 current = local[0];
    mm::Vec3 normal;
    mm::Vec3 near;
    s32 count = calcNearBoxPoint(near, box, current);
    distance = radius;
    if (count == 3) {
      calcBoxInPoint(normal, distance, box, current, radius);
      mm::Vec3 point(current.unknown005(box->unknown00), current.unknown005(box->unknown10), current.unknown005(box->unknown20));
      point += box->unknown60;
      setStockBox(result, box, normal, distance, point, capsule.unknown50, false);
      return true;
    }
    normal = current;
    normal -= near;
    f32 lengthSq = normal.unknown005(normal);
    if (radius * radius >= lengthSq) {
      if (lengthSq > 0.000001f) {
        f32 normalLength = sqrtf(lengthSq);
        normal *= 1.0f / normalLength;
        distance -= normalLength;
      } else {
        normal = mm::Vec3(0.0f, 0.0f, 1.0f);
      }
      mm::Vec3 point(current.unknown005(box->unknown00), current.unknown005(box->unknown10), current.unknown005(box->unknown20));
      point += box->unknown60;
      setStockBox(result, box, normal, distance, point, capsule.unknown50, false);
      return true;
    }
  }
  return false;
}

bool IDColiUtilColiResult::isCapsuleCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  if (input.capsule.unknown30.x < capsule->unknown40.x || input.capsule.unknown40.x > capsule->unknown30.x) {
    return false;
  }
  if (input.capsule.unknown30.z < capsule->unknown40.z || input.capsule.unknown40.z > capsule->unknown30.z) {
    return false;
  }
  if (input.capsule.unknown30.y < capsule->unknown40.y || input.capsule.unknown40.y > capsule->unknown30.y) {
    return false;
  }

  mm::Vec3 near1;
  mm::Vec3 near2;
  IDColiUtilMath::getNearLineToLine(near1, near2, input.capsule.unknown00, input.capsule.unknown10, capsule->unknown00, capsule->unknown10);
  mm::Vec3 delta = near1 - near2;
  f32 range = input.capsule.unknown50 + capsule->unknown50;
  f32 lengthSq = delta.unknown005(delta);
  if (lengthSq > range * range) {
    return false;
  }

  IDColiCallArg arg;
  f32 distance;
  if (lengthSq <= 0.000001f) {
    arg.unknown10 = mm::Vec3(0.0f, 0.0f, 1.0f);
    arg.unknown00 = arg.unknown10 * (capsule->unknown50 * 0.5f);
    distance = 0.0f;
  } else {
    f32 length = unknown083(arg.unknown10, delta, lengthSq);
    if (length > capsule->unknown50) {
      arg.unknown00 = mm::Vec3(capsule->unknown50 * arg.unknown10.x, capsule->unknown50 * arg.unknown10.y, capsule->unknown50 * arg.unknown10.z);
    } else {
      f32 scale = length + input.capsule.unknown50 * -0.4f;
      arg.unknown00 = mm::Vec3(scale * arg.unknown10.x, scale * arg.unknown10.y, scale * arg.unknown10.z);
    }
    distance = length - input.capsule.unknown50;
  }
  arg.unknown00 += near2;
  setStockParms(result, arg, distance, false);
  return true;
}

// 0x71008da0f4 (189 instructions): the shape of isSphereInCapsule with the lower end point of the input capsule as the sphere (csel of the two addresses,
// 0x71008da140) and the radius of the input capsule (+0x100). The two bodies differ (the second pass tests `gapSq > radius * radius` first here and
// `gapSq <= 0.000001f` first in isSphereInCapsule, 0x71008da37c and 0x71008d8988), so they are two functions of the game and not one shared block; the
// bounds test takes the radius of the input capsule, which `CLCapsuleWork::unknown002` (sphere argument) does not (with a center and a radius as arguments
// neither test matches: 3 differing lines in isSphereInCapsule).
bool IDColiUtilColiResult::isCapsuleInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  const mm::Vec3 &center = input.capsule.unknown00.y > input.capsule.unknown10.y ? input.capsule.unknown10 : input.capsule.unknown00;
  if (capsule->unknown30.x + input.capsule.unknown50 < center.x || capsule->unknown40.x - input.capsule.unknown50 > center.x) {
    return false;
  }
  if (capsule->unknown30.z + input.capsule.unknown50 < center.z || capsule->unknown40.z - input.capsule.unknown50 > center.z) {
    return false;
  }
  if (capsule->unknown30.y + input.capsule.unknown50 < center.y || capsule->unknown40.y - input.capsule.unknown50 > center.y) {
    return false;
  }

  mm::Vec3 delta = center - capsule->unknown00;
  f32 rate = capsule->unknown001(delta);
  mm::Vec3 offset = capsule->unknown20 * rate;
  f32 range = capsule->unknown50 + 4.0f;
  mm::Vec3 normal = delta - offset;
  f32 lengthSq = normal.unknown005(normal);
  if (lengthSq > range * range) {
    return false;
  }

  IDColiCallArg arg;
  f32 distance;
  if (lengthSq > capsule->unknown50 * capsule->unknown50) {
    f32 length = sqrtf(lengthSq);
    f32 inverse = 1.0f / length;
    mm::Vec3 direction = normal * inverse;
    arg.unknown10 = mm::Vec3(-direction.x, -direction.y, -direction.z);
    distance = input.capsule.unknown50 * 0.75f;
    // `shift` as in isSphereInCapsule (0x71008da27c).
    mm::Vec3 shift = direction * distance;
    arg.unknown00.x = center.x + shift.x;
    arg.unknown00.y = center.y + shift.y;
    arg.unknown00.z = center.z + shift.z;
  } else {
    if (lengthSq <= 0.000001f) {
      return false;
    }
    f32 length = sqrtf(lengthSq);
    f32 inverse = 1.0f / length;
    mm::Vec3 direction = normal * inverse;
    arg.unknown00 = offset + direction * capsule->unknown50;
    arg.unknown00 += capsule->unknown00;
    mm::Vec3 gap = center - arg.unknown00;
    f32 gapSq = gap.unknown005(gap);
    if (gapSq > input.capsule.unknown50 * input.capsule.unknown50 || gapSq <= 0.000001f) {
      return false;
    }
    f32 gapLength = sqrtf(gapSq);
    f32 gapInverse = 1.0f / gapLength;
    arg.unknown10 = gap;
    arg.unknown10 *= gapInverse;
    distance = gapLength - input.capsule.unknown50;
  }
  setStockParms(result, arg, distance, false);
  return true;
}

bool IDColiUtilColiResult::isCapsulePoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiResult::isPartsLineCapsule(IDColiResult &result, const CLLineWork *line, const void *data, bool isBack, bool isIn) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  if (line->unknown40.x < capsule->unknown40.x || line->unknown50.x > capsule->unknown30.x) {
    return false;
  }
  if (line->unknown40.z < capsule->unknown40.z || line->unknown50.z > capsule->unknown30.z) {
    return false;
  }
  if (line->unknown40.y < capsule->unknown40.y || line->unknown50.y > capsule->unknown30.y) {
    return false;
  }

  mm::Vec3 start;
  mm::Vec3 direction;
  if (isIn) {
    start = line->unknown10;
    direction = -line->unknown20;
  } else {
    start = line->unknown00;
    direction = line->unknown20;
  }
  f32 axisDot = mm::Vec3(capsule->unknown20).unknown005(direction);
  f32 lengthSq = capsule->unknown54;
  f32 a = lengthSq * line->unknown60 - axisDot * axisDot;
  if (fabsf(a) < 0.00001f) {
    return false;
  }

  // One argument for the three contacts, outside the lambdas: the normalized components are then reloaded through a reference and the scale is the
  // first operand of each product, as the game.
  IDColiCallArg arg;
  bool isValid;
  bool isHit;
  // Invalid intersections leave isHit unset at 0x71008db01c; check isValid before reading it.
  // isHit is an output parameter: captured, 410 instructions against 411.
  auto solve = [&](bool &isHit) {
    mm::Vec3 delta = start - capsule->unknown00;
    f32 deltaDot = delta.unknown005(capsule->unknown20);
    f32 directionDot = direction.unknown005(delta);
    f32 deltaSq = delta.unknown005(delta);
    f32 c = lengthSq * (deltaSq - capsule->unknown50 * capsule->unknown50) - deltaDot * deltaDot;
    f32 b = directionDot * capsule->unknown54 - axisDot * deltaDot;
    f32 discriminant = b * b - a * c;
    if (discriminant < 0.0f) {
      isHit = false;
      isValid = true;
      return;
    }

    mm::Vec3 unit = isIn ? -line->unknown30 : line->unknown30;
    f32 distance;
    auto checkCap = [&](const mm::Vec3 &delta) {
      f32 projection = delta.unknown005(unit);
      f32 gap = delta.unknown005(delta) - capsule->unknown50 * capsule->unknown50;
      if (!(projection < 0.0f || gap < 0.0f)) {
        isValid = false;
        return;
      }
      f32 discriminant = projection * projection - gap;
      if (!(discriminant > 0.0f)) {
        isValid = false;
        return;
      }
      distance = -projection - sqrtf(discriminant);
      if (distance < 0.0f || line->unknown64 < distance) {
        isHit = false;
      } else {
        isHit = true;
      }
      isValid = true;
    };

    f32 rate = (-b - sqrtf(discriminant)) / a;
    f32 along = deltaDot + axisDot * rate;

    auto stockSide = [&] {
      arg.unknown00 = start + direction * rate;
      mm::Vec3 near = capsule->unknown00 + capsule->unknown20 * capsule->unknown001(arg.unknown00 - capsule->unknown00);
      if (isIn) {
        arg.unknown10.x = near.x - arg.unknown00.x;
        arg.unknown10.y = near.y - arg.unknown00.y;
        arg.unknown10.z = near.z - arg.unknown00.z;
      } else {
        arg.unknown10.x = arg.unknown00.x - near.x;
        arg.unknown10.y = arg.unknown00.y - near.y;
        arg.unknown10.z = arg.unknown00.z - near.z;
      }
      arg.unknown10.unknown001();
      setStockParms(result, arg, line->unknown64 * rate, isBack);
      isHit = true;
    };

    // The contact of the two caps and of the side is written out (ruling 8): the normal as a `Vec3` ternary or through a helper exchanges the operands
    // of its length, and `unit * distance + start` in one expression gives 413 instructions against 411.
    if (along < 0.0f) {
      checkCap(delta);
      if (isValid && isHit) {
        arg.unknown00 = unit * distance;
        arg.unknown00 += start;
        if (isIn) {
          arg.unknown10.x = capsule->unknown00.x - arg.unknown00.x;
          arg.unknown10.y = capsule->unknown00.y - arg.unknown00.y;
          arg.unknown10.z = capsule->unknown00.z - arg.unknown00.z;
        } else {
          arg.unknown10.x = arg.unknown00.x - capsule->unknown00.x;
          arg.unknown10.y = arg.unknown00.y - capsule->unknown00.y;
          arg.unknown10.z = arg.unknown00.z - capsule->unknown00.z;
        }
        arg.unknown10.unknown001();
        setStockParms(result, arg, distance, isBack);
      }
    } else if (along > lengthSq) {
      checkCap(start - capsule->unknown10);
      if (isValid && isHit) {
        arg.unknown00 = unit * distance;
        arg.unknown00 += start;
        if (isIn) {
          arg.unknown10.x = capsule->unknown10.x - arg.unknown00.x;
          arg.unknown10.y = capsule->unknown10.y - arg.unknown00.y;
          arg.unknown10.z = capsule->unknown10.z - arg.unknown00.z;
        } else {
          arg.unknown10.x = arg.unknown00.x - capsule->unknown10.x;
          arg.unknown10.y = arg.unknown00.y - capsule->unknown10.y;
          arg.unknown10.z = arg.unknown00.z - capsule->unknown10.z;
        }
        arg.unknown10.unknown001();
        setStockParms(result, arg, distance, isBack);
      }
    } else if (rate >= 0.0f && rate <= 1.0f) {
      stockSide();
      isValid = true;
    } else {
      isValid = false;
    }
  };
  solve(isHit);
  if (!isValid) {
    return false;
  }
  return isHit;
}

bool IDColiUtilColiResult::isPartsLineSphere(IDColiResult &result, const CLLineWork *line, const void *data, bool isBack) {
  const CLSphereWork *sphere = static_cast<const CLSphereWork *>(data);
  f32 x = line->unknown00.x - sphere->unknown00.x;
  f32 y = line->unknown00.y - sphere->unknown00.y;
  f32 z = line->unknown00.z - sphere->unknown00.z;
  f32 projection = x * line->unknown30.x + y * line->unknown30.y + z * line->unknown30.z;
  f32 distance = (x * x + y * y + z * z) - sphere->unknown10 * sphere->unknown10;
  if (0.0f <= projection && 0.0f <= distance) {
    return false;
  }
  f32 discriminant = projection * projection - distance;
  if (discriminant <= 0.0f) {
    return false;
  }
  f32 hit = -projection - sqrtf(discriminant);
  if (hit < 0.0f || line->unknown64 < hit) {
    return false;
  }

  IDColiCallArg arg;
  arg.unknown00 = line->unknown30 * hit;
  arg.unknown00 += line->unknown00;
  arg.unknown10.x = arg.unknown00.x - sphere->unknown00.x;
  arg.unknown10.y = arg.unknown00.y - sphere->unknown00.y;
  arg.unknown10.z = arg.unknown00.z - sphere->unknown00.z;
  f32 length = sqrtf(arg.unknown10.x * arg.unknown10.x + arg.unknown10.y * arg.unknown10.y + arg.unknown10.z * arg.unknown10.z);
  if (length <= 0.000001f) {
    arg.unknown10 = mm::Vec3::zero;
  } else {
    arg.unknown10 *= 1.0f / length;
  }
  setStockParms(result, arg, hit, isBack);
  return true;
}

// 0x71008da5d8 (396 instructions).
bool IDColiUtilColiResult::isPartsLineBox(IDColiResult &result, const CLLineWork *line, const void *data, bool isBack, bool isIn) {
  const CLBoxWork *box = static_cast<const CLBoxWork *>(data);
  if (line->unknown001(box->unknown90, box->unknown80)) {
    return false;
  }

  mm::Vec3 from;
  mm::Vec3 to;
  if (isIn) {
    from = line->unknown10 - box->unknown60;
    to = line->unknown00 - box->unknown60;
  } else {
    from = line->unknown00 - box->unknown60;
    to = line->unknown10 - box->unknown60;
  }
  mm::Vec3 origin(from.unknown005(box->unknown30), from.unknown005(box->unknown40), from.unknown005(box->unknown50));
  mm::Vec3 target(to.unknown005(box->unknown30), to.unknown005(box->unknown40), to.unknown005(box->unknown50));
  mm::Vec3 direction = target;
  direction -= origin;
  f32 length = direction.unknown007();
  direction *= 1.0f / length;
  mm::Vec3 inverse;
  for (s32 i = 0; i < 3; i++) {
    (&inverse.x)[i] = fabsf((&direction.x)[i]) < 0.001f ? 0.0f : 1.0f / (&direction.x)[i];
  }
  f32 sign;
  f32 enter = -1000000.0f;
  f32 leave = 1000000.0f;
  bool isHit = false;
  int axis = 0;
  const f32 *halfSize = &box->unknown70.x;
  const f32 *originValue = &origin.x;
  const f32 *inverseValue = &inverse.x;
  for (s32 i = 0; i < 3; i++) {
    if (inverseValue[i] != 0.0f) {
      f32 first = (-halfSize[i] - originValue[i]) * inverseValue[i];
      f32 second = (halfSize[i] - originValue[i]) * inverseValue[i];
      if (first > second) {
        if (second >= 0.0f && second > enter) {
          enter = second;
          isHit = true;
          axis = i;
          sign = 1.0f;
        }
        if (first < leave) {
          leave = first;
        }
      } else {
        if (first >= 0.0f && first > enter) {
          enter = first;
          isHit = true;
          axis = i;
          sign = -1.0f;
        }
        if (second < leave) {
          leave = second;
        }
      }
      if (enter > leave) {
        return false;
      }
    } else if (originValue[i] < -halfSize[i] || originValue[i] > halfSize[i]) {
      return false;
    }
  }
  if (!isHit) {
    return false;
  }
  if (enter < 0.0f || length < enter) {
    return false;
  }

  mm::Vec3 hit = direction * enter + origin;
  mm::Vec3 normal;
  IDColiCallArg arg;
  arg.unknown00 = mm::Vec3(hit.unknown005(box->unknown00), hit.unknown005(box->unknown10), hit.unknown005(box->unknown20));
  arg.unknown00 += box->unknown60;
  normal = mm::Vec3(0.0f, 0.0f, 0.0f);
  if (isIn) {
    (&normal.x)[axis] = -sign;
  } else {
    (&normal.x)[axis] = sign;
  }
  arg.unknown10 = mm::Vec3(normal.unknown005(box->unknown00), normal.unknown005(box->unknown10), normal.unknown005(box->unknown20));
  arg.unknown10.unknown001();
  setStockParms(result, arg, enter * box->unknowna0, isBack);
  return true;
}

bool IDColiUtilColiResult::isLineSphere(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineSphere(result, &input.line, data, false); }

bool IDColiUtilColiResult::isLineBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineBox(result, &input.line, data, false, false); }

bool IDColiUtilColiResult::isLineInBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineBox(result, &input.line, data, false, true); }

bool IDColiUtilColiResult::isLineCapsule(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineCapsule(result, &input.line, data, false, false); }

bool IDColiUtilColiResult::isLineInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineCapsule(result, &input.line, data, false, true); }

bool IDColiUtilColiResult::isLinePoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiResult::isRaySphere(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineSphere(result, &input.ray.m_cLLineWork[0], data, false)) {
    return true;
  }
  return isPartsLineSphere(result, &input.ray.m_cLLineWork[1], data, true);
}

bool IDColiUtilColiResult::isRayBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineBox(result, &input.ray.m_cLLineWork[0], data, false, false)) {
    return true;
  }
  return isPartsLineBox(result, &input.ray.m_cLLineWork[1], data, true, false);
}

bool IDColiUtilColiResult::isRayInBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineBox(result, &input.ray.m_cLLineWork[0], data, false, true)) {
    return true;
  }
  return isPartsLineBox(result, &input.ray.m_cLLineWork[1], data, true, true);
}

bool IDColiUtilColiResult::isRayCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineCapsule(result, &input.ray.m_cLLineWork[0], data, false, false)) {
    return true;
  }
  return isPartsLineCapsule(result, &input.ray.m_cLLineWork[1], data, true, false);
}

bool IDColiUtilColiResult::isRayInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineCapsule(result, &input.ray.m_cLLineWork[0], data, false, true)) {
    return true;
  }
  return isPartsLineCapsule(result, &input.ray.m_cLLineWork[1], data, true, true);
}

bool IDColiUtilColiResult::isRayPoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

} // namespace idcoli

// Same order as in the game executable.
// clang-format off
#include "idcoli_util_coli_simple.cpp"
#include "idcoli_primitive.cpp"
// clang-format on
