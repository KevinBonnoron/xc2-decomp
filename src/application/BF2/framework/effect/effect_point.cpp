#include "framework/effect/effect_point.h"

#include "csvb/csvb_data.h"
#include "framework/framework.h"
#include "fw/fw_model_object.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/vector.h"
#include "scn/scn_obj_acc.h"
#include "types.h"

namespace fw {
struct UpdateInfo;

EffectPoint::EffectPoint(const EfpInitData &init) : m_RefCount(0), unknown60(nullptr) {
  unknown60 = init.unknown20;
  unknown68 = init.unknown28;
  unknown88 = init.unknown48;
  csvb::CCsvbData csv;
  if (init.unknown10 != nullptr) {
    csv.Load(init.unknown18, init.unknown10, init.unknown08);
  }
  unknown10.setAllocator(Framework::getAllocator());
  unknown38.setAllocator(Framework::getAllocator());
  u32 rows = 0;
  if (init.unknown10 != nullptr) {
    rows = csv.GetRowCount();
    if (rows != 0) {
      unknown10.reserve(rows, 16);
      unknown38.reserve(rows, 16);
    }
  }
  if (init.unknown10 != nullptr) {
    for (u32 row = 0; row < rows; row++) {
      if (csv.GetColumCount(row) != 8) {
        continue;
      }
      Param param;
      param.unknown58 = csv.GetString(row, 0);
      param.unknown7c = mm::mtl::hashStrCrc(param.unknown58.c_str());
      param.unknown80 = csv.GetString(row, 1);
      param.unknowna8 = false;
      mm::Vec3 position(csv.GetFloat(row, 2), csv.GetFloat(row, 3), csv.GetFloat(row, 4));
      if (init.unknown04 != 1.0f) {
        position *= init.unknown04;
      }
      mm::Vec3 rotation(csv.GetFloat(row, 5) * mm::DEG_TO_RAD, csv.GetFloat(row, 6) * mm::DEG_TO_RAD, csv.GetFloat(row, 7) * mm::DEG_TO_RAD);
      mm::Mat44 &matrix = param.unknown00;
      matrix.unknown011(rotation);
      matrix.setTrans(position);
      param.unknown50 = unknown68(param.unknown80.c_str());
      param.unknown40 = mm::Vec3::zero;
      if (unknown60 != nullptr) {
        ml::ScnObjAccResNode nodes(unknown60->getInterface());
        param.unknowna4 = nodes.getBoneIndex(param.unknown80.c_str());
      } else {
        param.unknowna4 = -1;
      }
      unknown10.push_back(param);
      unknown38.push_back(matrix);
    }
  }
}

EffectPoint::~EffectPoint() {
  for (u32 i = 0; i < unknown10.size(); i++) {
    unknown88(unknown10[i].unknown80.c_str());
  }
  unknown10.destroy();
  unknown38.destroy();
}

int EffectPoint::getPointCount() const { return unknown10.size(); }

int EffectPoint::getPointIndex(const char *name) const {
  if (unknown10.size() != 0) {
    u32 hash = mm::mtl::hashStrCrc(name);
    for (u32 i = 0; i < unknown10.size(); i++) {
      if (hash == unknown10[i].unknown7c && __builtin_strcmp(name, unknown10[i].unknown58.c_str()) == 0) {
        return i;
      }
    }
  }

  return -1;
}

const char *EffectPoint::getPointName(int index) const {
  if (index < 0 || index >= getPointCount()) {
    return nullptr;
  }

  return unknown10[index].unknown58.c_str();
}

const mm::Mat44 &EffectPoint::getPointTransform(int index) const {
  if (index < 0 || index >= getPointCount()) {
    return mm::Mat44::identity;
  }

  return unknown38[index];
}

const mm::Vec3 &EffectPoint::getScale(int index) const {
  if (index < 0 || index >= getPointCount()) {
    return mm::Vec3::unit;
  }

  return unknown10[index].unknown40;
}

bool EffectPoint::isDirty(u32 index) { return unknown10[index].unknowna8; }

void EffectPoint::setDirty(u32 index, bool isDirty) {
  if (index < getPointCount()) {
    unknown10[index].unknowna8 = isDirty;
  }
}

const char *EffectPoint::getParentName(const char *name) {
  for (u32 i = 0; i < unknown10.size(); i++) {
    if (__builtin_strcmp(unknown10[i].unknown58.c_str(), name) == 0) {
      return unknown10[i].unknown80.c_str();
    }
  }

  return nullptr;
}

mm::Mat44 EffectPoint::getOffset(const char *name) {
  for (u32 i = 0; i < unknown10.size(); i++) {
    if (__builtin_strcmp(unknown10[i].unknown58.c_str(), name) == 0) {
      return unknown10[i].unknown00;
    }
  }

  return mm::Mat44::identity;
}

void EffectPoint::update(const UpdateInfo &info) {
  for (u32 i = 0; i < unknown10.size(); i++) {
    Param &point = unknown10[i];
    if (point.unknowna8) {
      calcPoint(point, unknown38[i]);
      point.unknowna8 = true;
    }
  }
}

} // namespace fw

template void mm::mtl::Vector<fw::EffectPoint::Param>::push_back(const fw::EffectPoint::Param &);
template void mm::mtl::Vector<mm::Mat44>::push_back(const mm::Mat44 &);
