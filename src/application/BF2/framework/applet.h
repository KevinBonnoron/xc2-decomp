#pragma once
#include <stddef.h>

#include "ml/work_event.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace ml {
class Scn;
class WinProc;
} // namespace ml

namespace fw {

class Framework;
class unknown076;
struct UpdateInfo;

class Applet : public ml::IWorkEvent {
public:
  Applet() : unknown08(false), unknown0c(false), unknown8c(0), unknown90(nullptr), unknown98(nullptr), unknowna0(nullptr), unknowna8(), unknownb0(nullptr) {}

  virtual void initializeResource(const Framework &framework);
  virtual void initialize(const Framework &framework) = 0;
  virtual void finalize(const Framework &framework) = 0;
  virtual bool isInitialized();
  virtual void enter();
  virtual void preUpdate(const UpdateInfo &info);
  virtual void update(const UpdateInfo &info) = 0;
  virtual void postUpdate(const UpdateInfo &info);
  virtual void tail(const UpdateInfo &info);

  bool unknown08; // Inferred role: closed; original member name unknown.
  u8 _09[0x0c - 0x09];
  bool unknown0c; // Role and original member name unknown.
  u8 _0d[0x8c - 0x0d];
  u32 unknown8c;               // Role and original member name unknown.
  ml::WinProc *unknown90;      // Inferred role: win proc of the framework; original member name unknown.
  ml::Scn *unknown98;          // Inferred role: scn of the framework; original member name unknown.
  void *unknowna0;             // Inferred role: copy of Framework::unknown60; original member name and type unknown.
  mtl::ALLOC_HANDLE unknowna8; // Inferred role: mem handle of the framework; original member name unknown.
  unknown076 *unknownb0;       // Inferred role: launcher of the framework; original member name unknown.
};

static_assert(offsetof(Applet, unknown08) == 0x08, "");
static_assert(offsetof(Applet, unknown0c) == 0x0c, "");
static_assert(offsetof(Applet, unknown8c) == 0x8c, "");
static_assert(offsetof(Applet, unknown90) == 0x90, "");
static_assert(offsetof(Applet, unknowna8) == 0xa8, "");
static_assert(offsetof(Applet, unknownb0) == 0xb0, "");
static_assert(sizeof(Applet) == 0xb8, "");

} // namespace fw
