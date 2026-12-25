#include <math.h>
#include <stdarg.h>
#include <stdio.h>

#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_vtx_vertex.h"
#include "grlib/shd_util.h"
#include "ml/cache_draw.h"
#include "ml/deb_draw_cmd.h"
#include "ml/dev_font.h"
#include "ml/dev_graph.h"
#include "ml/fixed_size_alloc.h"
#include "ml/ml_mem.h"
#include "ml/reslist.h"
#include "ml/work_cpu.h"
#include "ml/work_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_cube.h"
#include "mm_math/mm_cylinder.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_obb.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_prim_base.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_sphere.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {

namespace {

// Inferred role: top ring of the unit cylinder, filled by the DebDraw constructor; original name unknown.
mm::Vec3 unknown005[16];
// Inferred role: bottom ring of the unit cylinder, filled by the DebDraw constructor; original name unknown.
mm::Vec3 unknown006[16];
// Inferred role: the DebDraw instance; original name unknown.
DebDraw *unknown007;
// Inferred role: vertex buffer handed to the render thread by the DebDrawCmd destructor; original name unknown.
grlib::CGLibVtxVertex *unknown008;

// Inferred role: vector rotated by the upper 3x3 of a matrix and moved by its translation row (each component sums vector.x * row 0, vector.y * row 1, vector.z * row 2 of its column, then the
// row 3 element); original name unknown. Users: DebDraw::renderCircle(const Mat44 &) (1.0.0: 0x7100706f44, no call: the game inlines it), the base points of DebDraw::renderCubeArrow
// (0x7100707c44) and the head points of DebDraw::renderArrow (0x71007077b0, with the arrow base as translation row; the vertices written inside `add` match, named locals for the repeated ones
// give 275 instructions against 288). The translation is added after the three products in the same expression: with `add(unknown009(matrix, Vec3(sinf * radius, 0, cosf * radius)))` the game's
// load of the virtual `add` comes before the sinf/cosf calls; rotating with mm::unknown019 and adding the row to its result, or adding the row first, gives the translation adds in the other
// operand order, and the sums assigned to a local Vec3 give 94 instructions.
mm::Vec3 unknown009(const mm::Mat44 &matrix, const mm::Vec3 &vector) {
  return mm::Vec3(vector.x * matrix.rows[0][0] + vector.y * matrix.rows[1][0] + vector.z * matrix.rows[2][0] + matrix.rows[3][0],
                  vector.x * matrix.rows[0][1] + vector.y * matrix.rows[1][1] + vector.z * matrix.rows[2][1] + matrix.rows[3][1],
                  vector.x * matrix.rows[0][2] + vector.y * matrix.rows[1][2] + vector.z * matrix.rows[2][2] + matrix.rows[3][2]);
}

// Inferred role: unknown009 into a result of the caller: the three components are computed before the first store, which goes z, y, x as in mm::Vec3::unknown004; original name unknown.
// Users: the screen extent loops of DebDraw::renderSphere (1.0.0: 0x7100708cec) and renderSphereFill (0x7100708378), where the game stores point.z before point.x and point.y; with
// `point = unknown009(matrix, vertex)` the z store comes last.
void unknown010(mm::Vec3 &result, const mm::Mat44 &matrix, const mm::Vec3 &vector) {
  f32 x = vector.x * matrix.rows[0][0] + vector.y * matrix.rows[1][0] + vector.z * matrix.rows[2][0] + matrix.rows[3][0];
  f32 y = vector.x * matrix.rows[0][1] + vector.y * matrix.rows[1][1] + vector.z * matrix.rows[2][1] + matrix.rows[3][1];
  f32 z = vector.x * matrix.rows[0][2] + vector.y * matrix.rows[1][2] + vector.z * matrix.rows[2][2] + matrix.rows[3][2];
  result.z = z;
  result.y = y;
  result.x = x;
}

} // namespace

void DebDraw::clrTex() {
  if (unknown08 & 2) {
    unknown08 &= ~6;
  }
}

void DebDraw::setAlpha(f32 alpha) {
  if (!m_cacheDraw->setAlpha(alpha)) {
    unknown1c = alpha;
    if (alpha < 0.0f) {
      unknown1c = 0.0f;
    } else if (alpha > 1.0f) {
      unknown1c = 1.0f;
    }
    unknown08 &= ~4;
  }
}

void DebDraw::setAlphaBlend(bool isEnable) {
  if (!m_cacheDraw->setAlphaBlend(isEnable)) {
    if (isEnable) {
      unknown08 |= 0x10;
    } else {
      unknown08 &= ~0x10;
    }
  }
}

void DebDraw::setLineWidth(u32 width) {
  if (!m_cacheDraw->setLineWidth(width) && unknown144 != width) {
    unknown144 = width;
    unknown08 &= ~4;
  }
}

void FontLayer::font(int x, int y, const char *format, ...) {
  char text[512];
  va_list args;
  va_start(args, format);
  vsnprintf(text, sizeof(text), format, args);
  va_end(args);
  if (DebDraw::isNotRender()) {
    DebDraw::getOnly(0)->font(x, y, text);
    return;
  }
  DevFont::fontLayer(this, x, y, text);
}

void FontLayer::fontColor(const mm::Col4 &color) {
  if (DebDraw::isNotRender()) {
    DebDraw::getOnly(0)->fontColor(color);
    return;
  }
  DevFont::fontLayerColor(this, color);
}

void FontLayer::fontBack(const mm::Col4 &color) {
  if (DebDraw::isNotRender()) {
    DebDraw::getOnly(0)->fontBack(color);
    return;
  }
  DevFont::fontLayerBack(this, color);
}

void FontLayer::fontShadow(bool isShadow) {
  if (DebDraw::isNotRender()) {
    DebDraw::getOnly(0)->fontShadow(isShadow);
    return;
  }
  DevFont::fontLayerShadow(this, isShadow);
}

void FontLayer::fontFlush(bool isFlush) {
  if (DebDraw::isNotRender()) {
    DebDraw::getOnly(0)->fontFlush(isFlush);
    return;
  }
  DevFont::fontLayerFlush(this, isFlush);
}

void FontLayer::fontScale(f32 x, f32 y) {
  if (DebDraw::isNotRender()) {
    DebDraw::getOnly(0)->fontScale(x, y);
    return;
  }
  DevFont::fontLayerScale(this, x, y);
}

void DebDraw::setTex(grlib::CGLibTextureBuffer *texture) {
  if (!m_cacheDraw->setTex(texture)) {
    unknown08 |= 2;
    unknown180 = texture;
  }
}

DebDraw::DebDraw()
    : unknown08(0), unknown1c(1.0f), unknown20(-1), unknown24(0), unknown28(0), unknown140(0), unknown144(1), unknown148(0), unknown14c(0.0f), unknown150(0), unknown154(true), unknown155(true),
      unknown170(-1), unknown178(0), unknown1f8(-1), unknown1fc(-1), unknown200(0), unknown208(0), m_cacheDraw(nullptr), m_forceRenderQueue(false) {
  unknown007 = this;
  m_cacheDraw = new (MlMem::getProductMem()) CacheDraw(MlMem::getDebugMem(), 0x20000);
  unknown0c = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  unknownc0 = mm::Mat44::identity;
  unknown30 = mm::Vec3::zero;
  unknown160 = mm::Vec3::zero;
  for (int i = 0; i < 16; i++) {
    f32 angle = i * 0.3926991f;
    f32 angleSin = sinf(angle);
    f32 angleCos = cosf(angle);
    unknown005[i].x = angleSin;
    unknown005[i].y = 1.0f;
    unknown005[i].z = angleCos;
    unknown006[i] = mm::Vec3(unknown005[i].x, -1.0f, unknown005[i].z);
  }
  unknown188.unknown001(MlMem::getDebugMem(), 0x400);
  unknown1b8.create(0x400, MlMem::getDebugMem());
}

DebDraw::~DebDraw() {
  if (m_cacheDraw != nullptr) {
    delete m_cacheDraw;
    m_cacheDraw = nullptr;
  }
  unknown007 = nullptr;
}

DebDraw *DebDraw::getOnly(u32 screen) { return unknown007; }

void DebDraw::setup() {
  if (unknown007 != nullptr) {
    unknown007->fastSetup();
  }
}

void DebDraw::swap() {
  if (unknown007 != nullptr) {
    unknown007->m_cacheDraw->swap();
    unknown007->m_cacheDraw->clearSystem(false);
  }
}

bool DebDraw::isNotRender() {
  if (unknown007 == nullptr) {
    return false;
  }
  if (WorkCpu::getCurrentThreadId() == WorkCpu::getThreadId(WorkCpu::getRenderCPUID())) {
    return unknown007->m_forceRenderQueue;
  }
  return true;
}

DebDraw *DebDraw::get(u32 screen) {
  if (unknown007 != nullptr) {
    if (WorkCpu::getCurrentThreadId() == WorkCpu::getThreadId(WorkCpu::getRenderCPUID()) && !unknown007->m_forceRenderQueue) {
      unknown007->clear();
    } else {
      unknown007->m_cacheDraw->reset_prim(screen);
    }
  }
  return unknown007;
}

void DebDraw::renderLine(int x1, int y1, int x2, int y2) {
  if (!m_cacheDraw->renderLine(mm::Pnt<int>(x1, y1), mm::Pnt<int>(x2, y2))) {
    begin(2, 1);
    add(x1, y1, x2, y2);
    end();
  }
}

void DebDraw::renderLine(const mm::Line2 &line) {
  if (!m_cacheDraw->renderLine(line.start, line.end)) {
    begin(2, 1);
    add(line.start, line.end);
    end();
  }
}

void DebDraw::setForceRenderQueue(bool isForce) {
  m_forceRenderQueue = isForce;
  m_cacheDraw->setForceRenderQueue(isForce);
}

void DebDraw::renderRectUpFill(const mm::Rect<int> &rect) {
  begin(9, 1);
  add(rect);
  end();
  renderRectUp(rect);
}

void DebDraw::renderRectUp(const mm::Rect<int> &rect) {
  mm::Col4 color = unknown0c;
  setCol(mm::Col4(color.r * 1.3f, color.g * 1.3f, color.b * 1.3f, color.a));
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), 1, rect.height));
  end();
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), rect.width, 1));
  end();
  setCol(mm::Col4(color.r * 0.7f, color.g * 0.7f, color.b * 0.7f, color.a));
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x + rect.width - 1, rect.y), 1, rect.height));
  end();
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y + rect.height - 1), rect.width, 1));
  end();
  setCol(color);
}

void DebDraw::renderRectDownFill(const mm::Rect<int> &rect) {
  begin(9, 1);
  add(rect);
  end();
  mm::Col4 color = unknown0c;
  setCol(mm::Col4(color.r * 0.5f, color.g * 0.5f, color.b * 0.5f, color.a));
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), 2, rect.height));
  end();
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), rect.width, 2));
  end();
  setCol(color);
}

void DebDraw::renderRectDown(const mm::Rect<int> &rect) {
  mm::Col4 color = unknown0c;
  setCol(mm::Col4(color.r * 0.7f, color.g * 0.7f, color.b * 0.7f, color.a));
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), 1, rect.height));
  end();
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y), rect.width, 1));
  end();
  setCol(mm::Col4(color.r * 1.3f, color.g * 1.3f, color.b * 1.3f, color.a));
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x + rect.width - 1, rect.y), 1, rect.height));
  end();
  begin(9, 1);
  add(mm::Rect<int>(mm::Pnt<int>(rect.x, rect.y + rect.height - 1), rect.width, 1));
  end();
  setCol(color);
}

void DebDraw::fontColor(const mm::Col4 &color) { m_cacheDraw->fontColor(color); }

void DebDraw::fontBack(const mm::Col4 &color) { m_cacheDraw->fontBack(color); }

void DebDraw::fontShadow(bool isEnable) { m_cacheDraw->fontShadow(isEnable); }

void DebDraw::fontFlush(bool isEnable) { m_cacheDraw->fontFlush(isEnable); }

void DebDraw::fontScale(f32 x, f32 y) { m_cacheDraw->fontScale(x, y); }

void DebDraw::font(int x, int y, const char *text) { m_cacheDraw->font(x, y, text); }

u32 DebDraw::getCacheDrawWID() {
  if (unknown007 != nullptr) {
    return unknown007->m_cacheDraw->m_cacheDrawWID;
  }
  return 0xffffffff;
}

CacheDraw *DebDraw::getCacheDraw() {
  unknown007->m_cacheDraw->m_currentPrio = -2;
  return unknown007->m_cacheDraw;
}

void DebDraw::setCurrentPrio(int priority) {
  if (unknown007 != nullptr) {
    unknown007->m_cacheDraw->m_currentPrio = priority;
  }
}

void DebDraw::flushPrio(int priority, const mm::Mat44 &projection, const mm::Mat44 &view) {
  if (unknown007 != nullptr) {
    unknown007->m_cacheDraw->flush(priority, projection, view);
  }
}

void DebDraw::initialize() {}

void DebDraw::release() {}

void DebDrawCmd::initialize() {}

void DebDrawCmd::release() {}

DebDrawCmd::DebDrawCmd()
    : unknown219(false), unknown21c(mm::Col4::white), unknown230(mm::Vec3::unitY), unknown240(mm::Col4::white), unknown250(mm::Col4::white), unknown260(mm::Col4::white), unknown270(false),
      unknown2d0(nullptr), unknown2d8(0), unknown2e8(nullptr) {
  WorkCpu::runThread(WorkCpu::getRenderCPUID(), thInitialize, this, nullptr, nullptr, false, WKCPU_SYNC_UNKNOWN_0);
}

u32 DebDrawCmd::thInitialize(void *argument, void *userData) {
  DebDrawCmd *draw = static_cast<DebDrawCmd *>(argument);
  draw->unknown2e0 = 0xc00000;
  draw->unknown2d0 = new (WorkUtil::getWorkMem()) grlib::CGLibVtxVertex();
  draw->unknown2d0->createVertexBuff(draw->unknown2e0, sizeof(unknown001));
  draw->unknown2f0 = false;
  return 0;
}

DebDrawCmd::~DebDrawCmd() {
  unknown008 = unknown2d0;
  WorkCpu::runThread(WorkCpu::getRenderCPUID(), thDestroy, &unknown008, nullptr, nullptr, false, WKCPU_SYNC_UNKNOWN_0);
}

u32 DebDrawCmd::thDestroy(void *argument, void *userData) {
  grlib::CGLibVtxVertex **vertex = static_cast<grlib::CGLibVtxVertex **>(argument);
  if (*vertex != nullptr) {
    delete *vertex;
    *vertex = nullptr;
  }
  return 0;
}

void DebDrawCmd::fastSetup() {
  unknown156 = false;
  if (unknown2f0) {
    unknown2dc = unknown2d8 = unknown2e0 / 2;
    unknown2f0 = false;
  } else {
    unknown2dc = unknown2d8 = 0;
    unknown2f0 = true;
  }
}

void DebDrawCmd::setVertex(const mm::Vec3 &position, const mm::Col4 &color, f32 u, f32 v) {
  static_cast<unknown001 *>(unknown2e8)->unknown003(position);
  static_cast<unknown001 *>(unknown2e8)->unknown004(color);
  static_cast<unknown001 *>(unknown2e8)->unknown005(u, v);
  unknown2dc += sizeof(unknown001);
  unknown2e8 = static_cast<unknown001 *>(unknown2e8) + 1;
}

void DebDrawCmd::add(const mm::Pnt<int> &first, const mm::Pnt<int> &second) {
  setVertex(mm::Vec3(first.x, first.y, unknown14c), unknown0c, 0.0f, 0.0f);
  setVertex(mm::Vec3(second.x, second.y, unknown14c), unknown0c, 0.0f, 0.0f);
  unknown140 += 2;
}

void DebDrawCmd::add(int x1, int y1, int x2, int y2) {
  setVertex(mm::Vec3(x1, y1, unknown14c), unknown0c, 0.0f, 0.0f);
  setVertex(mm::Vec3(x2, y2, unknown14c), unknown0c, 0.0f, 0.0f);
  unknown140 += 2;
}

void DebDrawCmd::add(const mm::Pnt<int> &position) {
  setVertex(mm::Vec3(position.x, position.y, unknown14c), unknown0c, 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(f32 x, f32 y, f32 z) { add(mm::Vec3(x, y, z)); }

void DebDrawCmd::add(int x, int y, int z) {
  setVertex(mm::Vec3(x, y, z), unknown0c, 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(int x, int y) {
  setVertex(mm::Vec3(x, y, unknown14c), unknown0c, 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(int x, int y, const mm::Col4 &color) {
  setVertex(mm::Vec3(x, y, unknown14c), color, 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(int x, int y, const mm::Col3 &color) {
  setVertex(mm::Vec3(x, y, unknown14c), mm::Col4(color.r, color.g, color.b, unknown0c.a), 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(const mm::Vec3 &position, const mm::Vec3 &texCoord, const mm::Col4 &color) {
  setVertex(position, color, texCoord.x, texCoord.y);
  unknown140++;
}

void DebDrawCmd::begin(u32 primitive, u32 count) {
  if (m_cacheDraw->begin(primitive, count)) {
    return;
  }
  unknown08 &= ~0xffff0004;
  unknown08 |= 0x200;
  unknown150 = count;
  unknown20 = primitive;
  switch (primitive) {
  case 1:
    unknown28 = count;
    unknown170 = GRL_PRIMITIVE_POINTS;
    unknown08 |= 0x10000;
    break;
  case 2:
    unknown28 = count * 2;
    unknown170 = GRL_PRIMITIVE_UNKNOWN_1;
    unknown08 |= 0x20000;
    break;
  case 3:
    unknown28 = count;
    unknown170 = GRL_PRIMITIVE_UNKNOWN_3;
    unknown08 |= 0xa0000;
    unknown150 = count - 1;
    break;
  case 4:
    unknown28 = count;
    unknown170 = GRL_PRIMITIVE_UNKNOWN_3;
    unknown08 |= 0xe0000;
    unknown150 = count - 1;
    break;
  case 5:
    unknown28 = count * 3;
    unknown170 = GRL_PRIMITIVE_TRIANGLES;
    unknown08 |= 0x200000;
    break;
  case 6:
    unknown28 = count;
    unknown170 = GRL_PRIMITIVE_TRIANGLE_STRIP;
    unknown08 |= 0x80000;
    unknown150 = count - 2;
    break;
  case 7:
    unknown28 = count;
    unknown170 = GRL_PRIMITIVE_UNKNOWN_6;
    unknown08 |= 0x80000;
    unknown150 = count - 2;
    break;
  case 8:
    unknown28 = count;
    unknown170 = GRL_PRIMITIVE_TRIANGLE_STRIP;
    unknown08 |= 0xc0000;
    unknown150 = count - 2;
    break;
  case 9:
    unknown28 = count * 4;
    unknown170 = GRL_PRIMITIVE_TRIANGLE_STRIP;
    unknown08 |= 0x100000;
    unknown150 = 2;
    break;
  case 10:
    unknown28 = count * 5;
    unknown170 = GRL_PRIMITIVE_UNKNOWN_3;
    unknown08 |= 0x1a0000;
    unknown150 = 4;
    break;
  case 12:
    unknown28 = count * 4;
    unknown170 = GRL_PRIMITIVE_QUADS;
    unknown08 |= 0x140002;
    unknown150 = 2;
    break;
  case 11:
    unknown28 = count * 4;
    unknown170 = GRL_PRIMITIVE_TRIANGLE_STRIP;
    unknown08 |= 0x180002;
    unknown150 = 2;
    break;
  }
  if (unknown08 & 8) {
    unknown280.unknown009(unknown40, unknown100);
  } else {
    DevGraph::get()->getOrthoSys(unknown280);
  }
  unknown2d0->lock(&unknown2e8, &unknown2e0);
  unknown2e8 = static_cast<u8 *>(unknown2e8) + unknown2d8;
  unknown2dc = unknown2d8;
  if (DevGraph::get() != nullptr) {
    if (unknown0c.a < 1.0f) {
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    } else {
      grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
    }
  }
  grlib::CGLibPolygon::setLineWidth(unknown144);
  unknown140 = 0;
  unknown08 |= 4;
}

void DebDrawCmd::end() {
  if (m_cacheDraw->end()) {
    return;
  }
  if (unknown140 != 0 && unknown170 >= 0) {
    if (!unknown156) {
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
      unknown156 = true;
    }
    u32 start = unknown2d8;
    if (unknown2dc != start) {
      unknown2d0->unlock(start, unknown2dc - start);
      unknown2d8 = unknown2dc;
    }
    u32 mode = grlib::CGLibCtlShader::getDecShader()->getDeclarationOfs("DEBUG_MODE");
    grlib::GrlUtilVertFetch fetch;
    if (unknown08 & 2) {
      grlib::CGLibCtlShader::getDecShader()->setDeclarationIdx(mode, 2);
      fetch = grlib::GRL_UTIL_VERT_FETCH_UNKNOWN_0;
    } else {
      grlib::CGLibCtlShader::getDecShader()->setDeclarationIdx(mode, 1);
      fetch = grlib::GRL_UTIL_VERT_FETCH_UNKNOWN_1;
    }
    grlib::CGLibCtlVertex::setVertex(*unknown2d0, start);
    grlib::CGLibCtlShader::setShader(*grlib::CGLibCtlShader::getDecShader(), *grlib::CGLibCtlShader::getVtxFetch(fetch));
    grlib::CGLibDecShader *shader = grlib::CGLibCtlShader::getDecShader();
    u32 block = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_MDL");
    grlib::CGLibEtcUniformBlock uniform;
    grlib::ShdMat44TransposeMat44(reinterpret_cast<f32 *>(uniform.getBuff()), unknown280);
    uniform.updateData(sizeof(mm::Mat44));
    uniform.setUniformBlock(block);
    if (unknown08 & 2) {
      shader = grlib::CGLibCtlShader::getDecShader();
      u32 location = (shader->unknown38 + shader->unknown58)->getTextureLocation("tex");
      grlib::CGLibCtlTexture::setTexture(*unknown180, *grlib::CGLibCtlShader::getSampler(grlib::GRL_UTIL_SAMPLER_UNKNOWN_1), location);
    }
    grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(unknown170), unknown140);
    unknown140 = 0;
  }
  unknown08 &= ~0x200;
}

void DebDrawCmd::add(const mm::Vec3 &first, const mm::Vec3 &second) {
  if (m_cacheDraw->add(first, second)) {
    return;
  }
  u32 flags = unknown08;
  const mm::Vec3 *start = &first;
  const mm::Vec3 *end = &second;
  mm::Vec3 localStart;
  mm::Vec3 localEnd;
  if (flags & 8) {
    unknown002(localStart, first);
    unknown002(localEnd, second);
    start = &localStart;
    end = &localEnd;
  }
  if (!(flags & 2)) {
    if (flags & 0x20000) {
      setVertex(*start, unknown0c, 0.0f, 0.0f);
      setVertex(*end, unknown0c, 0.0f, 0.0f);
    }
    unknown140 += 2;
  }
}

void DebDrawCmd::add(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) {
  if (m_cacheDraw->add(first, second, third)) {
    return;
  }
  // Decision 62: with flag 8 clear the game writes the three locals, never written, to the vertices (tbnz at 0x7100721150, then b at 0x710072116c past the transforms to the stores at
  // 0x71007212e4). With the positions copied into the locals in an else branch: 225 instructions; with the array initialised from the positions: 206; against 216.
  mm::Vec3 local[3];
  if (unknown08 & 8) {
    unknown002(local[0], first);
    unknown002(local[1], second);
    unknown002(local[2], third);
  }
  setVertex(local[0], unknown0c, 0.0f, 0.0f);
  setVertex(local[1], unknown0c, 0.0f, 0.0f);
  setVertex(local[2], unknown0c, 0.0f, 0.0f);
  unknown140 += 3;
}

void DebDrawCmd::add(const mm::Vec3 &position) {
  if (m_cacheDraw->add(position)) {
    return;
  }
  const mm::Vec3 *vertex = &position;
  mm::Vec3 local;
  if (unknown08 & 8) {
    unknown002(local, position);
    vertex = &local;
  }
  setVertex(*vertex, unknown0c, 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(const mm::Vec3 &position, const mm::Col4 &color) {
  const mm::Vec3 *vertex = &position;
  mm::Vec3 local;
  if (unknown08 & 8) {
    unknown002(local, position);
    vertex = &local;
  }
  setVertex(*vertex, color, 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(const mm::Vec3 &position, const mm::Col3 &color) {
  const mm::Vec3 *vertex = &position;
  mm::Vec3 local;
  if (unknown08 & 8) {
    unknown002(local, position);
    vertex = &local;
  }
  setVertex(*vertex, mm::Col4(color.r, color.g, color.b, unknown0c.a), 0.0f, 0.0f);
  unknown140++;
}

void DebDrawCmd::add(const mm::Rect<int> &rect) {
  u32 flags = unknown08;
  if (!(flags & 0x20000)) {
    if (!(flags & 2)) {
      setVertex(mm::Vec3(rect.x + rect.width, rect.y, unknown14c), unknown0c, 0.0f, 0.0f);
      setVertex(mm::Vec3(rect.x, rect.y, unknown14c), unknown0c, 0.0f, 0.0f);
      setVertex(mm::Vec3(rect.x + rect.width, rect.y + rect.height, unknown14c), unknown0c, 0.0f, 0.0f);
      setVertex(mm::Vec3(rect.x, rect.y + rect.height, unknown14c), unknown0c, 0.0f, 0.0f);
      unknown140 += 4;
    } else {
      setVertex(mm::Vec3(rect.x + rect.width, rect.y, unknown14c), unknown0c, 1.0f, 0.0f);
      setVertex(mm::Vec3(rect.x, rect.y, unknown14c), unknown0c, 0.0f, 0.0f);
      setVertex(mm::Vec3(rect.x + rect.width, rect.y + rect.height, unknown14c), unknown0c, 1.0f, 1.0f);
      setVertex(mm::Vec3(rect.x, rect.y + rect.height, unknown14c), unknown0c, 0.0f, 1.0f);
      unknown140 += 4;
    }
  } else {
    setVertex(mm::Vec3(rect.x, rect.y, unknown14c), unknown0c, 0.0f, 0.0f);
    setVertex(mm::Vec3(rect.x + rect.width, rect.y, unknown14c), unknown0c, 0.0f, 0.0f);
    setVertex(mm::Vec3(rect.x + rect.width, rect.y + rect.height, unknown14c), unknown0c, 0.0f, 0.0f);
    setVertex(mm::Vec3(rect.x, rect.y + rect.height, unknown14c), unknown0c, 0.0f, 0.0f);
    setVertex(mm::Vec3(rect.x, rect.y, unknown14c), unknown0c, 0.0f, 0.0f);
    unknown140 += 5;
  }
}

void DebDraw::setOrtho() {
  if (!m_cacheDraw->setOrtho()) {
    if (unknown08 & 8) {
      unknown08 &= ~4;
    }
    unknown08 &= ~8;
  }
}

void DebDraw::clear() {
  if (!m_cacheDraw->clear()) {
    unknown0c.a = 1.0f;
    unknown1c = 1.0f;
    unknown170 = -1;
    unknown20 = -1;
    unknown24 = 0;
    unknown28 = 0;
    unknown150 = 0;
    unknown148 = 0;
    unknown14c = 0.0f;
    unknown144 = 1;
    unknown0c.r = 1.0f;
    unknown0c.g = 1.0f;
    unknown0c.b = 1.0f;
    unknown08 = 0;
    unknownc0 = mm::Mat44::identity;
    unknown30 = mm::Vec3::zero;
    unknown40 = mm::Mat44::identity;
    unknown80 = mm::Mat44::identity;
    unknown160 = mm::Vec3::zero;
    unknown156 = false;
  }
}

void DebDraw::setPerspective(f32 fovy, f32 nearClip, f32 farClip, const mm::Mat44 &view, const mm::Vec3 *position) {
  if (m_cacheDraw->setPers(view, fovy, nearClip, farClip, position)) {
    return;
  }
  if (position != nullptr) {
    unknown160 = *position;
  } else {
    unknown160 = mm::Vec3::zero;
  }
  unknown30 = view.unknown004();
  unknownc0.unknown007(mm::Vec3(-unknown30.x, -unknown30.y, -unknown30.z));

  unknown80 = view;
  unknown80.setTrans(mm::Vec3NA(mm::Vec3::zero));
  unknown40.unknown014(unknown80);
  unknown08 = (unknown08 & ~0xc) | 8;
  DevGraph::get()->getPersSys(unknown100, fovy, nearClip, farClip);
}

void DebDraw::setPerspective(const mm::Mat44 &projection, const mm::Mat44 &view) {
  unknown160 = mm::Vec3::zero;
  unknown30 = view.unknown004();
  unknownc0.unknown007(mm::Vec3(-unknown30.x, -unknown30.y, -unknown30.z));
  unknown80 = view;
  unknown80.setTrans(mm::Vec3::zero);
  unknown40.unknown014(unknown80);
  unknown08 = (unknown08 & ~0xc) | 8;
  unknown100 = projection;
}

// Written out (ruling 8): the product of the matrix argument with the model matrix (identity moved by minus the camera position, the unknown30 reads come after the identity stores) is 16
// statements. Mat44::unknown008/unknown009, Mat44::unknown001 or a file-local function for it (1.0.0: 0x7100705814, 127 instructions) differ in the order of the operands of the last add of
// each column 3 element (4 instructions). The gate's
// report of the repeated product statements is therefore kept.
void DebDraw::setMatrix(const mm::Mat44 &matrix) {
  if (!m_cacheDraw->setMatrix(matrix)) {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 4; j++) {
        unknownc0.rows[i][j] = i == j ? 1.0f : 0.0f;
      }
    }
    unknownc0.rows[3][0] = -unknown30.x;
    unknownc0.rows[3][1] = -unknown30.y;
    unknownc0.rows[3][2] = -unknown30.z;
    unknownc0.rows[3][3] = 1.0f;
    mm::Mat44 result;
    result.rows[0][0] = matrix.rows[0][0] * unknownc0.rows[0][0] + matrix.rows[0][1] * unknownc0.rows[1][0] + matrix.rows[0][2] * unknownc0.rows[2][0] + matrix.rows[0][3] * unknownc0.rows[3][0];
    result.rows[0][1] = matrix.rows[0][0] * unknownc0.rows[0][1] + matrix.rows[0][1] * unknownc0.rows[1][1] + matrix.rows[0][2] * unknownc0.rows[2][1] + matrix.rows[0][3] * unknownc0.rows[3][1];
    result.rows[0][2] = matrix.rows[0][0] * unknownc0.rows[0][2] + matrix.rows[0][1] * unknownc0.rows[1][2] + matrix.rows[0][2] * unknownc0.rows[2][2] + matrix.rows[0][3] * unknownc0.rows[3][2];
    result.rows[0][3] = matrix.rows[0][0] * unknownc0.rows[0][3] + matrix.rows[0][1] * unknownc0.rows[1][3] + matrix.rows[0][2] * unknownc0.rows[2][3] + matrix.rows[0][3] * unknownc0.rows[3][3];
    result.rows[1][0] = matrix.rows[1][0] * unknownc0.rows[0][0] + matrix.rows[1][1] * unknownc0.rows[1][0] + matrix.rows[1][2] * unknownc0.rows[2][0] + matrix.rows[1][3] * unknownc0.rows[3][0];
    result.rows[1][1] = matrix.rows[1][0] * unknownc0.rows[0][1] + matrix.rows[1][1] * unknownc0.rows[1][1] + matrix.rows[1][2] * unknownc0.rows[2][1] + matrix.rows[1][3] * unknownc0.rows[3][1];
    result.rows[1][2] = matrix.rows[1][0] * unknownc0.rows[0][2] + matrix.rows[1][1] * unknownc0.rows[1][2] + matrix.rows[1][2] * unknownc0.rows[2][2] + matrix.rows[1][3] * unknownc0.rows[3][2];
    result.rows[1][3] = matrix.rows[1][0] * unknownc0.rows[0][3] + matrix.rows[1][1] * unknownc0.rows[1][3] + matrix.rows[1][2] * unknownc0.rows[2][3] + matrix.rows[1][3] * unknownc0.rows[3][3];
    result.rows[2][0] = matrix.rows[2][0] * unknownc0.rows[0][0] + matrix.rows[2][1] * unknownc0.rows[1][0] + matrix.rows[2][2] * unknownc0.rows[2][0] + matrix.rows[2][3] * unknownc0.rows[3][0];
    result.rows[2][1] = matrix.rows[2][0] * unknownc0.rows[0][1] + matrix.rows[2][1] * unknownc0.rows[1][1] + matrix.rows[2][2] * unknownc0.rows[2][1] + matrix.rows[2][3] * unknownc0.rows[3][1];
    result.rows[2][2] = matrix.rows[2][0] * unknownc0.rows[0][2] + matrix.rows[2][1] * unknownc0.rows[1][2] + matrix.rows[2][2] * unknownc0.rows[2][2] + matrix.rows[2][3] * unknownc0.rows[3][2];
    result.rows[2][3] = matrix.rows[2][0] * unknownc0.rows[0][3] + matrix.rows[2][1] * unknownc0.rows[1][3] + matrix.rows[2][2] * unknownc0.rows[2][3] + matrix.rows[2][3] * unknownc0.rows[3][3];
    result.rows[3][0] = matrix.rows[3][0] * unknownc0.rows[0][0] + matrix.rows[3][1] * unknownc0.rows[1][0] + matrix.rows[3][2] * unknownc0.rows[2][0] + matrix.rows[3][3] * unknownc0.rows[3][0];
    result.rows[3][1] = matrix.rows[3][0] * unknownc0.rows[0][1] + matrix.rows[3][1] * unknownc0.rows[1][1] + matrix.rows[3][2] * unknownc0.rows[2][1] + matrix.rows[3][3] * unknownc0.rows[3][1];
    result.rows[3][2] = matrix.rows[3][0] * unknownc0.rows[0][2] + matrix.rows[3][1] * unknownc0.rows[1][2] + matrix.rows[3][2] * unknownc0.rows[2][2] + matrix.rows[3][3] * unknownc0.rows[3][2];
    result.rows[3][3] = matrix.rows[3][0] * unknownc0.rows[0][3] + matrix.rows[3][1] * unknownc0.rows[1][3] + matrix.rows[3][2] * unknownc0.rows[2][3] + matrix.rows[3][3] * unknownc0.rows[3][3];
    unknownc0 = result;
    unknown08 &= ~0x24;
    unknown08 |= 0x20;
  }
}

void DebDraw::setZComp(bool isEnable) {
  if (!m_cacheDraw->setZComp(isEnable)) {
    unknown154 = isEnable;
    if (DevGraph::get() != nullptr) {
      if (isEnable) {
        grlib::CGLibDepthCtl::setDepthControl(true, unknown155, GRL_COMPARE_LEQUAL);
      } else {
        grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_ALWAYS);
      }
    }
  }
}

void DebDraw::setZWrite(bool isEnable) {
  if (!m_cacheDraw->setZWrite(isEnable)) {
    unknown155 = isEnable;
    if (DevGraph::get() != nullptr) {
      if (unknown154) {
        grlib::CGLibDepthCtl::setDepthControl(true, isEnable, GRL_COMPARE_LEQUAL);
      } else {
        grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_ALWAYS);
      }
    }
  }
}

void DebDraw::setDoubleSide(bool isEnable) {
  if (!m_cacheDraw->setDoubleSide(isEnable) && DevGraph::get() != nullptr) {
    if (isEnable) {
      grlib::CGLibPolygon::setCullingOff();
    } else {
      grlib::CGLibPolygon::setCullingBack();
    }
  }
}

void DebDraw::renderPoint(const mm::Vec3 &position) {
  if (!m_cacheDraw->renderPoint(position)) {
    begin(1, 1);
    add(position);
    end();
  }
}

// Evidence for the casts of the flush functions of CacheDraw (decision 45): the game passes the address of the 12-byte record member
// to functions whose mangled names take const mm::Vec3 & (DRCUBE::flush 0x71007065c0: add x8,x0,#0xc; add x2,x0,#0x18; b DebDraw::renderCube).
void CacheDraw::DRPNT::flush(DebDraw *draw) { draw->renderPoint(reinterpret_cast<const mm::Vec3 &>(unknown0c)); }

void CacheDraw::DRPNT2D::flush(DebDraw *draw) {
  draw->setLineWidth(static_cast<u32>(unknown18));
  draw->renderPoint(reinterpret_cast<const mm::Vec3 &>(unknown0c));
  draw->setLineWidth(1);
}

void DebDraw::renderLine(const mm::Vec3 &start, const mm::Vec3 &end) {
  if (!m_cacheDraw->renderLine(start, end)) {
    begin(2, 1);
    add(start, end);
    this->end();
  }
}

void CacheDraw::DRLINE::flush(DebDraw *draw) { draw->renderLine(reinterpret_cast<const mm::Vec3 &>(unknown0c), reinterpret_cast<const mm::Vec3 &>(unknown18)); }

void DebDraw::renderLine(const mm::Pnt<int> &start, const mm::Pnt<int> &end) {
  if (!m_cacheDraw->renderLine(start, end)) {
    begin(2, 1);
    add(start, end);
    this->end();
  }
}

void DebDraw::renderTriangle(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) {
  if (!m_cacheDraw->renderTriangle(first, second, third)) {
    begin(3, 4);
    add(first);
    add(second);
    add(third);
    add(first);
    end();
  }
}

void CacheDraw::DRTRI::flush(DebDraw *draw) {
  draw->renderTriangle(reinterpret_cast<const mm::Vec3 &>(unknown0c), reinterpret_cast<const mm::Vec3 &>(unknown18), reinterpret_cast<const mm::Vec3 &>(unknown24));
}

void DebDraw::renderTriangleFill(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) {
  if (!m_cacheDraw->renderTriangleFill(first, second, third)) {
    begin(6, 3);
    add(first);
    add(second);
    add(third);
    end();
  }
}

void CacheDraw::DRTRI_FILL::flush(DebDraw *draw) {
  draw->renderTriangleFill(reinterpret_cast<const mm::Vec3 &>(unknown0c), reinterpret_cast<const mm::Vec3 &>(unknown18), reinterpret_cast<const mm::Vec3 &>(unknown24));
}

void DebDraw::renderRect(int x, int y, int width, int height) {
  if (!m_cacheDraw->renderRect(mm::Rect<int>(x, y, width, height))) {
    renderRect(mm::Rect<int>(x, y, width, height));
  }
}

void DebDraw::renderRectFill(int x, int y, int width, int height) {
  if (!m_cacheDraw->renderRectFill(mm::Rect<int>(x, y, width, height))) {
    renderRectFill(mm::Rect<int>(x, y, width, height));
  }
}

void DebDraw::renderPrimFill(const mm::PrimBase *prim) {
  if (prim->type == mm::PrimBase::PRIM_CUBE) {
    cubeFill(static_cast<const mm::Cube *>(prim));
  }
}

void DebDraw::cubeFill(const mm::Cube *cube) {
  mm::mtl::FixedArray<mm::Vec3, 8> vertices;
  cube->getVertices(vertices);
  begin(6, 10);
  add(vertices[0]);
  add(vertices[1]);
  add(vertices[3]);
  add(vertices[2]);
  add(vertices[7]);
  add(vertices[6]);
  add(vertices[4]);
  add(vertices[5]);
  add(vertices[0]);
  add(vertices[1]);
  end();
  begin(6, 4);
  add(vertices[1]);
  add(vertices[2]);
  add(vertices[5]);
  add(vertices[6]);
  end();
  begin(6, 4);
  add(vertices[3]);
  add(vertices[0]);
  add(vertices[7]);
  add(vertices[4]);
  end();
}

void DebDraw::cube(const mm::Cube *cube) {
  mm::mtl::FixedArray<mm::Vec3, 8> vertices;
  cube->getVertices(vertices);
  begin(3, 10);
  add(vertices[0]);
  add(vertices[1]);
  add(vertices[2]);
  add(vertices[3]);
  add(vertices[0]);
  add(vertices[4]);
  add(vertices[5]);
  add(vertices[6]);
  add(vertices[7]);
  add(vertices[4]);
  end();
  begin(2, 3);
  add(vertices[5], vertices[1]);
  add(vertices[6], vertices[2]);
  add(vertices[7], vertices[3]);
  end();
}

void DebDraw::cylinder(const mm::Cylinder *cylinder) {
  mm::Mat44 matrix;
  cylinder->getMat(matrix);
  setMatrix(matrix);
  begin(3, 34);
  for (int i = 0; i < 17; i++) {
    add(unknown005[i % 16]);
  }
  for (int i = 0; i < 17; i++) {
    add(unknown006[i % 16]);
  }
  end();
  begin(2, 15);
  for (int i = 1; i < 16; i++) {
    add(unknown005[i], unknown006[i]);
  }
  end();
}

void DebDraw::sphere(const mm::Sphere *sphere) { renderSphere(sphere->getPos(), sphere->scale.x, 8); }

// One inline helper for the matrix stays out of line (3 calls); the extreme index search helper gives 515/595 instructions against 516/599.
void DebDraw::renderSphere(const mm::Vec3 &center, f32 radius, int division) {
  if (m_cacheDraw->renderSphere(center, radius, division)) {
    return;
  }
  setMatrix(mm::Mat44::identity);
  int half = division / 2;
  int minIndex = 0;
  f32 maxX = -1.0e12f;
  f32 minX = 1.0e12f;
  int maxIndex = 0;
  mm::Vec3 point;
  mm::Vec3 screen;
  for (int i = 0; i < half; i++) {
    mm::Mat44 rotation;
    rotation.setRotY((i * 3.1415927f) / (division / 4));
    mm::Mat44 matrix;
    // The view rotation is copied first: with unknown80 as the operand of the product its elements load in another order.
    matrix = unknown80;
    matrix = rotation * matrix;
    matrix.setTrans(mm::Vec3NA(center));
    for (int j = 0; j <= half; j++) {
      f32 angle = (j * 3.1415927f) / half;
      unknown010(point, matrix, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f));
      getScreenPos(screen, point);
      if (screen.x < minX) {
        minX = screen.x;
        minIndex = i;
      }
      if (screen.x > maxX) {
        maxX = screen.x;
        maxIndex = i;
      }
    }
  }
  {
    mm::Mat44 rotation;
    rotation.setRotY((minIndex * 3.1415927f) / (division / 4));
    mm::Mat44 matrix;
    matrix = unknown80;
    matrix = rotation * matrix;
    matrix.setTrans(mm::Vec3NA(center));
    begin(3, half + 1);
    for (int j = 0; j <= half; j++) {
      f32 angle = (j * 3.1415927f) / half;
      add(unknown009(matrix, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f)));
    }
    end();
  }
  {
    mm::Mat44 rotation;
    rotation.setRotY((maxIndex * 3.1415927f) / (division / 4));
    mm::Mat44 matrix;
    matrix = unknown80;
    matrix = rotation * matrix;
    matrix.setTrans(mm::Vec3NA(center));
    begin(3, half + 1);
    for (int j = 0; j <= half; j++) {
      f32 angle = (j * 3.1415927f) / half;
      add(unknown009(matrix, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f)));
    }
    end();
  }
}

void DebDraw::renderSphereFill(const mm::Vec3 &center, f32 radius, int division) {
  if (!m_cacheDraw->renderSphereFill(center, radius, division)) {
    setMatrix(mm::Mat44::identity);
    int half = division / 2;
    int minIndex = 0;
    int maxIndex = 0;
    f32 minX = 1.0e12f;
    f32 maxX = -1.0e12f;
    mm::Vec3 point;
    mm::Vec3 screen;
    for (int i = 0; i < half; i++) {
      mm::Mat44 rotation;
      rotation.setRotY((i * 3.1415927f) / (division / 4));
      mm::Mat44 matrix;
      matrix = unknown80;
      matrix = rotation * matrix;
      matrix.setTrans(mm::Vec3NA(center));
      for (int j = 0; j <= half; j++) {
        f32 angle = (j * 3.1415927f) / half;
        unknown010(point, matrix, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f));
        getScreenPos(screen, point);
        if (screen.x < minX) {
          minX = screen.x;
          minIndex = i;
        }
        if (screen.x > maxX) {
          maxX = screen.x;
          maxIndex = i;
        }
      }
    }
    {
      mm::Mat44 rotation;
      rotation.setRotY((minIndex * 3.1415927f) / (division / 4));
      mm::Mat44 matrix;
      matrix = unknown80;
      matrix = rotation * matrix;
      matrix.setTrans(mm::Vec3NA(center));
      begin(5, half);
      for (int j = 0; j < half; j++) {
        f32 angle = (j * 3.1415927f) / half;
        f32 nextAngle = ((j + 1) * 3.1415927f) / half;
        add(unknown009(matrix, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f)), unknown009(matrix, mm::Vec3(sinf(nextAngle) * radius, cosf(nextAngle) * radius, 0.0f)), center);
      }
      end();
    }
    {
      mm::Mat44 rotation;
      rotation.setRotY((maxIndex * 3.1415927f) / (division / 4));
      mm::Mat44 matrix;
      matrix = unknown80;
      matrix = rotation * matrix;
      matrix.setTrans(mm::Vec3NA(center));
      begin(5, half);
      for (int j = 0; j < half; j++) {
        f32 angle = (j * 3.1415927f) / half;
        f32 nextAngle = ((j + 1) * 3.1415927f) / half;
        add(unknown009(matrix, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f)), unknown009(matrix, mm::Vec3(sinf(nextAngle) * radius, cosf(nextAngle) * radius, 0.0f)), center);
      }
      end();
    }
  }
}

void DebDraw::renderSphere(const mm::Sphere &sphere, int division) { renderSphere(sphere.getPos(), sphere.scale.x, division); }

void DebDraw::setCol(const mm::Col4 &color) {
  if (!m_cacheDraw->setCol(color)) {
    unknown0c = color;
    unknown004(unknown0c);
    unknown08 &= ~4;
  }
}

void DebDraw::setCol(const mm::Col3 &color, f32 alpha) {
  CacheDraw *cacheDraw = m_cacheDraw;
  mm::Col4 opaque;
  opaque.r = color.r;
  opaque.g = color.g;
  opaque.b = color.b;
  opaque.a = 1.0f;
  if (!cacheDraw->setCol(opaque)) {
    unknown0c.r = color.r;
    unknown0c.g = color.g;
    unknown0c.b = color.b;
    unknown0c.a = alpha;
    unknown004(unknown0c);
    unknown08 &= ~4;
  }
}

void DebDraw::setCol(f32 r, f32 g, f32 b, f32 a) { setCol(mm::Col4(r, g, b, a)); }

void DebDraw::renderAxis(f32 length) {
  if (!m_cacheDraw->renderAxis(length)) {
    mm::Col4 color = unknown0c;
    setCol(mm::Col3::red, 1.0f);
    renderLine(mm::Vec3::zero, mm::Vec3(length, 0.0f, 0.0f));
    setCol(mm::Col3::green, 1.0f);
    renderLine(mm::Vec3::zero, mm::Vec3(0.0f, length, 0.0f));
    setCol(mm::Col3::blue, 1.0f);
    renderLine(mm::Vec3::zero, mm::Vec3(0.0f, 0.0f, length));
    setCol(color);
  }
}

void DebDraw::renderArrow(const mm::Vec3 &start, const mm::Vec3 &end) {
  if (!m_cacheDraw->renderArrow(start, end)) {
    begin(2, 1);
    add(start, end);
    this->end();
    mm::Vec3 direction = end - start;
    mm::Vec3 base = start + direction * 0.7f;
    f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    f32 yaw = atan2f(direction.x, direction.z);
    f32 pitch = atan2f(direction.y, sqrtf(direction.x * direction.x + direction.z * direction.z));
    mm::Mat44 rotation;
    rotation.setRotXYZ(mm::Vec3(-pitch, yaw, 0.0f));
    rotation.setTrans(base);
    f32 size = length * 0.05f;
    f32 back = length * -0.05f;
    begin(6, 8);
    add(unknown009(rotation, mm::Vec3(size, 0.0f, 0.0f)));
    add(end);
    add(unknown009(rotation, mm::Vec3(0.0f, size, 0.0f)));
    add(unknown009(rotation, mm::Vec3(back, 0.0f, 0.0f)));
    add(unknown009(rotation, mm::Vec3(size, 0.0f, 0.0f)));
    add(unknown009(rotation, mm::Vec3(0.0f, back, 0.0f)));
    add(end);
    add(unknown009(rotation, mm::Vec3(back, 0.0f, 0.0f)));
    this->end();
  }
}

void DebDraw::renderCubeArrow(const mm::Vec3 &start, const mm::Vec3 &end) {
  if (!m_cacheDraw->renderCubeArrow(start, end)) {
    begin(2, 1);
    add(start, end);
    this->end();
    mm::Vec3 direction = end - start;
    mm::Vec3 base = start + direction * 0.8f;
    f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    f32 yaw = atan2f(direction.x, direction.z);
    f32 pitch = atan2f(direction.y, sqrtf(direction.x * direction.x + direction.z * direction.z));
    mm::Mat44 rotation;
    rotation.setRotXYZ(mm::Vec3(-pitch, yaw, 0.0f));
    rotation.setTrans(base);
    // Only a Vec3NA copy of end matches: a Vec3 copy aligns 363 of the 455 instructions and `end` without a copy gives 465. A table or loop over the corners gives 400 to 462.
    mm::Vec3NA tip = end;
    f32 size = length * 0.07f;
    f32 back = length * -0.07f;
    begin(6, 10);
    add(unknown009(rotation, mm::Vec3(size, size, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(size, size, 0.0f)));
    add(unknown009(rotation, mm::Vec3(back, size, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(back, size, 0.0f)));
    add(unknown009(rotation, mm::Vec3(back, back, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(back, back, 0.0f)));
    add(unknown009(rotation, mm::Vec3(size, back, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(size, back, 0.0f)));
    add(unknown009(rotation, mm::Vec3(size, size, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(size, size, 0.0f)));
    this->end();
    begin(6, 4);
    add(unknown009(rotation, mm::Vec3(size, size, 0.0f)));
    add(unknown009(rotation, mm::Vec3(size, back, 0.0f)));
    add(unknown009(rotation, mm::Vec3(back, size, 0.0f)));
    add(unknown009(rotation, mm::Vec3(back, back, 0.0f)));
    this->end();
    begin(6, 4);
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(size, size, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(size, back, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(back, size, 0.0f)));
    add(mm::Vec3(tip) + mm::unknown019(rotation, mm::Vec3(back, back, 0.0f)));
    this->end();
  }
}

bool DebDraw::getScreenPos(mm::Vec3 &result, const mm::Vec3 &position) {
  f32 dx = position.x - unknown30.x;
  f32 dy = position.y - unknown30.y;
  f32 dz = position.z - unknown30.z;
  f32 viewZ = dx * unknown40.rows[0][2] + dy * unknown40.rows[1][2] + dz * unknown40.rows[2][2] + unknown40.rows[3][2];
  if (viewZ >= 0.0f) {
    return false;
  }
  f32 viewY = dx * unknown40.rows[0][1] + dy * unknown40.rows[1][1] + dz * unknown40.rows[2][1] + unknown40.rows[3][1];
  f32 viewX = dx * unknown40.rows[0][0] + dy * unknown40.rows[1][0] + dz * unknown40.rows[2][0] + unknown40.rows[3][0];
  // 1.0.0: 0x710071c1cc. The game adds the terms of clipX from the last row to the first (viewY * m10 + m00 * viewX, then viewZ * m20 + sum): in one expression the first two additions keep the
  // order of the source and the loads of m10 and m00 swap (2 differing rows at +0xb4 and +0xc0, 100 instructions either way); the terms accumulated in the order below match.
  f32 clipXFromX = unknown100.rows[0][0] * viewX;
  f32 clipX = viewY * unknown100.rows[1][0] + clipXFromX;
  clipX = viewZ * unknown100.rows[2][0] + clipX;
  clipX = clipX + unknown100.rows[3][0];
  f32 clipY = viewX * unknown100.rows[0][1] + viewY * unknown100.rows[1][1] + viewZ * unknown100.rows[2][1] + unknown100.rows[3][1];
  f32 clipZ = viewX * unknown100.rows[0][2] + viewY * unknown100.rows[1][2] + viewZ * unknown100.rows[2][2] + unknown100.rows[3][2];
  f32 w = viewX * unknown100.rows[0][3] + viewY * unknown100.rows[1][3] + viewZ * unknown100.rows[2][3] + unknown100.rows[3][3];
  f32 x = clipX / w;
  f32 y = clipY / w;
  f32 z = clipZ / w;
  result.x = (x + 1.0f) * (static_cast<f32>(DevGraph::get()->unknown228.width) * 0.5f);
  result.y = (1.0f - y) * (static_cast<f32>(DevGraph::get()->unknown228.height) * 0.5f);
  result.z = z;
  return true;
}

// Ruling 8: the screen position block (both getScreenPos calls, the zeroed z and the length) is written out in the four Mat44 overloads and the four Vec3 overloads. A file-local helper with the
// position and an out parameter for the length was measured on this function: 474 instructions like the game, 88 differing rows (the frame is 160 bytes against 176, the helper's screen
// positions take other stack slots). The direction transform is mm::unknown019.
void DebDraw::renderArrowAxis(const mm::Mat44 &matrix, int size, bool isCube) {
  mm::Vec3 position = matrix.unknown004();
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 length = sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                     (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  if (length < 0.000001f) {
    return;
  }
  f32 scale = size / length;
  mm::Col4 saved = unknown0c;
  setCol(mm::Col3::red, 1.0f);
  if (isCube) {
    renderCubeArrow(position, position + mm::unknown019(matrix, mm::Vec3(scale, 0.0f, 0.0f)));
  } else {
    renderArrow(position, position + mm::unknown019(matrix, mm::Vec3(scale, 0.0f, 0.0f)));
  }
  setCol(mm::Col3::green, 1.0f);
  if (isCube) {
    renderCubeArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, scale, 0.0f)));
  } else {
    renderArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, scale, 0.0f)));
  }
  setCol(mm::Col3::blue, 1.0f);
  if (isCube) {
    renderCubeArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, 0.0f, scale)));
  } else {
    renderArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, 0.0f, scale)));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxisX(const mm::Vec3 &position, int size, const mm::Col4 *color, bool isCube) {
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 length = sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                     (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  f32 scale = size / length;
  mm::Col4 saved = unknown0c;
  if (color == nullptr) {
    setCol(mm::Col3::red, 1.0f);
  } else {
    setCol(*color);
  }
  if (isCube) {
    renderCubeArrow(position, position + mm::Vec3(scale, 0.0f, 0.0f));
  } else {
    renderArrow(position, position + mm::Vec3(scale, 0.0f, 0.0f));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxisX(const mm::Mat44 &matrix, int size, const mm::Col4 *color, bool isCube) {
  mm::Vec3 position = matrix.unknown004();
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 scale = size / sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                           (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  mm::Col4 saved = unknown0c;
  if (color == nullptr) {
    setCol(mm::Col3::red, 1.0f);
  } else {
    setCol(*color);
  }
  if (isCube) {
    renderCubeArrow(position, position + mm::unknown019(matrix, mm::Vec3(scale, 0.0f, 0.0f)));
  } else {
    renderArrow(position, position + mm::unknown019(matrix, mm::Vec3(scale, 0.0f, 0.0f)));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxisY(const mm::Vec3 &position, int size, const mm::Col4 *color, bool isCube) {
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 length = sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                     (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  f32 scale = size / length;
  mm::Col4 saved = unknown0c;
  if (color == nullptr) {
    setCol(mm::Col3::green, 1.0f);
  } else {
    setCol(*color);
  }
  if (isCube) {
    renderCubeArrow(position, position + mm::Vec3(0.0f, scale, 0.0f));
  } else {
    renderArrow(position, position + mm::Vec3(0.0f, scale, 0.0f));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxisY(const mm::Mat44 &matrix, int size, const mm::Col4 *color, bool isCube) {
  mm::Vec3 position = matrix.unknown004();
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 scale = size / sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                           (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  mm::Col4 saved = unknown0c;
  if (color == nullptr) {
    setCol(mm::Col3::green, 1.0f);
  } else {
    setCol(*color);
  }
  if (isCube) {
    renderCubeArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, scale, 0.0f)));
  } else {
    renderArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, scale, 0.0f)));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxisZ(const mm::Vec3 &position, int size, const mm::Col4 *color, bool isCube) {
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 length = sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                     (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  f32 scale = size / length;
  mm::Col4 saved = unknown0c;
  if (color == nullptr) {
    setCol(mm::Col3::blue, 1.0f);
  } else {
    setCol(*color);
  }
  if (isCube) {
    renderCubeArrow(position, position + mm::Vec3(0.0f, 0.0f, scale));
  } else {
    renderArrow(position, position + mm::Vec3(0.0f, 0.0f, scale));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxisZ(const mm::Mat44 &matrix, int size, const mm::Col4 *color, bool isCube) {
  mm::Vec3 position = matrix.unknown004();
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 scale = size / sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                           (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  if (!mm::isValidFloat(scale)) {
    return;
  }
  mm::Col4 saved = unknown0c;
  if (color == nullptr) {
    setCol(mm::Col3::blue, 1.0f);
  } else {
    setCol(*color);
  }
  if (isCube) {
    renderCubeArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, 0.0f, scale)));
  } else {
    renderArrow(position, position + mm::unknown019(matrix, mm::Vec3(0.0f, 0.0f, scale)));
  }
  setCol(saved);
}

void DebDraw::renderArrowAxis(const mm::Vec3 &position, int size, bool isCube) {
  mm::Vec3 screenStart;
  if (!getScreenPos(screenStart, position)) {
    return;
  }
  mm::Vec3 screenEnd;
  if (!getScreenPos(screenEnd,
                    mm::Vec3(mm::Vec3::unitX.x * unknown80.rows[0][0] + mm::Vec3::unitX.y * unknown80.rows[1][0] + mm::Vec3::unitX.z * unknown80.rows[2][0],
                             mm::Vec3::unitX.x * unknown80.rows[0][1] + mm::Vec3::unitX.y * unknown80.rows[1][1] + mm::Vec3::unitX.z * unknown80.rows[2][1],
                             mm::Vec3::unitX.x * unknown80.rows[0][2] + mm::Vec3::unitX.y * unknown80.rows[1][2] + mm::Vec3::unitX.z * unknown80.rows[2][2]) +
                        position)) {
    return;
  }
  screenStart.z = 0.0f;
  screenEnd.z = 0.0f;
  f32 length = sqrtf((screenStart.x - screenEnd.x) * (screenStart.x - screenEnd.x) + (screenStart.y - screenEnd.y) * (screenStart.y - screenEnd.y) +
                     (screenStart.z - screenEnd.z) * (screenStart.z - screenEnd.z));
  f32 scale = size / length;
  mm::Col4 saved = unknown0c;
  setCol(mm::Col3::red, 1.0f);
  if (isCube) {
    renderCubeArrow(position, position + mm::Vec3(scale, 0.0f, 0.0f));
  } else {
    renderArrow(position, position + mm::Vec3(scale, 0.0f, 0.0f));
  }
  setCol(mm::Col3::green, 1.0f);
  if (isCube) {
    renderCubeArrow(position, position + mm::Vec3(0.0f, scale, 0.0f));
  } else {
    renderArrow(position, position + mm::Vec3(0.0f, scale, 0.0f));
  }
  setCol(mm::Col3::blue, 1.0f);
  if (isCube) {
    renderCubeArrow(position, position + mm::Vec3(0.0f, 0.0f, scale));
  } else {
    renderArrow(position, position + mm::Vec3(0.0f, 0.0f, scale));
  }
  setCol(saved);
}

void DebDraw::renderOBB(const mm::Obb &obb) {
  if (!m_cacheDraw->renderOBB(obb)) {
    mm::Vec3 vertices[8];
    obb.getVertices(vertices);
    begin(3, 10);
    add(vertices[0]);
    add(vertices[1]);
    add(vertices[2]);
    add(vertices[3]);
    add(vertices[0]);
    add(vertices[4]);
    add(vertices[5]);
    add(vertices[6]);
    add(vertices[7]);
    add(vertices[4]);
    end();
    renderLine(vertices[1], vertices[5]);
    renderLine(vertices[2], vertices[6]);
    renderLine(vertices[3], vertices[7]);
  }
}

void DebDraw::renderCube(const mm::Vec3 &min, const mm::Vec3 &max) {
  if (!m_cacheDraw->renderCube(min, max)) {
    unknown08 &= ~4;
    begin(3, 10);
    add(min);
    add(mm::Vec3(max.x, min.y, min.z));
    add(mm::Vec3(max.x, max.y, min.z));
    add(mm::Vec3(min.x, max.y, min.z));
    add(min);
    add(mm::Vec3(min.x, min.y, max.z));
    add(mm::Vec3(max.x, min.y, max.z));
    add(mm::Vec3(max.x, max.y, max.z));
    add(mm::Vec3(min.x, max.y, max.z));
    add(mm::Vec3(min.x, min.y, max.z));
    end();
    begin(2, 3);
    add(mm::Vec3(max.x, min.y, min.z), mm::Vec3(max.x, min.y, max.z));
    add(mm::Vec3(max.x, max.y, min.z), mm::Vec3(max.x, max.y, max.z));
    add(mm::Vec3(min.x, max.y, min.z), mm::Vec3(min.x, max.y, max.z));
    end();
  }
}

void DebDraw::renderCubeFill(const mm::Vec3 &min, const mm::Vec3 &max) {
  if (!m_cacheDraw->renderCubeFill(min, max)) {
    begin(6, 10);
    add(min);
    add(mm::Vec3(max.x, min.y, min.z));
    add(mm::Vec3(min.x, max.y, min.z));
    add(mm::Vec3(max.x, max.y, min.z));
    add(mm::Vec3(min.x, max.y, max.z));
    add(mm::Vec3(max.x, max.y, max.z));
    add(mm::Vec3(min.x, min.y, max.z));
    add(mm::Vec3(max.x, min.y, max.z));
    add(min);
    add(mm::Vec3(max.x, min.y, min.z));
    end();
    begin(6, 4);
    add(min);
    add(mm::Vec3(min.x, max.y, min.z));
    add(mm::Vec3(min.x, min.y, max.z));
    add(mm::Vec3(min.x, max.y, max.z));
    end();
    begin(6, 4);
    add(mm::Vec3(max.x, max.y, min.z));
    add(mm::Vec3(max.x, min.y, min.z));
    add(mm::Vec3(max.x, max.y, max.z));
    add(mm::Vec3(max.x, min.y, max.z));
    end();
  }
}

void DebDraw::renderPrim(const mm::PrimBase *prim) {
  CacheDraw *cacheDraw = m_cacheDraw;
  mm::Mat44 matrix;
  prim->getMat(matrix);
  if (!cacheDraw->renderPrim(matrix, prim->type)) {
    switch (prim->type) {
    case mm::PrimBase::PRIM_CUBE:
      cube(static_cast<const mm::Cube *>(prim));
      break;
    case mm::PrimBase::PRIM_CYLINDER:
      cylinder(static_cast<const mm::Cylinder *>(prim));
      break;
    case mm::PrimBase::PRIM_SPHERE:
      sphere(static_cast<const mm::Sphere *>(prim));
      break;
    }
  }
}

void DebDraw::renderRect(const mm::Rect<int> &rect) {
  if (!m_cacheDraw->renderRect(rect)) {
    unknown08 &= ~0xa;
    begin(3, 5);
    add(rect.x, rect.y, 0);
    add(rect.x + rect.width, rect.y, 0);
    add(rect.x + rect.width, rect.y + rect.height, 0);
    add(rect.x - 1, rect.y + rect.height, 0);
    add(rect.x, rect.y, 0);
    end();
  }
}

void DebDraw::renderRectFill(const mm::Rect<int> &rect) {
  if (!m_cacheDraw->renderRectFill(rect)) {
    unknown08 &= ~0xa;
    begin(6, 4);
    add(rect.x, rect.y, 0);
    add(rect.x + rect.width, rect.y, 0);
    add(rect.x, rect.y + rect.height, 0);
    add(rect.x + rect.width, rect.y + rect.height, 0);
    end();
  }
}

void DebDraw::renderRectFill(const mm::Rect<int> &first, const mm::Rect<int> &second) {
  begin(6, 4);
  add(first.x, first.y, second.x, second.y);
  add(first.x + first.width, first.y, second.x + second.width, second.y);
  add(first.x, first.y + first.height, second.x, second.y + second.height);
  add(first.x + first.width, first.y + first.height, second.x + second.width, second.y + second.height);
  end();
}

void DebDraw::renderDiamondUp(const mm::Rect<int> &rect) {
  mm::Col4 color = unknown0c;
  setCol(mm::Col4(color.r * 1.3f, color.g * 1.3f, color.b * 1.3f, color.a));
  begin(2, 1);
  add(rect.x, rect.y + rect.height / 2, rect.x + rect.width / 2, rect.y);
  end();
  setCol(mm::Col4(color.r * 1.1f, color.g * 1.1f, color.b * 1.1f, color.a));
  begin(2, 1);
  add(rect.x + rect.width / 2, rect.y, rect.x + rect.width, rect.y + rect.height / 2);
  end();
  setCol(mm::Col4(color.r * 0.7f, color.g * 0.7f, color.b * 0.7f, color.a));
  begin(2, 1);
  add(rect.x + rect.width, rect.y + rect.height / 2, rect.x + rect.width / 2, rect.y + rect.height);
  end();
  setCol(mm::Col4(color.r * 0.9f, color.g * 0.9f, color.b * 0.9f, color.a));
  begin(2, 1);
  add(rect.x + rect.width / 2, rect.y + rect.height, rect.x, rect.y + rect.height / 2);
  end();
  setCol(color);
}

void DebDraw::renderDiamondDown(const mm::Rect<int> &rect) {
  mm::Col4 color = unknown0c;
  setCol(mm::Col4(color.r * 0.7f, color.g * 0.7f, color.b * 0.7f, color.a));
  begin(2, 1);
  add(rect.x, rect.y + rect.height / 2, rect.x + rect.width / 2, rect.y);
  end();
  setCol(mm::Col4(color.r * 0.9f, color.g * 0.9f, color.b * 0.9f, color.a));
  begin(2, 1);
  add(rect.x + rect.width / 2, rect.y, rect.x + rect.width, rect.y + rect.height / 2);
  end();
  setCol(mm::Col4(color.r * 1.3f, color.g * 1.3f, color.b * 1.3f, color.a));
  begin(2, 1);
  add(rect.x + rect.width / 2, rect.y + rect.height, rect.x + rect.width, rect.y + rect.height / 2);
  end();
  setCol(mm::Col4(color.r * 1.1f, color.g * 1.1f, color.b * 1.1f, color.a));
  begin(2, 1);
  add(rect.x, rect.y + rect.height / 2, rect.x + rect.width / 2, rect.y + rect.height);
  end();
  setCol(color);
}

void DebDraw::renderDiamondFill(const mm::Rect<int> &rect) {
  begin(6, 4);
  add(rect.x + rect.width / 2, rect.y);
  add(rect.x + rect.width, rect.y + rect.height / 2);
  add(rect.x, rect.y + rect.height / 2);
  add(rect.x + rect.width / 2, rect.y + rect.height);
  end();
}

void DebDraw::renderSquareFill(f32 width, f32 height) {
  if (!m_cacheDraw->renderSquareFill(width, height)) {
    mm::Vec3 fourth(width * -0.5f, height * 0.5f, 0.0f);
    mm::Vec3 third(width * 0.5f, height * 0.5f, 0.0f);
    mm::Vec3 second(width * -0.5f, height * -0.5f, 0.0f);
    mm::Vec3 first(width * 0.5f, height * -0.5f, 0.0f);
    begin(6, 4);
    add(fourth);
    add(third);
    add(second);
    add(first);
    end();
  }
}

void DebDraw::renderSquare(f32 width, f32 height) {
  if (!m_cacheDraw->renderSquare(width, height)) {
    mm::Vec3 fourth(width * -0.5f, height * 0.5f, 0.0f);
    mm::Vec3 third(width * 0.5f, height * 0.5f, 0.0f);
    mm::Vec3 second(width * -0.5f, height * -0.5f, 0.0f);
    mm::Vec3 first(width * 0.5f, height * -0.5f, 0.0f);
    begin(3, 5);
    add(fourth);
    add(third);
    add(first);
    add(second);
    add(fourth);
    end();
  }
}

void DebDraw::renderGrid(f32 size, f32 step) {
  if (!m_cacheDraw->renderGrid(size, step)) {
    int count = static_cast<int>(size / step);
    begin(2, count << 2 | 2);
    if (count >= 0) {
      f32 min = -(count * step);
      f32 max = count * step;
      f32 pos = min;
      for (int i = 0; i <= count * 2; i++) {
        add(mm::Vec3(pos, 0.0f, min), mm::Vec3(pos, 0.0f, max));
        add(mm::Vec3(min, 0.0f, pos), mm::Vec3(max, 0.0f, pos));
        pos += step;
      }
    }
    end();
    renderAxis(1.0f);
  }
}

void DebDraw::renderCircle(const mm::Vec3 &center, f32 radius, int division) {
  if (!m_cacheDraw->renderCircle(center, radius, division)) {
    u32 flags = unknown08;
    begin(3, division + 1);
    if (!(flags & 8)) {
      for (int i = 0; i <= division; i++) {
        f32 angle = (6.2831855f / division) * i;
        add(mm::Vec3(center.x + sinf(angle) * radius, center.y + cosf(angle) * radius, 0.0f));
      }
    } else {
      for (int i = 0; i <= division; i++) {
        f32 angle = (6.2831855f / division) * i;
        add(mm::Vec3(center.x + sinf(angle) * radius, center.y, center.z + cosf(angle) * radius));
      }
    }
    end();
  }
}

void DebDraw::renderCircleFill(const mm::Vec3 &center, f32 radius, int division) {
  if (!m_cacheDraw->renderCircle(center, radius, division)) {
    u32 flags = unknown08;
    begin(7, division + 2);
    add(center);
    if (!(flags & 8)) {
      for (int i = division; i >= 0; i--) {
        f32 angle = (6.2831855f / division) * i;
        add(mm::Vec3(center.x + sinf(angle) * radius, center.y + cosf(angle) * radius, 0.0f));
      }
    } else {
      for (int i = division; i >= 0; i--) {
        f32 angle = (6.2831855f / division) * i;
        add(mm::Vec3(center.x + sinf(angle) * radius, center.y, center.z + cosf(angle) * radius));
      }
    }
    end();
  }
}

void DebDraw::renderCircle(const mm::Mat44 &matrix, f32 radius, int division) {
  if (!m_cacheDraw->renderCircle(matrix, radius, division) && (unknown08 & 8)) {
    begin(3, division + 1);
    for (int i = 0; i <= division; i++) {
      f32 angle = (6.2831855f / division) * i;
      add(unknown009(matrix, mm::Vec3(sinf(angle) * radius, 0.0f, cosf(angle) * radius)));
    }
    end();
  }
}

// The angle is written out in each call: with a local for it the vertex function and center.x are not hoisted into the guard and latch of the loop, as the game does.
void DebDraw::renderFan(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle) {
  if (!m_cacheDraw->renderFan(center, radius, direction, angle)) {
    u32 flags = unknown08;
    int division = static_cast<int>(angle / 0.17453294f) + 1;
    begin(3, division + 3);
    if (!(flags & 8)) {
      add(mm::Vec3(center.x, center.y, center.z));
      for (int i = 0; i <= division; i++) {
        add(center.x + sinf((angle / division) * i - angle * 0.5f + direction) * radius, center.y + cosf((angle / division) * i - angle * 0.5f + direction) * radius, 0.0f);
      }
      add(center.x, center.y, center.z);
    } else {
      add(mm::Vec3(center.x, center.y, center.z));
      for (int i = 0; i <= division; i++) {
        add(center.x + sinf((angle / division) * i - angle * 0.5f + direction) * radius, center.y, center.z + cosf((angle / division) * i - angle * 0.5f + direction) * radius);
      }
      add(center.x, center.y, center.z);
    }
    end();
  }
}

void DebDraw::renderFanFill(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle) {
  if (!m_cacheDraw->renderFanFill(center, radius, direction, angle)) {
    u32 flags = unknown08;
    int division = static_cast<int>(angle / 0.17453294f) + 1;
    begin(7, division + 2);
    add(center);
    if (!(flags & 8)) {
      for (int i = division; i >= 0; i--) {
        f32 rot = (angle / division) * i - angle * 0.5f + direction;
        add(center.x + sinf(rot) * radius, center.y + cosf(rot) * radius, 0.0f);
      }
    } else {
      for (int i = division; i >= 0; i--) {
        f32 rot = (angle / division) * i - angle * 0.5f + direction;
        add(center.x + sinf(rot) * radius, center.y, center.z + cosf(rot) * radius);
      }
    }
    end();
  }
}

void DebDraw::renderConeFill(f32 radius, f32 height, u32 division) {
  if (!m_cacheDraw->renderConeFill(radius, height, division)) {
    mm::Vec3 apex(0.0f, radius, 0.0f);
    u32 count = 8;
    if (division >= 8) {
      count = division;
    }
    begin(5, count);
    for (u32 i = 0; i < count; i++) {
      f32 angle = (6.2831855f / count) * i;
      f32 nextIndex = 0.0f;
      if (i != count - 1) {
        nextIndex = i + 1;
      }
      f32 nextAngle = (6.2831855f / count) * nextIndex;
      f32 firstSin = sinf(angle);
      f32 firstCos = cosf(angle);
      f32 secondSin = sinf(nextAngle);
      f32 secondCos = cosf(nextAngle);
      mm::Vec3 first(firstSin * height, 0.0f, firstCos * height);
      mm::Vec3 second(secondSin * height, 0.0f, secondCos * height);
      add(apex, first, second);
    }
    end();
  }
}

void DebDraw::renderCylinder(f32 radius, f32 height, u32 division) {
  if (!m_cacheDraw->renderCylinder(radius, height, division)) {
    u32 count = 8;
    if (division >= 8) {
      count = division;
    }
    begin(3, count + 1);
    f32 step = 6.2831855f / count;
    u32 i = 0;
    do {
      i++;
      f32 angle = step * (i % count);
      f32 angleSin = sinf(angle);
      f32 angleCos = cosf(angle);
      mm::Vec3 rim(angleSin * height, radius * 0.5f, angleCos * height);
      add(rim);
    } while (i <= count);
    end();
    begin(3, count + 1);
    i = 0;
    do {
      i++;
      f32 angle = step * (i % count);
      f32 angleSin = sinf(angle);
      f32 angleCos = cosf(angle);
      mm::Vec3 rim(angleSin * height, radius * -0.5f, angleCos * height);
      add(rim);
    } while (i <= count);
    end();
    begin(2, count);
    for (u32 j = 0; j < count; j++) {
      f32 angle = step * j;
      f32 angleSin = sinf(angle);
      f32 angleCos = cosf(angle);
      mm::Vec3 top(angleSin * height, radius * 0.5f, angleCos * height);
      mm::Vec3 bottom(angleSin * height, radius * -0.5f, angleCos * height);
      add(top, bottom);
    }
    end();
  }
}

void DebDraw::renderCylinderFill(f32 radius, f32 height, u32 division) {
  if (!m_cacheDraw->renderCylinderFill(radius, height, division)) {
    u32 count = 8;
    if (division >= 8) {
      count = division;
    }
    begin(5, count * 2);
    for (u32 i = 0; i < count; i++) {
      f32 angle = (6.2831855f / count) * i;
      f32 nextIndex = 0.0f;
      if (i != count - 1) {
        nextIndex = i + 1;
      }
      f32 nextAngle = (6.2831855f / count) * nextIndex;
      f32 firstSin = sinf(angle);
      f32 firstCos = cosf(angle);
      f32 secondSin = sinf(nextAngle);
      f32 secondCos = cosf(nextAngle);
      mm::Vec3 topFirst(firstSin * height, radius * 0.5f, firstCos * height);
      mm::Vec3 topSecond(secondSin * height, radius * 0.5f, secondCos * height);
      mm::Vec3 bottomFirst(firstSin * height, radius * -0.5f, firstCos * height);
      mm::Vec3 bottomSecond(secondSin * height, radius * -0.5f, secondCos * height);
      add(topFirst, bottomFirst, bottomSecond);
      add(topFirst, bottomSecond, topSecond);
    }
    end();
  }
}

void DebDraw::renderCone(f32 radius, f32 height, u32 division) {
  if (!m_cacheDraw->renderConeFill(radius, height, division)) {
    mm::Vec3 apex(0.0f, radius, 0.0f);
    u32 count = 8;
    if (division >= 8) {
      count = division;
    }
    begin(3, count + 1);
    f32 step = 6.2831855f / count;
    u32 i = 0;
    do {
      i++;
      f32 angle = step * (i % count);
      f32 angleSin = sinf(angle);
      f32 angleCos = cosf(angle);
      mm::Vec3 rim(angleSin * height, 0.0f, angleCos * height);
      add(rim);
    } while (i <= count);
    end();
    begin(2, count);
    for (u32 j = 0; j < count; j++) {
      f32 angle = step * j;
      f32 angleSin = sinf(angle);
      f32 angleCos = cosf(angle);
      mm::Vec3 rim(angleSin * height, 0.0f, angleCos * height);
      add(apex, rim);
    }
    end();
  }
}

void DebDraw::renderCapsule(f32 radius, f32 height, u32 division) {
  if (!m_cacheDraw->renderCapsule(radius, height, division)) {
    u32 count = 8;
    if (division >= 8) {
      count = division;
    }
    mm::Vec3 offset(0.0f, radius * 0.5f, 0.0f);
    mm::Vec3 axis(0.0f, height, 0.0f);
    for (u32 i = 0; i < count; i++) {
      f32 angle = (6.2831855f / count) * i;
      begin(3, 18);
      for (int j = 0; j <= 8; j++) {
        mm::Mat44 rotation;
        rotation.setRotXYZ(mm::Vec3(j * 1.5707964f * 0.125f, angle, 0.0f));
        mm::Vec3 point = mm::unknown019(rotation, axis);
        point.y = fabsf(point.y);
        add(point + offset);
      }
      for (int j = 8; j >= 0; j--) {
        mm::Mat44 rotation;
        rotation.setRotXYZ(mm::Vec3(j * 1.5707964f * 0.125f, angle, 0.0f));
        mm::Vec3 point = mm::unknown019(rotation, axis);
        add(mm::Vec3(point.x, -fabsf(point.y), point.z) - offset);
      }
      end();
    }
  }
}

void DebDraw::renderOval(f32 width, f32 height) {
  if (!m_cacheDraw->renderOval(width, height)) {
    mm::Vec3 top(0.0f, width * 0.5f + height, 0.0f);
    mm::Vec3 bottom(0.0f, width * -0.5f - height, 0.0f);
    for (int i = 0; i < 2; i++) {
      begin(3, 4);
      f32 angle = mm::unknown003(i * 3.1415927f + 1.5707964f);
      mm::Vec3 upper(sinf(angle), width * 0.5f, cosf(angle));
      upper.x *= height;
      upper.z *= height;
      mm::Vec3 lower(upper.x, width * -0.5f, upper.z);
      add(top);
      add(upper);
      add(lower);
      add(bottom);
      end();
    }
  }
}

// The game (1.0.0: 0x710070a108) calls CacheDraw first, then tests `cmp division, #1; b.lt` and `eor w8, w0, #1; tbz` as two branches. An explicit `division > 0 && !cached`
// (the call kept in a local before it) is folded by clang into cmp/cset/and/cbz: 104 instructions against the game's 101. With only `if (!call)` around the loop, the
// `division > 0` test is the guard of the rotated loop and the two branches come out as in the game.
void DebDraw::renderRealSphere(f32 radius, int division) {
  if (!m_cacheDraw->renderRealSphere(radius, division)) {
    for (int i = 0; i < division; i++) {
      mm::Mat44 rotation;
      rotation.setRotY(i * 3.1415927f / division);
      begin(3, division + 1);
      for (int j = 0; j <= division; j++) {
        f32 angle = j * 6.2831855f / division;
        add(mm::unknown019(rotation, mm::Vec3(sinf(angle) * radius, cosf(angle) * radius, 0.0f)));
      }
      end();
    }
  }
}

// Wire frame of a camera (1.0.0: 0x710070c494, 771 instructions, every point is a Vec3 local whose address goes to the virtual add(const Vec3 &, const Vec3 &) calls, so the
// points are loaded again for each later use while the arguments of a point's first use are folded into constants). The body, the lens box, the lens profile and the hood are four
// groups of points; z = -0.0f stores 0x80000000 (orr w20, wzr, #0x80000000 at 0x710070c4f0).
// Written out (ruling 8): the game folds the first use of each point into constants (0x710070c718-0x710070c75c keep the constants of points 1 to 3 in registers
// before they are stored) while later uses reload the stack object, which a loop over an array cannot give (the first call lets the whole array escape).
// Helper forms measured (P4, file-local functions taking the points by const reference and the DebDraw): (a) one helper per group shape (the four verticals `add(p, p + o)`, the
// ring `add(p, q)`, the ring of sums `add(p + o, q + o)`, the five-edge lens profile with and without the offset), all inlined: 782 instructions against 771, because the inlined
// callee's allocas for the `p + o` temporaries land before the caller's point locals, so the two temporary slots sit at x29-112/-128 where the game has them after the four body points
// (x29-176/-192) and every later stack offset and `stur`/`str` form moves; (b) one helper holding the verticals and both rings of the lens box and the hood (12 calls): not
// inlined, 516 instructions in the function and a call at each use. The gate's report of the repeated `add(V + V, V + V)` blocks is therefore kept.
void DebDraw::renderCamera() {
  mm::Vec3 body0(0.1f, 0.1f, -0.0f);
  mm::Vec3 body1(0.1f, -0.1f, -0.0f);
  mm::Vec3 body2(-0.1f, -0.1f, -0.0f);
  mm::Vec3 body3(-0.1f, 0.1f, -0.0f);
  begin(2, 0x30);
  mm::Vec3 bodyDepth(0.0f, 0.0f, 0.2f);
  add(body0, body0 + bodyDepth);
  add(body1, body1 + bodyDepth);
  add(body2, body2 + bodyDepth);
  add(body3, body3 + bodyDepth);
  add(body0 + bodyDepth, body1 + bodyDepth);
  add(body1 + bodyDepth, body2 + bodyDepth);
  add(body2 + bodyDepth, body3 + bodyDepth);
  add(body3 + bodyDepth, body0 + bodyDepth);
  mm::Vec3 box0(0.15f, 0.4f, 0.2f);
  mm::Vec3 box1(0.15f, -0.2f, 0.2f);
  mm::Vec3 box2(-0.15f, -0.2f, 0.2f);
  mm::Vec3 box3(-0.15f, 0.4f, 0.2f);
  mm::Vec3 boxDepth(0.0f, 0.0f, 0.7f);
  add(box0, box0 + boxDepth);
  add(box1, box1 + boxDepth);
  add(box2, box2 + boxDepth);
  add(box3, box3 + boxDepth);
  add(box0, box1);
  add(box1, box2);
  add(box2, box3);
  add(box3, box0);
  add(box0 + boxDepth, box1 + boxDepth);
  add(box1 + boxDepth, box2 + boxDepth);
  add(box2 + boxDepth, box3 + boxDepth);
  add(box3 + boxDepth, box0 + boxDepth);
  mm::Vec3 lens0(0.15f, 0.4f, 0.5f);
  mm::Vec3 lens1(0.15f, 0.6f, 0.7f);
  mm::Vec3 lens2(0.15f, 0.6f, 1.0f);
  mm::Vec3 lens3(0.15f, 0.5f, 1.1f);
  mm::Vec3 lens4(0.15f, 0.2f, 1.1f);
  mm::Vec3 lens5(0.15f, 0.1f, 0.9f);
  mm::Vec3 lensWidth(-0.3f, 0.0f, 0.0f);
  add(lens0, lens1);
  add(lens1, lens2);
  add(lens2, lens3);
  add(lens3, lens4);
  add(lens4, lens5);
  add(lens0 + lensWidth, lens1 + lensWidth);
  add(lens1 + lensWidth, lens2 + lensWidth);
  add(lens2 + lensWidth, lens3 + lensWidth);
  add(lens3 + lensWidth, lens4 + lensWidth);
  add(lens4 + lensWidth, lens5 + lensWidth);
  add(lens0, lens0 + lensWidth);
  add(lens1, lens1 + lensWidth);
  add(lens2, lens2 + lensWidth);
  add(lens3, lens3 + lensWidth);
  add(lens4, lens4 + lensWidth);
  add(lens5, lens5 + lensWidth);
  mm::Vec3 hood0(0.125f, 0.125f, -0.0f);
  mm::Vec3 hood1(0.125f, -0.125f, -0.0f);
  mm::Vec3 hood2(-0.125f, -0.125f, -0.0f);
  mm::Vec3 hood3(-0.125f, 0.125f, -0.0f);
  mm::Vec3 hoodOffset0(0.1f, 0.01f, -0.1f);
  mm::Vec3 hoodOffset1(0.1f, -0.01f, -0.1f);
  mm::Vec3 hoodOffset2(-0.1f, -0.01f, -0.1f);
  mm::Vec3 hoodOffset3(-0.1f, 0.01f, -0.1f);
  add(hood0, hood0 + hoodOffset0);
  add(hood1, hood1 + hoodOffset1);
  add(hood2, hood2 + hoodOffset2);
  add(hood3, hood3 + hoodOffset3);
  add(hood0, hood1);
  add(hood1, hood2);
  add(hood2, hood3);
  add(hood3, hood0);
  add(hood0 + hoodOffset0, hood1 + hoodOffset1);
  add(hood1 + hoodOffset1, hood2 + hoodOffset2);
  add(hood2 + hoodOffset2, hood3 + hoodOffset3);
  add(hood3 + hoodOffset3, hood0 + hoodOffset0);
  end();
}

template class fixed_size_alloc<DebDraw::PRM_DATA>;
template class reslist<DebDraw::PRM_DATA *>;

} // namespace ml
