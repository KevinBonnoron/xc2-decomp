#include "navi/nvmsh_util.h"

#include <math.h>
#include <string.h>

#include "mm_math/mm_vec3_na.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_man.h"
#include "navi/nvmsh_res_obj.h"

namespace navi {

const int NvmshUtil::NAVI_UTIL_OFFX[4] = {1, 0, -1, 0};
const int NvmshUtil::NAVI_UTIL_OFFY[4] = {0, 1, 0, -1};

void NvmshUtil::getPosCenterToLine(mm::Vec3 &result, const mm::Vec3 &position, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio) {
  mm::Vec3 d = end - begin;
  f32 lengthSq = d.unknown005(d);
  f32 ratio = 0.0f;
  if (fabsf(lengthSq) >= 0.001f) {
    ratio = d.unknown005(position - begin) / lengthSq;
  }

  if (minRatio > ratio) {
    ratio = minRatio;
  }
  if (maxRatio < ratio) {
    ratio = maxRatio;
  }
  d *= ratio;
  result.x = begin.x + d.x;
  result.y = begin.y + d.y;
  result.z = begin.z + d.z;
}

void NvmshUtil::getPosCenterToXZLine(mm::Vec3 &result, const mm::Vec3 &position, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio) {
  mm::Vec3 d = end - begin;
  f32 lengthSq = d.x * d.x + d.z * d.z;
  f32 ratio = 0.0f;
  if (fabsf(lengthSq) >= 0.001f) {
    f32 x = position.x - begin.x;
    f32 z = position.z - begin.z;
    ratio = (d.x * x + d.z * z) / lengthSq;
  }

  if (minRatio > ratio) {
    ratio = minRatio;
  }
  if (maxRatio < ratio) {
    ratio = maxRatio;
  }
  d *= ratio;
  result.x = begin.x + d.x;
  result.y = begin.y + d.y;
  result.z = begin.z + d.z;
}

// The margins keep the point `length` away from both ends of a segment that is long enough.
void NvmshUtil::getPosCenterToXZLineLength(mm::Vec3 &result, const mm::Vec3 &position, const mm::Vec3 &begin, const mm::Vec3 &end, f32 length) {
  mm::Vec3 d = end - begin;
  f32 lengthSq = d.x * d.x + d.z * d.z;
  f32 ratio = 0.0f;
  f32 minRatio = 0.5f;
  f32 maxRatio = 0.5f;
  if (fabsf(lengthSq) >= 0.001f) {
    ratio = (d.x * (position.x - begin.x) + d.z * (position.z - begin.z)) / lengthSq;
    if (length * length <= lengthSq) {
      minRatio = length / sqrtf(lengthSq);
      maxRatio = 1.0f - minRatio;
    }
  }

  if (minRatio > ratio) {
    ratio = minRatio;
  }
  if (maxRatio < ratio) {
    ratio = maxRatio;
  }
  d *= ratio;
  result.x = begin.x + d.x;
  result.y = begin.y + d.y;
  result.z = begin.z + d.z;
}

// Inferred helper: world position of a mesh vertex. It takes the vertex by value: only then does the game's word load of x and y appear; original name unknown.
static mm::Vec3 unknown034(const unknown001 *header, unknown033 vertex) {
  const mm::Vec3 scaled = mm::Vec3(vertex.unknown00, vertex.unknown02, vertex.unknown04) * header->unknown68;
  return mm::Vec3(scaled.x + header->unknown5c, scaled.y + header->unknown60, scaled.z + header->unknown64);
}

void NvmshUtil::getPoliCenter(mm::Vec3 &result, const NvmshResObj *obj, int index) {
  const unknown033 *vertices = obj->unknown20;
  const unknown001 *header = obj->unknown10;
  const unknown030 *mesh = &obj->unknown18[index];
  const u16 *indices = reinterpret_cast<const u16 *>(obj->unknown08 + mesh->unknown04);
  f32 inverse = 1.0f / mesh->unknown00;
  result = unknown034(header, vertices[indices[0]]) * inverse;
  for (int i = 1; i < mesh->unknown00; i++) {
    result += unknown034(header, vertices[indices[i]]) * inverse;
  }
}

void NvmshUtil::getConectDirXY(int &x, int &y, const _NvMhMeshAdjacency *adjacency) {
  int index = (adjacency->unknown02 >> 4) & 3;
  x = NAVI_UTIL_OFFX[index];
  y = NAVI_UTIL_OFFY[index];
}

// The game computes both branch indices and selects between them; each triangular term is an arithmetic shift
// right by one in the game's code (`asr #1`).
int NvmshUtil::getConectPriIdx(int x, int y, int z, const u8 *table) {
  s32 index;
  if (x > y) {
    index = z * y + (x - y - 1 - ((y * (y + 1)) >> 1));
  } else {
    index = z * x + (y - x - 1 - ((x * (x + 1)) >> 1));
  }

  return table[index] + 1;
}

// Intersects the two segments in the xz plane and writes the point of the first one. Returns false when they are
// parallel or when the intersection lies outside one of them.
bool NvmshUtil::getLineToLine(mm::Vec3 &result, const mm::Vec3 &begin1, const mm::Vec3 &end1, const mm::Vec3 &begin2, const mm::Vec3 &end2) {
  f32 dx = end1.x - begin1.x;
  f32 dy = end1.y - begin1.y;
  f32 dz = end1.z - begin1.z;
  f32 ex = end2.x - begin2.x;
  f32 ez = end2.z - begin2.z;
  f32 denom = dx * ez - dz * ex;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bcx = begin1.x - begin2.x;
  f32 bcz = begin1.z - begin2.z;
  f32 t = (ex * bcz - bcx * ez) / denom;
  if (t < 0.0f || t > 1.0f) {
    return false;
  }

  f32 u = (dx * bcz - dz * bcx) / denom;
  if (u < 0.0f || u > 1.0f) {
    return false;
  }

  result.x = dx * t;
  result.y = dy * t;
  result.z = dz * t;
  result += begin1;
  return true;
}

bool NvmshUtil::getSubLineToLine(mm::Vec3 &result, const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end) {
  f32 ex = end.x - begin.x;
  f32 ez = end.z - begin.z;
  f32 denom = direction.x * ez - ex * direction.z;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bx = origin.x - begin.x;
  f32 bz = origin.z - begin.z;
  f32 t = (ex * bz - ez * bx) / denom;
  if (t < 0.0f || t > 1.0f) {
    return false;
  }

  f32 u = (direction.x * bz - direction.z * bx) / denom;
  if (u < 0.0f || u > 1.0f) {
    return false;
  }

  result.x = direction.x * t;
  result.y = direction.y * t;
  result.z = direction.z * t;
  result += origin;
  return true;
}

bool NvmshUtil::getSubLineToLine(const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end) {
  f32 ex = end.x - begin.x;
  f32 ez = end.z - begin.z;
  f32 denom = direction.x * ez - ex * direction.z;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bx = origin.x - begin.x;
  f32 bz = origin.z - begin.z;
  f32 t = (ex * bz - ez * bx) / denom;
  if (t < 0.0f || t > 1.0f) {
    return false;
  }

  f32 u = (direction.x * bz - direction.z * bx) / denom;
  return !(u < 0.0f) && !(u > 1.0f);
}

bool NvmshUtil::getSubLineToLine(const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio) {
  f32 ex = end.x - begin.x;
  f32 ez = end.z - begin.z;
  f32 denom = direction.x * ez - ex * direction.z;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bx = origin.x - begin.x;
  f32 bz = origin.z - begin.z;
  f32 t = (ex * bz - ez * bx) / denom;
  if (t < minRatio || t > maxRatio) {
    return false;
  }

  f32 u = (direction.x * bz - direction.z * bx) / denom;
  return !(u < minRatio) && !(u > maxRatio);
}

NvmshUtilConect::NvmshUtilConect() { unknown09 = false; }

bool NvmshUtilConect::seachConectAStar(NvmshConectResult *result, bool unknown) {
  unknown00 = result;
  unknown08 = unknown;
  return calcConectAStar();
}

bool NvmshUtilConect::seachSeamConectAStar(NvmshConectResult *result, bool unknown) {
  unknown00 = result;
  unknown08 = unknown;
  return calcSeamAStar();
}

// Inferred helper: index of a mesh in the connect tables, shared by the two A* searches (the part of getGblConectId that selects the mesh); original name unknown.
static inline u16 unknown036(const _NaviCalcResTbl *resTable, const unknown003 *grid, const unknown037 &meshId) {
  const u16 *table150 = resTable->unknown150;
  int width = grid->unknown00->unknown00;
  int ox = grid->unknown48_s16.unknown00;
  int oy = grid->unknown48_s16.unknown02;
  int x = meshId.unknown02;
  const u16 *table158 = resTable->unknown158;
  int y = meshId.unknown03;
  int index = y * width + x;
  int cx = x - ox;
  int cy = y - oy;
  const NvmshResObj *cell = unknown096(resTable, cx, cy);
  int local = cell->unknown48[meshId.unknown00];
  u16 offset = table158[table150[index] * 2 - 1];
  return offset + local;
}

bool NvmshUtilConect::calcConectAStar() {
  u8 table[256];
  const _NaviCalcResTbl *resTable = unknown00->unknown00;
  _NaviCalcResInfo *info = unknown00->unknown08;
  const unknown003 *grid = resTable->unknown1b8;
  u32 *visited = info->unknown18;
  u16 *cost = info->unknown20;
  u32 *pending = info->unknown28;
  unknown035 *current = info->unknown30;
  unknown035 *next = info->unknown38;
  u16 beginMesh = unknown036(resTable, grid, unknown00->unknown24.unknown00_037);
  u16 endMesh = unknown036(resTable, grid, unknown00->unknown28.unknown00_037);
  if (beginMesh == endMesh) {
    if (unknown08) {
      *reinterpret_cast<u16 *>(unknown00->unknown10 + unknown00->unknown18 - 2) = beginMesh;
      unknown00->unknown1c = 1;
    }
    return true;
  }

  calcPriTblMeshAStar(table, beginMesh);
  memset(visited, 0, resTable->unknown13c);
  current[0].unknown00 = beginMesh;
  current[0].unknown02 = -1;
  cost[beginMesh] = 0;
  visited[current[0].unknown00 >> 5] |= 1 << (current[0].unknown00 & 0x1f);
  current[1].unknown00 = endMesh;
  current[1].unknown02 = -1;
  cost[endMesh] = 0x8000;
  visited[current[1].unknown00 >> 5] |= 1 << (current[1].unknown00 & 0x1f);
  bool isFirst = true;
  int count = 2;
  for (int depth = 0; depth < 5000; depth++) {
    int sides = 0;
    int nextCount = 0;
    for (int i = 0; i < count; i++) {
      const unknown035 &entry = current[i];
      const unknown017 &mesh = resTable->unknown160[entry.unknown00];
      const u32 *connections = resTable->unknown168 + mesh.unknown04;
      const u8 *weights = resTable->unknown178 + (mesh.unknown02 + mesh.unknown08);
      const u8 *edges = resTable->unknown178 + mesh.unknown08;
      memset(pending, 0, info->unknown10);
      int meshCount = mesh.unknown02;
      const u32 *word = connections;
      for (int e = 0; e < meshCount; e++, word++) {
        u32 connection = *word;
        if ((connection & 0x40000000) != 0 && !unknown09) {
          continue;
        }
        if (e == entry.unknown02) {
          continue;
        }
        const unknown019 &element = resTable->unknown170[connection & 0xfffffff];
        u16 target = element.unknown00[connection >> 31].unknown02;
        if ((visited[target >> 5] & (1 << (target & 0x1f))) != 0) {
          int own = static_cast<s16>(cost[entry.unknown00]);
          int other = static_cast<s16>(cost[target]);
          if (other < 0) {
            if (own >= 0) {
              if (unknown08) {
                stockResult(target, table, depth, depth);
              }
              return true;
            }
          } else if (own < 0) {
            if (unknown08) {
              stockResult(entry.unknown00, table, depth, depth);
            }
            return true;
          }
        } else {
          pending[e >> 5] |= 1 << (e & 0x1f);
        }
      }

      if (meshCount != 0) {
        const u32 *words = resTable->unknown168 + mesh.unknown04;
        int start = nextCount;
        for (int e = 0; e < meshCount; e++, words++) {
          if ((pending[e >> 5] & (1 << (e & 0x1f))) == 0) {
            continue;
          }
          u32 connection = *words;
          const unknown019 *element = resTable->unknown170 + (connection & 0xfffffff);
          const unknown018 &half = element->unknown00[connection >> 31];
          int weight;
          if (isFirst) {
            weight = static_cast<s16>(cost[entry.unknown00]) < 0 ? 1 : table[e];
          } else {
            weight = NvmshUtil::getConectPriIdx(e, entry.unknown02, meshCount, weights);
          }
          if ((visited[half.unknown02 >> 5] & (1 << (half.unknown02 & 0x1f))) != 0) {
            if (cost[half.unknown02] > cost[entry.unknown00] + weight) {
              cost[half.unknown02] = cost[entry.unknown00] + weight;
              for (int k = start; k < nextCount; k++) {
                if (next[k].unknown00 == half.unknown02) {
                  next[k].unknown02 = edges[e];
                }
              }
            }
          } else {
            visited[half.unknown02 >> 5] |= 1 << (half.unknown02 & 0x1f);
            cost[half.unknown02] = cost[entry.unknown00] + weight;
            next[nextCount].unknown00 = half.unknown02;
            next[nextCount].unknown02 = edges[e];
            nextCount++;
            if (static_cast<s16>(cost[half.unknown02]) >= 0) {
              sides |= 2;
            } else {
              sides |= 1;
            }
          }
        }
      }
    }

    if (nextCount == 0) {
      break;
    }
    if (sides != 3) {
      break;
    }
    unknown035 *swap = current;
    count = nextCount;
    current = next;
    next = swap;
    isFirst = false;
  }
  return false;
}

bool NvmshUtilConect::calcSeamAStar() {
  u8 table[256];
  const _NaviCalcResTbl *resTable = unknown00->unknown00;
  _NaviCalcResInfo *info = unknown00->unknown08;
  const unknown003 *grid = resTable->unknown1b8;
  u32 *visited = info->unknown18;
  u16 *cost = info->unknown20;
  u32 *pending = info->unknown28;
  unknown035 *current = info->unknown30;
  unknown035 *next = info->unknown38;
  u16 beginMesh = unknown036(resTable, grid, unknown00->unknown24.unknown00_037);
  u16 endMesh = unknown036(resTable, grid, unknown00->unknown28.unknown00_037);
  if (beginMesh == endMesh) {
    if (unknown08) {
      *reinterpret_cast<u16 *>(unknown00->unknown10 + unknown00->unknown18 - 2) = beginMesh;
      unknown00->unknown1c = 1;
    }
    return true;
  }

  calcPriTblMeshAStar(table, beginMesh);
  memset(visited, 0, resTable->unknown13c);
  current[0].unknown00 = beginMesh;
  current[0].unknown02 = -1;
  cost[beginMesh] = 0;
  visited[current[0].unknown00 >> 5] |= 1 << (current[0].unknown00 & 0x1f);
  current[1].unknown00 = endMesh;
  current[1].unknown02 = -1;
  cost[endMesh] = 0x8000;
  visited[current[1].unknown00 >> 5] |= 1 << (current[1].unknown00 & 0x1f);
  bool isFirst = true;
  int count = 2;
  for (int depth = 0; depth < 5000; depth++) {
    int sides = 0;
    int nextCount = 0;
    for (int i = 0; i < count; i++) {
      const unknown035 &entry = current[i];
      const unknown017 &mesh = resTable->unknown160[entry.unknown00];
      const u32 *connections = resTable->unknown168 + mesh.unknown04;
      const u8 *weights = resTable->unknown178 + (mesh.unknown02 + mesh.unknown08);
      const u8 *edges = resTable->unknown178 + mesh.unknown08;
      memset(pending, 0, info->unknown10);
      int meshCount = mesh.unknown02;
      const u32 *word = connections;
      for (int e = 0; e < meshCount; e++, word++) {
        u32 connection = *word;
        if ((connection & 0x40000000) != 0 && !unknown09) {
          continue;
        }
        if (e == entry.unknown02) {
          continue;
        }
        const unknown019 &element = resTable->unknown170[connection & 0xfffffff];
        u16 target = element.unknown00[connection >> 31].unknown02;
        if ((visited[target >> 5] & (1 << (target & 0x1f))) != 0) {
          s16 other = cost[target];
          s16 own = cost[entry.unknown00];
          if (other < 0) {
            if (own >= 0) {
              if (unknown08) {
                stockResult(target, table, depth, depth);
              }
              return true;
            }
          } else if (own < 0) {
            if (unknown08) {
              stockResult(entry.unknown00, table, depth, depth);
            }
            return true;
          }
        } else {
          const unknown017 &other = *(resTable->unknown160 + target);
          int cellX = other.unknown00 - static_cast<s16>(grid->unknown48);
          int cellY = other.unknown01 - (grid->unknown48 >> 16);
          if (!(cellY <= 4 && cellX <= 4 && (cellY | cellX) >= 0 && resTable->unknown08[cellY * 5 + cellX] != nullptr)) {
            continue;
          }
          pending[e >> 5] |= 1 << (e & 0x1f);
        }
      }

      if (meshCount != 0) {
        const u32 *words = resTable->unknown168 + mesh.unknown04;
        int start = nextCount;
        for (int e = 0; e < meshCount; e++, words++) {
          if ((pending[e >> 5] & (1 << (e & 0x1f))) == 0) {
            continue;
          }
          u32 connection = *words;
          const unknown019 *element = resTable->unknown170 + (connection & 0xfffffff);
          const unknown018 &half = element->unknown00[connection >> 31];
          int weight;
          if (isFirst) {
            weight = static_cast<s16>(cost[entry.unknown00]) < 0 ? 1 : table[e];
          } else {
            weight = NvmshUtil::getConectPriIdx(e, entry.unknown02, meshCount, weights);
          }
          if ((visited[half.unknown02 >> 5] & (1 << (half.unknown02 & 0x1f))) != 0) {
            if (cost[half.unknown02] > cost[entry.unknown00] + weight) {
              cost[half.unknown02] = cost[entry.unknown00] + weight;
              for (int k = start; k < nextCount; k++) {
                if (next[k].unknown00 == half.unknown02) {
                  next[k].unknown02 = edges[e];
                }
              }
            }
          } else {
            visited[half.unknown02 >> 5] |= 1 << (half.unknown02 & 0x1f);
            cost[half.unknown02] = cost[entry.unknown00] + weight;
            next[nextCount].unknown00 = half.unknown02;
            next[nextCount].unknown02 = edges[e];
            nextCount++;
            if (static_cast<s16>(cost[half.unknown02]) >= 0) {
              sides |= 2;
            } else {
              sides |= 1;
            }
          }
        }
      }
    }

    if (nextCount == 0) {
      break;
    }
    if (sides != 3) {
      break;
    }
    unknown035 *swap = current;
    count = nextCount;
    current = next;
    next = swap;
    isFirst = false;
  }
  return false;
}

void NvmshUtilConect::calcPriTblMeshAStar(u8 *table, int mesh) {
  const _NaviCalcResTbl *resTable = unknown00->unknown00;
  if (unknown08) {
    const unknown003 *grid = resTable->unknown1b8;
    _NaviCalcResInfo *info = unknown00->unknown08;
    int x = unknown00->unknown24.unknown00_037.unknown02 - grid->unknown48_s16.unknown00;
    int y = unknown00->unknown24.unknown00_037.unknown03 - grid->unknown48_s16.unknown02;
    u32 *visited = info->unknown18;
    u16 *cost = info->unknown20;
    const NvmshResObj *cell = resTable->unknown08[y * 5 + x];
    int size = cell->unknown10->unknown2c / 32 * 4 + 4;
    int padding = 0;
    if ((size & 0x1f) != 0) {
      padding = 0x20 - (size & 0x1f);
    }
    size += padding;
    memset(visited, 0, size * 2);
    u32 *goals = visited + size / sizeof(u32);
    int costSize = cell->unknown10->unknown2c * sizeof(u16);
    padding = 0;
    if ((costSize & 0x1f) != 0) {
      padding = 0x20 - (costSize & 0x1f);
    }
    costSize += padding;
    memset(cost, 0, costSize);
    int remaining = resTable->unknown160[mesh].unknown02;
    const u32 *connections = resTable->unknown168 + resTable->unknown160[mesh].unknown04;
    for (int i = 0; i < remaining; i++, connections++) {
      table[i] = 70;
      u32 connection = *connections;
      if ((connection & 0x40000000) == 0 || unknown09) {
        const unknown019 &element = resTable->unknown170[connection & 0xfffffff];
        const unknown018 &half = element.unknown00[(connection >> 31) ^ 1ul];
        goals[half.unknown00 >> 5] |= 1 << (half.unknown00 & 0x1f);
        cost[half.unknown00] = i;
      }
    }
    unknown035 *current = info->unknown30;
    unknown035 *next = info->unknown38;
    current[0].unknown00 = unknown00->unknown24.unknown00_037.unknown00;
    int count = 1;
    u16 target;
    for (int depth = 0; depth < 60; depth++) {
      int nextCount = 0;
      for (int i = 0; i < count; i++) {
        const unknown035 &entry = current[i];
        const unknown030 *polygon = cell->unknown18 + entry.unknown00;
        const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(cell->unknown08 + (polygon->unknown04 + polygon->unknown00 * 4 - 4));
        int from = entry.unknown02;
        for (int e = 0; e < polygon->unknown00; e++, edge++) {
          if (e == from || (edge->unknown02 & 0xc000) != 0x4000) {
            continue;
          }
          target = edge->unknown00;
          if ((visited[target >> 5] & (1 << (target & 0x1f))) != 0) {
            continue;
          }
          visited[target >> 5] |= 1 << (target & 0x1f);
          if ((goals[target >> 5] & (1 << (target & 0x1f))) != 0) {
            table[cost[target]] = depth;
            if (remaining < 2) {
              return;
            }
            remaining--;
          }
          next[nextCount].unknown02 = edge->unknown02 & 7;
          next[nextCount].unknown00 = target;
          nextCount++;
        }
      }
      if (nextCount != 0) {
        unknown035 *swap = current;
        current = next;
        next = swap;
        count = nextCount;
      }
    }
  } else {
    int count = resTable->unknown160[mesh].unknown02;
    for (int i = 0; i < count; i++) {
      table[i] = 1;
    }
  }
}

void NvmshUtilConect::stockResult(int mesh, const u8 *table, int param3, int param4) {
  int fastLength = param3 + 10;
  int num = stockFastResult(reinterpret_cast<u16 *>(unknown00->unknown10 + (unknown00->unknown18 - (fastLength + (param4 + 10) + 2) * sizeof(u16))), mesh, fastLength);
  u16 *route = reinterpret_cast<u16 *>(unknown00->unknown10 + (unknown00->unknown18 - (num + (param4 + 10) + 2) * sizeof(u16)));
  int endNum;
  if (param4 + 10 >= 2) {
    endNum = stockEndResult(route + num, mesh, param4 + 10);
  } else {
    route[num] = mesh;
    endNum = 1;
  }
  int total = num + endNum;
  unknown00->unknown1c = total;

  u16 *dst = reinterpret_cast<u16 *>(unknown00->unknown10 + unknown00->unknown18);
  for (long index = total; index > 0; index--) {
    *--dst = route[index - 1];
  }

  unknown00->unknown20 = 0;
  if (unknown00->unknown1c > 1) {
    const u16 *result = reinterpret_cast<const u16 *>(unknown00->unknown10 + (unknown00->unknown18 - unknown00->unknown1c * sizeof(u16)));
    const _NaviCalcResTbl *resTable = unknown00->unknown00;
    const unknown017 *meshes = resTable->unknown160;
    int connectionCount = meshes[result[0]].unknown02;
    if (connectionCount == 0) {
      return;
    }
    u16 second = result[1];
    const u32 *connection = resTable->unknown168 + meshes[result[0]].unknown04;
    int best = 10000;
    for (int i = 0; i < connectionCount; i++) {
      u32 word = connection[i];
      const unknown019 *element = resTable->unknown170 + (word & 0xfffffff);
      if (element->unknown00[word >> 31].unknown02 == second && best > table[i]) {
        best = table[i];
        unknown00->unknown20 = i;
      }
    }
  }
}

int NvmshUtilConect::stockFastResult(u16 *route, int mesh, int count) {
  const _NaviCalcResTbl *table = unknown00->unknown00;
  const _NaviCalcResInfo *work = unknown00->unknown08;
  const u32 *visited = work->unknown18;
  const u16 *cost = work->unknown20;
  int found = 0;
  for (long index = count; index > 0; index--) {
    long slot = index - 1;
    int best = 1000000;
    if (found != 0) {
      best = cost[mesh] & 0x7fff;
    }
    int connectionCount = table->unknown160[mesh].unknown02;
    if (connectionCount == 0) {
      return found;
    }
    const u32 *connection = table->unknown168 + table->unknown160[mesh].unknown04;
    int next = -1;
    for (int i = 0; i < connectionCount; i++) {
      u32 word = connection[i];
      const unknown019 *element = &table->unknown170[word & 0xfffffff];
      u16 target = element->unknown00[word >> 31].unknown02;
      if ((visited[target >> 5] & (1 << (target & 0x1f))) != 0 && (cost[target] & 0x8000) == 0) {
        int value = cost[target] & 0x7fff;
        if (value < best) {
          best = value;
          next = target;
        }
      }
    }
    if (next == -1) {
      break;
    }
    found++;
    route[slot] = next;
    mesh = next;
  }
  return found;
}

int NvmshUtilConect::stockEndResult(u16 *route, int mesh, int count) {
  const _NaviCalcResTbl *table = unknown00->unknown00;
  const _NaviCalcResInfo *work = unknown00->unknown08;
  const u32 *visited = work->unknown18;
  const u16 *cost = work->unknown20;
  route[0] = mesh;
  int found = 1;
  for (long index = 1; index <= count; index++) {
    int best = 100000;
    if (found != 1) {
      best = cost[mesh] & 0x7fff;
    }
    int connectionCount = table->unknown160[mesh].unknown02;
    if (connectionCount == 0) {
      return found;
    }
    const u32 *connection = table->unknown168 + table->unknown160[mesh].unknown04;
    int next = -1;
    for (int i = 0; i < connectionCount; i++, connection++) {
      u32 word = *connection;
      const unknown019 *element = &table->unknown170[word & 0xfffffff];
      u16 target = element->unknown00[word >> 31].unknown02;
      if ((visited[target >> 5] & (1 << (target & 0x1f))) != 0 && (cost[target] & 0x8000) != 0) {
        int value = cost[target] & 0x7fff;
        if (value < best) {
          best = value;
          next = target;
        }
      }
    }
    if (next == -1) {
      break;
    }
    route[index] = next;
    found++;
    mesh = next;
  }
  return found;
}

NvmshUtilSeach::NvmshUtilSeach() {
  unknown08 = 0;
  unknown09 = 0;
}

bool NvmshUtilSeach::seachAStar(NvmshAStarResult *result) {
  unknown00 = result;
  result->unknown48 = 0;
  return calcAStar();
}

// The mask is four words: the callers zero 16 bytes, and stockGridTbl reads the bit of a mesh index out of
// mask[index >> 5].
bool NvmshUtilSeach::stockResult(const _NaviClcMeshId *param1, const _NaviClcMeshId *param2) {
  u32 mask[4] = {};
  unknown00->unknown38 = 0;
  unknown00->unknown48 = 0;
  int count = stockFastResult(mask, param1);
  count += stockEndResult(mask, param2, count);
  if (count == 0) {
    return false;
  }

  unknown00->unknown38 = count;
  stockGridTbl(mask);
  return true;
}

void NvmshUtilSeach::stockGridTbl(const u32 *mask) {
  for (int y = 0; y < 5; y++) {
    for (int x = 0; x < 5; x++) {
      int bit = y * 5 + x;
      if ((mask[bit >> 5] & (1 << (bit & 0x1f))) != 0) {
        NvmshAStarResult *result = unknown00;
        unknown008 *cell = result->unknown40 + result->unknown48;
        result->unknown48++;
        cell->unknown00 = unknown20->unknown48_s16.unknown00 + x;
        cell->unknown01 = unknown20->unknown48_s16.unknown02 + y;
      }
    }
  }
}

// Ruling 8: stockEndGoalResult (0x71008f6fa0) repeats this body with the two stored ids swapped, 46 instructions each. A
// file-local helper holding the clamp, the id store and the duplicate search gives 49 instructions (the result becomes a
// phi of the false exits and the final compare), for both functions.
bool NvmshUtilSeach::stockFastGoalResult(_NaviClcMeshId &first, _NaviClcMeshId &second, int id) {
  if (unknown38 > 4) {
    unknown38 = 4;
  }

  first.unknown00 = id;
  for (int i = 0; i < unknown12c; i++) {
    if (unknown3c[i].unknown00.unknown00 == second.unknown00 && unknown3c[i].unknown0c.unknown00 == id) {
      return false;
    }
    if (unknown3c[i].unknown0c.unknown00 == second.unknown00 && unknown3c[i].unknown00.unknown00 == id) {
      return false;
    }
  }

  unknown3c[unknown12c].unknown00 = second;
  unknown3c[unknown12c].unknown0c = first;
  if (unknown12c++ > 8) {
    return true;
  }
  return false;
}

bool NvmshUtilSeach::stockEndGoalResult(_NaviClcMeshId &first, _NaviClcMeshId &second, int id) {
  if (unknown38 > 4) {
    unknown38 = 4;
  }

  first.unknown00 = id;
  for (int i = 0; i < unknown12c; i++) {
    if (unknown3c[i].unknown00.unknown00 == second.unknown00 && unknown3c[i].unknown0c.unknown00 == id) {
      return false;
    }
    if (unknown3c[i].unknown0c.unknown00 == second.unknown00 && unknown3c[i].unknown00.unknown00 == id) {
      return false;
    }
  }

  unknown3c[unknown12c].unknown00 = first;
  unknown3c[unknown12c].unknown0c = second;
  if (unknown12c++ > 8) {
    return true;
  }
  return false;
}

bool NvmshUtilSeach::isCheckInMesh(const _NaviCalcResTbl *resTable, const _NaviStMeshId &meshId) {
  int x = meshId.unknown02;
  int y = meshId.unknown03;
  const unknown003 *range = resTable->unknown1b8;
  if (x < range->unknown54) {
    return false;
  }
  if (x < range->unknown50) {
    if (y >= range->unknown56 && y < range->unknown52) {
      return resTable->unknown08[(x - range->unknown54) + (y - range->unknown56) * 5] != nullptr;
    }
  }
  return false;
}

// Only the orders with unknown8a (or unknown8b) first, then the three constants, then the other flags and last the attribute pair give the game's stores: 18 of the 5040 orders of the member groups
// match.
NvmshUtilColi::NvmshUtilColi() {
  unknown8a = 0;
  unknown70 = 3.0f;
  unknown78 = -1;
  unknown7c = 0xffff;
  unknown88 = 0;
  unknown89 = 0;
  unknown8b = 0;
  m_attr = 0x80;
  unknown84 = 0;
}

void NvmshUtilColi::setAttr(bool enable, u32 attr) {
  if (!enable) {
    m_attr |= attr;
  } else {
    m_attr &= ~attr;
  }
}

// Inferred helper: index of a world grid cell. It takes the cell by value: only then does the game's word load of the two halves appear; original name unknown.
static inline int unknown091(unknown090 cell, int width) { return cell.unknown02 * width + cell.unknown00; }

// Returns false when the result has no way point tree, or when the radius must not be recomputed.
bool NvmshUtilColi::coliWayPoint(bool flag) {
  const _NaviCalcResTbl *resTable = m_nvmshColiResult->m_naviCalcResTbl;
  unknown20 = &resTable->unknown190;
  if (resTable->unknown190.m_nvMhWayPointTree == nullptr) {
    return false;
  }

  f32 radius = unknown70;
  unknown74 = radius * radius;
  if (flag && unknown8a != 0 && unknown3c.unknown00_u32 == m_nvmshColiResult->unknown70.unknown00_u32) {
    return false;
  }

  const mm::Vec3 &position = m_nvmshColiResult->unknown00;
  unknown40.x = position.x + radius;
  unknown40.y = position.y + radius;
  unknown40.z = position.z + radius;
  unknown50.x = position.x - radius;
  unknown50.y = position.y - radius;
  unknown50.z = position.z - radius;
  return treeWayPoint(resTable->unknown190.m_nvMhWayPointTree);
}

bool NvmshUtilColi::treeWayPoint(const _NvMhWayPointTree *tree) {
  if (!(tree->unknown00 < unknown50.x) && !(tree->unknown0c > unknown40.x) && !(tree->unknown08 < unknown50.z) && !(tree->unknown14 > unknown40.z) && !(tree->unknown04 < unknown50.y) &&
      !(tree->unknown10 > unknown40.y)) {
    const u16 *indices = unknown20->unknown20 + tree->unknown18;
    u32 count = tree->unknown1a;
    u32 childCount;
    if (count == 0) {
      childCount = tree->unknown1b;
    } else {
      int i = 0;
      do {
        if (checkWayPoint(*indices)) {
          return true;
        }
        i++;
        indices++;
      } while (i < (int)count);
      childCount = tree->unknown1b;
    }
    if (childCount != 0) {
      long i = 0;
      do {
        if (treeWayPoint(unknown20->m_nvMhWayPointTree + indices[i])) {
          return true;
        }
        i++;
      } while ((int)i < (int)childCount);
    }
  }
  return false;
}

bool NvmshUtilColi::checkWayPoint(int index) {
  if (unknown7c != -1 && unknown7c != index) {
    return false;
  }

  const unknown016 *table = unknown20->unknown08;
  u16 flags = table[index].unknown00;
  const unknown016 *entry = &table[index];
  f32 x1;
  f32 x2;
  f32 y1;
  f32 z1;
  f32 y2;
  f32 z2;
  if ((flags & 1) == 0) {
    x2 = entry->unknown10.x;
    if (x2 < unknown50.x) {
      return false;
    }
    x1 = entry->unknown04.x;
    if (x1 > unknown40.x) {
      return false;
    }
  } else {
    x1 = entry->unknown04.x;
    if (x1 < unknown50.x) {
      return false;
    }
    x2 = entry->unknown10.x;
    if (x2 > unknown40.x) {
      return false;
    }
  }
  if ((flags & 2) == 0) {
    y2 = entry->unknown10.y;
    if (y2 < unknown50.y) {
      return false;
    }
    y1 = entry->unknown04.y;
    if (y1 > unknown40.y) {
      return false;
    }
  } else {
    y1 = entry->unknown04.y;
    if (y1 < unknown50.y) {
      return false;
    }
    y2 = entry->unknown10.y;
    if (y2 > unknown40.y) {
      return false;
    }
  }
  if ((flags & 4) == 0) {
    z2 = entry->unknown10.z;
    if (z2 < unknown50.z) {
      return false;
    }
    z1 = entry->unknown04.z;
    if (z1 > unknown40.z) {
      return false;
    }
  } else {
    z1 = entry->unknown04.z;
    if (z1 < unknown50.z) {
      return false;
    }
    z2 = entry->unknown10.z;
    if (z2 > unknown40.z) {
      return false;
    }
  }

  mm::Vec3 hit;
  NvmshUtil::getPosCenterToLine(hit, m_nvmshColiResult->unknown00, mm::Vec3(x1, y1, z1), mm::Vec3(x2, y2, z2), 0.0f, 1.0f);
  mm::Vec3 offset = hit - m_nvmshColiResult->unknown00;
  if (unknown74 >= offset.unknown005(offset)) {
    m_nvmshColiResult->unknown9d = 1;
    m_nvmshColiResult->unknown70.unknown00 = index;
    m_nvmshColiResult->unknown70.unknown02 = 0xff;
    m_nvmshColiResult->unknown70.unknown03 = 0xff;
    m_nvmshColiResult->unknown84 = unknown74;
    m_nvmshColiResult->unknown8c = unknown74;
    m_nvmshColiResult->unknown20 = hit;
    m_nvmshColiResult->unknown9c = 0;
    return true;
  }
  return false;
}

void NvmshUtilColi::setupGrpInfo() {
  if (unknown84 != 0) {
    const _NaviCalcResTbl *resTable = m_nvmshColiResult->m_naviCalcResTbl;
    int width = resTable->unknown1b8->unknown00->unknown00;
    int index = unknown091(unknown10->unknown10->unknown08, width);
    u16 offset = resTable->unknown158[resTable->unknown150[index] * 2 - 1];
    unknown30 = resTable->unknown188 + offset;
    unknown28 = unknown10->unknown48;
  }
}

// Inferred role: reads the connect table of the current cell; original name unknown.
// Ruling 8: it repeats setupGrpInfo (0x71008f2a08) with the grid header read before the cell word, as the game's copies do: setupGrpInfo calling it differs in 1 row, and the call of setupGrpInfo in
// unknown056 changes testPointRadius and testPointRay.
static inline void unknown057(NvmshUtilColi *coli, const NvmshColiResult *result) {
  if (coli->unknown84 != 0) {
    const _NaviCalcResTbl *table = result->m_naviCalcResTbl;
    const unknown003 *header = table->unknown1b8;
    int index = unknown091(coli->unknown10->unknown10->unknown08, header->unknown00->unknown00);
    u16 offset = table->unknown158[table->unknown150[index] * 2 - 1];
    coli->unknown30 = table->unknown188 + offset;
    coli->unknown28 = coli->unknown10->unknown48;
  }
}

bool NvmshUtilColi::testOldMeshPointRay(NvmshColiResult *result, const _NaviStMeshId *meshId, bool flag) {
  m_nvmshColiResult = result;
  const _NaviCalcResTbl *resTable = result->m_naviCalcResTbl;
  const unknown003 *grid = resTable->unknown1b8;
  int x = meshId->unknown02 - static_cast<s16>(grid->unknown48);
  int y = meshId->unknown03 - (grid->unknown48 >> 16);
  if (y > 4 || x > 4 || (y | x) < 0) {
    return false;
  }
  int cellIndex = y * 5 + x;
  const NvmshResObj *cell = resTable->unknown08[cellIndex];
  if (cell == nullptr) {
    return false;
  }

  _NaviCalcResInfo *info = result->m_naviCalcResInfo;
  unknown10 = cell;
  unknown78 = -1;
  unknown057(this, result);
  if (flag) {
    if (unknown88 != 0) {
      const unknown001 *header = cell->unknown10;
      if (unknown38.unknown02 == header->unknown08.unknown00 && unknown38.unknown03 == header->unknown08.unknown02) {
        unknown78 = unknown38.unknown00;
      }
    }
    if (coliMeshRangeAddRay(meshId->unknown00)) {
      if (unknown8b != 0) {
        coliWayPoint(true);
      }
      return true;
    }
    unknown78 = -1;
  } else if (coliMeshPointRay(meshId->unknown00)) {
    if (unknown8b != 0) {
      coliWayPoint(true);
    }
    return true;
  }

  result->unknown9c = 0;
  u32 *visited = info->unknown18;
  memset(visited, 0, resTable->unknown138);
  _NaviClcMeshId *current = reinterpret_cast<_NaviClcMeshId *>(info->unknown30);
  _NaviClcMeshId *next = reinterpret_cast<_NaviClcMeshId *>(info->unknown38);
  const u16 start = static_cast<u8>(cellIndex);
  const u16 meshIndex = meshId->unknown00;
  int firstBit = resTable->unknownd0[start] + meshIndex;
  current[0].unknown04.unknown00 = meshIndex;
  current[0].unknown04.unknown02 = start;
  current[0].unknown08 = x;
  current[0].unknown09 = y;
  current[0].unknown0a = 0xff;
  visited[firstBit >> 5] |= 1 << (firstBit & 0x1f);
  int count = 1;
  for (int depth = 0; depth < 3; depth++) {
    int nextCount = 0;
    for (int i = 0; i < count; i++) {
      const _NaviClcMeshId &entry = current[i];
      const NvmshResObj *object = resTable->unknown08[entry.unknown04.unknown02];
      const unknown030 *mesh = object->unknown18 + entry.unknown04.unknown00;
      const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(object->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
      for (int e = 0; e < mesh->unknown00; e++, edge++) {
        if (e == entry.unknown0a) {
          continue;
        }
        u16 flags = edge->unknown02;
        if ((flags & 0x4000) == 0) {
          continue;
        }
        u16 index;
        u8 nextX;
        u8 nextY;
        if ((flags & 0x8000) == 0) {
          index = entry.unknown04.unknown02;
          nextX = entry.unknown08;
          nextY = entry.unknown09;
        } else {
          int dx;
          int dy;
          NvmshUtil::getConectDirXY(dx, dy, edge);
          int cellX = entry.unknown08 + dx;
          int cellY = entry.unknown09 + dy;
          const bool isInsideX = cellX <= 4 && (cellY | cellX) >= 0;
          if (cellY > 4 || !isInsideX) {
            continue;
          }
          index = static_cast<u8>(cellY) * 5 + static_cast<u8>(cellX);
          if (resTable->unknown08[index] == nullptr) {
            continue;
          }
          nextX = cellX;
          nextY = cellY;
        }

        int target = edge->unknown00;
        int bit = resTable->unknownd0[index] + target;
        if ((visited[bit >> 5] & (1 << (bit & 0x1f))) != 0) {
          continue;
        }
        unknown10 = resTable->unknown08[index];
        unknown057(this, m_nvmshColiResult);
        if (coliMeshPointRay(target)) {
          if (unknown8b != 0) {
            coliWayPoint(true);
          }
          return true;
        }
        const u16 from = edge->unknown02 & 7;
        _NaviClcMeshId &stored = next[nextCount++];
        stored.unknown04.unknown00 = target;
        stored.unknown04.unknown02 = index;
        stored.unknown08 = nextX;
        stored.unknown09 = nextY;
        stored.unknown0a = from;
      }
    }

    if (nextCount == 0) {
      return false;
    }
    _NaviClcMeshId *swap = current;
    current = next;
    next = swap;
    count = nextCount;
  }
  return false;
}

bool NvmshUtilColi::testWideAreaOldMeshPointRay(NvmshColiResult *result, const _NaviStMeshId *meshId) {
  m_nvmshColiResult = result;
  unknown78 = -1;
  const NvmshResObj *object = result->m_naviCalcResTbl->unknown140;
  if (object != nullptr) {
    s32 cell = result->m_naviCalcResTbl->unknown1b8->unknown4c;
    if (static_cast<s16>(cell) == meshId->unknown02 && (cell >> 16) == meshId->unknown03) {
      unknown10 = object;
      unknown057(this, result);
      if (coliMeshPointRay(meshId->unknown00)) {
        return true;
      }
    }
  }
  return false;
}

bool NvmshUtilColi::testPointWideArea(NvmshColiResult *result) {
  const _NaviCalcResTbl *resTable = result->m_naviCalcResTbl;
  if (resTable->unknown140 != nullptr) {
    m_nvmshColiResult = result;
    unknown78 = -1;
    const unknown003 *header = resTable->unknown1b8;
    f32 offsetX = result->unknown10.x - header->unknown00->unknown18;
    f32 offsetZ = result->unknown10.z - header->unknown00->unknown20;
    int x = static_cast<int>(offsetX * header->unknown44);
    int z = static_cast<int>(offsetZ * header->unknown44);
    int xMin = x - 1;
    int xMax = x + 1;
    int zMax = z + 1;
    int zMin = z - 1;
    int cell = static_cast<s16>(header->unknown4c);
    if (cell <= xMax && cell >= xMin) {
      cell = header->unknown4c >> 16;
      if (cell <= zMax && cell >= zMin) {
        unknown10 = resTable->unknown140;
        unknown00 = result->m_naviCalcResInfo->unknown18;
        unknown18 = unknown10->unknown10;
        if (unknown84 != 0) {
          const _NaviCalcResTbl *table = result->m_naviCalcResTbl;
          const unknown003 *grid = table->unknown1b8;
          int index = unknown091(unknown10->unknown10->unknown08, grid->unknown00->unknown00);
          u16 offset = table->unknown158[table->unknown150[index] * 2 - 1];
          unknown30 = table->unknown188 + offset;
          unknown28 = unknown10->unknown48;
        }
        int size = unknown10->unknown10->unknown2c;
        int padding = 0;
        if ((size & 0x1f) != 0) {
          padding = 0x20 - (size & 0x1f);
        }
        size += padding;
        memset(unknown00, 0, size);
        const NvmshColiResult *current = m_nvmshColiResult;
        if (result->unknown9c == 0) {
          unknown40 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown30.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
          unknown50 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown40.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
          return treePointRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
        }
        unknown40 = mm::Vec3(current->unknown30.x - unknown18->unknown18, current->unknown30.y - unknown18->unknown1c, current->unknown30.z - unknown18->unknown20);
        unknown50 = mm::Vec3(current->unknown40.x - unknown18->unknown18, current->unknown40.y - unknown18->unknown1c, current->unknown40.z - unknown18->unknown20);
        if (treeRadiusRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30))) {
          return true;
        }
        if (result->unknown90 != 0.0f) {
          padding = 0;
          if ((size & 0x1f) != 0) {
            padding = 0x20 - (size & 0x1f);
          }
          memset(unknown00, 0, padding + size);
          current = m_nvmshColiResult;
          unknown40 = mm::Vec3(current->unknown50.x - unknown18->unknown18, current->unknown50.y - unknown18->unknown1c, current->unknown50.z - unknown18->unknown20);
          unknown50 = mm::Vec3(current->unknown60.x - unknown18->unknown18, current->unknown60.y - unknown18->unknown1c, current->unknown60.z - unknown18->unknown20);
          return treeRangeRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
        }
      }
    }
  }
  return false;
}

// Inferred helper: the mesh tree walk shared by treePointRay, treeRadiusRay and treeRangeRay, which differ only in the mesh test; original name unknown.
template <bool (NvmshUtilColi::*Mesh)(int), bool (NvmshUtilColi::*Tree)(const _NvMhMeshTree *)> static inline bool unknown021(NvmshUtilColi *coli, const _NvMhMeshTree *tree) {
  const unknown001 *header = coli->unknown18;
  f32 scale = header->unknown24;
  if (scale * tree->unknown00 < coli->unknown50.x) {
    return false;
  }
  if (scale * tree->unknown06 > coli->unknown40.x) {
    return false;
  }
  if (scale * tree->unknown04 < coli->unknown50.z) {
    return false;
  }
  if (scale * tree->unknown0a > coli->unknown40.z) {
    return false;
  }
  if (scale * tree->unknown02 < coli->unknown50.y) {
    return false;
  }
  if (scale * tree->unknown08 > coli->unknown40.y) {
    return false;
  }

  const u16 *indices = reinterpret_cast<const u16 *>(coli->unknown10->unknown08 + (static_cast<u64>(tree->unknown0c) * 2 + header->unknown50));
  bool found = false;
  u32 count = tree->unknown0e;
  u32 childCount;
  if (count == 0) {
    childCount = tree->unknown0f;
  } else {
    int i = 0;
    do {
      u32 index = *indices;
      if ((coli->unknown00[index >> 5] & (1u << (index & 0x1f))) == 0) {
        found |= (coli->*Mesh)(index);
        index = *indices;
        coli->unknown00[index >> 5] |= 1u << (index & 0x1f);
      }
      i++;
      indices++;
    } while (i < static_cast<int>(count));
    childCount = tree->unknown0f;
  }
  if (childCount != 0) {
    int i = 0;
    do {
      found |= (coli->*Tree)(reinterpret_cast<const _NvMhMeshTree *>(coli->unknown10->unknown30) + *indices++);
      i++;
    } while (i < static_cast<int>(childCount));
  }
  return found;
}

// Inferred role: makes the mesh resource of a cell current and clears the bit table of its meshes; original name unknown.
// Ruling 8: the rounding of the size stays here (as a helper of its own testPointRadius differs, 512 instructions, 6 blocks), and the two corners which its callers build afterwards stay written out
// (a helper for the difference, taking a point or three floats, keeps 512 and 161 instructions with 25 and 11 other rows).
static inline void unknown056(NvmshUtilColi *coli, const NvmshResObj *cell) {
  coli->unknown10 = cell;
  coli->unknown18 = cell->unknown10;
  unknown057(coli, coli->m_nvmshColiResult);
  int size = coli->unknown10->unknown10->unknown2c;
  int padding = 0;
  if ((size & 0x1f) != 0) {
    padding = 0x20 - (size & 0x1f);
  }
  memset(coli->unknown00, 0, padding + size);
}

bool NvmshUtilColi::testPointRadius(NvmshColiResult *result) {
  m_nvmshColiResult = result;
  const _NaviCalcResTbl *resTable = result->m_naviCalcResTbl;
  const unknown003 *grid = resTable->unknown1b8;
  if (result->unknown9c == 0) {
    if (grid->unknown20.x < result->unknown10.x) {
      return false;
    }
    if (grid->unknown30.x > result->unknown10.x) {
      return false;
    }
    if (grid->unknown20.z < result->unknown10.z) {
      return false;
    }
    if (grid->unknown30.z > result->unknown10.z) {
      return false;
    }
  } else {
    if (grid->unknown20.x < result->unknown40.x) {
      return false;
    }
    if (grid->unknown30.x > result->unknown30.x) {
      return false;
    }
    if (grid->unknown20.z < result->unknown40.z) {
      return false;
    }
    if (grid->unknown30.z > result->unknown30.z) {
      return false;
    }
  }

  f32 x = (result->unknown10.x - grid->unknown30.x) * grid->unknown44;
  f32 z = (result->unknown10.z - grid->unknown30.z) * grid->unknown44;
  int cellX = static_cast<int>(x);
  int cellZ = static_cast<int>(z);
  unknown00 = result->m_naviCalcResInfo->unknown18;
  unknown78 = -1;
  int beginX = cellX - 1;
  if (cellX <= 0) {
    beginX = 0;
  }
  int beginZ = cellZ - 1;
  if (cellZ <= 0) {
    beginZ = 0;
  }
  int endX = cellX + 1;
  if (cellX > 3) {
    endX = 5;
  }
  int endZ = cellZ + 1;
  if (cellZ > 3) {
    endZ = 5;
  }

  bool found = false;
  if (result->unknown9c != 0) {
    for (int cz = beginZ; cz < endZ; cz++) {
      f32 minZ = cz * grid->unknown40 + grid->unknown30.z;
      f32 maxZ = grid->unknown40 + minZ;
      for (int cx = beginX; cx < endX; cx++) {
        f32 minX = cx * grid->unknown40 + grid->unknown30.x;
        const NvmshResObj *cell;
        if (!(grid->unknown40 + minX < result->unknown40.x) && !(minX > result->unknown30.x) && !(maxZ < result->unknown40.z) && !(minZ > result->unknown30.z) &&
            (cell = resTable->unknown08[cz * 5 + cx]) != nullptr) {
          unknown056(this, cell);
          const NvmshColiResult *current = m_nvmshColiResult;
          unknown40 = mm::Vec3(current->unknown30.x - unknown18->unknown18, current->unknown30.y - unknown18->unknown1c, current->unknown30.z - unknown18->unknown20);
          unknown50 = mm::Vec3(current->unknown40.x - unknown18->unknown18, current->unknown40.y - unknown18->unknown1c, current->unknown40.z - unknown18->unknown20);
          if (unknown88 != 0 && unknown38.unknown02 == unknown18->unknown08.unknown00 && unknown38.unknown03 == unknown18->unknown08.unknown02) {
            unknown78 = unknown38.unknown00;
          }
          found |= treeRadiusRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
          unknown78 = -1;
        }
      }
    }
  } else if (x >= 0.0f && z >= 0.0f) {
    if (x < 5.0f && z < 5.0f) {
      const NvmshResObj *cell = resTable->unknown08[cellZ * 5 + cellX];
      if (cell != nullptr) {
        unknown056(this, cell);
        const NvmshColiResult *current = m_nvmshColiResult;
        unknown40 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown30.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
        unknown50 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown40.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
        found = treePointRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
      }
    }
  }

  if (!found && result->unknown90 != 0.0f) {
    for (int cz = beginZ; cz < endZ; cz++) {
      f32 minZ = cz * grid->unknown40 + grid->unknown30.z;
      f32 maxZ = grid->unknown40 + minZ;
      for (int cx = beginX; cx < endX; cx++) {
        f32 minX = cx * grid->unknown40 + grid->unknown30.x;
        const NvmshResObj *cell;
        if (!(grid->unknown40 + minX < result->unknown60.x) && !(minX > result->unknown50.x) && !(maxZ < result->unknown60.z) && !(minZ > result->unknown50.z) &&
            (cell = resTable->unknown08[cz * 5 + cx]) != nullptr) {
          unknown056(this, cell);
          const NvmshColiResult *current = m_nvmshColiResult;
          unknown40 = mm::Vec3(current->unknown50.x - unknown18->unknown18, current->unknown50.y - unknown18->unknown1c, current->unknown50.z - unknown18->unknown20);
          unknown50 = mm::Vec3(current->unknown60.x - unknown18->unknown18, current->unknown60.y - unknown18->unknown1c, current->unknown60.z - unknown18->unknown20);
          if (unknown88 != 0 && unknown38.unknown02 == unknown18->unknown08.unknown00 && unknown38.unknown03 == unknown18->unknown08.unknown02) {
            unknown78 = unknown38.unknown00;
          }
          found |= treeRangeRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
          unknown78 = -1;
        }
      }
    }
  }

  if (unknown8b != 0) {
    found |= coliWayPoint(found);
  }
  return found;
}

bool NvmshUtilColi::testPointRay(NvmshColiResult *result) {
  m_nvmshColiResult = result;
  const _NaviCalcResTbl *resTable = result->m_naviCalcResTbl;
  const unknown003 *grid = resTable->unknown1b8;
  const mm::Vec3 &point = result->unknown10;
  if (grid->unknown20.x < point.x) {
    return false;
  }
  if (grid->unknown30.x > point.x) {
    return false;
  }
  if (grid->unknown20.z < point.z) {
    return false;
  }
  if (grid->unknown30.z > point.z) {
    return false;
  }

  bool found = false;
  f32 x = (point.x - grid->unknown30.x) * grid->unknown44;
  f32 z = (point.z - grid->unknown30.z) * grid->unknown44;
  unknown00 = result->m_naviCalcResInfo->unknown18;
  unknown78 = -1;
  if (x >= 0.0f && z >= 0.0f) {
    if (x < 5.0f && z < 5.0f) {
      const NvmshResObj *cell = resTable->unknown08[static_cast<int>(x) + static_cast<int>(z) * 5];
      if (cell != nullptr) {
        unknown056(this, cell);
        const NvmshColiResult *current = m_nvmshColiResult;
        unknown40 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown30.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
        unknown50 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown40.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
        found = treePointRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
      }
    }
  }

  if (unknown8b != 0) {
    found |= coliWayPoint(found);
  }
  return found;
}

// Inferred role: select a polygon for a ray test and get its vertex tables; original name unknown.
static inline bool unknown101(const NvmshUtilColi *coli, int index, const unknown030 *&mesh, int &count, const unknown033 *&vertices, const u16 *&indices) {
  mesh = &coli->unknown10->unknown18[index];
  if ((coli->m_attr & mesh->unknown01) != 0 || (coli->unknown84 != 0 && coli->unknown84 != coli->unknown30[coli->unknown28[index]])) {
    return false;
  }
  count = mesh->unknown00;
  vertices = coli->unknown10->unknown20;
  indices = reinterpret_cast<const u16 *>(coli->unknown10->unknown08 + mesh->unknown04);
  return true;
}

// Inferred role: accept a hit inside the triangle formed by the polygon's first vertex and the next two indices; original name unknown.
static inline bool unknown100(NvmshUtilColi *coli, int index, const u16 *indices, f32 x, f32 z, f32 dx, f32 dz, f32 height, f32 diff) {
  const NvmshResObj *object = coli->unknown10;
  mm::Vec3 d1 = unknown034(object->unknown10, object->unknown20[indices[1]]);
  mm::Vec3 d2 = unknown034(object->unknown10, object->unknown20[indices[2]]);
  f32 ax = d1.x - x;
  f32 az = d1.z - z;
  f32 bx = d2.x - x;
  f32 bz = d2.z - z;
  f32 c01 = dz * ax - dx * az;
  f32 c12 = az * bx - ax * bz;
  if (c01 * c12 < 0.0f) {
    return false;
  }
  f32 c20 = bz * dx - bx * dz;
  if (c01 * c20 < 0.0f || c12 * c20 < 0.0f) {
    return false;
  }

  coli->m_nvmshColiResult->unknown70.unknown00 = index;
  coli->m_nvmshColiResult->unknown70.unknown02 = coli->unknown10->unknown10->unknown08.unknown00;
  coli->m_nvmshColiResult->unknown70.unknown03 = coli->unknown10->unknown10->unknown08.unknown02;
  coli->m_nvmshColiResult->unknown84 = fabsf(diff);
  coli->m_nvmshColiResult->unknown20 = mm::Vec3(x, height, z);
  coli->m_nvmshColiResult->unknown9c = 0;
  return true;
}

bool NvmshUtilColi::coliMeshPointRay(int index) {
  const NvmshResObj *object = unknown10;
  const unknown030 *mesh;
  int count;
  const unknown033 *vertices;
  const u16 *indices;
  if (!unknown101(this, index, mesh, count, vertices, indices)) {
    return false;
  }
  const unknown099 *planes = object->unknown28;
  const unknown001 *header = object->unknown10;
  const mm::Vec3 base = unknown034(header, vertices[indices[0]]);
  const mm::Vec3 &point = m_nvmshColiResult->unknown10;
  f32 x = point.x;
  f32 dx = base.x - x;
  f32 z = point.z;
  f32 dz = base.z - z;
  for (s64 i = 0; i < count - 2; i++) {
    const unknown099 &plane = planes[indices[count + i]];
    f32 height = base.y + (plane.unknown00 * dx + plane.unknown04 * dz);
    f32 diff = height - m_nvmshColiResult->unknown74;
    if (diff >= m_nvmshColiResult->unknown7c && diff <= m_nvmshColiResult->unknown78 && fabsf(diff) < m_nvmshColiResult->unknown84) {
      if (unknown100(this, index, indices + i, x, z, dx, dz, height, diff)) {
        return true;
      }
    }
  }
  return false;
}

bool NvmshUtilColi::coliMeshRangeRay(int index) {
  if (unknown78 != index) {
    return false;
  }

  const NvmshResObj *object = unknown10;
  const unknown030 *mesh;
  int count;
  const unknown033 *vertices;
  const u16 *indices;
  if (!unknown101(this, index, mesh, count, vertices, indices)) {
    return false;
  }
  const unknown001 *header = object->unknown10;
  const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(object->unknown08 + (mesh->unknown04 + count * 4 - 4));
  for (int e = 0; e < count; e++, edge++) {
    if ((edge->unknown02 & 0x4000) != 0) {
      continue;
    }

    mm::Vec3 begin = unknown034(header, vertices[indices[e]]);
    mm::Vec3 end = unknown034(header, vertices[indices[(e + 1) % count]]);
    mm::Vec3 closest;
    NvmshUtil::getPosCenterToXZLine(closest, m_nvmshColiResult->unknown00, begin, end, 0.0f, 1.0f);
    mm::Vec3 offset = closest - m_nvmshColiResult->unknown00;
    f32 distanceXZ = offset.x * offset.x + offset.z * offset.z;
    if (unknown89 != 0 && distanceXZ > 0.01f) {
      mm::Vec3 normal = offset;
      normal.unknown001();
      if (unknown60.unknown005(normal) <= 0.2f) {
        continue;
      }
    }

    if (m_nvmshColiResult->unknown94 >= distanceXZ) {
      m_nvmshColiResult->unknown94 = distanceXZ;
      m_nvmshColiResult->unknown70.unknown00 = index;
      m_nvmshColiResult->unknown70.unknown02 = unknown10->unknown10->unknown08.unknown00;
      m_nvmshColiResult->unknown70.unknown03 = unknown10->unknown10->unknown08.unknown02;
      m_nvmshColiResult->unknown20 = closest;
      m_nvmshColiResult->unknown98 = e;
      m_nvmshColiResult->unknown9c = 1;
      return true;
    }
  }
  return false;
}

bool NvmshUtilColi::treePointRay(const _NvMhMeshTree *tree) { return unknown021<&NvmshUtilColi::coliMeshPointRay, &NvmshUtilColi::treePointRay>(this, tree); }

// Ruling 8: coliMeshRangeAddRay (0x71008f3278) repeats the triangle loop of coliMeshPointRay before testing edges. Calling it gives 264 instructions instead of 371; a shared loop helper
// gives 273 and 30 instead of 371 and 137. The s64 loop index gives the game's add x14, x24, x21, lsl #1 at 0x71008f3348 (int gives w21, uxtw #1).
bool NvmshUtilColi::coliMeshRangeAddRay(int index) {
  const NvmshResObj *object = unknown10;
  const unknown030 *mesh;
  int count;
  const unknown033 *vertices;
  const u16 *indices;
  if (!unknown101(this, index, mesh, count, vertices, indices)) {
    return false;
  }
  const unknown033 &firstVertex = vertices[indices[0]];
  const unknown001 *header = object->unknown10;
  const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(object->unknown08 + (mesh->unknown04 + count * 4 - 4));
  {
    const unknown099 *planes = object->unknown28;
    const mm::Vec3 base = unknown034(header, firstVertex);
    const mm::Vec3 &point = m_nvmshColiResult->unknown10;
    f32 x = point.x;
    f32 dx = base.x - x;
    f32 z = point.z;
    f32 dz = base.z - z;
    for (s64 i = 0; i < count - 2; i++) {
      const unknown099 &plane = planes[indices[count + i]];
      f32 height = base.y + (plane.unknown00 * dx + plane.unknown04 * dz);
      f32 diff = height - m_nvmshColiResult->unknown74;
      if (diff >= m_nvmshColiResult->unknown7c && diff <= m_nvmshColiResult->unknown78 && fabsf(diff) < m_nvmshColiResult->unknown84) {
        if (unknown100(this, index, indices + i, x, z, dx, dz, height, diff)) {
          return true;
        }
      }
    }
  }

  if (unknown78 == index) {
    return false;
  }
  for (int e = 0; e < count; e++, edge++) {
    if ((edge->unknown02 & 0x4000) != 0) {
      continue;
    }

    mm::Vec3 begin = unknown034(header, vertices[indices[e]]);
    mm::Vec3 end = unknown034(header, vertices[indices[(e + 1) % count]]);
    mm::Vec3 closest;
    NvmshUtil::getPosCenterToXZLine(closest, m_nvmshColiResult->unknown00, begin, end, 0.0f, 1.0f);
    mm::Vec3 offset = closest - m_nvmshColiResult->unknown00;
    f32 distanceXZ = offset.x * offset.x + offset.z * offset.z;
    if (unknown89 != 0 && distanceXZ > 0.01f) {
      mm::Vec3 normal = offset;
      normal.unknown001();
      if (unknown60.unknown005(normal) <= 0.2f) {
        continue;
      }
    }

    if (m_nvmshColiResult->unknown8c >= distanceXZ) {
      f32 difference = closest.y - m_nvmshColiResult->unknown74;
      if (difference >= m_nvmshColiResult->unknown7c && difference <= m_nvmshColiResult->unknown78) {
        f32 distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
        if (distance < m_nvmshColiResult->unknown84) {
          m_nvmshColiResult->unknown70.unknown00 = index;
          m_nvmshColiResult->unknown70.unknown02 = unknown10->unknown10->unknown08.unknown00;
          m_nvmshColiResult->unknown70.unknown03 = unknown10->unknown10->unknown08.unknown02;
          m_nvmshColiResult->unknown84 = distance;
          m_nvmshColiResult->unknown8c = distanceXZ;
          m_nvmshColiResult->unknown20 = closest;
          m_nvmshColiResult->unknown98 = e;
          m_nvmshColiResult->unknown9c = 1;
          return true;
        }
      }
    }
  }
  return false;
}

bool NvmshUtilColi::treeRadiusRay(const _NvMhMeshTree *tree) { return unknown021<&NvmshUtilColi::coliMeshRangeAddRay, &NvmshUtilColi::treeRadiusRay>(this, tree); }

bool NvmshUtilColi::treeRangeRay(const _NvMhMeshTree *tree) { return unknown021<&NvmshUtilColi::coliMeshRangeRay, &NvmshUtilColi::treeRangeRay>(this, tree); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// First entry of the search of testMeshVectorRay (0x71008f1954): a mesh and the edge not to cross. Written in place it keeps 229 instructions with 4 differing rows at best (all orders of the four
// stores, over 1500 variants); the loop of the same function does not use it, which gives 228.
static inline void startMeshList(s16 &skip, _NaviStMeshId &id, u8 x, u8 y, u16 meshIndex, s16 edge) {
  id.unknown00 = meshIndex;
  id.unknown02 = x;
  id.unknown03 = y;
  skip = edge;
}

int NvmshUtilColi::testMeshVectorRay(mm::Vec3 &result, NvmshColiResult *coliResult, const _NaviStMeshId &meshId, const mm::Vec3 &begin, const mm::Vec3 &end) {
  const _NaviCalcResTbl *resTable = coliResult->m_naviCalcResTbl;
  const unknown003 *grid = resTable->unknown1b8;
  int x = meshId.unknown02 - static_cast<s16>(grid->unknown48);
  const int originY = grid->unknown48 >> 16;
  int y = meshId.unknown03 - static_cast<s16>(originY);
  if (y <= 4 && x <= 4 && (y | x) >= 0) {
    if (resTable->unknown08[y * 5 + x] == nullptr) {
      return 0;
    }

    mm::Vec3 direction = end - begin;
    _NaviStMeshId idsA[8];
    _NaviStMeshId idsB[8];
    s16 skipsA[8];
    s16 skipsB[8];
    startMeshList(skipsA[0], idsA[0], meshId.unknown02 - static_cast<s16>(grid->unknown48), meshId.unknown03 - static_cast<u16>(originY), meshId.unknown00, -1);
    int count = 1;
    _NaviStMeshId *current = idsA;
    _NaviStMeshId *next = idsB;
    s16 *currentSkips = skipsA;
    s16 *nextSkips = skipsB;
    mm::Vec3 first;
    mm::Vec3 second;
    int dx;
    int dy;
    _NaviStMeshId nextId;
    for (int depth = 0; depth < 1000; depth++) {
      int nextCount = 0;
      for (int i = 0; i < count; i++) {
        const _NaviStMeshId &id = current[i];
        const NvmshResObj *cell = resTable->unknown08[id.unknown03 * 5 + id.unknown02];
        const unknown030 *mesh = cell->unknown18 + id.unknown00;
        const u16 *indices = reinterpret_cast<const u16 *>(cell->unknown08 + mesh->unknown04);
        const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(cell->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
        const unknown001 *header = cell->unknown10;
        const unknown033 *vertices = cell->unknown20;
        int skip = currentSkips[i];
        for (int e = 0; e < mesh->unknown00; e++, edge++) {
          if (skip == e) {
            continue;
          }

          first = unknown034(header, vertices[indices[e]]);
          second = unknown034(header, vertices[indices[(e + 1) % mesh->unknown00]]);
          if (!NvmshUtil::getSubLineToLine(result, begin, direction, first, second)) {
            continue;
          }

          u16 flags = edge->unknown02;
          if ((flags & 0x4000) == 0) {
            return 1;
          }

          if ((flags & 0x8000) != 0) {
            NvmshUtil::getConectDirXY(dx, dy, edge);
            int cellX = id.unknown00_037.unknown02 + dx;
            int cellY = id.unknown00_037.unknown03 + dy;
            if (cellY > 4) {
              return 1;
            }
            if (cellX > 4) {
              return 1;
            }
            if ((cellY | cellX) < 0) {
              return 1;
            }
            if (resTable->unknown08[cellY * 5 + cellX] == nullptr) {
              return 1;
            }
            nextId.unknown02 = cellX;
            nextId.unknown03 = cellY;
          } else {
            nextId.unknown00_u32 = id.unknown00_u32;
          }

          u16 neighbor = edge->unknown00;
          next[nextCount].unknown02 = nextId.unknown02;
          next[nextCount].unknown03 = nextId.unknown03;
          next[nextCount].unknown00 = neighbor;
          nextSkips[nextCount] = edge->unknown02 & 7;
          if (++nextCount >= 8) {
            i = count;
            break;
          }
        }
      }

      if (nextCount == 0) {
        return 2;
      }

      _NaviStMeshId *ids = current;
      current = next;
      next = ids;
      s16 *skips = currentSkips;
      currentSkips = nextSkips;
      nextSkips = skips;
      count = nextCount;
    }
    return 0;
  }
  return 0;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: start values of the search. User: NvmshUtilSeach::calcAStar (0x71008f601c). The game loads 2 (count) before 15 (found.unknown0a) and tests depth before
// count: clang does both only when found, count and depth leave the function by address before inlining. With the three values written in place the constants are exchanged
// (2 of 947 instructions) for every order of the declarations; count alone by reference gives 946.
static inline void initSeach(_NaviClcMeshId &found, int &count, int &depth) {
  found.unknown0a = 15;
  count = 0;
  depth = 1;
}

bool NvmshUtilSeach::calcAStar() {
  unknown10 = unknown00->unknown20;
  unknown18 = unknown00->unknown28;
  unknown20 = unknown10->unknown1b8;
  unknown28 = unknown18->unknown18;
  unknown30 = unknown18->unknown20;
  memset(unknown28, 0, unknown10->unknown138);
  _NaviClcMeshId *next = reinterpret_cast<_NaviClcMeshId *>(unknown18->unknown38);
  _NaviClcMeshId *current = reinterpret_cast<_NaviClcMeshId *>(unknown18->unknown30);
  _NaviClcMeshId found;
  int count;
  int depth;
  initSeach(found, count, depth);
  for (; count < 2; count++) {
    const _NaviStMeshId id = (&unknown00->unknown4c)[count];
    u8 x = id.unknown00_037.unknown02 - unknown20->unknown48;
    u8 y = id.unknown00_037.unknown03 - (unknown20->unknown48 >> 16);
    u16 cell = y * 5 + x;
    u32 bit = unknown10->unknownd0[cell] + id.unknown00;
    current[count].unknown08 = x;
    current[count].unknown04.unknown00 = id.unknown00;
    current[count].unknown04.unknown02 = cell;
    current[count].unknown09 = y;
    current[count].unknown0a = 14 + count;
    current[count].unknown00 = bit;
    unknown28[bit >> 5] |= 1 << (bit & 0x1f);
    unknown30[bit] = count == 0 ? 1 : 0x8001;
  }
  unknown38 = 10000;
  unknown12c = 0;
  bool isAllowed = true;
  if (unknown08 != 0) {
    const NvmshResObj *object = unknown10->unknown08[current[0].unknown04.unknown02];
    isAllowed = object->unknown18[current[0].unknown04.unknown00].unknown01 & 1;
  }

  for (; count != 0; depth++) {
    if (depth > 120) {
      break;
    }
    int nextCount = 0;
    int sides = 0;
    for (int i = 0; i < count; i++) {
      _NaviClcMeshId &entry = current[i];
      u16 state = entry.unknown0a;
      int from = state & 0xf;
      if ((state & 0xfff0) != 0 && from != 13) {
        entry.unknown0a = state - 0x10;
        next[nextCount++] = entry;
        int bit = unknown10->unknownd0[entry.unknown04.unknown02] + entry.unknown04.unknown00;
        sides |= static_cast<s16>(unknown30[bit]) >= 0 ? 2 : 1;
        continue;
      }

      const NvmshResObj *object = unknown10->unknown08[entry.unknown04.unknown02];
      const unknown030 *mesh = object->unknown18 + entry.unknown04.unknown00;
      const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(object->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
      const u8 *weights = reinterpret_cast<const u8 *>(edge + mesh->unknown00);
      for (int e = 0; e < mesh->unknown00; e++, edge++) {
        if (from == e) {
          continue;
        }
        u16 flags = edge->unknown02;
        if ((flags & 0x4000) == 0) {
          continue;
        }
        if ((flags & 0x8000) != 0) {
          int dx;
          int dy;
          NvmshUtil::getConectDirXY(dx, dy, edge);
          int cellX = entry.unknown08 + dx;
          int cellY = entry.unknown09 + dy;
          // As one condition 924 instructions of 947 fall in place, here and in the walk of the way points below.
          const bool isOut = cellX > 4 || (cellY | cellX) < 0;
          if (cellY > 4 || isOut) {
            continue;
          }
          found.unknown08 = cellX;
          found.unknown09 = cellY;
          if (unknown10->unknown08[found.unknown09 * 5 + found.unknown08] == nullptr) {
            continue;
          }
          found.unknown04.unknown02 = found.unknown09 * 5 + found.unknown08;
        } else {
          found.unknown04.unknown02 = entry.unknown04.unknown02;
          found.unknown08 = entry.unknown08;
          found.unknown09 = entry.unknown09;
        }

        found.unknown04.unknown00 = edge->unknown00;
        int bit = unknown10->unknownd0[found.unknown04.unknown02] + found.unknown04.unknown00;
        if ((unknown28[bit >> 5] & (1 << (bit & 0x1f))) != 0) {
          u16 other = unknown30[bit];
          if (static_cast<s16>(other) >= 0 && static_cast<s16>(unknown30[entry.unknown00]) < 0) {
            if (stockEndGoalResult(found, entry, bit)) {
              unknown38 = 0;
              i = count;
              break;
            }
          } else if (static_cast<s16>(other) < 0 && static_cast<s16>(unknown30[entry.unknown00]) >= 0) {
            if (stockFastGoalResult(found, entry, bit)) {
              unknown38 = 0;
              i = count;
              break;
            }
          } else if ((other & 0x7fff) > (unknown30[entry.unknown00] & 0x7fff)) {
            u16 own = unknown30[entry.unknown00];
            int weight;
            if (from >= 14) {
              const mm::Vec3 &start = (&unknown00->unknown00)[from - 14];
              const u16 *indices = reinterpret_cast<const u16 *>(object->unknown08 + mesh->unknown04);
              int nextEdge = (e + 1) % mesh->unknown00;
              mm::Vec3 first = unknown034(object->unknown10, object->unknown20[indices[e]]);
              mm::Vec3 second = unknown034(object->unknown10, object->unknown20[indices[nextEdge]]);
              mm::Vec3 offset = (first + second) * 0.5f - start;
              weight = static_cast<int>(offset.unknown007() * 4.0f) + 1;
            } else if (from == 13) {
              weight = 2;
            } else {
              weight = weights[NvmshUtil::NAVI_UTIL_ADJTBL[mesh->unknown00 - 3][mesh->unknown00 * from + e]];
            }
            if ((other & 0x7fff) > weight + (own & 0x7fff)) {
              unknown30[bit] = ((unknown30[entry.unknown00] & 0x8000) | (own & 0x7fff)) + weight;
            }
          }
        } else {
          found.unknown0a = flags & 7;
          // Ruling 8, measured: the cost of the edge, as above. In a function it is not inlined (759 instructions against 947); with only the vertex part in one: 950.
          int weight;
          if (from >= 14) {
            const mm::Vec3 &start = (&unknown00->unknown00)[from - 14];
            const u16 *indices = reinterpret_cast<const u16 *>(object->unknown08 + mesh->unknown04);
            int nextEdge = (e + 1) % mesh->unknown00;
            mm::Vec3 first = unknown034(object->unknown10, object->unknown20[indices[e]]);
            mm::Vec3 second = unknown034(object->unknown10, object->unknown20[indices[nextEdge]]);
            mm::Vec3 offset = (first + second) * 0.5f - start;
            weight = static_cast<int>(offset.unknown007() * 4.0f) + 1;
          } else if (from == 13) {
            weight = 2;
          } else {
            weight = weights[NvmshUtil::NAVI_UTIL_ADJTBL[mesh->unknown00 - 3][mesh->unknown00 * from + e]];
          }
          if (!isAllowed && (unknown10->unknown08[found.unknown04.unknown02]->unknown18[found.unknown04.unknown00].unknown01 & 1) != 0) {
            weight += 200;
            if ((mesh->unknown01 & 1) != 0) {
              found.unknown0a |= 0x50;
            } else {
              found.unknown0a |= 0xf0;
            }
          }
          unknown30[bit] = unknown30[entry.unknown00] + weight;
          unknown28[bit >> 5] |= 1 << (bit & 0x1f);
          found.unknown00 = bit;
          next[nextCount++] = found;
          sides |= static_cast<s16>(unknown30[bit]) >= 0 ? 2 : 1;
        }
      }

      if (unknown09 != 0 && (mesh->unknown01 & 0x20) != 0) {
        const struct unknown031 *list = object->unknown38 + mesh->unknown02;
        int skip = from == 13 ? state >> 4 : -1;
        const unknown032 *point = object->unknown40 + list->unknown02;
        for (int k = 0; k < list->unknown00; k++, point++) {
          if (skip == point->unknown02) {
            continue;
          }
          const unknown007 *pair = unknown10->unknown190.unknown10 + point->unknown02;
          const unknown029 *connect = (point->unknown00 & 1) == 0 ? &pair->unknown00[0] : &pair->unknown00[1];
          int cellX = connect->unknown00 - static_cast<s16>(unknown20->unknown48);
          int cellY = connect->unknown01 - (unknown20->unknown48 >> 16);
          const bool isOut = cellX > 4 || (cellY | cellX) < 0;
          if (cellY > 4 || isOut) {
            continue;
          }
          found.unknown08 = cellX;
          found.unknown09 = cellY;
          found.unknown04.unknown02 = found.unknown08 + found.unknown09 * 5;
          if (unknown10->unknown08[found.unknown04.unknown02] == nullptr) {
            continue;
          }
          found.unknown04.unknown00 = connect->unknown02;
          int bit = unknown10->unknownd0[found.unknown04.unknown02] + found.unknown04.unknown00;
          if ((unknown28[bit >> 5] & (1 << (bit & 0x1f))) != 0) {
            u16 other = unknown30[bit];
            if (static_cast<s16>(other) >= 0 && static_cast<s16>(unknown30[entry.unknown00]) < 0) {
              if (stockEndGoalResult(found, entry, bit)) {
                unknown38 = 0;
                i = count;
                break;
              }
            } else if (static_cast<s16>(other) < 0 && static_cast<s16>(unknown30[entry.unknown00]) >= 0) {
              if (stockFastGoalResult(found, entry, bit)) {
                unknown38 = 0;
                i = count;
                break;
              }
            } else if ((other & 0x7fff) > (unknown30[entry.unknown00] & 0x7fff) && (other & 0x7fff) > (unknown30[entry.unknown00] & 0x7fff) + 2) {
              unknown30[bit] = unknown30[entry.unknown00] + 2;
            }
          } else {
            found.unknown0a = 13 | (point->unknown02 << 4);
            unknown30[bit] = unknown30[entry.unknown00] + 2;
            unknown28[bit >> 5] |= 1 << (bit & 0x1f);
            found.unknown00 = bit;
            next[nextCount++] = found;
            sides |= static_cast<s16>(unknown30[bit]) >= 0 ? 2 : 1;
          }
        }
      }
    }

    count = nextCount;
    int goalCount = unknown12c;
    if (--unknown38 <= 0) {
      break;
    }
    if (sides != 3 && goalCount == 0) {
      return false;
    }
    _NaviClcMeshId *swap = current;
    current = next;
    next = swap;
  }

  if (unknown12c == 0) {
    return false;
  }
  int best = 0;
  int bestCost = 1000000;
  for (int k = 0; k < unknown12c; k++) {
    int total = (unknown30[unknown3c[k].unknown00.unknown00] & 0x7fff) + (unknown30[unknown3c[k].unknown0c.unknown00] & 0x7fff);
    if (total < bestCost) {
      bestCost = total;
      best = k;
    }
  }
  return stockResult(&unknown3c[best].unknown00, &unknown3c[best].unknown0c);
}

bool NvmshUtilColi::testMeshVectorRay(const _NaviCalcResTbl *resTable, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, const mm::Vec3 &beginPos, const mm::Vec3 &endPos) {
  const unknown003 *grid = resTable->unknown1b8;
  int x = beginId.unknown02 - grid->unknown48_s16.unknown00;
  int y = beginId.unknown03 - grid->unknown48_s16.unknown02;
  const bool isOutside = x > 4 || (y | x) < 0;
  if (y > 4 || isOutside) {
    return false;
  }
  if (resTable->unknown08[y * 5 + x] == nullptr) {
    return false;
  }

  mm::Vec3 direction = endPos - beginPos;
  _NaviStMeshId idsA[16];
  _NaviStMeshId idsB[16];
  s16 skipsA[16];
  s16 skipsB[16];
  const u8 cellX0 = beginId.unknown02 - grid->unknown48_s16.unknown00;
  const u8 cellY0 = beginId.unknown03 - grid->unknown48_s16.unknown02;
  idsA[0].unknown00 = beginId.unknown00;
  idsA[0].unknown02 = cellX0;
  idsA[0].unknown03 = cellY0;
  skipsA[0] = -1;
  int count = 1;
  _NaviStMeshId *current = idsA;
  _NaviStMeshId *next = idsB;
  s16 *currentSkips = skipsA;
  s16 *nextSkips = skipsB;
  int dx;
  int dy;
  _NaviStMeshId nextId;
  for (int depth = 0; depth < 1000; depth++) {
    int nextCount = 0;
    int i;
    for (i = 0; i < count; i++) {
      const _NaviStMeshId &id = current[i];
      const NvmshResObj *cell = resTable->unknown08[id.unknown03 * 5 + id.unknown02];
      const unknown030 *mesh = cell->unknown18 + id.unknown00;
      const unknown001 *header = cell->unknown10;
      const unknown033 *vertices = cell->unknown20;
      const u16 *indices = reinterpret_cast<const u16 *>(cell->unknown08 + mesh->unknown04);
      const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(cell->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
      bool found = false;
      int skip = currentSkips[i];
      // Declared before the loop, not in it: otherwise i and nextCount take each other's register.
      int e = 0;
      for (; e < mesh->unknown00; e++, edge++) {
        if (skip == e) {
          continue;
        }

        mm::Vec3 begin = unknown034(header, vertices[indices[e]]);
        mm::Vec3 end = unknown034(header, vertices[indices[(e + 1) % mesh->unknown00]]);
        if (!NvmshUtil::getSubLineToLine(beginPos, direction, begin, end)) {
          continue;
        }

        u16 flags = edge->unknown02;
        if ((flags & 0x4000) == 0) {
          return false;
        }

        if ((flags & 0x8000) != 0) {
          NvmshUtil::getConectDirXY(dx, dy, edge);
          int cellX = id.unknown00_037.unknown02 + dx;
          int cellY = id.unknown03 + dy;
          const bool isOut = cellX > 4 || (cellY | cellX) < 0;
          if (cellY > 4 || isOut) {
            return true;
          }
          if (resTable->unknown08[cellY * 5 + cellX] == nullptr) {
            return false;
          }
          nextId.unknown02 = cellX;
          nextId.unknown03 = cellY;
        } else {
          nextId.unknown00_u32 = id.unknown00_u32;
        }

        u16 neighbor = edge->unknown00;
        next[nextCount].unknown02 = nextId.unknown02;
        next[nextCount].unknown03 = nextId.unknown03;
        next[nextCount].unknown00 = neighbor;
        nextSkips[nextCount] = edge->unknown02 & 7;
        nextCount++;
        found = true;
        if (nextCount > 15) {
          i = count;
          break;
        }
      }

      if (found && endId.unknown00_u32 == id.unknown00_u32) {
        return false;
      }
    }

    if (nextCount == 0) {
      return true;
    }

    _NaviStMeshId *ids = current;
    current = next;
    next = ids;
    s16 *skips = currentSkips;
    currentSkips = nextSkips;
    nextSkips = skips;
    count = nextCount;
  }
  return false;
}

// found is an int whose bit 0 is tested: the game keeps it in a w register and branches with tbz #0; with a bool, clang gives one instruction more (292 against 291 in stockFastResult) in every form
// tried.
int NvmshUtilSeach::stockFastResult(u32 *mask, const _NaviClcMeshId *start) {
  _NaviStMeshId *route = unknown00->unknown30;
  int capacity = unknown00->unknown3c;
  int slot = capacity - 2;
  route[capacity - 1].unknown00 = start->unknown04.unknown00;
  route[capacity - 1].unknown02 = start->unknown08 + unknown20->unknown48_s16.unknown00;
  route[capacity - 1].unknown03 = start->unknown09 + unknown20->unknown48_s16.unknown02;
  u32 startBit = start->unknown09 * 5 + start->unknown08;
  mask[startBit >> 5] |= 1 << (startBit & 0x1f);
  _NaviClcMeshId ids[2];
  ids[0] = *start;
  _NaviClcMeshId *current = &ids[0];
  _NaviClcMeshId *next = &ids[1];
  int count = 1;
  int previous = 100000;
  for (int iteration = 0; iteration < 1000; iteration++) {
    int i;
    int found = 0;
    int chosen = previous;
    _NaviStMeshId *stored = &route[slot];
    const NvmshResObj *object = unknown10->unknown08[current->unknown04.unknown02];
    const unknown030 *mesh = object->unknown18 + current->unknown04.unknown00;
    int bestCost = unknown30[current->unknown00];
    if (mesh->unknown00 != 0) {
      const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(object->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
      for (i = 0; i < mesh->unknown00; i++, edge++) {
        if (i == previous || (edge->unknown02 & 0x4000) == 0) {
          continue;
        }
        u8 x;
        u8 y;
        int cell;
        if (edge->unknown02 & 0x8000) {
          int dx;
          int dy;
          NvmshUtil::getConectDirXY(dx, dy, edge);
          int cellX = current->unknown08 + dx;
          int cellY = current->unknown09 + dy;
          if (cellY > 4 || (cellY | cellX) < 0 || cellX > 4) {
            continue;
          }
          x = cellX;
          y = cellY;
          cell = x + y * 5;
          if (unknown10->unknown08[cell] == nullptr) {
            continue;
          }
        } else {
          x = current->unknown08;
          y = current->unknown09;
          cell = current->unknown04.unknown02;
        }
        u16 target = edge->unknown00;
        int global = unknown10->unknownd0[cell] + target;
        if ((unknown28[global >> 5] & (1 << (global & 0x1f))) != 0) {
          int cost = unknown30[global];
          if (bestCost > cost && (cost & 0x8000) == 0) {
            stored->unknown00 = target;
            stored->unknown02 = unknown20->unknown48_s16.unknown00 + x;
            stored->unknown03 = unknown20->unknown48_s16.unknown02 + y;
            chosen = edge->unknown02 & 7;
            next->unknown00 = global;
            next->unknown04.unknown00 = target;
            next->unknown04.unknown02 = cell;
            next->unknown08 = x;
            next->unknown09 = y;
            found = 1;
            bestCost = cost;
          }
        }
      }
    }
    if (unknown09 != 0 && (mesh->unknown01 & 0x20) != 0) {
      int skip = -1;
      if ((previous & 0xf) == 0xd) {
        skip = previous >> 4;
      }
      const struct unknown031 *range = object->unknown38 + mesh->unknown02;
      if (range->unknown00 != 0) {
        const unknown032 *link = &object->unknown40[range->unknown02];
        for (i = 0; i < range->unknown00; i++, link++) {
          if (skip == link->unknown02) {
            continue;
          }
          const unknown007 *element = &unknown10->unknown190.unknown10[link->unknown02];
          const unknown029 *half = (link->unknown00 & 1) == 0 ? &element->unknown00[0] : &element->unknown00[1];
          u16 target = half->unknown02;
          int x = half->unknown00 - static_cast<s16>(unknown20->unknown48);
          int y = half->unknown01 - (unknown20->unknown48 >> 16);
          if (y > 4 || x > 4 || (y | x) < 0) {
            continue;
          }
          int cell = static_cast<u8>(x) + static_cast<u8>(y) * 5;
          if (unknown10->unknown08[cell] == nullptr) {
            continue;
          }
          int global = unknown10->unknownd0[cell] + target;
          if ((unknown28[global >> 5] & (1 << (global & 0x1f))) != 0) {
            int cost = unknown30[global];
            if (bestCost > cost && (cost & 0x8000) == 0) {
              stored->unknown00 = target;
              stored->unknown02 = half->unknown00;
              stored->unknown03 = half->unknown01;
              chosen = link->unknown02 << 4 | 0xd;
              next->unknown00 = global;
              next->unknown04.unknown00 = target;
              next->unknown04.unknown02 = cell;
              next->unknown08 = x;
              next->unknown09 = y;
              found = 1;
              bestCost = cost;
            }
          }
        }
      }
    }
    previous = chosen;
    if ((found & 1) == 0) {
      break;
    }
    int bit = (stored->unknown03 - unknown20->unknown48_s16.unknown02) * 5 + (stored->unknown02 - unknown20->unknown48_s16.unknown00);
    mask[bit >> 5] |= 1 << (bit & 0x1f);
    slot--;
    count++;
    _NaviClcMeshId *swap = next;
    next = current;
    current = swap;
  }
  for (int i = 0, j = slot + 1; i < count; i++, j++) {
    route[i] = route[j];
  }
  return count;
}

int NvmshUtilSeach::stockEndResult(u32 *mask, const _NaviClcMeshId *start, int index) {
  _NaviStMeshId *route = unknown00->unknown30;
  int slot = index + 1;
  route[index].unknown00 = start->unknown04.unknown00;
  route[index].unknown02 = start->unknown08 + unknown20->unknown48_s16.unknown00;
  route[index].unknown03 = start->unknown09 + unknown20->unknown48_s16.unknown02;
  u32 startBit = start->unknown09 * 5 + start->unknown08;
  mask[startBit >> 5] |= 1 << (startBit & 0x1f);
  _NaviClcMeshId ids[2];
  ids[0] = *start;
  _NaviClcMeshId *current = &ids[0];
  _NaviClcMeshId *next = &ids[1];
  int count = 1;
  int previous = 100000;
  for (int iteration = 0; iteration < 1000; iteration++) {
    int i;
    int found = 0;
    int chosen = previous;
    _NaviStMeshId *stored = &route[slot];
    const NvmshResObj *object = unknown10->unknown08[current->unknown04.unknown02];
    const unknown030 *mesh = object->unknown18 + current->unknown04.unknown00;
    int bestCost = unknown30[current->unknown00] & 0x7fff;
    if (mesh->unknown00 != 0) {
      const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(object->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
      for (i = 0; i < mesh->unknown00; i++, edge++) {
        if (i == previous || (edge->unknown02 & 0x4000) == 0) {
          continue;
        }
        u8 x;
        u8 y;
        int cell;
        if (edge->unknown02 & 0x8000) {
          int dx;
          int dy;
          NvmshUtil::getConectDirXY(dx, dy, edge);
          int cellX = current->unknown08 + dx;
          int cellY = current->unknown09 + dy;
          if (cellY > 4 || (cellY | cellX) < 0 || cellX > 4) {
            continue;
          }
          x = cellX;
          y = cellY;
          cell = x + y * 5;
          if (unknown10->unknown08[cell] == nullptr) {
            continue;
          }
        } else {
          x = current->unknown08;
          y = current->unknown09;
          cell = current->unknown04.unknown02;
        }
        u16 target = edge->unknown00;
        int global = unknown10->unknownd0[cell] + target;
        if ((unknown28[global >> 5] & (1 << (global & 0x1f))) != 0) {
          int cost = unknown30[global];
          if ((cost & 0x8000) != 0 && bestCost > (cost & 0x7fff)) {
            stored->unknown00 = target;
            stored->unknown02 = unknown20->unknown48_s16.unknown00 + x;
            stored->unknown03 = unknown20->unknown48_s16.unknown02 + y;
            chosen = edge->unknown02 & 7;
            next->unknown00 = global;
            next->unknown04.unknown00 = target;
            next->unknown04.unknown02 = cell;
            next->unknown08 = x;
            next->unknown09 = y;
            found = 1;
            bestCost = cost & 0x7fff;
          }
        }
      }
    }
    if (unknown09 != 0 && (mesh->unknown01 & 0x20) != 0) {
      int skip = -1;
      if ((previous & 0xf) == 0xd) {
        skip = previous >> 4;
      }
      const struct unknown031 *range = object->unknown38 + mesh->unknown02;
      if (range->unknown00 != 0) {
        const unknown032 *link = &object->unknown40[range->unknown02];
        for (i = 0; i < range->unknown00; i++, link++) {
          if (skip == link->unknown02) {
            continue;
          }
          const unknown007 *element = &unknown10->unknown190.unknown10[link->unknown02];
          const unknown029 *half = (link->unknown00 & 1) == 0 ? &element->unknown00[0] : &element->unknown00[1];
          u16 target = half->unknown02;
          int x = half->unknown00 - static_cast<s16>(unknown20->unknown48);
          int y = half->unknown01 - (unknown20->unknown48 >> 16);
          if (y > 4 || x > 4 || (y | x) < 0) {
            continue;
          }
          int cell = static_cast<u8>(x) + static_cast<u8>(y) * 5;
          if (unknown10->unknown08[cell] == nullptr) {
            continue;
          }
          int global = unknown10->unknownd0[cell] + target;
          if ((unknown28[global >> 5] & (1 << (global & 0x1f))) != 0) {
            int cost = unknown30[global];
            if ((cost & 0x8000) != 0 && bestCost > (cost & 0x7fff)) {
              stored->unknown00 = target;
              stored->unknown02 = half->unknown00;
              stored->unknown03 = half->unknown01;
              chosen = link->unknown02 << 4 | 0xd;
              next->unknown00 = global;
              next->unknown04.unknown00 = target;
              next->unknown04.unknown02 = cell;
              next->unknown08 = x;
              next->unknown09 = y;
              found = 1;
              bestCost = cost & 0x7fff;
            }
          }
        }
      }
    }
    previous = chosen;
    if ((found & 1) == 0) {
      break;
    }
    int bit = (stored->unknown03 - unknown20->unknown48_s16.unknown02) * 5 + (stored->unknown02 - unknown20->unknown48_s16.unknown00);
    mask[bit >> 5] |= 1 << (bit & 0x1f);
    slot++;
    count++;
    _NaviClcMeshId *swap = next;
    next = current;
    current = swap;
  }
  return count;
}

} // namespace navi

// The game builds this file in the same unit: NvmshUtilColi::setAttr (0x71008f0cf8), testPointRadius (0x71008f0d1c), testPointRay (0x71008f16d0) and testMeshVectorRay (0x71008f1954) sit between
// the functions of NvmshAccUtil (0x71008f0b4c to 0x71008f2268), each after its first caller.
#include "nvmsh_acc_util.cpp"
