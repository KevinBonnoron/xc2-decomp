#include <initializer_list>
#include <math.h>

#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace idcoli {

bool IDColiUtilColiSimple::isSphereSphere(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLSphereWork *sphere = static_cast<const CLSphereWork *>(data);
  f32 x = input.sphere.unknown00.x - sphere->unknown00.x;
  f32 y = input.sphere.unknown00.y - sphere->unknown00.y;
  f32 z = input.sphere.unknown00.z - sphere->unknown00.z;
  f32 radius = input.sphere.unknown10 + sphere->unknown10;
  if (x * x + y * y + z * z > radius * radius) {
    return false;
  }

  return result.unknown001();
}

// 0x71008db558 (129 instructions). The game keeps the frame record at entry (no shrink wrapping) and tests `count == 3` before the three differences of the
// distance test (`cmp w8, #2` in the inside arm of the third axis): `if (count == 3) { return result.unknown001(); }` first, then the distance test with its
// own `return false` (both measured: `count != 3 && distance test` after the differences gives 125 instructions with `add; cmp #3` and a shrink wrapped frame).
bool IDColiUtilColiSimple::isSphereBox(IDColiResult &result, const CLSphereWork *sphere, const CLBoxWork *box) {
  const mm::Vec3 &center = sphere->unknown00;
  if (box->unknown80.x + sphere->unknown10 < center.x || box->unknown90.x - sphere->unknown10 > center.x) {
    return false;
  }
  if (box->unknown80.z + sphere->unknown10 < center.z || box->unknown90.z - sphere->unknown10 > center.z) {
    return false;
  }
  if (box->unknown80.y + sphere->unknown10 < center.y || box->unknown90.y - sphere->unknown10 > center.y) {
    return false;
  }

  mm::Vec3 local = box->unknown001(center);
  const f32 *halfSize = &box->unknown70.x;
  const f32 *value = &local.x;
  mm::Vec3 near;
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

  if (count == 3) {
    return result.unknown001();
  }

  mm::Vec3 normal = local - near;
  f32 scaledRadius = sphere->unknown10 * box->unknowna4;
  f32 lengthSq = normal.unknown005(normal);
  if (scaledRadius * scaledRadius < lengthSq) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isSphereBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isSphereBox(result, &input.sphere, static_cast<const CLBoxWork *>(data)); }

bool IDColiUtilColiSimple::isSphereInBox(IDColiResult &result, const IDColiInput &input, const void *data) {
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
  const f32 *halfSize = &box->unknown70.x;
  const f32 *value = &local.x;
  mm::Vec3 near;
  f32 *nearValue = &near.x;
  for (s32 i = 0; i < 3; i++) {
    if (halfSize[i] < value[i] || -halfSize[i] > value[i]) {
      return false;
    }
    nearValue[i] = value[i] < 0.0f ? -halfSize[i] : halfSize[i];
  }

  f32 radius = sphere.unknown10 * box->unknowna4;
  f32 radiusSq = radius * radius;
  bool isHit = false;
  mm::Vec3 normal;
  mm::Vec3 point;
  for (s32 i = 0; i < 3; i++) {
    point = local;
    (&point.x)[i] = nearValue[i];
    normal = local - point;
    f32 lengthSq = normal.unknown005(normal);
    if (radiusSq < lengthSq) {
      continue;
    }
    if (lengthSq > 0.000001f) {
      isHit = true;
      break;
    }
  }
  if (!isHit) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isSphereCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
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
  mm::Vec3 normal = delta - capsule->unknown20 * rate;
  f32 range = sphere.unknown10 + capsule->unknown50;
  if (normal.unknown005(normal) > range * range) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isSphereInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  const mm::Vec3 &center = input.sphere.unknown00;
  const f32 &radius = input.sphere.unknown10;
  if (capsule->unknown30.x + radius < center.x || capsule->unknown40.x - radius > center.x) {
    return false;
  }
  if (capsule->unknown30.z + radius < center.z || capsule->unknown40.z - radius > center.z) {
    return false;
  }
  if (capsule->unknown30.y + radius < center.y || capsule->unknown40.y - radius > center.y) {
    return false;
  }

  mm::Vec3 delta = center - capsule->unknown00;
  f32 rate = capsule->unknown001(delta);
  mm::Vec3 offset = capsule->unknown20 * rate;
  mm::Vec3 normal = delta - offset;
  f32 lengthSq = normal.unknown005(normal);
  if (lengthSq > capsule->unknown50 * capsule->unknown50 || lengthSq <= 0.000001f) {
    return false;
  }

  f32 inverse = 1.0f / sqrtf(lengthSq);
  mm::Vec3 surface = offset + normal * inverse * capsule->unknown50 + capsule->unknown00;
  mm::Vec3 distance = center - surface;
  f32 distanceSq = distance.unknown005(distance);
  f32 radiusSq = radius * radius;
  if (distanceSq <= 0.000001f || distanceSq > radiusSq) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isSpherePoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiSimple::isCapsuleSphere(IDColiResult &result, const IDColiInput &input, const void *data) {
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
  mm::Vec3 normal = delta - capsule.unknown20 * rate;
  f32 range = sphere->unknown10 + capsule.unknown50;
  if (normal.unknown005(normal) > range * range) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isCapsuleBox(IDColiResult &result, const CLCapsuleWork *capsule, const CLBoxWork *box) {
  if (capsule->unknown30.x < box->unknown90.x || capsule->unknown40.x > box->unknown80.x) {
    return false;
  }
  if (capsule->unknown30.z < box->unknown90.z || capsule->unknown40.z > box->unknown80.z) {
    return false;
  }
  if (capsule->unknown30.y < box->unknown90.y || capsule->unknown40.y > box->unknown80.y) {
    return false;
  }

  mm::Vec3 a = capsule->unknown00 - box->unknown60;
  mm::Vec3 b = capsule->unknown10 - box->unknown60;
  auto project = [box](const mm::Vec3 &p) { return mm::Vec3(p.unknown005(box->unknown30), p.unknown005(box->unknown40), p.unknown005(box->unknown50)); };
  mm::Vec3 local[2];
  local[0] = project(a);
  local[1] = project(b);
  f32 radius = capsule->unknown50 * box->unknowna4;
  const auto axes = {&mm::Vec3::x, &mm::Vec3::y, &mm::Vec3::z};
  auto intersects = [&](const mm::Vec3 &point) {
    mm::Vec3 near;
    s32 count = 0;
    for (auto axis : axes) {
      f32 half = box->unknown70.*axis;
      f32 value = point.*axis;
      f32 &closest = near.*axis;
      if (half < value) {
        closest = half;
      } else if (value < -half) {
        closest = -half;
      } else {
        closest = value;
        count++;
      }
    }
    if (count == 3) {
      return true;
    }
    mm::Vec3 normal = point - near;
    return radius * radius >= normal.unknown005(normal);
  };
  for (const mm::Vec3 &point : local) {
    if (intersects(point)) {
      return result.unknown001();
    }
  }

  mm::Vec3 direction = local[1] - local[0];
  f32 length = direction.unknown007();
  s32 step = static_cast<s32>(length / radius) - 1;
  for (s32 j = 0; j < step; j++) {
    local[0] += direction * (1.0f / step);
    if (intersects(local[0])) {
      return result.unknown001();
    }
  }
  return false;
}

bool IDColiUtilColiSimple::isCapsuleBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isCapsuleBox(result, &input.capsule, static_cast<const CLBoxWork *>(data)); }

bool IDColiUtilColiSimple::isCapsuleInBox(IDColiResult &result, const CLCapsuleWork *capsule, const CLBoxWork *box) {
  const f32 &radius = capsule->unknown50;
  const mm::Vec3 &center = capsule->unknown00.y > capsule->unknown10.y ? capsule->unknown10 : capsule->unknown00;
  if (box->unknown80.x + radius < center.x || box->unknown90.x - radius > center.x) {
    return false;
  }
  if (box->unknown80.z + radius < center.z || box->unknown90.z - radius > center.z) {
    return false;
  }
  if (box->unknown80.y + radius < center.y || box->unknown90.y - radius > center.y) {
    return false;
  }

  mm::Vec3 local = box->unknown001(center);
  const f32 *halfSize = &box->unknown70.x;
  const f32 *value = &local.x;
  mm::Vec3 near;
  f32 *nearValue = &near.x;
  for (s32 i = 0; i < 3; i++) {
    if (halfSize[i] < value[i] || -halfSize[i] > value[i]) {
      return false;
    }
    nearValue[i] = value[i] < 0.0f ? -halfSize[i] : halfSize[i];
  }

  f32 scaledRadius = radius * box->unknowna4;
  f32 radiusSq = scaledRadius * scaledRadius;
  bool isHit = false;
  mm::Vec3 normal;
  mm::Vec3 point;
  for (s32 i = 0; i < 3; i++) {
    point = local;
    (&point.x)[i] = nearValue[i];
    normal = local - point;
    f32 lengthSq = normal.unknown005(normal);
    if (radiusSq < lengthSq) {
      continue;
    }
    if (lengthSq > 0.000001f) {
      isHit = true;
      break;
    }
  }
  if (!isHit) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isCapsuleInBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isCapsuleInBox(result, &input.capsule, static_cast<const CLBoxWork *>(data)); }

bool IDColiUtilColiSimple::isCapsuleCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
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
  if (delta.unknown005(delta) > range * range) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isCapsuleInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  const f32 &radius = input.capsule.unknown50;
  const mm::Vec3 &center = input.capsule.unknown00.y > input.capsule.unknown10.y ? input.capsule.unknown10 : input.capsule.unknown00;
  if (capsule->unknown30.x + radius < center.x || capsule->unknown40.x - radius > center.x) {
    return false;
  }
  if (capsule->unknown30.z + radius < center.z || capsule->unknown40.z - radius > center.z) {
    return false;
  }
  if (capsule->unknown30.y + radius < center.y || capsule->unknown40.y - radius > center.y) {
    return false;
  }

  mm::Vec3 delta = center - capsule->unknown00;
  f32 rate = capsule->unknown001(delta);
  mm::Vec3 offset = capsule->unknown20 * rate;
  mm::Vec3 normal = delta - offset;
  f32 lengthSq = normal.unknown005(normal);
  if (lengthSq > capsule->unknown50 * capsule->unknown50 || lengthSq <= 0.000001f) {
    return false;
  }

  f32 inverse = 1.0f / sqrtf(lengthSq);
  mm::Vec3 surface = offset + normal * inverse * capsule->unknown50 + capsule->unknown00;
  mm::Vec3 distance = center - surface;
  f32 distanceSq = distance.unknown005(distance);
  f32 radiusSq = radius * radius;
  if (distanceSq <= 0.000001f || distanceSq > radiusSq) {
    return false;
  }

  return result.unknown001();
}

bool IDColiUtilColiSimple::isCapsulePoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiSimple::isBoxSphere(IDColiResult &result, const IDColiInput &input, const void *data) { return isSphereBox(result, static_cast<const CLSphereWork *>(data), input.getBox()); }

bool IDColiUtilColiSimple::isBoxBox(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiSimple::isBoxCapsule(IDColiResult &result, const IDColiInput &input, const void *data) { return isCapsuleBox(result, static_cast<const CLCapsuleWork *>(data), input.getBox()); }

bool IDColiUtilColiSimple::isBoxPoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiSimple::isLineBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineBox(result, &input.line, data, false); }

bool IDColiUtilColiSimple::isLineCapsule(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineCapsule(result, &input.line, data, false); }

bool IDColiUtilColiSimple::isLinePoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiSimple::isLineInBox(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineBox(result, &input.line, data, true); }

bool IDColiUtilColiSimple::isLineInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineCapsule(result, &input.line, data, false); }

bool IDColiUtilColiSimple::isRayBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineBox(result, &input.ray.m_cLLineWork[0], data, false)) {
    return true;
  }
  return isPartsLineBox(result, &input.ray.m_cLLineWork[1], data, false);
}

bool IDColiUtilColiSimple::isRayInBox(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineBox(result, &input.ray.m_cLLineWork[0], data, true)) {
    return true;
  }
  return isPartsLineBox(result, &input.ray.m_cLLineWork[1], data, true);
}

bool IDColiUtilColiSimple::isRayCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineCapsule(result, &input.ray.m_cLLineWork[0], data, false)) {
    return true;
  }
  return isPartsLineCapsule(result, &input.ray.m_cLLineWork[1], data, false);
}

bool IDColiUtilColiSimple::isRayInCapsule(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineCapsule(result, &input.ray.m_cLLineWork[0], data, true)) {
    return true;
  }
  return isPartsLineCapsule(result, &input.ray.m_cLLineWork[1], data, true);
}

bool IDColiUtilColiSimple::isRayPoli(IDColiResult &result, const IDColiInput &input, const void *data) { return false; }

bool IDColiUtilColiSimple::isPartsLineCapsule(IDColiResult &result, const CLLineWork *line, const void *data, bool isIn) {
  const CLCapsuleWork *capsule = static_cast<const CLCapsuleWork *>(data);
  if (line->unknown001(capsule->unknown40, capsule->unknown30)) {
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

  bool isValid;
  bool isHit;
  // Invalid intersections leave isHit unset. Initializing it or returning isValid && isHit gives 235 instructions instead of 232 at 0x71008dcf30.
  auto solve = [&] {
    auto checkCap = [&](const mm::Vec3 &delta) {
      f32 projection = isIn ? delta.unknown005(-line->unknown30) : delta.unknown005(line->unknown30);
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
      f32 distance = -projection - sqrtf(discriminant);
      if (distance < 0.0f || line->unknown64 < distance) {
        isHit = false;
      } else {
        isHit = result.unknown001();
      }
      isValid = true;
    };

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

    f32 rate = (-b - sqrtf(discriminant)) / a;
    f32 along = deltaDot + axisDot * rate;
    if (along < 0.0f) {
      checkCap(delta);
    } else if (along > lengthSq) {
      checkCap(start - capsule->unknown10);
    } else if (rate >= 0.0f && rate <= 1.0f) {
      isHit = result.unknown001();
      isValid = true;
    } else {
      isValid = false;
    }
  };
  solve();
  if (!isValid) {
    return false;
  }
  return isHit;
}

bool IDColiUtilColiSimple::isPartsLineSphere(IDColiResult &result, const CLLineWork *line, const void *data) {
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

  return result.unknown001();
}

// 0x71008dcad8 (278 instructions). The two ends are built component by component: copies of the vectors give integer selects where the game has float ones.
bool IDColiUtilColiSimple::isPartsLineBox(IDColiResult &result, const CLLineWork *line, const void *data, bool isIn) {
  const CLBoxWork *box = static_cast<const CLBoxWork *>(data);
  if (line->unknown001(box->unknown90, box->unknown80)) {
    return false;
  }

  mm::Vec3 start = line->unknown00 - box->unknown60;
  mm::Vec3 end = line->unknown10 - box->unknown60;
  mm::Vec3 from(start.x, start.y, start.z);
  mm::Vec3 to(end.x, end.y, end.z);
  if (isIn) {
    from = end;
    to = start;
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
  f32 enter = -1000000.0f;
  f32 leave = 1000000.0f;
  bool isHit = false;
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
        }
        if (first < leave) {
          leave = first;
        }
      } else {
        if (first >= 0.0f && first > enter) {
          enter = first;
          isHit = true;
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

  return result.unknown001();
}

bool IDColiUtilColiSimple::isLineSphere(IDColiResult &result, const IDColiInput &input, const void *data) { return isPartsLineSphere(result, &input.line, data); }

bool IDColiUtilColiSimple::isRaySphere(IDColiResult &result, const IDColiInput &input, const void *data) {
  if (isPartsLineSphere(result, &input.ray.m_cLLineWork[0], data)) {
    return true;
  }
  return isPartsLineSphere(result, &input.ray.m_cLLineWork[1], data);
}

} // namespace idcoli
