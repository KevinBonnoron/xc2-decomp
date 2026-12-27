#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"

namespace ml {
class Scn;
class ScnObjModel;
} // namespace ml

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

class ReferenceFrame;

// Inferred role: element of the per-layer lists of ModelManager, shared by ModelObject and VisibleObject; original name unknown.
// Evidence: ModelObject::~ModelObject and changeLayer, VisibleObject::create, ~VisibleObject and changeLayer link the node at +0x10
// into the same ModelManager::unknown18[layer] list (1.0.0: 0x710018e8c8, 0x710018ea8c, 0x710018ec10, 0x710018ed70, 0x710018eeec),
// ModelManager::update calls the virtual at +0x10 of each node (0x710018e530), and both vtables (0x1178ec8, 0x1178ef0) are 0x28
// bytes: two header words, the destructor pair and update. The node is the untyped base: with IntrusiveListNode<unknown083> ModelObject::changeLayer has 66 instructions against 69.
class unknown083 : public mm::mtl::ReferenceObject, public mm::mtl::IntrusiveListNodeBase {
public:
  virtual void update() = 0;
};

static_assert(sizeof(unknown083) == 0x20, "");

class ModelObject : public unknown083 {
public:
  // GfComModel::setup (0x71005302f8) initializes the block at sp+8. ModelObject::create (0x710018e764) reads the scene, layer and scale, then passes the data, name and view to createMdl.
  struct ModelSetup {
    ml::Scn *m_scn;
    const void *unknown08; // Inferred role: model data; original name unknown.
    const char *unknown10; // Inferred role: asset name; original name unknown.
    const char *unknown18; // Inferred role: name override; original name unknown.
    u32 unknown20;         // Inferred role: view; original name unknown.
    u8 unknown24[2];       // Role and original name unknown.
    bool unknown26;        // Inferred role: suppress initial scale; original name unknown.
    s32 unknown28;         // Role and original name unknown.
    u32 unknown2c;         // Inferred role: layer; original name unknown.
    f32 unknown30;         // Inferred role: scale; original name unknown.

    ModelSetup() : m_scn(nullptr), unknown08(nullptr), unknown10(nullptr), unknown18(nullptr), unknown20(0), unknown24(), unknown26(false), unknown28(-1), unknown2c(0), unknown30(1.0f) {}
  };

  static ModelObject *create(mm::mtl::IAllocator *allocator, const ModelSetup &setup);
  ModelObject();
  virtual ~ModelObject();
  virtual void update();
  void setup();
  void changeLayer(u32 layer);
  bool isRender() const;
  ml::ScnObjModel *getInterface();
  void setActive(bool isActive);
  bool isActive() const;
  void setAddOffsetPos(const mm::Vec3 &offset);
  void setScale(f32 scale);

  mm::mtl::IAllocator *unknown20; // Inferred role: allocator; original member name unknown.
  ml::Scn *unknown28;             // Inferred role: scn; original member name unknown.
  ml::ScnObjModel *m_interface;
  u32 unknown38; // Inferred role: layer; original member name unknown.
  bool m_active;
  bool unknown3d; // Inferred role: offset dirty; original member name unknown.
  u8 _3e[0x40 - 0x3e];
  mm::mtl::IntrusivePtr<ReferenceFrame> unknown40; // Inferred role: reference frame; original member name unknown.
  u8 _48[0x50 - 0x48];
  mm::Vec3 m_addOffsetPos;
  f32 unknown60; // Inferred role: scale; original member name unknown.
};

static_assert(offsetof(ModelObject::ModelSetup, unknown18) == 0x18, "");
static_assert(offsetof(ModelObject::ModelSetup, unknown20) == 0x20, "");
static_assert(offsetof(ModelObject::ModelSetup, unknown26) == 0x26, "");
static_assert(offsetof(ModelObject::ModelSetup, unknown2c) == 0x2c, "");
static_assert(offsetof(ModelObject::ModelSetup, unknown30) == 0x30, "");
static_assert(sizeof(ModelObject::ModelSetup) == 0x38, "");
static_assert(offsetof(ModelObject, unknown20) == 0x20, "");
static_assert(offsetof(ModelObject, unknown28) == 0x28, "");
static_assert(offsetof(ModelObject, m_interface) == 0x30, "");
static_assert(offsetof(ModelObject, unknown38) == 0x38, "");
static_assert(offsetof(ModelObject, unknown40) == 0x40, "");
static_assert(offsetof(ModelObject, m_active) == 0x3c, "");
static_assert(offsetof(ModelObject, unknown3d) == 0x3d, "");
static_assert(offsetof(ModelObject, m_addOffsetPos) == 0x50, "");
static_assert(offsetof(ModelObject, unknown60) == 0x60, "");

} // namespace fw
