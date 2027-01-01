#pragma once
#include <stddef.h>
#include <string.h>

#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/particle_intrusive_list.h"
#include "types.h"

namespace ptlib {

struct vec2f;

namespace math {
class KeyFrameIP;
} // namespace math

namespace emitter {

class ExtObj;

// Evidence: EmitterManager::create_local01 calls ParticleParam::setup_keyframe_position with particle + 0x10 (0x71009286e4),
// and that function writes eleven keyframe pointers from 0xc8 on. The size is inferred: ParticleObj::m_extParam follows at 0x130.
class ParticleParam {
public:
  // Inferred role: resets the fields shared by the constructor and EmitterManager::getFreeParticle; original name unknown.
  // Evidence: both functions store the same values to 0x10..0x130 (Vec3::zero, Quat::identity, Vec3NA::zero, 1.0f at ParticleObj 0xcc..0xd4, memset of ParticleObj 0xd8..0x130).
  void unknown001() {
    unknown00 = mm::Vec3::zero;
    unknown10 = mm::Vec3::zero;
    unknown20 = mm::Vec3::zero;
    unknown30 = mm::Vec3::zero;
    unknown40 = mm::Vec3::zero;
    unknown50 = mm::Quat::identity;
    unknown6c = mm::Vec3NA::zero;
    unknown60 = mm::Vec3NA::zero;
    unknown78 = mm::Vec3NA::zero;
    unknown84 = mm::Vec3NA::zero;
    unknown90 = mm::Vec3NA::zero;
    unknown9c.x = 0.0f;
    unknown9c.y = 0.0f;
    unknown9c.z = 0.0f;
    unknowna8 = 0.0f;
    unknownac = 0.0f;
    unknownb0 = 0;
    unknownb2 = 0;
    unknownb3 = 0;
    unknownb4 = 0.0f;
    unknownb8 = 0.0f;
    // Chained: the game stores z first and merges x with y into one 64-bit store (getFreeParticle +0x1c onward); three separate statements in x, y, z order do not give it.
    unknownbc.x = unknownbc.y = unknownbc.z = 1.0f;
    memset(unknownc8, 0, sizeof(unknownc8));
  }

  void setup_keyframe_position(EmitterObj *emitter);

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // User: calcParSize (0x710092b364, 136 instructions), which loads the three multipliers as integers for the test and reuses the registers for the products. With the test
  // written out there, the first load is a float one (ldr s0 at +0x168); Vec3::isError() reloads y instead (first difference at +0x194), in place or in a helper.
  bool isValidScale() const { return mm::isValidFloat(unknownbc.x) && mm::isValidFloat(unknownbc.y) && mm::isValidFloat(unknownbc.z); }

  mm::Vec3 unknown00;   // Inferred role: position; original member name unknown.
  mm::Vec3 unknown10;   // Inferred role: previous position; original member name unknown.
  mm::Vec3 unknown20;   // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3 unknown30;   // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3 unknown40;   // Inferred role: reset by the constructor; original member name unknown.
  mm::Quat unknown50;   // Inferred role: rotation, identity by default; original member name unknown.
  mm::Vec3NA unknown60; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown6c; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown78; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown84; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown90; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown9c; // Inferred role: reset by the constructor; original member name unknown.
  f32 unknowna8;        // Inferred role: life base; original member name unknown.
  f32 unknownac;        // Inferred role: life scale; original member name unknown.
  u16 unknownb0;        // Inferred role: life; original member name unknown.
  u8 unknownb2;         // Inferred role: reset by the constructor; original member name unknown.
  u8 unknownb3;         // Inferred role: wait; original member name unknown.
  f32 unknownb4;        // Inferred role: reset by the constructor; original member name unknown.
  f32 unknownb8;        // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknownbc; // Inferred role: scale multipliers, 1.0f by default; original member name unknown.
  f32 *unknownc8[11];   // Inferred role: current key of each keyframe channel, cleared by the constructor; original member name unknown.
};

static_assert(offsetof(ParticleParam, unknown00) == 0x00, "");
static_assert(offsetof(ParticleParam, unknown10) == 0x10, "");
static_assert(offsetof(ParticleParam, unknown20) == 0x20, "");
static_assert(offsetof(ParticleParam, unknown50) == 0x50, "");
static_assert(offsetof(ParticleParam, unknown60) == 0x60, "");
static_assert(offsetof(ParticleParam, unknown6c) == 0x6c, "");
static_assert(offsetof(ParticleParam, unknown78) == 0x78, "");
static_assert(offsetof(ParticleParam, unknown84) == 0x84, "");
static_assert(offsetof(ParticleParam, unknown90) == 0x90, "");
static_assert(offsetof(ParticleParam, unknown9c) == 0x9c, "");
static_assert(offsetof(ParticleParam, unknowna8) == 0xa8, "");
static_assert(offsetof(ParticleParam, unknownac) == 0xac, "");
static_assert(offsetof(ParticleParam, unknownb0) == 0xb0, "");
static_assert(offsetof(ParticleParam, unknownb3) == 0xb3, "");
static_assert(offsetof(ParticleParam, unknownb4) == 0xb4, "");
static_assert(offsetof(ParticleParam, unknownbc) == 0xbc, "");
static_assert(offsetof(ParticleParam, unknownc8) == 0xc8, "");
static_assert(sizeof(ParticleParam) == 0x120, "");

class ParticleObj : public IntrusiveListNode {
public:
  ParticleObj();
  ~ParticleObj();
  ExtObj &getExtParam() { return *m_extParam; }
  void initUtilObj() {
    static u32 idCounter;
    unknown14c = 0.0f;
    unknown13f = 0;
    unknown138 = idCounter++;
    if (idCounter > 10000) {
      idCounter = 0;
    }
    unknown145 = 2;
  }
  void free_plight();
  void freeUtilObj();
  void particle_clear_union();
  void addCalcTbl(mm::Vec3 &vector, f32 scale);
  void calcGravity(EmitterObj *emitter, f32 speed, mm::Vec3 &result);
  void calcWind(EmitterObj *emitter, mm::Vec3 &result);
  void calcNoise(EmitterObj *emitter, mm::Vec3 &result);
  void calcVortex2(EmitterObj *emitter, mm::Vec3 &result);
  void calcNewton(EmitterObj *emitter, mm::Vec3 &result);
  void calcParRot(math::KeyFrameIP &keyFrame, f32 frame, EmitterObj *emitter, bool isCreate, f32 speed);
  void calcSpeedKeyframe(EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame, f32 emitterFrame);
  void calcParSize(int isMove, EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame, f32 emitterFrame, bool isCreate);
  void calcParPivot(math::KeyFrameIP &keyFrame, f32 frame, EmitterObj *emitter);
  void calcSpeed(EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame);
  void calcTurb(mm::Vec3 &result, f32 frequency, f32 amplitude, int octaves);
  void calcExternalColor(mm::Vec3 &color, EmitterObj *emitter, f32 &alpha, int isFirst, int isSecond);
  void move01_common_keyframe(EmitterObj *emitter, f32 speed, int isMove);
  void move_field_clip(EmitterObj *emitter, mm::Vec3 &start, mm::Vec3 &end);
  void move01_common_keyframe_uv23(EmitterObj *emitter, int isMove, f32 speed);
  void move_common_keyframe_uv23(vec2f *uv0, vec2f *uv1, f32 *rotation, EmitterObj *emitter, int index, f32 frame);
  void move_common_keyframe_uv1_full(EmitterObj *emitter, f32 frame, f32 speed);
  void move_common_keyframe_uv1_3dstep(EmitterObj *emitter, f32 frame, f32 speed);
  void calcMatColor(f32 frame, math::KeyFrameIP &keyFrame, EmitterObj *emitter, f32 emitterFrame, bool isCreate);
  void emitter_create_local_common_grav_wind(EmitterObj *emitter);
  bool move_common_check_begin_end(EmitterObj *emitter, u16 begin, u16 end, int mode) {
    f32 frame;
    if (static_cast<u32>(mode) < 2) {
      frame = emitter->unknown18c;
    } else {
      frame = m_particleParam.unknowna8 * m_particleParam.unknownac;
    }
    u32 current = static_cast<int>(frame);
    if (current < begin) {
      return false;
    }
    bool inRange = true;
    if (end != 0 && current > end) {
      inRange = false;
    }
    return inRange;
  }
  void calc_fit(f32 &pitch, f32 &yaw, const mm::Vec3 *direction);
  void calcIsFit(int isFit, EmitterObj *emitter, mm::Vec3 &direction);
  void move_type1_fit(int index, ParticleObj *particle, ParticleObj **table, EmitterObj *emitter);
  void move_type1_fit(ParticleObj *first, ParticleObj *particle, EmitterObj *emitter, mm::Vec3NA *result);
  bool move_common_wait(int isMove, f32 speed);
  bool move_common_life(int isMove, f32 speed);
  void move_common_check_begin_end_sub(EmitterObj *emitter, int mode, u16 &begin, u16 &end);
  f32 move_common_check_begin_end_fin_fout(EmitterObj *emitter, u16 begin, u16 end, u16 fadeIn, u16 fadeOut, int mode);
  void moveFlowMap(EmitterObj *emitter, int isMove);
  void move01_common_posVec(EmitterObj *emitter, int isFit);
  f32 move_common_keyframe_life(EmitterObj *emitter);

  ParticleParam m_particleParam; // Named after its class type; the game's ParticleParam, 0x120 bytes at 0x10 of ParticleObj.

  // Evidence: name from the accessor getExtParam in the assertion string "et->getExtParam().getEmParent()" of particleAlloc.
  ExtObj *m_extParam;
  int unknown138;   // Inferred role: id; original member name unknown.
  u16 unknown13c;   // Inferred role: index in the particle pool, written by init_sub; original member name unknown.
  u8 unknown13e;    // Inferred role: model particle; original member name unknown.
  u8 unknown13f;    // Inferred role: reset by initUtilObj; original member name unknown.
  u8 unknown140[4]; // Inferred role: copied from EmitterArg::unknown148; original member name unknown.
  u8 unknown144;    // Inferred role: light particle; original member name unknown.
  u8 unknown145;    // Inferred role: reset by initUtilObj; original member name unknown.
  u8 _146[0x148 - 0x146];
  u16 unknown148; // Inferred role: index in the compute particle buffer, passed to the shader by the draw functions; original member name unknown.
  u8 _14a[0x14c - 0x14a];
  f32 unknown14c; // Inferred role: offset added to the z component of ParticleParam::unknown84 by the draw functions, reset by initUtilObj; original member name unknown.
};

static_assert(offsetof(ParticleObj, m_particleParam) == 0x10, "");
static_assert(offsetof(ParticleObj, m_extParam) == 0x130, "");
static_assert(offsetof(ParticleObj, unknown138) == 0x138, "");
static_assert(offsetof(ParticleObj, unknown13c) == 0x13c, "");
static_assert(offsetof(ParticleObj, unknown13e) == 0x13e, "");
static_assert(offsetof(ParticleObj, unknown13f) == 0x13f, "");
static_assert(offsetof(ParticleObj, unknown140) == 0x140, "");
static_assert(offsetof(ParticleObj, unknown144) == 0x144, "");
static_assert(offsetof(ParticleObj, unknown145) == 0x145, "");
static_assert(offsetof(ParticleObj, unknown148) == 0x148, "");
static_assert(offsetof(ParticleObj, unknown14c) == 0x14c, "");
static_assert(sizeof(ParticleObj) == 0x150, "");

} // namespace emitter
} // namespace ptlib
