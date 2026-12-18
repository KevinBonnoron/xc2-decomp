#include "cloud/cloud_vertex_man.h"

#include <math.h>
#include <string.h>

#include "cloud/cloud_man.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_vtx_index.h"
#include "grlib/cglib_vtx_vertex.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace cloud {

namespace {

// Inferred role: vertex buffer source data; original name unknown.
static const f32 unknown001[] = {-1.0f, 0.0f, -1.0f, 1.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f, -1.0f, 0.0f, 1.0f};

// Inferred role: index buffer source data; original name unknown.
static const u8 unknown002[] = {3, 2, 1, 0};

// Inferred role: vertex buffer source data; original name unknown.
static const f32 unknown003[] = {
    -1.0f, 0.0f, -1.0f, 1.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f, -1.0f, 0.0f, 1.0f, -1.0f, 0.0199999996f, -1.0f, 1.0f, 0.0199999996f, -1.0f, 1.0f, 0.0199999996f, 1.0f, -1.0f, 0.0199999996f, 1.0f,
};

// Inferred role: index buffer source data; original name unknown.
static const u8 unknown004[] = {
    3, 2, 1, 0, 0, 1, 5, 4, 2, 3, 7, 6, 4, 7, 3, 0, 1, 2, 6, 5,
};

// Inferred role: vertex buffer source data; original name unknown.
static const f32 unknown005[] = {
    -1.0f, -0.0250000004f, -1.0f, 1.0f, -0.0250000004f, -1.0f, 1.0f, -0.0250000004f, 1.0f, -1.0f, -0.0250000004f, 1.0f,
    -1.0f, 0.0250000004f,  -1.0f, 1.0f, 0.0250000004f,  -1.0f, 1.0f, 0.0250000004f,  1.0f, -1.0f, 0.0250000004f,  1.0f,
};

// Inferred role: index buffer source data; original name unknown.
static const u8 unknown006[] = {
    0,
    1,
    5,
    4,
    2,
    3,
    7,
    6,
    4,
    7,
    3,
    0,
    1,
    2,
    6,
    5,
};

// Inferred role: vertex buffer source data; original name unknown.
static const f32 unknown007[] = {
    -1.0f, -1.0f, 0.5f, 0.0f, 1.0f, 1.0f, -1.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 1.0f, 0.0f, -1.0f, 1.0f, 0.5f, 0.0f, 0.0f,
};

// Inferred role: index buffer source data; original name unknown.
static const u8 unknown008[] = {0, 1, 2, 3};

// Inferred role: vertex buffer source data; original name unknown.
static const f32 unknown009[] = {
    -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 0.0f, -1.0f, 1.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f, -1.0f, 0.0f, 1.0f,
};

// Inferred role: index buffer source data; original name unknown.
static const u8 unknown010[] = {
    3, 2, 1, 0, 4, 5, 6, 7, 0, 1, 5, 4, 2, 3, 7, 6, 4, 7, 3, 0, 1, 2, 6, 5,
};

// Inferred role: vertex buffer source data; original name unknown.
static const f32 unknown011[] = {
    -1.0f, 0.0f, -1.0f, 1.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f, -1.0f, 0.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f,
};

// Inferred role: index buffer source data; original name unknown.
static const u8 unknown012[] = {
    4, 5, 6, 7, 0, 1, 5, 4, 2, 3, 7, 6, 4, 7, 3, 0, 1, 2, 6, 5,
};

} // namespace

CloudVertexMan::CloudVertexMan() {
  memset(this, 0, sizeof(*this));
  createVertexList();
}

void CloudVertexMan::createVertexList() {
  releaseVertexList();
  unknown00[0] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown00[0]->createCopyVertexBuff(unknown001, 0x30, 0xc);
  unknown48[0] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown48[0]->createCopyIndexBuff(unknown002, 4, GRL_PRIMITIVE_QUADS, GRL_INDEX_FORMAT_U8);
  unknown00[1] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown00[1]->createCopyVertexBuff(unknown003, 0x60, 0xc);
  unknown48[1] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown48[1]->createCopyIndexBuff(unknown004, 0x14, GRL_PRIMITIVE_QUADS, GRL_INDEX_FORMAT_U8);
  unknown00[8] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown00[8]->createCopyVertexBuff(unknown005, 0x60, 0xc);
  unknown48[8] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown48[8]->createCopyIndexBuff(unknown006, 0x10, GRL_PRIMITIVE_QUADS, GRL_INDEX_FORMAT_U8);
  unknown00[2] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown00[2]->createCopyVertexBuff(unknown007, 0x50, 0x14);
  unknown48[2] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown48[2]->createCopyIndexBuff(unknown008, 4, GRL_PRIMITIVE_QUADS, GRL_INDEX_FORMAT_U8);
  unknown00[3] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown00[3]->createCopyVertexBuff(unknown009, 0x60, 0xc);
  unknown48[3] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown48[3]->createCopyIndexBuff(unknown010, 0x18, GRL_PRIMITIVE_QUADS, GRL_INDEX_FORMAT_U8);
  unknown00[7] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown00[7]->createCopyVertexBuff(unknown011, 0x60, 0xc);
  unknown48[7] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown48[7]->createCopyIndexBuff(unknown012, 0x14, GRL_PRIMITIVE_QUADS, GRL_INDEX_FORMAT_U8);
  createSphere();
  createCapsule();
  createHalfSphere();
}

CloudVertexMan::~CloudVertexMan() { releaseVertexList(); }

void CloudVertexMan::releaseVertexList() {
  for (u32 i = 0; i < 9; i++) {
    if (unknown00[i] != nullptr) {
      delete unknown00[i];
      unknown00[i] = nullptr;
    }
    if (unknown48[i] != nullptr) {
      delete unknown48[i];
      unknown48[i] = nullptr;
    }
  }
}

void CloudVertexMan::createSphere() {
  unknown00[4] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown48[4] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown00[4]->createVertexBuff(0xd98, 0xc);
  void *buffer;
  u32 size;
  unknown00[4]->lock(&buffer, &size);
  f32 *vertex = static_cast<f32 *>(buffer);
  vertex[0] = 0.0f;
  vertex[1] = 1.0f;
  vertex[2] = 0.0f;
  int v = 3;
  for (int i = 1; i < 17; i++) {
    f32 angle = static_cast<f32>(i) / 18.0f * 3.1415927f;
    f32 y = cosf(angle);
    f32 r = sinf(angle);
    for (int j = 0; j < 18; j++) {
      f32 theta = static_cast<f32>(j) / 18.0f * 6.2831853f;
      f32 sinTheta = sinf(theta);
      f32 cosTheta = cosf(theta);
      vertex[v] = r * sinTheta;
      vertex[v + 1] = y;
      vertex[v + 2] = r * cosTheta;
      v += 3;
    }
  }
  vertex[v] = 0.0f;
  vertex[v + 1] = -1.0f;
  vertex[v + 2] = 0.0f;
  unknown00[4]->unlock();
  unknown48[4]->createIndexBuff(0x6c0, GRL_PRIMITIVE_TRIANGLES, GRL_INDEX_FORMAT_U16);
  unknown48[4]->lock(&buffer, &size);
  u16 *index = static_cast<u16 *>(buffer);
  int n = 0;
  for (int i = 0; i < 18; i++) {
    int next = i + 1;
    if (next == 18) {
      next = 0;
    }
    index[n++] = 0;
    index[n++] = next + 1;
    index[n++] = i + 1;
    index[n + 51] = 289;
    index[n + 52] = i + 271;
    index[n + 53] = next + 271;
  }
  n += 54;
  for (int i = 1; i < 16; i++) {
    int topBase = (i - 1) * 18 + 1;
    int bottomBase = i * 18 + 1;
    for (int j = 0; j < 18; j++) {
      int next = j == 17 ? 0 : j + 1;
      index[n++] = topBase + j;
      index[n++] = (topBase + next);
      index[n++] = bottomBase + j;
      index[n++] = (bottomBase + j);
      index[n++] = topBase + next;
      index[n++] = (bottomBase + next);
    }
  }
  unknown48[4]->unlock();
}

void CloudVertexMan::createCapsule() {
  void *buffer;
  u32 size;
  grlib::CGLibVtxVertex *vertexBuff = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  grlib::CGLibVtxIndex *indexBuff = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  vertexBuff->createVertexBuff(0x860, 0x10);
  vertexBuff->lock(&buffer, &size);
  f32 *vertex = static_cast<f32 *>(buffer);
  vertex[0] = 0.0f;
  vertex[1] = 1.0f;
  vertex[2] = 0.0f;
  vertex[3] = 1.0f;
  vertex += 4;
  for (u32 i = 1; i < 12; i++) {
    int k = i > 5 ? i - 1 : i;
    f32 angle = static_cast<f32>(k) / 12.0f * 3.1415927f;
    f32 y = cosf(angle);
    f32 r = sinf(angle);
    f32 w = i > 5 ? 0.0f : 1.0f;
    for (u32 j = 0; j < 12; j++) {
      f32 theta = static_cast<f32>(j) / 12.0f * 6.2831853f;
      f32 sinTheta = sinf(theta);
      f32 cosTheta = cosf(theta);
      vertex[0] = r * sinTheta;
      vertex[1] = y;
      vertex[2] = r * cosTheta;
      vertex[3] = w;
      vertex += 4;
    }
  }
  vertex[0] = 0.0f;
  vertex[1] = -1.0f;
  vertex[2] = 0.0f;
  vertex[3] = 0.0f;
  vertexBuff->unlock();
  indexBuff->createIndexBuff(0x318, GRL_PRIMITIVE_TRIANGLES, GRL_INDEX_FORMAT_U16);
  indexBuff->lock(&buffer, &size);
  u16 *index = static_cast<u16 *>(buffer);
  int n = 0;
  for (int i = 0; i < 12; i++) {
    int next = i + 1;
    if (next == 12) {
      next = 0;
    }
    index[n++] = 0;
    index[n++] = next + 1;
    index[n++] = i + 1;
    index[n + 33] = 133;
    index[n + 34] = i + 121;
    index[n + 35] = next + 121;
  }
  n += 36;
  for (int i = 1; i < 11; i++) {
    int topBase = (i - 1) * 12 + 1;
    int bottomBase = i * 12 + 1;
    for (int j = 0; j < 12; j++) {
      int next = j == 11 ? 0 : j + 1;
      index[n++] = topBase + j;
      index[n++] = topBase + next;
      index[n++] = ((bottomBase + j));
      index[n++] = bottomBase + j;
      index[n++] = ((topBase + next));
      index[n++] = bottomBase + next;
    }
  }
  indexBuff->unlock();
  unknown00[6] = vertexBuff;
  unknown48[6] = indexBuff;
}

void CloudVertexMan::createHalfSphere() {
  unknown00[5] = new (CloudMan::get()->unknown10) grlib::CGLibVtxVertex();
  unknown48[5] = new (CloudMan::get()->unknown10) grlib::CGLibVtxIndex();
  unknown00[5]->createVertexBuff(0x60c, 0xc);
  void *buffer;
  u32 size;
  unknown00[5]->lock(&buffer, &size);
  f32 *vertex = static_cast<f32 *>(buffer);
  vertex[0] = 0.0f;
  vertex[1] = 1.0f;
  vertex[2] = 0.0f;
  int v = 3;
  for (int i = 1; i < 9; i++) {
    f32 angle = static_cast<f32>(i) / 16.0f * 3.1415927f;
    f32 y = cosf(angle);
    f32 r = sinf(angle);
    for (int j = 0; j < 16; j++) {
      f32 theta = static_cast<f32>(j) / 16.0f * 6.2831853f;
      f32 sinTheta = sinf(theta);
      f32 cosTheta = cosf(theta);
      vertex[v] = r * sinTheta;
      vertex[v + 1] = y;
      vertex[v + 2] = r * cosTheta;
      v += 3;
    }
  }
  unknown00[5]->unlock();
  unknown48[5]->createIndexBuff(0x2d0, GRL_PRIMITIVE_TRIANGLES, GRL_INDEX_FORMAT_U16);
  unknown48[5]->lock(&buffer, &size);
  u16 *index = static_cast<u16 *>(buffer);
  int n = 0;
  for (int i = 0; i < 16; i++) {
    int next = i + 1;
    if (next == 16) {
      next = 0;
    }
    index[n++] = 0;
    index[n++] = next + 1;
    index[n++] = i + 1;
  }
  for (int i = 1; i < 8; i++) {
    int topBase = (i - 1) * 16 + 1;
    int bottomBase = i * 16 + 1;
    for (int j = 0; j < 16; j++) {
      int next = j == 15 ? 0 : j + 1;
      index[n++] = ((topBase + j));
      index[n++] = topBase + next;
      index[n++] = bottomBase + j;
      index[n++] = ((bottomBase + j));
      index[n++] = topBase + next;
      index[n++] = (bottomBase + next);
    }
  }
  unknown48[5]->unlock();
}

void CloudVertexMan::bindVertexList(CloudVertexType type) { grlib::CGLibCtlVertex::setVertex(*unknown00[type]); }

void CloudVertexMan::renderIndexList(CloudVertexType type) { unknown48[type]->drawIndex(); }

} // namespace cloud
