#pragma once
#include <stddef.h>

#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/math/particle_keyframe_ip.h"
#include "ptlib/particle_intrusive_list.h"
#include "ptlib/particle_math.h"
#include "types.h"

namespace ml {
class DrGpuCheckBase;
} // namespace ml

namespace mm {
struct Mat33;
} // namespace mm

namespace ptlib {

struct CamParam;
struct DrDrawWorkInfoEF;
struct FxHeader;

namespace material {
class MaterialTexture;
} // namespace material

namespace renderer {
class RenderSet;
class StreamObj;
} // namespace renderer

namespace emitter {

class ParticleObj;

// Inferred role: animation parameters of the second and third uv layers of an emitter argument; original name unknown.
// Evidence: ParticleObj::move01_common_keyframe_uv23 walks two of them with a stride of 0x38 and reads the bytes 3, 4 and 6 of each.
struct unknown008 {
  u8 unknown00;    // Inferred role: index into ParticleObj::unknown140 selecting the texture of the layer; original member name unknown.
  u8 unknown01;    // Inferred role: clamp s of the texture of the layer; original member name unknown.
  u8 unknown02;    // Inferred role: clamp t of the texture of the layer; original member name unknown.
  u8 unknown03;    // Inferred role: accumulates the keyframe values instead of setting them; original member name unknown.
  u16 unknown04;   // Inferred role: uv keyframe offset; original member name unknown.
  u16 unknown06;   // Inferred role: scroll keyframe offset; original member name unknown.
  vec2f unknown08; // Inferred role: uv scale base; original member name unknown.
  vec2f unknown10; // Inferred role: uv scale random range; original member name unknown.
  vec2f unknown18; // Inferred role: scroll base; original member name unknown.
  vec2f unknown20; // Inferred role: scroll random range; original member name unknown.
  f32 unknown28;   // Inferred role: uv rotation base; original member name unknown.
  f32 unknown2c;   // Inferred role: uv rotation random range; original member name unknown.
  f32 unknown30;   // Inferred role: copied to the particle; original member name unknown.
  f32 unknown34;   // Inferred role: copied to the particle; original member name unknown.
};

static_assert(offsetof(unknown008, unknown00) == 0x00, "");
static_assert(offsetof(unknown008, unknown01) == 0x01, "");
static_assert(offsetof(unknown008, unknown02) == 0x02, "");
static_assert(offsetof(unknown008, unknown04) == 0x04, "");
static_assert(offsetof(unknown008, unknown08) == 0x08, "");
static_assert(offsetof(unknown008, unknown28) == 0x28, "");
static_assert(sizeof(unknown008) == 0x38, "");

// Inferred role: flags of an emitter argument, copied as one value; original name unknown. Evidence: EmitterObj::calc_follow (0x710091d8c8) loads the four bytes with one 32 bit load and
// extracts them, which the accessor EmitterArg::unknown005 returning the structure gives. Three separate members read one by one give three byte loads; bit fields give the word load but
// calc_follow_pos then differs.
struct unknown023 {
  u8 unknown00; // Inferred role: ignores the force fields; original member name unknown.
  u8 unknown01; // Inferred role: follows the fit direction of the parent particle; original member name unknown.
  u8 unknown02; // Inferred role: multiplies the scale of the model into the emitter scale (ldrb +0xa at 0x710091eac8); original member name unknown.
  u8 unknown03; // Inferred role: fourth byte of the word; original member name unknown.
};

static_assert(sizeof(unknown023) == 0x04, "");

struct EmitterArg {
  void get_kf(math::KeyFrameIP *ip, u16 offset, int num, f32 frame, s16 &loopFrame, math::EPkey *epkey, f32 **ppKey, f32 *pLoopTop);
  void get_keyframe_loop_position(u16 offset, int index, f32 **ppKey);
  // Inferred role: the four flags as one value; original name unknown.
  unknown023 unknown005() const { return unknown08; }
  // Inferred role: keyframe data, which follows the structure; original name unknown.
  f32 *unknown004() { return reinterpret_cast<f32 *>(this + 1); }
  // Inferred role: keyframe data at an offset of the keyframe block, null for the offset 0; original name unknown.
  f32 *unknown003(u16 offset) {
    // The base comes first: with it after the test, get_kf has 191 instructions against 128.
    f32 *keys = unknown004();
    if (offset == 0) {
      return nullptr;
    }
    return keys + offset;
  }

  u8 unknown00;  // Inferred role: emitter type; original member name unknown.
  u8 unknown01;  // Inferred role: material load state, emitter_set_free_arg changes 1 to 2; original member name unknown.
  u16 unknown02; // Inferred role: keyframe block offset of the model node name used by the axis mode 0x263 (ldrh +0x2 at 0x710091ef7c); original member name unknown.
  u16 unknown04; // Inferred role: the same for the second name (ldrh +0x4 at 0x710091ea5c); original member name unknown.
  u8 _006[0x008 - 0x006];
  unknown023 unknown08; // Inferred role: flags, see unknown023; original member name unknown.
  u8 _00c[0x010 - 0x00c];
  u16 unknown10; // Inferred role: axis mode passed to EmitterObj::calc_start2goal_axis (ldrh +0x10 at 0x710092a098); original member name unknown.
  u8 _012[0x014 - 0x012];
  mm::Vec3NA unknown14; // Inferred role: bound start point; original member name unknown.
  u8 _020[0x044 - 0x020];
  mm::Vec3NA unknown44; // Inferred role: bound end point; original member name unknown.
  u8 _050[0x070 - 0x050];
  f32 unknown70; // Inferred role: half size of the camera range box of the particle creation; original member name unknown.
  u16 unknown74; // Inferred role: keyframe offset of the creation ranges; original member name unknown.
  u8 unknown76;  // Inferred role: threshold of m_param.unknown94 below which EmitterObj::move01_type0 returns early (ldrb +0x76 at 0x7100922a1c); original member name unknown.
  u8 _077[0x078 - 0x077];
  u32 unknown78; // Inferred role: base and random range of the created count as two u16 (base in the low half); original member name unknown.
  u32 unknown7c; // Inferred role: base and random range of the creation interval as two u16 (base in the low half); original member name unknown.
  u8 _080[0x08c - 0x080];
  u16 unknown8c; // Inferred role: life base; original member name unknown.
  u16 unknown8e; // Inferred role: life; original member name unknown.
  u16 unknown90; // Inferred role: life random range; original member name unknown.
  u8 _092[0x094 - 0x092];
  u8 unknown94;    // Inferred role: draw parameter; original member name unknown.
  u8 unknown95[3]; // Inferred role: flip mode of the three flip flags of a particle, 1 sets the flag and 2 sets it at random; original member name unknown.
  u8 unknown98;    // Inferred role: scale mode. 1 keeps the three random components, 2 uses x for y, 3 uses y for z, 4 uses x for z and any other value gives 1; original member name unknown.
  u8 unknown99;    // Inferred role: selects the value of RenderSet::unknown0e; original member name unknown.
  u8 _09a[0x09c - 0x09a];
  f32 unknown9c; // Inferred role: bound extent; original member name unknown.
  f32 unknowna0; // Inferred role: bound extent; original member name unknown.
  // Inferred role: two size keyframe offsets. The low half is drawn once at creation and kept in ParticleParam::unknown78; the high half, used when
  // the low half is zero, is also evaluated again by ParticleObj::calcParSize; original member name unknown.
  u32 unknowna4;
  u16 unknowna8; // Inferred role: size keyframe offset of the particle channel; original member name unknown.
  u8 _0aa[0x0ac - 0x0aa];
  mm::Vec3NA unknownac;  // Inferred role: scale multiplier of the particle, multiplied by the keyframe random vector; original member name unknown.
  f32 unknownb8;         // Inferred role: scale random base, the x scale is drawn between 1 and this; original member name unknown.
  f32 unknownbc;         // Inferred role: scale random base, the y scale is drawn between 1 and this; original member name unknown.
  f32 unknownc0;         // Inferred role: scale random base, the z scale is drawn between 1 and this; original member name unknown.
  u8 unknownc4;          // Inferred role: fit mode flags, bit 3 set for the fitting modes; original member name unknown.
  u8 unknownc5;          // Inferred role: rotation mode, 0 for a set rotation, 1 to add it, 2 to add it with a random sign; original member name unknown.
  u16 unknownc6;         // Inferred role: rotation keyframe offset; original member name unknown.
  math::Vec3r unknownc8; // Inferred role: rotation of a particle with its random range; original member name unknown.
  u8 unknowne0;          // Inferred role: draw parameter; original member name unknown.
  u8 _0e1[0x0e2 - 0x0e1];
  u16 unknowne2;         // Inferred role: pivot keyframe offset; original member name unknown.
  math::Vec3r unknowne4; // Inferred role: pivot of a particle with its random range; original member name unknown.
  u8 unknownfc;          // Inferred role: blend mode; original member name unknown.
  u8 unknownfd;          // Inferred role: fadeout mode; original member name unknown.
  u8 unknownfe;          // Inferred role: fadeout value; original member name unknown.
  u8 _0ff;
  int unknown100; // Inferred role: draw type; original member name unknown.
  u8 unknown104;  // Inferred role: shader mode, selects draw parameters in RenderGrObj::draw_common_uparam; original member name unknown.
  u8 _105[0x106 - 0x105];
  u8 unknown106; // Inferred role: tail parameter copied by RenderGrObj::draw_type1_setup; original member name unknown.
  u8 _107[0x108 - 0x107];
  u8 unknown108; // Inferred role: draw flags; original member name unknown.
  u8 unknown109; // Inferred role: color mode, 0xff for a color block; original member name unknown.
  u8 _10a[0x10c - 0x10a];
  f32 unknown10c; // Inferred role: added to unknown118 for the offset of the axis mode 8 (ldr +0x10c at 0x710091ea30); original member name unknown.
  f32 unknown110; // Inferred role: near fade distance end of a light particle (ldr +0x110 at 0x7100935104); original member name unknown.
  f32 unknown114; // Inferred role: far fade distance start of a light particle (ldr +0x114 at 0x7100935108); original member name unknown.
  f32 unknown118; // Inferred role: the other term of that offset (ldr +0x118 at 0x710091ea34); original member name unknown.
  f32 unknown11c; // Inferred role: draw parameter, also the tail color of the tail mode 3; original member name unknown.
  f32 unknown120; // Inferred role: draw parameter; original member name unknown.
  f32 unknown124; // Inferred role: draw parameter; original member name unknown.
  f32 unknown128; // Inferred role: draw parameter; original member name unknown.
  f32 unknown12c; // Inferred role: draw parameter; original member name unknown.
  f32 unknown130; // Inferred role: draw parameter weighted by the resolution scale; original member name unknown.
  f32 unknown134; // Inferred role: draw parameter of the shader modes 4 and 5; original member name unknown.
  f32 unknown138; // Inferred role: draw parameter; original member name unknown.
  u8 _13c[0x144 - 0x13c];
  u8 unknown144; // Inferred role: non-zero when the emitter has texture keys (ldr +0x144 and `and #0xff` in ParticleManager::parse_efb_type0001, 0x71009354b8); original member name unknown.
  u8 _145;
  u16 unknown146;   // Inferred role: offset of the four texture keys (`lsr #16` of the same load); original member name unknown.
  u8 unknown148[4]; // Inferred role: bytes copied to each particle; original member name unknown.
  u8 unknown14c;    // Inferred role: index into ParticleObj::unknown140 selecting the third texture; original member name unknown.
  u8 unknown14d;    // Inferred role: clamp s of the third texture; original member name unknown.
  u8 unknown14e;    // Inferred role: clamp t of the third texture; original member name unknown.
  u8 unknown14f;    // Inferred role: clamp r of the third texture; original member name unknown.
  u8 unknown150; // Inferred role: non-zero selects the accumulating, speed-scaled form of the first uv keys in ParticleObj::move_common_keyframe_uv1_full (0x710092a990); original member name unknown.
  u8 _151;
  u16 unknown152;           // Inferred role: key offset for channel 4 (setup_keyframe_position, ldrh at 0x7100927db0); original member name unknown.
  math::Vec3r unknown154;   // Inferred role: first draw parameters of the draw types 4 and 28 with their random range; original member name unknown.
  math::Vec3r unknown16c;   // Inferred role: the same for the second three; original member name unknown.
  f32 unknown184;           // Inferred role: the same for the last one; original member name unknown.
  f32 unknown188;           // Inferred role: random range of unknown184; original member name unknown.
  unknown008 unknown18c[2]; // Inferred role: animation parameters of the second and third uv layers; original member name unknown.
  u8 unknown1fc;            // Inferred role: second color enabled; original member name unknown.
  u8 _1fd[0x200 - 0x1fd];
  f32 unknown200;         // Inferred role: color scale base; original member name unknown.
  f32 unknown204;         // Inferred role: color scale random range; original member name unknown.
  u32 unknown208;         // Inferred role: color key offsets, low half first and high half when it is zero; original member name unknown.
  u16 unknown20c;         // Inferred role: fallback color key offset when both halves of unknown208 are zero; original member name unknown.
  u16 unknown20e;         // Inferred role: scale key offset; original member name unknown.
  u16 unknown210;         // Inferred role: scale key offset, used when unknown20e is zero; original member name unknown.
  u16 unknown212;         // Inferred role: fallback scale key offset when unknown20e and unknown210 are zero; original member name unknown.
  math::Vec3r unknown214; // Inferred role: first color in HSV with the random end; original member name unknown.
  math::Vec3r unknown22c; // Inferred role: second color in HSV with the random end; original member name unknown.
  f32 unknown244;         // Inferred role: second color scale base; original member name unknown.
  f32 unknown248;         // Inferred role: second color scale random range; original member name unknown.
};

static_assert(offsetof(EmitterArg, unknown00) == 0x00, "");
static_assert(offsetof(EmitterArg, unknown02) == 0x02, "");
static_assert(offsetof(EmitterArg, unknown08) == 0x08, "");
static_assert(offsetof(EmitterArg, unknown04) == 0x04, "");
static_assert(offsetof(EmitterArg, unknown10) == 0x10, "");
static_assert(offsetof(EmitterArg, unknown14) == 0x14, "");
static_assert(offsetof(EmitterArg, unknown44) == 0x44, "");
static_assert(offsetof(EmitterArg, unknown01) == 0x01, "");
static_assert(offsetof(EmitterArg, unknown98) == 0x98, "");
static_assert(offsetof(EmitterArg, unknown99) == 0x99, "");
static_assert(offsetof(EmitterArg, unknownac) == 0xac, "");
static_assert(offsetof(EmitterArg, unknownb8) == 0xb8, "");
static_assert(offsetof(EmitterArg, unknownc4) == 0xc4, "");
static_assert(offsetof(EmitterArg, unknown144) == 0x144, "");
static_assert(offsetof(EmitterArg, unknown146) == 0x146, "");
static_assert(offsetof(EmitterArg, unknown18c) == 0x18c, "");
static_assert(offsetof(EmitterArg, unknown76) == 0x76, "");
static_assert(offsetof(EmitterArg, unknown8c) == 0x8c, "");
static_assert(offsetof(EmitterArg, unknown9c) == 0x9c, "");
static_assert(offsetof(EmitterArg, unknowna0) == 0xa0, "");
static_assert(offsetof(EmitterArg, unknowna4) == 0xa4, "");
static_assert(offsetof(EmitterArg, unknowna8) == 0xa8, "");
static_assert(offsetof(EmitterArg, unknownc6) == 0xc6, "");
static_assert(offsetof(EmitterArg, unknown95) == 0x95, "");
static_assert(offsetof(EmitterArg, unknownc8) == 0xc8, "");
static_assert(offsetof(EmitterArg, unknowne4) == 0xe4, "");
static_assert(offsetof(EmitterArg, unknown148) == 0x148, "");
static_assert(offsetof(EmitterArg, unknown14c) == 0x14c, "");
static_assert(offsetof(EmitterArg, unknown14d) == 0x14d, "");
static_assert(offsetof(EmitterArg, unknown14e) == 0x14e, "");
static_assert(offsetof(EmitterArg, unknown14f) == 0x14f, "");
static_assert(offsetof(EmitterArg, unknown154) == 0x154, "");
static_assert(offsetof(EmitterArg, unknown16c) == 0x16c, "");
static_assert(offsetof(EmitterArg, unknown184) == 0x184, "");
static_assert(offsetof(EmitterArg, unknown90) == 0x90, "");
static_assert(offsetof(EmitterArg, unknown94) == 0x94, "");
static_assert(offsetof(EmitterArg, unknowne0) == 0xe0, "");
static_assert(offsetof(EmitterArg, unknowne2) == 0xe2, "");
static_assert(offsetof(EmitterArg, unknownfc) == 0xfc, "");
static_assert(offsetof(EmitterArg, unknown106) == 0x106, "");
static_assert(offsetof(EmitterArg, unknown11c) == 0x11c, "");
static_assert(offsetof(EmitterArg, unknown10c) == 0x10c, "");
static_assert(offsetof(EmitterArg, unknown110) == 0x110, "");
static_assert(offsetof(EmitterArg, unknown114) == 0x114, "");
static_assert(offsetof(EmitterArg, unknown118) == 0x118, "");
static_assert(offsetof(EmitterArg, unknown120) == 0x120, "");
static_assert(offsetof(EmitterArg, unknown128) == 0x128, "");
static_assert(offsetof(EmitterArg, unknownfd) == 0xfd, "");
static_assert(offsetof(EmitterArg, unknownfe) == 0xfe, "");
static_assert(offsetof(EmitterArg, unknown100) == 0x100, "");
static_assert(offsetof(EmitterArg, unknown109) == 0x109, "");
static_assert(offsetof(EmitterArg, unknown104) == 0x104, "");
static_assert(offsetof(EmitterArg, unknown108) == 0x108, "");
static_assert(offsetof(EmitterArg, unknown124) == 0x124, "");
static_assert(offsetof(EmitterArg, unknown12c) == 0x12c, "");
static_assert(offsetof(EmitterArg, unknown138) == 0x138, "");
static_assert(offsetof(EmitterArg, unknown150) == 0x150, "");
static_assert(offsetof(EmitterArg, unknown152) == 0x152, "");
static_assert(sizeof(EmitterArg) == 0x24c, "");
static_assert(offsetof(EmitterArg, unknown1fc) == 0x1fc, "");
static_assert(offsetof(EmitterArg, unknown200) == 0x200, "");
static_assert(offsetof(EmitterArg, unknown208) == 0x208, "");
static_assert(offsetof(EmitterArg, unknown20c) == 0x20c, "");
static_assert(offsetof(EmitterArg, unknown20e) == 0x20e, "");
static_assert(offsetof(EmitterArg, unknown210) == 0x210, "");
static_assert(offsetof(EmitterArg, unknown212) == 0x212, "");
static_assert(offsetof(EmitterArg, unknown214) == 0x214, "");
static_assert(offsetof(EmitterArg, unknown22c) == 0x22c, "");
static_assert(offsetof(EmitterArg, unknown244) == 0x244, "");
static_assert(offsetof(EmitterArg, unknown70) == 0x70, "");
static_assert(offsetof(EmitterArg, unknown74) == 0x74, "");
static_assert(offsetof(EmitterArg, unknown78) == 0x78, "");
static_assert(offsetof(EmitterArg, unknown7c) == 0x7c, "");

// Inferred role: shared data of an emitter; original name unknown.
struct unknown002 {
  unknown002() {
    unknown10 = mm::Mat44::identity;
    unknown50 = mm::Quat::identity;
    unknown60 = mm::Vec3::zero;
    unknown70[0] = '\0';
    unknown00 = nullptr;
    unknown88 = 1.0f;
    unknown8c = 0;
  }

  const void *unknown00; // Inferred role: owner; original member name unknown.
  u8 _08[0x10 - 0x08];
  mm::Mat44 unknown10;  // Inferred role: transform of the emitter; original member name unknown.
  mm::Quat unknown50;   // Inferred role: rotation of unknown10, written by EmitterObj::move_common_cas_update (stores at 0x50..0x5c); original member name unknown.
  mm::Vec3 unknown60;   // Inferred role: position, cleared by the constructor; original member name unknown.
  char unknown70[0x10]; // Inferred role: name; original member name unknown.
  u8 _80[0x88 - 0x80];
  f32 unknown88; // Inferred role: scale; original member name unknown.
  u8 unknown8c;  // Inferred role: cleared by the constructor; original member name unknown.
  u8 _8d[0x90 - 0x8d];
};

static_assert(offsetof(unknown002, unknown10) == 0x10, "");
static_assert(offsetof(unknown002, unknown50) == 0x50, "");
static_assert(offsetof(unknown002, unknown60) == 0x60, "");
static_assert(offsetof(unknown002, unknown8c) == 0x8c, "");
static_assert(offsetof(unknown002, unknown70) == 0x70, "");
static_assert(offsetof(unknown002, unknown88) == 0x88, "");
static_assert(sizeof(unknown002) == 0x90, "");

// Inferred role: the model an emitter is attached to, reached through unknown002::unknown00; original name unknown.
// Evidence: EmitterObj::calc_start2goal_axis calls the virtual functions at vtable +0x30 (0x710091ead8) and +0x40 (0x710091eaa0).
class unknown021 {
public:
  virtual void unknown001() const = 0;
  virtual void unknown002() const = 0;
  virtual void unknown003() const = 0;
  virtual void unknown004() const = 0;
  virtual void unknown005() const = 0;
  virtual void unknown006() const = 0;
  virtual f32 unknown007() const = 0; // Inferred role: scale of the model; original name unknown.
  virtual void unknown008() const = 0;
  virtual void unknown009(mm::Mat44 &matrix, const char *name) const = 0; // Inferred role: transform of the node with that name; original name unknown.
};

// Inferred role: gravity parameters of an emitter; original name unknown.
struct unknown004 {
  u16 unknown00; // Inferred role: first frame; original member name unknown.
  u16 unknown02; // Inferred role: last frame, 0 for no limit; original member name unknown.
  u16 unknown04; // Inferred role: frame source; original member name unknown.
  u8 _06[0x08 - 0x06];
  f32 unknown08; // Inferred role: direction x; original member name unknown.
  f32 unknown0c; // Inferred role: direction y; original member name unknown.
  f32 unknown10; // Inferred role: direction z; original member name unknown.
  f32 unknown14; // Inferred role: force rate base; original member name unknown.
  f32 unknown18; // Inferred role: force rate random range; original member name unknown.
};

static_assert(offsetof(unknown004, unknown04) == 0x04, "");
static_assert(offsetof(unknown004, unknown10) == 0x10, "");
static_assert(offsetof(unknown004, unknown18) == 0x18, "");

// Inferred role: wind parameters of an emitter; original name unknown.
struct unknown012 {
  u16 unknown00;        // Inferred role: first frame; original member name unknown.
  u16 unknown02;        // Inferred role: last frame, 0 for no limit; original member name unknown.
  u16 unknown04;        // Inferred role: frame source; original member name unknown.
  u16 unknown06;        // Inferred role: direction mode, 0, 8, 10 and 11 keep the direction as is; original member name unknown.
  u16 unknown08;        // Inferred role: fade in frames; original member name unknown.
  u16 unknown0a;        // Inferred role: fade out frames; original member name unknown.
  mm::Vec3NA unknown0c; // Inferred role: direction; original member name unknown.
  f32 unknown18;        // Inferred role: strength; original member name unknown.
};

static_assert(offsetof(unknown012, unknown06) == 0x06, "");
static_assert(offsetof(unknown012, unknown0a) == 0x0a, "");
static_assert(offsetof(unknown012, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown012, unknown18) == 0x18, "");

// Inferred role: noise parameters of an emitter; original name unknown.
struct unknown013 {
  u16 unknown00; // Inferred role: first frame; original member name unknown.
  u16 unknown02; // Inferred role: last frame, 0 for no limit; original member name unknown.
  u16 unknown04; // Inferred role: frame source; original member name unknown.
  u16 unknown06; // Inferred role: octaves; original member name unknown.
  u16 unknown08; // Inferred role: fade in frames; original member name unknown.
  u16 unknown0a; // Inferred role: fade out frames; original member name unknown.
  f32 unknown0c; // Inferred role: frequency; original member name unknown.
  f32 unknown10; // Inferred role: amplitude; original member name unknown.
};

static_assert(offsetof(unknown013, unknown06) == 0x06, "");
static_assert(offsetof(unknown013, unknown10) == 0x10, "");

// Inferred role: newton force parameters of an emitter; original name unknown.
struct unknown005 {
  u16 unknown00; // Inferred role: first frame; original member name unknown.
  u16 unknown02; // Inferred role: last frame, 0 for no limit; original member name unknown.
  u16 unknown04; // Inferred role: frame source; original member name unknown.
  u8 _06[0x14 - 0x06];
  f32 unknown14; // Inferred role: minimum distance; original member name unknown.
  f32 unknown18; // Inferred role: strength; original member name unknown.
  f32 unknown1c; // Inferred role: distance exponent; original member name unknown.
};

static_assert(offsetof(unknown005, unknown04) == 0x04, "");
static_assert(offsetof(unknown005, unknown14) == 0x14, "");
static_assert(offsetof(unknown005, unknown1c) == 0x1c, "");

// Inferred role: speed parameters of an emitter; original name unknown.
struct unknown006 {
  f32 unknown00; // Inferred role: speed base; original member name unknown.
  f32 unknown04; // Inferred role: speed random range; original member name unknown.
  u16 unknown08; // Inferred role: speed keyframe offset that also sets the keyframe factor; original member name unknown.
  u16 unknown0a; // Inferred role: speed keyframe offset used when the one at 0x08 is 0; original member name unknown.
  u16 unknown0c; // Inferred role: speed keyframe offset; original member name unknown.
};

static_assert(offsetof(unknown006, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown006, unknown08) == 0x08, "");

// Inferred role: move function of an emitter, selected by EmitterObj::move_func; original name unknown.
// Evidence: the assertion string "m_move_type < MOVE_TYPE_MAX" in EmitterObj::move_func.
enum unknown010 {
  MOVE_TYPE_UNKNOWN_0,
  MOVE_TYPE_UNKNOWN_1, // Inferred role: move01_type0.
  MOVE_TYPE_UNKNOWN_2, // Inferred role: move01_type1.
  MOVE_TYPE_UNKNOWN_3, // Inferred role: move01_type9.
  MOVE_TYPE_UNKNOWN_4, // Inferred role: move01_type_model.
  MOVE_TYPE_UNKNOWN_5, // Inferred role: move01_type5.
  MOVE_TYPE_UNKNOWN_6, // Inferred role: move01_type12.
  MOVE_TYPE_MAX,
};

class EmitterObj : public IntrusiveListNode {
public:
  EmitterObj() : m_pGpuCheck(nullptr) {}
  bool isRenderCheck() const;
  void releaseParticleAll();
  void remove_particle_free_tbl(ParticleObj *particle);
  void emitter_set_param_sub(EmitterParam *param);
  void emitter_set_param_sub_pos_only(EmitterParam *param);
  static ParticleObj *move_type1_sort(ParticleObj **table, EmitterObj *emitter);
  static bool tryInverseMat33(const mm::Mat33 &matrix, mm::Mat33 &result);
  void emitter_set_param_sub_pos_only2(EmitterParam *param);
  void emitter_alloc01_set_move(FxHeader *header, EmitterArg *arg);
  void emitter_create_local_check(int &count, f32 frame, int param);
  int getParentParticleState() const;
  static f32 check_ground(const mm::Vec3 &pos, f32 depth, f32 *rotate);
  static void check_ground_col(EmitterObj *emitter, const mm::Vec3 &pos, int index);
  static void calc_scale(mm::Vec3 *result, math::Vec3r *range, f32 scale, u32 &seed);
  static void calc_scale_col(mm::Vec3 *result, math::Vec3r *range, f32 scale, u32 &seed);
  static void calc_start2goal01(EmitterObj *emitter, mm::Vec3 *start, mm::Vec3 *goal);
  static void calc_par2(mm::Vec3 &result, const ParticleObj *particle, EmitterArg *arg, CamParam *camParam);
  static void calc_follow_pos(mm::Vec3 &result, const EmitterObj *, const ParticleObj *particle, int type, CamParam *camParam);
  static void calc_follow(mm::Mat44 *outMtx, EmitterObj *emitter, int unknown);
  static void calc_range3_full(mm::Vec3NA *result, const math::Vec3r *range, int mode, f32 scale, u32 &seed);
  f32 getEmitterScale();
  EmitterObj *emitter_free();
  void emitter_dead(u8 value);
  f32 calc_fade();
  f32 getCateSpd();
  void *lockStream(const DrDrawWorkInfoEF *info);
  void unlockStream(const DrDrawWorkInfoEF *info, u32 count);
  void renderStreamNum(renderer::RenderSet &renderSet, const DrDrawWorkInfoEF *info);
  void releaseStream();
  bool localUpdateParticleObj(ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count);
  bool localUpdateParticleObjLgt(ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count);
  bool localUpdateParticleObjMdl(ParticleObj *&particle, IntrusiveList<ParticleObj>::iterator &it, f32 speed, int isMove, int &count);
  static void calc_start2goal_axis(mm::Mat44 &outMtx, f32 &scale, EmitterObj *emitter, u16 mode, u32 unknown, bool isSecond);
  void move_common_cas_update(EmitterArg *arg);
  void move01_common_posVec_emitter();
  void move_field_begin(EmitterArg *arg, mm::Vec3 &start, mm::Vec3 &end);
  void update(f32 speed); // Game symbol EmitterObj::update (0x7100921bcc), called once per active emitter by EmitterManager::emitter_update.
  void update_col(f32 speed, int isMove);
  int move_func(f32 speed, int isMove);
  int move01_type0(f32 speed, int isMove);
  int move01_type1(f32 speed, int isMove);
  int move01_type9(f32 speed, int isMove);
  int move01_type_model(f32 speed, int isMove);
  int move01_type5(f32 speed, int isMove);
  int move01_type12(f32 speed, int isMove);

  u8 unknown10; // Inferred role: cleared when a dead emitter is queued for release; original member name unknown.
  u8 _011[0x040 - 0x011];
  IntrusiveList<ParticleObj> unknown40; // Inferred role: particles; original member name unknown.
  FxHeader *unknown58;                  // Inferred role: effect header; original member name unknown.
  renderer::StreamObj *unknown60;       // Inferred role: render stream; original member name unknown.
  u8 _068[0x070 - 0x068];
  mm::Vec3NA unknown70;   // Inferred role: position of the followed parent particle, saved by calc_follow; original member name unknown.
  ParticleObj *unknown80; // Inferred role: parent particle; original member name unknown.
  int unknown88;          // Inferred role: parent particle id; original member name unknown.
  u8 _08c[0x090 - 0x08c];
  void *m_pGrp;                            // Evidence: name from the assertion string "em->m_pGrp" in EmitterManager::emitter_create_local_common_rot_pivot_tex_uv1_field.
  EmitterArg *unknown98;                   // Inferred role: p arg; original member name unknown.
  material::MaterialTexture *unknowna0[3]; // Inferred role: textures picked by the particles, the first also passed as the model of the model particles; original member name unknown.
  material::MaterialTexture *unknownb8;    // Inferred role: fourth texture; original member name unknown.
  unknown002 *unknownc0;                   // Inferred role: shared data; original member name unknown.
  EmitterObj *unknownc8;                   // Inferred role: p next; original member name unknown.
  unknown010 m_move_type;                  // Evidence: name from the assertion string "m_move_type < MOVE_TYPE_MAX" in move_func.
  u32 unknownd4;                           // Inferred role: move flag; original member name unknown.
  u8 _0d8[0x0e0 - 0x0d8];
  EmitterParam m_param; // Evidence: name from the assertion string "math::isFinite(m_param.speed)" in update.
  u8 unknown180;        // Inferred role: fadeout state; original member name unknown.
  u8 unknown181;        // Inferred role: fadeout count; original member name unknown.
  u8 unknown182;        // Inferred role: fadeout frame; original member name unknown.
  u8 _183[0x184 - 0x183];
  f32 unknown184; // Inferred role: time left before the next particle creation; original member name unknown.
  int unknown188; // Inferred role: dead value, signed in the comparisons of emitter_create_local_check; original member name unknown.
  f32 unknown18c; // Inferred role: frame; original member name unknown.
  f32 unknown190; // Inferred role: size x of the field box; original member name unknown.
  f32 unknown194; // Inferred role: size y of the field box; original member name unknown.
  f32 unknown198; // Inferred role: size z of the field box; original member name unknown.
  f32 unknown19c; // Inferred role: height offset added to the camera height for the ground samples; original member name unknown.
  // Inferred role: scale of the camera row for the start height in mode 2, inverse field size along x in mode 3 (ldr +0x1a0 at 0x7100929f88); original member name unknown.
  f32 unknown1a0;
  f32 unknown1a4; // Inferred role: inverse field size along z in mode 3 (ldr +0x1a4 at 0x7100929f98); original member name unknown.
  f32 unknown1a8; // Inferred role: ground value of the first corner of the field box, interpolated by move_field_clip in mode 3; the particle creation adds it to the first rotation; original member
                  // name unknown.
  f32 unknown1ac; // Inferred role: ground value of the second corner of the field box; the particle creation adds it to the second rotation; original member name unknown.
  f32 unknown1b0; // Inferred role: ground value of the third corner of the field box; original member name unknown.
  f32 unknown1b4; // Inferred role: ground value of the fourth corner of the field box; original member name unknown.
  u8 _1b8[0x1c0 - 0x1b8];
  unknown006 *unknown1c0; // Inferred role: speed; original member name unknown.
  unknown004 *unknown1c8; // Inferred role: gravity; original member name unknown.
  unknown005 *unknown1d0; // Inferred role: newton; original member name unknown.
  u8 _1d8[0x1e0 - 0x1d8];
  mm::Vec3 unknown1e0;    // Inferred role: newton center; original member name unknown.
  unknown012 *unknown1f0; // Inferred role: wind; original member name unknown.
  unknown013 *unknown1f8; // Inferred role: noise; original member name unknown.
  u8 _200[0x220 - 0x200];
  math::EPkey unknown220[4]; // Inferred role: random keys of the emitter keyframe channels; original member name unknown.
  s16 unknown250[7];         // Inferred role: loop frame of the emitter keyframe channels; original member name unknown.
  u8 _25e[0x260 - 0x25e];
  u8 unknown260;       // Inferred role: priority; original member name unknown.
  u8 unknown261_0 : 4; // Inferred role: particle insert order, 1 appends at the back; original member name unknown.
  u8 unknown261_4 : 4; // Inferred role: child emitter that waits for its parent particle; original member name unknown.
  u8 _262[0x264 - 0x262];
  u32 unknown264;       // Inferred role: handle; original member name unknown.
  u32 unknown268;       // Inferred role: random seed; original member name unknown.
  u16 unknown26c_0 : 1; // Inferred role: updated even when its speed is zero; original member name unknown.
  u16 _26c_1 : 1;
  u16 unknown26c_2 : 1; // Inferred role: passed as the option of a child emitter; original member name unknown.
  u16 _26c_3 : 1;
  u16 unknown26c_4 : 1; // Inferred role: dead; original member name unknown.
  u16 _26c_5 : 11;
  u8 unknown26e;    // Inferred role: draw kind selected by RenderManager::setEmitterDraw; original member name unknown.
  u8 unknown26f;    // Inferred role: draw mode selected by RenderManager::setEmitterDraw; original member name unknown.
  u8 unknown270[4]; // Inferred role: field state, mode at byte 0 and one-based color index at byte 2; original member name unknown.
  u8 unknown274;    // Inferred role: prio idx; original member name unknown.
  u8 _275[0x276 - 0x275];
  u16 unknown276; // Inferred role: index in the emitter pool, written by init_sub; original member name unknown.
  u16 unknown278; // Inferred role: set to 1 when the fadeout kills the emitter's particles; original member name unknown.
  u16 unknown27a; // Inferred role: compute particle offset; original member name unknown.
  u16 unknown27c; // Inferred role: compute particle count; original member name unknown.
  u16 unknown27e; // Inferred role: compute block offset; original member name unknown.
  f32 unknown280; // Inferred role: keyframe start time span, used when above 1.0; original member name unknown.
  u8 _284[0x2a8 - 0x284];
  f32 *unknown2a8; // Inferred role: keyframe loop pointer of the creation ranges, passed to EmitterArg::get_kf; original member name unknown.
  u8 _2b0[0x2b8 - 0x2b0];
  f32 *unknown2b8[11]; // Inferred role: loop start key of each keyframe channel; original member name unknown.
  // Evidence: name from the assertion string "m_pGpuCheck == nullptr" in emitter_alloc01; vtable +0x10 (release) and +0x18 (isRender) called in emitter_free_core and isRenderCheck.
  ml::DrGpuCheckBase *m_pGpuCheck;
  f32 unknown318; // Inferred role: gpu check radius; original member name unknown.
  f32 unknown31c; // Inferred role: gpu check bounding size; original member name unknown.
};

static_assert(offsetof(EmitterObj, unknown10) == 0x10, "");
static_assert(offsetof(EmitterObj, unknown40) == 0x40, "");
static_assert(offsetof(EmitterObj, unknown58) == 0x58, "");
static_assert(offsetof(EmitterObj, unknown60) == 0x60, "");
static_assert(offsetof(EmitterObj, unknown70) == 0x70, "");
static_assert(offsetof(EmitterObj, unknown80) == 0x80, "");
static_assert(offsetof(EmitterObj, unknown88) == 0x88, "");
static_assert(offsetof(EmitterObj, m_pGrp) == 0x90, "");
static_assert(offsetof(EmitterObj, unknown98) == 0x98, "");
static_assert(offsetof(EmitterObj, unknownc0) == 0xc0, "");
static_assert(offsetof(EmitterObj, unknownc8) == 0xc8, "");
static_assert(offsetof(EmitterObj, m_move_type) == 0xd0, "");
static_assert(offsetof(EmitterObj, unknownd4) == 0xd4, "");
static_assert(offsetof(EmitterObj, m_param) == 0xe0, "");
static_assert(offsetof(EmitterObj, unknowna0) == 0xa0, "");
static_assert(offsetof(EmitterObj, unknownb8) == 0xb8, "");
static_assert(offsetof(EmitterObj, unknown190) == 0x190, "");
static_assert(offsetof(EmitterObj, unknown1a8) == 0x1a8, "");
static_assert(offsetof(EmitterObj, unknown19c) == 0x19c, "");
static_assert(offsetof(EmitterObj, unknown1a4) == 0x1a4, "");
static_assert(offsetof(EmitterObj, unknown1b4) == 0x1b4, "");
static_assert(offsetof(EmitterObj, unknown1c0) == 0x1c0, "");
static_assert(offsetof(EmitterObj, unknown2a8) == 0x2a8, "");
static_assert(offsetof(EmitterObj, unknown2b8) == 0x2b8, "");
static_assert(offsetof(EmitterObj, unknown180) == 0x180, "");
static_assert(offsetof(EmitterObj, unknown188) == 0x188, "");
static_assert(offsetof(EmitterObj, unknown18c) == 0x18c, "");
static_assert(offsetof(EmitterObj, unknown1c8) == 0x1c8, "");
static_assert(offsetof(EmitterObj, unknown1d0) == 0x1d0, "");
static_assert(offsetof(EmitterObj, unknown1e0) == 0x1e0, "");
static_assert(offsetof(EmitterObj, unknown1f0) == 0x1f0, "");
static_assert(offsetof(EmitterObj, unknown1f8) == 0x1f8, "");
static_assert(offsetof(EmitterObj, unknown184) == 0x184, "");
static_assert(offsetof(EmitterObj, unknown220) == 0x220, "");
static_assert(offsetof(EmitterObj, unknown250) == 0x250, "");
static_assert(offsetof(EmitterObj, unknown260) == 0x260, "");
static_assert(offsetof(EmitterObj, unknown264) == 0x264, "");
static_assert(offsetof(EmitterObj, unknown268) == 0x268, "");
static_assert(offsetof(EmitterObj, unknown26e) == 0x26e, "");
static_assert(offsetof(EmitterObj, unknown26f) == 0x26f, "");
static_assert(offsetof(EmitterObj, unknown270) == 0x270, "");
static_assert(offsetof(EmitterObj, unknown270[2]) == 0x272, "");
static_assert(offsetof(EmitterObj, unknown274) == 0x274, "");
static_assert(offsetof(EmitterObj, unknown276) == 0x276, "");
static_assert(offsetof(EmitterObj, unknown278) == 0x278, "");
static_assert(offsetof(EmitterObj, unknown27a) == 0x27a, "");
static_assert(offsetof(EmitterObj, unknown27c) == 0x27c, "");
static_assert(offsetof(EmitterObj, unknown27e) == 0x27e, "");
static_assert(offsetof(EmitterObj, unknown280) == 0x280, "");
static_assert(offsetof(EmitterObj, m_pGpuCheck) == 0x310, "");
static_assert(offsetof(EmitterObj, unknown318) == 0x318, "");
static_assert(offsetof(EmitterObj, unknown31c) == 0x31c, "");
static_assert(sizeof(EmitterObj) == 0x320, "");

} // namespace emitter
} // namespace ptlib
