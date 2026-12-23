#pragma once
#include <stddef.h>

#include "ml/dev_graph_cb.h"
#include "ml/fixed_size_alloc.h"
#include "ml/reslist.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_obb.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace mm {
class Cube;
class Cylinder;
class PrimBase;
class Sphere;
struct Col3;
struct Line2;
} // namespace mm

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {

class CriticalSectionNC;
class DebDraw;

class CacheDraw {
public:
  // Inferred role: base of the recorded draw commands, replayed by flush; original name unknown.
  struct unknown001 {
    unknown001(u8 type, u16 size, u8 mode) {
      unknown08 = type;
      unknown0a = size;
      unknown09 = mode;
    }
    virtual void flush(DebDraw *draw) = 0;
    u8 unknown08;  // Inferred role: command type; original member name unknown.
    u8 unknown09;  // Inferred role: projection replayed before the command, 1 orthographic and 2 perspective; original member name unknown.
    u16 unknown0a; // Inferred role: command size; original member name unknown.
  };

  struct DMAT : unknown001 {
    DMAT(const mm::Mat44 &matrix) : unknown001(2, sizeof(DMAT), 2), unknown10(matrix) {}
    void flush(DebDraw *draw) override;
    u32 unknown0c;       // Inferred role: padding before the aligned matrix; original member name unknown.
    mm::Mat44 unknown10; // Inferred role: matrix; original member name unknown.
  };

  struct DCLEAR : unknown001 {
    DCLEAR() : unknown001(1, sizeof(DCLEAR), 0) {}
    void flush(DebDraw *draw) override;
  };

  struct DEND : unknown001 {
    DEND() : unknown001(0x33, sizeof(DEND), 0) {}
    void flush(DebDraw *draw) override;
  };

  struct DORTHO : unknown001 {
    DORTHO() : unknown001(4, sizeof(DORTHO), 0) {}
    void flush(DebDraw *draw) override;
  };

  struct DBEGIN : unknown001 {
    DBEGIN(u32 primitive, u32 count) : unknown001(0x32, sizeof(DBEGIN), 0), unknown0c(primitive), unknown10(count) {}
    void flush(DebDraw *draw) override;
    u32 unknown0c; // Inferred role: primitive; original member name unknown.
    u32 unknown10; // Inferred role: count; original member name unknown.
  };

  // DADDV3_1, DRPNT and the records below keep 12-byte vectors (Vec3NA) at 0xc, 0x18 and 0x24: the render*/add* constructors
  // write each vector as stp w,w + str w and the sizes they store (0x18, 0x20, 0x28, 0x30) only fit that stride (decision 45).
  struct DADDV3_1 : unknown001 {
    DADDV3_1(const mm::Vec3 &position) : unknown001(0x34, sizeof(DADDV3_1), 0), unknown0c(position) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: position; original member name unknown.
  };

  struct DADDV3_2 : unknown001 {
    DADDV3_2(const mm::Vec3 &first, const mm::Vec3 &second) : unknown001(0x35, sizeof(DADDV3_2), 0), unknown0c(first), unknown18(second) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: first position; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: second position; original member name unknown.
  };

  struct DADDV3_3 : unknown001 {
    DADDV3_3(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) : unknown001(0x36, sizeof(DADDV3_3), 0), unknown0c(first), unknown18(second), unknown24(third) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: first position; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: second position; original member name unknown.
    mm::Vec3NA unknown24; // Inferred role: third position; original member name unknown.
  };

  struct DRPNT : unknown001 {
    DRPNT(const mm::Vec3 &position) : unknown001(0x2e, sizeof(DRPNT), 1), unknown0c(position) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: position; original member name unknown.
  };

  struct DRPNT2D : unknown001 {
    DRPNT2D(const mm::Vec3 &position, f32 size) : unknown001(0x2f, sizeof(DRPNT2D), 1), unknown0c(position), unknown18(size) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: position; original member name unknown.
    f32 unknown18;        // Inferred role: point size, converted to the line width; original member name unknown.
  };

  struct DRLINE : unknown001 {
    DRLINE(const mm::Vec3 &start, const mm::Vec3 &end) : unknown001(0x2c, sizeof(DRLINE), 2), unknown0c(start), unknown18(end) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: start; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: end; original member name unknown.
  };

  struct DRTRI : unknown001 {
    DRTRI(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) : unknown001(0xc, sizeof(DRTRI), 2), unknown0c(first), unknown18(second), unknown24(third) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: first corner; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: second corner; original member name unknown.
    mm::Vec3NA unknown24; // Inferred role: third corner; original member name unknown.
  };

  struct DRTRI_FILL : unknown001 {
    DRTRI_FILL(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) : unknown001(0xd, sizeof(DRTRI_FILL), 2), unknown0c(first), unknown18(second), unknown24(third) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: first corner; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: second corner; original member name unknown.
    mm::Vec3NA unknown24; // Inferred role: third corner; original member name unknown.
  };

  struct DRCUBE : unknown001 {
    DRCUBE(const mm::Vec3 &min, const mm::Vec3 &max) : unknown001(0xf, sizeof(DRCUBE), 2), unknown0c(min), unknown18(max) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: minimum corner; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: maximum corner; original member name unknown.
  };

  struct DRCUBE_FILL : unknown001 {
    DRCUBE_FILL(const mm::Vec3 &min, const mm::Vec3 &max) : unknown001(0x10, sizeof(DRCUBE_FILL), 2), unknown0c(min), unknown18(max) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: minimum corner; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: maximum corner; original member name unknown.
  };

  struct DRCIRCLE : unknown001 {
    DRCIRCLE(const mm::Vec3 &center, f32 radius, u32 division) : unknown001(0x11, sizeof(DRCIRCLE), 2), unknown0c(center), unknown18(radius), unknown1c(division) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    s32 unknown1c;        // Inferred role: division; original member name unknown.
  };

  struct DRCIRCLE2D : unknown001 {
    DRCIRCLE2D(const mm::Vec3 &center, f32 radius, u32 division) : unknown001(0x12, sizeof(DRCIRCLE2D), 1), unknown0c(center), unknown18(radius), unknown1c(division) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    s32 unknown1c;        // Inferred role: division; original member name unknown.
  };

  struct DRCIRCLE_FILL : unknown001 {
    DRCIRCLE_FILL(const mm::Vec3 &center, f32 radius, u32 division) : unknown001(0x13, sizeof(DRCIRCLE_FILL), 2), unknown0c(center), unknown18(radius), unknown1c(division) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    s32 unknown1c;        // Inferred role: division; original member name unknown.
  };

  struct DRCIRCLE2D_FILL : unknown001 {
    DRCIRCLE2D_FILL(const mm::Vec3 &center, f32 radius, u32 division) : unknown001(0x14, sizeof(DRCIRCLE2D_FILL), 1), unknown0c(center), unknown18(radius), unknown1c(division) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    s32 unknown1c;        // Inferred role: division; original member name unknown.
  };

  struct DRFAN : unknown001 {
    DRFAN(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle) : unknown001(0x16, sizeof(DRFAN), 2), unknown0c(center), unknown18(radius), unknown1c(direction), unknown20(angle) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    f32 unknown1c;        // Inferred role: direction; original member name unknown.
    f32 unknown20;        // Inferred role: angle; original member name unknown.
  };

  struct DRFAN_FILL : unknown001 {
    DRFAN_FILL(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle) : unknown001(0x17, sizeof(DRFAN_FILL), 2), unknown0c(center), unknown18(radius), unknown1c(direction), unknown20(angle) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    f32 unknown1c;        // Inferred role: direction; original member name unknown.
    f32 unknown20;        // Inferred role: angle; original member name unknown.
  };

  struct DRARROW : unknown001 {
    DRARROW(const mm::Vec3 &start, const mm::Vec3 &end) : unknown001(0x19, sizeof(DRARROW), 2), unknown0c(start), unknown18(end) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: start; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: end; original member name unknown.
  };

  struct DRARROW_CUBE : unknown001 {
    DRARROW_CUBE(const mm::Vec3 &start, const mm::Vec3 &end) : unknown001(0x1a, sizeof(DRARROW_CUBE), 2), unknown0c(start), unknown18(end) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: start; original member name unknown.
    mm::Vec3NA unknown18; // Inferred role: end; original member name unknown.
  };

  struct DRSPHERE : unknown001 {
    DRSPHERE(const mm::Vec3 &center, f32 radius, u32 division) : unknown001(0x1c, sizeof(DRSPHERE), 2), unknown0c(center), unknown18(radius), unknown1c(division) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    s32 unknown1c;        // Inferred role: division; original member name unknown.
  };

  struct DRSPHERE_FILL : unknown001 {
    DRSPHERE_FILL(const mm::Vec3 &center, f32 radius, u32 division) : unknown001(0x1b, sizeof(DRSPHERE_FILL), 2), unknown0c(center), unknown18(radius), unknown1c(division) {}
    void flush(DebDraw *draw) override;
    mm::Vec3NA unknown0c; // Inferred role: center; original member name unknown.
    f32 unknown18;        // Inferred role: radius; original member name unknown.
    s32 unknown1c;        // Inferred role: division; original member name unknown.
  };

  // The game stores these matrices at 4-byte aligned offsets. The pack removes the 8-byte alignment that the vtable pointer of the base gives the
  // record: DPERS is 0x68 bytes in the game (setPers adds 0x68 to the buffer, 0x71006ff88c) for members that end at 0x64, so alignas(8) restores
  // it, as for DRCIRCLE_MAT (0x58 for 0x54).
#pragma pack(push, 4)
  struct alignas(8) DPERS : unknown001 {
    // The game copies the matrix element by element (sixteen ldr/str pairs in setPers, 0x71006ff768), like DRPRIM.
    DPERS(const mm::Mat44 &view, f32 fovy, f32 nearClip, f32 farClip, const mm::Vec3 &position) : unknown001(3, sizeof(DPERS), 0) {
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
          unknown0c.rows[i][j] = view.rows[i][j];
        }
      }
      unknown4c = fovy;
      unknown50 = nearClip;
      unknown54 = farClip;
      unknown58 = mm::Vec3NA(position);
    }
    void flush(DebDraw *draw) override;
    mm::Mat44 unknown0c;  // Inferred role: matrix; original member name unknown.
    f32 unknown4c;        // Inferred role: first perspective value; original member name unknown.
    f32 unknown50;        // Inferred role: second perspective value; original member name unknown.
    f32 unknown54;        // Inferred role: third perspective value; original member name unknown.
    mm::Vec3NA unknown58; // Inferred role: position; original member name unknown.
  };

  struct DRPRIM : unknown001 {
    // The game copies the matrix element by element (sixteen ldr/str pairs in renderPrim, 0x71007034a4), not through the Mat44 copy constructor (alignment assert and memcpy); same as DRCIRCLE_MAT.
    DRPRIM(const mm::Mat44 &matrix, u32 type) : unknown001(0x28, sizeof(DRPRIM), 2) {
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
          unknown0c.rows[i][j] = matrix.rows[i][j];
        }
      }
      unknown4c = type;
    }
    void flush(DebDraw *draw) override;
    mm::Mat44 unknown0c; // Inferred role: primitive matrix; original member name unknown.
    u32 unknown4c;       // Inferred role: primitive type, a PrimBase::Type value; original member name unknown.
  };

  struct alignas(8) DRCIRCLE_MAT : unknown001 {
    DRCIRCLE_MAT(const mm::Mat44 &matrix, f32 radius, u32 division) : unknown001(0x15, sizeof(DRCIRCLE_MAT), 2) {
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
          unknown0c.rows[i][j] = matrix.rows[i][j];
        }
      }
      unknown4c = radius;
      unknown50 = division;
    }
    void flush(DebDraw *draw) override;
    mm::Mat44 unknown0c; // Inferred role: matrix; original member name unknown.
    f32 unknown4c;       // Inferred role: radius; original member name unknown.
    s32 unknown50;       // Inferred role: division; original member name unknown.
  };
#pragma pack(pop)

  struct DRAXIS : unknown001 {
    DRAXIS(f32 length) : unknown001(0x18, sizeof(DRAXIS), 2), unknown0c(length) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: length; original member name unknown.
  };

  struct DRCAMERA : unknown001 {
    // Same command type as DRGRID in the game.
    DRCAMERA() : unknown001(0x2a, sizeof(DRCAMERA), 2) {}
    void flush(DebDraw *draw) override;
  };

  struct DROBB : unknown001 {
    DROBB(const mm::Obb &obb) : unknown001(0x29, sizeof(DROBB), 2), unknown10(obb) {}
    void flush(DebDraw *draw) override;
    u32 unknown0c;     // Inferred role: padding before the aligned box; original member name unknown.
    mm::Obb unknown10; // Inferred role: box; original member name unknown.
  };

  struct DRRECT : unknown001 {
    DRRECT(const mm::Rect<int> &rect) : unknown001(10, sizeof(DRRECT), 1), unknown0c(rect) {}
    void flush(DebDraw *draw) override;
    mm::Rect<int> unknown0c; // Inferred role: rectangle; original member name unknown.
  };

  struct DRRECT_FILL : unknown001 {
    DRRECT_FILL(const mm::Rect<int> &rect) : unknown001(0xb, sizeof(DRRECT_FILL), 1), unknown0c(rect) {}
    void flush(DebDraw *draw) override;
    mm::Rect<int> unknown0c; // Inferred role: rectangle; original member name unknown.
  };

  struct DRGRID : unknown001 {
    DRGRID(f32 size, f32 step) : unknown001(0x2a, sizeof(DRGRID), 2), unknown0c(size), unknown10(step) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: first size; original member name unknown.
    f32 unknown10; // Inferred role: second size; original member name unknown.
  };

  struct DROVAL : unknown001 {
    DROVAL(f32 width, f32 height) : unknown001(0x25, sizeof(DROVAL), 2), unknown0c(width), unknown10(height) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: width; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
  };

  struct DRSQUARE : unknown001 {
    DRSQUARE(f32 width, f32 height) : unknown001(0x27, sizeof(DRSQUARE), 2), unknown0c(width), unknown10(height) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: width; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
  };

  struct DRSQUARE_FILL : unknown001 {
    DRSQUARE_FILL(f32 width, f32 height) : unknown001(0x26, sizeof(DRSQUARE_FILL), 2), unknown0c(width), unknown10(height) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: width; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
  };

  struct DRCAPSULE : unknown001 {
    DRCAPSULE(f32 radius, f32 height, u32 division) : unknown001(0x24, sizeof(DRCAPSULE), 2), unknown0c(radius), unknown10(height), unknown14(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
    u32 unknown14; // Inferred role: division; original member name unknown.
  };

  struct DRCAPSULE_FILL : unknown001 {
    DRCAPSULE_FILL(f32 radius, f32 height, u32 division) : unknown001(0x23, sizeof(DRCAPSULE_FILL), 2), unknown0c(radius), unknown10(height), unknown14(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
    u32 unknown14; // Inferred role: division; original member name unknown.
  };

  struct DRCONE : unknown001 {
    DRCONE(f32 radius, f32 height, u32 division) : unknown001(0x20, sizeof(DRCONE), 2), unknown0c(radius), unknown10(height), unknown14(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
    u32 unknown14; // Inferred role: division; original member name unknown.
  };

  struct DRCONE_FILL : unknown001 {
    DRCONE_FILL(f32 radius, f32 height, u32 division) : unknown001(0x1f, sizeof(DRCONE_FILL), 2), unknown0c(radius), unknown10(height), unknown14(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
    u32 unknown14; // Inferred role: division; original member name unknown.
  };

  struct DRCYLINDER : unknown001 {
    DRCYLINDER(f32 radius, f32 height, u32 division) : unknown001(0x22, sizeof(DRCYLINDER), 2), unknown0c(radius), unknown10(height), unknown14(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
    u32 unknown14; // Inferred role: division; original member name unknown.
  };

  struct DRCYLINDER_FILL : unknown001 {
    DRCYLINDER_FILL(f32 radius, f32 height, u32 division) : unknown001(0x21, sizeof(DRCYLINDER_FILL), 2), unknown0c(radius), unknown10(height), unknown14(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    f32 unknown10; // Inferred role: height; original member name unknown.
    u32 unknown14; // Inferred role: division; original member name unknown.
  };

  struct DRSPHERE_REAL : unknown001 {
    DRSPHERE_REAL(f32 radius, u32 division) : unknown001(0x1e, sizeof(DRSPHERE_REAL), 2), unknown0c(radius), unknown10(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    s32 unknown10; // Inferred role: division; original member name unknown.
  };

  struct DRSPHERE_REAL_FILL : unknown001 {
    DRSPHERE_REAL_FILL(f32 radius, u32 division) : unknown001(0x1d, sizeof(DRSPHERE_REAL_FILL), 2), unknown0c(radius), unknown10(division) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: radius; original member name unknown.
    s32 unknown10; // Inferred role: division; original member name unknown.
  };

  struct DTEX : unknown001 {
    // Same command type as the color command in the game.
    DTEX(grlib::CGLibTextureBuffer *texture) : unknown001(5, sizeof(DTEX), 0), unknown10(texture) {}
    void flush(DebDraw *draw) override;
    u32 unknown0c;                        // Inferred role: padding before the aligned pointer; original member name unknown.
    grlib::CGLibTextureBuffer *unknown10; // Inferred role: texture; original member name unknown.
  };

  struct DCOL : unknown001 {
    // Same command type as DTEX in the game.
    DCOL(const mm::Col4 &color) : unknown001(5, sizeof(DCOL), 0), unknown0c(color) {}
    void flush(DebDraw *draw) override;
    mm::Col4 unknown0c; // Inferred role: color; original member name unknown.
  };

  struct DDOUBLESIDE : unknown001 {
    DDOUBLESIDE(const bool &isEnable) : unknown001(6, sizeof(DDOUBLESIDE), 0), unknown0c(isEnable) {}
    void flush(DebDraw *draw) override;
    bool unknown0c; // Inferred role: enable; original member name unknown.
  };

  struct DZCOMP : unknown001 {
    DZCOMP(const bool &isEnable) : unknown001(7, sizeof(DZCOMP), 0), unknown0c(isEnable) {}
    void flush(DebDraw *draw) override;
    bool unknown0c; // Inferred role: enable; original member name unknown.
  };

  struct DZWRITE : unknown001 {
    DZWRITE(const bool &isEnable) : unknown001(8, sizeof(DZWRITE), 0), unknown0c(isEnable) {}
    void flush(DebDraw *draw) override;
    bool unknown0c; // Inferred role: enable; original member name unknown.
  };

  struct DALPHA : unknown001 {
    DALPHA(f32 alpha) : unknown001(9, sizeof(DALPHA), 0), unknown0c(alpha) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: alpha; original member name unknown.
  };

  struct DLINE_WIDTH : unknown001 {
    DLINE_WIDTH(u32 width) : unknown001(0x30, sizeof(DLINE_WIDTH), 0), unknown0c(width) {}
    void flush(DebDraw *draw) override;
    u32 unknown0c; // Inferred role: width; original member name unknown.
  };

  struct DALPHA_BLEND : unknown001 {
    DALPHA_BLEND(bool isEnable) : unknown001(0x31, sizeof(DALPHA_BLEND), 0), unknown0c(isEnable) {}
    void flush(DebDraw *draw) override;
    bool unknown0c; // Inferred role: enable; original member name unknown.
  };

  struct DRTRI2D_FILL : unknown001 {
    DRTRI2D_FILL(const mm::Pnt<int> &first, const mm::Pnt<int> &second, const mm::Pnt<int> &third) : unknown001(0xe, sizeof(DRTRI2D_FILL), 1), unknown0c(first), unknown14(second), unknown1c(third) {}
    void flush(DebDraw *draw) override;
    mm::Pnt<int> unknown0c; // Inferred role: first corner; original member name unknown.
    mm::Pnt<int> unknown14; // Inferred role: second corner; original member name unknown.
    mm::Pnt<int> unknown1c; // Inferred role: third corner; original member name unknown.
  };

  struct DRLINE_PNT : unknown001 {
    DRLINE_PNT(const mm::Pnt<int> &start, const mm::Pnt<int> &end) : unknown001(0x2d, sizeof(DRLINE_PNT), 1), unknown0c(start), unknown14(end) {}
    void flush(DebDraw *draw) override;
    mm::Pnt<int> unknown0c; // Inferred role: start; original member name unknown.
    mm::Pnt<int> unknown14; // Inferred role: end; original member name unknown.
  };

  struct DFONT32 : unknown001 {
    DFONT32(s16 x, s16 y, const char *text) : unknown001(0x38, sizeof(DFONT32), 0), unknown30(x), unknown32(y) { unknown0c = text; }
    void flush(DebDraw *draw) override;
    mm::mtl::FixStr<32> unknown0c; // Inferred role: text; original member name unknown.
    s16 unknown30;                 // Inferred role: x; original member name unknown.
    s16 unknown32;                 // Inferred role: y; original member name unknown.
  };

  struct DFONT64 : unknown001 {
    DFONT64(s16 x, s16 y, const char *text) : unknown001(0x39, sizeof(DFONT64), 0), unknown50(x), unknown52(y) { unknown0c = text; }
    void flush(DebDraw *draw) override;
    mm::mtl::FixStr<64> unknown0c; // Inferred role: text; original member name unknown.
    s16 unknown50;                 // Inferred role: x; original member name unknown.
    s16 unknown52;                 // Inferred role: y; original member name unknown.
  };

  struct DFONT128 : unknown001 {
    DFONT128(s16 x, s16 y, const char *text) : unknown001(0x3a, sizeof(DFONT128), 0), unknown90(x), unknown92(y) { unknown0c = text; }
    void flush(DebDraw *draw) override;
    mm::mtl::FixStr<128> unknown0c; // Inferred role: text; original member name unknown.
    s16 unknown90;                  // Inferred role: x; original member name unknown.
    s16 unknown92;                  // Inferred role: y; original member name unknown.
  };

  struct DFONT256 : unknown001 {
    DFONT256(s16 x, s16 y, const char *text) : unknown001(0x3b, sizeof(DFONT256), 0), unknown110(x), unknown112(y) { unknown0c = text; }
    void flush(DebDraw *draw) override;
    mm::mtl::FixStr<256> unknown0c; // Inferred role: text; original member name unknown.
    s16 unknown110;                 // Inferred role: x; original member name unknown.
    s16 unknown112;                 // Inferred role: y; original member name unknown.
  };

  struct DFONT_COL : unknown001 {
    DFONT_COL(const mm::Col4 &color) : unknown001(0x3c, sizeof(DFONT_COL), 0), unknown0c(color) {}
    void flush(DebDraw *draw) override;
    mm::Col4 unknown0c; // Inferred role: font color; original member name unknown.
  };

  struct DFONT_BACKCOL : unknown001 {
    DFONT_BACKCOL(const mm::Col4 &color) : unknown001(0x3d, sizeof(DFONT_BACKCOL), 0), unknown0c(color) {}
    void flush(DebDraw *draw) override;
    mm::Col4 unknown0c; // Inferred role: font back color; original member name unknown.
  };

  struct DFONT_SHADOW : unknown001 {
    DFONT_SHADOW(bool isEnable) : unknown001(0x3e, sizeof(DFONT_SHADOW), 0), unknown0c(isEnable) {}
    void flush(DebDraw *draw) override;
    bool unknown0c; // Inferred role: shadow enable; original member name unknown.
  };

  struct DFONT_FLUSH : unknown001 {
    DFONT_FLUSH(bool isEnable) : unknown001(0x3f, sizeof(DFONT_FLUSH), 0), unknown0c(isEnable) {}
    void flush(DebDraw *draw) override;
    bool unknown0c; // Inferred role: flush enable; original member name unknown.
  };

  struct DFONT_SCALE : unknown001 {
    DFONT_SCALE(f32 x, f32 y) : unknown001(0x40, sizeof(DFONT_SCALE), 0), unknown0c(x), unknown10(y) {}
    void flush(DebDraw *draw) override;
    f32 unknown0c; // Inferred role: scale x; original member name unknown.
    f32 unknown10; // Inferred role: scale y; original member name unknown.
  };

  // Inferred role: range of recorded commands of one priority; original name unknown.
  struct unknown002 {
    u8 *unknown00; // Inferred role: begin; original member name unknown.
    u8 *unknown08; // Inferred role: end; original member name unknown.
    int unknown10; // Inferred role: priority; original member name unknown.
  };

  // Inferred role: command buffer of one frame parity; original name unknown.
  struct unknown003 {
    u8 *unknown00;               // Inferred role: memory; original member name unknown.
    u8 *unknown08;               // Inferred role: write position; original member name unknown.
    size_t unknown10;            // Inferred role: size; original member name unknown.
    unknown002 unknown18[0x200]; // Inferred role: recorded ranges; original member name unknown.
    u32 unknown3018;             // Inferred role: current range index; original member name unknown.
  };

  CacheDraw(mtl::ALLOC_HANDLE handle, size_t size);
  virtual ~CacheDraw();
  void clearSystem(bool isOdd);
  void setSuspendSwap(bool isSuspend);
  void swap();
  unknown003 *getBuf(bool isOdd);
  void setForceRenderQueue(bool isForce);
  void reset_prim(u32 wid);
  bool calcCurrentBuf(size_t size);
  bool clear();
  void flush(int priority, const mm::Mat44 &projection, const mm::Mat44 &view);
  bool setMatrix(const mm::Mat44 &matrix);
  bool setPers(const mm::Mat44 &view, f32 fovy, f32 nearClip, f32 farClip, const mm::Vec3 *position);
  bool setCol(const mm::Col4 &color);
  bool setZComp(bool isEnable);
  bool setZWrite(bool isEnable);
  bool renderRect(const mm::Rect<int> &rect);
  bool renderRectFill(const mm::Rect<int> &rect);
  bool renderTriangleFill(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third);
  bool renderTriangle2DFill(const mm::Pnt<int> &first, const mm::Pnt<int> &second, const mm::Pnt<int> &third);
  bool renderCircle2D(const mm::Vec3 &center, f32 radius, u32 division);
  bool renderCircle2DFill(const mm::Vec3 &center, f32 radius, u32 division);
  bool renderCircle(const mm::Mat44 &matrix, f32 radius, u32 division);
  bool renderCircle(const mm::Vec3 &center, f32 radius, u32 division);
  bool renderCircleFill(const mm::Vec3 &center, f32 radius, u32 division);
  bool renderFanFill(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle);
  bool renderFan(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle);
  bool renderAxis(f32 length);
  bool renderArrow(const mm::Vec3 &start, const mm::Vec3 &end);
  bool renderCubeArrow(const mm::Vec3 &start, const mm::Vec3 &end);
  bool renderCubeFill(const mm::Vec3 &min, const mm::Vec3 &max);
  bool renderCube(const mm::Vec3 &min, const mm::Vec3 &max);
  bool renderPrim(const mm::Mat44 &matrix, u32 type);
  bool renderSphereFill(const mm::Vec3 &center, f32 radius, u32 division);
  bool renderSphere(const mm::Vec3 &center, f32 radius, u32 division);
  bool renderRealSphereFill(f32 radius, u32 division);
  bool renderRealSphere(f32 radius, u32 division);
  bool renderConeFill(f32 radius, f32 height, u32 division);
  bool renderCone(f32 radius, f32 height, u32 division);
  bool renderCylinderFill(f32 radius, f32 height, u32 division);
  bool renderCylinder(f32 radius, f32 height, u32 division);
  bool renderCapsuleFill(f32 radius, f32 height, u32 division);
  bool renderCapsule(f32 radius, f32 height, u32 division);
  bool renderOval(f32 width, f32 height);
  bool renderSquareFill(f32 width, f32 height);
  bool renderSquare(f32 width, f32 height);
  bool renderOBB(const mm::Obb &obb);
  bool renderGrid(f32 size, f32 step);
  bool renderCamera();
  bool setOrtho();
  bool setDoubleSide(bool isEnable);
  bool renderPoint(const mm::Vec3 &position);
  bool renderTriangle(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third);
  bool renderLine(const mm::Vec3 &start, const mm::Vec3 &end);
  bool renderLine(const mm::Pnt<int> &start, const mm::Pnt<int> &end);
  bool renderPoint2D(const mm::Vec3 &position, f32 size);
  bool fontColor(const mm::Col4 &color);
  bool fontBack(const mm::Col4 &color);
  bool fontFlush(bool isEnable);
  bool setAlpha(f32 alpha);
  bool setAlphaBlend(bool isEnable);
  bool setLineWidth(u32 width);
  bool setTex(grlib::CGLibTextureBuffer *texture);
  bool fontScale(f32 x, f32 y);
  bool font(s16 x, s16 y, const char *text);
  bool fontShadow(bool isEnable);
  bool begin(u32 primitive, u32 count);
  bool end();
  bool add(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third);
  bool add(const mm::Vec3 &first, const mm::Vec3 &second);
  bool add(const mm::Vec3 &position);

  unknown003 unknown08[2];          // Inferred role: command buffers, indexed by frame parity; original member name unknown.
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE; // Inferred role: memory handle; original member name unknown.
  int m_currentPrio;
  u32 m_cacheDrawWID;
  f32 unknown6054; // Inferred role: font scale x; original member name unknown.
  f32 unknown6058; // Inferred role: font scale y; original member name unknown.
  u8 _605c[0x6060 - 0x605c];
  CriticalSectionNC *m_criticalSectionNC; // Inferred role: recording lock; original member name unknown.
  bool m_forceRenderQueue;
  int m_suspendSwap;
  bool unknown6070; // Inferred role: z write; original member name unknown.
};

static_assert(offsetof(CacheDraw::unknown001, unknown09) == 0x9, "");
static_assert(offsetof(CacheDraw::unknown001, unknown0a) == 0xa, "");
static_assert(sizeof(CacheDraw::DCLEAR) == 0x10, "");
static_assert(sizeof(CacheDraw::DMAT) == 0x50, "");
static_assert(sizeof(CacheDraw::DBEGIN) == 0x18, "");
static_assert(sizeof(CacheDraw::DTEX) == 0x18, "");
static_assert(sizeof(CacheDraw::DRRECT) == 0x20, "");
static_assert(sizeof(CacheDraw::DRTRI2D_FILL) == 0x28, "");
static_assert(sizeof(CacheDraw::DRCIRCLE_MAT) == 0x58, "");
static_assert(sizeof(CacheDraw::DRCAPSULE) == 0x18, "");
static_assert(sizeof(CacheDraw::DADDV3_1) == 0x18, "");
static_assert(sizeof(CacheDraw::DADDV3_2) == 0x28, "");
static_assert(sizeof(CacheDraw::DADDV3_3) == 0x30, "");
static_assert(sizeof(CacheDraw::DRPNT) == 0x18, "");
static_assert(sizeof(CacheDraw::DRPNT2D) == 0x20, "");
static_assert(sizeof(CacheDraw::DRLINE) == 0x28, "");
static_assert(sizeof(CacheDraw::DRTRI) == 0x30, "");
static_assert(sizeof(CacheDraw::DRTRI_FILL) == 0x30, "");
static_assert(sizeof(CacheDraw::DRCUBE) == 0x28, "");
static_assert(sizeof(CacheDraw::DRCUBE_FILL) == 0x28, "");
static_assert(sizeof(CacheDraw::DRCIRCLE) == 0x20, "");
static_assert(sizeof(CacheDraw::DRCIRCLE2D) == 0x20, "");
static_assert(sizeof(CacheDraw::DRCIRCLE_FILL) == 0x20, "");
static_assert(sizeof(CacheDraw::DRCIRCLE2D_FILL) == 0x20, "");
static_assert(sizeof(CacheDraw::DRFAN) == 0x28, "");
static_assert(sizeof(CacheDraw::DRFAN_FILL) == 0x28, "");
static_assert(sizeof(CacheDraw::DRARROW) == 0x28, "");
static_assert(sizeof(CacheDraw::DRARROW_CUBE) == 0x28, "");
static_assert(sizeof(CacheDraw::DRSPHERE) == 0x20, "");
static_assert(sizeof(CacheDraw::DRSPHERE_FILL) == 0x20, "");
static_assert(sizeof(CacheDraw::DPERS) == 0x68, "");
static_assert(offsetof(CacheDraw::DADDV3_3, unknown24) == 0x24, "");
static_assert(offsetof(CacheDraw::DRTRI, unknown24) == 0x24, "");
static_assert(offsetof(CacheDraw::DRPNT2D, unknown18) == 0x18, "");
static_assert(offsetof(CacheDraw::DRCIRCLE, unknown1c) == 0x1c, "");
static_assert(offsetof(CacheDraw::DRFAN, unknown20) == 0x20, "");
static_assert(sizeof(CacheDraw::DROBB) == 0x60, "");
static_assert(sizeof(CacheDraw::DRLINE_PNT) == 0x20, "");
static_assert(sizeof(CacheDraw::DFONT32) == 0x38, "");
static_assert(sizeof(CacheDraw::DFONT64) == 0x58, "");
static_assert(sizeof(CacheDraw::DFONT128) == 0x98, "");
static_assert(sizeof(CacheDraw::DFONT256) == 0x118, "");
static_assert(sizeof(CacheDraw::DFONT_COL) == 0x20, "");
static_assert(offsetof(CacheDraw::DCOL, unknown0c) == 0xc, "");
static_assert(offsetof(CacheDraw::DBEGIN, unknown10) == 0x10, "");
static_assert(offsetof(CacheDraw::DPERS, unknown4c) == 0x4c, "");
static_assert(offsetof(CacheDraw::DPERS, unknown58) == 0x58, "");
static_assert(offsetof(CacheDraw::DMAT, unknown10) == 0x10, "");
static_assert(offsetof(CacheDraw::DROBB, unknown10) == 0x10, "");
static_assert(offsetof(CacheDraw::DRCIRCLE_MAT, unknown4c) == 0x4c, "");
static_assert(offsetof(CacheDraw::DRCIRCLE_MAT, unknown50) == 0x50, "");
static_assert(offsetof(CacheDraw::DRSPHERE_REAL, unknown10) == 0x10, "");
static_assert(offsetof(CacheDraw::DRCAPSULE, unknown14) == 0x14, "");
static_assert(offsetof(CacheDraw::DTEX, unknown10) == 0x10, "");
static_assert(offsetof(CacheDraw::DALPHA, unknown0c) == 0x0c, "");
static_assert(offsetof(CacheDraw::DFONT32, unknown30) == 0x30, "");
static_assert(offsetof(CacheDraw::DFONT64, unknown50) == 0x50, "");
static_assert(offsetof(CacheDraw::DFONT128, unknown90) == 0x90, "");
static_assert(offsetof(CacheDraw::DFONT256, unknown110) == 0x110, "");
static_assert(offsetof(CacheDraw::DFONT_SCALE, unknown10) == 0x10, "");
static_assert(offsetof(CacheDraw, unknown6054) == 0x6054, "");
static_assert(offsetof(CacheDraw, unknown6070) == 0x6070, "");
static_assert(sizeof(CacheDraw::unknown002) == 0x18, "");
static_assert(offsetof(CacheDraw::unknown003, unknown3018) == 0x3018, "");
static_assert(sizeof(CacheDraw::unknown003) == 0x3020, "");
static_assert(offsetof(CacheDraw, m_ALLOC_HANDLE) == 0x6048, "");
static_assert(offsetof(CacheDraw, m_criticalSectionNC) == 0x6060, "");
static_assert(offsetof(CacheDraw, m_forceRenderQueue) == 0x6068, "");
static_assert(offsetof(CacheDraw, m_suspendSwap) == 0x606c, "");
static_assert(sizeof(CacheDraw) == 0x6078, "");

class DebDraw : public DevGraphCB {
public:
  // Inferred role: priority draw entry, 0x10 bytes from the pool allocation size; layout unknown.
  struct PRM_DATA {
    u8 _00[0x10];
  };

  DebDraw();
  ~DebDraw() override;
  // The game vtable holds __cxa_pure_virtual in these slots and has no complete-object constructor symbol.
  virtual void fastSetup() = 0;
  virtual void restoreShader() = 0;
  virtual void begin(u32 primitive, u32 count) = 0;
  virtual void end() = 0;
  virtual void add(const mm::Vec3 &first, const mm::Vec3 &second) = 0;
  virtual void add(const mm::Pnt<int> &first, const mm::Pnt<int> &second) = 0;
  virtual void add(int x1, int y1, int x2, int y2) = 0;
  virtual void add(const mm::Vec3 &position) = 0;
  virtual void add(const mm::Pnt<int> &position) = 0;
  virtual void add(f32 x, f32 y, f32 z) = 0;
  virtual void add(int x, int y, int z) = 0;
  virtual void add(int x, int y) = 0;
  virtual void add(const mm::Vec3 &position, const mm::Col4 &color) = 0;
  virtual void add(const mm::Vec3 &position, const mm::Col3 &color) = 0;
  virtual void add(int x, int y, const mm::Col4 &color) = 0;
  virtual void add(int x, int y, const mm::Col3 &color) = 0;
  virtual void add(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Col4 &color) = 0;
  virtual void add(const mm::Rect<int> &rect) = 0;
  virtual void add(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third) = 0;
  virtual void setPerspective(f32 fovy, f32 nearClip, f32 farClip, const mm::Mat44 &view, const mm::Vec3 *position);
  virtual void setOrtho();
  virtual void clear();
  void renderAxis(f32 length);
  void setPerspective(const mm::Mat44 &projection, const mm::Mat44 &view);
  void renderCamera();
  void renderOBB(const mm::Obb &obb);
  void renderRect(const mm::Rect<int> &rect);
  void renderRectFill(const mm::Rect<int> &rect);
  void renderGrid(f32 first, f32 second);
  void renderOval(f32 width, f32 height);
  void renderSquare(f32 width, f32 height);
  void renderSquareFill(f32 width, f32 height);
  void renderCapsule(f32 radius, f32 height, u32 division);
  void renderCapsuleFill(f32 radius, f32 height, u32 division);
  void renderCone(f32 radius, f32 height, u32 division);
  void renderConeFill(f32 radius, f32 height, u32 division);
  void renderCylinder(f32 radius, f32 height, u32 division);
  void renderCylinderFill(f32 radius, f32 height, u32 division);
  void renderCircle(const mm::Mat44 &matrix, f32 radius, int division);
  void renderCircle(const mm::Vec3 &center, f32 radius, int division);
  void renderCircleFill(const mm::Vec3 &center, f32 radius, int division);
  void renderFanFill(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle);
  void renderFan(const mm::Vec3 &center, f32 radius, f32 direction, f32 angle);
  void renderRealSphere(f32 radius, int division);
  void renderArrow(const mm::Vec3 &start, const mm::Vec3 &end);
  void renderCubeArrow(const mm::Vec3 &start, const mm::Vec3 &end);
  void renderArrowAxisX(const mm::Vec3 &position, int size, const mm::Col4 *color, bool isCube);
  void renderArrowAxisY(const mm::Vec3 &position, int size, const mm::Col4 *color, bool isCube);
  void renderArrowAxisZ(const mm::Vec3 &position, int size, const mm::Col4 *color, bool isCube);
  void renderArrowAxisX(const mm::Mat44 &matrix, int size, const mm::Col4 *color, bool isCube);
  void renderArrowAxisY(const mm::Mat44 &matrix, int size, const mm::Col4 *color, bool isCube);
  void renderArrowAxisZ(const mm::Mat44 &matrix, int size, const mm::Col4 *color, bool isCube);
  void renderArrowAxis(const mm::Vec3 &position, int size, bool isCube);
  void renderArrowAxis(const mm::Mat44 &matrix, int size, bool isCube);
  void renderRealSphereFill(f32 radius, int division);
  void renderCube(const mm::Vec3 &min, const mm::Vec3 &max);
  void renderCubeFill(const mm::Vec3 &min, const mm::Vec3 &max);
  void setMatrix(const mm::Mat44 &matrix);
  bool getScreenPos(mm::Vec3 &result, const mm::Vec3 &position);
  void setZComp(bool isEnable);
  void setZWrite(bool isEnable);
  void setDoubleSide(bool isEnable);
  void renderPoint(const mm::Vec3 &position);
  void renderLine(const mm::Vec3 &start, const mm::Vec3 &end);
  void renderLine(const mm::Pnt<int> &start, const mm::Pnt<int> &end);
  void renderLine(int x1, int y1, int x2, int y2);
  void renderLine(const mm::Line2 &line);
  void renderTriangle(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third);
  void renderTriangleFill(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third);
  void renderRect(int x, int y, int width, int height);
  void renderRectFill(int x, int y, int width, int height);
  void renderRectFill(const mm::Rect<int> &first, const mm::Rect<int> &second);
  void renderRectUp(const mm::Rect<int> &rect);
  void renderRectDown(const mm::Rect<int> &rect);
  void renderRectUpFill(const mm::Rect<int> &rect);
  void renderRectDownFill(const mm::Rect<int> &rect);
  void renderDiamondFill(const mm::Rect<int> &rect);
  void renderDiamondUp(const mm::Rect<int> &rect);
  void renderDiamondDown(const mm::Rect<int> &rect);
  void renderPrim(const mm::PrimBase *prim);
  void renderPrimFill(const mm::PrimBase *prim);
  void cubeFill(const mm::Cube *cube);
  void cube(const mm::Cube *cube);
  void cylinder(const mm::Cylinder *cylinder);
  void sphere(const mm::Sphere *sphere);
  void renderSphere(const mm::Vec3 &center, f32 radius, int division);
  void renderSphereFill(const mm::Vec3 &center, f32 radius, int division);
  void renderSphere(const mm::Sphere &sphere, int division);
  void setCol(const mm::Col4 &color);
  static DebDraw *get(u32 screen);
  static DebDraw *getOnly(u32 screen);
  static void setup();
  static bool isNotRender();
  static u32 getCacheDrawWID();
  static void setCurrentPrio(int priority);
  static void flushPrio(int priority, const mm::Mat44 &projection, const mm::Mat44 &view);
  static void swap();
  void setForceRenderQueue(bool isForce);
  static CacheDraw *getCacheDraw();
  void initialize();
  void release();
  void clrTex();
  void setCol(const mm::Col3 &color, f32 alpha);
  void setAlpha(f32 alpha);
  void setAlphaBlend(bool isEnable);
  void setLineWidth(u32 width);
  void setTex(grlib::CGLibTextureBuffer *texture);
  void fontColor(const mm::Col4 &color);
  void fontBack(const mm::Col4 &color);
  void fontShadow(bool isEnable);
  void fontFlush(bool isEnable);
  void fontScale(f32 x, f32 y);
  void font(int x, int y, const char *text);
  void setCol(f32 r, f32 g, f32 b, f32 a);

  // Inferred helper: clamps the color components to [0, 1], shared by the setCol overloads; original name unknown.
  static void unknown004(mm::Col4 &color) {
    if (color.r < 0.0f) {
      color.r = 0.0f;
    }
    if (color.g < 0.0f) {
      color.g = 0.0f;
    }
    if (color.b < 0.0f) {
      color.b = 0.0f;
    }
    if (color.a < 0.0f) {
      color.a = 0.0f;
    }
    if (color.r > 1.0f) {
      color.r = 1.0f;
    }
    if (color.g > 1.0f) {
      color.g = 1.0f;
    }
    if (color.b > 1.0f) {
      color.b = 1.0f;
    }
    if (color.a > 1.0f) {
      color.a = 1.0f;
    }
  }

  u32 unknown08;      // Inferred role: state flags; original member name unknown.
  mm::Col4 unknown0c; // Inferred role: color; original member name unknown.
  f32 unknown1c;      // Inferred role: alpha; original member name unknown.
  s32 unknown20;      // Inferred role: primitive; original member name unknown.
  u32 unknown24;      // Inferred role: vertex count; original member name unknown.
  u32 unknown28;      // Inferred role: buffered vertex count; original member name unknown.
  u8 _2c[0x30 - 0x2c];
  mm::Vec3 unknown30;   // Inferred role: camera position; original member name unknown.
  mm::Mat44 unknown40;  // Inferred role: inverse view rotation; original member name unknown.
  mm::Mat44 unknown80;  // Inferred role: view rotation; original member name unknown.
  mm::Mat44 unknownc0;  // Inferred role: model matrix; original member name unknown.
  mm::Mat44 unknown100; // Inferred role: projection matrix; original member name unknown.
  u32 unknown140;       // Inferred role: added vertex count; original member name unknown.
  u32 unknown144;       // Inferred role: line width; original member name unknown.
  u32 unknown148;       // Inferred role: unknown, cleared with the draw state; original member name unknown.
  f32 unknown14c;       // Inferred role: 2D depth; original member name unknown.
  u32 unknown150;       // Inferred role: requested vertex count; original member name unknown.
  bool unknown154;      // Inferred role: z compare; original member name unknown.
  bool unknown155;      // Inferred role: z write; original member name unknown.
  bool unknown156;      // Inferred role: unknown, cleared with the draw state; original member name unknown.
  u8 _157[0x160 - 0x157];
  mm::Vec3 unknown160; // Inferred role: perspective position; original member name unknown.
  s32 unknown170;      // Inferred role: draw primitive type; original member name unknown.
  u8 _174[0x178 - 0x174];
  u64 unknown178;                        // Inferred role: unknown, cleared by the constructor; original member name unknown.
  grlib::CGLibTextureBuffer *unknown180; // Inferred role: texture; original member name unknown.
  fixed_size_alloc<PRM_DATA> unknown188; // Inferred role: priority draw entry pool; original member name unknown.
  reslist<PRM_DATA *> unknown1b8;        // Inferred role: priority draw entries; original member name unknown.
  s32 unknown1f8;                        // Inferred role: unknown, -1 when unused; original member name unknown.
  s32 unknown1fc;                        // Inferred role: unknown, -1 when unused; original member name unknown.
  u32 unknown200;                        // Inferred role: unknown, cleared by the constructor; original member name unknown.
  u8 _204[0x208 - 0x204];
  u64 unknown208;         // Inferred role: unknown, cleared by the constructor; original member name unknown.
  CacheDraw *m_cacheDraw; // Inferred role: recorded draw commands; original member name unknown.
  bool m_forceRenderQueue;
};

static_assert(offsetof(DebDraw, unknown08) == 0x8, "");
static_assert(offsetof(DebDraw, unknown0c) == 0xc, "");
static_assert(offsetof(DebDraw, unknown1c) == 0x1c, "");
static_assert(offsetof(DebDraw, unknown30) == 0x30, "");
static_assert(offsetof(DebDraw, unknownc0) == 0xc0, "");
static_assert(offsetof(DebDraw, unknown144) == 0x144, "");
static_assert(offsetof(DebDraw, unknown154) == 0x154, "");
static_assert(offsetof(DebDraw, unknown155) == 0x155, "");
static_assert(offsetof(DebDraw, unknown160) == 0x160, "");
static_assert(offsetof(DebDraw, unknown170) == 0x170, "");
static_assert(offsetof(DebDraw, unknown180) == 0x180, "");
static_assert(offsetof(DebDraw, unknown188) == 0x188, "");
static_assert(offsetof(DebDraw, unknown1b8) == 0x1b8, "");
static_assert(offsetof(DebDraw, unknown1f8) == 0x1f8, "");
static_assert(offsetof(DebDraw, unknown208) == 0x208, "");
static_assert(offsetof(DebDraw, m_cacheDraw) == 0x210, "");
static_assert(offsetof(DebDraw, m_forceRenderQueue) == 0x218, "");
static_assert(sizeof(DebDraw) == 0x220, "");
static_assert(sizeof(DebDraw::PRM_DATA) == 0x10, "");

} // namespace ml
