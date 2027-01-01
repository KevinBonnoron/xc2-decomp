#include "ui/ui_build_info_uio.h"

#include <string.h>

#include "bdat.h"
#include "framework/memory/framework_memory.h"
#include "framework/resource/common_resource.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ui_obj_build_data.h"
#include "ui/ui_util.h"

namespace ui {

UIBuildInfoUIO::UIBuildInfoUIO(const char *name) : m_name(name), unknown10(nullptr) {
  mm::mtl::FixStr<128> fileName;
  UIUtil::makeMenuUIOFileName(fileName, name);
  fw::CommonResource *resource = fw::CommonResource::request(UIUtil::getResourceAllocator(), fileName.c_str(), 10, false);
  if (resource != nullptr) {
    unknown10 = resource;
  }
  unknown18.setAllocator(UIUtil::getProgAllocator());
}

UIBuildInfoUIO::~UIBuildInfoUIO() {
  if (unknown10 != nullptr) {
    unknown10->release();
    unknown10 = nullptr;
  }
}

const char *UIBuildInfoUIO::getName() const { return m_name; }

void UIBuildInfoUIO::update() {
  if (unknown18.size() != 0) {
    return;
  }
  if (unknown10 == nullptr) {
    return;
  }
  if (!unknown10->valid()) {
    return;
  }
  // __LINE__ must be 61 as in the original source: it is the line argument of operator new.
#line 61
  UIObjBuildData *buildData = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjBuildData(UIUtil::getProgAllocator());
  buildData->deserialize(unknown10->getAssetData(), unknown10->getAssetSize());
  u32 objectNum = buildData->getObjectNum();
  if (objectNum == 0) {
    delete buildData;
    mm::mtl::safeRelease(unknown10);
    return;
  }
  unknown18.reserve(objectNum);
  for (u32 i = 0; i < objectNum; i++) {
    getObjectDataUIO(buildData, i, unknown18[i]);
  }
  delete buildData;
}

void UIBuildInfoUIO::getObjectDataUIO(UIObjBuildData *buildData, u32 index, ObjectData &data) const {
  if (!isReady()) {
    return;
  }
  data = ObjectData();
  UIObjBuildData::Value value;
  if (!buildData->getObjectParam(index, "type", value)) {
    return;
  }
  data.unknown30 = value.unknown00;
  if (!buildData->getObjectParam(index, "name", value)) {
    return;
  }
  data.unknown00 = value.unknown00_1;
  if (buildData->getObjectParam(index, "offs_x", value)) {
    data.unknown32 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "offs_y", value)) {
    data.unknown34 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "scale_x", value)) {
    data.unknown3c = value.unknown00_2;
  }
  if (buildData->getObjectParam(index, "scale_y", value)) {
    data.unknown40 = value.unknown00_2;
  }
  if (buildData->getObjectParam(index, "rot", value)) {
    data.unknown38 = static_cast<s16>(value.unknown00);
  }
  if (buildData->getObjectParam(index, "alpha", value)) {
    data.unknown44 = static_cast<f32>(static_cast<s32>(value.unknown00)) / 100.0f;
  }
  if (buildData->getObjectParam(index, "priority", value)) {
    data.unknown48 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "def_undisp", value)) {
    data.unknown4b = value.unknown00 != 0;
  }
  if (buildData->getObjectParam(index, "localize", value)) {
    data.unknown4c = value.unknown00 != 0;
  }
  if (buildData->getObjectParam(index, "save_def_col", value)) {
    data.unknown4d = value.unknown00 != 0;
  }
  if (buildData->getObjectParam(index, "ignore_sizing", value)) {
    data.unknown4e = value.unknown00 != 0;
  }
  if (buildData->getObjectParam(index, "col_link_name", value)) {
    data.unknown50 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "mask_link_name", value)) {
    data.unknown58 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "parent", value)) {
    data.unknown08 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "attach_layout", value)) {
    data.unknown10 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "col_name_mul", value)) {
    data.unknown18 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "col_name_add", value)) {
    data.unknown20 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "blend_type", value)) {
    data.unknown4a = value.unknown00;
  }
  if (buildData->getObjectParam(index, "resource", value)) {
    data.unknown28 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "img_stream_list", value)) {
    data.unknown68 = value.unknown00_1;
  }
  if (buildData->getObjectParam(index, "img_index", value)) {
    data.unknown70 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "img_capture", value)) {
    data.unknown74 = value.unknown00 != 0;
  }
  if (buildData->getObjectParam(index, "img_capture_w", value)) {
    data.unknown78 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "img_hflip", value)) {
    data.unknown80 = value.unknown00 == 1;
  }
  if (buildData->getObjectParam(index, "img_vflip", value)) {
    data.unknown81 = value.unknown00 == 1;
  }
  if (buildData->getObjectParam(index, "img_mask", value)) {
    data.unknown82 = value.unknown00 == 1;
  }
  if (buildData->getObjectParam(index, "img_capture_h", value)) {
    data.unknown7c = value.unknown00;
  }
  if (buildData->getObjectParam(index, "screen_w", value)) {
    data.unknowna0 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "screen_h", value)) {
    data.unknowna4 = value.unknown00;
  }
  if (buildData->getObjectParam(index, "screen_on_mem", value)) {
    data.unknowna8 = value.unknown00 != 0;
  }
  if (data.unknown30 == 5) {
    if (buildData->getObjectParam(index, "poly_shape_type", value)) {
      data.unknownaa = value.unknown00;
    }
    if (buildData->getObjectParam(index, "poly_face_v_num", value)) {
      data.unknownac = value.unknown00;
    }
    if (buildData->getObjectParam(index, "poly_ring_div", value)) {
      data.unknownae = value.unknown00;
    }
    if (buildData->getObjectParam(index, "poly_ring_w", value)) {
      data.unknownb0 = value.unknown00;
    }
    if (buildData->getObjectParam(index, "poly_particle_file", value)) {
      data.unknownb8 = value.unknown00_1;
    }
  }
  // The texts are in the bdat table named like the build data, with "_txt" at the end.
  mm::mtl::FixStr<64> textBdatName;
  textBdatName = m_name;
  textBdatName += "_txt";
  if (Bdat::isExistFP(textBdatName.c_str()) != nullptr) {
    u8 *textBdat = Bdat::getFP(textBdatName.c_str());
    for (int i = 0; i < Bdat::getIdCount(textBdat); i++) {
      const int id = Bdat::getIdTop(textBdat) + i;
      if (strcmp(Bdat::getVal(textBdat, "obj_name", id).valueString, data.unknown00) == 0) {
        const u32 textId = Bdat::getVal(textBdat, "text_id", Bdat::getIdTop(textBdat) + i).valueU32;
        if (textId != 0) {
          // The game calls this and discards the result.
          UIUtil::getBdatFP(UI_BDAT_MENU_MS);
          data.unknown84 = textId;
          if (buildData->getObjectParam(index, "text_align_h", value)) {
            data.unknown88 = value.unknown00;
          }
          if (buildData->getObjectParam(index, "text_align_v", value)) {
            data.unknown89 = value.unknown00;
          }
          if (buildData->getObjectParam(index, "border_weight", value)) {
            data.unknown8c = static_cast<f32>(static_cast<s32>(value.unknown00)) * 0.1f;
          }
          if (buildData->getObjectParam(index, "slope", value)) {
            data.unknown90 = value.unknown00;
          }
          if (buildData->getObjectParam(index, "text_face_ptn", value)) {
            data.unknown98 = value.unknown00_1;
          }
        }
        break;
      }
    }
  }
  buildData->getObjectParam(index, "input_type", value);
  data.unknown60 = value.unknown00;
  buildData->getObjectParam(index, "input_id", value);
  if (value.unknown00_1 != nullptr) {
    u8 *inputBdat = nullptr;
    if (data.unknown60 == 1) {
      inputBdat = UIUtil::getBdatFP(UI_BDAT_INPUT_PAD);
    } else if (data.unknown60 == 2) {
      inputBdat = UIUtil::getBdatFP(UI_BDAT_INPUT_WHEEL);
    } else if (data.unknown60 == 3) {
      inputBdat = UIUtil::getBdatFP(UI_BDAT_INPUT_POINTER);
    }
    if (inputBdat != nullptr) {
      for (int i = 0; i < Bdat::getIdCount(inputBdat); i++) {
        const int id = Bdat::getIdTop(inputBdat) + i;
        if (strcmp(value.unknown00_1, Bdat::getVal(inputBdat, "name", id).valueString) == 0) {
          data.unknown62 = id;
          break;
        }
      }
      // The game calls this and discards the result.
      Bdat::getIdCount(inputBdat);
    }
  }
  if (!buildData->getObjectParam(index, "input_disable", value)) {
    return;
  }
  data.unknown64 = value.unknown00 != 0;
}

u32 UIBuildInfoUIO::getObjectNum() const { return isReady() ? static_cast<u32>(unknown18.size()) : 0; }

void UIBuildInfoUIO::getObjectData(u32 index, ObjectData &data) const {
  if (!isReady()) {
    return;
  }
  data = unknown18[index];
}

bool UIBuildInfoUIO::isReady() const { return unknown18.size() != 0; }

bool UIBuildInfoUIO::isValid() const { return unknown10 != nullptr; }

} // namespace ui
