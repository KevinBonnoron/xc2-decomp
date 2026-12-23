#pragma once
#include <stddef.h>

#include "mm_math/mm_mat44.h"
#include "types.h"

namespace ml {

class DrMan;

// Inferred role: view matrix of one cube map face, shared by the three getViewMatrixForFiltering; original name unknown.
inline void unknown904(u32 face, mm::Mat44 &matrix) {
  switch (face) {
  case 0:
    matrix.rows[0][0] = 0.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = -1.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = -1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = -1.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 1:
    matrix.rows[0][0] = 0.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 1.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = -1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 1.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 2:
    matrix.rows[0][0] = 1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 0.0f;
    matrix.rows[1][2] = -1.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = 1.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 3:
    matrix.rows[0][0] = 1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 0.0f;
    matrix.rows[1][2] = 1.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = -1.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 4:
    matrix.rows[0][0] = 1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = -1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = -1.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 5:
    matrix.rows[0][0] = -1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = -1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = 1.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  }
}

class DrShdCubeCapFilter {
public:
  DrShdCubeCapFilter(DrMan *man);
  ~DrShdCubeCapFilter();
  static void getViewMatrixForFiltering(u32 face, mm::Mat44 &matrix);

  DrMan *m_drMan; // Inferred role: dr manager; original member name unknown.
};

static_assert(offsetof(DrShdCubeCapFilter, m_drMan) == 0x00, "");

} // namespace ml
