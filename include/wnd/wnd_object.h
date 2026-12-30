#pragma once
#include <stddef.h>

#include "mm/mm_std_base.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "wnd/wnd_shape.h"

namespace wnd {

struct ResConpoundWind;

// ObjectType values passed to WindObject: LocalWind passes 0, WindProbe 1 and AreaWind 2; the original
// enumerator names are unknown.
enum ObjectType {
  OBJECT_TYPE_UNKNOWN_0 = 0,
  OBJECT_TYPE_UNKNOWN_1 = 1,
  OBJECT_TYPE_UNKNOWN_2 = 2,
};

// Value of WindObject::m_filter, named by the assertion "m_filter == FILTER_DYNAMIC" that fw::WindProbe::update (0x71001b02d4) inlines; the enumeration name is unknown.
// wnd::BroadPhazeOctree only refreshes the proxy of the probes that have it.
enum {
  FILTER_DYNAMIC = 1,
};

// Member names come from the assertions of WindObject::WindObject ("info.pTransform", "info.pShape").
// The game stores the members of the derived create infos from 0x14 on, so this prefix is 4-byte packed.
#pragma pack(push, 4)
struct WindObjectCreateInfo {
  const Transform *pTransform;
  Shape *pShape;
  u32 unknown10; // Role unknown; original member name unknown.
};
#pragma pack(pop)

static_assert(offsetof(WindObjectCreateInfo, pShape) == 0x08, "");
static_assert(offsetof(WindObjectCreateInfo, unknown10) == 0x10, "");
static_assert(sizeof(WindObjectCreateInfo) == 0x14, "");

struct ProbeCreateInfo : WindObjectCreateInfo {
  u32 unknown14; // Role unknown; original member name unknown.
};

static_assert(offsetof(ProbeCreateInfo, unknown14) == 0x14, "");
static_assert(sizeof(ProbeCreateInfo) == 0x18, "");

struct LocalWindCreateInfo : WindObjectCreateInfo {
  f32 unknown14; // Inferred role: power; original member name unknown.
  f32 unknown18; // Inferred role: minimum distance; original member name unknown.
  f32 unknown1c; // Inferred role: maximum distance; original member name unknown.
};

static_assert(offsetof(LocalWindCreateInfo, unknown14) == 0x14, "");

static_assert(offsetof(LocalWindCreateInfo, unknown18) == 0x18, "");
static_assert(offsetof(LocalWindCreateInfo, unknown1c) == 0x1c, "");
static_assert(sizeof(LocalWindCreateInfo) == 0x20, "");

struct AreaWindCreateInfo : WindObjectCreateInfo {
  // WindManager::buildWorld (0x71001af670) clears the base and resource pointer and sets +0x20 to 0.5f.
  AreaWindCreateInfo() : WindObjectCreateInfo(), m_pResWind(nullptr), unknown20(0.5f) {}

  u32 unknown14;                     // Role and original member name unknown.
  const ResConpoundWind *m_pResWind; // Inferred role: wind resource, named by the assertion of AreaWind::AreaWind.
  f32 unknown20;                     // Role and original member name unknown.
};

static_assert(offsetof(AreaWindCreateInfo, m_pResWind) == 0x18, "");
static_assert(offsetof(AreaWindCreateInfo, unknown20) == 0x20, "");
static_assert(sizeof(AreaWindCreateInfo) == 0x28, "");

class WindObject;
class BroadPhazeProxy;

// Inferred helper: intrusive list node that holds the object it belongs to, used by the lists that only receive
// nodes and need the object back (WindWorld::delayErace); the original name is unknown.
template <typename T> class unknown003 : public mm::mtl::IntrusiveListNodeBase {
public:
  T *unknown10;
};

static_assert(sizeof(unknown003<WindObject>) == 0x18, "");

class WindObject : public mm::mtl::ReferenceObject, public mm::mtl::IntrusiveListNodeBase {
public:
  WindObject(ObjectType type, const WindObjectCreateInfo &info);
  virtual ~WindObject();

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: moves the object. Inlined into fw::WindProbe::update (0x71001b02d4), which passes line 69 of this header to the assertion; bit 0 of unknown68 asks the broad phase for an update.
  // Forms tried there (88 instructions): written in update (90), a helper with the assertion only (90), with the assertion and the copy (91), with the flag set before the copy
  // (88, other order).
  void setTransform(const Transform &transform) {
#line 69
    MM_ASSERT(m_filter == FILTER_DYNAMIC);
    unknown30 = transform;
    unknown68 |= 1;
  }

  ObjectType unknown20;             // Inferred role: object type; original member name unknown.
  Transform unknown30;              // Inferred role: transform, passed to Shape::calcAABB; original member name unknown.
  Shape *m_pShape;                  // Inferred role: shape, named by the assertion of wnd_broad_phaze_interface.h.
  u32 m_filter;                     // Copied from WindObjectCreateInfo::unknown10; named by the assertion of setTransform.
  BroadPhazeProxy *m_pProxy;        // Inferred role: broad phase proxy, named by the assertion of wnd_object.cpp.
  u32 unknown68;                    // Role and original member name unknown.
  unknown003<WindObject> unknown70; // Inferred role: node of the delayed erase list; original member name unknown.
};

static_assert(offsetof(WindObject, unknown20) == 0x20, "");
static_assert(offsetof(WindObject, unknown30) == 0x30, "");
static_assert(offsetof(WindObject, m_pShape) == 0x50, "");
static_assert(offsetof(WindObject, m_filter) == 0x58, "");
static_assert(offsetof(WindObject, m_pProxy) == 0x60, "");
static_assert(offsetof(WindObject, unknown68) == 0x68, "");
static_assert(offsetof(WindObject, unknown70) == 0x70, "");
static_assert(sizeof(WindObject) == 0x90, "");
// LocalWind and WindProbe reuse WindObject's tail padding and start their own members at 0x88;
// AreaWind's 16-byte-aligned ConpoundWind member starts at 0x90.

} // namespace wnd
