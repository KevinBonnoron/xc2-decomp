#pragma once
#include <algorithm>
#include <stddef.h>
#include <string.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_array.h"
#include "anm/anm_extra_truck.h"
#include "anm/anm_reference_object.h"
#include "types.h"

namespace anm {

struct QsTransform;

enum LabelType {};

struct SkelLabel {
  LabelType unknown00; // Inferred role: label type; original member name unknown.
  u16 unknown04;       // Inferred role: label id; original member name unknown.
  u16 unknown06;       // Inferred role: bone index; original member name unknown.
};

static_assert(offsetof(SkelLabel, unknown04) == 0x04, "");
static_assert(offsetof(SkelLabel, unknown06) == 0x06, "");
static_assert(sizeof(SkelLabel) == 0x08, "");

class Skeleton : public ReferenceObject {
public:
  static const u16 INVALID_BONE = 0xffff;

  // Inferred role: bone; original type name unknown.
  struct unknown004 {
    const char *unknown00; // Inferred role: name; original member name unknown.
    u8 _08[0x0c - 0x08];
    u8 unknown0c; // Inferred role: flags, bit 0 keeps the bone without a mirror pair; original member name unknown.
    u8 _0d[0x10 - 0x0d];
  };

  u16 getBoneID(const char *name) const {
    for (u32 i = 0; i < unknown30.size(); i++) {
      if (strcmp(name, unknown30[i].unknown00) == 0) {
        return i;
      }
    }

    return INVALID_BONE;
  }

  // Inferred helper: bone by 16-bit index; original name unknown.
  const unknown004 &unknown001(u16 index) const { return unknown30[index]; }
  // Inferred helper: parent bone by 16-bit index; original name unknown.
  s16 unknown003(u16 index) const { return unknown20[index]; }
  // Inferred helper: extra truck slot by 16-bit index; original name unknown.
  const ExtraTruckSlot &unknown002(u16 index) const { return unknown50[index]; }
  // Inferred helper: mount by name, INVALID_BONE when absent; original name unknown.
  u16 unknown005(const char *name) const {
    for (u32 i = 0; i < unknown70.size(); i++) {
      if (strcmp(name, unknown70[i]) == 0) {
        return i;
      }
    }

    return INVALID_BONE;
  }
  u32 getBoneCount() const { return unknown30.size(); }

  u16 getExtraTruckSlotID(const char *name) const;
  const unknown004 *getBoneFromLabel(LabelType type, u16 id) const;

  struct CompTruck;

  struct LabelKey {
    LabelType unknown00; // Inferred role: label type; original member name unknown.
    u16 unknown04;       // Inferred role: label id; original member name unknown.
  };

  // Complete here: gf::GfComEnvSensor::setup (0x710051b38c) instantiates std::__lower_bound with it (0x710051cc0c).
  struct CompLable {
    bool operator()(const SkelLabel &lhs, const LabelKey &rhs) const {
      if (lhs.unknown00 == rhs.unknown00) {
        return lhs.unknown04 < rhs.unknown04;
      }
      return lhs.unknown00 < rhs.unknown00;
    }
  };

  // Inferred helper: bone index of a label, INVALID_BONE when absent; original name unknown.
  u16 unknown006(LabelType type, u16 id) const {
    if (unknown90.size() != 0) {
      LabelKey key = {type, id};
      ArrayIterartor<const SkelLabel> it = std::lower_bound(unknown90.begin(), unknown90.end(), key, CompLable());
      if (it != unknown90.end() && it->unknown00 == type && it->unknown04 == id) {
        return it->unknown06;
      }
    }
    return INVALID_BONE;
  }

  const char *unknown18;           // Inferred role: name; original member name unknown.
  Array<s16> unknown20;            // Inferred role: parent bone indices; original member name unknown.
  Array<unknown004> unknown30;     // Inferred role: bones; original member name unknown.
  Array<QsTransform> unknown40;    // Inferred role: reference pose; original member name unknown.
  Array<ExtraTruckSlot> unknown50; // Inferred role: extra truck slots; original member name unknown.
  Array<u16> unknown60;            // Inferred role: mount parent bone indices; original member name unknown.
  Array<const char *> unknown70;   // Inferred role: mount names; original member name unknown.
  Array<QsTransform> unknown80;    // Inferred role: mount transforms; original member name unknown.
  Array<SkelLabel> unknown90;      // Inferred role: labels, sorted by type then id; original member name unknown.
};

static_assert(sizeof(Skeleton::unknown004) == 0x10, "");
static_assert(offsetof(Skeleton, unknown18) == 0x18, "");
static_assert(offsetof(Skeleton, unknown20) == 0x20, "");
static_assert(offsetof(Skeleton, unknown30) == 0x30, "");
static_assert(offsetof(Skeleton, unknown40) == 0x40, "");
static_assert(offsetof(Skeleton, unknown50) == 0x50, "");
static_assert(offsetof(Skeleton, unknown60) == 0x60, "");
static_assert(offsetof(Skeleton, unknown70) == 0x70, "");
static_assert(offsetof(Skeleton, unknown80) == 0x80, "");
static_assert(offsetof(Skeleton, unknown90) == 0x90, "");
static_assert(offsetof(Skeleton::LabelKey, unknown04) == 0x04, "");

} // namespace anm
