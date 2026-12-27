#pragma once
#include <stddef.h>

namespace mm {
struct Vec3;
} // namespace mm

namespace navi {

class NvmshManager;

class NvmshAccUtil {
public:
  NvmshAccUtil();
  bool testNaviColi(mm::Vec3 &position, const mm::Vec3 &target, float radius, float height, int layer = 0);
  bool testNaviColiRange(mm::Vec3 &position, const mm::Vec3 &target, float radius, float height, float range, int layer = 0);
  int testNaviStraightLine(mm::Vec3 &position, const mm::Vec3 &start, const mm::Vec3 &end, float height, float range, int layer = 0);
  int testNaviRandRange(mm::Vec3 &position, const mm::Vec3 &target, float radius, float randRange, float height, float range, int layer = 0);
  int checkNaviFindPos(const mm::Vec3 &position, float height, float range, float radius, float seachRadius, const mm::Vec3 &target, float targetHeight, float targetRange, float targetRadius,
                       float targetSeachRadius, int layer = 0);
  bool isNaviMeshReadCheck(const mm::Vec3 &position);
  bool isNaviMeshReadRange(const mm::Vec3 &position);
  void setAvoidAttr(bool value);

  NvmshManager *unknown00; // Inferred role: manager singleton; original member name unknown.
  bool m_avoidAttr;        // Name from setAvoidAttr; original member name unknown.
  unsigned char _09[0x10 - 0x09];
};

static_assert(offsetof(NvmshAccUtil, unknown00) == 0x00, "");
static_assert(offsetof(NvmshAccUtil, m_avoidAttr) == 0x08, "");
static_assert(sizeof(NvmshAccUtil) == 0x10, "");

} // namespace navi
