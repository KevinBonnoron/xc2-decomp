#pragma once
#include <stddef.h>

#include "mm_math/mm_mat44.h"
#include "types.h"

namespace ml {

class DrMan;
class DrPixlRenderCubeMapMipMap;

// Inferred role: rotation that turns a screen quad to one cube map face, shared by the two IBL passes that render a cube map; original name unknown.
static inline void unknown906(int face, mm::Mat44 &matrix) {
  switch (face) {
  case 0:
    matrix.setRotY(1.5707964f);
    break;
  case 1:
    matrix.setRotY(-1.5707964f);
    break;
  case 2:
    matrix.unknown016(-1.5707964f);
    break;
  case 3:
    matrix.unknown016(1.5707964f);
    break;
  case 4:
    matrix.setRotY(0.0f);
    break;
  case 5:
    matrix.setRotY(3.1415927f);
    break;
  }
}

// Inferred role: view matrix of one cube map face, shared by the three getViewMatrixForFiltering; original name unknown.
inline void unknown904(u32 face, mm::Mat44 &matrix) {
  switch (face) {
  case 0:
    matrix = mm::Mat44(0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    break;
  case 1:
    matrix = mm::Mat44(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    break;
  case 2:
    matrix = mm::Mat44(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    break;
  case 3:
    matrix = mm::Mat44(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    break;
  case 4:
    matrix = mm::Mat44(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    break;
  case 5:
    matrix = mm::Mat44(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    break;
  }
}

class DrShdCubeCapFilter {
public:
  DrShdCubeCapFilter(DrMan *man);
  ~DrShdCubeCapFilter();
  static void getViewMatrixForFiltering(u32 face, mm::Mat44 &matrix);
  void applyBoxFiltering(DrPixlRenderCubeMapMipMap *source, DrPixlRenderCubeMapMipMap *dest);

  DrMan *m_drMan; // Inferred role: dr manager; original member name unknown.
};

static_assert(offsetof(DrShdCubeCapFilter, m_drMan) == 0x00, "");

} // namespace ml
