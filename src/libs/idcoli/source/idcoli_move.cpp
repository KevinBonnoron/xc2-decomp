#include <math.h>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace idcoli {

const f32 IDColiMove::s_fBaseWallDot = 0.17364822f;
const f32 IDColiMove::s_fLandingAngle = 0.49999997f;
const f32 IDColiMove::s_fLandingVecChk = -0.8660254f;

IDColiMove::IDColiMove() {
  unknown04 = 0.0f;
  unknown1b8 = 1.0f;
  unknown1bc = 2.0f;
  m_angle = 45.0f;
  m_floor = 0.4f;
  m_down = 0.05f;
  unknown1f1 = false;
  unknown1f5 = false;
  unknown124 = 0;
  unknown1f3 = false;
  unknown1ef = false;
  unknown1eb = false;
  unknown1ec = false;
  m_accuracy = false;
  unknown1ee = false;
}

void IDColiMove::setShapeParms(f32 radius, f32 height) {
  unknown1b8 = radius;
  unknown1bc = height;
}

void IDColiMove::setAngle(f32 angle) { m_angle = angle; }

void IDColiMove::setFloor(f32 floor) { m_floor = floor; }

void IDColiMove::setDown(f32 down) { m_down = down; }

void IDColiMove::setAccuracy(bool accuracy) { m_accuracy = accuracy; }

bool IDColiMove::moveColi(const mm::Vec3 &position, const mm::Vec3 &move) {
  mm::Vec3 positions[32];
  mm::Vec3 normals[32];
  u32 bits[3];
  unknown10.unknown00 = 2;
  unknown10.unknowne4 = 32;
  unknown10.unknownb8 = positions;
  unknown10.unknownc0 = normals;
  unknown10.unknownd8 = bits;
  unknown10.unknown108 = nullptr;
  m_iDColiObjChar = nullptr;
  setupParms(move);
  unknown170 = position;
  unknown1d4 = unknown170.y + unknown1b8 * 2.0f;
  unknown1cc = unknown1b8 * unknown1b8;
  calcCheckParams(unknown140);
  unknown150 = unknown170;
  unknown150.y += unknown1b8;
  unknown160 = unknown150;
  unknown1ea = false;
  for (int i = 0; i < unknown1dc; i++) {
    unknown150 += unknown190;
    if (testWallCheck() && unknown10.unknowne0 != 0) {
      wrlResTempVec wallVec[32];
      unknown120 = 0;
      unknown1f0 = false;
      unknown1f2 = false;
      calcColiBaseParms(wallVec);
    }
  }
  calcDownVec();
  if (testVecYCheck(unknown190)) {
    calcColiYVecParms(unknown190.y);
  } else {
    unknown130 = unknown150;
  }
  if (calcAABBCheck()) {
    unknown1eb = true;
    unknown1ec = true;
  }
  unknown130 -= unknown170;
  return unknown1eb;
}

void IDColiMove::setupParms(const mm::Vec3 &move) {
  unknown140 = move;
  unknown1e8 = false;
  unknown1e9 = false;
  unknown1eb = false;
  unknown1ec = false;
  unknown1ee = false;
  unknown1ef = false;
  unknown1f0 = false;
  unknown1f2 = false;
  unknown1f4 = false;
  unknown124 = 0;
  unknown1d0 = cosf(m_angle * 0.017453292f);
  f32 moveX = unknown140.x;
  f32 moveZ = unknown140.z;
  if (m_accuracy && (fabsf(moveX) >= 0.001f || fabsf(moveZ) >= 0.001f)) {
    unknown1a0.x = -moveX;
    unknown1a0.y = 0.0f;
    unknown1a0.z = -moveZ;
    f32 length = sqrtf(unknown1a0.x * unknown1a0.x + unknown1a0.y * unknown1a0.y + unknown1a0.z * unknown1a0.z);
    if (length <= 0.000001f) {
      unknown1a0 = mm::Vec3::zero;
    } else {
      f32 scale = 1.0f / length;
      unknown1a0.x = scale * unknown1a0.x;
      unknown1a0.y = scale * unknown1a0.y;
      unknown1a0.z = scale * unknown1a0.z;
    }
    unknown1f3 = true;
  } else {
    unknown1f3 = false;
  }
}

void IDColiMove::calcCheckParams(const mm::Vec3 &move) {
  unknown190 = move;
  unknown1dc = 1;
  f32 length = sqrtf(unknown190.x * unknown190.x + unknown190.y * unknown190.y + unknown190.z * unknown190.z);
  unknown1b0 = length * 0.5f;
  if (length >= 0.01f) {
    unknown1dc = static_cast<int>(length / unknown1b8);
    if (unknown1dc == 0) {
      if (m_accuracy) {
        if (unknown1ef) {
          unknown1dc = 8;
          unknown1ef = false;
        } else {
          unknown1dc = 3;
        }
      } else {
        if (unknown1ef) {
          unknown1dc = 5;
          unknown1ef = false;
        } else {
          unknown1dc = 2;
        }
      }
      unknown190 *= 1.0f / unknown1dc;
    } else {
      if (m_accuracy) {
        if (unknown1ef) {
          unknown1dc *= 8;
          unknown1ef = false;
        } else {
          unknown1dc *= 3;
        }
      } else {
        if (unknown1ef) {
          unknown1dc *= 5;
          unknown1ef = false;
        } else {
          unknown1dc *= 2;
        }
      }
      unknown190 *= 1.0f / length;
      unknown190 *= length / unknown1dc;
    }
  }
  unknown1b4 = sqrtf(unknown190.x * unknown190.x + unknown190.y * unknown190.y + unknown190.z * unknown190.z);
}

bool IDColiMove::testWallCheck() {
  for (int i = 2; i >= 0; i--) {
    unknown10.unknownd8[i] = 0;
  }
  IDColiInput input;
  IDColiInputUtil::getSphere(input, unknown150, unknown1b8, true);
  input.unknowna0 = unknown04;
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = nullptr;
  bool isHit = false;
  if (unknown01) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
      isHit |= static_cast<IDColiObjGrand *>(object)->unknown053(unknown10, input, true);
    }
  }
  if (unknown02) {
    for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
      isHit |= static_cast<IDColiObjGrdChar *>(object)->testWallSphere(unknown10, input);
    }
  }
  if (unknown00) {
    IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
    tree.startTreeAaBbMode(input.unknown00, input.unknown10);
    ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
    for (; list != nullptr; list = tree.unknown033()) {
      for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
        IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
        isHit |= object->testResultSphere(unknown10, input);
      }
    }
  }
  return isHit;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: push from `position` to the segment of the capsule, returns its squared length. User: the second loop of IDColiMove::calcColiBaseParms (0x71008cb23c). Forms tried without it:
// the two arms written in the caller (506/512), one helper shared with the third loop, in either direction (498 and 526 of 512), a single return after the if (507/512).
static inline f32 getCapsulePush(const IDColiMove &move, const mm::Vec3 &position, mm::Vec3 &push) {
  if (move.unknown1ea) {
    f32 y = move.unknown150.y;
    f32 diff = position.y - y;
    f32 segment = move.unknown1bc + move.unknown1b8 * -2.0f;
    f32 rate = (diff * segment) / (segment * segment);
    if (rate < 0.0f) {
      rate = 0.0f;
    }
    if (rate > 1.0f) {
      rate = 1.0f;
    }
    push = move.unknown150;
    push.y = y + segment * rate;
    push -= position;
    return push.unknown005(push);
  }
  push = move.unknown150 - position;
  return push.unknown005(push);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: push from `position` to the segment of the capsule. User: the third loop of IDColiMove::calcColiBaseParms (0x71008cb23c); the forms tried are those of getCapsulePush, and the
// difference built with Vec3 operator- from a copy of unknown150 (511/512).
static inline mm::Vec3 getCapsuleOffset(const IDColiMove &move, mm::Vec3 position) {
  f32 y = move.unknown150.y;
  if (move.unknown1ea) {
    f32 diff = position.y - y;
    f32 segment = move.unknown1bc + move.unknown1b8 * -2.0f;
    f32 rate = (diff * segment) / (segment * segment);
    if (rate < 0.0f) {
      rate = 0.0f;
    }
    if (rate > 1.0f) {
      rate = 1.0f;
    }
    y += segment * rate;
  }
  return mm::Vec3(move.unknown150.x - position.x, y - position.y, move.unknown150.z - position.z);
}

void IDColiMove::calcColiBaseParms(wrlResTempVec *wallVec) {
  mm::Vec3 start = unknown150;
  bool isCeiling = unknown190.y > 0.0f;
  f32 top = start.y + unknown1b8 * -2.0f + unknown1bc;
  bool isLanding = false;
  bool isHit = false;
  bool isWallHit = false;
  f32 deceleration = 0.0f;
  u32 count = unknown10.unknowne0;
  for (u32 i = 0; i < count; i++) {
    if (!isCeiling && unknown10.unknownb8[i].y >= top && unknown10.unknownc0[i].y <= 0.0f) {
      calcVecDeceleration(deceleration, unknown10.unknownc0[i]);
      isWallHit = true;
      isCeiling = true;
    }
    u32 isStock = unknown10.unknownd8[i >> 5] & (1 << (i & 31));
    if (!isStock && unknown10.unknownc0[i].y > unknown1d0) {
      isLanding = true;
    }
    if (!isHit) {
      f32 normalY = unknown10.unknownc0[i].y;
      f32 floor = unknown1d0;
      if (isStock) {
        if (normalY >= -0.01f) {
          isHit = calcWallHitChkVec(unknown10.unknownc0[i], unknown10.unknownb8[i], wallVec);
        }
      } else {
        isHit = false;
        if (normalY >= -0.01f && normalY <= floor) {
          isHit = calcWallHitChkVec(unknown10.unknownc0[i], unknown10.unknownb8[i], wallVec);
        }
      }
    }
  }
  isHit &= m_iDColiObjChar != nullptr;
  isLanding |= isHit;
  if (isHit) {
    unknown1ee = true;
  }
  bool hasStock = false;
  // A single-use local: the game loads it once before the loop. `ground = unknown150.y - 0.01f` before the loop and `start.y` give two wrong branch targets.
  f32 y = unknown150.y;
  for (u32 i = 0; i < count; i++) {
    if (unknown10.unknownd8[i >> 5] & (1 << (i & 31))) {
      hasStock = true;
      continue;
    }
    mm::Vec3 push;
    f32 lengthSq = getCapsulePush(*this, unknown10.unknownb8[i], push);
    if (lengthSq <= unknown1cc) {
      f32 length = sqrtf(lengthSq);
      if (isCeiling || unknown1ee) {
        const mm::Vec3 &normal = unknown10.unknownc0[i];
        if (unknown1d0 > normal.y) {
          calcVecDeceleration(deceleration, normal);
          isWallHit = true;
        }
        unknown150 += normal * (unknown1b8 - length);
      } else {
        f32 scale;
        if (length <= 0.001f) {
          scale = unknown1b8 - length;
        } else {
          scale = (1.0f / length) * (unknown1b8 - length);
        }
        push *= scale;
        if (unknown1d0 < unknown10.unknownc0[i].y) {
          if (!unknown1f5) {
            unknown150.y += push.y;
          } else {
            unknown150 += push;
          }
        } else {
          calcVecDeceleration(deceleration, unknown10.unknownc0[i]);
          if (y - 0.01f <= unknown10.unknownb8[i].y) {
            unknown150 += push;
          } else if (!(unknown150.y - unknown1b8 + m_floor >= unknown10.unknownb8[i].y) || unknown1f5) {
            unknown150 += push;
          } else {
            unknown150.y += push.y;
          }
          isWallHit = true;
        }
      }
    }
  }
  bool isPushed = false;
  if (hasStock) {
    for (u32 i = 0; i < count; i++) {
      if (!(unknown10.unknownd8[i >> 5] & (1 << (i & 31)))) {
        continue;
      }
      mm::Vec3 push = getCapsuleOffset(*this, unknown10.unknownb8[i]);
      f32 lengthSq = push.unknown005(push);
      if (lengthSq <= unknown1cc) {
        f32 length = sqrtf(lengthSq);
        f32 scale;
        if (length <= 0.001f) {
          scale = unknown1b8 - length;
        } else {
          scale = (1.0f / length) * (unknown1b8 - length);
        }
        push *= scale;
        if (isCeiling || unknown1ee) {
          if (!(unknown150.y - unknown1b8 + m_floor >= unknown10.unknownb8[i].y)) {
            calcVecDeceleration(deceleration, unknown10.unknownc0[i]);
            isWallHit = true;
          }
          unknown150 += push;
        } else if (unknown150.y - unknown1b8 + m_floor >= unknown10.unknownb8[i].y) {
          if (!unknown1f5) {
            unknown150.y += push.y;
          } else {
            unknown150 += push;
          }
        } else {
          isPushed = true;
          unknown150 += push;
        }
      }
    }
  }
  if (deceleration > 0.0f) {
    f32 slow = ((1.0f - deceleration) + 3.0f) * 0.25f;
    if (slow > 1.0f) {
      slow = 1.0f;
    }
    unknown190.x *= slow;
    unknown190.z *= slow;
  }
  unknown1e8 |= isWallHit | isPushed;
  if (unknown1ee && unknown190.y < 0.0f) {
    unknown190.y = 0.0f;
  }
  unknown160 += unknown150 - start;
  unknown1eb |= isLanding;
  unknown1ec |= isLanding;
}

void IDColiMove::calcDownVec() {
  unknown150.y -= unknown1b8;
  unknown190 = mm::Vec3(unknown150.x, unknown150.y + unknown1b8 * 2.0f, unknown150.z);
  unknown1d8 = -(unknown1b8 * 2.0f);
  if (unknown140.y <= 0.0f) {
    if (!unknown1ee) {
      unknown1d8 -= m_down;
      if (unknown1d4 < unknown190.y) {
        unknown1d8 += unknown1d4 - unknown190.y;
      }
    }
  } else {
    unknown1d8 = 0.0f;
  }
}

// 0x71008cbab8 (238 instructions). The two probes (i == 0 and i == 1) differ in the offset of the start point, so each arm calls getLine itself; `isHit` is a function-level flag
// set by every loop (a positive guard and no early return keeps the game's `orr; and #1` masks of the flag). The tree walk is written out as in testWallCheck and the
// IDColiDef tests (ruling 8: the game repeats it with another callee in each): a static helper holding the whole `if (unknown00)` block (tree, walk, `testResultLine`)
// was measured on this function (2026-12-05): 246 instructions against the game's 238, 85 differing rows.
bool IDColiMove::testVecYCheck(const mm::Vec3 &vector) {
  bool isHit = false;
  if (unknown1d8 != 0.0f) {
    for (int i = 0; i < 2; i++) {
      unknown10.unknown030();
      unknown10.unknownf8 = nullptr;
      unknown10.m_iDColiCallBack = nullptr;
      IDColiInput input;
      {
        mm::Vec3 end;
        if (i != 0) {
          mm::Vec3 shifted;
          shifted.x = vector.x + 0.02f;
          shifted.y = vector.y + 0.0f;
          shifted.z = vector.z + 0.04f;
          f32 y = unknown1d8 - 0.01f;
          end.x = shifted.x + 0.0f;
          end.y = y + shifted.y;
          end.z = shifted.z + 0.0f;
          IDColiInputUtil::getLine(input, shifted, end, true);
        } else {
          f32 y = unknown1d8 - 0.01f;
          end.x = vector.x + -0.03f;
          end.y = y + vector.y;
          end.z = vector.z + -0.02f;
          IDColiInputUtil::getLine(input, vector, end, true);
        }
      }
      input.unknowna0 = unknown04;
      if (unknown01) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
          isHit |= static_cast<IDColiObjGrand *>(object)->unknown051(unknown10, input);
        }
      }
      if (unknown02) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
          isHit |= static_cast<IDColiObjGrdChar *>(object)->testLine(unknown10, input);
        }
      }
      if (isHit) {
        unknown124 = unknown10.unknowne0;
      }
      if (unknown00) {
        IDColiUtilTreeAcc tree(IDColiManager::get()->unknownd8[0]);
        tree.startTreeAaBbMode(input.unknown00, input.unknown10);
        ColiLinkList<IDColiTreeObj> *list = tree.unknown033();
        for (; list != nullptr; list = tree.unknown033()) {
          for (IDColiTreeObj *node = list->m_head; node != nullptr; node = node->unknown08) {
            IDColiObjCharCheck *object = static_cast<IDColiObjCharCheck *>(reinterpret_cast<unknown031 *>(node)->unknown10);
            isHit |= object->testResultLine(unknown10, input);
          }
        }
      }
      if (isHit) {
        break;
      }
    }
  }
  return isHit;
}

void IDColiMove::calcColiYVecParms(f32 y) {
  f32 base = unknown150.y;
  f32 ceilingY = base;
  f32 groundY = base;
  bool isLanding = false;
  bool isGround = false;
  bool isStep = false;
  u32 count = unknown10.unknowne0;
  for (u32 i = 0; i < count; i++) {
    if (unknown10.unknownc0[i].y < 0.0f) {
      f32 position = unknown10.unknownb8[i].y;
      if (position < y && position > base) {
        groundY = position - unknown1b8;
        isStep = true;
        y = position;
      }
    }
  }
  f32 limit = y;
  if (isStep) {
    limit = y + 0.1f;
  }
  f32 top = base + unknown1b8 * 2.0f;
  bool isCeiling = false;
  isStep = false;
  for (u32 i = 0; i < count; i++) {
    f32 normalY = unknown10.unknownc0[i].y;
    if (normalY > 0.0f) {
      f32 position = unknown10.unknownb8[i].y;
      if (base <= position && position < top) {
        if (ceilingY <= position) {
          ceilingY = position;
        }
        if (normalY > unknown1d0) {
          isGround |= unknown124 > i;
          isLanding = true;
        }
        isCeiling = true;
      } else if (position < limit) {
        if (isStep) {
          if (position > groundY) {
            groundY = position;
          }
        } else {
          groundY = position;
        }
        if (normalY > unknown1d0) {
          isGround |= unknown124 > i;
          isLanding = true;
        }
        isStep = true;
      }
    }
  }
  // The game keeps the first two arms apart although both store the same height (str s5 at 0x71008cbfc8, str s1 at 0x71008cc000); one merged condition does not compile to its code.
  if (isCeiling) {
    unknown130 = mm::Vec3(unknown150.x, ceilingY, unknown150.z);
  } else if (unknown1b8 < fabsf(groundY)) {
    unknown130 = mm::Vec3(unknown150.x, ceilingY, unknown150.z);
  } else {
    unknown130 = mm::Vec3(unknown150.x, groundY, unknown150.z);
  }
  if (unknown140.y <= 0.01f) {
    unknown1eb |= isLanding;
    unknown1ec |= isGround;
  }
}

bool IDColiMove::calcAABBCheck() {
  mm::Vec3 max;
  mm::Vec3 min;
  bool isOut = false;
  if (IDColiManager::get()->getGrandAABB(max, min)) {
    if (unknown130.y <= min.y - 50.0f) {
      unknown130.y = min.y - 50.0f;
      isOut = true;
    }
  }
  unknown130.y += unknown1b8;
  return isOut;
}

bool IDColiMove::moveColi(IDColiObj *object, const mm::Vec3 &move) {
  if (object->unknown18 & 4) {
    unknown130 = move;
    return true;
  }

  mm::Vec3 positions[32];
  mm::Vec3 normals[32];
  u32 bits[3];
  m_iDColiObjChar = static_cast<IDColiObjChar *>(object);
  unknown10.unknown00 = 2;
  unknown10.unknowne4 = 32;
  unknown10.unknownb8 = positions;
  unknown10.unknownc0 = normals;
  unknown10.unknownd8 = bits;
  unknown10.unknown108 = object;
  setupParms(move);
  unknown10.unknowne8 = static_cast<IDColiObjChar *>(object)->m_offMaterialBit;
  m_down = static_cast<IDColiObjChar *>(object)->m_adsorption;
  calcCheckParams(unknown140);
  unknown1f5 = false;
  if ((object->unknown18 & 8) && !(object->unknown20 & IDColiObj::FLAG_UNKNOWN_0)) {
    unknown1f5 = true;
  }
  if (object->unknown1c & 0x100) {
    return moveDataColi();
  }
  IDColiObjChar *character = static_cast<IDColiObjChar *>(object);
  IDColiPrimitive::s_CallBasePos[character->unknownc4](unknown170, unknown180, unknown1ea, unknown1b8, unknown1bc, character->unknownd0);
  return moveDefColi();
}

inline void IDColiMove::unknown910(u32 bit, u32 isSet) {
  if (isSet == 0) {
    m_iDColiObjChar->unknown20 &= ~bit;
  } else {
    m_iDColiObjChar->unknown20 |= bit;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: reads the position, direction and size of the moved shape through the table of its primitive type. Only the work pointer before the type matches moveDataColi (0x71008cc24c): the call written
// directly and a helper taking the object were measured (710 instructions, 3 to 5 rows).
static inline void callBasePos(mm::Vec3 &position, mm::Vec3 &direction, bool &isCapsule, f32 &radius, f32 &height, const void *work, IDColiBaseType type) {
  IDColiPrimitive::s_CallBasePos[type](position, direction, isCapsule, radius, height, work);
}

bool IDColiMove::moveDataColi() {
  IDColiObjChar *object = m_iDColiObjChar;
  u32 isLineCheck = object->unknown18 & 1;
  const u8 *binary = reinterpret_cast<const u8 *>(object->unknown1d0);
  u32 isObjectCheck = object->unknown18 & 2;
  mm::Vec3 work;
  const unknown022 *info = reinterpret_cast<const unknown022 *>(object->unknown1d0->unknown0c + binary);
  if (info->unknown28.unknown04 != 0) {
    work = mm::Vec3(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < unknown1dc; i++) {
      work += unknown190;
      const u16 *list = reinterpret_cast<const u16 *>(binary + info->unknown28.unknown00);
      for (int j = 0; j < info->unknown28.unknown04; j++) {
        const unknown008 *prim = &object->unknown1e8[list[j]];
        IDColiPrimitive::s_CallBasePos[prim->unknownb0](unknown170, unknown180, unknown1ea, unknown1b8, unknown1bc, prim);
        unknown170 += work;
        setupBaseColiParam();
        const mm::Vec3 position = unknown150;
        if (testWallObject(false, isObjectCheck, false, ColiCheckType_UNKNOWN_2) && unknown10.unknowne0 != 0) {
          calcColiShapeParms();
        }
        work += unknown150 - position;
      }
    }
    calcCheckParams(work);
  }
  if (info->unknown38.unknown04 != 0) {
    mm::Vec3 move;
    f32 count = unknown1dc;
    move.x = unknown190.x * count;
    move.y = count * unknown190.y;
    move.z = unknown190.z * count;
    mm::Vec3 total(0.0f, 0.0f, 0.0f);
    const u16 *list = reinterpret_cast<const u16 *>(binary + info->unknown38.unknown00);
    for (int j = 0; j < info->unknown38.unknown04; j++) {
      const unknown008 *prim = &object->unknown1e8[list[j]];
      IDColiPrimitive::s_CallBasePos[prim->unknownb0](unknown170, unknown180, unknown1ea, unknown1b8, unknown1bc, prim);
      work.x = move.x + prim->unknown60.x;
      work.y = move.y + prim->unknown60.y;
      work.z = move.z + prim->unknown60.z;
      unknown170 -= prim->unknown60;
      setupBaseColiParam();
      calcCheckParams(work);
      const mm::Vec3 target = unknown190 * static_cast<f32>(unknown1dc) + unknown150;
      for (int i = 0; i < unknown1dc; i++) {
        wrlResTempVec wallVec[32];
        unknown120 = 0;
        unknown1f0 = false;
        unknown1f2 = false;
        unknown150 += unknown190;
        unknown160 += unknown190;
        if (testWallObject(isLineCheck, isObjectCheck, isLineCheck, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
          calcColiBaseParms(wallVec);
        }
      }
      total += unknown150 - target;
    }
    move = move + total;
    calcCheckParams(move);
  }
  callBasePos(unknown170, unknown180, unknown1ea, unknown1b8, unknown1bc, object->unknownd0, object->unknownc4);
  setupBaseColiParam();
  mm::Vec3 end = unknown160;
  mm::Vec3 position = unknown150;
  if (m_accuracy) {
    mm::Vec3 move;
    f32 count = unknown1dc;
    move.x = unknown190.x * count;
    move.y = count * unknown190.y;
    move.z = count * unknown190.z;
    move.y -= m_down;
    unknown150 += move;
    unknown160 += move;
    if (testWallObject(isLineCheck, false, isLineCheck, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
      calcColiStateParams();
      f32 count = unknown1dc;
      move.x = unknown190.x * count;
      move.y = count * unknown190.y;
      move.z = count * unknown190.z;
      unknown1ef = true;
      calcCheckParams(move);
    }
    unknown150 = position;
    unknown160 = end;
  }
  for (int i = 0; i < unknown1dc; i++) {
    unknown120 = 0;
    const mm::Vec3 stepPosition = unknown150;
    wrlResTempVec wallVec[32];
    unknown1f0 = false;
    unknown1f2 = false;
    const mm::Vec3 stepEnd = unknown160;
    unknown150 += unknown190;
    unknown160 += unknown190;
    if (testWallObject(false, isObjectCheck, isLineCheck, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
      calcColiBaseParms(wallVec);
      mm::Vec3 move = unknown150;
      move -= stepPosition;
      unknown150 = move;
      unknown150 += stepPosition;
      unknown160 = move;
      unknown160 += stepEnd;
    }
    if (testWallObject(isLineCheck, false, false, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
      calcColiBaseParms(wallVec);
    }
  }
  calcDownVec();
  if (testVecYObject(unknown190, ColiCheckType_UNKNOWN_0)) {
    calcColiYVecParms(unknown190.y);
  } else {
    unknown130 = unknown150;
  }
  if (calcAABBCheck()) {
    m_iDColiObjChar->unknown20 |= 2;
    unknown1ec = true;
    unknown1eb = true;
  } else {
    m_iDColiObjChar->unknown20 &= ~2;
  }
  unknown1eb |= unknown1f4;
  unknown1ec |= unknown1f4;
  unknown130 -= unknown170;
  unknown910(1, unknown1eb);
  unknown910(8, unknown1ec);
  unknown910(4, unknown1e8);
  return unknown1eb;
}

bool IDColiMove::moveDefColi() {
  setupBaseColiParam();
  const mm::Vec3 position = unknown150;
  u32 isLineCheck = m_iDColiObjChar->unknown18 & 1;
  const mm::Vec3 end = unknown160;
  u32 isObjectCheck = m_iDColiObjChar->unknown18 & 2;
  if (unknown1dc > 0) {
    bool isHit = false;
    for (int i = 0; i < unknown1dc; i++) {
      unknown150 += unknown190;
      unknown160 += unknown190;
      if (testWallObject(false, isObjectCheck, false, ColiCheckType_UNKNOWN_2) && unknown10.unknowne0 != 0) {
        calcColiShapeParms();
        isHit = true;
      }
    }
    if (isHit) {
      mm::Vec3 move;
      move.x = unknown150.x - position.x;
      move.y = unknown150.y - position.y;
      move.z = unknown150.z - position.z;
      if (m_accuracy) {
        unknown1ef = true;
      }
      calcCheckParams(move);
    }
  }
  unknown150 = position;
  unknown160 = end;
  if (m_accuracy) {
    f32 scale = unknown1dc * 0.5f;
    mm::Vec3 move;
    move.x = unknown190.x * scale;
    move.y = scale * unknown190.y;
    move.z = scale * unknown190.z;
    move.y -= m_down * 0.5f;
    unknown150 += move;
    unknown160 += move;
    if (testWallObject(isLineCheck, false, isLineCheck, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
      calcColiStateParams();
      f32 count = unknown1dc;
      move.x = unknown190.x * count;
      move.y = count * unknown190.y;
      move.z = count * unknown190.z;
      unknown1ef = true;
      calcCheckParams(move);
    }
    unknown150 = position;
    unknown160 = end;
  }
  for (int i = 0; i < unknown1dc; i++) {
    unknown120 = 0;
    wrlResTempVec wallVec[32];
    unknown1f0 = false;
    const mm::Vec3 stepPosition = unknown150;
    unknown1f2 = false;
    unknown150 += unknown190;
    const mm::Vec3 stepEnd = unknown160;
    unknown160 += unknown190;
    if (testWallObject(false, isObjectCheck, isLineCheck, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
      calcColiBaseParms(wallVec);
      mm::Vec3 move = unknown150;
      move -= stepPosition;
      unknown150 = move;
      unknown150 += stepPosition;
      unknown160 = move;
      unknown160 += stepEnd;
    }
    if (testWallObject(isLineCheck, false, false, ColiCheckType_UNKNOWN_1) && unknown10.unknowne0 != 0) {
      calcColiBaseParms(wallVec);
    }
  }
  calcDownVec();
  if (testVecYObject(unknown190, ColiCheckType_UNKNOWN_0)) {
    calcColiYVecParms(unknown190.y);
  } else {
    unknown130 = unknown150;
  }
  if (calcAABBCheck()) {
    m_iDColiObjChar->unknown20 |= 2;
    unknown1eb = true;
    unknown1ec = true;
  } else {
    m_iDColiObjChar->unknown20 &= ~2;
  }
  unknown1eb |= unknown1f4;
  unknown1ec |= unknown1f4;
  unknown130 -= unknown170;
  unknown910(1, unknown1eb);
  unknown910(8, unknown1ec);
  unknown910(4, unknown1e8);
  return unknown1eb;
}

void IDColiMove::setupBaseColiParam() {
  unknown1cc = unknown1b8 * unknown1b8;
  unknown1d4 = unknown170.y + unknown1b8 * 2.0f;
  unknown1ea = unknown1bc - unknown1b8 * 2.0f > 0.01f;
  if (!unknown1ea) {
    unknown1bc = unknown1b8 * 2.0f;
  }
  unknown150 = unknown170;
  unknown160 = unknown170;
  if (unknown1ea) {
    unknown160 += unknown180;
  }
}

// 0x71008cd4ec. The capsule and the sphere case differ in the test they call on every object.
bool IDColiMove::testWallObject(bool isGrandCheck, bool isObjectCheck, bool isWallCheck, ColiCheckType type) {
  for (int i = 2; i >= 0; i--) {
    unknown10.unknownd8[i] = 0;
  }
  unknown10.unknown030();
  unknown10.unknownf8 = nullptr;
  unknown10.m_iDColiCallBack = nullptr;
  bool isHit = false;
  IDColiInput input;
  if (unknown1ea) {
    IDColiInputUtil::getCapsule(input, unknown150, unknown160, unknown1b8, true);
    input.unknowna0 = unknown04;
    if (isGrandCheck) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        isHit |= static_cast<IDColiObjGrand *>(object)->unknown056(unknown10, input, false);
      }
    }
    if (isWallCheck) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        isHit |= static_cast<IDColiObjGrand *>(object)->unknown056(unknown10, input, true);
      }
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        isHit |= static_cast<IDColiObjGrdChar *>(object)->testWallCapsule(unknown10, input);
      }
    }
    if (isObjectCheck) {
      IDColiObjBase *base = m_iDColiObjChar;
      IDColiObjBase *prev = base->unknown188[0];
      IDColiObjBase *next = base->unknown198[0];
      for (IDColiObjBase *node = unknown172(base, unknown1b0, prev); node != nullptr; node = unknown172(base, unknown1b0, prev)) {
        isHit |= static_cast<IDColiObjCharCheck *>(node)->testTypeCapsule(unknown10, input, type);
      }
      for (IDColiObjBase *node = unknown173(base, unknown1b0, next); node != nullptr; node = unknown173(base, unknown1b0, next)) {
        isHit |= static_cast<IDColiObjCharCheck *>(node)->testTypeCapsule(unknown10, input, type);
      }
    }
  } else {
    IDColiInputUtil::getSphere(input, unknown150, unknown1b8, true);
    input.unknowna0 = unknown04;
    if (isGrandCheck) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        isHit |= static_cast<IDColiObjGrand *>(object)->unknown055(unknown10, input, false);
      }
    }
    if (isWallCheck) {
      for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
        isHit |= static_cast<IDColiObjGrand *>(object)->unknown055(unknown10, input, true);
      }
      for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
        isHit |= static_cast<IDColiObjGrdChar *>(object)->testWallSphere(unknown10, input);
      }
    }
    if (isObjectCheck) {
      IDColiObjBase *base = m_iDColiObjChar;
      IDColiObjBase *prev = base->unknown188[0];
      IDColiObjBase *next = base->unknown198[0];
      for (IDColiObjBase *node = unknown172(base, unknown1b0, prev); node != nullptr; node = unknown172(base, unknown1b0, prev)) {
        isHit |= static_cast<IDColiObjCharCheck *>(node)->testTypeSphere(unknown10, input, type);
      }
      for (IDColiObjBase *node = unknown173(base, unknown1b0, next); node != nullptr; node = unknown173(base, unknown1b0, next)) {
        isHit |= static_cast<IDColiObjCharCheck *>(node)->testTypeSphere(unknown10, input, type);
      }
    }
  }
  return isHit;
}

// 0x71008ce05c. The two probes (i == 0 and i == 1) differ in the offset of the start point, so each arm calls getLine itself, as in testVecYCheck.
bool IDColiMove::testVecYObject(const mm::Vec3 &vector, ColiCheckType type) {
  bool isHit = false;
  if (unknown1d8 != 0.0f) {
    for (int i = 0; i < 2; i++) {
      unknown10.unknown030();
      unknown10.unknownf8 = nullptr;
      unknown10.m_iDColiCallBack = nullptr;
      IDColiInput input;
      {
        mm::Vec3 end;
        if (i != 0) {
          mm::Vec3 shifted;
          shifted.x = vector.x + 0.01f;
          shifted.y = vector.y + 0.0f;
          shifted.z = vector.z + 0.01f;
          f32 y = unknown1d8 - 0.05f;
          end.x = shifted.x + 0.0f;
          end.y = y + shifted.y;
          end.z = shifted.z + 0.0f;
          IDColiInputUtil::getLine(input, shifted, end, true);
        } else {
          f32 y = unknown1d8 - 0.05f;
          end.x = vector.x + 0.0f;
          end.y = y + vector.y;
          end.z = vector.z + 0.0f;
          IDColiInputUtil::getLine(input, vector, end, true);
        }
      }
      input.unknowna0 = unknown04;
      if (m_iDColiObjChar->unknown18 & 1) {
        for (IDColiObj *object = IDColiManager::get()->unknown08[0].m_head; object != nullptr; object = object->unknown10) {
          isHit |= static_cast<IDColiObjGrand *>(object)->unknown051(unknown10, input);
        }
        for (IDColiObj *object = IDColiManager::get()->unknown08[3].m_head; object != nullptr; object = object->unknown10) {
          isHit |= static_cast<IDColiObjGrdChar *>(object)->testLine(unknown10, input);
        }
      }
      if (isHit) {
        unknown124 = unknown10.unknowne0;
      }
      if (m_iDColiObjChar->unknown18 & 2) {
        IDColiObjBase *base = m_iDColiObjChar;
        IDColiObjBase *prev = base->unknown188[0];
        IDColiObjBase *next = base->unknown198[0];
        for (IDColiObjBase *node = unknown172(base, unknown1b0, prev); node != nullptr; node = unknown172(base, unknown1b0, prev)) {
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testTypeLine(unknown10, input, type);
        }
        for (IDColiObjBase *node = unknown173(base, unknown1b0, next); node != nullptr; node = unknown173(base, unknown1b0, next)) {
          isHit |= static_cast<IDColiObjCharCheck *>(node)->testTypeLine(unknown10, input, type);
        }
      }
      if (isHit) {
        break;
      }
    }
  }
  return isHit;
}

void IDColiMove::calcColiShapeParms() {
  wrlResTempVec wallVec[32];
  unknown120 = 0;
  f32 scale;
  if (unknown1ea) {
    scale = 1.0f / (unknown180.x * unknown180.x + unknown180.y * unknown180.y + unknown180.z * unknown180.z);
  } else {
    scale = 1.0f;
  }
  u32 count = unknown10.unknowne0;
  for (u32 i = 0; i < count; i++) {
    const mm::Vec3 &position = unknown10.unknownb8[i];
    mm::Vec3 push = unknown150 - position;
    if (unknown1ea) {
      mm::Vec3 offset = position - unknown150;
      f32 rate = scale * (offset.x * unknown180.x + offset.y * unknown180.y + offset.z * unknown180.z);
      if (rate < 0.0f) {
        rate = 0.0f;
      }
      if (rate > 1.0f) {
        rate = 1.0f;
      }
      push = unknown150 + unknown180 * rate - position;
    }
    f32 lengthSq = push.x * push.x + push.y * push.y + push.z * push.z;
    if (lengthSq <= unknown1cc) {
      f32 length = sqrtf(lengthSq);
      if (length <= 0.001f) {
        push *= unknown1b8 - length;
      } else {
        mm::Vec3 direction = push;
        f32 directionLength = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        if (directionLength <= 0.000001f) {
          direction = mm::Vec3::zero;
        } else {
          f32 directionScale = 1.0f / directionLength;
          direction.x = directionScale * direction.x;
          direction.y = directionScale * direction.y;
          direction.z = directionScale * direction.z;
        }
        const mm::Vec3 &normal = unknown10.unknownc0[i];
        if (direction.x * normal.x + direction.y * normal.y + direction.z * normal.z <= -0.9888f) {
          push = normal;
          push *= unknown1b8 - length;
        } else {
          push *= (1.0f / length) * (unknown1b8 - length);
        }
      }
      unknown150 += push;
      if (!unknown1eb && unknown10.unknownc0[i].y > 0.0f) {
        unknown1eb = calcWallHitChkVec(unknown10.unknownc0[i], unknown10.unknownb8[i], wallVec);
      }
    }
  }
}

bool IDColiMove::calcColiStateParams() {
  wrlResTempVec wallVec[32];
  bool isHit = false;
  u32 count = unknown10.unknowne0;
  unknown120 = 0;
  unknown1f1 = true;
  f32 deceleration = 0.0f;
  f32 top = unknown150.y + unknown1b8 * -2.0f + unknown1bc;
  bool isCeiling = unknown190.y > 0.0f;
  for (u32 i = 0; i < count; i++) {
    if (!isCeiling && unknown10.unknownb8[i].y >= top && unknown10.unknownc0[i].y <= 0.0f) {
      calcVecDeceleration(deceleration, unknown10.unknownc0[i]);
      isCeiling = true;
    }
    if (!isHit) {
      u32 *flags = unknown10.unknownd8;
      u32 isStock = flags[i >> 5] & (1 << (i & 31));
      f32 normalY = unknown10.unknownc0[i].y;
      f32 floor = unknown1d0;
      if (isStock) {
        if (normalY >= -0.01f) {
          isHit = calcWallHitChkVec(unknown10.unknownc0[i], unknown10.unknownb8[i], wallVec);
        }
      } else if (normalY > -0.01f && normalY <= floor) {
        isHit = calcWallHitChkVec(unknown10.unknownc0[i], unknown10.unknownb8[i], wallVec);
      }
    }
  }
  unknown1f1 = false;
  if (unknown140.y < 0.0f) {
    unknown1f4 |= isHit;
  }
  return true;
}

bool IDColiMove::calcWallHitChkVec(const mm::Vec3 &normal, const mm::Vec3 &position, wrlResTempVec *wallVec) {
  if (unknown140.y <= 0.0f) {
    f32 x = position.x - unknown150.x;
    f32 z = position.z - unknown150.z;
    f32 length = sqrtf(x * x + z * z);
    if (length >= 0.01f) {
      if (unknown1f0) {
        return true;
      }
    } else {
      if (unknown1f1) {
        return false;
      }
      if (unknown120 != 0) {
        return true;
      }
      unknown1f0 = true;
      return false;
    }
    x *= 1.0f / length;
    z *= 1.0f / length;
    if (normal.y > 0.01f) {
      unknown1f2 = true;
    }
    if (unknown1f2 && unknown120 != 0) {
      for (int i = 0; i < unknown120; i++) {
        if (x * wallVec[i].unknown00 + z * wallVec[i].unknown04 < s_fLandingVecChk) {
          return true;
        }
      }
      if (unknown120 >= 2) {
        f32 angle = atan2f(x, z);
        f32 leftZ = cosf(2.0943952f - angle);
        f32 leftX = -sinf(2.0943952f - angle);
        f32 rightZ = cosf(-2.0943952f - angle);
        f32 rightX = -sinf(-2.0943952f - angle);
        u32 side = 0;
        for (int i = 0; i < unknown120; i++) {
          if (!(side & 1) && wallVec[i].unknown00 * leftX + wallVec[i].unknown04 * leftZ >= s_fLandingAngle) {
            side |= 1;
            if (side == 3) {
              return true;
            }
          }
          if (!(side & 2) && wallVec[i].unknown00 * rightX + wallVec[i].unknown04 * rightZ >= s_fLandingAngle) {
            side |= 2;
            if (side == 3) {
              return true;
            }
          }
        }
      }
    }
    if (unknown120 < 32) {
      wallVec[unknown120].unknown00 = x;
      wallVec[unknown120].unknown04 = z;
      unknown120++;
    }
  }
  return false;
}

void IDColiMove::calcVecDeceleration(f32 &value, mm::Vec3 vector) {
  if (unknown1f3) {
    f32 dot = unknown1a0.x * vector.x + unknown1a0.z * vector.z;
    if (dot > value) {
      value = dot;
    }
  }
}

bool IDColiMove::calcColiSubShapeParms() {
  wrlResTempVec wallVec[32];
  f32 scale;
  if (unknown1ea) {
    scale = 1.0f / (unknown180.x * unknown180.x + unknown180.y * unknown180.y + unknown180.z * unknown180.z);
  } else {
    scale = 1.0f;
  }
  bool isHit = false;
  u32 count = unknown10.unknowne0;
  for (u32 i = 0; i < count; i++) {
    const mm::Vec3 &position = unknown10.unknownb8[i];
    mm::Vec3 push = unknown150 - position;
    if (unknown1ea) {
      mm::Vec3 offset = position - unknown150;
      f32 rate = scale * (offset.x * unknown180.x + offset.y * unknown180.y + offset.z * unknown180.z);
      if (rate < 0.0f) {
        rate = 0.0f;
      }
      if (rate > 1.0f) {
        rate = 1.0f;
      }
      push = unknown150 + unknown180 * rate - position;
    }
    f32 lengthSq = push.x * push.x + push.y * push.y + push.z * push.z;
    if (lengthSq <= unknown1cc) {
      f32 length = sqrtf(lengthSq);
      if (length <= 0.001f) {
        push *= unknown1b8 - length;
      } else {
        mm::Vec3 direction = push;
        f32 directionLength = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        if (directionLength <= 0.000001f) {
          direction = mm::Vec3::zero;
        } else {
          f32 directionScale = 1.0f / directionLength;
          direction.x = directionScale * direction.x;
          direction.y = directionScale * direction.y;
          direction.z = directionScale * direction.z;
        }
        const mm::Vec3 &normal = unknown10.unknownc0[i];
        if (direction.x * normal.x + direction.y * normal.y + direction.z * normal.z <= -0.9888f) {
          push = normal;
          push *= unknown1b8 - length;
        } else {
          push *= (1.0f / length) * (unknown1b8 - length);
        }
      }
      unknown150 += push;
      if (!isHit && unknown10.unknownc0[i].y > 0.0f) {
        isHit = calcWallHitChkVec(unknown10.unknownc0[i], unknown10.unknownb8[i], wallVec);
      }
    }
  }
  return isHit;
}

} // namespace idcoli
