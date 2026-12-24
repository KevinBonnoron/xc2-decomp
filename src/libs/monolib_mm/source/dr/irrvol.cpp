#include "dr/irrvol.h"

#include <algorithm>
#include <math.h>
#include <stddef.h>
#include <string.h>

#include "bin/bin_binary_resolver.h"
#include "dr/dr_irr_vol_allocator.h"
#include "dr/dr_irr_vol_cascade.h"
#include "dr/dr_irr_vol_res_man.h"
#include "dr/dr_irr_vol_sector.h"
#include "dr/dr_man.h"
#include "grlib/cglib_acc_util_texture.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/cache_draw.h"
#include "ml/dev_file_th.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/list.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {
class FileHandleTh;

namespace irrvol {

void convertSHMatrix(mm::Mat44 &matrix, const f32 *coefficients) {
  matrix.rows[0][0] = coefficients[8] * 0.429043f;
  matrix.rows[0][1] = coefficients[4] * 0.429043f;
  matrix.rows[0][2] = coefficients[7] * 0.429043f;
  matrix.rows[0][3] = coefficients[3] * 0.511664f;
  matrix.rows[1][0] = coefficients[4] * 0.429043f;
  matrix.rows[1][1] = coefficients[8] * -0.429043f;
  matrix.rows[1][2] = coefficients[5] * 0.429043f;
  matrix.rows[1][3] = coefficients[1] * 0.511664f;
  matrix.rows[2][0] = coefficients[7] * 0.429043f;
  matrix.rows[2][1] = coefficients[5] * 0.429043f;
  matrix.rows[2][2] = coefficients[6] * 0.743125f;
  matrix.rows[2][3] = coefficients[2] * 0.511664f;
  matrix.rows[3][0] = coefficients[3] * 0.511664f;
  matrix.rows[3][1] = coefficients[1] * 0.511664f;
  matrix.rows[3][2] = coefficients[2] * 0.511664f;
  matrix.rows[3][3] = coefficients[0] * 0.886227f + coefficients[6] * -0.247708f;
}

f32 calcIrradiance(const mm::Mat44 &matrix, const mm::Vec4 &normal) {
  mm::Vec4 result;
  result.x = normal.x * matrix.rows[0][0] + normal.y * matrix.rows[1][0] + normal.z * matrix.rows[2][0] + normal.w * matrix.rows[3][0];
  result.y = normal.x * matrix.rows[0][1] + normal.y * matrix.rows[1][1] + normal.z * matrix.rows[2][1] + normal.w * matrix.rows[3][1];
  result.z = normal.x * matrix.rows[0][2] + normal.y * matrix.rows[1][2] + normal.z * matrix.rows[2][2] + normal.w * matrix.rows[3][2];
  result.w = normal.x * matrix.rows[0][3] + normal.y * matrix.rows[1][3] + normal.z * matrix.rows[2][3] + normal.w * matrix.rows[3][3];
  return normal.x * result.x + normal.y * result.y + normal.z * result.z + normal.w * result.w;
}

void lerpSH(const f32 *from, const f32 *to, f32 ratio, f32 *result) {
  f32 inverse = 1.0f - ratio;
  for (int i = 0; i < 9; i++) {
    result[i] = inverse * from[i] + to[i] * ratio;
  }
}

float frac(float value) { return value - static_cast<int>(value); }

MemHandlebaseAllocator::MemHandlebaseAllocator() {}

MemHandlebaseAllocator::MemHandlebaseAllocator(mtl::ALLOC_HANDLE handle) : m_memHandle(handle) {}

void MemHandlebaseAllocator::setMemHandle(mtl::ALLOC_HANDLE handle) { m_memHandle = handle; }

mtl::ALLOC_HANDLE MemHandlebaseAllocator::getMemHandle() const { return m_memHandle; }

void *MemHandlebaseAllocator::allocate(size_t size, size_t alignment) { return mtl::MemManager::allocate(m_memHandle, size, alignment, false, "no name", 0); }

void MemHandlebaseAllocator::deallocate(void *pointer) {
  if (pointer != nullptr) {
    mtl::MemManager::deallocate(pointer, 0, false);
  }
}

DrIrrVolSector::DrIrrVolSector(const SSectorInfo *sectorInfo, const SCascadeInfo *cascadeInfo) : m_sSectorInfo(sectorInfo), unknown08(cascadeInfo->unknown20) {}

DrIrrVolSector::~DrIrrVolSector() {}

const SLightProbe *DrIrrVolSector::getProbe(int index) const { return m_sSectorInfo->m_sLightProbe + index; }

bool DrIrrVolSector::searchNearestProbe(const mm::Vec3 &position, int &index) const {
  u32 layer = static_cast<u32>((position.y - m_sSectorInfo->unknown00.min.y) / m_sSectorInfo->unknown20);
  f32 height = m_sSectorInfo->unknown20;
  u32 last = static_cast<u32>((m_sSectorInfo->unknown00.max.y - m_sSectorInfo->unknown00.min.y) / height + 0.5f) - 1;
  if (layer > last) {
    layer = last;
  }
  const unknown901 &grid = m_sSectorInfo->unknown28[layer];
  int count = grid.unknown00;
  mm::Vec3 origin = m_sSectorInfo->unknown00.min;
  origin.y += height * layer;
  mm::Vec3 relative;
  relative = -origin;
  relative += position;
  f32 step = height / grid.unknown00;
  int x = mm::clamp(static_cast<int>(relative.x / step), 0, count - 1);
  int y = mm::clamp<int>(static_cast<u32>(relative.y / step), 0, count - 1);
  int z = mm::clamp(static_cast<int>(relative.z / step), 0, count - 1);
  int cell = grid.unknown04 + z + (y + x * count) * count;
  index = m_sSectorInfo->unknown30[cell] + grid.unknown08;
  return true;
}

// The game copies the entry to a stack temp (two 64 bit loads, 15 instructions) and calls setFloat with a real call; the position, terms and direction arguments
// are unused. The array local filled by a loop (the form of updateIrrVolByGlobalProbe below) keeps that temp: a mm::Col4 copy is promoted to registers (5 instructions,
// tail call to setFloat).
void DrIrrVolSector::updateIrrVolByProbe(u32 x, u32 y, u32 z, u32 index, const SLightProbe &probe, const mm::Vec3 &position, const SHTerms &terms, const mm::Vec3 &direction,
                                         grlib::CGLibAcc3DTexture &texture) {
  f32 color[4];
  for (int i = 0; i < 4; i++) {
    color[i] = probe.unknown10[index][i];
  }
  texture.setFloat(color[0], color[1], color[2], color[3], x, y, z);
}

DrIrrVolCascade::DrIrrVolCascade(const SGlobalInfo *globalInfo, u32 index, const char *name)
    : m_sGlobalInfo(globalInfo), m_sCascadeInfo(&globalInfo->m_sCascadeInfo[index]), unknown10(index), m_drIrrVolResMan(nullptr), unknown5e0(0), unknown890(nullptr) {
  mm::Vec3 size = m_sCascadeInfo->unknown00.max - m_sCascadeInfo->unknown00.min;
  unknown548 = static_cast<u32>(size.x / m_sCascadeInfo->unknown24 + 0.5f);
  unknown54c = static_cast<u32>(size.z / m_sCascadeInfo->unknown24 + 0.5f);
  memset(unknown20, 0, sizeof(unknown20));
  memset(unknown2a8, 0, sizeof(unknown2a8));
  m_drIrrVolResMan = new (DrMan::get()->unknown0c) DrIrrVolResMan(DrMan::get()->unknown14, unknown10, unknown548 * unknown54c, name);
}

DrIrrVolCascade::~DrIrrVolCascade() {
  for (int i = 0; i < 81; i++) {
    if (unknown20[i] != nullptr) {
      delete unknown20[i];
      unknown20[i] = nullptr;
    }
  }
  memset(unknown2a8, 0, sizeof(unknown2a8));
  if (m_drIrrVolResMan != nullptr) {
    delete m_drIrrVolResMan;
    m_drIrrVolResMan = nullptr;
  }
}

void DrIrrVolCascade::createSector(void *buffer, u32 index) {}

// Inferred helper: keeps the axis with the widest slab of the volume that has to be updated after a move; original name unknown.
static inline void unknown004(int axis, int current, int previous, f32 offset, f32 previousOffset, int size, int &widest, int &begin, int &end) {
  if (current != previous || offset != previousOffset) {
    int first = 0;
    int last = 0;
    if (offset == previousOffset) {
      first = current < previous ? current : previous;
      last = current > previous ? current : previous;
    } else if (offset > previousOffset) {
      first = previous - size;
      last = current;
    } else if (offset < previousOffset) {
      first = current - size;
      last = previous;
    }
    if (end - begin < last - first) {
      widest = axis;
      begin = first;
      end = last;
    }
  }
}

void DrIrrVolCascade::createResources() {
  unknown5a0.x = m_sCascadeInfo->unknown20 * 65.0f;
  unknown5a0.y = m_sCascadeInfo->unknown20 * 35.0f;
  unknown5a0.z = m_sCascadeInfo->unknown20 * 65.0f;
  u32 width = static_cast<u32>(unknown5a0.x / m_sCascadeInfo->unknown20 + 0.5f);
  u32 height = static_cast<u32>(unknown5a0.y / m_sCascadeInfo->unknown20 + 0.5f);
  u32 depth = static_cast<u32>(unknown5a0.z / m_sCascadeInfo->unknown20 + 0.5f);
  m_irrVolUVScale = mm::Vec3(1.0f / unknown5a0.x, 1.0f / unknown5a0.y, 1.0f / unknown5a0.z);
  unknown5c0[2] = depth;
  unknown5c0[1] = height;
  unknown5c0[0] = width;
  m_uVPerPixl = mm::Vec3(1.0f / width, 1.0f / height, 1.0f / depth);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      grlib::CGLibTexture::createVolumeTextureBuff(unknown5e8[i][j], unknown5c0[0], unknown5c0[1], unknown5c0[2], GRL_SURFACE_FORMAT_RGBA8);
    }
  }
  unknown550[0] = unknown550[1] = true;
  if (unknown890 != nullptr) {
    delete[] unknown890;
    unknown890 = nullptr;
  }
  u32 count = unknown5c0[0] * unknown5c0[1] * unknown5c0[2];
  unknown890 = new (DrMan::get()->unknown14) int[count];
  std::fill(unknown890, unknown890 + count, -1);
}

// The game (1.0.0: 0x71007eaf30) keeps tbnz w1 and tbnz w2 as two tests and computes x % 9 unsigned (umull) but z % 9 signed (smull). With the sign tests
// next to each other (`x < 0 || z < 0 || x >= count || ...`) clang folds them into `orr` + one tbnz (SimplifyCFG's branch folding, then InstCombine) and makes
// both modulos signed: 48 instructions against the game's 43. Testing each axis in turn, sign then count, keeps the two tests (the count load sits between
// them, so the branches are not merged) and gives the game's umull/smull pair on its own (CorrelatedValuePropagation turns the x modulo into urem). The tests are
// written negated because the copy inlined in updateIrrvolSlice has one instruction too many with the four failure tests.
int DrIrrVolCascade::getSectorResourceIndex(int x, int z) const {
  if (!(x >= 0 && x < unknown548 && z >= 0 && z < unknown54c)) {
    return -1;
  }
  if (x < unknown530 - 4 || x > unknown530 + 4 || z < unknown534 - 4 || z > unknown534 + 4) {
    return -1;
  }
  return x % 9 * 9 + z % 9;
}

DrIrrVolResObj *DrIrrVolCascade::getSectorResource(int x, int z) const {
  int index = getSectorResourceIndex(x, z);
  if (index < 0) {
    return nullptr;
  }
  return unknown2a8[index];
}

DrIrrVolSector *DrIrrVolCascade::getSectorInstance(int x, int z) const {
  int index = getSectorResourceIndex(x, z);
  if (index < 0) {
    return nullptr;
  }
  return unknown20[index];
}

void DrIrrVolCascade::updateSectorResources(const mm::Vec3 &position) {
  if (unknown5e0 == 0) {
    unknown530 = static_cast<int>((position.x - m_sCascadeInfo->unknown00.min.x) / m_sCascadeInfo->unknown24);
    unknown534 = static_cast<int>((position.z - m_sCascadeInfo->unknown00.min.z) / m_sCascadeInfo->unknown24);
    unknown538 = unknown530 - 4;
    unknown53c = unknown534 - 4;
  }
  for (int x = 0; x < 9; x++) {
    for (int z = 0; z < 9; z++) {
      int i = x * 9 + z;
      DrIrrVolResObj *resource = unknown2a8[i];
      if (resource != nullptr) {
        int sectorX = resource->unknown24 / unknown54c;
        int sectorZ = resource->unknown24 % unknown54c;
        if (getSectorResourceIndex(sectorX, sectorZ) < 0) {
          if (unknown20[i] != nullptr) {
            delete unknown20[i];
            unknown20[i] = nullptr;
          }
          resource->m_drIrrVolResMan->releaseSector(resource);
          unknown2a8[i] = nullptr;
        }
      }
    }
  }
  for (int x = 0; x < 9; x++) {
    for (int z = 0; z < 9; z++) {
      int index = getSectorResourceIndex(unknown538 + x, unknown53c + z);
      if (index >= 0 && unknown2a8[index] == nullptr) {
        unknown2a8[index] = m_drIrrVolResMan->loadSector(unknown54c * (unknown538 + x) + unknown53c + z);
      }
    }
  }
  for (int x = 0; x < 9; x++) {
    for (int z = 0; z < 9; z++) {
      int i = x * 9 + z;
      if (unknown20[i] == nullptr) {
        DrIrrVolResObj *resource = unknown2a8[i];
        if (resource != nullptr && resource->unknown20 > 0) {
          unknown20[i] = new (DrMan::get()->unknown0c) DrIrrVolSector(resource->m_sSectorInfo, m_sCascadeInfo);
        }
      }
    }
  }
  m_drIrrVolResMan->update();
}

void DrIrrVolCascade::update(f32 height, const SHTerms &terms0, const SHTerms &terms1, const mm::Col3 &color, const mm::Vec3 &center, bool force, u32 buffer) {
  unknown5e0 = buffer;
  updateSectorResources(center);

  int begin[3];
  int end[3];
  const int size[3] = {static_cast<int>(unknown5c0[0]), static_cast<int>(unknown5c0[1]), static_cast<int>(unknown5c0[2])};
  mm::Vec3 snapped(0.0f, 0.0f, 0.0f);
  if (unknown550[buffer] || force) {
    calcSnappedWorldPos(snapped, center);
    unknown8c0[buffer] = snapped;
    unknown8a0[buffer] = snapped;
    begin[0] = 0;
    end[0] = size[0];
    begin[1] = 0;
    end[1] = size[1];
    begin[2] = 0;
    end[2] = size[2];
  } else {
    end[0] = end[1] = end[2] = 0;
    begin[0] = begin[1] = begin[2] = 0;
    calcSnappedWorldPos(snapped, center);
    unknown8c0[buffer] = unknown8a0[buffer];
    mm::Vec3 offset;
    mm::Vec3 limit;
    calcUVOffset(offset, limit, snapped);
    mm::Vec3 previousOffset;
    mm::Vec3 previousLimit;
    calcUVOffset(previousOffset, previousLimit, unknown8a0[buffer]);
    const int current[3] = {static_cast<int>(limit.x * size[0] + 0.5f), static_cast<int>(limit.y * size[1] + 0.5f), static_cast<int>(limit.z * size[2] + 0.5f)};
    const int previous[3] = {static_cast<int>(previousLimit.x * size[0] + 0.5f), static_cast<int>(previousLimit.y * size[1] + 0.5f), static_cast<int>(previousLimit.z * size[2] + 0.5f)};
    int axis = -1;
    int first = 0;
    int last = 0;
    for (int i = 0; i < 3; i++) {
      unknown004(i, current[i], previous[i], (&offset.x)[i], (&previousOffset.x)[i], size[i], axis, first, last);
    }
    if (axis >= 0) {
      begin[0] = 0;
      end[0] = unknown5c0[0];
      begin[1] = 0;
      end[1] = unknown5c0[1];
      begin[2] = 0;
      end[2] = unknown5c0[2];
      begin[axis] = first;
      end[axis] = last;
      (&unknown8c0[buffer].x)[axis] = (&snapped.x)[axis];
    }
  }

  // The game never sets the sixth argument of updateIrrvolSlice, which does not use it, but DrIrrVolMan::updateIrrVol still sets color for this function (0x71007ed680), so color
  // was read here before dead argument elimination: the expression passed cannot be checked (ruling 6).
  if (begin[0] != end[0] || begin[1] != end[1] || begin[2] != end[2]) {
    updateIrrvolSlice(begin, end, buffer, terms0, terms1, mm::Vec3(color.r, color.g, color.b));
  }

  if (!unknown550[buffer] && !force) {
    if (buffer == 0) {
      // Both locals place a load as the game does: the resolution before the size here, the size before unknown888 below.
      f32 count = unknown5c0[2];
      f32 step = unknown5a0.z / count;
      unknown888 = m_sCascadeInfo->unknown00.min.z + step * floorf((height - m_sCascadeInfo->unknown00.min.z) / step);
    }
    f32 top = snapped.z + unknown5a0.z * 0.5f;
    if (unknown888 <= top && snapped.z - unknown5a0.z * 0.5f <= unknown888) {
      mm::Vec3 offset;
      mm::Vec3 limit;
      calcUVOffset(offset, limit, snapped);
      f32 v = limit.z + (unknown888 - (snapped.z + unknown5a0.z * -0.5f)) / unknown5a0.z;
      if (v >= 1.0f) {
        v += -1.0f;
      }
      int layer = static_cast<int>(floorf(size[2] * v));
      const int next = layer + 1;
      if (layer != begin[2] || next != end[2]) {
        begin[0] = 0;
        end[0] = unknown5c0[0];
        begin[1] = 0;
        end[1] = unknown5c0[1];
        begin[2] = layer;
        end[2] = next;
        updateIrrvolSlice(begin, end, buffer, terms0, terms1, mm::Vec3(color.r, color.g, color.b));
      }
    }
  }

  mm::Vec3 corner = unknown8c0[buffer] - unknown5a0 * 0.5f;
  calcSnappedWorldPos(m_irrVolEyeOffset, corner);
  mm::Vec3 relative = m_irrVolEyeOffset - m_sCascadeInfo->unknown00.min;
  mm::Vec3 uv(relative.x / unknown5a0.x, relative.y / unknown5a0.y, relative.z / unknown5a0.z);
  mm::Vec3 fraction(frac(uv.x), frac(uv.y), frac(uv.z));
  if (fraction.x < 0.0f) {
    fraction.x += 1.0f;
  }
  if (fraction.y < 0.0f) {
    fraction.y += 1.0f;
  }
  if (fraction.z < 0.0f) {
    fraction.z += 1.0f;
  }
  m_irrVolUVOffset = fraction;

  if (unknown550[buffer]) {
    unknown550[buffer] = false;
  }
  unknown8a0[buffer] = unknown8c0[buffer];
  mm::Vec3 volumeCorner = unknown8a0[buffer] - unknown5a0 * 0.5f;
  mm::Vec3 volumeMin;
  calcSnappedWorldPos(volumeMin, volumeCorner);
  unknown560[buffer].set(volumeMin, volumeMin + unknown5a0);
}

void DrIrrVolCascade::updateIrrvolSlice(int *begin, int *end, u8 buffer, const SHTerms &terms0, const SHTerms &terms1, const mm::Vec3 &position) {
  grlib::CGLibAcc3DTexture textures[3];
  int nearest = -1;
  for (int x = begin[0]; x < end[0]; x++) {
    for (int y = begin[1]; y < end[1]; y++) {
      for (int z = begin[2]; z < end[2]; z++) {
        u32 wrappedX = x < 0 ? x + unknown5c0[0] : x;
        u32 wrappedY = y < 0 ? y + unknown5c0[1] : y;
        u32 wrappedZ = z < 0 ? z + unknown5c0[2] : z;
        mm::Vec3 uv((wrappedX + 0.5f) / unknown5c0[0], (wrappedY + 0.5f) / unknown5c0[1], (wrappedZ + 0.5f) / unknown5c0[2]);
        mm::Vec3 world;
        calcWorldPosFromVolumeUV(world, uv);
        u32 index = (wrappedX * unknown5c0[1] + wrappedY) * unknown5c0[2] + wrappedZ;
        nearest = -1;
        u32 sectorX = static_cast<u32>((world.x - m_sCascadeInfo->unknown00.min.x) / m_sCascadeInfo->unknown24);
        if (sectorX > unknown548 - 1u) {
          sectorX = unknown548 - 1u;
        }
        u32 sectorZ = static_cast<u32>((world.z - m_sCascadeInfo->unknown00.min.z) / m_sCascadeInfo->unknown24);
        if (sectorZ > unknown54c - 1u) {
          sectorZ = unknown54c - 1u;
        }
        DrIrrVolSector *sector = getSectorInstance(sectorX, sectorZ);
        if (sector != nullptr) {
          sector->searchNearestProbe(world, nearest);
        }
        unknown890[index] = nearest;
      }
    }
  }
  for (u32 i = 0; i < 3; i++) {
    textures[i].lock(unknown5e8[buffer][i]);
    for (int x = begin[0]; x < end[0]; x++) {
      for (int y = begin[1]; y < end[1]; y++) {
        for (int z = begin[2]; z < end[2]; z++) {
          u32 wrappedX = x < 0 ? x + unknown5c0[0] : x;
          u32 wrappedY = y < 0 ? y + unknown5c0[1] : y;
          u32 wrappedZ = z < 0 ? z + unknown5c0[2] : z;
          mm::Vec3 uv((wrappedX + 0.5f) / unknown5c0[0], (wrappedY + 0.5f) / unknown5c0[1], (wrappedZ + 0.5f) / unknown5c0[2]);
          mm::Vec3 world;
          calcWorldPosFromVolumeUV(world, uv);
          nearest = unknown890[(wrappedX * unknown5c0[1] + wrappedY) * unknown5c0[2] + wrappedZ];
          mm::Vec3 cell = world - m_sCascadeInfo->unknown00.min;
          u32 sectorX = static_cast<u32>(cell.x / m_sCascadeInfo->unknown24);
          if (sectorX > unknown548 - 1u) {
            sectorX = unknown548 - 1u;
          }
          sectorX %= 9;
          u32 sectorZ = static_cast<u32>(cell.z / m_sCascadeInfo->unknown24);
          if (sectorZ > unknown54c - 1u) {
            sectorZ = unknown54c - 1u;
          }
          DrIrrVolSector *sector = unknown20[static_cast<int>(sectorZ) % 9 + static_cast<int>(sectorX) * 9];
          const SHTerms &terms = nearest < 0 ? terms1 : terms0;
          if (nearest < 0) {
            updateIrrVolByGlobalProbe(wrappedX, wrappedY, wrappedZ, i, terms, textures[i]);
          } else {
            sector->updateIrrVolByProbe(wrappedX, wrappedY, wrappedZ, i, *sector->getProbe(nearest), world, terms, position, textures[i]);
          }
        }
      }
    }
    textures[i].unlock();
  }
}

void DrIrrVolCascade::calcWorldPosFromVolumeUV(mm::Vec3 &result, const mm::Vec3 &uv) const {
  mm::Vec3 offset;
  mm::Vec3 limit;
  calcUVOffset(offset, limit, unknown8c0[unknown5e0]);
  mm::Vec3 shifted(uv.x < limit.x ? offset.x + 1.0f : offset.x, uv.y < limit.y ? offset.y + 1.0f : offset.y, uv.z < limit.z ? offset.z + 1.0f : offset.z);
  mm::Vec3 position = uv + shifted;
  mm::Vec3 scaled(position.x * unknown5a0.x, position.y * unknown5a0.y, position.z * unknown5a0.z);
  result = scaled + m_sCascadeInfo->unknown00.min;
}

void DrIrrVolCascade::calcSnappedWorldPos(mm::Vec3 &result, const mm::Vec3 &position) const {
  mm::Vec3 step(unknown5a0.x / unknown5c0[0], unknown5a0.y / unknown5c0[1], unknown5a0.z / unknown5c0[2]);
  mm::Vec3 cell(floorf((position.x - m_sCascadeInfo->unknown00.min.x) / step.x),
                floorf((position.y - m_sCascadeInfo->unknown00.min.y) / step.y),
                floorf((position.z - m_sCascadeInfo->unknown00.min.z) / step.z));
  mm::Vec3 scaled(step.x * cell.x, step.y * cell.y, step.z * cell.z);
  result = scaled + m_sCascadeInfo->unknown00.min;
}

void DrIrrVolCascade::calcUVOffset(mm::Vec3 &offset, mm::Vec3 &limit, const mm::Vec3 &position) const {
  mm::Vec3 centered = position - unknown5a0 * 0.5f;
  mm::Vec3 snapped;
  calcSnappedWorldPos(snapped, centered);
  mm::Vec3 relative = snapped - m_sCascadeInfo->unknown00.min;
  mm::Vec3 uv(relative.x / unknown5a0.x, relative.y / unknown5a0.y, relative.z / unknown5a0.z);
  mm::Vec3 fraction(frac(uv.x), frac(uv.y), frac(uv.z));
  limit = fraction;
  if (limit.x < 0.0f) {
    limit.x += 1.0f;
  }
  if (limit.y < 0.0f) {
    limit.y += 1.0f;
  }
  if (limit.z < 0.0f) {
    limit.z += 1.0f;
  }
  mm::Vec3 floored(floorf(uv.x), floorf(uv.y), floorf(uv.z));
  offset = floored;
}

// Inferred role: directions the irradiance of a global probe is evaluated for; original name unknown.
static const mm::Vec4 unknown003[4] = {
    mm::Vec4(-0.408248f, 0.5773503f, -0.707107f, 1.0f),
    mm::Vec4(-0.408248f, 0.5773503f, 0.707107f, 1.0f),
    mm::Vec4(0.816497f, 0.5773503f, 0.0f, 1.0f),
    mm::Vec4(0.0f, -1.0f, 0.0f, 1.0f),
};

void DrIrrVolCascade::updateIrrVolByGlobalProbe(u32 x, u32 y, u32 z, u32 index, const SHTerms &terms, grlib::CGLibAcc3DTexture &texture) {
  mm::Mat44 matrix;
  convertSHMatrix(matrix, terms.unknown00[index]);
  f32 irradiance[4];
  for (int i = 0; i < 4; i++) {
    irradiance[i] = calcIrradiance(matrix, unknown003[i]);
  }
  texture.setFloat(irradiance[0], irradiance[1], irradiance[2], irradiance[3], x, y, z);
}

// Inferred role: rounds a file buffer size up to 16 bytes; original name unknown.
template <typename T> static inline T unknown002(T size) { return size % 0x10 != 0 ? size + 0x10 - size % 0x10 : size; }

void DrIrrVolResObj::release() { m_drIrrVolResMan->releaseSector(this); }

DrIrrVolResObj *DrIrrVolResMan::loadSector(u32 index) {
  if (unknown18 == nullptr) {
    return nullptr;
  }
  for (mm::mtl::List<DrIrrVolResObj *>::iterator it = unknown38.begin(); it != unknown38.end(); ++it) {
    if ((*it)->unknown24 == index) {
      return *it;
    }
  }
  for (mm::mtl::List<DrIrrVolResObj *>::iterator it = unknown78.begin(); it != unknown78.end(); ++it) {
    DrIrrVolResObj *resObj = *it;
    if (resObj->unknown24 == index) {
      unknown38.push_back(resObj);
      unknown78.erase(it);
      return resObj;
    }
  }
  mm::mtl::FixStr<128> path;
  path.format("%s_c%02d.bin", unknownc0.c_str(), unknownb8);
  u32 size = unknown18->unknown10[index];
  DevFileParamTh param;
  u32 bufferSize = unknown002(size);
  param.unknown00 = path.c_str();
  param.unknown40 = mtl::MemManager::allocate(m_ALLOC_HANDLE, bufferSize, 0x40, false, "no name", 0);
  param.unknown48 = bufferSize;
  param.unknown50 = size;
  param.unknown4c = unknown18->unknown18[index];
  param.unknown60 = this;
  param.unknown68 = 1;
  FileHandleTh *handle = DevFileTh::readFile(param);
  if (handle == nullptr) {
    return nullptr;
  }
  DrIrrVolResObj *resObj = new (m_ALLOC_HANDLE) DrIrrVolResObj(index, this, handle);
  unknown38.push_back(resObj);
  return resObj;
}

void DrIrrVolResMan::update() {
  if (unknown18 != nullptr || m_fileHandleTh != nullptr) {
    return;
  }
  mm::mtl::FixStr<128> path;
  path.format("%s_c%02d.bin", unknownc0.c_str(), unknownb8);
  u32 size = unknown002(sizeof(unknown001) + unknownbc * sizeof(u32) * 2);
  if (unknown10 == nullptr) {
    unknown10 = mtl::MemManager::allocate(m_ALLOC_HANDLE, size, 0x40, false, "no name", 0);
  }
  DevFileParamTh param;
  param.unknown00 = path.c_str();
  param.unknown40 = unknown10;
  param.unknown48 = size;
  param.unknown4c = 0;
  param.unknown50 = size;
  param.unknown60 = this;
  param.unknown68 = 1;
  m_fileHandleTh = DevFileTh::readFile(param);
}

void DrIrrVolCascade::drawDebugInfo(DebDraw *debDraw) {
  debDraw->setMatrix(mm::Mat44::identity);
  debDraw->setZComp(true);
  debDraw->setZWrite(false);
  debDraw->setCol(mm::Col3::gray, 1.0f);
  for (int i = 0; i < 81; i++) {
    if (unknown20[i] != nullptr) {
      const mm::Aabb &bounds = unknown20[i]->m_sSectorInfo->unknown00;
      debDraw->renderCube(bounds.min, bounds.max);
    }
  }
  m_drIrrVolResMan->drawDebugInfo(debDraw);
}

void DrIrrVolResMan::drawDebugInfo(DebDraw *debDraw) {
  debDraw->setCol(mm::Col3::black, 1.0f);
  for (mm::mtl::List<DrIrrVolResObj *>::iterator it = unknown78.begin(); it != unknown78.end(); ++it) {
    if ((*it)->unknown20 > 0) {
      const mm::Aabb &bounds = (*it)->m_sSectorInfo->unknown00;
      debDraw->renderCube(bounds.min, bounds.max);
    }
  }
}

DrIrrVolResObj::DrIrrVolResObj(int index, DrIrrVolResMan *manager, FileHandleTh *handle)
    : m_drIrrVolResMan(manager), m_fileHandleTh(handle), unknown10(nullptr), m_sSectorInfo(nullptr), unknown20(0), unknown24(index) {}

DrIrrVolResObj::~DrIrrVolResObj() {
  if (m_fileHandleTh != nullptr) {
    DevFileTh::cancel(m_fileHandleTh, false);
  }
  if (unknown10 != nullptr) {
    mtl::MemManager::deallocate(unknown10, 0, false);
    unknown10 = nullptr;
  }
}

void DrIrrVolResMan::releaseSector(DrIrrVolResObj *resObj) {
  unknown38.erase(mm::mtl::find(unknown38.begin(), unknown38.end(), resObj));
  if (unknown78.unknown002()) {
    delete *unknown78.begin();
    unknown78.erase(unknown78.begin());
  }
  unknown78.push_back(resObj);
}

void DrIrrVolResObj::onLoaded(EventFileTh *event) {
  unknown10 = event->unknown28;
  m_sSectorInfo = static_cast<const SSectorInfo *>(bin::BinaryResolver::resolve(unknown10));
  unknown20 = 1;
}

DrIrrVolResMan::DrIrrVolResMan(mtl::ALLOC_HANDLE handle, u32 cascadeIndex, u32 sectorCount, const char *name)
    : m_fileHandleTh(nullptr), unknown10(nullptr), unknown18(nullptr), m_ALLOC_HANDLE(handle), m_memHandlebaseAllocator(handle), unknownb8(cascadeIndex), unknownbc(sectorCount), unknownc0(name) {
  unknown38.setAllocator(&m_memHandlebaseAllocator);
  unknown38.reserve(81);
  unknown78.setAllocator(&m_memHandlebaseAllocator);
  unknown78.reserve(19);
}

DrIrrVolResMan::~DrIrrVolResMan() { destroy(); }

void DrIrrVolResMan::destroy() {
  for (mm::mtl::List<DrIrrVolResObj *>::iterator it = unknown38.begin(); it != unknown38.end(); ++it) {
    delete *it;
  }
  unknown38.unknown001();
  for (mm::mtl::List<DrIrrVolResObj *>::iterator it = unknown78.begin(); it != unknown78.end(); ++it) {
    delete *it;
  }
  unknown78.unknown001();
  if (unknown10 != nullptr) {
    mtl::MemManager::deallocate(unknown10, 0, false);
    unknown10 = nullptr;
  }
}

void DrIrrVolResMan::setupHeader(EventFileTh *event) {
  const u32 *fileType = static_cast<const u32 *>(unknown10);
  if (fileType[0] == 0x43415453 && fileType[1] == 0) {
    unknown001 *header = static_cast<unknown001 *>(unknown10);
    header->unknown10 = reinterpret_cast<u32 *>(reinterpret_cast<u64>(header->unknown10) + reinterpret_cast<u64>(header));
    header->unknown18 = reinterpret_cast<u32 *>(reinterpret_cast<u64>(header->unknown18) + reinterpret_cast<u64>(header));
    unknown18 = header;
  }
}

} // namespace irrvol
} // namespace ml

// clang-format off
#include "dr_irr_vol_man.cpp"
// clang-format on
