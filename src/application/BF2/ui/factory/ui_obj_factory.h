#pragma once
#include <stddef.h>

#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace ui {

class UIBuildInfo;
class UIGroup;
class UIResource;

class UIObjFactory : public mm::mtl::PtrSingleton<UIObjFactory> {
public:
  struct PreloadResource {
    UIBuildInfo *unknown00; // Inferred role: build info; original member name unknown.
    UIResource *unknown08;  // Inferred role: resource; original member name unknown.
  };

  // Built on the stack by UIManager::createLayer (1.0.0: 0x71006f1710), which stores the group at 0, the priority at 1,
  // the layer at 2, the resource type at 4, a UIGroup pointer at 8 and the object name at 0x10 before calling order().
  struct OrderParam {
    u8 unknown00;  // Inferred role: group; original member name unknown.
    u8 unknown01;  // Inferred role: priority; original member name unknown.
    u16 unknown02; // Inferred role: layer; original member name unknown.
    u16 unknown04; // Inferred role: resource type; original member name unknown.
    u8 _06[0x08 - 0x06];
    UIGroup *m_uiGroup;    // Named after the game type (decision 58): the only UIGroup member of the class.
    const char *unknown10; // Inferred role: object name; original member name unknown.
  };

  struct OrderInfo {
    u8 unknown00;  // Inferred role: group; original member name unknown.
    u8 unknown01;  // Inferred role: priority; original member name unknown.
    u16 unknown02; // Inferred role: layer; original member name unknown.
    u8 _04[0x08 - 0x04];
    UIGroup *unknown08;     // Inferred role: group; original member name unknown.
    const char *unknown10;  // Inferred role: object name; original member name unknown.
    UIBuildInfo *unknown18; // Inferred role: build info; original member name unknown.
    UIResource *unknown20;  // Inferred role: resource; original member name unknown.
    // unknown28 is the bool at 0x28; the seven bytes after it are padding. order() copies the last 7 bytes from the
    // position pointer, which clang only does for padding (1.0.0: 0x71006d4df8).
    bool unknown28; // Inferred role: preloaded; original member name unknown.
  };

  UIObjFactory();
  virtual ~UIObjFactory();

  void order(const OrderParam &param);
  void registPreloadResource(u32 type, const char *name);
  void releasePreloadResource(const char *name);
  bool getPreloadResource(const char *name, PreloadResource &resource);
  bool isLoading() const;
  void update(const fw::UpdateInfo &info);
  void createRootObject(OrderInfo &info);
  void setupObjectInput(u32 id, const OrderInfo &info);

  mm::mtl::Vector<OrderInfo> unknown08;               // Inferred role: orders; original member name unknown.
  mm::mtl::FixedVector<PreloadResource, 8> unknown30; // Inferred role: preload resources; original member name unknown.
};

static_assert(sizeof(UIObjFactory::PreloadResource) == 0x10, "");
static_assert(sizeof(UIObjFactory::OrderParam) == 0x18, "");
static_assert(offsetof(UIObjFactory::OrderParam, unknown00) == 0x0, "");
static_assert(offsetof(UIObjFactory::OrderParam, unknown01) == 0x1, "");
static_assert(offsetof(UIObjFactory::OrderParam, unknown02) == 0x2, "");
static_assert(offsetof(UIObjFactory::OrderParam, unknown04) == 0x4, "");
static_assert(offsetof(UIObjFactory::OrderParam, m_uiGroup) == 0x8, "");
static_assert(offsetof(UIObjFactory::OrderParam, unknown10) == 0x10, "");
static_assert(sizeof(UIObjFactory::OrderInfo) == 0x30, "");
static_assert(offsetof(UIObjFactory, unknown08) == 0x08, "");
static_assert(offsetof(UIObjFactory, unknown30) == 0x30, "");
static_assert(offsetof(UIObjFactory, unknown30) + sizeof(mm::mtl::FixedVector<UIObjFactory::PreloadResource, 8>) == 0xb8, "");
static_assert(sizeof(UIObjFactory) == 0xb8, "");

} // namespace ui
