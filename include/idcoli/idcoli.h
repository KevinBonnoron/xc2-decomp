#pragma once
#include <math.h>
#include <stddef.h>

#include "idcoli/idcoli_grand_mesh.h"
#include "idcoli/idcoli_mem_handle_allocator.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace idcoli {
struct IDCmfPosData;
} // namespace idcoli

namespace ml {
class CriticalSection;
class Scn;
class WinProc;
} // namespace ml

// Inferred role: kind of character collision test; original enumerator names unknown.
enum ColiCheckType {
  ColiCheckType_UNKNOWN_0 = 0,
  ColiCheckType_UNKNOWN_1 = 1,
  ColiCheckType_UNKNOWN_2 = 2,
};

namespace idcoli {

enum ColiState : int;
enum ColiAtrr : int;

// Inferred role: obj type; original type name unknown.
enum unknown098 {
  unknown098_1 = 1, // Inferred role: character; original name unknown.
  unknown098_2 = 2, // Inferred role: phantom; original name unknown.
  unknown098_3 = 3, // Inferred role: grand; original name unknown.
};

enum ShapeType : unsigned int {
  SHAPE_TYPE_UNKNOWN_0 = 0, // Inferred role: sphere; original name unknown.
  SHAPE_TYPE_UNKNOWN_1 = 1, // Inferred role: box; original name unknown.
  SHAPE_TYPE_UNKNOWN_2 = 2, // Inferred role: capsule; original name unknown.
  SHAPE_TYPE_UNKNOWN_3 = 3, // Inferred role: character; original name unknown.
  SHAPE_TYPE_UNKNOWN_6 = 6, // Inferred role: box rotate; original name unknown.
  SHAPE_TYPE_UNKNOWN_7 = 7, // Inferred role: capsule rotate; original name unknown.
};

template <typename T> struct ColiLinkList {
  ColiLinkList() : m_head(nullptr), m_tail(nullptr) {}

  // Inferred helper: appends an object to the list; original name unknown.
  void unknown001(T *object) {
    if (m_tail == nullptr) {
      m_head = object;
      m_tail = object;
      object->unknown08 = nullptr;
    } else {
      m_tail->unknown10 = object;
      object->unknown08 = m_tail;
      m_tail = object;
    }
    object->unknown10 = nullptr;
  }

  // Inferred helper: appends a tree node to the list; original name unknown.
  void unknown002(T *object) {
    if (m_tail == nullptr) {
      m_head = object;
      m_tail = object;
      object->unknown00 = nullptr;
    } else {
      m_tail->unknown08 = object;
      object->unknown00 = m_tail;
      m_tail = object;
    }
    object->unknown08 = nullptr;
  }

  // Inferred helper: unlinks an object from the list; original name unknown.
  void unknown003(T *object) {
    T *prev = object->unknown08;
    T *following = object->unknown10;
    if (prev == nullptr) {
      if (following == nullptr) {
        m_head = nullptr;
        m_tail = nullptr;
      } else {
        m_head = following;
        following->unknown08 = nullptr;
      }
    } else if (following == nullptr) {
      m_tail = prev;
      prev->unknown10 = nullptr;
    } else {
      prev->unknown10 = following;
      object->unknown10->unknown08 = object->unknown08;
    }
    object->unknown08 = nullptr;
    object->unknown10 = nullptr;
  }

  // Inferred helper: deletes every object and empties the list; original name unknown.
  void unknown004() {
    T *object = m_head;
    while (object != nullptr) {
      T *following = object->unknown10;
      delete object;
      object = following;
    }
    m_head = nullptr;
    m_tail = nullptr;
  }

  T *m_head;
  T *m_tail;
};

struct IDColiTreeObj {
  IDColiTreeObj *unknown00; // Inferred role: prev; original member name unknown.
  IDColiTreeObj *unknown08; // Inferred role: next; original member name unknown.
};

static_assert(offsetof(IDColiTreeObj, unknown08) == 0x8, "");
static_assert(sizeof(IDColiTreeObj) == 0x10, "");

struct unknown003 {
  f32 unknown00; // Inferred role: max x; original member name unknown.
  f32 unknown04; // Inferred role: max z; original member name unknown.
  f32 unknown08; // Inferred role: min x; original member name unknown.
  f32 unknown0c; // Inferred role: min z; original member name unknown.
};

static_assert(sizeof(unknown003) == 0x10, "");

class IDColiTreeTop {
public:
  static const u8 COLI_TBL_GRID[5];
  static const u8 COLI_TBL_INDEX[5]; // Name from the game symbol _ZN6idcoli13IDColiTreeTop14COLI_TBL_INDEXE; also in torna and xc1de.

  IDColiTreeTop();
  ~IDColiTreeTop();
  void begin();
  void end();
  void updateTree();
  void releaseTreeList(IDColiTreeObj *node, int index);
  void initCehckTree(int index, int level, int x, int z);

  // Inline in the game: emitted right after its first user, IDColiObjBase::defTreeUpdate (0x71008d32dc), inside the IDColiObjBase block
  // and not with the IDColiTreeTop functions at 0x71008d6f90 (like releaseTreeList after releaseDefTree; same order in Torna and XC1DE).
  // Decision 2026-11-14 #7: the loop keeps &unknown90[level] as its level pointer (add x9, x0, #208 at 0x71008d3360); it matches (175
  // instructions) only with the copy `mm::Vec3 inverse = unknown90[level];`, a local copy of a table entry. Direct `unknown90[level].x`/`.z`, a
  // `const mm::Vec3 &`, both products before the range tests, a `mm::Vec3` built from the three products and two `f32` locals all keep the
  // pointer at this+0x128 (add x9, x0, #296).
  int setupTreeList(IDColiTreeObj *node, const mm::Vec3 &max, const mm::Vec3 &min) {
    unknown00.x = unknown00.x > max.x ? unknown00.x : max.x;
    unknown00.y = unknown00.y > max.y ? unknown00.y : max.y;
    unknown00.z = unknown00.z > max.z ? unknown00.z : max.z;
    unknown10.x = unknown10.x < min.x ? unknown10.x : min.x;
    unknown10.y = unknown10.y < min.y ? unknown10.y : min.y;
    unknown10.z = unknown10.z < min.z ? unknown10.z : min.z;
    unknown160 |= 1;
    mm::Vec3 localMax = max - unknown30;
    mm::Vec3 localMin = min - unknown30;
    mm::Vec3 center = localMin + (localMax - localMin) * 0.5f;
    for (int level = 4; level > 0; level--) {
      if ((unknown164 & (1 << level)) == 0) {
        continue;
      }
      mm::Vec3 inverse = unknown90[level];
      int x = static_cast<int>(center.x * inverse.x);
      if (x >= COLI_TBL_GRID[level] || x < 0) {
        continue;
      }
      int z = static_cast<int>(center.z * inverse.z);
      if (z >= COLI_TBL_GRID[level] || z < 0) {
        continue;
      }
      int index = x + z * COLI_TBL_GRID[level] + COLI_TBL_INDEX[level];
      if ((unknown130[index >> 6] & unknown036(index)) == 0) {
        initCehckTree(index, level, x, z);
      }
      const unknown003 &cell = unknown16b8[index];
      if (localMax.x <= cell.unknown00 && localMin.x >= cell.unknown08 && localMax.z <= cell.unknown04 && localMin.z >= cell.unknown0c) {
        unknown168[index].unknown002(node);
        return index;
      }
    }
    if ((unknown130[0] & 1) == 0) {
      initCehckTree(0, 0, 0, 0);
    }
    unknown168[0].unknown002(node);
    return 0;
  }

  ColiLinkList<IDColiTreeObj> *getObjList(int x, int z, int level);
  static u32 getMorton2(u32 x, u32 y);
  static u32 getPart1By1(u32 value);

  // Inferred helper: mask of a cell in its word of unknown130; original name unknown. The bit number is 64 bits wide:
  // initCehckTree and releaseTreeList sign extend the cell index before they mask it (sxtw x8, w2; and x10, x8, #0x3f
  // at 1.0.0: 0x71008d3244), where `index & 63` written in place masks the 32-bit index (and w9, w2, #0x3f).
  static u64 unknown036(size_t bit) { return static_cast<u64>(1) << (bit & 63); }

  mm::Vec3 unknown00;                          // Inferred role: max of the registered objects; original member name unknown.
  mm::Vec3 unknown10;                          // Inferred role: min of the registered objects; original member name unknown.
  mm::Vec3 unknown20;                          // Inferred role: max of the tree; original member name unknown.
  mm::Vec3 unknown30;                          // Inferred role: min of the tree; original member name unknown.
  mm::Vec3 unknown40[5];                       // Inferred role: cell size per level; original member name unknown.
  mm::Vec3 unknown90[5];                       // Inferred role: inverse cell size per level; original member name unknown.
  mm::Vec3 unknowne0[5];                       // Inferred role: cell margin per level; original member name unknown.
  u64 unknown130[6];                           // Inferred role: initialized cell bits; original member name unknown.
  u32 unknown160;                              // Inferred role: flags; original member name unknown.
  u32 unknown164;                              // Inferred role: usable level bits; original member name unknown.
  ColiLinkList<IDColiTreeObj> unknown168[341]; // Inferred role: object lists per cell; original member name unknown.
  unknown003 unknown16b8[341];                 // Inferred role: cell bounds; original member name unknown.
};

static_assert(offsetof(IDColiTreeTop, unknown40) == 0x40, "");
static_assert(offsetof(IDColiTreeTop, unknown90) == 0x90, "");
static_assert(offsetof(IDColiTreeTop, unknowne0) == 0xe0, "");
static_assert(offsetof(IDColiTreeTop, unknown130) == 0x130, "");
static_assert(offsetof(IDColiTreeTop, unknown168) == 0x168, "");
static_assert(offsetof(IDColiTreeTop, unknown16b8) == 0x16b8, "");
static_assert(sizeof(IDColiTreeTop) == 0x2c10, "");

class IDColiObj {
public:
  static const u32 FLAG_UNKNOWN_0 = 1 << 0; // Inferred role: landing; original name unknown.
  static const u32 FLAG_UNKNOWN_1 = 1 << 1; // Inferred role: out range; original name unknown.
  static const u32 FLAG_UNKNOWN_2 = 1 << 2; // Inferred role: contact wall; original name unknown.

  static const u32 UPDATE_UNKNOWN_3 = 1 << 3;   // Inferred role: matrix; original name unknown.
  static const u32 UPDATE_UNKNOWN_5 = 1 << 5;   // Inferred role: size; original name unknown.
  static const u32 UPDATE_UNKNOWN_10 = 1 << 10; // Inferred role: rotate; original name unknown.

  static const f32 OBJ_CALC_RADIUS; // Name from the game symbol _ZN6idcoli9IDColiObj15OBJ_CALC_RADIUSE; also in torna and xc1de.

  bool isDeleteCall() const;
  IDColiObj();
  virtual ~IDColiObj() {}
  virtual void release();
  void setDeleteCall();
  bool isDeleteAll() const;
  virtual void sizeUpdate() {}
  virtual void update() {}
  virtual bool SweepAndPruneUpdate() { return false; }
  virtual void consistentUpdate() {}

  IDColiObj *unknown08;      // Inferred role: prev; original member name unknown.
  IDColiObj *unknown10;      // Inferred role: next; original member name unknown.
  u32 unknown18;             // Inferred role: state; original member name unknown.
  u32 unknown1c;             // Inferred role: update flags; original member name unknown.
  u32 unknown20;             // Inferred role: attr; original member name unknown.
  unknown098 unknown24;      // Inferred role: type; original member name unknown.
  unknown250 m_materialData; // Inferred role: material data of the object; named after the game accessor idcoli::IDColiParmsBase::getMaterialData.
  void *m_userData;          // Inferred role: user data; named after the game accessor idcoli::IDColiParmsBase::getUserData.
};

static_assert(offsetof(IDColiObj, unknown18) == 0x18, "");
static_assert(offsetof(IDColiObj, m_materialData) == 0x28, "");
static_assert(offsetof(IDColiObj, m_userData) == 0x48, "");
static_assert(sizeof(IDColiObj) == 0x50, "");

enum IdSweepAxisType : unsigned int {
  IdSweepAxisType_UNKNOWN_0 = 0,
  IdSweepAxisType_UNKNOWN_1 = 1,
};

enum IdVectorAxisType : unsigned int {
  IdVectorAxisType_UNKNOWN_0 = 0,
  IdVectorAxisType_UNKNOWN_1 = 1,
  IdVectorAxisType_UNKNOWN_2 = 2,
};

enum IDColiBaseType : unsigned int {
  IDColiBaseType_UNKNOWN_0 = 0,
  IDColiBaseType_UNKNOWN_1 = 1,
  IDColiBaseType_UNKNOWN_2 = 2,
  IDColiBaseType_UNKNOWN_3 = 3,
  IDColiBaseType_UNKNOWN_4 = 4,
  IDColiBaseType_UNKNOWN_5 = 5,
  IDColiBaseType_UNKNOWN_6 = 6,
  IDColiBaseType_UNKNOWN_7 = 7,
};

class IDColiPrimitive {
public:
  static void createSphere(CLSphereWork &sphere, const IDColiInput &input);
  static void createSphere(CLSphereWork &sphere, const mm::Vec3 &center, f32 radius);
  static void createAaBbSphere(mm::Vec3 &max, mm::Vec3 &min, const void *data);
  static void createAaBbBox(mm::Vec3 &max, mm::Vec3 &min, const void *data);
  static void createAaBbPoli(mm::Vec3 &max, mm::Vec3 &min, const void *data);
  static void createBaPosSphere(mm::Vec3 &position, mm::Vec3 &unknown, bool &isRotate, f32 &radius, f32 &length, const void *data);
  static void createBaPosBox(mm::Vec3 &position, mm::Vec3 &unknown, bool &isRotate, f32 &radius, f32 &length, const void *data);
  static void createAaBbCapsule(mm::Vec3 &max, mm::Vec3 &min, const void *data);
  static void createBaPosCapsule(mm::Vec3 &position, mm::Vec3 &unknown, bool &isRotate, f32 &radius, f32 &length, const void *data);
  static void createBaPosPoli(mm::Vec3 &position, mm::Vec3 &unknown, bool &isRotate, f32 &radius, f32 &length, const void *data);
  static void createLine(CLLineWork &line, const IDColiInput &input);
  static void createLine(CLLineWork &line, const mm::Vec3 &start, const mm::Vec3 &end);
  static void createRay(CLRayWork &ray, const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength);
  static void createCapsule(CLCapsuleWork &capsule, const IDColiInput &input);
  static void createCapsule(CLCapsuleWork &capsule, const mm::Vec3 &start, const mm::Vec3 &end, f32 radius);
  static void createBaseSphere(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void calcBoxAaBb(CLBoxWork *box);
  static void calcCapsuleSetup(CLCapsuleWork *capsule);
  static void calcBaseBoxSetup(CLBoxWork *box, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void calcPosDataSetup(IDCmfPosData *posData, const mm::Mat44 &matrix, const mm::Vec3 &max, const mm::Vec3 &min);
  static void createBaseBox(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void createBaseInBox(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void createBaseCapsule(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void createBaseInCapsule(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void createBaseCharacter(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void createBasePoli(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size);
  static void createSubBaseCharacter(void *data, IDColiBaseType &type, const mm::Mat44 &matrix, const mm::Vec3 &size, bool isSub);
  // Each table spans 0x40 bytes at 0x71011b72f0, 0x71011b7330 and 0x71011b7370. Const entries in s_CallPrimSet merge the x/y stores at +0x210 in IDColiObjCharCheck's constructor.
  static void (*s_CallPrimSet[8])(void *, IDColiBaseType &, const mm::Mat44 &, const mm::Vec3 &);
  static void (*const s_CallAaBb[8])(mm::Vec3 &, mm::Vec3 &, const void *);
  static void (*const s_CallBasePos[8])(mm::Vec3 &, mm::Vec3 &, bool &, f32 &, f32 &, const void *);
};

// Inferred helper: scale of a matrix, length of the sum of its first three rows; original name unknown.
inline f32 unknown123(const mm::Mat44 &matrix) {
  f32 x = matrix.rows[0][0] + matrix.rows[1][0] + matrix.rows[2][0];
  f32 y = matrix.rows[0][1] + matrix.rows[1][1] + matrix.rows[2][1];
  f32 z = matrix.rows[0][2] + matrix.rows[1][2] + matrix.rows[2][2];
  return sqrtf(x * x + y * y + z * z);
}

class IDColiObjBase : public IDColiObj {
public:
  IDColiObjBase(IDColiTreeTop *tree);
  ~IDColiObjBase() override {
    // A body that generates no code still makes the destructor keep its vtable pointer store, which the game's destructors show.
    (void)0;
  }
  void sweepPush(IDColiObjBase *object);
  void sweepPop();
  bool sweepUpdate(IdSweepAxisType sweepAxis, IdVectorAxisType vectorAxis);
  void sweepTreeMax(IdSweepAxisType sweepAxis, IdVectorAxisType vectorAxis);
  void releaseDefTree();
  void defTreeUpdate();
  void updateBaseTree();

  mm::Vec3 m_max;     // Inferred role: max; named after the game accessor idcoli::IDColiParmsBase::getMax.
  mm::Vec3 m_min;     // Inferred role: min; named after the game accessor idcoli::IDColiParmsBase::getMin.
  mm::Mat44 m_matrix; // Inferred role: matrix; named after the game accessor idcoli::IDColiParmsBase::getMatrix.
  mm::Vec3 m_size;
  ShapeType unknownc0;      // Inferred role: shape type; original member name unknown.
  IDColiBaseType unknownc4; // Inferred role: primitive type; original member name unknown.
  u32 m_offMaterialBit;     // Inferred role: off material bit; named after the game accessor idcoli::IDColiParmsBase::getOffMaterialBit.
  u8 _cc[0xd0 - 0xcc];
  u8 unknownd0[0x180 - 0xd0];     // Inferred role: primitive work; original member name unknown.
  f32 unknown180[2];              // Inferred role: sweep max per axis; original member name unknown.
  IDColiObjBase *unknown188[2];   // Inferred role: sweep prev per axis; original member name unknown.
  IDColiObjBase *unknown198[2];   // Inferred role: sweep next per axis; original member name unknown.
  IDColiTreeTop *m_iDColiTreeTop; // Inferred role: tree top; original member name unknown.
  IDColiTreeObj m_iDColiTreeObj;  // Inferred role: tree list node; original member name unknown.
  IDColiObjBase *unknown1c0;      // Inferred role: owner of the tree node; original member name unknown.
  int unknown1c8;                 // Inferred role: tree cell index; original member name unknown.
  int m_priority;                 // Inferred role: priority; named after the game accessor idcoli::IDColiParmsBase::getPriority.
};

static_assert(offsetof(IDColiObjBase, m_max) == 0x50, "");
static_assert(offsetof(IDColiObjBase, m_matrix) == 0x70, "");
static_assert(offsetof(IDColiObjBase, unknownc0) == 0xc0, "");
static_assert(offsetof(IDColiObjBase, unknownc4) == 0xc4, "");
static_assert(offsetof(IDColiObjBase, m_offMaterialBit) == 0xc8, "");
static_assert(offsetof(IDColiObjBase, unknownd0) == 0xd0, "");
static_assert(offsetof(IDColiObjBase, unknown180) == 0x180, "");
static_assert(offsetof(IDColiObjBase, unknown188) == 0x188, "");
static_assert(offsetof(IDColiObjBase, unknown198) == 0x198, "");
static_assert(offsetof(IDColiObjBase, m_iDColiTreeTop) == 0x1a8, "");
static_assert(offsetof(IDColiObjBase, m_iDColiTreeObj) == 0x1b0, "");
static_assert(offsetof(IDColiObjBase, unknown1c0) == 0x1c0, "");
static_assert(offsetof(IDColiObjBase, unknown1c8) == 0x1c8, "");
static_assert(offsetof(IDColiObjBase, m_priority) == 0x1cc, "");
static_assert(sizeof(IDColiObjBase) == 0x1d0, "");

// Inferred helper: returns the next object before the given one on the first sweep axis that is within range and does not have a lower priority; original name unknown.
inline IDColiObjBase *unknown172(const IDColiObjBase *self, f32 range, IDColiObjBase *&cursor) {
  if (cursor != nullptr) {
    do {
      IDColiObjBase *object = cursor;
      if (object->unknown1c & 0x1000) {
        if (!(range + self->m_max.x >= object->m_min.x)) {
          return nullptr;
        }
        // The priority is compared before the cursor moves on: the game loads both priorities first.
        if (self->m_priority <= object->m_priority) {
          cursor = object->unknown188[0];
          return object;
        }
        cursor = object->unknown188[0];
      } else {
        cursor = object->unknown188[0];
      }
    } while (cursor != nullptr);
  }
  return nullptr;
}

// Inferred helper: unknown172 for the objects after the given one; original name unknown.
inline IDColiObjBase *unknown173(const IDColiObjBase *self, f32 range, IDColiObjBase *&cursor) {
  if (cursor != nullptr) {
    do {
      IDColiObjBase *object = cursor;
      if (object->unknown1c & 0x1000) {
        f32 min = self->m_min.x - range;
        if (min <= object->m_max.x) {
          if (self->m_priority <= object->m_priority) {
            cursor = object->unknown198[0];
            return object;
          }
          cursor = object->unknown198[0];
          continue;
        }
        if (min > object->unknown180[0]) {
          return nullptr;
        }
      }
      cursor = object->unknown198[0];
    } while (cursor != nullptr);
  }
  return nullptr;
}

struct unknown001 {
  f32 unknown00[4][4]; // Inferred role: bone matrix; original member name unknown.
  u32 unknown40;       // Inferred role: name offset; original member name unknown.
};

static_assert(offsetof(unknown001, unknown40) == 0x40, "");
static_assert(sizeof(unknown001) == 0x44, "");

struct unknown002 {
  u32 unknown00; // Inferred role: magic; original member name unknown.
  u32 unknown04; // Inferred role: version; original member name unknown.
  u32 unknown08; // Inferred role: flags; original member name unknown.
  u32 unknown0c; // Inferred role: info offset; original member name unknown.
};

static_assert(sizeof(unknown002) == 0x10, "");

// Inferred role: list of primitive indices of a CHCL binary, tested together; original type name unknown.
struct unknown061 {
  u32 unknown00; // Inferred role: index list offset; original member name unknown.
  s32 unknown04; // Inferred role: index count; original member name unknown.
};

static_assert(sizeof(unknown061) == 0x8, "");

// Inferred role: info block of a CHCL binary, at unknown002::unknown0c; original type name unknown.
struct unknown022 {
  u32 unknown00; // Inferred role: primitive data offset; original member name unknown.
  s32 unknown04; // Inferred role: primitive count; original member name unknown.
  u32 unknown08; // Inferred role: bone tbl offset; original member name unknown.
  s32 unknown0c; // Inferred role: bone count; original member name unknown.
  u8 _10[0x18 - 0x10];
  unknown061 unknown18; // Inferred role: check list of the parts tested by ColiCheckType_UNKNOWN_1; original member name unknown.
  unknown061 unknown20; // Inferred role: check list of the parts tested by default; original member name unknown.
  unknown061 unknown28; // Inferred role: check list of the parts tested by ColiCheckType_UNKNOWN_2; original member name unknown.
  u32 unknown30;        // Inferred role: move record tbl offset, followed by the grand records; original member name unknown.
  s32 unknown34;        // Inferred role: grand count; original member name unknown.
  unknown061 unknown38; // Inferred role: list of the parts that move the character; original member name unknown.
};

static_assert(offsetof(unknown022, unknown0c) == 0xc, "");
static_assert(offsetof(unknown022, unknown18) == 0x18, "");
static_assert(offsetof(unknown022, unknown20) == 0x20, "");
static_assert(offsetof(unknown022, unknown28) == 0x28, "");
static_assert(offsetof(unknown022, unknown30) == 0x30, "");
static_assert(offsetof(unknown022, unknown34) == 0x34, "");
static_assert(offsetof(unknown022, unknown38) == 0x38, "");

struct unknown019;

struct unknown008 {
  unknown019 *unknown00; // Inferred role: ground character collision object, set over the primitive work; original member name unknown.
  u8 _08[0x60 - 0x08];
  mm::Vec3 unknown60; // Inferred role: move of the part; original member name unknown.
  u8 _70[0xb0 - 0x70];
  IDColiBaseType unknownb0; // Inferred role: primitive type; original member name unknown.
  u8 _b4[0xc0 - 0xb4];
};

static_assert(offsetof(unknown008, unknownb0) == 0xb0, "");
static_assert(sizeof(unknown008) == 0xc0, "");

struct CHCLBaseData {
  mm::Vec3 unknown00;  // Inferred role: size; original member name unknown.
  mm::Mat44 unknown10; // Inferred role: local matrix; original member name unknown.
};

static_assert(offsetof(CHCLBaseData, unknown10) == 0x10, "");
static_assert(sizeof(CHCLBaseData) == 0x50, "");

struct CHCLBaseInfo {
  u16 unknown00; // Inferred role: primitive type; original member name unknown.
  u8 _02[0x04 - 0x02];
  u16 unknown04; // Inferred role: index of the bone matrix; original member name unknown.
  u16 unknown06; // Inferred role: index of the link bone matrix; original member name unknown.
  u32 unknown08; // Inferred role: flags (bit 1: follows a bone matrix, bit 2: has a local matrix); original member name unknown.
  u32 unknown0c; // Inferred role: index of the grand record; original member name unknown.
  u8 _10[0x18 - 0x10];
};

static_assert(offsetof(CHCLBaseInfo, unknown04) == 0x4, "");
static_assert(offsetof(CHCLBaseInfo, unknown06) == 0x6, "");
static_assert(offsetof(CHCLBaseInfo, unknown08) == 0x8, "");
static_assert(offsetof(CHCLBaseInfo, unknown0c) == 0xc, "");
static_assert(sizeof(CHCLBaseInfo) == 0x18, "");

struct IDCmfPosData {
  // Inferred helper: translation of the matrix; original name unknown.
  mm::Vec3 unknown081() const { return mm::Vec3(unknown00[0][3], unknown00[1][3], unknown00[2][3]); }

  // Inferred helper: rotates a direction into the local space through the inverse matrix; original name unknown.
  void unknown080(mm::Vec3 &local, const mm::Vec3 &direction) const {
    local.x = direction.x * unknown40[0][0] + direction.y * unknown40[0][1] + direction.z * unknown40[0][2];
    local.y = direction.x * unknown40[1][0] + direction.y * unknown40[1][1] + direction.z * unknown40[1][2];
    local.z = direction.x * unknown40[2][0] + direction.y * unknown40[2][1] + direction.z * unknown40[2][2];
  }

  // Inferred helper: brings a point into the local space through the inverse matrix; original name unknown.
  void unknown011(mm::Vec3 &local, const mm::Vec3 &point) const { unknown080(local, point - unknown081()); }

  // Inferred helper: scale of the inverse matrix; original name unknown.
  f32 unknown012() const {
    f32 x = unknown40[0][0] + unknown40[0][1] + unknown40[0][2];
    f32 y = unknown40[1][0] + unknown40[1][1] + unknown40[1][2];
    f32 z = unknown40[2][0] + unknown40[2][1] + unknown40[2][2];
    return sqrtf(x * x + y * y + z * z);
  }

  f32 unknown00[3][4]; // Inferred role: transposed matrix rows, translation in the fourth column; original member name unknown.
  u8 _30[0x40 - 0x30];
  f32 unknown40[3][4]; // Inferred role: transposed inverse matrix rows; original member name unknown.
  u8 _70[0x80 - 0x70];
  mm::Vec3 unknown80; // Inferred role: max; original member name unknown.
  mm::Vec3 unknown90; // Inferred role: min; original member name unknown.
};

static_assert(offsetof(IDCmfPosData, unknown40) == 0x40, "");
static_assert(offsetof(IDCmfPosData, unknown80) == 0x80, "");
static_assert(offsetof(IDCmfPosData, unknown90) == 0x90, "");
static_assert(sizeof(IDCmfPosData) == 0xa0, "");

class IDColiObjGrand;

// Inferred role: grand record of a ground character binary; original type name unknown.
struct unknown025 {
  u32 unknown00; // Inferred role: unknown; original member name unknown.
  u32 unknown04; // Inferred role: offset of the grand binary; original member name unknown.
  u8 _08[0x14 - 0x08];
};

static_assert(offsetof(unknown025, unknown04) == 0x4, "");
static_assert(sizeof(unknown025) == 0x14, "");

// Inferred role: move record of a ground character binary; original type name unknown.
struct unknown026 {
  u8 _00[0x30 - 0x00];
};

static_assert(sizeof(unknown026) == 0x30, "");

struct unknown019 {
  IDCmfPosData m_iDCmfPosData;      // Inferred role: position data; original member name unknown.
  IDColiObjGrand *m_iDColiObjGrand; // Inferred role: collision object; original member name unknown.
  const unknown026 *unknowna8;      // Inferred role: move record; original member name unknown.
  const unknown025 *unknownb0;      // Inferred role: grand record; original member name unknown.
  const u8 *unknownb8;              // Inferred role: grand binary; original member name unknown.
};

static_assert(offsetof(unknown019, m_iDColiObjGrand) == 0xa0, "");
static_assert(offsetof(unknown019, unknowna8) == 0xa8, "");
static_assert(offsetof(unknown019, unknownb0) == 0xb0, "");
static_assert(offsetof(unknown019, unknownb8) == 0xb8, "");
static_assert(sizeof(unknown019) == 0xc0, "");

class IDColiObjGrdChar : public IDColiObj {
public:
  IDColiObjGrdChar();
  ~IDColiObjGrdChar() override;
  void workClear();
  static int getWorkSize(const u8 *binary);
  void createWorkBuffer(const u8 *binary, IDColiObj *owner);
  void update() override;
  bool testLine(IDColiResult &result, const IDColiInput &input);
  bool testRay(IDColiResult &result, const IDColiInput &input);
  bool testSphere(IDColiResult &result, const IDColiInput &input);
  bool testCapsule(IDColiResult &result, const IDColiInput &input);
  bool testWallSphere(IDColiResult &result, const IDColiInput &input);
  bool testWallCapsule(IDColiResult &result, const IDColiInput &input);

  // Inferred helper: whether the test can reach this object (owner state, skipped object, material bits, bounds); original name unknown.
  bool unknown171(const IDColiResult &result, const IDColiInput &input) const {
    if ((m_iDColiObj->unknown1c & 0x80) || result.unknown108 == m_iDColiObj || (result.unknowne8 & m_iDColiObj->m_materialData.m_materialBit)) {
      return false;
    }
    if (unknown50.x < input.unknown10.x || unknown60.x > input.unknown00.x || unknown50.z < input.unknown10.z || unknown60.z > input.unknown00.z || unknown50.y < input.unknown10.y ||
        unknown60.y > input.unknown00.y) {
      return false;
    }
    return true;
  }

  mm::Vec3 unknown50;     // Inferred role: max; original member name unknown.
  mm::Vec3 unknown60;     // Inferred role: min; original member name unknown.
  void *unknown70;        // Inferred role: allocated buffer; original member name unknown.
  IDColiObj *m_iDColiObj; // Inferred role: owner; original member name unknown.
  unknown019 *unknown80;  // Inferred role: collision objects; original member name unknown.
  int unknown88;          // Inferred role: collision object count; original member name unknown.
};

static_assert(offsetof(IDColiObjGrdChar, unknown50) == 0x50, "");
static_assert(offsetof(IDColiObjGrdChar, unknown60) == 0x60, "");
static_assert(offsetof(IDColiObjGrdChar, unknown70) == 0x70, "");
static_assert(offsetof(IDColiObjGrdChar, unknown80) == 0x80, "");
static_assert(offsetof(IDColiObjGrdChar, unknown88) == 0x88, "");

class IDColiObjData : public IDColiObjBase {
public:
  IDColiObjData(IDColiTreeTop *tree);
  bool createBinary(const void *binary);
  void workNodeClear();
  const char *getBoneName(int index) const;
  int getBoneIdx(const char *name) const;
  void setBoneMatrix(int index, const mm::Mat44 &matrix);
  mm::Mat44 &getBoneMatrix(int index);
  bool nodeUpdate();
  void primUpdate();
  static void (IDColiObjData::*const s_pCallPrimiteve[7])(void *, IDColiBaseType &, const CHCLBaseData *, const CHCLBaseInfo *);
  void calcNodeMatrix(mm::Mat44 &result, const mm::Mat44 &parent, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void calcLinkNodeMatrix(mm::Mat44 &result, const CHCLBaseInfo *info);
  void primset_sphere(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void primset_base(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void primset_subbase(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void primset_capsule(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void primset_bone_capsule(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void primset_box(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);
  void primset_poli(void *work, IDColiBaseType &type, const CHCLBaseData *data, const CHCLBaseInfo *info);

  static const ShapeType s_TypePrimiteve[7]; // Name from the game symbol _ZN6idcoli13IDColiObjData15s_TypePrimiteveE; also in torna and xc1de.

  // Inferred helper: releases the ground character object created from the binary; original name unknown.
  void unknown021() {
    if (unknown1c & 0x200) {
      unknown1c &= ~0x200;
      if (m_iDColiObjGrdChar != nullptr) {
        m_iDColiObjGrdChar->release();
      }
      m_iDColiObjGrdChar = nullptr;
    }
  }

  const unknown002 *unknown1d0;         // Inferred role: binary; original member name unknown.
  const unknown001 *unknown1d8;         // Inferred role: bone tbl; original member name unknown.
  void *unknown1e0;                     // Inferred role: work buffer; original member name unknown.
  unknown008 *unknown1e8;               // Inferred role: primitive work tbl; original member name unknown.
  mm::Mat44 *unknown1f0;                // Inferred role: bone matrix tbl; original member name unknown.
  int m_boneMax;                        // Inferred role: bone max; named after the game accessor idcoli::IDColiParmsBone::getBoneMax.
  int unknown1fc;                       // Inferred role: primitive max; original member name unknown.
  IDColiObjGrdChar *m_iDColiObjGrdChar; // Inferred role: work node; original member name unknown.
};

static_assert(offsetof(IDColiObjData, unknown1d0) == 0x1d0, "");
static_assert(offsetof(IDColiObjData, unknown1d8) == 0x1d8, "");
static_assert(offsetof(IDColiObjData, unknown1e0) == 0x1e0, "");
static_assert(offsetof(IDColiObjData, unknown1e8) == 0x1e8, "");
static_assert(offsetof(IDColiObjData, unknown1f0) == 0x1f0, "");
static_assert(offsetof(IDColiObjData, m_boneMax) == 0x1f8, "");
static_assert(offsetof(IDColiObjData, unknown1fc) == 0x1fc, "");
static_assert(offsetof(IDColiObjData, m_iDColiObjGrdChar) == 0x200, "");

class IDColiObjChar : public IDColiObjData {
public:
  IDColiObjChar(IDColiTreeTop *tree);
  ~IDColiObjChar() override;
  void release() override;
  void sizeUpdate() override;
  void update() override;
  bool SweepAndPruneUpdate() override;
  void consistentUpdate() override;
  // Not virtual: the game's vtable of IDColiObjChar (1.0.0: 0x71011b6fd8) is 0x48 bytes and ends at consistentUpdate.
  void moveUpdate();

  u8 _208[0x210 - 0x208];
  mm::Vec3 unknown210; // Inferred role: unknown; original member name unknown.
  f32 m_adsorption;    // Inferred role: adsorption; named after the game accessor idcoli::IDColiParmsCharacter::getAdsorption.
};

static_assert(offsetof(IDColiObjChar, unknown210) == 0x210, "");
static_assert(offsetof(IDColiObjChar, m_adsorption) == 0x220, "");

class IDColiObjCharCheck : public IDColiObjChar {
public:
  IDColiObjCharCheck(IDColiTreeTop *tree);
  bool testResultLine(IDColiResult &result, const IDColiInput &input);
  bool testResultRay(IDColiResult &result, const IDColiInput &input);
  bool testResultSphere(IDColiResult &result, const IDColiInput &input);
  bool testResultCapsule(IDColiResult &result, const IDColiInput &input);
  bool testCheckLine(IDColiResult &result, const IDColiInput &input);
  bool testCheckRay(IDColiResult &result, const IDColiInput &input);
  bool testCheckSphere(IDColiResult &result, const IDColiInput &input);
  bool testCheckCapsule(IDColiResult &result, const IDColiInput &input);
  bool testCheckBox(IDColiResult &result, const IDColiInput &input);
  bool testTypeLine(IDColiResult &result, const IDColiInput &input, ColiCheckType type);
  bool testTypeSphere(IDColiResult &result, const IDColiInput &input, ColiCheckType type);
  bool testTypeCapsule(IDColiResult &result, const IDColiInput &input, ColiCheckType type);
};

class IDColiObjPhantom : public IDColiObjBase {
public:
  IDColiObjPhantom(IDColiTreeTop *tree);
  ~IDColiObjPhantom() override;
  void sizeUpdate() override;
  void update() override;
  bool SweepAndPruneUpdate() override;
  void consistentUpdate() override;
};

class IDColiObjPhantomCheck : public IDColiObjPhantom {
public:
  IDColiObjPhantomCheck(IDColiTreeTop *tree);
  bool testResultLine(IDColiResult &result, const IDColiInput &input);
  bool testResultRay(IDColiResult &result, const IDColiInput &input);
  bool testResultSphere(IDColiResult &result, const IDColiInput &input);
  bool testResultCapsule(IDColiResult &result, const IDColiInput &input);
  bool testCheckLine(IDColiResult &result, const IDColiInput &input);
  bool testCheckRay(IDColiResult &result, const IDColiInput &input);
  bool testCheckSphere(IDColiResult &result, const IDColiInput &input);
  bool testCheckCapsule(IDColiResult &result, const IDColiInput &input);
};

struct IDCmfMovePosData {
  mm::Mat44 unknown00; // Inferred role: initial matrix; original member name unknown.
  u8 _40[0x50 - 0x40];
  mm::Vec3 unknown50; // Inferred role: bounds corner; original member name unknown.
  mm::Vec3 unknown60; // Inferred role: bounds corner; original member name unknown.
};

static_assert(offsetof(IDCmfMovePosData, unknown50) == 0x50, "");
static_assert(offsetof(IDCmfMovePosData, unknown60) == 0x60, "");
static_assert(sizeof(IDCmfMovePosData) == 0x70, "");

struct IDCmfMovePosInfo {
  u32 unknown00; // Inferred role: name offset; original member name unknown.
  u16 unknown04; // Inferred role: unknown; original member name unknown.
  u16 unknown06; // Inferred role: id; original member name unknown.
};

static_assert(sizeof(IDCmfMovePosInfo) == 0x8, "");

// Inferred role: position data of a polygon collision followed by its local bounds; original name unknown.
struct unknown085 {
  IDCmfPosData m_iDCmfPosData; // Inferred role: position data; original member name unknown.
  u8 _a0[0xa8 - 0xa0];
  const mm::Vec3 *unknowna8; // Inferred role: local bounds, max then min; original member name unknown.
};

static_assert(offsetof(unknown085, unknowna8) == 0xa8, "");

struct unknown010 {
  unknown085 *unknown00; // Inferred role: position data; original member name unknown.
};

class IDColiGrdMoveObj;

struct unknown006 {
  IDColiTreeObj m_iDColiTreeObj;        // Inferred role: tree node; original member name unknown.
  IDColiGrdMoveObj *m_iDColiGrdMoveObj; // Inferred role: owner; original member name unknown.
};

static_assert(sizeof(unknown006) == 0x18, "");

struct IDCmfPosInfo {
  u16 unknown00; // Inferred role: index of the parts record; original member name unknown.
  u16 m_iD;      // Inferred role: global id; named after the game accessor idcoli::IDColiPartsMoveGrand::getID.
};

static_assert(sizeof(IDCmfPosInfo) == 4, "");

class IDColiGrdMoveObj {
public:
  IDColiGrdMoveObj();
  void setMat(const mm::Mat44 &matrix);
  void setMoveData(const u8 *binary, const IDCmfMovePosData *data, const IDCmfMovePosInfo *info);
  void treeUpdate(IDColiTreeTop *tree, int index);
  void update();

  mm::Mat44 unknown00[3];                     // Inferred role: matrices (two by stack index, then previous); original member name unknown.
  mm::Mat44 unknownc0;                        // Inferred role: inverse matrix work; original member name unknown.
  IDCmfPosData m_iDCmfPosData;                // Inferred role: position data; original member name unknown.
  IDCmfPosInfo m_iDCmfPosInfo;                // Inferred role: parts record index and global id; original member name unknown.
  const IDCmfMovePosData *m_iDCmfMovePosData; // Inferred role: move data; original member name unknown.
  const char *m_name;                         // Inferred role: name; named after the game accessor idcoli::IDColiPartsMoveGrand::getName.
  void *m_userData;                           // Inferred role: user data; named after the game accessor idcoli::IDColiPartsMoveGrand::getUserData.
  u16 unknown1c0;                             // Inferred role: update flags per index; original member name unknown.
  unknown006 unknown1c8[2];                   // Inferred role: tree nodes; original member name unknown.
};

static_assert(offsetof(IDColiGrdMoveObj, unknownc0) == 0xc0, "");
static_assert(offsetof(IDColiGrdMoveObj, m_iDCmfPosData) == 0x100, "");
static_assert(offsetof(IDColiGrdMoveObj, m_iDCmfPosInfo) == 0x1a0, "");
static_assert(offsetof(IDColiGrdMoveObj, m_iDCmfMovePosData) == 0x1a8, "");
static_assert(offsetof(IDColiGrdMoveObj, m_name) == 0x1b0, "");
static_assert(offsetof(IDColiGrdMoveObj, m_userData) == 0x1b8, "");
static_assert(offsetof(IDColiGrdMoveObj, unknown1c0) == 0x1c0, "");
static_assert(offsetof(IDColiGrdMoveObj, unknown1c8) == 0x1c8, "");
static_assert(sizeof(IDColiGrdMoveObj) == 0x200, "");

struct unknown014 {
  f32 unknown00; // Inferred role: x; original member name unknown.
  f32 unknown04; // Inferred role: y; original member name unknown.
  f32 unknown08; // Inferred role: z; original member name unknown.
};

static_assert(sizeof(unknown014) == 0xc, "");

struct unknown021 {
  u8 _00[0x0c];
  u32 unknown0c; // Inferred role: tree cell object index; original member name unknown.
  u8 _10[0x14 - 0x10];
};

static_assert(sizeof(unknown021) == 0x14, "");

struct IDCmfNormalData;
struct IDCmfPoliData;

// Inferred role: material table entry, the material data of a hit followed by data no function reads yet; original type name unknown.
struct unknown097 {
  unknown250 unknown00; // Inferred role: hit material at the start of the 0x28-byte table entry (meshSphere, 0x71008e1524); original member name unknown.
  u8 _1c[0x28 - 0x1c];
};

static_assert(sizeof(unknown097) == 0x28, "");

struct unknown094 {
  u32 unknown00; // Inferred role: global id, 0 when always active; original member name unknown.
  u32 unknown04; // Inferred role: tree cell object index; original member name unknown.
  u16 unknown08; // Inferred role: flags, bit 0 restricts the record to the sub number in the high byte; original member name unknown.
  u8 _0a[0x10 - 0x0a];
};

static_assert(sizeof(unknown094) == 0x10, "");

struct unknown263 {
  mm::Vec3 unknown00; // Inferred role: max; original member name unknown.
  mm::Vec3 unknown10; // Inferred role: min; original member name unknown.
};

static_assert(sizeof(unknown263) == 0x20, "");

struct unknown262 {
  u32 unknown00; // Inferred role: offset of the id runs; original member name unknown.
  u8 unknown04;  // Inferred role: third run count; original member name unknown.
  u8 unknown05;  // Inferred role: first run count; original member name unknown.
  u8 unknown06;  // Inferred role: second run count; original member name unknown.
  u8 unknown07;  // Inferred role: third run table index; original member name unknown.
  u8 unknown08;  // Inferred role: first run table index; original member name unknown.
  u8 unknown09;  // Inferred role: second run table index; original member name unknown.
  u8 _0a[0x0c - 0x0a];
};

static_assert(sizeof(unknown262) == 0xc, "");

// Inferred role: vertex of a ground mesh; original type name unknown. The components are an array: meshOBB (0x71008e283c) reads the three of a
// corner again after each store of its result, which the members of mm::Vec3 do not give (275 instructions instead of 278).
struct alignas(16) unknown264 {
  operator const mm::Vec3 &() const { return *reinterpret_cast<const mm::Vec3 *>(this); }

  // Inferred role: dot product of a row and the vertex; original name unknown.
  f32 unknown265(const mm::Vec3 &row) const { return row.x * unknown00[0] + row.y * unknown00[1] + row.z * unknown00[2]; }

  f32 unknown00[3];
};

static_assert(sizeof(unknown264) == 0x10, "");

struct wrkIDCmfWork {
  const u8 *unknown00;                  // Inferred role: binary; original member name unknown.
  const unknown021 *unknown08;          // Inferred role: tree cell object table; original member name unknown.
  const IDCmfPoliData *m_iDCmfPoliData; // Inferred role: polygon table; original member name unknown.
  const unknown264 **unknown18;         // Inferred role: vertex tables; original member name unknown.
  const IDCmfNormalData **unknown20;    // Inferred role: normal tables; original member name unknown.
  const unknown014 **unknown28;         // Inferred role: vector tables; original member name unknown.
  const IDCmfPosData *m_iDCmfPosData;   // Inferred role: position data table; original member name unknown.
  const IDCmfPosInfo *m_iDCmfPosInfo;   // Inferred role: position info table; original member name unknown.
  const unknown097 *unknown40;          // Inferred role: material table; original member name unknown.
  u32 *unknown48;                       // Inferred role: first table copied from the binary; original member name unknown.
  u32 *unknown50;                       // Inferred role: second table copied from the binary; original member name unknown.
  u32 *unknown58;                       // Inferred role: third table copied from the binary; original member name unknown.
  const unknown263 *unknown60;          // Inferred role: tree bounds table; original member name unknown.
  const unknown262 *unknown68;          // Inferred role: tree node table; original member name unknown.
  IDColiGrdMoveObj *m_moveObj;          // Inferred role: move objs; named after the game accessor idcoli::IDColiParmsGrand::getMoveObj.
  int m_moveMax;                        // Inferred role: move max; named after the game accessor idcoli::IDColiParmsGrand::getMoveMax.
  u8 _7c[0x80 - 0x7c];
  const unknown094 *unknown80; // Inferred role: global id records; original member name unknown.
  int unknown88;               // Inferred role: global id record count; original member name unknown.
  u8 _8c[0x90 - 0x8c];
  IDColiTreeTop *unknown90[2]; // Inferred role: tree tops of the two move object banks; original member name unknown.
  int unknowna0;               // Inferred role: current move object bank; original member name unknown.
  u8 _a4[0xa8 - 0xa4];
  void *unknowna8; // Inferred role: allocated buffer; original member name unknown.
};

static_assert(offsetof(wrkIDCmfWork, unknown08) == 0x8, "");
static_assert(offsetof(wrkIDCmfWork, m_iDCmfPoliData) == 0x10, "");
static_assert(offsetof(wrkIDCmfWork, unknown18) == 0x18, "");
static_assert(offsetof(wrkIDCmfWork, unknown40) == 0x40, "");
static_assert(offsetof(wrkIDCmfWork, unknown28) == 0x28, "");
static_assert(offsetof(wrkIDCmfWork, m_iDCmfPosData) == 0x30, "");
static_assert(offsetof(wrkIDCmfWork, m_iDCmfPosInfo) == 0x38, "");
static_assert(offsetof(wrkIDCmfWork, unknown48) == 0x48, "");
static_assert(offsetof(wrkIDCmfWork, unknown58) == 0x58, "");
static_assert(offsetof(wrkIDCmfWork, unknown60) == 0x60, "");
static_assert(offsetof(wrkIDCmfWork, unknown68) == 0x68, "");
static_assert(offsetof(wrkIDCmfWork, m_moveObj) == 0x70, "");
static_assert(offsetof(wrkIDCmfWork, unknown80) == 0x80, "");
static_assert(offsetof(wrkIDCmfWork, unknown88) == 0x88, "");
static_assert(offsetof(wrkIDCmfWork, unknown90) == 0x90, "");
static_assert(offsetof(wrkIDCmfWork, unknowna8) == 0xa8, "");
static_assert(sizeof(wrkIDCmfWork) == 0xb0, "");

struct IDColiGrandWork : wrkIDCmfWork {
  IDColiGrandWork();
};

static_assert(sizeof(IDColiGrandWork) == 0xb0, "");

struct unknown017 {
  u8 _00[0x08 - 0x00];
  u32 unknown08; // Inferred role: size; original member name unknown.
  u8 _0c[0x10 - 0x0c];
  u32 unknown10; // Inferred role: data offset; original member name unknown.
  u8 _14[0x18 - 0x14];
  u32 unknown18; // Inferred role: offset of the first pointer table entries; original member name unknown.
  s32 unknown1c; // Inferred role: move object count; original member name unknown.
  u32 unknown20; // Inferred role: offset of the normal table entries; original member name unknown.
  s32 unknown24; // Inferred role: unknown; original member name unknown.
  u32 unknown28; // Inferred role: offset of the first copied table; original member name unknown.
  s32 unknown2c; // Inferred role: unknown; original member name unknown.
  u32 unknown30; // Inferred role: offset of the second copied table; original member name unknown.
  s32 unknown34; // Inferred role: unknown; original member name unknown.
  u32 unknown38; // Inferred role: offset of the third copied table; original member name unknown.
  s32 unknown3c; // Inferred role: unknown; original member name unknown.
  u32 unknown40; // Inferred role: offset of the data of the first pointer table; original member name unknown.
  u8 _44[0x48 - 0x44];
  u32 unknown48; // Inferred role: offset of the normal data; original member name unknown.
  u8 _4c[0x50 - 0x4c];
  u32 unknown50; // Inferred role: offset of the vector table entries; original member name unknown.
  s32 unknown54; // Inferred role: vector table count; original member name unknown.
  u32 unknown58; // Inferred role: offset of the position data; original member name unknown.
  s32 unknown5c; // Inferred role: position data count; original member name unknown.
  u32 unknown60; // Inferred role: offset of the tree bounds table; original member name unknown.
  u8 _64[0x68 - 0x64];
  u32 unknown68; // Inferred role: offset of the tree node table; original member name unknown.
  u8 _6c[0x74 - 0x6c];
  u32 unknown74; // Inferred role: data offset; original member name unknown.
  u8 _78[0x7c - 0x78];
  u32 unknown7c; // Inferred role: offset of the vector data; original member name unknown.
  u8 _80[0x88 - 0x80];
  u32 unknown88; // Inferred role: flags; original member name unknown.
  u32 unknown8c; // Inferred role: bounds offset; original member name unknown.
  u32 unknown90; // Inferred role: offset of the move position data; original member name unknown.
  s32 unknown94; // Inferred role: tree count; original member name unknown.
  u8 _98[0xa0 - 0x98];
  u32 unknowna0; // Inferred role: offset of the global id records; original member name unknown.
  s32 unknowna4; // Inferred role: global id record count; original member name unknown.
};

static_assert(offsetof(unknown017, unknown1c) == 0x1c, "");
static_assert(offsetof(unknown017, unknown3c) == 0x3c, "");
static_assert(offsetof(unknown017, unknown88) == 0x88, "");
static_assert(offsetof(unknown017, unknown94) == 0x94, "");
static_assert(offsetof(unknown017, unknowna4) == 0xa4, "");

struct unknown018 {
  f32 unknown00[3]; // Inferred role: max; original member name unknown.
  f32 unknown0c[3]; // Inferred role: min; original member name unknown.
};

static_assert(sizeof(unknown018) == 0x18, "");

struct IDCmfNormalData {
  s16 unknown00; // Inferred role: x in 1/16384 units; original member name unknown.
  s16 unknown02; // Inferred role: y in 1/16384 units; original member name unknown.
  s16 unknown04; // Inferred role: z in 1/16384 units; original member name unknown.
};

static_assert(sizeof(IDCmfNormalData) == 6, "");

struct IDCmfPoliData {
  u32 unknown00; // Inferred role: vertex index list offset; original member name unknown.
  u8 unknown04;  // Inferred role: vertex count; original member name unknown.
  u8 unknown05;  // Inferred role: vertex and vector table index; original member name unknown.
  u8 unknown06;  // Inferred role: normal table index (meshSphere, ldrb at 0x71008e15e4); original member name unknown.
  u8 _07[0x0a - 0x07];
  u16 unknown0a; // Inferred role: material table index; original member name unknown.
};

static_assert(offsetof(IDCmfPoliData, unknown05) == 5, "");
static_assert(sizeof(IDCmfPoliData) == 0xc, "");

class IDColiGrandTree : public IDColiGrandMesh {
public:
  IDColiGrandTree();
  bool isAaBbToAaBb(const float *max, const float *min);
  bool isLineAaBb(const float *max, const float *min);
  bool isRangeAaBb(const mm::Vec3 *max, const mm::Vec3 *min);
  bool treeHitEnd(u32 index);
  bool treeHitDef(u32 index);
  bool instLineHit(u32 index);
  bool instLineHitParts(const IDCmfPosData *posData, const IDCmfPosInfo *posInfo);
  bool instRayHit(u32 index);
  bool instRayHitParts(const IDCmfPosData *posData, const IDCmfPosInfo *posInfo);
  bool instSphereHit(u32 index);
  bool instSphereHitParts(const IDCmfPosData *posData, const IDCmfPosInfo *posInfo);
  bool instCapsuleHit(u32 index);
  bool instCapsuleHitParts(const IDCmfPosData *posData, const IDCmfPosInfo *posInfo);
  bool instAaBbHit(u32 index);
  bool instAaBbHitParts(const IDCmfPosData *posData, const IDCmfPosInfo *posInfo);

  // Inferred helper: callbacks of a test that only checks for a hit (stops at the first one, no stock, no vector data); original name unknown.
  // Evidence: the same five stores in IDColiGrandObj::testLine, testRay, testSphere and testCapsule (1.0.0: 0x71008e3f18, 0x71008e4d98,
  // 0x71008e5074 and 0x71008e5434) when the result type is 0.
  void unknown099() {
    unknown90 = &IDColiGrandTree::treeHitEnd;
    unknown30 = nullptr;
    unknown40 = nullptr;
    unknown70 = &IDColiGrandMesh::vecotrNon;
    unknown80 = &IDColiGrandMesh::vecotrNon;
  }

  bool (IDColiGrandTree::*unknown90)(u32);                          // Inferred role: hit test of a tree cell object; original member name unknown.
  bool (IDColiGrandTree::*unknowna0)(u32);                          // Inferred role: hit test of a moved instance; original member name unknown.
  bool (IDColiGrandTree::*unknownb0)(const float *, const float *); // Inferred role: bounds test; original member name unknown.
};

static_assert(offsetof(IDColiGrandTree, unknown90) == 0x90, "");
static_assert(offsetof(IDColiGrandTree, unknowna0) == 0xa0, "");
static_assert(offsetof(IDColiGrandTree, unknownb0) == 0xb0, "");
static_assert(sizeof(IDColiGrandTree) == 0xc0, "");

typedef bool (IDColiGrandTree::*unknown020)(const IDCmfPosData *, const IDCmfPosInfo *); // Inferred role: instance hit test with parts; original name unknown.

class IDColiGrandObj : public IDColiGrandTree {
public:
  IDColiGrandObj(wrkIDCmfWork *work);
  ~IDColiGrandObj();
  bool testLine(IDColiResult &result, const IDColiInput &input);
  bool testLine(IDColiResult &result, const IDColiInput &input, const IDCmfPosData *posData);
  bool testRay(IDColiResult &result, const IDColiInput &input);
  bool testRay(IDColiResult &result, const IDColiInput &input, const IDCmfPosData *posData);
  bool testSphere(IDColiResult &result, const IDColiInput &input, bool isWall);
  bool testSphere(IDColiResult &result, const IDColiInput &input, bool isWall, const IDCmfPosData *posData);
  bool testCapsule(IDColiResult &result, const IDColiInput &input, bool isWall);
  bool testCapsule(IDColiResult &result, const IDColiInput &input, bool isWall, const IDCmfPosData *posData);
  bool testMoveSphere(IDColiResult &result, const IDColiInput &input, bool isStop);
  bool testMoveCapsule(IDColiResult &result, const IDColiInput &input, bool isStop);
  bool testAaBb(IDColiResult &result, const IDColiInput &input);
  bool getAaBbPoliAaBb(IDColiResult &result, const IDColiInput &input);
  bool coliCallCheck(unknown020 function);
  bool coliCallResl(unknown020 function);
  bool coliMoveCallResl(unknown020 function, bool isStop);
};

static_assert(sizeof(IDColiGrandObj) == 0xc0, "");

class IDColiObjGrand : public IDColiObj {
public:
  IDColiObjGrand();
  ~IDColiObjGrand() override;
  void workClear();
  void update() override;
  void createGrand(mtl::ALLOC_HANDLE handle, const void *binary);
  void createGrandAdder(void *buffer, const void *binary);
  void createMemBinary();
  static int calcGrandBufferSize(const void *binary);
  void getGrandAABB(mm::Vec3 &max, mm::Vec3 &min) const;

  // Inferred helper: tests a line against the grand; original name unknown.
  bool unknown051(IDColiResult &result, const IDColiInput &input) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testLine(result, input);
  }

  // Inferred helper: tests a line against the grand placed by the position data; original name unknown.
  bool unknown051(IDColiResult &result, const IDColiInput &input, const IDCmfPosData *posData) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testLine(result, input, posData);
  }

  // Inferred helper: tests a ray against the grand; original name unknown.
  bool unknown052(IDColiResult &result, const IDColiInput &input) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testRay(result, input);
  }

  // Inferred helper: tests a ray against the grand placed by the position data; original name unknown.
  bool unknown052(IDColiResult &result, const IDColiInput &input, const IDCmfPosData *posData) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testRay(result, input, posData);
  }

  // Inferred helper: tests a sphere against the grand; original name unknown.
  bool unknown053(IDColiResult &result, const IDColiInput &input, bool isWall) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testSphere(result, input, isWall);
  }

  // Inferred helper: tests a sphere against the grand placed by the position data; original name unknown.
  bool unknown053(IDColiResult &result, const IDColiInput &input, bool isWall, const IDCmfPosData *posData) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testSphere(result, input, isWall, posData);
  }

  // Inferred helper: tests a capsule against the grand; original name unknown.
  bool unknown054(IDColiResult &result, const IDColiInput &input, bool isWall) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testCapsule(result, input, isWall);
  }

  // Inferred helper: tests a capsule against the grand placed by the position data; original name unknown.
  bool unknown054(IDColiResult &result, const IDColiInput &input, bool isWall, const IDCmfPosData *posData) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testCapsule(result, input, isWall, posData);
  }

  // Inferred helper: tests a moving sphere against the grand; original name unknown.
  bool unknown055(IDColiResult &result, const IDColiInput &input, bool isStop) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testMoveSphere(result, input, isStop);
  }

  // Inferred helper: tests a moving capsule against the grand; original name unknown.
  bool unknown056(IDColiResult &result, const IDColiInput &input, bool isStop) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testMoveCapsule(result, input, isStop);
  }

  // Inferred helper: tests an AABB against the grand; original name unknown.
  bool unknown034(IDColiResult &result, const IDColiInput &input) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.testAaBb(result, input);
  }

  // Inferred helper: gathers the AABB of the grand polygons in an AABB; original name unknown.
  bool unknown035(IDColiResult &result, const IDColiInput &input) {
    if (unknown1c & 0x80) {
      return false;
    }
    IDColiGrandObj object(&m_iDColiGrandWork);
    return object.getAaBbPoliAaBb(result, input);
  }

  IDColiGrandWork m_iDColiGrandWork; // Inferred role: work; original member name unknown.
};

static_assert(offsetof(IDColiObjGrand, m_iDColiGrandWork) == 0x50, "");
static_assert(sizeof(IDColiObjGrand) == 0x100, "");

class IDColiManager : public mm::mtl::PtrSingleton<IDColiManager> {
public:
  static int s_nDebIdx;
  static int s_nStkIdx;

  static ml::CriticalSection &getCriticalSection();

  IDColiManager(ml::Scn *scn, mtl::ALLOC_HANDLE handle, u32 size);
  ~IDColiManager() override;
  void update();
  void objUpdate();
  void addList(ColiLinkList<IDColiObj> &list, ColiLinkList<IDColiObj> &source, bool isSweep);
  void release();
  void delList(ColiLinkList<IDColiObj> &list, bool isSweep);
  void addDelUpdate();
  void consistentUpdate();
  void updateConsistentList(ColiLinkList<IDColiObj> &list);
  void tail();
  IDColiObj *createColiGrand(const void *binary);
  IDColiObj *createColiCharacter();
  IDColiObj *createColiPhantom();
  IDColiObj *createColiGrdChar();
  bool getGrandAABB(mm::Vec3 &max, mm::Vec3 &min) const;
  IDColiObj *getUseObject(ColiLinkList<IDColiObj> &list);
  void updateList(ColiLinkList<IDColiObj> &list);
  static void poolUpdate(void *object);
  int isGblId(u32 id);
  void setGblId(u32 id, bool isClear);
  void *getGblIdTbl();
  void openDebugWindow(ml::WinProc *window);
  void debugDrawCharacter(bool isDraw);
  void debugDrawGrand(bool isDraw);
  void debugDrawPhantom(bool isDraw);

  ColiLinkList<IDColiObj> unknown08[4]; // Inferred role: object lists; original member name unknown.
  ColiLinkList<IDColiObj> unknown48[2]; // Inferred role: ground objects waiting to be added; original member name unknown.
  ColiLinkList<IDColiObj> unknown68[2]; // Inferred role: characters waiting to be added; original member name unknown.
  ColiLinkList<IDColiObj> unknown88[2]; // Inferred role: phantoms waiting to be added; original member name unknown.
  ColiLinkList<IDColiObj> unknowna8[2]; // Inferred role: ground characters waiting to be added; original member name unknown.
  u8 _c8[0xd8 - 0xc8];
  IDColiTreeTop *unknownd8[2]; // Inferred role: tree tops; original member name unknown.
  u32 *m_gblIdTbl;
  u32 m_subNum;                     // Inferred role: sub num; named after the game accessor idcoli::IDColiAccMan::setSubNum.
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE; // Inferred role: memory handle; original member name unknown.
  IDColiMemHandleAllocator m_allocator;
};

static_assert(offsetof(IDColiManager, unknown08) == 0x8, "");
static_assert(offsetof(IDColiManager, m_ALLOC_HANDLE) == 0xf4, "");
static_assert(offsetof(IDColiManager, m_allocator) == 0xf8, "");
static_assert(sizeof(IDColiManager) == 0x108, "");
static_assert(offsetof(IDColiManager, unknown48) == 0x48, "");
static_assert(offsetof(IDColiManager, unknown68) == 0x68, "");
static_assert(offsetof(IDColiManager, unknown88) == 0x88, "");
static_assert(offsetof(IDColiManager, unknowna8) == 0xa8, "");
static_assert(offsetof(IDColiManager, unknownd8) == 0xd8, "");
static_assert(offsetof(IDColiManager, m_gblIdTbl) == 0xe8, "");

// Inferred role: tree list node of an IDColiObjBase followed by its owner (IDColiObjBase::m_iDColiTreeObj and unknown1c0); original type name unknown.
struct unknown031 {
  IDColiTreeObj m_iDColiTreeObj; // Inferred role: tree list node; original member name unknown.
  IDColiObjBase *unknown10;      // Inferred role: owner; original member name unknown.
};

static_assert(offsetof(unknown031, unknown10) == 0x10, "");
static_assert(sizeof(unknown031) == 0x18, "");

// Inferred role: cell range of one tree level; original type name unknown.
struct unknown032 {
  int unknown00; // Inferred role: current x; original member name unknown.
  int unknown04; // Inferred role: current z; original member name unknown.
  int unknown08; // Inferred role: start x; original member name unknown.
  int unknown0c; // Inferred role: start z; original member name unknown.
  int unknown10; // Inferred role: end x; original member name unknown.
  int unknown14; // Inferred role: end z; original member name unknown.
};

static_assert(sizeof(unknown032) == 0x18, "");

class IDColiUtilTreeAcc {
public:
  IDColiUtilTreeAcc(IDColiTreeTop *tree) : m_iDColiTreeTop(tree), unknown30(0) {}

  // Emitted after its first caller, IDColiDef::testLine. At 0x71008c81b8 the vectors use a 16-byte stride
  // while the grid and cell share a sign-extended level (asr x17, x11, #32). As in setupTreeList, inverse is a copy.
  void startTreeAaBbMode(const mm::Vec3 &max, const mm::Vec3 &min) {
    unknown30 = 0;
    int count = 0;
    mm::Vec3 localMax = max - m_iDColiTreeTop->unknown30;
    mm::Vec3 localMin = min - m_iDColiTreeTop->unknown30;
    for (s64 i = 4; i >= 0; i--) {
      int level = static_cast<int>(i);
      int grid = IDColiTreeTop::COLI_TBL_GRID[level];
      mm::Vec3 begin = localMin - m_iDColiTreeTop->unknowne0[i];
      mm::Vec3 end = localMax + m_iDColiTreeTop->unknowne0[i];
      mm::Vec3 inverse = m_iDColiTreeTop->unknown90[i];
      begin.x *= inverse.x;
      begin.z *= inverse.z;
      end.x *= inverse.x;
      end.z *= inverse.z;

      int startX = static_cast<int>(begin.x);
      int startZ = static_cast<int>(begin.z);
      int endX = static_cast<int>(end.x);
      int endZ = static_cast<int>(end.z);
      unknown032 &cell = unknown34[level];
      if (endX >= 0 && endZ >= 0 && startX < grid && startZ < grid) {
        endX = endX < grid ? endX : grid - 1;
        endZ = endZ < grid ? endZ : grid - 1;
        startX = startX < 0 ? 0 : startX;
        startZ = startZ < 0 ? 0 : startZ;
        count++;
      } else {
        startX = 1;
        startZ = 1;
        endX = 0;
        endZ = 0;
      }
      cell.unknown00 = startX;
      cell.unknown04 = startZ;
      cell.unknown08 = startX;
      cell.unknown0c = startZ;
      cell.unknown10 = endX;
      cell.unknown14 = endZ;
    }
    if (count == 0) {
      unknown30 = 5;
    }
  }

  // Inferred helper: returns the object list of the next cell in range, or nullptr at the end; original name unknown.
  ColiLinkList<IDColiTreeObj> *unknown033() {
    for (; unknown30 < 5; unknown30++) {
      unknown032 &cell = unknown34[unknown30];
      for (; cell.unknown04 <= cell.unknown14; cell.unknown04++) {
        if (cell.unknown00 <= cell.unknown10) {
          int x = cell.unknown00++;
          return m_iDColiTreeTop->getObjList(x, cell.unknown04, unknown30);
        }
        cell.unknown00 = cell.unknown08;
      }
      cell.unknown04 = cell.unknown0c;
    }
    return nullptr;
  }

  IDColiTreeTop *m_iDColiTreeTop; // Inferred role: tree top; original member name unknown.
  u8 _08[0x30 - 0x08];
  int unknown30;           // Inferred role: current level; original member name unknown.
  unknown032 unknown34[5]; // Inferred role: cell range per level; original member name unknown.
};

static_assert(offsetof(IDColiUtilTreeAcc, unknown30) == 0x30, "");
static_assert(offsetof(IDColiUtilTreeAcc, unknown34) == 0x34, "");
static_assert(sizeof(IDColiUtilTreeAcc) == 0xb0, "");

class IDColiDef {
public:
  IDColiDef();
  bool testLine(const mm::Vec3 &start, const mm::Vec3 &end);
  bool testRay(const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength);
  bool testSphere(const mm::Vec3 &center, f32 radius);
  bool testCapsule(const mm::Vec3 &start, const mm::Vec3 &end, f32 radius);
  bool testAaBb(const mm::Vec3 &max, const mm::Vec3 &min);
  bool testCharColiObj(IDColiObj *object, f32 range);
  bool getAaBbPoliAaBb(mm::Vec3 &max, mm::Vec3 &min, const mm::Vec3 &inputMax, const mm::Vec3 &inputMin);

  bool unknown00;                   // Inferred role: test the character objects; original member name unknown.
  bool unknown01;                   // Inferred role: test the ground objects; original member name unknown.
  bool unknown02;                   // Inferred role: test the ground character objects; original member name unknown.
  f32 unknown04;                    // Inferred role: squared range of the inputs; original member name unknown.
  IDColiCallBack *m_iDColiCallBack; // Inferred role: callback; original member name unknown.
  IDColiResult unknown10;           // Inferred role: collision result; original member name unknown.
};

static_assert(offsetof(IDColiDef, unknown04) == 0x4, "");
static_assert(offsetof(IDColiDef, m_iDColiCallBack) == 0x8, "");
static_assert(offsetof(IDColiDef, unknown10) == 0x10, "");
static_assert(sizeof(IDColiDef) == 0x120, "");

class IDColiPhantom {
public:
  IDColiPhantom();
  bool testLine(const mm::Vec3 &start, const mm::Vec3 &end);
  bool testRay(const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength);
  bool testSphere(const mm::Vec3 &center, f32 radius);
  bool testCapsule(const mm::Vec3 &start, const mm::Vec3 &end, f32 radius);
  bool testCharColiObj(IDColiObj *object, f32 range);
  bool testPhantomColiObj(IDColiObj *object, f32 range);

  bool unknown00;                   // Inferred role: unknown, initialized like IDColiDef::unknown00; original member name unknown.
  bool unknown01;                   // Inferred role: unknown, initialized like IDColiDef::unknown01; original member name unknown.
  bool unknown02;                   // Inferred role: unknown, initialized like IDColiDef::unknown02; original member name unknown.
  f32 unknown04;                    // Inferred role: squared range of the inputs; original member name unknown.
  IDColiCallBack *m_iDColiCallBack; // Inferred role: callback; original member name unknown.
  IDColiResult unknown10;           // Inferred role: collision result; original member name unknown.
};

static_assert(offsetof(IDColiPhantom, unknown04) == 0x4, "");
static_assert(offsetof(IDColiPhantom, m_iDColiCallBack) == 0x8, "");
static_assert(offsetof(IDColiPhantom, unknown10) == 0x10, "");
static_assert(sizeof(IDColiPhantom) == 0x120, "");

class IDColiCheckObj {
public:
  IDColiCheckObj();
  bool testLine(const IDColiObj *object, const mm::Vec3 &start, const mm::Vec3 &end);
  bool testRay(const IDColiObj *object, const mm::Vec3 &start, const mm::Vec3 &direction, f32 length, f32 backLength);
  bool testSphere(const IDColiObj *object, const mm::Vec3 &center, f32 radius);
  bool testCapsule(const IDColiObj *object, const mm::Vec3 &start, const mm::Vec3 &end, f32 radius);

  bool unknown00;                   // Inferred role: unknown, initialized like IDColiDef::unknown00; original member name unknown.
  bool unknown01;                   // Inferred role: unknown, initialized like IDColiDef::unknown01; original member name unknown.
  bool unknown02;                   // Inferred role: unknown, initialized like IDColiDef::unknown02; original member name unknown.
  f32 unknown04;                    // Inferred role: squared range of the inputs; original member name unknown.
  IDColiCallBack *m_iDColiCallBack; // Inferred role: callback; original member name unknown.
  IDColiResult unknown10;           // Inferred role: collision result; original member name unknown.
};

static_assert(offsetof(IDColiCheckObj, unknown04) == 0x4, "");
static_assert(offsetof(IDColiCheckObj, m_iDColiCallBack) == 0x8, "");
static_assert(offsetof(IDColiCheckObj, unknown10) == 0x10, "");
static_assert(sizeof(IDColiCheckObj) == 0x120, "");

class IDColiMove : public IDColiDef {
public:
  // Inferred role: horizontal direction of a wall hit; original member names unknown.
  struct wrlResTempVec {
    f32 unknown00; // Inferred role: x; original member name unknown.
    f32 unknown04; // Inferred role: z; original member name unknown.
  };

  static const f32 s_fBaseWallDot;   // Name from the game symbol _ZN6idcoli10IDColiMove14s_fBaseWallDotE; also in torna and xc1de.
  static const f32 s_fLandingAngle;  // Name from the game symbol _ZN6idcoli10IDColiMove15s_fLandingAngleE; also in torna and xc1de.
  static const f32 s_fLandingVecChk; // Name from the game symbol _ZN6idcoli10IDColiMove16s_fLandingVecChkE; also in torna and xc1de.

  IDColiMove();
  void setShapeParms(f32 radius, f32 height);
  void setAngle(f32 angle);
  void setFloor(f32 floor);
  void setDown(f32 down);
  void setAccuracy(bool accuracy);
  bool moveColi(const mm::Vec3 &position, const mm::Vec3 &move);
  void setupParms(const mm::Vec3 &move);
  void calcCheckParams(const mm::Vec3 &move);
  bool testWallCheck();
  void calcColiBaseParms(wrlResTempVec *wallVec);
  void calcDownVec();
  bool testVecYCheck(const mm::Vec3 &vector);
  bool testVecYObject(const mm::Vec3 &vector, ColiCheckType type);
  bool testWallObject(bool isGrandCheck, bool isObjectCheck, bool isWallCheck, ColiCheckType type);
  void calcColiYVecParms(f32 y);
  bool calcAABBCheck();
  bool moveColi(IDColiObj *object, const mm::Vec3 &move);
  bool moveDataColi();
  bool moveDefColi();
  void setupBaseColiParam();
  void calcColiShapeParms();
  bool calcColiStateParams();
  bool calcWallHitChkVec(const mm::Vec3 &normal, const mm::Vec3 &position, wrlResTempVec *wallVec);
  void calcVecDeceleration(f32 &value, mm::Vec3 vector);
  bool calcColiSubShapeParms();
  // Inferred helper: sets or clears a bit of the attr word of the moved object; original name unknown.
  void unknown910(u32 bit, u32 isSet);

  int unknown120; // Inferred role: wall direction count; original member name unknown.
  u32 unknown124; // Inferred role: hit count of the vertical test; original member name unknown.
  u8 _128[0x130 - 0x128];
  mm::Vec3 unknown130; // Inferred role: moved distance; original member name unknown.
  mm::Vec3 unknown140; // Inferred role: move vector; original member name unknown.
  mm::Vec3 unknown150; // Inferred role: shape position; original member name unknown.
  mm::Vec3 unknown160; // Inferred role: shape end position; original member name unknown.
  mm::Vec3 unknown170; // Inferred role: base position; original member name unknown.
  mm::Vec3 unknown180; // Inferred role: shape vector; original member name unknown.
  mm::Vec3 unknown190; // Inferred role: step vector; original member name unknown.
  mm::Vec3 unknown1a0; // Inferred role: deceleration axis; original member name unknown.
  f32 unknown1b0;      // Inferred role: half move length; original member name unknown.
  f32 unknown1b4;      // Inferred role: step length; original member name unknown.
  f32 unknown1b8;      // Inferred role: radius; original member name unknown.
  f32 unknown1bc;      // Inferred role: height; original member name unknown.
  f32 m_angle;
  f32 m_floor;
  f32 m_down;
  f32 unknown1cc;                 // Inferred role: squared radius; original member name unknown.
  f32 unknown1d0;                 // Inferred role: cosine of the landing angle; original member name unknown.
  f32 unknown1d4;                 // Inferred role: top height; original member name unknown.
  f32 unknown1d8;                 // Inferred role: vertical test length; original member name unknown.
  int unknown1dc;                 // Inferred role: step count; original member name unknown.
  IDColiObjChar *m_iDColiObjChar; // Inferred role: moved object; original member name unknown.
  bool unknown1e8;                // Inferred role: wall hit; original member name unknown.
  bool unknown1e9;                // Inferred role: unknown flag; original member name unknown.
  bool unknown1ea;                // Inferred role: the shape is a capsule; original member name unknown.
  bool unknown1eb;                // Inferred role: landing; original member name unknown.
  bool unknown1ec;                // Inferred role: ground hit; original member name unknown.
  bool m_accuracy;
  bool unknown1ee; // Inferred role: ceiling hit; original member name unknown.
  bool unknown1ef; // Inferred role: subdivide the next move more; original member name unknown.
  bool unknown1f0; // Inferred role: hit right below; original member name unknown.
  bool unknown1f1; // Inferred role: state test running; original member name unknown.
  bool unknown1f2; // Inferred role: hit on a slope; original member name unknown.
  bool unknown1f3; // Inferred role: deceleration enabled; original member name unknown.
  bool unknown1f4; // Inferred role: stuck in a wall; original member name unknown.
  bool unknown1f5; // Inferred role: moving on the ground; original member name unknown.
};

static_assert(offsetof(IDColiMove, unknown120) == 0x120, "");
static_assert(offsetof(IDColiMove, unknown124) == 0x124, "");
static_assert(offsetof(IDColiMove, unknown130) == 0x130, "");
static_assert(offsetof(IDColiMove, unknown1a0) == 0x1a0, "");
static_assert(offsetof(IDColiMove, unknown1b8) == 0x1b8, "");
static_assert(offsetof(IDColiMove, m_angle) == 0x1c0, "");
static_assert(offsetof(IDColiMove, m_down) == 0x1c8, "");
static_assert(offsetof(IDColiMove, unknown1dc) == 0x1dc, "");
static_assert(offsetof(IDColiMove, m_iDColiObjChar) == 0x1e0, "");
static_assert(offsetof(IDColiMove, m_accuracy) == 0x1ed, "");
static_assert(offsetof(IDColiMove, unknown1f3) == 0x1f3, "");
static_assert(offsetof(IDColiMove, unknown1f5) == 0x1f5, "");
static_assert(sizeof(IDColiMove) == 0x200, "");

class IDColiAccMan {
public:
  IDColiAccMan();
  IDColiObj *createColiGrand(const void *binary);
  IDColiObj *createColiCharacter();
  IDColiObj *createColiPhantom();
  bool getGrandAABB(mm::Vec3 &max, mm::Vec3 &min) const;
  int isGblId(u32 id);
  void setGblId(u32 id, bool isClear);
  void *getGblIdTbl();
  void setSubNum(u32 num);
  void openDebugWindow(ml::WinProc *window);
  void debugDrawCharacter(bool isDraw);
  void debugDrawGrand(bool isDraw);
  void debugDrawPhantom(bool isDraw);

  u8 _00[0x08 - 0x00];
};

class IDColiPartsMoveGrand {
public:
  IDColiPartsMoveGrand(IDColiGrdMoveObj *moveObj) : m_moveObj(moveObj) {}
  ~IDColiPartsMoveGrand() {}
  const char *getName() const;
  void setMatrix(const mm::Mat44 &matrix);
  void setUserData(void *userData);
  void *getUserData();
  u16 getID() const;

  IDColiGrdMoveObj *m_moveObj;
};

class IDColiParmsGrand {
public:
  IDColiParmsGrand(IDColiObj *object);
  int getMoveMax() const;
  IDColiPartsMoveGrand getMoveObj(u32 index);
  int getMoveObjIdx(const char *name);

  IDColiGrandWork *m_work;
};

class IDColiParmsBase {
public:
  IDColiParmsBase(IDColiObj *object);
  void setPriority(int priority);
  int getPriority() const;
  void setUserData(void *userData);
  void *getUserData();
  bool isAttr(ColiAtrr attribute) const;
  bool isState(ColiState state) const;
  void setState(ColiState state);
  void clearState(ColiState state);
  void setMaterialBit(u32 bit);
  u32 getMaterialBit() const;
  unknown250 *getMaterialData();
  void setOffMaterialBit(u32 bit);
  u32 getOffMaterialBit() const;
  void setMatrix(const mm::Mat44 &matrix);
  const mm::Mat44 &getMatrix() const;
  const mm::Vec3 &getMax() const;
  const mm::Vec3 &getMin() const;
  void setInstantlyMatrix(const mm::Mat44 &matrix);

  IDColiObjBase *m_object;
};

class IDColiParmsCharacter : public IDColiParmsBase {
public:
  IDColiParmsCharacter(IDColiObj *object);
  void createSphere(f32 radius);
  void createCapsule(f32 height, f32 radius, bool isRotate);
  void createBox(const mm::Vec3 &size, bool isRotate);
  void createCharacter(f32 height, f32 radius);
  void createData(const void *binary);
  void setAdsorption(f32 adsorption);
  f32 getAdsorption() const;

  IDColiObjChar *m_character;
};

class IDColiParmsBone {
public:
  IDColiParmsBone(IDColiObj *object);
  int getBoneMax() const;
  const char *getBoneName(int index) const;
  int getBoneIdx(const char *name);
  void setBoneMatrix(int index, const mm::Mat44 &matrix);
  const mm::Mat44 &getBoneMatrix(int index) const;
  mm::Mat44 *getBoneMatrixTbl();

  IDColiObjData *m_data;
};

class IDColiParmsPhantom : public IDColiParmsBase {
public:
  IDColiParmsPhantom(IDColiObj *object);
  void createSphere(f32 radius);
  void createCapsule(f32 height, f32 radius);
  void createBox(const mm::Vec3 &size);
  void createCharacter(f32 height, f32 radius);
  void createData(const void *binary);

  IDColiObjPhantom *m_phantom;
};

} // namespace idcoli
