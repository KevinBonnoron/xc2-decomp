#pragma once
#include <stddef.h>

namespace grlib {
class CGLibVtxIndex;
class CGLibVtxVertex;
} // namespace grlib

namespace cloud {

enum CloudVertexType {
  CLOUD_VERTEX_TYPE_UNKNOWN_0 = 0, // Inferred role: vertex type 0; original enumerator name unknown.
  CLOUD_VERTEX_TYPE_UNKNOWN_1 = 1, // Inferred role: vertex type 1; original enumerator name unknown.
  CLOUD_VERTEX_TYPE_UNKNOWN_2 = 2, // Inferred role: vertex type 2; original enumerator name unknown.
  CLOUD_VERTEX_TYPE_UNKNOWN_3 = 3, // Inferred role: vertex type 3; original enumerator name unknown.
  CLOUD_VERTEX_TYPE_UNKNOWN_5 = 5, // Inferred role: vertex type 5; original enumerator name unknown.
  CLOUD_VERTEX_TYPE_UNKNOWN_8 = 8, // Inferred role: vertex type 8; original enumerator name unknown.
};

class CloudVertexMan {
public:
  CloudVertexMan();
  ~CloudVertexMan();
  void createVertexList();
  void releaseVertexList();
  void createSphere();
  void createCapsule();
  void createHalfSphere();
  void bindVertexList(CloudVertexType type);
  void renderIndexList(CloudVertexType type);

  grlib::CGLibVtxVertex *unknown00[9]; // Inferred role: vertex lists indexed by CloudVertexType; original member name unknown.
  grlib::CGLibVtxIndex *unknown48[9];  // Inferred role: index lists indexed by CloudVertexType; original member name unknown.
};

static_assert(offsetof(CloudVertexMan, unknown00) == 0x00, "");
static_assert(offsetof(CloudVertexMan, unknown48) == 0x48, "");
static_assert(sizeof(CloudVertexMan) == 0x90, "");

} // namespace cloud
