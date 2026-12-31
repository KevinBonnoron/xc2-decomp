#include "ui/shape/ui_particle_data.h"

namespace ui {

UIParticleData::UIParticleData() {}

UIParticleData::~UIParticleData() { ; }

namespace {

// The layout of the particle data blob read by deserialize; all original names unknown.
struct unknown002 {
  u32 unknown00; // Inferred role: magic; original member name unknown.
  u32 unknown04; // Inferred role: version; original member name unknown.
  u32 unknown08; // Inferred role: offset of the record table; original member name unknown.
};

struct unknown003 {
  u32 unknown00; // Inferred role: parameter type; original member name unknown.
  union {
    UIParticleData::unknown001 unknown04_range;
    u32 unknown04_u32;
    f32 unknown04_f32;
  };
};

} // namespace

void UIParticleData::deserialize(const void *data, u32 size) {
  if (data == nullptr) {
    return;
  }
  const unknown002 *header = static_cast<const unknown002 *>(data);
  if (header->unknown00 != 0x20504955 || header->unknown04 != 0x10000) {
    return;
  }

  const u32 *count = reinterpret_cast<const u32 *>(static_cast<const u8 *>(data) + header->unknown08);
  const unknown003 *record = reinterpret_cast<const unknown003 *>(count + 1);
  for (u32 i = 0; i < *count; ++i, ++record) {
    switch (record->unknown00) {
    case 1:
      unknown08 = record->unknown04_range;
      break;
    case 2:
      unknown10 = record->unknown04_range;
      break;
    case 3:
      unknown18 = record->unknown04_range;
      break;
    case 4:
      unknown20 = record->unknown04_range;
      break;
    case 5:
      unknown28 = record->unknown04_range;
      break;
    case 6:
      unknown30 = record->unknown04_range;
      break;
    case 7:
      unknown38 = record->unknown04_range;
      break;
    case 8:
      unknown40 = record->unknown04_range;
      break;
    case 9:
      unknown48 = record->unknown04_range;
      break;
    case 10:
      unknown50 = record->unknown04_range;
      break;
    case 11:
      unknown58 = record->unknown04_range;
      break;
    case 12:
      unknown60 = record->unknown04_range;
      break;
    case 13:
      unknown68 = record->unknown04_u32;
      break;
    case 14:
      unknown6c = record->unknown04_range;
      break;
    case 15:
      unknown74 = record->unknown04_f32;
      break;
    case 16:
      unknown78 = record->unknown04_range;
      break;
    case 17:
      unknown80 = record->unknown04_range;
      break;
    case 18:
      unknown88 = record->unknown04_f32;
      break;
    case 19:
      unknown8c = record->unknown04_f32;
      break;
    case 20:
      unknown90 = record->unknown04_f32;
      break;
    case 21:
      unknown94 = record->unknown04_f32;
      break;
    case 22:
      unknown98 = record->unknown04_range;
      break;
    case 23:
      unknowna0 = record->unknown04_range;
      break;
    }
  }
}

} // namespace ui
