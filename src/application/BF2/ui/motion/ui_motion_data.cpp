#include "ui/motion/ui_motion_data.h"

#include <string.h>

#include "mm_math/mm_math.h"

namespace ui {

UIMotionData::UIMotionData(mm::mtl::IAllocator *allocator) : unknown58(allocator) {
  unknown08.setAllocator(allocator);
  unknown30.setAllocator(allocator);
}

UIMotionData::~UIMotionData() { clear(); }

void UIMotionData::initialize() {}

void UIMotionData::clear() {
  for (u32 i = 0; i < unknown08.size(); i++) {
    if (unknown08[i].unknown00.size() != 0) {
      for (u32 j = 0; j < unknown08[i].unknown00.size(); j++) {
        if (unknown08[i].unknown00[j].capacity() != 0) {
          unknown08[i].unknown00[j].destroy();
        }
      }
      unknown08[i].unknown00.destroy();
    }
  }
  if (unknown08.capacity() != 0) {
    unknown08.destroy();
  }
  if (unknown30.capacity() != 0) {
    unknown30.destroy();
  }
}

u32 UIMotionData::getMotionNum() const { return unknown08.size(); }

u32 UIMotionData::getParamType(const char *name) const { return 0xffff; }

u32 UIMotionData::searchMotion(const char *name) const {
  for (u32 i = 0; i < unknown08.size(); i++) {
    if (unknown08[i].unknown28 < static_cast<u32>(unknown30.size())) {
      if (strcmp(unknown30[unknown08[i].unknown28], name) == 0) {
        return i;
      }
    }
  }
  return static_cast<u32>(-1);
}

f32 UIMotionData::getMotionLength(u32 motion) const {
  if (motion < unknown08.size()) {
    return static_cast<f32>(unknown08[motion].unknown00.size()) * 0.033333335f;
  }
  return 0.0f;
}

bool UIMotionData::getMotionParamDefault(u32 motion, MotionParam &param) const {
  if (motion < unknown08.size()) {
    u32 frame;
    bool result = getMotionParamFrame(motion, 0, frame, param);
    return result && frame == 0;
  }
  return false;
}

bool UIMotionData::getMotionParamFrame(u32 motion, u32 frame, u32 &outFrame, MotionParam &param) const {
  if (motion >= unknown08.size() || frame >= unknown08[motion].unknown00.size()) {
    return false;
  }
  const mm::mtl::Vector<Parameter> &params = unknown08[motion].unknown00[frame];
  param = MotionParam();
  // A parameter without a known value kind keeps the value of the previous one.
  Value value;
  for (u32 i = 0; i < params.size(); i++) {
    if (params[i].unknown02 == 0) {
      value.unknown00 = params[i].unknown04;
    } else if ((params[i].unknown02 & 1) != 0) {
      if (static_cast<int>(params[i].unknown04) < static_cast<int>(unknown30.size())) {
        value.unknown00_1 = unknown30[static_cast<int>(params[i].unknown04)];
      }
    } else if ((params[i].unknown02 & 2) != 0) {
      value.unknown00 = params[i].unknown04;
    }
    switch (params[i].unknown00) {
    case PARAM_ID_UNKNOWN_1:
      outFrame = value.unknown00;
      break;
    case PARAM_ID_UNKNOWN_2:
      param.unknown00 |= 1 << PARAM_TYPE_POS_X;
      param.unknown04 = value.unknown00_2;
      break;
    case PARAM_ID_UNKNOWN_3:
      param.unknown00 |= 1 << PARAM_TYPE_POS_Y;
      param.unknown08 = value.unknown00_2;
      break;
    case PARAM_ID_UNKNOWN_4:
      param.unknown00 |= 1 << PARAM_TYPE_SCALE_X;
      param.unknown0c = value.unknown00_2;
      break;
    case PARAM_ID_UNKNOWN_5:
      param.unknown00 |= 1 << PARAM_TYPE_SCALE_Y;
      param.unknown10 = value.unknown00_2;
      break;
    case PARAM_ID_UNKNOWN_6:
      param.unknown00 |= 1 << PARAM_TYPE_ROT;
      param.unknown14 = value.unknown00_2 * mm::DEG_TO_RAD;
      break;
    case PARAM_ID_UNKNOWN_7:
      param.unknown00 |= 1 << PARAM_TYPE_ALPHA;
      param.unknown18 = value.unknown00_2 / 100.0f;
      break;
    }
  }
  return true;
}

const char *UIMotionData::getMotionName(u32 motion) const {
  if (motion >= unknown08.size()) {
    return nullptr;
  }
  return unknown30[unknown08[motion].unknown28];
}

} // namespace ui

template void mm::mtl::Vector<ui::UIMotionData::MotionData>::push_back(const ui::UIMotionData::MotionData &);
template void mm::mtl::Vector<mm::mtl::Vector<ui::UIMotionData::Parameter>>::push_back(const mm::mtl::Vector<ui::UIMotionData::Parameter> &);
template void mm::mtl::Vector<ui::UIMotionData::MotionData>::expand(size_t, size_t);
template void mm::mtl::Vector<mm::mtl::Vector<ui::UIMotionData::Parameter>>::assign(const mm::mtl::Vector<mm::mtl::Vector<ui::UIMotionData::Parameter>> &);
template void mm::mtl::Vector<ui::UIMotionData::Parameter>::assign(const mm::mtl::Vector<ui::UIMotionData::Parameter> &);
template void mm::mtl::Vector<mm::mtl::Vector<ui::UIMotionData::Parameter>>::expand(size_t, size_t);
template void mm::mtl::Vector<ui::UIMotionData::Parameter>::expand(size_t, size_t);
