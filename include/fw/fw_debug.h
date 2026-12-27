#pragma once

#include "types.h"

namespace mm {
struct Col4;
struct Mat44;
struct Vec3;
template <typename T> struct Pnt;
template <typename T> struct Rect;
} // namespace mm

namespace fw {
namespace debug {

void drawFont(int x, int y, const char *format, ...);
void drawFontColor(const mm::Col4 &color);
int drawFontGetHeight();
void drawLine(const mm::Vec3 &start, const mm::Vec3 &end, const mm::Col4 &color);
void drawSquare2D(const mm::Rect<int> &rect, const mm::Col4 &color);
void drawLineSquare2D(const mm::Rect<int> &rect, const mm::Col4 &color);
void drawLine2D(const mm::Pnt<int> &start, const mm::Pnt<int> &end, const mm::Col4 &color);
void drawCompareZ(bool isCompare);
void drawFont(int x, int y, const mm::Col4 &color, const char *format, ...);
bool drawBox(const mm::Mat44 &matrix, const mm::Vec3 &size, const mm::Col4 &color);
bool drawBoxLine(const mm::Mat44 &matrix, const mm::Vec3 &size, const mm::Col4 &color);
bool drawAxis(const mm::Mat44 &matrix, float length);
bool drawCircleLine(const mm::Mat44 &matrix, float radius, const mm::Col4 &color);
bool drawSphereLine(const mm::Mat44 &matrix, f32 radius, const mm::Col4 &color, u32 division);
bool drawArrow(const mm::Vec3 &start, const mm::Vec3 &end, const mm::Col4 &color);

} // namespace debug
} // namespace fw
