#pragma once

namespace mm {
struct Line;
struct Vec3;
struct Mat44;
class Sphere;
template <typename T> struct Pnt;
} // namespace mm

namespace ml {

class ScnObjCam;

class ScnCamUtil {
public:
  static bool getScreenPos(mm::Vec3 &screen, const ScnObjCam *cam, bool isBack, const mm::Vec3 &position);
  static void getScreenPos2Line3D(mm::Vec3 &origin, mm::Vec3 &direction, const ScnObjCam *cam, const mm::Pnt<int> &screen);
  static void getScreenPos2Line3D(mm::Line &line, const ScnObjCam *cam, const mm::Pnt<int> &screen);
  static void getScreenMove2TargetMove(mm::Vec3 &move, const ScnObjCam *cam, const mm::Pnt<int> &delta, const mm::Vec3 *target);
  static bool getScreenPos(mm::Vec3 &screen, const ScnObjCam *cam, const mm::Vec3 &position);
  static void getPerspective(mm::Mat44 &matrix, const ScnObjCam *cam);
  static void getSphereScreenRadius(mm::Sphere &sphere, const ScnObjCam *cam, const mm::Vec3 &position, float radius);
  static void get3DPan(float &panX, float &panY, const ScnObjCam *cam, const mm::Vec3 &position, float x, float y);
  static bool isDispScreen(const ScnObjCam *cam, const mm::Vec3 &position);
};

} // namespace ml
