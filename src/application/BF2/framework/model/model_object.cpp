#include "framework/framework.h"
#include "framework/layer_list.h"
#include "framework/model/model_manager.h"
#include "framework/reference_frame.h"
#include "fw/fw_model_object.h"
#include "ml/scn.h"
#include "ml/scn_obj_model.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mtl/alloc_handle.h"
#include "scn/scn_obj_acc.h"
#include "types.h"

namespace mm {
struct Mat44;
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

ModelObject *ModelObject::create(mm::mtl::IAllocator *allocator, const ModelSetup &setup) {
  ModelObject *model = new (Framework::getMemHandle()) ModelObject();
  if (model != nullptr) {
    model->addRef();
    model->unknown20 = allocator;
    model->unknown28 = setup.m_scn;
    model->unknown38 = setup.unknown2c;
    model->unknown60 = setup.unknown30;
    if (setup.m_scn != nullptr && setup.unknown08 != nullptr) {
      const char *name = setup.unknown18 != nullptr ? setup.unknown18 : setup.unknown10;
      bool skipScale = setup.unknown26; // the game reads it before createMdl (0x710018e79c)
      model->m_interface = model->unknown28->createMdl(setup.unknown08, name, setup.unknown20);
      if (!skipScale) {
        model->m_interface->setScl(mm::Vec3(setup.unknown30, setup.unknown30, setup.unknown30));
      }
    }
    model->setup();
    mm::mtl::IntrusiveList<unknown083> &objects = ModelManager::get()->unknown18[model->unknown38].unknown00;
    mm::mtl::IntrusiveList<unknown083>::iterator it = unknown001(objects.begin(), objects.end(), model);
    if (objects.end() == it) {
      objects.push_back(model);
    }
  }
  return model;
}

ModelObject::ModelObject() : unknown20(nullptr), m_interface(nullptr), unknown38(0), m_active(true), unknown3d(false), m_addOffsetPos(0.0f, 0.0f, 0.0f), unknown60(1.0f) {}

ModelObject::~ModelObject() {
  if (unknown28 != nullptr) {
    if (m_interface != nullptr) {
      unknown28->releaseItem(m_interface);
      m_interface = nullptr;
    }
    unknown28 = nullptr;
  }
  ModelManager::get()->unknown18[unknown38].unknown00.erase(this);
}

void ModelObject::changeLayer(u32 layer) {
  if (unknown38 != layer) {
    ModelManager::get()->unknown18[unknown38].unknown00.erase(this);
    unknown38 = layer;
    mm::mtl::IntrusiveList<unknown083> &objects = ModelManager::get()->unknown18[layer].unknown00;
    mm::mtl::IntrusiveList<unknown083>::iterator it = unknown001(objects.begin(), objects.end(), this);
    if (objects.end() == it) {
      objects.push_back(this);
    }
  }
}

void ModelObject::update() {
  if (m_active && unknown40.get() != nullptr) {
    if (m_interface != nullptr) {
      const mm::Mat44 &matrix = unknown40.get()->unknown60;
      m_interface->setMat(matrix);
      if (unknown3d) {
        m_interface->getOffsetInfo(true)->unknown00 = m_addOffsetPos;
      }
    }
  }
}

void ModelObject::setScale(f32 scale) {
  unknown60 = scale;
  if (m_interface != nullptr) {
    mm::Vec3 vector(scale, scale, scale);
    m_interface->setScl(vector);
  }
}

void ModelObject::setup() { unknown3d = false; }

bool ModelObject::isRender() const {
  ml::ScnObjAccResMdlInfo info(m_interface);
  return info.isGpuRender() != 0;
}

ml::ScnObjModel *ModelObject::getInterface() { return m_interface; }

void ModelObject::setActive(bool isActive) { m_active = isActive; }

bool ModelObject::isActive() const { return m_active; }

void ModelObject::setAddOffsetPos(const mm::Vec3 &offset) { m_addOffsetPos = offset; }

} // namespace fw
