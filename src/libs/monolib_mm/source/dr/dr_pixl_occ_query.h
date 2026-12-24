#pragma once
#include <stddef.h>

#include "grlib/cglib_occlusion_query.h"
#include "types.h"

namespace mm {
struct Mat44;
struct Vec3;
} // namespace mm

namespace ml {
class DrMan;
class DrPixlMan;
class DrResQueryAcc;
class DrShdDataList;
class DrShdDataObj;

struct DrResQueryObj {
  u32 getOccZPassCount();
  DrResQueryObj();
  ~DrResQueryObj();
  bool update();
  void begin();
  void end();

  DrResQueryObj *unknown00;                         // Inferred role: next; original member name unknown.
  DrResQueryObj *unknown08;                         // Inferred role: prev; original member name unknown.
  grlib::CGLibOcclusionQuery m_cGLibOcclusionQuery; // Inferred role: query; original member name unknown.
  // Inferred role: the query pointer of the user (DrResUseQueryObj or DrResQueryAcc), cleared when the query is taken back; original member name unknown.
  DrResQueryObj **unknown28;
  DrResQueryObj *unknown30; // Inferred role: sub next; original member name unknown.
  u32 unknown38;            // Inferred role: flags; original member name unknown.
};

static_assert(offsetof(DrResQueryObj, m_cGLibOcclusionQuery) == 0x10, "");
static_assert(offsetof(DrResQueryObj, unknown28) == 0x28, "");
static_assert(offsetof(DrResQueryObj, unknown38) == 0x38, "");

class DrPixlOccQuery {
public:
  struct unknown001 {
    DrResQueryObj *unknown00; // Inferred role: first free query object; original member name unknown.
    DrResQueryObj *unknown08; // Inferred role: last free query object; original member name unknown.
    DrResQueryObj *unknown10; // Inferred role: first used query object; original member name unknown.
    DrResQueryObj *unknown18; // Inferred role: last used query object; original member name unknown.
    DrResQueryObj *unknown20; // Inferred role: query object array; original member name unknown.
    s32 unknown28;            // Inferred role: used query object count; original member name unknown.
    s32 unknown2c;            // Inferred role: free query object count; original member name unknown.
    s32 unknown30;            // Inferred role: query object capacity; original member name unknown.

    // Inferred; the game's destructor of DrPixlOccQuery (0x710084cb28) runs the destroy loop and the clear twice, once from its body and once for this member.
    ~unknown001() { unknown002(); }

    // Inferred role: destroys the query objects and empties the pool; original name unknown.
    void unknown002() {
      for (s32 i = 0; i < unknown30; i++) {
        unknown20[i].~DrResQueryObj();
      }
      unknown30 = 0;
      unknown2c = 0;
      unknown28 = 0;
      unknown20 = nullptr;
      unknown18 = nullptr;
      unknown10 = nullptr;
      unknown08 = nullptr;
      unknown00 = nullptr;
    }
  };

  DrPixlOccQuery(DrMan *man, DrPixlMan *pixlMan);
  ~DrPixlOccQuery();
  DrResQueryObj *createObj();
  void begin();
  void end();
  void releaseObj(DrResQueryObj *obj);
  void update();
  void occRenderAABB(DrResQueryAcc *acc, const mm::Vec3 &center, const mm::Vec3 &size);
  void occRenderPosAABB(DrResQueryAcc *acc, const mm::Mat44 &matrix, const mm::Vec3 &center, const mm::Vec3 &size);
  void occRenderPosAABB(DrResQueryAcc *acc, const mm::Mat44 *matrices, const u32 *bits, int count);

  // Inferred role: the query of a user, taken from the pool the first time; original name unknown.
  DrResQueryObj *unknown003(DrResQueryObj *&query) {
    DrResQueryObj *obj = query;
    if (obj == nullptr) {
      obj = createObj();
      if (obj != nullptr) {
        query = obj;
        obj->unknown28 = &query;
      }
    }
    return obj;
  }

  DrMan *unknown00;               // Inferred role: owner; original member name unknown.
  DrPixlMan *unknown08;           // Inferred role: pixl man; original member name unknown.
  DrShdDataList *m_drShdDataList; // Inferred role: shader data list; original member name unknown.
  DrShdDataObj *m_drShdDataObj;   // Inferred role: occlusion box shader; original member name unknown.
  u32 unknown20;                  // Inferred role: OCC_TYPE declaration offset; original member name unknown.
  s32 unknown24;                  // Inferred role: post uniform block offset; original member name unknown.
  u32 unknown28;                  // Inferred role: query state; original member name unknown.
  u8 _2c[0x40 - 0x2c];
  void *unknown40;      // Inferred role: query object buffer; original member name unknown.
  unknown001 unknown48; // Inferred role: query object pool; original member name unknown.
};

static_assert(offsetof(DrPixlOccQuery, m_drShdDataList) == 0x10, "");
static_assert(offsetof(DrPixlOccQuery, m_drShdDataObj) == 0x18, "");
static_assert(offsetof(DrPixlOccQuery, unknown24) == 0x24, "");
static_assert(offsetof(DrPixlOccQuery, unknown28) == 0x28, "");
static_assert(offsetof(DrPixlOccQuery, unknown48) == 0x48, "");
static_assert(offsetof(DrPixlOccQuery, unknown48) + offsetof(DrPixlOccQuery::unknown001, unknown18) == 0x60, "");
static_assert(offsetof(DrPixlOccQuery, unknown48) + offsetof(DrPixlOccQuery::unknown001, unknown28) == 0x70, "");
static_assert(offsetof(DrPixlOccQuery, unknown48) + offsetof(DrPixlOccQuery::unknown001, unknown2c) == 0x74, "");
static_assert(offsetof(DrPixlOccQuery, unknown48) + offsetof(DrPixlOccQuery::unknown001, unknown30) == 0x78, "");

} // namespace ml
