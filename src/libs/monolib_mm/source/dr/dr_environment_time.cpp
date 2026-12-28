#include "dr/dr_environment_time.h"

#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_environment_anim.h"
#include "dr/dr_fog_obj_gbl.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "mm_math/mm_col3.h"
#include "mm_mtl/fixed_array.h"

namespace ml {

// Inferred role: header of the environment time data block; original type name unknown.
struct unknown004 {
  s32 unknown00; // Inferred role: key count; original member name unknown.
  u32 unknown04; // Inferred role: offset of the keys from the block; original member name unknown.
};

DrEnvironmentTime::DrEnvironmentTime() : unknown00(nullptr), unknown08(nullptr), unknown10(0), unknown14(0.0f), unknown18(0.06f), unknown1c(0.2f), unknown28(false), unknown29(0) {
  unknown2c = 0;
  unknown20 = 0.0f;
  unknown24 = 0;
}

bool DrEnvironmentTime::setEnvTimeData(const LgtFileHeader *header, const u8 *data, bool isLoop) {
  unknown28 = isLoop;
  if (header->unknown1c != 0) {
    unknown00 = data + header->unknown1c;
    const unknown004 *time = reinterpret_cast<const unknown004 *>(unknown00);
    unknown10 = time->unknown00;
    unknown08 = unknown00 + time->unknown04;
    return true;
  }
  return false;
}

void DrEnvironmentTime::changeMemEnvTimeData(const LgtFileHeader *header, const u8 *data) {
  if (header->unknown1c != 0) {
    unknown00 = data + header->unknown1c;
    unknown08 = unknown00 + reinterpret_cast<const unknown004 *>(unknown00)->unknown04;
  }
}

// Inferred role: header of a key set of the environment time data; original type name unknown.
struct unknown971 {
  u32 unknown00; // Inferred role: weather mask; original member name unknown.
  s32 unknown04; // Inferred role: key count; original member name unknown.
  u32 unknown08; // Inferred role: offset of the keys (of the key sets in a time table entry); original member name unknown.
};

// Inferred role: color key of the time data; original type name unknown.
struct unknown972 {
  mm::Col3 unknown00; // Inferred role: color; original member name unknown.
  f32 unknown0c;      // Inferred role: color scale; original member name unknown.
  f32 unknown10;      // Inferred role: rate; original member name unknown.
  f32 unknown14;      // Inferred role: blend length; original member name unknown.
  f32 unknown18;      // Inferred role: time; original member name unknown.
};

void DrEnvironmentTime::calcTimeInfo(mm::Col3 &color, f32 &rate, f32 scale, int index) {
  const unknown971 *sets = reinterpret_cast<const unknown971 *>(unknown08);
  const unknown971 *set = reinterpret_cast<const unknown971 *>(unknown00 + sets[index].unknown08);
  if (unknown2c != 0) {
    u32 mask = sets[index].unknown00;
    u32 bit = 1u << (unknown2c - 1);
    if (mask & bit) {
      s32 selected = 0;
      for (s32 i = 0; i < sets[index].unknown04; i++) {
        if (set[i].unknown00 & bit) {
          selected = i;
          break;
        }
      }
      set += selected;
    }
  }
  const unknown972 *keys = reinterpret_cast<const unknown972 *>(unknown00 + set->unknown08);
  s32 count = set->unknown04;
  // The key that holds the time of the day and the one before it: the last two keys outside them, the time a day later before the first one.
  const unknown972 *current = keys;
  const unknown972 *previous = &keys[count - 1];
  f32 time = unknown14;
  if (previous != current) {
    if (time < current->unknown18) {
      current = previous;
      previous = current - 1;
      time += 1.0f;
    } else if (time >= keys[count - 1].unknown18) {
      current = previous;
      previous = current - 1;
    } else {
      for (s32 i = 1; i < count; i++) {
        if (keys[i].unknown18 >= time) {
          s32 last = count - 1;
          if (i != 1) {
            last = i - 2;
            current = &keys[i - 1];
          }
          previous = &keys[last];
          break;
        }
      }
    }
  }
  const f32 elapsed = time - current->unknown18;
  const f32 length = current->unknown14;
  f32 value;
  if (current != previous && length > elapsed) {
    f32 ratio = elapsed / length;
    f32 inverse = 1.0f - ratio;
    color.r = ratio * current->unknown00.r + inverse * previous->unknown00.r;
    color.g = ratio * current->unknown00.g + inverse * previous->unknown00.g;
    color.b = ratio * current->unknown00.b + inverse * previous->unknown00.b;
    value = ratio * current->unknown0c + inverse * previous->unknown0c;
    rate = ratio * current->unknown10 + inverse * previous->unknown10;
  } else {
    color.r = current->unknown00.r;
    color.g = current->unknown00.g;
    color.b = current->unknown00.b;
    value = current->unknown0c;
    rate = current->unknown10;
  }
  color *= value * scale;
}

// Inferred role: fog key of the time data; original type name unknown.
struct unknown973 {
  mm::Col3 unknown00; // Inferred role: color; original member name unknown.
  mm::Col3 unknown0c; // Inferred role: side color; original member name unknown.
  mm::Col3 unknown18; // Inferred role: sun color; original member name unknown.
  f32 unknown24;      // Inferred role: near; original member name unknown.
  f32 unknown28;      // Inferred role: far; original member name unknown.
  f32 unknown2c;      // Inferred role: fog value of DrFogObj::unknown58; original member name unknown.
  f32 unknown30;      // Inferred role: fog value of DrFogObj::unknown5c; original member name unknown.
  f32 unknown34;      // Inferred role: fog value of DrFogObj::unknown60; original member name unknown.
  f32 unknown38;      // Inferred role: fog value of DrFogObj::unknown64; original member name unknown.
  f32 unknown3c;      // Inferred role: blend length; original member name unknown.
  f32 unknown40;      // Inferred role: time; original member name unknown.
  f32 unknown44;      // Inferred role: str; original member name unknown.
  f32 unknown48;      // Inferred role: fog value of DrFogObj::unknown50; original member name unknown.
};

void DrEnvironmentTime::calcTimeInfo(DrFogObjGbl *fog, int index, const LgtGlbFogObj *data) {
  const unknown971 *sets = reinterpret_cast<const unknown971 *>(unknown08);
  const unknown971 *set = reinterpret_cast<const unknown971 *>(unknown00 + sets[index].unknown08);
  if (unknown2c != 0) {
    u32 mask = sets[index].unknown00;
    u32 bit = 1u << (unknown2c - 1);
    if (mask & bit) {
      s32 selected = 0;
      for (s32 i = 0; i < sets[index].unknown04; i++) {
        if (set[i].unknown00 & bit) {
          selected = i;
          break;
        }
      }
      set += selected;
    }
  }
  const unknown973 *keys = reinterpret_cast<const unknown973 *>(unknown00 + set->unknown08);
  s32 count = set->unknown04;
  const unknown973 *current = keys;
  const unknown973 *previous = &keys[count - 1];
  f32 time = unknown14;
  if (previous != current) {
    if (time < current->unknown40) {
      current = previous;
      previous = current - 1;
      time += 1.0f;
    } else if (time >= keys[count - 1].unknown40) {
      current = previous;
      previous = current - 1;
    } else {
      for (s32 i = 1; i < count; i++) {
        if (keys[i].unknown40 >= time) {
          s32 last = count - 1;
          if (i != 1) {
            last = i - 2;
            current = &keys[i - 1];
          }
          previous = &keys[last];
          break;
        }
      }
    }
  }
  const f32 length = current->unknown3c;
  const f32 elapsed = time - current->unknown40;
  if (current != previous && length > elapsed) {
    f32 ratio = elapsed / length;
    f32 inverse = 1.0f - ratio;
    mm::Col3 color = current->unknown00 * ratio + previous->unknown00 * inverse;
    mm::Col3 sideColor;
    sideColor.r = current->unknown0c.r * ratio + previous->unknown0c.r * inverse;
    sideColor.g = current->unknown0c.g * ratio + previous->unknown0c.g * inverse;
    sideColor.b = current->unknown0c.b * ratio + previous->unknown0c.b * inverse;
    mm::Col3 sunColor;
    sunColor.r = current->unknown18.r * ratio + previous->unknown18.r * inverse;
    sunColor.g = current->unknown18.g * ratio + previous->unknown18.g * inverse;
    sunColor.b = current->unknown18.b * ratio + previous->unknown18.b * inverse;
    f32 nearValue = current->unknown24 * ratio + previous->unknown24 * inverse;
    f32 farValue = current->unknown28 * ratio + previous->unknown28 * inverse;
    f32 value58 = current->unknown2c * ratio + previous->unknown2c * inverse;
    f32 value5c = current->unknown30 * ratio + previous->unknown30 * inverse;
    f32 value60 = current->unknown34 * ratio + previous->unknown34 * inverse;
    f32 value64 = current->unknown38 * ratio + previous->unknown38 * inverse;
    f32 strength;
    f32 value50;
    if (unknown28) {
      strength = current->unknown44 * ratio + previous->unknown44 * inverse;
      value50 = current->unknown48 * ratio + previous->unknown48 * inverse;
    } else {
      strength = data->unknown2c;
      value50 = 1.0f;
    }
    f32 power = data->unknown30;
    if (unknown20 != 0.0f) {
      color = fog->unknown20 + (color - fog->unknown20) * unknown1c;
      sideColor = fog->unknown2c + (sideColor - fog->unknown2c) * unknown1c;
      sunColor = fog->unknown38 + (sunColor - fog->unknown38) * unknown1c;
      nearValue = fog->unknown44 + (nearValue - fog->unknown44) * unknown1c;
      farValue = fog->unknown48 + (farValue - fog->unknown48) * unknown1c;
      value58 = fog->unknown58 + (value58 - fog->unknown58) * unknown1c;
      value5c = fog->unknown5c + (value5c - fog->unknown5c) * unknown1c;
      value60 = fog->unknown60 + (value60 - fog->unknown60) * unknown1c;
      value64 = fog->unknown64 + (value64 - fog->unknown64) * unknown1c;
      strength = fog->unknown4c + (strength - fog->unknown4c) * unknown1c;
      value50 = fog->unknown50 + (value50 - fog->unknown50) * unknown1c;
      power = fog->unknown54 + (power - fog->unknown54) * unknown1c;
    }
    fog->unknown20 = color;
    fog->unknown2c = sideColor;
    fog->unknown38 = sunColor;
    fog->unknown44 = nearValue;
    fog->unknown50 = value50;
    fog->unknown60 = value60;
    fog->unknown58 = value58;
    fog->unknown5c = value5c;
    fog->unknown64 = value64;
    fog->unknown48 = farValue;
    fog->unknown4c = strength;
    fog->unknown54 = power;
  } else if (unknown20 != 0.0f) {
    mm::Col3 color = fog->unknown20 + (current->unknown00 - fog->unknown20) * unknown1c;
    // The side color of the key is copied first: used in place, unknown1c is loaded three instructions later than in the game.
    mm::Col3 sideColor = fog->unknown2c + (mm::Col3(current->unknown0c.r, current->unknown0c.g, current->unknown0c.b) - fog->unknown2c) * unknown1c;
    mm::Col3 sunColor = fog->unknown38 + (current->unknown18 - fog->unknown38) * unknown1c;
    f32 nearValue = fog->unknown44 + (current->unknown24 - fog->unknown44) * unknown1c;
    f32 farValue = fog->unknown48 + (current->unknown28 - fog->unknown48) * unknown1c;
    f32 value58 = fog->unknown58 + (current->unknown2c - fog->unknown58) * unknown1c;
    f32 value5c = fog->unknown5c + (current->unknown30 - fog->unknown5c) * unknown1c;
    f32 value60 = fog->unknown60 + (current->unknown34 - fog->unknown60) * unknown1c;
    f32 value64 = fog->unknown64 + (current->unknown38 - fog->unknown64) * unknown1c;
    fog->unknown20 = color;
    fog->unknown2c = sideColor;
    fog->unknown38 = sunColor;
    fog->unknown44 = nearValue;
    fog->unknown48 = farValue;
    fog->unknown58 = value58;
    fog->unknown5c = value5c;
    fog->unknown60 = value60;
    fog->unknown64 = value64;
    f32 strength;
    f32 value50;
    if (unknown28) {
      strength = fog->unknown4c + (current->unknown44 - fog->unknown4c) * unknown1c;
      value50 = fog->unknown50 + (current->unknown48 - fog->unknown50) * unknown1c;
    } else {
      strength = fog->unknown4c + (data->unknown2c - fog->unknown4c) * unknown1c;
      value50 = 1.0f;
    }
    f32 power = fog->unknown54 + (data->unknown30 - fog->unknown54) * unknown1c;
    fog->unknown50 = value50;
    fog->unknown54 = power;
    fog->unknown4c = strength;
  } else {
    fog->unknown20 = mm::Col3(current->unknown00.r, current->unknown00.g, current->unknown00.b);
    fog->unknown2c = mm::Col3(current->unknown0c.r, current->unknown0c.g, current->unknown0c.b);
    fog->unknown38 = mm::Col3(current->unknown18.r, current->unknown18.g, current->unknown18.b);
    fog->unknown44 = current->unknown24;
    fog->unknown48 = current->unknown28;
    fog->unknown58 = current->unknown2c;
    fog->unknown5c = current->unknown30;
    fog->unknown60 = current->unknown34;
    fog->unknown64 = current->unknown38;
    if (unknown28) {
      fog->unknown4c = current->unknown44;
      fog->unknown50 = current->unknown48;
    } else {
      fog->unknown4c = data->unknown2c;
      fog->unknown50 = 1.0f;
    }
    fog->unknown54 = data->unknown30;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: true when the weather blend is off. Its user is calcBlendRate, for setWeatherNum (0x71007e37a8). Written in place, as a local or in one `||`
// with the view work test, the tests change order or the second one is not merged (4 forms).
static bool isBlendOff(const DrPixlPostParm &parm, int screen) { return screen != 0 || parm.unknown1104; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: rate of the blend toward the time color. Its user is setWeatherNum (0x71007e37a8). About 15 forms written in place reset the blend before the rate
// is computed.
static f32 calcBlendRate(DrEnvironmentTime *time, const DrMan *drMan, const DrPixlPostParm &parm, int screen) {
  if (drMan->m_drCalcMan->m_drCalcViewWork->unknown9ac) {
    time->unknown20 = 0.0f;
  } else if (isBlendOff(parm, screen)) {
    time->unknown20 = 0.0f;
  } else if (time->unknown20 != 0.0f) {
    f32 value = 1.0f / time->unknown20;
    return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
  }
  return 1.0f;
}

void DrEnvironmentTime::setWeatherNum(DrMan *drMan, bool isChange, int screen) {
  DrPixlPostParm *parm = drMan->unknown120[drMan->unknown1c98];
  if (isChange) {
    if (unknown29 != parm->m_inOut) {
      unknown29 ^= 1;
    }
  }
  s32 &current = unknown2c;
  const s32 &weather = parm->m_weather;
  if (isChange || current != weather) {
    unknown20 = parm->getWeatherFrame();
    unknown24 = parm->getWeatherFrame();
  } else {
    unknown20 -= drMan->unknown1c8c;
    if (unknown20 < 0.0f) {
      unknown20 = 0.0f;
    }
  }
  f32 rate = calcBlendRate(this, drMan, *parm, screen);
  unknown18 = rate;
  unknown1c = rate;
  if (current != weather) {
    current = weather;
  }
}

} // namespace ml
