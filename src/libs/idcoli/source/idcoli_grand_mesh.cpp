#include <math.h>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_grand_mesh.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace idcoli {

void IDColiGrandMesh::calNomParm(mm::Vec3 &normal, const IDCmfNormalData *data) {
  normal.x = data->unknown00 * 6.1035156e-05f;
  normal.y = data->unknown02 * 6.1035156e-05f;
  normal.z = data->unknown04 * 6.1035156e-05f;
}

// Inferred role: true when the point lies inside the triangle whose corners, seen from it, are a, b and c; original name unknown.
// With internal linkage the operands of two products are reversed in both mesh tests.
// Ruling 8: moving the vertex differences here changes the load order in meshSphere (6 rows) and meshCapsule (16).
inline bool unknown092(const mm::Vec3 &a, const mm::Vec3 &b, const mm::Vec3 &c) {
  mm::Vec3 normal;
  normal.unknown004(b, c);
  mm::Vec3 normalA;
  normalA.unknown004(c, a);
  if (!(0.0f <= normal.unknown005(normalA))) {
    return false;
  }
  mm::Vec3 normalB;
  normalB.unknown004(a, b);
  return 0.0f <= normal.unknown005(normalB);
}

// Inferred role: marks the current stock entry as an edge contact; original name unknown.
static inline void unknown093(IDColiResult *result) {
  if (result->unknownd8 != nullptr) {
    result->unknownd8[result->unknowne0 >> 5] |= 1u << (result->unknowne0 & 0x1f);
  }
}

inline bool IDColiGrandMesh::unknown096(IDColiCallArg &arg, const IDCmfPoliData *poli) const {
  const unknown097 *materials = m_wrkIDCmfWork->unknown40;
  arg.unknown30 = &materials[poli->unknown0a].unknown00;
  return (arg.unknown30->m_materialBit & m_iDColiResult->unknowne8) != 0;
}

// Inferred role: difference of two points; original name unknown. Returned by value, meshLine is 306 instructions instead of 312.
static inline void unknown095(mm::Vec3 &result, const mm::Vec3 &a, const mm::Vec3 &b) {
  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;
}

// The tables of the polygon are read in place as in meshSphere and meshCapsule (ruling 8): a helper for them has to set five locals of its caller.
// With `mm::Vec3 edge[3] = {second - center, third - second, center - third};` the function is 311 instructions instead of 312.
bool IDColiGrandMesh::meshLine(u32 index) {
  const IDCmfPoliData *poli = m_wrkIDCmfWork->m_iDCmfPoliData + index;
  IDColiCallArg arg;
  if (unknown096(arg, poli)) {
    return false;
  }
  const IDCmfNormalData *normals = m_wrkIDCmfWork->unknown20[poli->unknown06];
  const unknown264 *vertices = m_wrkIDCmfWork->unknown18[poli->unknown05];
  int count = poli->unknown04;
  const u16 *normalIndex = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00);
  const u16 *vertexIndices = normalIndex + count;
  const mm::Vec3 &center = vertices[vertexIndices[0]];
  mm::Vec3 point[3];
  for (int i = 0; i < count; i++, normalIndex++) {
    calNomParm(arg.unknown10, &normals[*normalIndex]);
    f32 slope = arg.unknown10.unknown005(m_iDColiInput->unknown30);
    if (slope != 0.0f) {
      f32 distance = (arg.unknown10.unknown005(center) - arg.unknown10.unknown005(m_iDColiInput->unknown20)) / slope;
      if (!(this->*unknown50)(distance)) {
        continue;
      }
      mm::Vec3 offset = m_iDColiInput->unknown30 * distance;
      arg.unknown00.x = offset.x + m_iDColiInput->unknown20.x;
      arg.unknown00.y = offset.y + m_iDColiInput->unknown20.y;
      arg.unknown00.z = offset.z + m_iDColiInput->unknown20.z;
      unknown095(point[0], center, arg.unknown00);
      const mm::Vec3 &second = vertices[vertexIndices[1 + i]];
      unknown095(point[1], second, arg.unknown00);
      const mm::Vec3 &third = vertices[vertexIndices[2 + i]];
      unknown095(point[2], third, arg.unknown00);
      if (unknown092(point[0], point[1], point[2])) {
        if (!unknown30) {
          return m_iDColiResult->unknown001();
        }
        (this->*unknown30)(arg, poli, distance * m_iDColiInput->unknown98);
        return true;
      } else {
        mm::Vec3 edge[3] = {second, third, center};
        edge[0] -= center;
        edge[1] -= second;
        edge[2] -= third;
        for (int k = 0; k < 3; k++) {
          point[k] = -point[k];
          f32 t = mm::unknown033(edge[k].unknown005(point[k]) / edge[k].unknown005(edge[k]));
          mm::Vec3 d = edge[k] * t - point[k];
          if (d.unknown005(d) <= 0.0001f) {
            if (unknown30) {
              (this->*unknown30)(arg, poli, distance * m_iDColiInput->unknown98);
              return true;
            }
            return m_iDColiResult->unknown001();
          }
        }
      }
    }
  }
  return false;
}

// The tables of the polygon are read in place as in meshLine (ruling 8).
bool IDColiGrandMesh::meshSphere(u32 index) {
  const IDCmfPoliData *poli = m_wrkIDCmfWork->m_iDCmfPoliData + index;
  IDColiCallArg arg;
  if (unknown096(arg, poli)) {
    return false;
  }
  const IDCmfNormalData *normals = m_wrkIDCmfWork->unknown20[poli->unknown06];
  const unknown264 *vertices = m_wrkIDCmfWork->unknown18[poli->unknown05];
  int count = poli->unknown04;
  const u16 *normalIndex = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00);
  const u16 *vertexIndices = normalIndex + count;
  const mm::Vec3 &center = vertices[vertexIndices[0]];
  bool skipClosingEdge = false;
  bool isHit = false;

  // Inlining this test by hand adds a register move before the first stock call at 0x71008e1910.
  auto checkEdge = [&](bool &notify) {
    mm::Vec3 delta = m_iDColiInput->unknown20 - arg.unknown00;
    f32 lengthSq = delta.unknown005(delta);
    if (!(lengthSq < m_iDColiInput->unknown94)) {
      return false;
    }
    if (!unknown30) {
      notify = true;
      return true;
    }
    unknown093(m_iDColiResult);
    f32 length = 0.0f;
    if (lengthSq >= 0.0001f) {
      length = sqrtf(lengthSq);
      f32 inverse = 1.0f / length;
      arg.unknown10.x = delta.x * inverse;
      arg.unknown10.y = delta.y * inverse;
      arg.unknown10.z = delta.z * inverse;
    }
    (this->*unknown30)(arg, poli, length);
    return true;
  };

  for (int i = 0; i < count; i++, normalIndex++) {
    skipClosingEdge = true;
    calNomParm(arg.unknown10, &normals[*normalIndex]);
    const IDColiInput *input = m_iDColiInput;
    f32 distance = (arg.unknown10.x * input->unknown20.x + arg.unknown10.y * input->unknown20.y + arg.unknown10.z * input->unknown20.z) -
                   (arg.unknown10.x * center.x + arg.unknown10.y * center.y + arg.unknown10.z * center.z);
    if (!(this->*unknown50)(distance)) {
      continue;
    }
    mm::Vec3 offset = arg.unknown10 * distance;
    input = m_iDColiInput;
    arg.unknown00.x = input->unknown20.x - offset.x;
    arg.unknown00.y = input->unknown20.y - offset.y;
    arg.unknown00.z = input->unknown20.z - offset.z;
    mm::Vec3 a = center - arg.unknown00;
    const mm::Vec3 &second = vertices[vertexIndices[1 + i]];
    mm::Vec3 b = second - arg.unknown00;
    const mm::Vec3 &third = vertices[vertexIndices[2 + i]];
    mm::Vec3 c = third - arg.unknown00;
    if (unknown092(a, b, c)) {
      if (!unknown30) {
        return m_iDColiResult->unknown001();
      }
      (this->*unknown30)(arg, poli, fabsf(distance));
      isHit = true;
    } else {
      bool notify = false;
      IDColiUtilMath::getNearLineToPoint(arg.unknown00, second, third, m_iDColiInput->unknown20);
      skipClosingEdge = checkEdge(notify);
      if (notify) {
        return m_iDColiResult->unknown001();
      }
      if (skipClosingEdge) {
        IDColiUtilMath::getNearLineToPoint(arg.unknown00, vertices[vertexIndices[0]], vertices[vertexIndices[1 + i]], m_iDColiInput->unknown20);
        checkEdge(notify);
        if (notify) {
          return m_iDColiResult->unknown001();
        }
        isHit = true;
      }
    }
  }
  if (!skipClosingEdge && vertexIndices[count + 1] != vertexIndices[1]) {
    IDColiUtilMath::getNearLineToPoint(arg.unknown00, vertices[vertexIndices[0]], vertices[vertexIndices[count + 1]], m_iDColiInput->unknown20);
    mm::Vec3 delta = m_iDColiInput->unknown20 - arg.unknown00;
    f32 lengthSq = delta.unknown005(delta);
    if (lengthSq < m_iDColiInput->unknown94) {
      if (!unknown30) {
        return m_iDColiResult->unknown001();
      }
      unknown093(m_iDColiResult);
      f32 length = sqrtf(lengthSq);
      if (length >= 0.0001f) {
        f32 inverse = 1.0f / length;
        arg.unknown10.x = delta.x * inverse;
        arg.unknown10.y = delta.y * inverse;
        arg.unknown10.z = delta.z * inverse;
      } else {
        arg.unknown10.x = 0.0f;
        arg.unknown10.y = 1.0f;
        arg.unknown10.z = 0.0f;
      }
      (this->*unknown30)(arg, poli, length);
      isHit = true;
    }
  }
  return isHit;
}

bool IDColiGrandMesh::meshCapsule(u32 index) {
  const IDCmfPoliData *poli = m_wrkIDCmfWork->m_iDCmfPoliData + index;
  IDColiCallArg arg;
  if (unknown096(arg, poli)) {
    return false;
  }
  const IDCmfNormalData *normals = m_wrkIDCmfWork->unknown20[poli->unknown06];
  const unknown264 *vertices = m_wrkIDCmfWork->unknown18[poli->unknown05];
  int count = poli->unknown04;
  const u16 *normalIndex = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00);
  const u16 *vertexIndices = normalIndex + count;
  const mm::Vec3 &center = vertices[vertexIndices[0]];
  // The closing edge test at 0x71008e2374 checks the whole word; a bool gives a bit test.
  int isOpen = 1;
  bool isHit = false;

  mm::Vec3 near;
  // Inlining the three checks by hand moves the normal index spill from 0x71008e1d14 into the endpoint path.
  auto checkEdge = [&](bool &notify) {
    mm::Vec3 delta = near - arg.unknown00;
    f32 lengthSq = delta.unknown005(delta);
    if (!(lengthSq < m_iDColiInput->unknown94)) {
      return false;
    }
    if (!unknown30) {
      notify = true;
      return true;
    }
    unknown093(m_iDColiResult);
    f32 length = sqrtf(lengthSq);
    // Ruling 8: sharing the fallback normal with meshSphere gives 592 instructions instead of 596.
    if (length >= 0.0001f) {
      f32 inverse = 1.0f / length;
      arg.unknown10.x = delta.x * inverse;
      arg.unknown10.y = delta.y * inverse;
      arg.unknown10.z = delta.z * inverse;
    } else {
      arg.unknown10.x = 0.0f;
      arg.unknown10.y = 1.0f;
      arg.unknown10.z = 0.0f;
    }
    (this->*unknown30)(arg, poli, length);
    return true;
  };

  for (int i = 0; i < count; i++, normalIndex++) {
    calNomParm(arg.unknown10, &normals[*normalIndex]);
    const IDColiInput *input = m_iDColiInput;
    f32 slope = arg.unknown10.unknown005(input->unknown30);
    if (slope != 0.0f) {
      f32 distance = (arg.unknown10.unknown005(center) - arg.unknown10.unknown005(input->unknown20)) / slope;
      if ((this->*unknown50)(distance)) {
        input = m_iDColiInput;
        mm::Vec3 offset = input->unknown30 * distance;
        arg.unknown00.x = offset.x + input->unknown20.x;
        arg.unknown00.y = offset.y + input->unknown20.y;
        arg.unknown00.z = offset.z + input->unknown20.z;
        mm::Vec3 a = center - arg.unknown00;
        const mm::Vec3 &second = vertices[vertexIndices[1 + i]];
        mm::Vec3 b = second - arg.unknown00;
        const mm::Vec3 &third = vertices[vertexIndices[2 + i]];
        mm::Vec3 c = third - arg.unknown00;
        if (unknown092(a, b, c)) {
          if (!unknown30) {
            return m_iDColiResult->unknown001();
          }
          (this->*unknown30)(arg, poli, distance * input->unknown98);
          return true;
        }
      }
    }

    bool isSide = false;
    f32 plane = arg.unknown10.unknown005(center);
    int k;
    for (k = 0; k < 2; k++) {
      f32 distance = arg.unknown10.unknown005(m_iDColiInput->unknown70[k]) - plane;
      if (!(this->*unknown60)(distance)) {
        continue;
      }
      mm::Vec3 offset = arg.unknown10 * distance;
      arg.unknown00.x = m_iDColiInput->unknown70[k].x - offset.x;
      arg.unknown00.y = m_iDColiInput->unknown70[k].y - offset.y;
      arg.unknown00.z = m_iDColiInput->unknown70[k].z - offset.z;
      mm::Vec3 a = center - arg.unknown00;
      const mm::Vec3 &second = vertices[vertexIndices[1 + i]];
      mm::Vec3 b = second - arg.unknown00;
      const mm::Vec3 &third = vertices[vertexIndices[2 + i]];
      mm::Vec3 c = third - arg.unknown00;
      if (unknown092(a, b, c)) {
        if (!unknown30) {
          return m_iDColiResult->unknown001();
        }
        (this->*unknown30)(arg, poli, fabsf(distance));
        break;
      }
      isSide = true;
    }

    if (k < 2) {
      isHit = true;
      isOpen = 0;
    } else if (isSide) {
      bool notify = false;
      IDColiUtilMath::getNearLineToLine(near, arg.unknown00, m_iDColiInput->unknown70[0], m_iDColiInput->unknown70[1], vertices[vertexIndices[1 + i]], vertices[vertexIndices[2 + i]]);
      isOpen = !checkEdge(notify);
      if (notify) {
        return m_iDColiResult->unknown001();
      }
      if (!isOpen) {
        IDColiUtilMath::getNearLineToLine(near, arg.unknown00, m_iDColiInput->unknown70[0], m_iDColiInput->unknown70[1], vertices[vertexIndices[0]], vertices[vertexIndices[1 + i]]);
        checkEdge(notify);
        if (notify) {
          return m_iDColiResult->unknown001();
        }
        isHit = true;
      }
    } else {
      isOpen = 1;
    }
  }

  if (!isOpen) {
    return isHit;
  }
  if (vertexIndices[count + 1] == vertexIndices[1]) {
    return isHit;
  }
  bool notify = false;
  IDColiUtilMath::getNearLineToLine(near, arg.unknown00, m_iDColiInput->unknown70[0], m_iDColiInput->unknown70[1], vertices[vertexIndices[0]], vertices[vertexIndices[count + 1]]);
  if (checkEdge(notify)) {
    if (notify) {
      return m_iDColiResult->unknown001();
    }
    isHit = true;
  }
  return isHit;
}

bool IDColiGrandMesh::meshAaBb(u32 index) {
  const IDCmfPoliData *poli = &m_wrkIDCmfWork->m_iDCmfPoliData[index];
  // The table pointer is read before the material index (0x71008e2544 before 0x71008e2548); without the local the index comes first.
  const unknown097 *materials = m_wrkIDCmfWork->unknown40;
  if (materials[poli->unknown0a].unknown00.m_materialBit & m_iDColiResult->unknowne8) {
    return false;
  }
  const unknown264 *vertices = m_wrkIDCmfWork->unknown18[poli->unknown05];
  // The count is read once (ldrb w23, 0x71008e2584) and bounds the loop; with `poli->unknown04` in the condition the call reloads it.
  u8 count = poli->unknown04;
  const u16 *indices = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00) + count;
  const mm::Vec3 &center = vertices[indices[0]];
  bool isHit = false;
  for (int i = 0; i < count; i++) {
    if (!IDColiUtilMath::isTriangleBoxHitCheck(m_iDColiInput->unknown00, m_iDColiInput->unknown10, center, vertices[indices[1 + i]], vertices[indices[2 + i]])) {
      continue;
    }
    // `unknown30 == nullptr` compares the pointer and the adjustment separately (cset, orr); the game tests `(adj & 1) | ptr` once (0x71008e2770).
    if (!unknown30) {
      return m_iDColiResult->unknown001();
    }
    stockAaBbParm(center);
    isHit = true;
    stockAaBbParm(vertices[indices[1 + i]]);
    stockAaBbParm(vertices[indices[2 + i]]);
  }
  return isHit;
}

// The rows of the box rotate each corner. With a helper for the three statements of a corner the index is read once and the function is
// 263 instructions instead of 278.
bool IDColiGrandMesh::meshOBB(u32 index) {
  const IDCmfPoliData *poli = &m_wrkIDCmfWork->m_iDCmfPoliData[index];
  IDColiCallArg arg;
  if (unknown096(arg, poli)) {
    return false;
  }
  const unknown264 *vertices = m_wrkIDCmfWork->unknown18[poli->unknown05];
  u8 count = poli->unknown04;
  const u16 *indices = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00) + count;
  const unknown264 &center = vertices[indices[0]];
  mm::Vec3 a;
  mm::Vec3 b;
  mm::Vec3 c;
  bool isHit = false;
  for (int i = 0; i < count; i++) {
    a.x = center.unknown265(m_iDColiInput->unknown40);
    a.y = center.unknown265(m_iDColiInput->unknown50);
    a.z = center.unknown265(m_iDColiInput->unknown60);
    b.x = vertices[indices[1 + i]].unknown265(m_iDColiInput->unknown40);
    b.y = vertices[indices[1 + i]].unknown265(m_iDColiInput->unknown50);
    b.z = vertices[indices[1 + i]].unknown265(m_iDColiInput->unknown60);
    c.x = vertices[indices[2 + i]].unknown265(m_iDColiInput->unknown40);
    c.y = vertices[indices[2 + i]].unknown265(m_iDColiInput->unknown50);
    c.z = vertices[indices[2 + i]].unknown265(m_iDColiInput->unknown60);
    a += m_iDColiInput->unknown20;
    b += m_iDColiInput->unknown20;
    c += m_iDColiInput->unknown20;
    if (!IDColiUtilMath::isTriangleBoxHitCheck(m_iDColiInput->unknown00, m_iDColiInput->unknown10, a, b, c)) {
      continue;
    }
    if (!unknown30) {
      return m_iDColiResult->unknown001();
    }
    stockAaBbParm(a);
    isHit = true;
    stockAaBbParm(b);
    stockAaBbParm(c);
  }
  return isHit;
}

void IDColiGrandMesh::stockAaBbParm(const mm::Vec3 &point) {
  mm::Vec3 &max = m_iDColiResult->unknown50.unknown00;
  max.x = max.x > point.x ? max.x : point.x;
  max.y = max.y > point.y ? max.y : point.y;
  max.z = max.z > point.z ? max.z : point.z;
  mm::Vec3 &min = m_iDColiResult->unknown50.unknown10;
  min.x = min.x < point.x ? min.x : point.x;
  min.y = min.y < point.y ? min.y : point.y;
  min.z = min.z < point.z ? min.z : point.z;
}

bool IDColiGrandMesh::lenghtLine(f32 value) { return 0.0f <= value && value <= 1.0f; }

bool IDColiGrandMesh::lenghtRay(f32 value) { return m_iDColiInput->unknown94 <= value && value <= m_iDColiInput->unknown90; }

bool IDColiGrandMesh::lenghtSphere(f32 value) { return fabsf(value) <= m_iDColiInput->unknown90; }

bool IDColiGrandMesh::lenghtWallSphere(f32 value) { return 0.0f <= value && value < m_iDColiInput->unknown90; }

void IDColiGrandMesh::stockNear(IDColiCallArg &arg, const IDCmfPoliData *poli, f32 distance) {
  if (distance < m_iDColiResult->unknown90) {
    unknown016(arg, poli, distance);
  }
}

void IDColiGrandMesh::stockSecNear(IDColiCallArg &arg, const IDCmfPoliData *poli, f32 distance) {
  if (distance < 0.0f) {
    if (m_iDColiResult->unknowna0 <= distance) {
      m_iDColiResult->unknown50.unknown00 = arg.unknown00;
      m_iDColiResult->unknown50.unknown10 = arg.unknown10;
      m_iDColiResult->unknowna0 = distance;
      m_iDColiResult->unknown50.unknown30 = arg.unknown30;
      m_iDColiResult->unknownb1 = true;
      m_iDColiResult->unknowna8 = m_iDColiResult->unknownf0;
      (this->*unknown70)(m_iDColiResult->unknown50, poli);
    }
  } else if (distance < m_iDColiResult->unknown90) {
    unknown016(arg, poli, distance);
  }
}

// Inferred role: distance scaled by the matrix of the moved instance; original name unknown.
inline f32 IDColiGrandMesh::unknown090(f32 distance) const {
  f32 scaleX = m_iDCmfPosData->unknown00[0][0] + m_iDCmfPosData->unknown00[0][1] + m_iDCmfPosData->unknown00[0][2];
  f32 scaleY = m_iDCmfPosData->unknown00[1][0] + m_iDCmfPosData->unknown00[1][1] + m_iDCmfPosData->unknown00[1][2];
  f32 scaleZ = m_iDCmfPosData->unknown00[2][0] + m_iDCmfPosData->unknown00[2][1] + m_iDCmfPosData->unknown00[2][2];
  f32 scale = sqrtf(scaleX * scaleX + scaleY * scaleY + scaleZ * scaleZ);
  f32 scaledDistance = scale * 0.57735056f;
  scaledDistance *= distance;
  return scaledDistance;
}

// Inferred role: stores the position and the normal of a hit of a moved instance in world space as the front hit; original name unknown.
inline void IDColiGrandMesh::unknown091(const IDColiCallArg &arg) {
  m_iDColiResult->unknown10.unknown00.x = arg.unknown00.x * m_iDCmfPosData->unknown00[0][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[0][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[0][2];
  m_iDColiResult->unknown10.unknown00.y = arg.unknown00.x * m_iDCmfPosData->unknown00[1][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[1][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[1][2];
  m_iDColiResult->unknown10.unknown00.z = arg.unknown00.x * m_iDCmfPosData->unknown00[2][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[2][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[2][2];
  const IDCmfPosData *posData = m_iDCmfPosData;
  mm::Vec3 &position = m_iDColiResult->unknown10.unknown00;
  f32 tx = posData->unknown00[0][3];
  f32 ty = posData->unknown00[1][3];
  f32 tz = posData->unknown00[2][3];
  position.x = tx + position.x;
  position.y = ty + position.y;
  position.z = tz + position.z;
  m_iDColiResult->unknown10.unknown10.x = arg.unknown10.x * m_iDCmfPosData->unknown00[0][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[0][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[0][2];
  m_iDColiResult->unknown10.unknown10.y = arg.unknown10.x * m_iDCmfPosData->unknown00[1][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[1][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[1][2];
  m_iDColiResult->unknown10.unknown10.z = arg.unknown10.x * m_iDCmfPosData->unknown00[2][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[2][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[2][2];
}

void IDColiGrandMesh::stockInstNear(IDColiCallArg &arg, const IDCmfPoliData *poli, f32 distance) {
  f32 scaledDistance = unknown090(distance);
  if (m_iDColiResult->unknown90 > scaledDistance) {
    m_iDColiResult->unknown90 = scaledDistance;
    unknown091(arg);
    m_iDColiResult->unknown10.unknown10.unknown001();
    unknown015(arg, poli);
  }
}

void IDColiGrandMesh::stockInstSecNear(IDColiCallArg &arg, const IDCmfPoliData *poli, f32 distance) {
  f32 scaledDistance = unknown090(distance);
  if (scaledDistance < 0.0f) {
    if (m_iDColiResult->unknowna0 <= scaledDistance) {
      m_iDColiResult->unknowna0 = scaledDistance;
      m_iDColiResult->unknown50.unknown00.x = arg.unknown00.x * m_iDCmfPosData->unknown00[0][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[0][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[0][2];
      m_iDColiResult->unknown50.unknown00.y = arg.unknown00.x * m_iDCmfPosData->unknown00[1][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[1][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[1][2];
      m_iDColiResult->unknown50.unknown00.z = arg.unknown00.x * m_iDCmfPosData->unknown00[2][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[2][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[2][2];
      const IDCmfPosData *posData = m_iDCmfPosData;
      mm::Vec3 &position = m_iDColiResult->unknown50.unknown00;
      f32 tx = posData->unknown00[0][3];
      f32 ty = posData->unknown00[1][3];
      f32 tz = posData->unknown00[2][3];
      position.x = tx + position.x;
      position.y = ty + position.y;
      position.z = tz + position.z;
      m_iDColiResult->unknown50.unknown10.x = arg.unknown10.x * m_iDCmfPosData->unknown00[0][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[0][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[0][2];
      m_iDColiResult->unknown50.unknown10.y = arg.unknown10.x * m_iDCmfPosData->unknown00[1][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[1][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[1][2];
      m_iDColiResult->unknown50.unknown10.z = arg.unknown10.x * m_iDCmfPosData->unknown00[2][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[2][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[2][2];
      m_iDColiResult->unknown50.unknown10.unknown001();
      unknown012(arg, poli);
    }
  } else if (m_iDColiResult->unknown90 > scaledDistance) {
    m_iDColiResult->unknown90 = scaledDistance;
    unknown091(arg);
    m_iDColiResult->unknown10.unknown10.unknown001();
    unknown015(arg, poli);
  }
}

void IDColiGrandMesh::stockTbl(IDColiCallArg &arg, const IDCmfPoliData *poli, f32 distance) {
  (this->*unknown70)(arg, poli);
  if (m_iDColiResult->unknowne4 > m_iDColiResult->unknowne0) {
    if (m_iDColiResult->unknownb8 != nullptr) {
      m_iDColiResult->unknownb8[m_iDColiResult->unknowne0] = arg.unknown00;
    }
    if (m_iDColiResult->unknownc0 != nullptr) {
      m_iDColiResult->unknownc0[m_iDColiResult->unknowne0] = arg.unknown10;
    }
    if (m_iDColiResult->unknownc8 != nullptr) {
      m_iDColiResult->unknownc8[m_iDColiResult->unknowne0] = arg.unknown20;
    }
    if (m_iDColiResult->unknownd0 != nullptr) {
      m_iDColiResult->unknownd0[m_iDColiResult->unknowne0] = arg.unknown30;
    }
    m_iDColiResult->unknownb0 = true;
    m_iDColiResult->unknowne0++;
  }
  if (m_iDColiResult->m_iDColiCallBack != nullptr) {
    m_iDColiResult->m_iDColiCallBack->coli_param_callback(m_iDColiResult->unknownf0, arg);
  }
}

void IDColiGrandMesh::stockInstTbl(IDColiCallArg &arg, const IDCmfPoliData *poli, f32 distance) {
  if (m_iDColiResult->m_iDColiCallBack != nullptr) {
    unknown091(arg);
    m_iDColiResult->unknown10.unknown30 = arg.unknown30;
    m_iDColiResult->unknown10.unknown10.unknown001();
    (this->*unknown70)(m_iDColiResult->unknown10, poli);
    m_iDColiResult->m_iDColiCallBack->coli_param_callback(m_iDColiResult->unknownf0, m_iDColiResult->unknown10);
    if (m_iDColiResult->unknowne4 > m_iDColiResult->unknowne0) {
      if (m_iDColiResult->unknownb8 != nullptr) {
        m_iDColiResult->unknownb8[m_iDColiResult->unknowne0] = m_iDColiResult->unknown10.unknown00;
      }
      if (m_iDColiResult->unknownc0 != nullptr) {
        m_iDColiResult->unknownc0[m_iDColiResult->unknowne0] = m_iDColiResult->unknown10.unknown10;
      }
      if (m_iDColiResult->unknownc8 != nullptr) {
        m_iDColiResult->unknownc8[m_iDColiResult->unknowne0] = m_iDColiResult->unknown10.unknown20;
      }
      if (m_iDColiResult->unknownd0 != nullptr) {
        m_iDColiResult->unknownd0[m_iDColiResult->unknowne0] = m_iDColiResult->unknown10.unknown30;
      }
      m_iDColiResult->unknownb0 = true;
      m_iDColiResult->unknowne0++;
    }
  } else if (m_iDColiResult->unknowne4 > m_iDColiResult->unknowne0) {
    if (m_iDColiResult->unknownb8 != nullptr) {
      mm::Vec3 position(arg.unknown00.x * m_iDCmfPosData->unknown00[0][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[0][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[0][2],
                        arg.unknown00.x * m_iDCmfPosData->unknown00[1][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[1][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[1][2],
                        arg.unknown00.x * m_iDCmfPosData->unknown00[2][0] + arg.unknown00.y * m_iDCmfPosData->unknown00[2][1] + arg.unknown00.z * m_iDCmfPosData->unknown00[2][2]);
      m_iDColiResult->unknownb8[m_iDColiResult->unknowne0] = position + mm::Vec3(m_iDCmfPosData->unknown00[0][3], m_iDCmfPosData->unknown00[1][3], m_iDCmfPosData->unknown00[2][3]);
    }
    if (m_iDColiResult->unknownc0 != nullptr) {
      m_iDColiResult->unknownc0[m_iDColiResult->unknowne0].x =
          arg.unknown10.x * m_iDCmfPosData->unknown00[0][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[0][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[0][2];
      m_iDColiResult->unknownc0[m_iDColiResult->unknowne0].y =
          arg.unknown10.x * m_iDCmfPosData->unknown00[1][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[1][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[1][2];
      m_iDColiResult->unknownc0[m_iDColiResult->unknowne0].z =
          arg.unknown10.x * m_iDCmfPosData->unknown00[2][0] + arg.unknown10.y * m_iDCmfPosData->unknown00[2][1] + arg.unknown10.z * m_iDCmfPosData->unknown00[2][2];
      m_iDColiResult->unknownc0[m_iDColiResult->unknowne0].unknown001();
    }
    if (m_iDColiResult->unknownc8 != nullptr) {
      (this->*unknown70)(arg, poli);
      m_iDColiResult->unknownc8[m_iDColiResult->unknowne0] = arg.unknown20;
    }
    if (m_iDColiResult->unknownd0 != nullptr) {
      m_iDColiResult->unknownd0[m_iDColiResult->unknowne0] = arg.unknown30;
    }
    (this->*unknown70)(arg, poli);
    m_iDColiResult->unknownb0 = true;
    m_iDColiResult->unknowne0++;
  }
}

void IDColiGrandMesh::vecotrDef(IDColiCallArg &arg, const IDCmfPoliData *poli) {
  const f32 *vector = &mm::Vec3::zero.x;
  if (arg.unknown30->unknown08 & 0x80) {
    const u16 *index = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00) + poli->unknown04 * 2 + 2;
    vector = &m_wrkIDCmfWork->unknown28[poli->unknown05][*index].unknown00;
    arg.unknown20.x = vector[0];
    arg.unknown20.y = vector[1];
  } else {
    arg.unknown20.x = mm::Vec3::zero.x;
    arg.unknown20.y = mm::Vec3::zero.y;
  }
  arg.unknown20.z = vector[2];
}

void IDColiGrandMesh::vecotrNon(IDColiCallArg &arg, const IDCmfPoliData *poli) {}

void IDColiGrandMesh::vecotrInst(IDColiCallArg &arg, const IDCmfPoliData *poli) {
  if (!(arg.unknown30->unknown08 & 0x80)) {
    arg.unknown20 = mm::Vec3::zero;
    return;
  }

  const u16 *index = reinterpret_cast<const u16 *>(m_wrkIDCmfWork->unknown00 + poli->unknown00) + poli->unknown04 * 2 + 2;
  unknown014 vector = m_wrkIDCmfWork->unknown28[poli->unknown05][*index];
  arg.unknown20.x = vector.unknown00 * m_iDCmfPosData->unknown00[0][0] + vector.unknown04 * m_iDCmfPosData->unknown00[0][1] + vector.unknown08 * m_iDCmfPosData->unknown00[0][2];
  arg.unknown20.y = vector.unknown00 * m_iDCmfPosData->unknown00[1][0] + vector.unknown04 * m_iDCmfPosData->unknown00[1][1] + vector.unknown08 * m_iDCmfPosData->unknown00[1][2];
  arg.unknown20.z = vector.unknown00 * m_iDCmfPosData->unknown00[2][0] + vector.unknown04 * m_iDCmfPosData->unknown00[2][1] + vector.unknown08 * m_iDCmfPosData->unknown00[2][2];
}

} // namespace idcoli

// Same order as in the game executable.
// clang-format off
#include "idcoli_grand_tree.cpp"
#include "idcoli_grd_move_obj.cpp"
#include "idcoli_obj_grand.cpp"
#include "idcoli_obj_grd_char.cpp"
// clang-format on
