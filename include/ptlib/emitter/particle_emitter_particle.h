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

class ParticleObj : public IntrusiveListNode {
public:
  ParticleObj();
  ~ParticleObj();
  // Inferred role: resets the fields shared by the constructor and EmitterManager::getFreeParticle; original name unknown.
  // Evidence: both functions store the same values to 0x10..0x130 (Vec3::zero, Quat::identity, Vec3NA::zero, 1.0f at 0xcc..0xd4, memset of 0xd8..0x130).
  void unknown001() {
    unknown10 = mm::Vec3::zero;
    unknown20 = mm::Vec3::zero;
    unknown30 = mm::Vec3::zero;
    unknown40 = mm::Vec3::zero;
    unknown50 = mm::Vec3::zero;
    unknown60 = mm::Quat::identity;
    unknown7c = mm::Vec3NA::zero;
    unknown70 = mm::Vec3NA::zero;
    unknown88 = mm::Vec3NA::zero;
    unknown94 = mm::Vec3NA::zero;
    unknowna0 = mm::Vec3NA::zero;
    unknownac.x = 0.0f;
    unknownac.y = 0.0f;
    unknownac.z = 0.0f;
    unknownb8 = 0.0f;
    unknownbc = 0.0f;
    unknownc0 = 0;
    unknownc2 = 0;
    unknownc3 = 0;
    unknownc4 = 0.0f;
    unknownc8 = 0.0f;
    unknowncc.z = 1.0f;
    unknowncc.x = 1.0f;
    unknowncc.y = 1.0f;
    memset(unknownd8, 0, sizeof(unknownd8));
  }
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
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // User: calcParSize (0x710092b364, 136 instructions), which loads the three multipliers as integers for the test and reuses the registers for the products. With the test
  // written out there, the first load is a float one (ldr s0 at +0x168); Vec3::isError() reloads y instead (first difference at +0x194), in place or in a helper.
  bool isValidScale() const { return mm::isValidFloat(unknowncc.x) && mm::isValidFloat(unknowncc.y) && mm::isValidFloat(unknowncc.z); }
  void calcParPivot(math::KeyFrameIP &keyFrame, f32 frame, EmitterObj *emitter);
  void calcSpeed(EmitterObj *emitter, math::KeyFrameIP &keyFrame, f32 frame);
  void calcTurb(mm::Vec3 &result, f32 frequency, f32 amplitude, int octaves);
  void calcExternalColor(mm::Vec3 &color, EmitterObj *emitter, f32 &alpha, int isFirst, int isSecond);
  void move01_common_keyframe(EmitterObj *emitter, f32 speed, int isMove);
  void move_field_clip(EmitterObj *emitter, mm::Vec3 &start, mm::Vec3 &end);
  void move01_common_keyframe_uv23(EmitterObj *emitter, int isMove, f32 speed);
  void move_common_keyframe_uv23(vec2f *uv0, vec2f *uv1, f32 *rotation, EmitterObj *emitter, int index, f32 frame);
  void move_common_keyframe_uv1_full(EmitterObj *emitter, f32 frame, f32 speed);
  void calcMatColor(f32 frame, math::KeyFrameIP &keyFrame, EmitterObj *emitter, f32 emitterFrame, bool isCreate);
  void emitter_create_local_common_grav_wind(EmitterObj *emitter);
  bool move_common_check_begin_end(EmitterObj *emitter, u16 begin, u16 end, int mode) {
    f32 frame;
    if (static_cast<u32>(mode) < 2) {
      frame = emitter->unknown18c;
    } else {
      frame = unknownb8 * unknownbc;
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

  mm::Vec3 unknown10;   // Inferred role: position; original member name unknown.
  mm::Vec3 unknown20;   // Inferred role: previous position; original member name unknown.
  mm::Vec3 unknown30;   // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3 unknown40;   // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3 unknown50;   // Inferred role: reset by the constructor; original member name unknown.
  mm::Quat unknown60;   // Inferred role: rotation, identity by default; original member name unknown.
  mm::Vec3NA unknown70; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown7c; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown88; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknown94; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknowna0; // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknownac; // Inferred role: reset by the constructor; original member name unknown.
  f32 unknownb8;        // Inferred role: life base; original member name unknown.
  f32 unknownbc;        // Inferred role: life scale; original member name unknown.
  u16 unknownc0;        // Inferred role: life; original member name unknown.
  u8 unknownc2;         // Inferred role: reset by the constructor; original member name unknown.
  u8 unknownc3;         // Inferred role: wait; original member name unknown.
  f32 unknownc4;        // Inferred role: reset by the constructor; original member name unknown.
  f32 unknownc8;        // Inferred role: reset by the constructor; original member name unknown.
  mm::Vec3NA unknowncc; // Inferred role: scale multipliers, 1.0f by default; original member name unknown.
  f32 *unknownd8[11];   // Inferred role: current key of each keyframe channel, cleared by the constructor; original member name unknown.
  // Evidence: name from the accessor getExtParam in the assertion string "et->getExtParam().getEmParent()" of particleAlloc.
  ExtObj *m_extParam;
  int unknown138; // Inferred role: id; original member name unknown.
  u8 _13c[0x13e - 0x13c];
  u8 unknown13e;    // Inferred role: model particle; original member name unknown.
  u8 unknown13f;    // Inferred role: reset by initUtilObj; original member name unknown.
  u8 unknown140[4]; // Inferred role: copied from EmitterArg::unknown148; original member name unknown.
  u8 unknown144;    // Inferred role: light particle; original member name unknown.
  u8 unknown145;    // Inferred role: reset by initUtilObj; original member name unknown.
  u8 _146[0x148 - 0x146];
  u16 unknown148; // Inferred role: index in the compute particle buffer, passed to the shader by the draw functions; original member name unknown.
  u8 _14a[0x14c - 0x14a];
  f32 unknown14c; // Inferred role: offset added to the z component of unknown94 by the draw functions, reset by initUtilObj; original member name unknown.
};

static_assert(offsetof(ParticleObj, unknown10) == 0x10, "");
static_assert(offsetof(ParticleObj, unknown20) == 0x20, "");
static_assert(offsetof(ParticleObj, unknown30) == 0x30, "");
static_assert(offsetof(ParticleObj, unknown60) == 0x60, "");
static_assert(offsetof(ParticleObj, unknown70) == 0x70, "");
static_assert(offsetof(ParticleObj, unknown7c) == 0x7c, "");
static_assert(offsetof(ParticleObj, unknown88) == 0x88, "");
static_assert(offsetof(ParticleObj, unknown94) == 0x94, "");
static_assert(offsetof(ParticleObj, unknowna0) == 0xa0, "");
static_assert(offsetof(ParticleObj, unknownac) == 0xac, "");
static_assert(offsetof(ParticleObj, unknownb8) == 0xb8, "");
static_assert(offsetof(ParticleObj, unknownbc) == 0xbc, "");
static_assert(offsetof(ParticleObj, unknownc0) == 0xc0, "");
static_assert(offsetof(ParticleObj, unknownc3) == 0xc3, "");
static_assert(offsetof(ParticleObj, unknownc4) == 0xc4, "");
static_assert(offsetof(ParticleObj, unknowncc) == 0xcc, "");
static_assert(offsetof(ParticleObj, unknownd8) == 0xd8, "");
static_assert(offsetof(ParticleObj, m_extParam) == 0x130, "");
static_assert(offsetof(ParticleObj, unknown138) == 0x138, "");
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
