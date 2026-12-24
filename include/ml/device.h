#pragma once
#include <stddef.h>

#include "ml/work_obj.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace ml {

class LanguageInfo;

class Device : public WorkObj, public mm::mtl::PtrSingleton<Device> {
public:
  struct InitParam {
    int unknown00; // Inferred role: ROM mount mode (DevFileNxTh::initializeSDK, 0x7100728a68, tests the first word for 1); original member name unknown.
    u8 _04[0x18 - 0x04];
    size_t unknown18; // Inferred role: size of the file memory pool (DeviceNx::initializeSDK, 0x710070de6c); original member name unknown.
    size_t unknown20; // Inferred role: alignment of the file memory pool; original member name unknown.
  };

  struct SCU {
    void (*unknown00)(void *); // Inferred role: update function; original member name unknown.
    void *unknown08;           // Inferred role: update argument; original member name unknown.
  };

  Device(const char *name, WorkObj *parent);
  ~Device() override {}
  bool wkStandbyLogout() override;
  bool wkStandbyLogin() override;
  static void initializeSDK(const InitParam &param);
  static void finalizeSDK();
  static void create();
  static bool isAllReady();
  static bool isColdStartReady();
  static bool isHotStartDestructed();
  static void createPort(const char *name);
  static void addSubCpuUpdate(void (*update)(void *), void *argument);
  static void removeSubCpuUpdate(void (*update)(void *));
  static void updateSubCpu();
  static u32 jobUpdate(void *argument, void *userData);
  static WorkObj *getException();
  virtual void createDevice() = 0;
  virtual void createDevicePort(const char *name) = 0;

  s32 unknown1b0; // Inferred role: cpu group handle; original member name unknown.
  u8 _1b4[0x1b8 - 0x1b4];
  mm::mtl::FixedList<SCU, 16> unknown1b8; // Inferred role: sub cpu updates; original member name unknown.
  LanguageInfo *m_languageInfo;           // Inferred role: language info; original member name unknown.
};

static_assert(offsetof(Device, unknown1b0) == 0x1b0, "");
static_assert(offsetof(Device, unknown1b8) == 0x1b8, "");
static_assert(offsetof(Device, m_languageInfo) == 0x370, "");

} // namespace ml
