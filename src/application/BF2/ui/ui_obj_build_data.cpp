#include "ui/ui_obj_build_data.h"

#include <string.h>

#include "mm_mtl/hash.h"

namespace ui {

// Original names unknown: the object parameter names read from the UI build data, and their hashes.
static const char *unknown001[] = {
    "type",
    "resource",
    "name",
    "parent",
    "attach_layout",
    "text_id",
    "text_align_h",
    "text_align_v",
    "text_property",
    "priority",
    "def_undisp",
    "offs_x",
    "offs_y",
    "input_type",
    "input_id",
    "rot",
    "alpha",
    "col_name_mul",
    "col_name_add",
    "screen_w",
    "screen_h",
    "border_weight",
    "slope",
    "input_disable",
    "screen_on_mem",
    "img_stream_list",
    "img_index",
    "img_capture",
    "img_capture_w",
    "img_capture_h",
    "poly_v_num",
    "scale_x",
    "scale_y",
    "img_hflip",
    "img_vflip",
    "localize",
    "text_face_ptn",
    "poly_shape_type",
    "poly_face_v_num",
    "poly_ring_div",
    "poly_ring_w",
    "blend_type",
    "poly_particle_file",
    "save_def_col",
    "col_link_name",
    "ignore_sizing",
    "mask_link_name",
    "img_mask",
};
static u32 unknown002[48];
// Inferred role: sentinel for a missing parameter type; original constant name unknown.
constexpr u32 unknown003 = 0xffff;

// Inferred role: reads one value from the data and moves past it; original name unknown.
template <typename T> static const T *unknown004(const u8 *&cursor) {
  const T *value = reinterpret_cast<const T *>(cursor);
  cursor += sizeof(T);
  return value;
}

UIObjBuildData::UIObjBuildData(mm::mtl::IAllocator *allocator) : unknown58(allocator) {
  if (allocator != nullptr) {
    unknown08.setAllocator(allocator);
    unknown30.setAllocator(unknown58);
  }
}

UIObjBuildData::~UIObjBuildData() { clear(); }

void UIObjBuildData::clear() {
  for (u32 i = 0; i < unknown08.size(); i++) {
    if (unknown08[i].unknown00.capacity() != 0) {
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

u32 UIObjBuildData::getObjectNum() const { return unknown08.size(); }

u32 UIObjBuildData::searchObject(const char *name) {
  for (u32 i = 0; i < unknown08.size(); i++) {
    if (unknown08[i].unknown28 < static_cast<u32>(unknown30.size())) {
      if (strcmp(unknown30[unknown08[i].unknown28], name) == 0) {
        return i;
      }
    }
  }
  return static_cast<u32>(-1);
}

void UIObjBuildData::initialize() {
  for (u32 i = 0; i < sizeof(unknown001) / sizeof(unknown001[0]); i++) {
    unknown002[i] = mm::mtl::hashStrCrc(unknown001[i]);
  }
}

s16 UIObjBuildData::getParamType(const char *name) const {
  u32 hash = mm::mtl::hashStrCrc(name);
  // The game compares a 64-bit loop counter.
  for (s64 i = 0; i < static_cast<s64>(sizeof(unknown002) / sizeof(unknown002[0])); i++) {
    if (unknown002[i] == hash) {
      return i;
    }
  }
  return unknown003;
}

bool UIObjBuildData::getObjectParam(u32 index, const char *name, Value &value) const {
  value.unknown00 = 0;
  if (index >= unknown08.size()) {
    return false;
  }
  const int type = getParamType(name);
  if (type < 0) {
    return false;
  }
  const mm::mtl::Vector<Parameter> &parameters = unknown08[index].unknown00;
  for (u32 i = 0; i < parameters.size(); i++) {
    if (parameters[i].unknown00 != type) {
      continue;
    }
    if (parameters[i].unknown02 == 0) {
      value.unknown00 = parameters[i].unknown04;
      return true;
    }
    if (parameters[i].unknown02 & 1) {
      if (static_cast<int>(parameters[i].unknown04) < static_cast<int>(unknown30.size())) {
        value.unknown00_1 = unknown30[static_cast<int>(parameters[i].unknown04)];
        return true;
      }
    } else if (parameters[i].unknown02 & 2) {
      value.unknown00 = parameters[i].unknown04;
      return true;
    }
  }
  return false;
}

void UIObjBuildData::deserialize(const void *data, u32 size) {
  if (data == nullptr) {
    return;
  }
  const u8 *bytes = static_cast<const u8 *>(data);
  const u32 *header = static_cast<const u32 *>(data);
  if (header[0] != 0x20424955 || header[1] != 2) {
    return;
  }
  clear();

  // Inferred layout: magic, version, object count, offset of the object records, string count, offset of the strings.
  // An object record is its parameter count followed by the parameters.
  const u8 *record = bytes + header[3];
  unknown08.reserve(header[2]);
  for (u32 i = 0; i < header[2]; i++) {
    unknown08.push_back(ObjData());
    unknown08[i].unknown00.setAllocator(unknown58);
    const u32 *paramCount = unknown004<u32>(record);
    unknown08[i].unknown00.reserve(*paramCount);
    for (u32 j = 0; j < *paramCount; j++) {
      const Parameter *parameter = unknown004<Parameter>(record);
      unknown08[i].unknown00.push_back(*parameter);
      // Parameter type 2 names the object; its value is an index into unknown30.
      if (parameter->unknown00 == 2) {
        unknown08[i].unknown28 = parameter->unknown04;
      }
    }
  }

  const char *string = reinterpret_cast<const char *>(bytes + header[5]);
  unknown30.reserve(header[4]);
  for (u32 i = 0; i < header[4]; i++) {
    unknown30.push_back(string);
    string += strlen(string) + 1;
  }
}

} // namespace ui

template void mm::mtl::Vector<ui::UIObjBuildData::ObjData>::push_back(const ui::UIObjBuildData::ObjData &);
template void mm::mtl::Vector<ui::UIObjBuildData::ObjData>::expand(size_t, size_t);
template void mm::mtl::Vector<ui::UIObjBuildData::Parameter>::assign(const mm::mtl::Vector<ui::UIObjBuildData::Parameter> &);
template void mm::mtl::Vector<ui::UIObjBuildData::Parameter>::expand(size_t, size_t);
