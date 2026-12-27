#pragma once
#include "types.h"

namespace mm {
struct Mat44;
struct Quat;
struct Vec3;
} // namespace mm

namespace anm {

struct QsTransform;

class TransformUtil {
public:
  static void mul(const QsTransform &lhs, const QsTransform &rhs, QsTransform *result);
  static void invert(const QsTransform &transform, QsTransform *result);
  static void calcMatrix(const QsTransform &transform, mm::Mat44 *matrix);
  static void calcShortestRotation(const mm::Vec3 &from, const mm::Vec3 &to, mm::Quat *rotation);
  static void calcShortestRotationLimit(const mm::Vec3 &from, const mm::Vec3 &to, f32 limit, mm::Quat *rotation);
};

} // namespace anm
