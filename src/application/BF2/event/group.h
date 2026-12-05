#pragma once
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace event {

class CharaObj;

class Group {
public:
  static constexpr u32 CHARA_UNKNOWN_128 = 128; // Inferred role: chara count; original name unknown.

  Group();
  virtual ~Group() {}
  bool empty() const { return unknown08.empty(); }
  void clear();
  void push(const CharaObj *chara);
  void pop(const CharaObj *chara);
  void update(bool isUpdateDir);
  void updatePos_Radius();
  void updateDir();
  // Inferred role: position of the group; original name unknown.
  mm::Vec3 unknown001() const { return unknown410; }
  // Inferred role: radius of the group; original name unknown.
  f32 unknown002() const { return unknown420; }
  // Inferred role: direction of the group; original name unknown.
  f32 unknown003() const { return unknown424; }

private:
  mm::mtl::FixedVector<const CharaObj *, CHARA_UNKNOWN_128> unknown08; // Inferred role: charas; original member name unknown.
  mm::Vec3 unknown410;                                                 // Inferred role: pos; original member name unknown.
  f32 unknown420;                                                      // Inferred role: radius; original member name unknown.
  f32 unknown424;                                                      // Inferred role: dir; original member name unknown.
};

static_assert(sizeof(Group) == 0x430, "");

} // namespace event
