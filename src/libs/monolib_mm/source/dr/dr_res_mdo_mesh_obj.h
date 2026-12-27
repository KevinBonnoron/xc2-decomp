#pragma once
#include <stddef.h>

#include "types.h"

namespace grlib {
class CGLibTriUniformArray;
} // namespace grlib

namespace mm {
struct Mat44;
} // namespace mm

namespace ml {

class DrResMdoMeshParts {
public:
  static const u32 FLAG_UNKNOWN_0 = 0x1;        // Inferred role: the mdl info is drawn with the parts matrix; original name unknown.
  static const u32 FLAG_UNKNOWN_27 = 0x8000000; // Inferred role: mat add; original name unknown.

  DrResMdoMeshParts();
  ~DrResMdoMeshParts();
  DrResMdoMeshParts &operator=(const DrResMdoMeshParts &other);
  void setName(const char *name);
  void setBoneName(const char *name);
  void setMatAdd(mm::Mat44 *matrix, const mm::Mat44 *baseMat, const mm::Mat44 *ofsMat, int index);
  void setMatrix(const mm::Mat44 &matrix);
  void setRegisterMatrix(int index, bool isRegister);
  void setDefAlpha(f32 alpha);
  f32 getDefAlpha() const;
  void updateAlpha();
  void setResetAlpha(f32 alpha);

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: stores the volume fade effect index of the part. Its only user is DrResMdoMeshObj::setup (0x7100870760). Form tried without the helper, `parts[i].m_extVolumeFadeEffect = entry->unknown08 >>
  // 20 & 7;`: 130 instructions, 5 rows differ (clang loads the entry word before this->m_drResMdoMeshParts, where the game, 0x7100870830, loads the parts pointer first); a call on the element
  // evaluates the object first: 130=130.
  void setExtVolumeFadeEffect(u8 value) { m_extVolumeFadeEffect = value; }

  const char *m_name;
  const char *m_boneName;
  mm::Mat44 *unknown10;       // Inferred role: matrix; original member name unknown.
  const mm::Mat44 *unknown18; // Inferred role: base mat; original member name unknown.
  mm::Mat44 *m_extOfsMat;     // Inferred role: ofs mat; named after the game accessor ml::ScnObjAccResSubMesh::getExtOfsMat.
  u32 unknown28;              // Inferred role: flags; original member name unknown.
  f32 unknown2c[2];           // Inferred role: def alphas; original member name unknown.
  f32 unknown34;              // Inferred role: alpha; original member name unknown.
  s16 unknown38;              // Inferred role: mat index; original member name unknown.
  u8 m_extVolumeFadeEffect;   // Inferred role: volume fade effect; named after the game accessor ml::ScnObjAccResSubMesh::getExtVolumeFadeEffect.
  u8 _3b[0x40 - 0x3b];
};

static_assert(offsetof(DrResMdoMeshParts, m_boneName) == 0x08, "");
static_assert(offsetof(DrResMdoMeshParts, m_extOfsMat) == 0x20, "");
static_assert(offsetof(DrResMdoMeshParts, unknown28) == 0x28, "");
static_assert(offsetof(DrResMdoMeshParts, unknown34) == 0x34, "");
static_assert(offsetof(DrResMdoMeshParts, m_extVolumeFadeEffect) == 0x3a, "");
static_assert(sizeof(DrResMdoMeshParts) == 0x40, "");

class DrResMdoMeshObj {
public:
  // Inferred type: header of the model resource; original type name unknown.
  struct unknown001 {
    u8 _00[0x64];
    u32 unknown64; // Inferred role: offset of the mesh part table; original member name unknown.
    u32 unknown68; // Inferred role: mesh part count; original member name unknown.
    u32 unknown6c; // Inferred role: offset of the base matrices; original member name unknown.
    u32 unknown70; // Inferred role: matrix count; original member name unknown.
  };

  // Inferred type: entry of the mesh part table; original type name unknown.
  struct unknown002 {
    u32 unknown00; // Inferred role: offset of the name; original member name unknown.
    u32 unknown04; // Inferred role: offset of the bone name; original member name unknown.
    u32 unknown08; // Inferred role: flags; original member name unknown.
    u8 _0c[0x10 - 0x0c];
  };

  DrResMdoMeshObj();
  ~DrResMdoMeshObj();
  bool updateDisplayCheck(bool isDisp);
  void updateUniforom(grlib::CGLibTriUniformArray *uniforms, bool isOld);
  int setup(const u8 *resource, u8 *work);
  int getIdx(const char *name) const;
  static int calcWorkSize(const u8 *resource);
  static int create(u8 *work, const u8 *resource);
  static void release(DrResMdoMeshObj *&meshObj);
  DrResMdoMeshObj &operator=(const DrResMdoMeshObj &other);

  DrResMdoMeshParts *getParts(u32 index) const { return &m_drResMdoMeshParts[index]; }

  DrResMdoMeshParts *m_drResMdoMeshParts; // Inferred role: parts; original member name unknown.
  u32 unknown08;                          // Inferred role: parts max; original member name unknown.
};

static_assert(offsetof(DrResMdoMeshObj, unknown08) == 0x08, "");
static_assert(offsetof(DrResMdoMeshObj::unknown001, unknown64) == 0x64, "");
static_assert(offsetof(DrResMdoMeshObj::unknown001, unknown68) == 0x68, "");
static_assert(offsetof(DrResMdoMeshObj::unknown001, unknown6c) == 0x6c, "");
static_assert(sizeof(DrResMdoMeshObj::unknown002) == 0x10, "");
static_assert(offsetof(DrResMdoMeshObj::unknown001, unknown70) == 0x70, "");

} // namespace ml
