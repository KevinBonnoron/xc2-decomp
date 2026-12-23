#include "dr/dr_shd_cube_cap_filter.h"

namespace ml {

DrShdCubeCapFilter::DrShdCubeCapFilter(DrMan *man) : m_drMan(man) {}

DrShdCubeCapFilter::~DrShdCubeCapFilter() {}

void DrShdCubeCapFilter::getViewMatrixForFiltering(u32 face, mm::Mat44 &matrix) { unknown904(face, matrix); }

} // namespace ml
