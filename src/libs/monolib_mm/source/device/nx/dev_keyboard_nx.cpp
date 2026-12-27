#include "device/nx/dev_keyboard_nx.h"

#include <string.h>

#include "ml/lib_main.h"
#include "ml/reslist.h"
#include "ml/work_obj.h"
#include "ml/work_root.h"
#include "ml/work_system.h"
#include "nn/hid.h"

// Not declared in include/nn/hid.h: the enumerators of KeyboardKey are the nnheaders names (open-ead nnheaders include/nn/hid.h, only the keys
// the game reads); KeyboardState follows nnheaders as well, with mModifiers and mKeys as plain integers. The game reads the key bits at 0x10
// of its 0x30 bytes.
namespace nn {
namespace hid {

enum class KeyboardKey {
  A = 4,
  B = 5,
  C = 6,
  D = 7,
  E = 8,
  F = 9,
  G = 10,
  H = 11,
  I = 12,
  J = 13,
  K = 14,
  L = 15,
  M = 16,
  N = 17,
  O = 18,
  P = 19,
  Q = 20,
  R = 21,
  S = 22,
  T = 23,
  U = 24,
  V = 25,
  W = 26,
  X = 27,
  Y = 28,
  Z = 29,
  D1 = 30,
  D2 = 31,
  D3 = 32,
  D4 = 33,
  D5 = 34,
  D6 = 35,
  D7 = 36,
  D8 = 37,
  D9 = 38,
  D0 = 39,
  Return = 40,
  Escape = 41,
  Backspace = 42,
  Tab = 43,
  Space = 44,
  Minus = 45,
  Plus = 46,
  OpenBracket = 47,
  CloseBracket = 48,
  Pipe = 49,
  Tilde = 50,
  Semicolon = 51,
  Quote = 52,
  Comma = 54,
  Period = 55,
  Slash = 56,
  F1 = 58,
  F2 = 59,
  F3 = 60,
  F4 = 61,
  F5 = 62,
  F6 = 63,
  F7 = 64,
  F8 = 65,
  F9 = 66,
  F10 = 67,
  F11 = 68,
  F12 = 69,
  Pause = 72,
  Home = 74,
  PageUp = 75,
  Delete = 76,
  End = 77,
  PageDown = 78,
  RightArrow = 79,
  LeftArrow = 80,
  DownArrow = 81,
  UpArrow = 82,
  NumPadDivide = 84,
  NumPadMultiply = 85,
  NumPadSubtract = 86,
  NumPadAdd = 87,
  NumPadEnter = 88,
  NumPad1 = 89,
  NumPad2 = 90,
  NumPad3 = 91,
  NumPad4 = 92,
  NumPad5 = 93,
  NumPad6 = 94,
  NumPad7 = 95,
  NumPad8 = 96,
  NumPad9 = 97,
  NumPad0 = 98,
  NumPadDot = 99,
  Backslash = 100,
  F13 = 104,
  F14 = 105,
  F15 = 106,
  F16 = 107,
  F17 = 108,
  F18 = 109,
  F19 = 110,
  F20 = 111,
  F21 = 112,
  F22 = 113,
  F23 = 114,
  F24 = 115,
  NumPadComma = 133,
  Ro = 135,
  Yen = 137,
  LeftControl = 224,
  LeftShift = 225,
  LeftAlt = 226,
};

struct KeyboardState {
  u64 mSamplingNumber;
  u32 mModifiers;
  u64 mKeys[4];
};

} // namespace hid
} // namespace nn

namespace ml {

DevKeyboardNx::DevKeyboardNx(const char *name, WorkObj *parent) : DevKeyboard(name, parent) {
  for (int i = 0; i < 6; i++) {
    unknowna70[i] = 0;
  }
}

DevKeyboardNx::~DevKeyboardNx() {}

bool DevKeyboardNx::wkStandbyLogin() {
  WorkRootState::addFrameEnd(this);
  return WorkObj::wkStandbyLogin();
}

bool DevKeyboardNx::wkStandbyLogout() {
  if (unknown60.size() != 0 || WorkSystem::get() != nullptr || LibMain::get() != nullptr) {
    return false;
  }
  WorkRootState::removeFrameEnd(this);
  return WorkObj::wkStandbyLogout();
}

bool DevKeyboardNx::createDevice() { return true; }

void DevKeyboardNx::releaseDevice() {}

namespace {

using nn::hid::KeyboardKey;

// Inferred role: tests the bit of a key in a key set (the nn::hid::KeyboardKeySet test, written on the plain words); original name unknown.
bool unknown128(const u64 *keys, KeyboardKey key) {
  u32 index = static_cast<u32>(key);
  return (keys[index / 64] & (1ull << (index % 64))) != 0;
}

// Inferred role: reports one function key to the keyboard from the key sets of the new and of the previous state; original name unknown. The
// game checks the 24 function keys in a row; a loop over them is not unrolled by clang (852 instructions against 1124).
void unknown127(DevKeyboardNx *keyboard, const nn::hid::KeyboardState &state, int index, KeyboardKey key) {
  if (unknown128(state.mKeys, key)) {
    if (!unknown128(keyboard->unknowna70 + 2, key)) {
      keyboard->ikFuncDown(index);
    }
  } else if (unknown128(keyboard->unknowna70 + 2, key)) {
    keyboard->ikFuncUp(index);
  }
}

// Inferred type: a key of the key table of wkUpdate with its repeat counters and the codes it sends; original type name unknown. The
// constructor makes the table dynamically initialised: the game's wkUpdate stores the entries under an init guard.
struct unknown126 {
  unknown126(KeyboardKey key, u8 vk, u8 normal = 0, u8 shifted = 0) : unknown00(0), unknown02(0), unknown04(static_cast<u8>(key)), unknown05(vk), unknown06(normal), unknown07(shifted) {}

  u16 unknown00; // Inferred role: frames the key has been held since the last repeat; original member name unknown.
  u16 unknown02; // Inferred role: set once the key repeats; original member name unknown.
  u8 unknown04;  // Inferred role: keyboard key; original member name unknown.
  u8 unknown05;  // Inferred role: virtual key code sent to the keyboard; original member name unknown.
  u8 unknown06;  // Inferred role: character; original member name unknown.
  u8 unknown07;  // Inferred role: shifted character; original member name unknown.
};

} // namespace

// The 12 keys with a down and an up function are written out: a helper taking member function pointers gives 1123 instructions.
void DevKeyboardNx::wkUpdate() {
  if (wkIsWaitException() || !wkIsActive()) {
    return;
  }
  nn::hid::KeyboardState state = {};
  nn::hid::GetKeyboardState(&state);
  if (unknown128(state.mKeys, KeyboardKey::Return)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::Return)) {
      ikReturnDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::Return)) {
    ikReturnUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::LeftAlt)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::LeftAlt)) {
      ikAltDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::LeftAlt)) {
    ikAltUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::LeftControl)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::LeftControl)) {
      ikCtrlDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::LeftControl)) {
    ikCtrlUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::LeftShift)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::LeftShift)) {
      ikShiftDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::LeftShift)) {
    ikShiftUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::Tab)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::Tab)) {
      ikTabDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::Tab)) {
    ikTabUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::Delete)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::Delete)) {
      ikDeleteDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::Delete)) {
    ikDeleteUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::Pause)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::Pause)) {
      ikPauseDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::Pause)) {
    ikPauseUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::Home)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::Home)) {
      ikHomeDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::Home)) {
    ikHomeUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::End)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::End)) {
      ikEndDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::End)) {
    ikEndUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::PageUp)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::PageUp)) {
      ikPageUpDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::PageUp)) {
    ikPageUpUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::PageDown)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::PageDown)) {
      ikPageDownDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::PageDown)) {
    ikPageDownUp();
  }
  if (unknown128(state.mKeys, KeyboardKey::NumPadEnter)) {
    if (!unknown128(unknowna70 + 2, KeyboardKey::NumPadEnter)) {
      ikReturnDown();
    }
  } else if (unknown128(unknowna70 + 2, KeyboardKey::NumPadEnter)) {
    ikReturnUp();
  }
  unknown127(this, state, 0, KeyboardKey::F1);
  unknown127(this, state, 1, KeyboardKey::F2);
  unknown127(this, state, 2, KeyboardKey::F3);
  unknown127(this, state, 3, KeyboardKey::F4);
  unknown127(this, state, 4, KeyboardKey::F5);
  unknown127(this, state, 5, KeyboardKey::F6);
  unknown127(this, state, 6, KeyboardKey::F7);
  unknown127(this, state, 7, KeyboardKey::F8);
  unknown127(this, state, 8, KeyboardKey::F9);
  unknown127(this, state, 9, KeyboardKey::F10);
  unknown127(this, state, 10, KeyboardKey::F11);
  unknown127(this, state, 11, KeyboardKey::F12);
  unknown127(this, state, 12, KeyboardKey::F13);
  unknown127(this, state, 13, KeyboardKey::F14);
  unknown127(this, state, 14, KeyboardKey::F15);
  unknown127(this, state, 15, KeyboardKey::F16);
  unknown127(this, state, 16, KeyboardKey::F17);
  unknown127(this, state, 17, KeyboardKey::F18);
  unknown127(this, state, 18, KeyboardKey::F19);
  unknown127(this, state, 19, KeyboardKey::F20);
  unknown127(this, state, 20, KeyboardKey::F21);
  unknown127(this, state, 21, KeyboardKey::F22);
  unknown127(this, state, 22, KeyboardKey::F23);
  unknown127(this, state, 23, KeyboardKey::F24);
  static unknown126 table[] = {
      unknown126(KeyboardKey::A, 0x41, 0x61, 0x41),
      unknown126(KeyboardKey::B, 0x42, 0x62, 0x42),
      unknown126(KeyboardKey::C, 0x43, 0x63, 0x43),
      unknown126(KeyboardKey::D, 0x44, 0x64, 0x44),
      unknown126(KeyboardKey::E, 0x45, 0x65, 0x45),
      unknown126(KeyboardKey::F, 0x46, 0x66, 0x46),
      unknown126(KeyboardKey::G, 0x47, 0x67, 0x47),
      unknown126(KeyboardKey::H, 0x48, 0x68, 0x48),
      unknown126(KeyboardKey::I, 0x49, 0x69, 0x49),
      unknown126(KeyboardKey::J, 0x4a, 0x6a, 0x4a),
      unknown126(KeyboardKey::K, 0x4b, 0x6b, 0x4b),
      unknown126(KeyboardKey::L, 0x4c, 0x6c, 0x4c),
      unknown126(KeyboardKey::M, 0x4d, 0x6d, 0x4d),
      unknown126(KeyboardKey::N, 0x4e, 0x6e, 0x4e),
      unknown126(KeyboardKey::O, 0x4f, 0x6f, 0x4f),
      unknown126(KeyboardKey::P, 0x50, 0x70, 0x50),
      unknown126(KeyboardKey::Q, 0x51, 0x71, 0x51),
      unknown126(KeyboardKey::R, 0x52, 0x72, 0x52),
      unknown126(KeyboardKey::S, 0x53, 0x73, 0x53),
      unknown126(KeyboardKey::T, 0x54, 0x74, 0x54),
      unknown126(KeyboardKey::U, 0x55, 0x75, 0x55),
      unknown126(KeyboardKey::V, 0x56, 0x76, 0x56),
      unknown126(KeyboardKey::W, 0x57, 0x77, 0x57),
      unknown126(KeyboardKey::X, 0x58, 0x78, 0x58),
      unknown126(KeyboardKey::Y, 0x59, 0x79, 0x59),
      unknown126(KeyboardKey::Z, 0x5a, 0x7a, 0x5a),
      unknown126(KeyboardKey::D0, 0x30, 0x30, 0x30),
      unknown126(KeyboardKey::D1, 0x31, 0x31, 0x31),
      unknown126(KeyboardKey::D2, 0x32, 0x32, 0x32),
      unknown126(KeyboardKey::D3, 0x33, 0x33, 0x33),
      unknown126(KeyboardKey::D4, 0x34, 0x34, 0x34),
      unknown126(KeyboardKey::D5, 0x35, 0x35, 0x35),
      unknown126(KeyboardKey::D6, 0x36, 0x36, 0x36),
      unknown126(KeyboardKey::D7, 0x37, 0x37, 0x37),
      unknown126(KeyboardKey::D8, 0x38, 0x38, 0x38),
      unknown126(KeyboardKey::D9, 0x39, 0x39, 0x39),
      unknown126(KeyboardKey::Escape, 0x1b),
      unknown126(KeyboardKey::Backspace, 0x08),
      unknown126(KeyboardKey::Space, 0x20, 0x20, 0x20),
      unknown126(KeyboardKey::Minus, 0xbd, 0x2d, 0x3d),
      unknown126(KeyboardKey::Plus, 0xbb, 0x2b, 0x3b),
      unknown126(KeyboardKey::OpenBracket, 0xdb, 0x5b, 0x7b),
      unknown126(KeyboardKey::CloseBracket, 0xdd, 0x5d, 0x7d),
      unknown126(KeyboardKey::Pipe, 0xdc, 0x5c, 0x7c),
      unknown126(KeyboardKey::Tilde, 0xde, 0x5e, 0x7e),
      unknown126(KeyboardKey::Semicolon, 0xbb, 0x3b, 0x2b),
      unknown126(KeyboardKey::Quote, 0xc0, 0x40, 0x60),
      unknown126(KeyboardKey::Comma, 0xbc, 0x2c, 0x3c),
      unknown126(KeyboardKey::Period, 0xbe, 0x2e, 0x3e),
      unknown126(KeyboardKey::Slash, 0xbf, 0x2f, 0x3f),
      unknown126(KeyboardKey::NumPadDivide, 0x6f, 0x2f, 0x2f),
      unknown126(KeyboardKey::NumPadMultiply, 0x6a, 0x2a, 0x2a),
      unknown126(KeyboardKey::NumPadSubtract, 0x6d, 0x2d, 0x2d),
      unknown126(KeyboardKey::NumPadAdd, 0x6b, 0x2b, 0x2b),
      unknown126(KeyboardKey::NumPad0, 0x30, 0x30, 0x30),
      unknown126(KeyboardKey::NumPad1, 0x31, 0x31, 0x31),
      unknown126(KeyboardKey::NumPad2, 0x32, 0x32, 0x32),
      unknown126(KeyboardKey::NumPad3, 0x33, 0x33, 0x33),
      unknown126(KeyboardKey::NumPad4, 0x34, 0x34, 0x34),
      unknown126(KeyboardKey::NumPad5, 0x35, 0x35, 0x35),
      unknown126(KeyboardKey::NumPad6, 0x36, 0x36, 0x36),
      unknown126(KeyboardKey::NumPad7, 0x37, 0x37, 0x37),
      unknown126(KeyboardKey::NumPad8, 0x38, 0x38, 0x38),
      unknown126(KeyboardKey::NumPad9, 0x39, 0x39, 0x39),
      unknown126(KeyboardKey::NumPadDot, 0xbe),
      unknown126(KeyboardKey::Backslash, 0xdc),
      unknown126(KeyboardKey::NumPadComma, 0xbc),
      unknown126(KeyboardKey::LeftArrow, 0x25),
      unknown126(KeyboardKey::RightArrow, 0x27),
      unknown126(KeyboardKey::UpArrow, 0x26),
      unknown126(KeyboardKey::DownArrow, 0x28),
      unknown126(KeyboardKey::Ro, 0xe2),
      unknown126(KeyboardKey::Yen, 0xdc),
  };
  for (int i = 0; i < 73; i++) {
    unknown126 &entry = table[i];
    u64 mask = 1ull << (entry.unknown04 & 63);
    bool before = (unknowna70[2 + entry.unknown04 / 64] & mask) != 0;
    if (state.mKeys[entry.unknown04 / 64] & mask) {
      if (!before) {
        entry.unknown00 = 0;
        entry.unknown02 = 0;
        ikCharDown(entry.unknown05);
      } else {
        entry.unknown00++;
        if (entry.unknown02 == 0) {
          if (entry.unknown00 % 15 == 0) {
            ikCharDown(entry.unknown05);
            entry.unknown00 = 0;
            entry.unknown02 = 1;
          }
        } else if ((entry.unknown00 & 3) == 0) {
          ikCharDown(entry.unknown05);
          entry.unknown00 = 0;
        }
      }
    } else if (before) {
      ikCharUp(entry.unknown05);
      entry.unknown02 = 0;
      entry.unknown00 = 0;
    }
  }
  memcpy(unknowna70, &state, sizeof(state));
}

} // namespace ml
