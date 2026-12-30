#include <ctype.h>
#include <math.h>
#include <string.h>

#include "framework/debug/debug_draw.h"
#include "framework/manager_object.h"
#include "framework/resource/common_resource.h"
#include "framework/sound/sound_manager.h"
#include "fw/fw_pad.h"
#include "fw/fw_update_info.h"
#include "ml/controller_applet.h"
#include "ml/dev_clock.h"
#include "ml/dev_file_th.h"
#include "ml/dev_pad.h"
#include "ml/dev_perf.h"
#include "ml/ini_parser.h"
#include "ml/ml_mem.h"
#include "ml/work_cpu.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "types.h"

namespace fw {

namespace detail {

template <typename T> int getPadNo(const T &name) {
  static const char *padNames[] = {
      "pad0", "pad1", "pad2", "pad3", "pad4", "pad5", "pad6", "pad7"}; // Name from the game symbol _ZZN2fw6detail8getPadNoIN2mm3mtl6FixStrILi32EEEEEiRKT_E8padNames; also in torna.
  for (int i = 0; i < 8; i++) {
    if (strcmp(name.c_str(), padNames[i]) == 0) {
      return i;
    }
  }

  return -1;
}

template int getPadNo<mm::mtl::FixStr<32>>(const mm::mtl::FixStr<32> &);

} // namespace detail

PadManager::PadManager() : unknown740(), unknown1940() { initialize(); }

PadManager::~PadManager() {}

bool PadManager::initialize() {
  if (!isInitialized()) {
    unknown80.assign(PadData());
    unknown3e0.assign(PadData());
    unknown3650.clear();
    memset(&unknown740, 0, sizeof(unknown740));
    memset(&unknown1940, 0, sizeof(unknown1940));
    for (int i = 0; i < 32; i++) {
      unknown3650.set(i);
    }
    unknown3660 = 0.1f;
    unknown3664 = 0.5f;
    m_cntTime = 0.0f;
    m_holdTime = 0.4f;
    unknown3655 = true;
    for (u32 i = 0; i < PAD_UNKNOWN_12; i++) {
      m_filter[i] = mm::mtl::Singleton<PadFilterStd>::getPtr();
    }
    for (u32 i = 0; i < PAD_UNKNOWN_12; i++) {
      unknown2b40[i].unknown001();
      unknown35f0[i] = i;
      unknown2ea0[i].unknown001();
      unknown3620[i] = i == 0 ? 9 : i;
      m_padConfigData[i] = PadConfigData();
    }
    ml::DevClock::getClockNow(unknown3658);
    unknown3654 = false;
    unknown3670 = -1;
  }
  return true;
}

bool PadManager::registListener(IPadListener *listener) {
  PadManager *manager = get();
  if (manager != nullptr) {
    if (manager->unknown3678.find(listener) == manager->unknown3678.end()) {
      manager->unknown3678.push(listener);
    }
  }
  return manager != nullptr;
}

IPadListener::IPadListener() { PadManager::registListener(this); }

IPadListener::~IPadListener() { PadManager::removeListener(this); }

void PadManager::removeListener(IPadListener *listener) {
  if (get() != nullptr) {
    get()->unknown3678.remove(listener);
  }
}

bool PadManager::finalize() {
  stopVibration();
  return true;
}

void PadManager::stopVibration() {
  PadManager *manager = get();
  if (manager != nullptr && manager->unknown2b40[0].unknown40 && manager->unknown2b40[0].unknown3c != -1) {
    ml::DevPad::stopVibration(manager->unknown2b40[0].unknown3c);
  }
}

void PadManager::setFilter(int padNo, IPadFilter *filter) { get()->m_filter[padNo] = filter; }

int PadManager::getPadMax() { return ml::DevPad::getPadMax(); }

void PadManager::makePadData(int padNo) {
  IPadFilter *filter = m_filter[padNo];
  f32 alx = ml::DevPad::getALX(padNo, false);
  f32 aly = ml::DevPad::getALY(padNo, false);
  f32 arx = ml::DevPad::getARX(padNo, false);
  f32 ary = ml::DevPad::getARY(padNo, false);
  u32 btn = ml::DevPad::getBtn(padNo);
  u32 down = ml::DevPad::getDown(padNo);
  u32 up = ml::DevPad::getUp(padNo);
  u32 dbl = ml::DevPad::getDbl(padNo);
  if (__builtin_isnan(alx)) {
    alx = 0.0f;
  }
  if (__builtin_isnan(aly)) {
    aly = 0.0f;
  }
  if (__builtin_isnan(arx)) {
    arx = 0.0f;
  }
  if (__builtin_isnan(ary)) {
    ary = 0.0f;
  }
  unknown80[padNo].unknown00 = filter->filterBtn(btn);
  unknown80[padNo].unknown04 = filter->filterBtn(down);
  unknown80[padNo].unknown08 = filter->filterBtn(up);
  unknown80[padNo].unknown10 = filter->filterBtn(dbl);
  unknown80[padNo].unknown1c = filter->filterALX(alx, aly);
  unknown80[padNo].unknown20 = filter->filterALY(alx, aly);
  unknown80[padNo].unknown24 = filter->filterARX(arx, ary);
  unknown80[padNo].unknown28 = filter->filterARY(arx, ary);
  replacePadData(padNo);
}

// Inferred role: pad key of each button id of a pad config (index 0 unused); original name unknown. The game keeps it in writable data (0x71011793c8).
static const u32 unknown002[17] = {0, 0x1000, 0x2000, 0x4000, 0x8000, 0x8, 0x4, 0x2, 0x1, 0x20, 0x80, 0x800, 0x10, 0x40, 0x400, 0x200, 0x100};

// Inferred role: stick value a pad config id stands for; original name unknown.
static void unknown003(const PadData &pad, int id, f32 &out) {
  switch (id) {
  case -17:
    out = -pad.unknown1c;
    break;
  case -18:
    out = -pad.unknown20;
    break;
  case -19:
    out = -pad.unknown24;
    break;
  case -20:
    out = -pad.unknown28;
    break;
  case 17:
    out = pad.unknown1c;
    break;
  case 18:
    out = pad.unknown20;
    break;
  case 19:
    out = pad.unknown24;
    break;
  case 20:
    out = pad.unknown28;
    break;
  default:
    out = 0.0f;
    break;
  }
}

// The reset is the in-place PadData::unknown001 (the same stores as the four resets of PadManager::update); with `dst = PadData()` the memset goes through a stack
// temporary that GVN cannot forward, and the loop below keeps no member of dst in a register where the game keeps dst.unknown00 (0x7100193abc, 219 instructions).
void PadManager::replacePadData(int padNo) {
  const PadData &src = unknown80[padNo];
  PadData &dst = unknown3e0[padNo];
  dst.unknown001();
  dst.m_aRXThreshold = src.m_aRXThreshold;
  dst.m_aRYThreshold = src.m_aRYThreshold;
  dst.m_aLXThreshold = src.m_aLXThreshold;
  dst.m_aLYThreshold = src.m_aLYThreshold;
  const PadConfigData &config = m_padConfigData[padNo];
  for (int i = 1; i < 17; i++) {
    int id = config.unknown00[i];
    if (id != 0) {
      u32 from = unknown002[id];
      u32 to = unknown002[i];
      if ((src.unknown00 & from) != 0) {
        dst.unknown00 |= to;
      }
      if ((src.unknown04 & from) != 0) {
        dst.unknown04 |= to;
      }
      if ((src.unknown08 & from) != 0) {
        dst.unknown08 |= to;
      }
      if ((src.unknown10 & from) != 0) {
        dst.unknown10 |= to;
      }
    }
  }
  for (int i = 0; i < 4; i++) {
    int id = config.unknown00[17 + i];
    if (id != 0) {
      switch (i) {
      case 0:
        unknown003(src, id, dst.unknown1c);
        break;
      case 1:
        unknown003(src, id, dst.unknown20);
        break;
      case 2:
        unknown003(src, id, dst.unknown24);
        break;
      case 3:
        unknown003(src, id, dst.unknown28);
        break;
      }
    }
  }
}

void PadManager::update(const UpdateInfo &info) {
  u32 padMax = ml::DevPad::getPadMax();
  for (u32 i = 0; i != padMax; i++) {
    if (unknown3650.test(i)) {
      u32 prev = unknown80[i].unknown00;
      u32 prevReplaced = unknown3e0[i].unknown00;
      makePadData(i);
      updatePadData(i, unknown80[i], prev, unknown740, info.unknown00);
      updatePadData(i, unknown3e0[i], prevReplaced, unknown1940, info.unknown00);
    } else {
      unknown80[i].unknown001();
      unknown3e0[i].unknown001();
    }
  }
  updateControlPadNo(0);
  for (u32 i = 0; i < PAD_UNKNOWN_12; i++) {
    int padNo = unknown35f0[i];
    if (padNo >= 0) {
      unknown2b40[i] = unknown3e0[padNo];
    } else {
      unknown2b40[i].unknown001();
    }
  }
  for (u32 i = 0; i < PAD_UNKNOWN_12; i++) {
    int padNo = unknown3620[i];
    if (padNo >= 0) {
      unknown2ea0[i] = unknown80[padNo];
    } else {
      unknown2ea0[i].unknown001();
    }
  }
}

// Inferred role: turns one stick axis into its two digital keys (hold, trigger and release); original name unknown.
static void unknown004(PadData &pad, f32 axis, u32 prev, u32 positive, u32 negative) {
  u32 mask = ~(positive | negative);
  pad.unknown00 &= mask;
  pad.unknown08 &= mask;
  pad.unknown04 &= mask;
  if (fabsf(axis) > 0.6f) {
    u32 trigger = pad.unknown04;
    if (axis > 0.0f) {
      pad.unknown00 |= positive;
      if ((prev & positive) == 0) {
        pad.unknown04 = trigger | positive;
      } else {
        pad.unknown04 = trigger;
      }
    } else {
      pad.unknown00 |= negative;
      if ((prev & negative) == 0) {
        pad.unknown04 = trigger | negative;
      } else {
        pad.unknown04 = trigger;
      }
    }
  } else if ((prev & positive) != 0) {
    pad.unknown08 |= positive;
  } else if ((prev & negative) != 0) {
    pad.unknown08 |= negative;
  }
}

// Inferred role: whether the stick lies inside the dead zone given by the two thresholds; original name unknown.
static bool unknown005(f32 thresholdX, f32 thresholdY, f32 x, f32 y) { return x * x + y * y < thresholdX * thresholdX + thresholdY * thresholdY; }

void PadManager::updatePadData(int padNo, PadData &pad, u32 prev, PadWorkArray &works, f32 deltaTime) {
  pad.unknown40 = ml::DevPad::isConnectPad(padNo);
  pad.unknown44 = ml::DevPad::getStylePad(padNo);
  pad.unknown3c = padNo;
  unknown004(pad, pad.unknown1c, prev, getPadKey(PAD_ACT_KEY_UNKNOWN_18), getPadKey(PAD_ACT_KEY_UNKNOWN_20));
  unknown004(pad, pad.unknown20, prev, getPadKey(PAD_ACT_KEY_UNKNOWN_17), getPadKey(PAD_ACT_KEY_UNKNOWN_19));
  unknown004(pad, pad.unknown24, prev, getPadKey(PAD_ACT_KEY_UNKNOWN_22), getPadKey(PAD_ACT_KEY_UNKNOWN_24));
  unknown004(pad, pad.unknown28, prev, getPadKey(PAD_ACT_KEY_UNKNOWN_21), getPadKey(PAD_ACT_KEY_UNKNOWN_23));
  pad.unknown0c = updateRepeat(padNo, pad, works, deltaTime);
  pad.unknown18 = updateCnt(padNo, pad, works, deltaTime);
  pad.unknown14 = updateHold(padNo, pad, works, deltaTime);
  if (unknown005(pad.m_aLXThreshold, pad.m_aLYThreshold, pad.unknown1c, pad.unknown20)) {
    pad.unknown1c = 0.0f;
    pad.unknown20 = 0.0f;
  }
  if (unknown005(pad.m_aRXThreshold, pad.m_aRYThreshold, pad.unknown24, pad.unknown28)) {
    pad.unknown24 = 0.0f;
    pad.unknown28 = 0.0f;
  }
}

u32 PadManager::updateRepeat(int padNo, const PadData &pad, PadWorkArray &works, f32 deltaTime) {
  u32 repeat = pad.unknown04;
  for (u32 i = 0; i < BUTTON_UNKNOWN_32; i++) {
    PadWork &work = works[padNo][i];
    if ((pad.unknown00 & 1 << i) != 0) {
      work.unknown00 += deltaTime;
      if (work.unknown00 >= (!work.unknown08 ? unknown3664 : unknown3660)) {
        repeat |= 1 << i;
        work.unknown00 = 0.0f;
        work.unknown08 = true;
      }
    } else {
      work.unknown00 = 0.0f;
      work.unknown08 = false;
    }
  }

  return repeat;
}

u32 PadManager::updateCnt(int padNo, const PadData &pad, PadWorkArray &works, f32 deltaTime) {
  u32 cnt = 0;
  for (u32 i = 0; i < BUTTON_UNKNOWN_32; i++) {
    PadWork &work = works[padNo][i];
    if ((pad.unknown00 & 1 << i) == 0 && m_cntTime < work.unknown04 && work.unknown04 < m_holdTime) {
      cnt |= 1 << i;
    }
  }

  return cnt;
}

u32 PadManager::updateHold(int padNo, const PadData &pad, PadWorkArray &works, f32 deltaTime) {
  u32 hold = 0;
  for (u32 i = 0; i < BUTTON_UNKNOWN_32; i++) {
    PadWork &work = works[padNo][i];
    if ((pad.unknown00 & 1 << i) != 0) {
      if (work.unknown04 > m_holdTime) {
        hold |= 1 << i;
      } else {
        work.unknown04 += deltaTime;
      }
    } else {
      work.unknown04 = 0.0f;
    }
  }

  return hold;
}

void PadManager::setRepeatTime(f32 time) {
  PadManager *manager = get();
  ml::DevPad::setRepeatTime(time);
  manager->unknown3660 = time;
}

void PadManager::setRepeatTimeFirst(f32 time) {
  PadManager *manager = get();
  ml::DevPad::setRepeatTime(time);
  manager->unknown3664 = time;
}

void PadManager::setCntTime(f32 time) { get()->m_cntTime = time; }

void PadManager::setHoldTime(f32 time) { get()->m_holdTime = time; }

bool PadManager::isInitialized() const {
  if (!ml::DevPad::isInitialized()) {
    return false;
  }

  return ManagerObject::isInitialized();
}

const PadData *PadManager::getPadData(int padNo) {
  PadManager *manager = get();
  if (manager != nullptr && static_cast<u32>(padNo) < PAD_UNKNOWN_12) {
    return &manager->unknown80[padNo];
  }

  return &m_nullPad;
}

void PadManager::setControlPadNo(int index, int padNo) {
  PadManager *manager = get();
  if (manager != nullptr) {
    manager->unknown35f0[index] = padNo;
  }
}

void PadManager::setDebugPadNo(int index, int padNo) {
  PadManager *manager = get();
  if (manager != nullptr) {
    manager->unknown3620[index] = padNo;
  }
}

const PadData &PadManager::getControlPadData(int index) {
  PadManager *manager = get();
  return manager == nullptr ? m_nullPad : manager->unknown2b40[index];
}

const PadData *PadManager::getDebugPadData(int index) {
  PadManager *manager = get();
  return manager == nullptr ? &m_nullPad : &manager->unknown2ea0[index];
}

void PadManager::playVibration(const ml::PadVibrationInfo &info) {
  PadManager *manager = get();
  if (manager != nullptr && manager->unknown2b40[0].unknown40 && manager->unknown2b40[0].unknown3c != -1) {
    ml::DevPad::playVibration(manager->unknown2b40[0].unknown3c, info);
  }
}

const char *PadManager::getPadFilterName(int padNo) {
  IPadFilter *filter = get()->m_filter[padNo];
  if (filter != nullptr) {
    return filter->getFilterName();
  }

  return "none";
}

void PadManager::setARXThreshold(int padNo, f32 threshold) { get()->unknown80[padNo].m_aRXThreshold = threshold; }

void PadManager::setARYThreshold(int padNo, f32 threshold) { get()->unknown80[padNo].m_aRYThreshold = threshold; }

void PadManager::setALXThreshold(int padNo, f32 threshold) { get()->unknown80[padNo].m_aLXThreshold = threshold; }

void PadManager::setALYThreshold(int padNo, f32 threshold) { get()->unknown80[padNo].m_aLYThreshold = threshold; }

void PadManager::setEnable(int padNo, bool isEnable) { get()->unknown3650.set(padNo, isEnable); }

void PadManager::viBeginFrame() {
  if (get() != nullptr) {
    if (!isInitialized()) {
      ml::DevClock::getClockNow(unknown3658);
      return;
    }

    f32 time;
    ml::DevClock::getTimeNow(time, unknown3658);
    UpdateInfo info;
    info.unknown00 = time;
    info.unknown04 = time;
    update(info);
    ml::DevClock::getClockNow(unknown3658);
    for (mm::mtl::FixedQueue<IPadListener *, LISTENER_UNKNOWN_16>::iterator it = unknown3678.begin(); it != unknown3678.end(); ++it) {
      (*it)->unknown001();
    }
  }
}

void PadManager::enableDebugDraw(bool isEnable) {
  PadManager *manager = get();
  if (manager != nullptr) {
    manager->unknown3654 = isEnable;
  }
}

void PadManager::debugDraw(int x, int y) {
  if (!isInitialized() || !unknown3654) {
    return;
  }
  for (u32 i = 0; i < 2; i++) {
    int cross = x + 16;
    int left = x + 40;
    int right = x + 72;
    int top = y + i * 72;
    const PadData *pad = &getControlPadData(i);
    debug::drawFontColor(mm::Col4::white);
    u32 hold = pad->unknown00;
    if ((hold & 0x3000) == 0x3000) {
      debug::drawFont(cross, top, "／");
    } else if ((hold & 0x6000) == 0x6000) {
      debug::drawFont(cross, top + 16, "＼");
    } else if ((hold & 0x9000) == 0x9000) {
      debug::drawFont(x, top, "＼");
    } else if ((hold & 0xc000) == 0xc000) {
      debug::drawFont(x, top + 16, "／");
    } else if ((hold & 0x2000) != 0) {
      debug::drawFont(cross, top, "＿");
    } else if ((hold & 0x8000) != 0) {
      debug::drawFont(x, top, "＿");
    } else if ((hold & 0x1000) != 0) {
      debug::drawFont(cross, top, "|");
    } else if ((pad->unknown00 & 0x4000) != 0) {
      debug::drawFont(cross, top + 16, "|");
    }
    auto drawButton = [pad, top](u32 mask, int base, int dx, int dy, const char *label) {
      if ((pad->unknown00 & mask) != 0) {
        debug::drawFont(base + dx, top + dy, label);
      }
    };
    drawButton(0x100, x, 0, 0, "SEL");
    const struct {
      u32 unknown00;            // Inferred role: direction mask; original name unknown.
      int unknown04, unknown08; // Inferred role: label offsets; original names unknown.
      const char *unknown10;    // Inferred role: label; original name unknown.
    } directions[] = {{0x4, 16, 8, "R"}, {0x1, 0, 8, "L"}, {0x8, 8, 0, "U"}, {0x2, 8, 16, "D"}};
    for (const auto &button : directions) {
      drawButton(button.unknown00, left, button.unknown04, button.unknown08, button.unknown10);
    }
    drawButton(0x200, left, 0, 0, "STA");
    auto drawRow = [&](int dy, int shift, const char *first, const char *second, const char *third) {
      drawButton(0x10 << shift, right, 0, dy, first);
      drawButton(0x40 << shift, right, 16, dy, second);
      drawButton(0x400 << shift, right, 32, dy, third);
    };
    drawRow(0, 1, "R1", "R2", "R3");
    drawRow(16, 0, "L1", "L2", "L3");
    mm::Pnt<s32> start(x + 18, top + 64);
    mm::Pnt<s32> end;
    end.x = static_cast<int>(pad->unknown1c * 25.0f) + start.x;
    end.y = top - static_cast<int>(pad->unknown20 * 25.0f) + 64;
    debug::drawLine2D(start, end, mm::Col4::white);
    start.x = x + 68;
    start.y = top + 64;
    end.x = static_cast<int>(pad->unknown24 * 25.0f) + start.x;
    end.y = top - static_cast<int>(pad->unknown28 * 25.0f) + 64;
    debug::drawLine2D(start, end, mm::Col4::white);
  }
}

bool PadManager::isDebugDraw() {
  PadManager *manager = get();
  if (manager != nullptr) {
    return manager->unknown3654;
  }

  return false;
}

void PadManager::setConfigData(int padNo, const PadConfigData &data) {
  PadManager *manager = get();
  if (manager != nullptr) {
    manager->m_padConfigData[padNo] = data;
  }
}

// File order: getConfigData comes before detail::getButtonParam, as in the game (0x71001947a0, then 0x7100194888). The function-local statics of both
// are placed in definition order (the guards of `identity` and of the button table at 0x710125d190 and 0x710125d198), and in the other order
// neither function matches.
const PadConfigData &PadManager::getConfigData(int padNo) {
  PadManager *manager = get();
  if (manager == nullptr) {
    static PadConfigData identity;
    return identity;
  }

  return manager->m_padConfigData[padNo];
}

namespace detail {

// Inferred role: button name and the id it stands for in a pad config file; original type name unknown.
struct unknown001 {
  unknown001() : unknown00(""), unknown08(0) {}
  unknown001(const char *name, int id) : unknown00(name), unknown08(id) {}

  const char *unknown00; // Inferred role: name; original member name unknown.
  int unknown08;         // Inferred role: id (negative for the inverted stick axis); original member name unknown.
};

const unknown001 &getButtonParam(const mm::mtl::FixStr<128> &name) {
  static const unknown001 params[] = {{"BUTTON_LU", 1},  {"BUTTON_LD", 3},    {"BUTTON_LR", 2},     {"BUTTON_LL", 4},      {"BUTTON_L1", 12}, {"BUTTON_L2", 13},
                                      {"BUTTON_L3", 14}, {"BUTTON_RU", 5},    {"BUTTON_RD", 7},     {"BUTTON_RR", 6},      {"BUTTON_RL", 8},  {"BUTTON_R1", 9},
                                      {"BUTTON_R2", 10}, {"BUTTON_R3", 11},   {"BUTTON_START", 15}, {"BUTTON_SELECT", 16}, {"ANALOG_LX", 17}, {"-ANALOG_LX", -17},
                                      {"ANALOG_LY", 18}, {"-ANALOG_LY", -18}, {"ANALOG_RX", 19},    {"-ANALOG_RX", -19},   {"ANALOG_RY", 20}, {"-ANALOG_RY", -20}};
  for (size_t i = 0; i < 24; i++) {
    if (strcmp(name.c_str(), params[i].unknown00) == 0) {
      return params[i];
    }
  }

  static const unknown001 none;
  return none;
}

} // namespace detail

// Reads a pad config ini (1.0.0: 0x7100194b28, 130 instructions): each [padN] entry maps a button name to another one in the config of that pad. Measured: the early
// `continue`s give the game's loop-invariant order in the preheader (config address before the constant 300, which gets x28); the nested ifs swap the two registers.
// `param._08` is set before `param.unknown00` (the game stores the path after the getDebugMem call) and the PadConfigData is declared before the parser in the data block.
void PadManager::config(const char *path) {
  if (get() == nullptr) {
    return;
  }
  ml::DevFileParamTh param;
  param._08 = ml::MlMem::getDebugMem();
  param.unknown00 = path;
  int size = 0;
  char *data = static_cast<char *>(ml::DevFileTh::readFileBlock(param, &size, nullptr));
  if (data != nullptr) {
    PadConfigData config;
    ml::IniParser parser;
    parser.parse(data, size);
    for (const ml::IniParser::KeyParam *entry = parser.unknown0000.begin(); entry != parser.unknown0000.end(); entry++) {
      int padNo = detail::getPadNo(entry->unknown108);
      if (padNo < 0) {
        continue;
      }
      const detail::unknown001 &button = detail::getButtonParam(entry->unknown00);
      const detail::unknown001 &value = detail::getButtonParam(entry->unknown84);
      if (button.unknown08 == 0) {
        continue;
      }
      config.unknown00[button.unknown08] = value.unknown08;
      setConfigData(padNo, config);
    }
    mtl::MemManager::deallocate(data, 0, false);
  }
}

void PadManager::updateControlPadNo(int padNo) {
  int userPadNo = ml::DevPad::getUserSelectPadID();
  if (userPadNo == -1) {
    unknown3670 = -1;
  } else {
    int prevPadNo = unknown3670;
    if (!unknown80[userPadNo].unknown40) {
      userPadNo = -1;
    }
    unknown3670 = userPadNo;
    if (prevPadNo != userPadNo && userPadNo != -1) {
      unknown35f0[padNo] = userPadNo;
      return;
    }
  }

  if (ml::DevPerf::getOperationMode() == ml::DEV_PERF_OPERATION_MODE_UNKNOWN_0) {
    if (padNo == 0) {
      const PadData &handheldPad = unknown80[4];
      if (handheldPad.unknown40 && handheldPad.unknown44 == 3) {
        unknown35f0[0] = 4;
        return;
      }
    }
    u32 index = padNo;
    if (unknown80[index].unknown40 && unknown80[index].unknown44 - 1 < 2) {
      unknown35f0[padNo] = padNo;
      return;
    }
  } else if (ml::DevPerf::getOperationMode() == ml::DEV_PERF_OPERATION_MODE_UNKNOWN_1) {
    for (u32 i = padNo; i < PAD_UNKNOWN_12; i++) {
      if (unknown80[i].unknown40 && unknown80[i].unknown44 - 1 < 2) {
        unknown35f0[padNo] = i;
        return;
      }
    }
  }

  SoundManager::get()->pauseAll(true, 0.0f);
  ml::WorkCpu::setBackground(true);
  ml::ControllerApplet::showApplet();
  ml::WorkCpu::setBackground(false);
  SoundManager::get()->pauseAll(false, 0.0f);
  unknown35f0[padNo] = -1;
}

void PadManager::initVibData() {
  static const char *names[] = {"INVALID",      "AUDIO_BAM_1",  "AUDIO_BAM_2", "AUDIO_BOOM_1", "AUDIO_BOOM_2", "AUDIO_BOOM_3", "AUDIO_BUBOOM", "AUDIO_BUBUBU",
                                "AUDIO_BUBU_1", "AUDIO_BUBU_2", "AUDIO_BU_1",  "AUDIO_BU_2",   "AUDIO_BU_3",   "BEAT_20",      "BEAT_40",      "DAMPED_1",
                                "DAMPED_2",     "DAMPED_3",     "DAMPED_FM_1", "DAMPED_FM_2",  "DAMPED_LONG",  "SIMPLE_1",     "SIMPLE_2",     "SIMPLE_3"};
  for (u32 i = 1; i < 24; i++) {
    mm::mtl::FixStr<256> path;
    path.format("/bnvib/%s.bnvib", names[i]);
    long length = path.length();
    char *chars = &path[0];
    for (long j = 0; j != length; j++) {
      chars[j] = tolower(chars[j]);
    }
    CommonResource *resource = CommonResource::blockRequest(ml::MlMem::getDebugMem(), path.c_str(), false);
    if (resource != nullptr) {
      if (resource->valid()) {
        ml::DevPad::loadVibration(i, resource->getAssetData(), resource->getAssetSize());
      }
      resource->release();
    }
  }
}

const char *PadManager::getName() const { return "PadManager"; }

} // namespace fw
