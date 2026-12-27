#include "anm/anm_animation_importer.h"

#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_cubic_animation.h"
#include "anm/anm_cubic_extra_truck.h"
#include "anm/anm_dynamic_animation.h"
#include "anm/anm_empty_animation.h"
#include "anm/anm_extra_truck.h"
#include "anm/anm_locomotion.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_uncompress_animation.h"
#include "anm/anm_uncompress_extra_truck.h"
#include "anm/anm_xml_interface.h"
#include "bin/bin_binary_resolver.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"

namespace anm {

Binding *AnimationImporter::import(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "ANIM", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 4) {
    return nullptr;
  }
  SerialiseArg arg;
  // The game constructs the object in place in the loaded blob (0x7100950f10, 0x7100950f24, 0x7100950f30), hence
  // the cast away from the binding's const pointer. The switch reads the implementation tag, whose getImplType()
  // values are 0 uncompress, 1 cubic and 2 empty.
  Animation *animation = const_cast<Animation *>(binary->m_binding->m_pAnimation);
  switch (animation->unknown20) {
  case 0:
    new (animation) UncompressAnimation(arg);
    break;
  case 1:
    new (animation) CubicAnimation(arg);
    break;
  case 2:
    new (animation) EmptyAnimation(arg);
    break;
  default:
    return nullptr;
  }
  return new (binary->m_binding) Binding(arg);
}

bool AnimationImporter::restore(void *data) { return bin::BinaryResolver::restore(data); }

// Inferred helper: copies a string into a new block; original name unknown.
static inline char *unknown015(const char *string, mm::mtl::IAllocator *allocator) {
  u32 length = strlen(string) + 1;
  char *buffer = static_cast<char *>(allocator->allocate(length, 8));
  memcpy(buffer, string, length);
  return buffer;
}

// Inferred helper: points the array at the elements; original name unknown.
template <typename T> static inline void unknown016(Array<T> &array, T *elements, u32 size) {
  array.m_pElements = elements;
  array.m_size = size;
}

// Inferred helper: reads the number in the text of a child element; original name unknown.
static inline int unknown017(XmlInterface &xml, const ElementHandle &parent, const char *name) {
  ElementHandle element = xml.getFirstChildElement(parent, name);
  return atoi(xml.getText(element));
}

// Inferred helper: hands the animation to the dynamic animation which forwards to it; original name unknown.
static inline void unknown018(DynamicAnimation *dynamicAnimation, Animation *animation, s8 implType) {
  dynamicAnimation->unknown48 = animation;
  animation->unknown20 = implType;
  dynamicAnimation->unknown50.push_back(animation);
}

Binding *AnimationImporter::importXML(const char *path, XmlInterface &xml, mm::mtl::IAllocator *allocator) {
  if (!xml.parseXML(path)) {
    return nullptr;
  }
  ElementHandle hRoot = xml.getRootElement();
  ElementHandle hHeader = xml.getFirstChildElement(hRoot);
  {
    ElementHandle hVersion = xml.getFirstChildElement(hHeader);
    if (atoi(xml.getText(hVersion)) != 4) {
      return nullptr;
    }
    ElementHandle hMagic = xml.getNextSiblingElement(hVersion);
    if (memcmp(xml.getText(hMagic), "ANIM", 4) != 0) {
      return nullptr;
    }
  }

  DynamicBinding *binding = new (allocator->allocate(sizeof(DynamicBinding), 8)) DynamicBinding(allocator);
  binding->addRef();
  DynamicAnimation *dynamicAnimation = new (allocator->allocate(sizeof(DynamicAnimation), 8)) DynamicAnimation(allocator);
  dynamicAnimation->addRef();
  binding->m_pAnimation = dynamicAnimation;

  ElementHandle hBinding = xml.getFirstChildElement(hRoot, "binding");
  {
    ElementHandle hChild = xml.getFirstChildElement(hBinding);
    while (hChild.pImpl != nullptr) {
      const char *name = xml.getName(hChild);
      if (strcmp(name, "index_table_count") == 0) {
        u32 num = atoi(xml.getText(hChild));
        s16 *indexTable = static_cast<s16 *>(allocator->allocate(num * sizeof(s16), 4));
        unknown016(binding->m_indexTable, indexTable, num);
        binding->unknown40.push_back(indexTable);
      } else if (strcmp(name, "index_table") == 0) {
        ElementHandle hImpl = xml.getFirstChildElement(hChild);
        const char *text = xml.getText(hImpl);
        mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
        array.resize(binding->m_indexTable.size());
        parseArrayStr(text, &array);
        for (u32 i = 0; i < binding->m_indexTable.size(); i++) {
          binding->m_indexTable[i] = atoi(array[i].c_str());
        }
      } else if (strcmp(name, "extra_trucks_binding_count") == 0) {
        u32 num = atoi(xml.getText(hChild));
        ExtraBinding *extraBindings = static_cast<ExtraBinding *>(allocator->allocate(num * sizeof(ExtraBinding), alignof(ExtraBinding)));
        unknown016(binding->unknown30, extraBindings, num);
        binding->unknown40.push_back(extraBindings);
        new (extraBindings) ExtraBinding[num];
      }
      hChild = xml.getNextSiblingElement(hChild);
    }
  }

  ElementHandle hAnimation = xml.getFirstChildElement(hRoot, "animation");
  ElementHandle hType = xml.getFirstChildElement(hAnimation, "type");
  switch (atoi(xml.getText(hType))) {
  case 0: {
    UncompressAnimation *uncompress = new (allocator->allocate(sizeof(UncompressAnimation), 8)) UncompressAnimation(allocator);
    unknown018(dynamicAnimation, uncompress, 0);
  } break;
  case 2: {
    EmptyAnimation *empty = new (allocator->allocate(sizeof(EmptyAnimation), 8)) EmptyAnimation(allocator);
    unknown018(dynamicAnimation, empty, 2);
  } break;
  case 1: {
    CubicAnimation *cubic = new (allocator->allocate(sizeof(CubicAnimation), 8)) CubicAnimation(allocator);
    unknown018(dynamicAnimation, cubic, 1);
  } break;
  default:
    binding->release();
    return nullptr;
  }

  Animation *animation = dynamicAnimation->unknown48;
  for (ElementHandle hChild = xml.getFirstChildElement(hAnimation); hChild.pImpl != nullptr; hChild = xml.getNextSiblingElement(hChild)) {
    const char *name = xml.getName(hChild);
    if (strcmp(name, "name") == 0) {
      char *string = unknown015(xml.getText(hChild), allocator);
      animation->unknown18 = string;
      dynamicAnimation->unknown50.push_back(string);
    } else if (strcmp(name, "space") == 0) {
      animation->unknown21 = atoi(xml.getText(hChild));
    } else if (strcmp(name, "mode") == 0) {
      animation->unknown22 = atoi(xml.getText(hChild));
    } else if (strcmp(name, "blend") == 0) {
      animation->unknown23 = atoi(xml.getText(hChild));
    } else if (strcmp(name, "fps") == 0) {
      animation->unknown24 = atof(xml.getText(hChild));
    } else if (strcmp(name, "inv_fps") == 0) {
      animation->unknown28 = atof(xml.getText(hChild));
    } else if (strcmp(name, "frame_count") == 0) {
      animation->unknown2c = atoi(xml.getText(hChild));
    } else if (strcmp(name, "anotetion_array") == 0) {
      u32 num = unknown017(xml, hChild, "annotetion_count");
      if (num == 0) {
        unknown016<Annotetion>(animation->unknown30, nullptr, 0);
      } else {
        Annotetion *annotations = static_cast<Annotetion *>(allocator->allocate(num * sizeof(Annotetion), alignof(Annotetion)));
        unknown016(animation->unknown30, annotations, num);
        dynamicAnimation->unknown50.push_back(annotations);
      }
    } else if (strcmp(name, "annotetions") == 0) {
      u32 i = 0;
      for (ElementHandle hFrame = xml.getFirstChildElement(hChild); hFrame.pImpl != nullptr; i++, hFrame = xml.getNextSiblingElement(hFrame)) {
        animation->unknown30[i].unknown00 = atof(xml.getText(hFrame));
        hFrame = xml.getNextSiblingElement(hFrame);
        {
          char *string = unknown015(xml.getText(hFrame), allocator);
          animation->unknown30[i].unknown08 = string;
          dynamicAnimation->unknown50.push_back(string);
        }
        hFrame = xml.getNextSiblingElement(hFrame);
        {
          char *string = unknown015(xml.getText(hFrame), allocator);
          animation->unknown30[i].unknown10 = string;
          dynamicAnimation->unknown50.push_back(string);
        }
        hFrame = xml.getNextSiblingElement(hFrame);
      }
    } else if (strcmp(name, "locomotion") == 0) {
      animation->unknown40 = static_cast<Locomotion *>(allocator->allocate(sizeof(Locomotion), alignof(Locomotion)));
      dynamicAnimation->unknown50.push_back(animation->unknown40);
      Locomotion *locomotion = animation->unknown40;
      {
        ElementHandle hRotAxis = xml.getFirstChildElement(hChild, "rot_axis");
        const char *text = xml.getText(hRotAxis);
        mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
        array.resize(4);
        parseArrayStr(text, &array);
        locomotion->unknown00.x = atof(array[0].c_str());
        locomotion->unknown00.y = atof(array[1].c_str());
        locomotion->unknown00.z = atof(array[2].c_str());
        locomotion->unknown00.w = atof(array[3].c_str());
      }
      {
        ElementHandle hDuaring = xml.getFirstChildElement(hChild, "duaring");
        locomotion->unknown10 = atof(xml.getText(hDuaring));
      }
      u32 num = unknown017(xml, hChild, "extract_datas_count");
      mm::Vec4 *keys = static_cast<mm::Vec4 *>(allocator->allocate(num * sizeof(mm::Vec4), alignof(mm::Vec4)));
      unknown016(locomotion->unknown18, keys, num);
      dynamicAnimation->unknown50.push_back(keys);
      {
        ElementHandle hData = xml.getFirstChildElement(hChild, "extract_datas");
        ElementHandle hImpl = xml.getFirstChildElement(hData, "impl");
        const char *text = xml.getText(hImpl);
        u32 size = locomotion->unknown18.size();
        mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
        array.resize(size * 4);
        parseArrayStr(text, &array);
        for (u32 i = 0; i < size; i++) {
          locomotion->unknown18[i].x = atof(array[i * 4].c_str());
          locomotion->unknown18[i].y = atof(array[i * 4 + 1].c_str());
          locomotion->unknown18[i].z = atof(array[i * 4 + 2].c_str());
          locomotion->unknown18[i].w = atof(array[i * 4 + 3].c_str());
        }
      }
    } else if (strcmp(name, "transform") == 0) {
      ElementHandle hCount = xml.getFirstChildElement(hAnimation, "transform_count");
      u32 num = atoi(xml.getText(hCount));
      QsTransform *transforms = static_cast<QsTransform *>(allocator->allocate(num * sizeof(QsTransform), alignof(QsTransform)));
      unknown016(static_cast<UncompressAnimation *>(animation)->unknown48, transforms, num);
      dynamicAnimation->unknown50.push_back(transforms);
      ElementHandle hImpl = xml.getFirstChildElement(hChild);
      const char *text = xml.getText(hImpl);
      mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
      array.resize(num * 12);
      parseArrayStr(text, &array);
      for (u32 i = 0; i < num; i++) {
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown00.x = atof(array[i * 12].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown00.y = atof(array[i * 12 + 1].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown00.z = atof(array[i * 12 + 2].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown00.w = atof(array[i * 12 + 3].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown10.x = atof(array[i * 12 + 4].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown10.y = atof(array[i * 12 + 5].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown10.z = atof(array[i * 12 + 6].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown10.w = atof(array[i * 12 + 7].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown20.x = atof(array[i * 12 + 8].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown20.y = atof(array[i * 12 + 9].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown20.z = atof(array[i * 12 + 10].c_str());
        static_cast<UncompressAnimation *>(animation)->unknown48[i].unknown20.w = atof(array[i * 12 + 11].c_str());
      }
    } else if (strcmp(name, "joint_curves") == 0) {
      ElementHandle hCount = xml.getFirstChildElement(hAnimation, "transform_count");
      u32 num = atoi(xml.getText(hCount));
      unknown004 *bones = static_cast<unknown004 *>(allocator->allocate(num * sizeof(unknown004), alignof(unknown004)));
      unknown016(static_cast<CubicAnimation *>(animation)->unknown48, bones, num);
      dynamicAnimation->unknown50.push_back(bones);
      ElementHandle hName = xml.getFirstChildElement(hChild);
      ElementHandle hData = xml.getNextSiblingElement(hChild);
      for (u32 i = 0; i < num; i++) {
        unknown004 &bone = static_cast<CubicAnimation *>(animation)->unknown48[i];
        {
          const char *dataName = xml.getText(hName);
          hName = xml.getNextSiblingElement(hName);
          u32 count = atoi(xml.getText(hName));
          Cubic3Curve *curves = static_cast<Cubic3Curve *>(allocator->allocate(count * sizeof(Cubic3Curve), alignof(Cubic3Curve)));
          unknown016(bone.unknown00, curves, count);
          dynamicAnimation->unknown50.push_back(curves);
          ElementHandle hCurves = xml.getFirstChildElement(hData, dataName);
          ElementHandle hImpl = xml.getFirstChildElement(hCurves);
          const char *text = xml.getText(hImpl);
          mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
          array.resize(count * 13);
          parseArrayStr(text, &array);
          for (u32 j = 0; j < count; j++) {
            bone.unknown00[j].unknown00 = atof(array[j * 13].c_str());
            bone.unknown00[j].unknown04[0] = atof(array[j * 13 + 1].c_str());
            bone.unknown00[j].unknown04[1] = atof(array[j * 13 + 2].c_str());
            bone.unknown00[j].unknown04[2] = atof(array[j * 13 + 3].c_str());
            bone.unknown00[j].unknown04[3] = atof(array[j * 13 + 4].c_str());
            bone.unknown00[j].unknown04[4] = atof(array[j * 13 + 5].c_str());
            bone.unknown00[j].unknown04[5] = atof(array[j * 13 + 6].c_str());
            bone.unknown00[j].unknown04[6] = atof(array[j * 13 + 7].c_str());
            bone.unknown00[j].unknown04[7] = atof(array[j * 13 + 8].c_str());
            bone.unknown00[j].unknown04[8] = atof(array[j * 13 + 9].c_str());
            bone.unknown00[j].unknown04[9] = atof(array[j * 13 + 10].c_str());
            bone.unknown00[j].unknown04[10] = atof(array[j * 13 + 11].c_str());
            bone.unknown00[j].unknown04[11] = atof(array[j * 13 + 12].c_str());
          }
          hName = xml.getNextSiblingElement(hName);
        }
        {
          const char *dataName = xml.getText(hName);
          hName = xml.getNextSiblingElement(hName);
          u32 count = atoi(xml.getText(hName));
          Cubic4Curve *curves = static_cast<Cubic4Curve *>(allocator->allocate(count * sizeof(Cubic4Curve), alignof(Cubic4Curve)));
          unknown016(bone.unknown10, curves, count);
          dynamicAnimation->unknown50.push_back(curves);
          ElementHandle hCurves = xml.getFirstChildElement(hData, dataName);
          ElementHandle hImpl = xml.getFirstChildElement(hCurves);
          const char *text = xml.getText(hImpl);
          mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
          array.resize(count * 17);
          parseArrayStr(text, &array);
          for (u32 j = 0; j < count; j++) {
            bone.unknown10[j].unknown00 = atof(array[j * 17].c_str());
            bone.unknown10[j].unknown04[0] = atof(array[j * 17 + 1].c_str());
            bone.unknown10[j].unknown04[1] = atof(array[j * 17 + 2].c_str());
            bone.unknown10[j].unknown04[2] = atof(array[j * 17 + 3].c_str());
            bone.unknown10[j].unknown04[3] = atof(array[j * 17 + 4].c_str());
            bone.unknown10[j].unknown04[4] = atof(array[j * 17 + 5].c_str());
            bone.unknown10[j].unknown04[5] = atof(array[j * 17 + 6].c_str());
            bone.unknown10[j].unknown04[6] = atof(array[j * 17 + 7].c_str());
            bone.unknown10[j].unknown04[7] = atof(array[j * 17 + 8].c_str());
            bone.unknown10[j].unknown04[8] = atof(array[j * 17 + 9].c_str());
            bone.unknown10[j].unknown04[9] = atof(array[j * 17 + 10].c_str());
            bone.unknown10[j].unknown04[10] = atof(array[j * 17 + 11].c_str());
            bone.unknown10[j].unknown04[11] = atof(array[j * 17 + 12].c_str());
            bone.unknown10[j].unknown04[12] = atof(array[j * 17 + 13].c_str());
            bone.unknown10[j].unknown04[13] = atof(array[j * 17 + 14].c_str());
            bone.unknown10[j].unknown04[14] = atof(array[j * 17 + 15].c_str());
            bone.unknown10[j].unknown04[15] = atof(array[j * 17 + 16].c_str());
          }
          hName = xml.getNextSiblingElement(hName);
        }
        {
          const char *dataName = xml.getText(hName);
          hName = xml.getNextSiblingElement(hName);
          u32 count = atoi(xml.getText(hName));
          Cubic3Curve *curves = static_cast<Cubic3Curve *>(allocator->allocate(count * sizeof(Cubic3Curve), alignof(Cubic3Curve)));
          unknown016(bone.unknown20, curves, count);
          dynamicAnimation->unknown50.push_back(curves);
          ElementHandle hCurves = xml.getFirstChildElement(hData, dataName);
          ElementHandle hImpl = xml.getFirstChildElement(hCurves);
          const char *text = xml.getText(hImpl);
          mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
          array.resize(count * 13);
          parseArrayStr(text, &array);
          for (u32 j = 0; j < count; j++) {
            bone.unknown20[j].unknown00 = atof(array[j * 13].c_str());
            bone.unknown20[j].unknown04[0] = atof(array[j * 13 + 1].c_str());
            bone.unknown20[j].unknown04[1] = atof(array[j * 13 + 2].c_str());
            bone.unknown20[j].unknown04[2] = atof(array[j * 13 + 3].c_str());
            bone.unknown20[j].unknown04[3] = atof(array[j * 13 + 4].c_str());
            bone.unknown20[j].unknown04[4] = atof(array[j * 13 + 5].c_str());
            bone.unknown20[j].unknown04[5] = atof(array[j * 13 + 6].c_str());
            bone.unknown20[j].unknown04[6] = atof(array[j * 13 + 7].c_str());
            bone.unknown20[j].unknown04[7] = atof(array[j * 13 + 8].c_str());
            bone.unknown20[j].unknown04[8] = atof(array[j * 13 + 9].c_str());
            bone.unknown20[j].unknown04[9] = atof(array[j * 13 + 10].c_str());
            bone.unknown20[j].unknown04[10] = atof(array[j * 13 + 11].c_str());
            bone.unknown20[j].unknown04[11] = atof(array[j * 13 + 12].c_str());
          }
          hName = xml.getNextSiblingElement(hName);
        }
        hName = xml.getNextSiblingElement(hName);
      }
    }
  }

  dynamicAnimation->unknown18 = animation->unknown18;
  dynamicAnimation->unknown21 = animation->unknown21;
  dynamicAnimation->unknown20 = -2;
  dynamicAnimation->unknown22 = animation->unknown22;
  dynamicAnimation->unknown23 = animation->unknown23;
  dynamicAnimation->unknown24 = animation->unknown24;
  dynamicAnimation->unknown28 = animation->unknown28;
  dynamicAnimation->unknown2c = animation->unknown2c;
  unknown016(dynamicAnimation->unknown30, animation->unknown30.m_pElements, animation->unknown30.size());

  if (binding->unknown30.size() != 0) {
    ElementHandle hArray = xml.getFirstChildElement(hRoot, "extra_trucks_binding_array");
    for (ElementHandle hExtra = xml.getFirstChildElement(hArray); hExtra.pImpl != nullptr; hExtra = xml.getNextSiblingElement(hExtra)) {
      const char *name = xml.getName(hExtra);
      if (strncmp(name, "extra_trucks_binding_", 21) == 0) {
        ExtraBinding &extraBinding = binding->unknown30[atoi(name + 21)];
        ElementHandle hCount = xml.getFirstChildElement(hExtra, "extra_truck_index_count");
        u32 num = atoi(xml.getText(hCount));
        if (num != 0) {
          s16 *indexTable = static_cast<s16 *>(allocator->allocate(num * sizeof(s16), alignof(s16)));
          unknown016(extraBinding.unknown08, indexTable, num);
          binding->unknown40.push_back(indexTable);
        }
      } else if (strncmp(name, "extra_truck_index_", 18) == 0) {
        ExtraBinding &extraBinding = binding->unknown30[atoi(name + 18)];
        ElementHandle hImpl = xml.getFirstChildElement(hExtra);
        mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
        array.resize(extraBinding.unknown08.size());
        parseArrayStr(xml.getText(hImpl), &array);
        for (u32 i = 0; i < extraBinding.unknown08.size(); i++) {
          extraBinding.unknown08[i] = atoi(array[i].c_str());
        }
      } else if (strncmp(name, "extra_truck_", 12) == 0) {
        ExtraBinding &extraBinding = binding->unknown30[atoi(name + 12)];
        u32 num = unknown017(xml, hExtra, "truck_data_count");
        mm::mtl::FixStr<64> dataName("uncompress_truck_data_");
        dataName += name + 12;
        ElementHandle hData = xml.getFirstChildElement(hExtra, dataName.c_str());
        if (hData.pImpl != nullptr) {
          void *memory = allocator->allocate(sizeof(UncompressExtraTruck), 8);
          binding->unknown40.push_back(memory);
          UncompressExtraTruck *truck = new (memory) UncompressExtraTruck;
          ElementHandle hBlend = xml.getFirstChildElement(hExtra, "blend");
          truck->unknown11 = hBlend.pImpl != nullptr ? atoi(xml.getText(hBlend)) : 0;
          truck->unknown12 = 0;
          f32 *values = static_cast<f32 *>(allocator->allocate(num * sizeof(f32), alignof(f32)));
          binding->unknown40.push_back(values);
          unknown016(truck->unknown18, values, num);
          ElementHandle hImpl = xml.getFirstChildElement(hData, "impl");
          const char *text = xml.getText(hImpl);
          mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
          array.resize(num);
          parseArrayStr(text, &array);
          for (u32 i = 0; i < num; i++) {
            truck->unknown18[i] = atof(array[i].c_str());
          }
          extraBinding.unknown00 = truck;
        } else {
          void *memory = allocator->allocate(sizeof(CubicExtraTruck), 8);
          binding->unknown40.push_back(memory);
          CubicExtraTruck *truck = new (memory) CubicExtraTruck;
          ElementHandle hBlend = xml.getFirstChildElement(hExtra, "blend");
          truck->unknown11 = hBlend.pImpl != nullptr ? atoi(xml.getText(hBlend)) : 0;
          truck->unknown12 = 0;
          Array<CubicCurve> *curveArrays = static_cast<Array<CubicCurve> *>(allocator->allocate(num * sizeof(Array<CubicCurve>), alignof(Array<CubicCurve>)));
          binding->unknown40.push_back(curveArrays);
          unknown016(truck->unknown18, curveArrays, num);

          dataName = "cubic_truck_data_";
          dataName += name + 12;
          ElementHandle hCurveData = xml.getFirstChildElement(hExtra, dataName.c_str());
          ElementHandle hCurveCount = xml.getFirstChildElement(hCurveData, "truck_data_count");
          for (u32 i = 0; hCurveCount.pImpl != nullptr; hCurveCount = xml.getNextSiblingElement(hCurveCount, "truck_data_count"), i++) {
            u32 count = atoi(xml.getText(hCurveCount));
            CubicCurve *curves = static_cast<CubicCurve *>(allocator->allocate(count * sizeof(CubicCurve), alignof(CubicCurve)));
            binding->unknown40.push_back(curves);
            unknown016(truck->unknown18[i], curves, count);
          }

          for (u32 i = 0; i < num; i++) {
            dataName = "curve_data_array_";
            dataName += name + 12;
            dataName += "_";
            char number[32];
            sprintf(number, "%d", i);
            dataName += number;
            ElementHandle hCurve = xml.getFirstChildElement(hExtra, dataName.c_str());
            ElementHandle hImpl = xml.getFirstChildElement(hCurve, "impl");
            Array<CubicCurve> &curves = truck->unknown18[i];
            mm::mtl::Vector<mm::mtl::FixStr<32>> array(allocator);
            array.resize(curves.size() * 5);
            parseArrayStr(xml.getText(hImpl), &array);
            for (u32 j = 0; j < curves.size(); j++) {
              CubicCurve &curve = curves[j];
              curve.unknown00 = atof(array[j * 5].c_str());
              curve.unknown04 = atof(array[j * 5 + 1].c_str());
              curve.unknown08 = atof(array[j * 5 + 2].c_str());
              curve.unknown0c = atof(array[j * 5 + 3].c_str());
              curve.unknown10 = atof(array[j * 5 + 4].c_str());
            }
          }
          extraBinding.unknown00 = truck;
        }
        ElementHandle hTruckName = xml.getFirstChildElement(hExtra, "name");
        char *truckName = unknown015(xml.getText(hTruckName), allocator);
        extraBinding.unknown00->unknown08 = truckName;
        binding->unknown40.push_back(truckName);
      }
    }
  }
  return binding;
}

} // namespace anm
