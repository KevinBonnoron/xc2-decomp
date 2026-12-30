#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "wnd/wnd_array-inl.h"
#include "wnd/wnd_shape.h"

namespace wnd {

struct ResWind {
  // Inferred role: area shape; original type name unknown. buildWorld passes +0x04 to SphereShape and +0x10 to BoxShape.
  struct unknown001 {
    u32 unknown00; // Inferred role: shape type; original member name unknown.
    f32 unknown04; // Inferred role: sphere radius; original member name unknown.
    u8 _08[0x10 - 0x08];
    mm::Vec3 unknown10; // Inferred role: box extent; original member name unknown.
  };

  // Inferred role: area wind; original type name unknown. WindManager::buildWorld (0x71001af680) indexes
  // the table at +0x20 with a 0x40 stride and passes the transform at +0x10 to AreaWind.
  struct unknown002 {
    u32 unknown00; // Inferred role: compound wind index; original member name unknown.
    u8 _04[0x10 - 0x04];
    Transform m_transform;       // Inferred role: area transform; original member name unknown.
    const unknown001 *unknown30; // Inferred role: area shape; original member name unknown.
    f32 unknown38;               // Role unknown, copied to AreaWindCreateInfo; original member name unknown.
    u8 _3c[0x40 - 0x3c];
  };

  ResWind() : unknown20{nullptr, 0} {}

  mm::Vec3 unknown00;          // Inferred role: min; original member name unknown.
  mm::Vec3 unknown10;          // Inferred role: max; original member name unknown.
  Array<unknown002> unknown20; // Inferred role: area winds; original member name unknown.
};

static_assert(offsetof(ResWind::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(ResWind::unknown001, unknown10) == 0x10, "");
static_assert(offsetof(ResWind::unknown002, m_transform) == 0x10, "");
static_assert(offsetof(ResWind::unknown002, unknown30) == 0x30, "");
static_assert(offsetof(ResWind::unknown002, unknown38) == 0x38, "");
static_assert(sizeof(ResWind::unknown002) == 0x40, "");
static_assert(offsetof(Array<ResWind::unknown002>, m_size) == 0x08, "");
static_assert(offsetof(ResWind, unknown20) == 0x20, "");
static_assert(sizeof(ResWind) == 0x30, "");

} // namespace wnd

namespace fw {

class ReferenceFrame;
class WindProbe;

class DynamicWindResource : public mm::mtl::ReferenceObject {
public:
  DynamicWindResource();
  ~DynamicWindResource();

  wnd::ResWind m_resWind; // Inferred role: res wind; original member name unknown.
};

static_assert(sizeof(DynamicWindResource) == 0x40, "");

class WindFactory {
public:
  static void generateImpluse(const mm::Vec3 &position, f32 radius, f32 param3, f32 param4, f32 param5);
  static WindProbe *createProbe(u32 group, f32 radius, mm::mtl::IntrusivePtr<ReferenceFrame> frame, bool isFollowFrame);
  static mm::mtl::IntrusivePtr<DynamicWindResource> createWindResource(const mm::Vec3 &min, const mm::Vec3 &max);
};

} // namespace fw
