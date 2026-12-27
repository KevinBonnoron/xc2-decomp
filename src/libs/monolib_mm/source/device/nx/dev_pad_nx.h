#pragma once
#include <stddef.h>

#include "ml/dev_pad.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/unique_ptr.h"
#include "nn/hid.h"
#include "types.h"

namespace ml {
class WorkObj;

class DevPadNx : public DevPad {
public:
  class Impl {
  public:
    // Inferred roles from updateTpad (0x7100725f6c); original flag names and type name unknown.
    enum unknown001 {
      UNKNOWN001_UNKNOWN_0 = 1 << 0,   // Y
      UNKNOWN001_UNKNOWN_1 = 1 << 1,   // B
      UNKNOWN001_UNKNOWN_2 = 1 << 2,   // A
      UNKNOWN001_UNKNOWN_3 = 1 << 3,   // X
      UNKNOWN001_UNKNOWN_4 = 1 << 4,   // L
      UNKNOWN001_UNKNOWN_5 = 1 << 5,   // R
      UNKNOWN001_UNKNOWN_6 = 1 << 6,   // ZL
      UNKNOWN001_UNKNOWN_7 = 1 << 7,   // ZR
      UNKNOWN001_UNKNOWN_8 = 1 << 8,   // Minus
      UNKNOWN001_UNKNOWN_9 = 1 << 9,   // Plus
      UNKNOWN001_UNKNOWN_10 = 1 << 10, // StickL
      UNKNOWN001_UNKNOWN_11 = 1 << 11, // StickR
      UNKNOWN001_UNKNOWN_12 = 1 << 12, // Up
      UNKNOWN001_UNKNOWN_13 = 1 << 13, // Right
      UNKNOWN001_UNKNOWN_14 = 1 << 14, // Down
      UNKNOWN001_UNKNOWN_15 = 1 << 15, // Left
      UNKNOWN001_UNKNOWN_19 = 1 << 19, // LeftSL
      UNKNOWN001_UNKNOWN_20 = 1 << 20, // LeftSR
      UNKNOWN001_UNKNOWN_21 = 1 << 21, // RightSL
      UNKNOWN001_UNKNOWN_22 = 1 << 22, // RightSR
      UNKNOWN001_UNKNOWN_23 = 1 << 23, // StickLUp
      UNKNOWN001_UNKNOWN_24 = 1 << 24, // StickLRight
      UNKNOWN001_UNKNOWN_25 = 1 << 25, // StickLDown
      UNKNOWN001_UNKNOWN_26 = 1 << 26, // StickLLeft
      UNKNOWN001_UNKNOWN_27 = 1 << 27, // StickRUp
      UNKNOWN001_UNKNOWN_28 = 1 << 28, // StickRRight
      UNKNOWN001_UNKNOWN_29 = 1 << 29, // StickRDown
      UNKNOWN001_UNKNOWN_30 = 1 << 30, // StickRLeft
    };

    // Evidence for the size: Impl::Impl constructs two FixedArray<PadData, 4> at 0x3638 and 0x3c38. FixedArray's
    // constructor constructs the vibration objects: VibrationTarget at 0x80 and 0xc8, VibrationNodeConnection at
    // 0x110 and 0x148 (0x710073b950-0x710073b98c).
    struct PadData {
      // initializeVibration (0x7100725bbc) steps by 0x20, writing a handle, device info and two amplitude/frequency pairs.
      // Inferred role: vibration device state; original type and member names unknown.
      struct unknown002 {
        nn::hid::VibrationDeviceHandle unknown00;
        nn::hid::VibrationDeviceInfo unknown04;
        u32 unknown0c;
        f32 unknown10[4];
      };

      PadData()
          : m_localBtn(0), m_localALX(0.0f), m_localALY(0.0f), m_localARX(0.0f), m_localARY(0.0f), m_localConnect(false), m_localStyle(0), unknown1c(0), unknown78(0.0f), unknown7c(false),
            unknown7d(false) {}

      // Inferred role: reset input and vibration state without replacing the SDK objects; original name unknown.
      void unknown004() {
        m_localBtn = 0;
        m_localALX = 0.0f;
        m_localALY = 0.0f;
        m_localARX = 0.0f;
        m_localARY = 0.0f;
        m_localConnect = false;
        m_localStyle = 0;
        unknown1c = 0;
        for (auto &device : unknown20) {
          device = {};
        }
        m_padVibrationInfo = PadVibrationInfo();
        unknown78 = 0.0f;
        unknown7c = false;
        unknown7d = false;
      }

      u32 m_localBtn; // Inferred role: button flags; original member name unknown.
      f32 m_localALX; // Inferred role: left stick x; original member name unknown.
      f32 m_localALY; // Inferred role: left stick y; original member name unknown.
      f32 m_localARX; // Inferred role: right stick x; original member name unknown.
      f32 m_localARY; // Inferred role: right stick y; original member name unknown.
      bool m_localConnect;
      u8 _15[0x18 - 0x15];
      u32 m_localStyle;
      s32 unknown1c;                       // Inferred role: vibration device count; original member name unknown.
      unknown002 unknown20[2];             // Inferred role: vibration devices; original member name unknown.
      PadVibrationInfo m_padVibrationInfo; // Inferred role: vibration requested by playVibration; original member name unknown.
      f32 unknown78;                       // Inferred role: vibration time; original member name unknown.
      bool unknown7c;                      // Inferred role: vibration playing; original member name unknown.
      bool unknown7d;                      // Inferred role: vibration initialized; original member name unknown.
      u8 _7e[0x80 - 0x7e];
      nn::hid::VibrationTarget unknown80;          // Inferred role: left vibration target; original member name unknown.
      nn::hid::VibrationTarget unknownc8;          // Inferred role: right vibration target; original member name unknown.
      nn::hid::VibrationNodeConnection unknown110; // Inferred role: left vibration connection; original member name unknown.
      nn::hid::VibrationNodeConnection unknown148; // Inferred role: right vibration connection; original member name unknown.
    };

    // FixedArray<VibPlayerData, 64>::~FixedArray (0x710073c61c) gives the element name and count.
    struct VibPlayerData {
      VibPlayerData() : unknown00(nullptr), unknown08(0), unknown10(-1) {}

      void *unknown00; // Inferred role: vibration data; original member name unknown.
      u64 unknown08;   // Inferred role: size of the vibration data; original member name unknown.
      s32 unknown10;   // Inferred role: vibration id; original member name unknown.
      u8 _14[0x18 - 0x14];
      nn::hid::VibrationPlayer unknown18; // Inferred role: player; original member name unknown.
    };

    Impl();
    void initPad();
    void stateInitialize(f32 time);
    void stateFinalize(f32 time);
    void stateUpdate(f32 time);
    void updatePad(f32 time);
    void updateNpad();
    void unknown007(PadData &data);
    template <typename T> void updateTpad(PadData &data, const T &state);
    void updateDebugPad(PadData &data);
    void release();

    // Type names from the three initializeVibration instantiations at 0x7100725af4, 0x7100725c74 and 0x7100725df4.
    struct PadFullKeyState;
    struct PadHandheldState;
    struct PadJoyDualState;
    template <typename T> void initializeVibration(u32 id, PadData &data);
    void loadVibration(u32 id, void *data, unsigned long size);
    void stopVibration(PadData &data);
    void playVibration(PadData &data, const PadVibrationInfo &info);
    nn::hid::VibrationPlayer *getVibPlayer(u32 id);
    // Inferred role: returns the pad that padNo selects; original function name unknown. The table is indexed through
    // its base pointer: a direct FixedArray index gives a branch where the game has a select.
    PadData &unknown003(int padNo) {
      PadData *pads = unknown3638.begin();
      if (unknown4548 == padNo) {
        return unknown4238;
      }
      if (padNo == 4) {
        return unknown4540 >= 0 ? pads[unknown4540] : unknown43b8;
      }
      return padNo < 4 ? pads[padNo] : unknown43b8;
    }

    mm::mtl::Delegate<void(f32)> unknown0000; // Inferred role: update callback bound by stateInitialize; original member name unknown.
    s32 unknown20;                            // Inferred role: state of the pad update, 2 updates the npads; original member name unknown.
    u32 unknown24[4];                         // Inferred role: npad ids of the pads; original member name unknown.
    u8 _0034[0x38 - 0x34];
    mm::mtl::FixedArray<VibPlayerData, 64> unknown38; // Inferred role: vibration entries; original member name unknown.
    mm::mtl::FixedArray<PadData, 4> unknown3638;      // Inferred role: player pads; original member name unknown.
    mm::mtl::FixedArray<PadData, 4> unknown3c38;      // Inferred role: second pad table; original member name unknown.
    PadData unknown4238;                              // Inferred role: pad that unknown4548 selects; original member name unknown.
    PadData unknown43b8;                              // Inferred role: pad used when no player pad matches; original member name unknown.
    s32 unknown4538;                                  // Inferred role: unknown, nothing reads it; zeroed by Impl::Impl with unknown453c; original member name unknown.
    s32 unknown453c;                                  // Inferred role: pad count set by initPad; original member name unknown.
    s32 unknown4540;                                  // Inferred role: pad index; original member name unknown.
    s32 unknown4544;                                  // Inferred role: user select pad id; original member name unknown.
    s32 unknown4548;                                  // Inferred role: pad id that maps to unknown4238; only ever -1 in this build; original member name unknown.
    s32 unknown454c;                                  // Inferred role: loop counter; incremented by Impl::updateNpad and never read; original member name unknown.
    s32 unknown4550;                                  // Inferred role: id of the vibration playing; original member name unknown.
  };

  DevPadNx(const char *name, WorkObj *parent);
  ~DevPadNx() override;
  static void setUserSelectControllerID(u32 id);
  bool isLocalConnect(int padNo) const override;
  u32 getLocalStyle(int padNo) const override;
  int getLocalUserSelectPadID() const override;
  u32 getLocalBtn(int padNo) const override;
  f32 getLocalALX(int padNo) const override;
  f32 getLocalALY(int padNo) const override;
  f32 getLocalARX(int padNo) const override;
  f32 getLocalARY(int padNo) const override;
  void playLocalVibration(int padNo, const PadVibrationInfo &info) override;
  void stopLocalVibration(int padNo) override;
  void loadLocalVibration(u32 id, void *data, unsigned long size) override;
  void updateDevice(f32 time) override;
  bool createDevice() override;
  void releaseDevice() override;

  mm::mtl::UniquePtr<Impl> unknown548; // Inferred role: implementation; original member name unknown.
};

static_assert(offsetof(DevPadNx::Impl::PadData, m_localALX) == 0x04, "");
static_assert(offsetof(DevPadNx::Impl::PadData, m_localARY) == 0x10, "");
static_assert(offsetof(DevPadNx::Impl::PadData, m_localConnect) == 0x14, "");
static_assert(offsetof(DevPadNx::Impl::PadData, m_localStyle) == 0x18, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown1c) == 0x1c, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown20) == 0x20, "");
static_assert(sizeof(DevPadNx::Impl::PadData::unknown002) == 0x20, "");
static_assert(offsetof(DevPadNx::Impl::PadData, m_padVibrationInfo) == 0x60, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown78) == 0x78, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown7c) == 0x7c, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown80) == 0x80, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknownc8) == 0xc8, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown110) == 0x110, "");
static_assert(offsetof(DevPadNx::Impl::PadData, unknown148) == 0x148, "");
static_assert(sizeof(DevPadNx::Impl::PadData) == 0x180, "");
static_assert(offsetof(DevPadNx::Impl::VibPlayerData, unknown18) == 0x18, "");
static_assert(sizeof(DevPadNx::Impl::VibPlayerData) == 0xd8, "");
static_assert(offsetof(DevPadNx::Impl, unknown20) == 0x0020, "");
static_assert(offsetof(DevPadNx::Impl, unknown24) == 0x0024, "");
static_assert(offsetof(DevPadNx::Impl, unknown38) == 0x0038, "");
static_assert(offsetof(DevPadNx::Impl, unknown3638) == 0x3638, "");
static_assert(offsetof(DevPadNx::Impl, unknown3c38) == 0x3c38, "");
static_assert(offsetof(DevPadNx::Impl, unknown4238) == 0x4238, "");
static_assert(offsetof(DevPadNx::Impl, unknown43b8) == 0x43b8, "");
static_assert(offsetof(DevPadNx::Impl, unknown4538) == 0x4538, "");
static_assert(offsetof(DevPadNx::Impl, unknown453c) == 0x453c, "");
static_assert(offsetof(DevPadNx::Impl, unknown4540) == 0x4540, "");
static_assert(offsetof(DevPadNx::Impl, unknown4544) == 0x4544, "");
static_assert(offsetof(DevPadNx::Impl, unknown4548) == 0x4548, "");
static_assert(offsetof(DevPadNx::Impl, unknown454c) == 0x454c, "");
static_assert(offsetof(DevPadNx::Impl, unknown4550) == 0x4550, "");
static_assert(sizeof(DevPadNx::Impl) == 0x4558, "");
static_assert(offsetof(DevPadNx, unknown548) == 0x548, "");

} // namespace ml
