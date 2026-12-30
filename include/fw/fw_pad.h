#pragma once
#include <stddef.h>
#include <string.h>

#include "framework/manager_object.h"
#include "framework/pad/pad_res_event_manager.h"
#include "ml/dev_graph_cb.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/map.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace ml {
struct PadVibrationInfo;
} // namespace ml

namespace fw {

struct UpdateInfo;
struct ResAction;
struct ResActionInfo;
struct ResAxisInfo;
class PadResEvent;

enum VibrationID : int {
  VIBRATION_ID_UNKNOWN_1 = 1,
  VIBRATION_ID_UNKNOWN_2 = 2,
  VIBRATION_ID_UNKNOWN_3 = 3,
  VIBRATION_ID_UNKNOWN_4 = 4,
  VIBRATION_ID_UNKNOWN_6 = 6,
  VIBRATION_ID_UNKNOWN_7 = 7,
  VIBRATION_ID_UNKNOWN_8 = 8,
  VIBRATION_ID_UNKNOWN_9 = 9,
  VIBRATION_ID_UNKNOWN_10 = 10,
  VIBRATION_ID_UNKNOWN_11 = 11,
  VIBRATION_ID_UNKNOWN_13 = 13,
  VIBRATION_ID_UNKNOWN_14 = 14,
  VIBRATION_ID_UNKNOWN_15 = 15,
  VIBRATION_ID_UNKNOWN_16 = 16,
  VIBRATION_ID_UNKNOWN_18 = 18,
  VIBRATION_ID_UNKNOWN_21 = 21,
  VIBRATION_ID_UNKNOWN_22 = 22,
};

struct PadData {
  PadData() { unknown001(); }

  // Inferred role: resets every member to its constructor value; original name unknown. Evidence: the four resets of PadManager::update (0x71001931a4, 0x7100193280,
  // 0x7100193300) and PadManager::replacePadData (0x7100193abc) store the style and connected members first, then zero the first 0x2c bytes, then the pad number, then the thresholds.
  void unknown001() {
    unknown44 = 0;
    unknown40 = false;
    memset(this, 0, offsetof(PadData, m_aRXThreshold));
    unknown3c = -1;
    m_aRXThreshold = 0.2f;
    m_aRYThreshold = 0.2f;
    m_aLXThreshold = 0.2f;
    m_aLYThreshold = 0.2f;
  }

  u32 unknown00;      // Inferred role: hold; original member name unknown.
  u32 unknown04;      // Inferred role: trigger; original member name unknown.
  u32 unknown08;      // Inferred role: release; original member name unknown.
  u32 unknown0c;      // Inferred role: repeat; original member name unknown.
  u32 unknown10;      // Inferred role: double press; original member name unknown.
  u32 unknown14;      // Inferred role: hold longer than the hold time; original member name unknown.
  u32 unknown18;      // Inferred role: count; original member name unknown.
  f32 unknown1c;      // Inferred role: stick x read by LeverReduceProc; original member name unknown.
  f32 unknown20;      // Inferred role: stick y read by LeverReduceProc; original member name unknown.
  f32 unknown24;      // Inferred role: right stick x; original member name unknown.
  f32 unknown28;      // Inferred role: right stick y; original member name unknown.
  f32 m_aRXThreshold; // Inferred role: arx threshold; named after the game accessor fw::PadManager::setARXThreshold.
  f32 m_aRYThreshold; // Inferred role: ary threshold; named after the game accessor fw::PadManager::setARYThreshold.
  f32 m_aLXThreshold; // Inferred role: alx threshold; named after the game accessor fw::PadManager::setALXThreshold.
  f32 m_aLYThreshold; // Inferred role: aly threshold; named after the game accessor fw::PadManager::setALYThreshold.
  int unknown3c;      // Inferred role: pad no; original member name unknown.
  bool unknown40;     // Inferred role: connected; original member name unknown.
  u32 unknown44;      // Inferred role: style; original member name unknown.
};

enum PadActKey {
  PAD_ACT_KEY_UNKNOWN_0,
  PAD_ACT_KEY_UNKNOWN_1,
  PAD_ACT_KEY_UNKNOWN_2,
  PAD_ACT_KEY_UNKNOWN_3,
  PAD_ACT_KEY_UNKNOWN_4,
  PAD_ACT_KEY_UNKNOWN_5,
  PAD_ACT_KEY_UNKNOWN_6,
  PAD_ACT_KEY_UNKNOWN_7,
  PAD_ACT_KEY_UNKNOWN_8,
  PAD_ACT_KEY_UNKNOWN_9,
  PAD_ACT_KEY_UNKNOWN_10,
  PAD_ACT_KEY_UNKNOWN_11,
  PAD_ACT_KEY_UNKNOWN_12,
  PAD_ACT_KEY_UNKNOWN_13,
  PAD_ACT_KEY_UNKNOWN_14,
  PAD_ACT_KEY_UNKNOWN_15,
  PAD_ACT_KEY_UNKNOWN_16,
  PAD_ACT_KEY_UNKNOWN_17,
  PAD_ACT_KEY_UNKNOWN_18,
  PAD_ACT_KEY_UNKNOWN_19,
  PAD_ACT_KEY_UNKNOWN_20,
  PAD_ACT_KEY_UNKNOWN_21,
  PAD_ACT_KEY_UNKNOWN_22,
  PAD_ACT_KEY_UNKNOWN_23,
  PAD_ACT_KEY_UNKNOWN_24,
};

// Evidence: the game's function-local static _ZZN2fw9getPadKeyENS_9PadActKeyEE11PAD_RAW_KEY (0x7100f68eec, 25 words) and no
// out-of-line copy of getPadKey, so every user inlines it.
inline u32 getPadKey(PadActKey key) {
  static const u32 PAD_RAW_KEY[25] = {0x1000, 0x2000, 0x4000, 0x8000,  0x8,       0x4,       0x2,       0x1,       0x20,       0x80,       0x800,      0x10,      0x40,
                                      0x400,  0x200,  0x100,  0x40000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000};
  return PAD_RAW_KEY[key];
}

static_assert(offsetof(PadData, unknown10) == 0x10, "");
static_assert(offsetof(PadData, unknown1c) == 0x1c, "");
static_assert(offsetof(PadData, unknown24) == 0x24, "");
static_assert(offsetof(PadData, unknown28) == 0x28, "");
static_assert(offsetof(PadData, unknown20) == 0x20, "");
static_assert(offsetof(PadData, m_aRXThreshold) == 0x2c, "");
static_assert(offsetof(PadData, unknown40) == 0x40, "");
static_assert(offsetof(PadData, unknown3c) == 0x3c, "");
static_assert(sizeof(PadData) == 0x48, "");

class IPadFilter {
public:
  virtual u32 filterBtn(u32 button) = 0;
  virtual f32 filterALX(f32 x, f32 y) = 0;
  virtual f32 filterALY(f32 x, f32 y) = 0;
  virtual f32 filterARX(f32 x, f32 y) = 0;
  virtual f32 filterARY(f32 x, f32 y) = 0;
  virtual const char *getFilterName() const = 0;
  virtual ~IPadFilter() {}
};

// Evidence: the vtable of the game (1.0.0: 0x71011794f0, 0x70 bytes) holds the vtable of IPadFilter and one more with the destructors only. The second base is
// Singleton<PadFilterStd> (polymorphic through NoncopyableBase, no member): the guarded construction in PadManager::initialize (0x710019273c) stores the two vtable
// pointers only and registers the destructor, which needs a base chain of two levels.
class PadFilterStd : public IPadFilter, public mm::mtl::Singleton<PadFilterStd> {
public:
  u32 filterBtn(u32 button) override;
  f32 filterALX(f32 x, f32 y) override;
  f32 filterALY(f32 x, f32 y) override;
  f32 filterARX(f32 x, f32 y) override;
  f32 filterARY(f32 x, f32 y) override;
  const char *getFilterName() const override;
  ~PadFilterStd() override {}
};

class IPadListener;

struct PadConfigData {
  // Identity mapping: the function-local static of PadManager::getConfigData (1.0.0: 0x71001947a0, guard-initialised) is built by this
  // loop, so it is a constructor, not a constant table; PadManager::config (1.0.0: 0x7100194b28) starts from the same values.
  PadConfigData() {
    for (int i = 0; i < 21; i++) {
      unknown00[i] = i;
    }
  }

  int unknown00[21]; // Inferred role: button id mapped to each button id; original member name unknown.
};

static_assert(sizeof(PadConfigData) == 0x54, "");

class PadManager : public ManagerObject, public mm::mtl::PtrSingleton<PadManager>, public ml::DevGraphCB {
public:
  static const u32 PAD_UNKNOWN_12 = 12;      // Inferred role: maximum number of pads; original name unknown.
  static const f32 ANALOG_TRIGGER_THRESHOLD; // Game symbol fw::PadManager::ANALOG_TRIGGER_THRESHOLD (rodata 0x7100f68eb8, 0.6f); defined in the pad manager unit.

  static const u32 BUTTON_UNKNOWN_32 = 32;   // Inferred role: maximum number of buttons; original name unknown.
  static const u32 LISTENER_UNKNOWN_16 = 16; // Inferred role: maximum number of listeners; original name unknown.

  struct PadWork {
    f32 unknown00; // Inferred role: repeat time; original member name unknown.
    f32 unknown04; // Inferred role: hold time; original member name unknown.
    u32 unknown08; // Inferred role: repeat; original member name unknown.
  };

  typedef mm::mtl::FixedArray<mm::mtl::FixedArray<PadWork, BUTTON_UNKNOWN_32>, PAD_UNKNOWN_12> PadWorkArray;

  static PadData m_nullPad;

  PadManager();
  ~PadManager();
  bool initialize() override;
  bool finalize() override;
  static void stopVibration();
  static bool registListener(IPadListener *listener);
  static void removeListener(IPadListener *listener);
  static void setFilter(int padNo, IPadFilter *filter);
  bool isInitialized() const override;
  const char *getName() const override;
  static void initVibData();
  virtual void debugDraw(int x, int y);
  virtual void update(const UpdateInfo &info);
  void viBeginFrame() override;
  static int getPadMax();
  void makePadData(int padNo);
  void updatePadData(int padNo, PadData &pad, u32 prev, PadWorkArray &works, f32 deltaTime);
  void replacePadData(int padNo);
  u32 updateRepeat(int padNo, const PadData &pad, PadWorkArray &works, f32 deltaTime);
  u32 updateCnt(int padNo, const PadData &pad, PadWorkArray &works, f32 deltaTime);
  u32 updateHold(int padNo, const PadData &pad, PadWorkArray &works, f32 deltaTime);
  static void setRepeatTime(f32 time);
  static void setRepeatTimeFirst(f32 time);
  static void setCntTime(f32 time);
  static void setHoldTime(f32 time);
  static const PadData *getPadData(int padNo);
  static void setControlPadNo(int index, int padNo);
  static void setDebugPadNo(int index, int padNo);
  // Even without a manager the game returns m_nullPad (0x71001940bc). PadRelay::checkAction loads all seven masks before the key loop at 0x71001955d8.
  static const PadData &getControlPadData(int index);
  static const PadData *getDebugPadData(int index);
  static void playVibration(const ml::PadVibrationInfo &info);
  static const char *getPadFilterName(int padNo);
  static void setARXThreshold(int padNo, f32 threshold);
  static void setARYThreshold(int padNo, f32 threshold);
  static void setALXThreshold(int padNo, f32 threshold);
  static void setALYThreshold(int padNo, f32 threshold);
  static void setEnable(int padNo, bool isEnable);
  static void enableDebugDraw(bool isEnable);
  static bool isDebugDraw();
  static void setConfigData(int padNo, const PadConfigData &data);
  static const PadConfigData &getConfigData(int padNo);
  static void config(const char *path);
  void updateControlPadNo(int padNo);

  IPadFilter *m_filter[PAD_UNKNOWN_12];
  mm::mtl::FixedArray<PadData, PAD_UNKNOWN_12> unknown80;             // Inferred role: pads; original member name unknown.
  mm::mtl::FixedArray<PadData, PAD_UNKNOWN_12> unknown3e0;            // Inferred role: pads updated by the second updatePadData loop; original member name unknown.
  PadWorkArray unknown740;                                            // Inferred role: button works of unknown80; original member name unknown.
  PadWorkArray unknown1940;                                           // Inferred role: button works of unknown3e0; original member name unknown.
  mm::mtl::FixedArray<PadData, PAD_UNKNOWN_12> unknown2b40;           // Inferred role: control pad data; original member name unknown.
  mm::mtl::FixedArray<PadData, PAD_UNKNOWN_12> unknown2ea0;           // Inferred role: debug pad data; original member name unknown.
  mm::mtl::FixedArray<PadConfigData, PAD_UNKNOWN_12> m_padConfigData; // Inferred role: configs; original member name unknown.
  int unknown35f0[PAD_UNKNOWN_12];                                    // Inferred role: control pad nos; original member name unknown.
  int unknown3620[PAD_UNKNOWN_12];                                    // Inferred role: debug pad nos; original member name unknown.
  mm::mtl::unknown027<32> unknown3650;                                // Inferred role: enable flags; original member name unknown.
  bool unknown3654;                                                   // Inferred role: debug draw enable; original member name unknown.
  bool unknown3655;                                                   // Inferred role: set once PadManager::initialize has run; original member name unknown.
  u8 _3656[0x3658 - 0x3656];
  long unknown3658; // Inferred role: clock of the last frame begin; original member name unknown.
  f32 unknown3660;  // Inferred role: repeat time; original member name unknown.
  f32 unknown3664;  // Inferred role: repeat time first; original member name unknown.
  f32 m_cntTime;
  f32 m_holdTime;
  int unknown3670; // Inferred role: user select pad no; original member name unknown.
  u8 _3674[0x3678 - 0x3674];
  mm::mtl::FixedQueue<IPadListener *, LISTENER_UNKNOWN_16> unknown3678; // Inferred role: listeners; original member name unknown.
  PadResEventManager m_padResEventManager;                              // Inferred role: pad res event manager; original member name unknown.
};

static_assert(offsetof(PadManager, m_filter) == 0x20, "");
static_assert(offsetof(PadManager, unknown80) == 0x80, "");
static_assert(offsetof(PadManager, unknown3e0) == 0x3e0, "");
static_assert(offsetof(PadManager, unknown740) == 0x740, "");
static_assert(offsetof(PadManager, unknown1940) == 0x1940, "");
static_assert(offsetof(PadManager, unknown2b40) == 0x2b40, "");
static_assert(offsetof(PadManager, unknown2ea0) == 0x2ea0, "");
static_assert(offsetof(PadManager, unknown35f0) == 0x35f0, "");
static_assert(offsetof(PadManager, unknown3650) == 0x3650, "");
static_assert(offsetof(PadManager, m_padConfigData) == 0x3200, "");
static_assert(offsetof(PadManager, unknown3660) == 0x3660, "");
static_assert(offsetof(PadManager, unknown3658) == 0x3658, "");
static_assert(offsetof(PadManager, unknown3678) == 0x3678, "");
static_assert(offsetof(PadManager, m_padResEventManager) == 0x3708, "");

class IPadListener {
public:
  IPadListener();

  // Inferred role: first virtual of the listener interface, pure in the game (its vtable slot at 0x71011792e0 is null) and the
  // reason the game only has the base object constructor symbol (C2); signature and original name unknown.
  virtual void unknown001() = 0;
  virtual ~IPadListener();
};

static_assert(sizeof(IPadListener) == 0x08, "");

class alignas(8) PadRelay {
public:
  PadRelay();
  ~PadRelay();
  void bind(int padNo, int, mm::mtl::IAllocator *allocator);
  void unbind();
  void update();
  void updateAction(const PadResEvent &event);
  void updateAxis(const PadResEvent &event);
  bool checkAction(const ResAction &action);
  void invokeAction(const ResActionInfo &info);
  void invokeAxis(const ResAxisInfo &info);
  template <typename T, typename F> void bindAction(const char *name, T *object, F function);
  template <typename T, typename F> void bindAxis(const char *name, T *object, F function);

  s32 unknown00;                                                               // Inferred role: pad number; original member name unknown.
  u32 unknown04;                                                               // Inferred role: pad type; original member name unknown.
  mm::mtl::Map<mm::mtl::FixStr<32>, mm::mtl::Delegate<void()>> unknown08;      // Inferred role: action delegates by name; original member name unknown.
  mm::mtl::Map<mm::mtl::FixStr<32>, mm::mtl::Delegate<void(float)>> unknown20; // Inferred role: axis delegates by name; original member name unknown.
};

static_assert(sizeof(PadRelay) == 0x38, "");

template <typename T, typename F> void PadRelay::bindAction(const char *name, T *object, F function) {
  mm::mtl::FixStr<32> key(name);
  unknown08.insert(mm::mtl::MapPair<mm::mtl::FixStr<32>, mm::mtl::Delegate<void()>>(key, mm::mtl::Delegate<void()>()));
  mm::mtl::Map<mm::mtl::FixStr<32>, mm::mtl::Delegate<void()>>::iterator it = unknown08.find(key);
  if (it != unknown08.end()) {
    it->second.bind(object, function);
  }
}

template <typename T, typename F> void PadRelay::bindAxis(const char *name, T *object, F function) {
  mm::mtl::FixStr<32> key(name);
  unknown20.insert(mm::mtl::MapPair<mm::mtl::FixStr<32>, mm::mtl::Delegate<void(float)>>(key, mm::mtl::Delegate<void(float)>()));
  mm::mtl::Map<mm::mtl::FixStr<32>, mm::mtl::Delegate<void(float)>>::iterator it = unknown20.find(key);
  if (it != unknown20.end()) {
    it->second.bind(object, function);
  }
}

} // namespace fw
