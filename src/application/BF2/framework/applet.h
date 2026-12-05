#pragma once
#include <stddef.h>

#include "ml/work_event.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace ml {
class Scn;
class WinProc;
class WinView;
} // namespace ml

namespace fw {

class Framework;
struct UpdateInfo;

class Applet : public ml::IWorkEvent {
public:
  Applet() : unknown08(false), unknown0c(false), unknown8c(0), m_winProc(nullptr), m_scn(nullptr), m_winView(nullptr), m_ALLOC_HANDLE(), unknownb0(nullptr) {}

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
  u32 unknown8c; // Role and original member name unknown.

  // The four members below take their names from their types (AGENTS.md); no accessor or string names them. Evidence:
  // apps::FrameworkLauncher::create<tl::TitleApplet>() (0x710014258c) fills them from fw::Framework::unknown50 (a WinProc),
  // m_scn, unknown60 (a WinView) and m_ALLOC_HANDLE, and tl::TitleApplet::initialize() (0x7100142c50) copies the first
  // three into a gf::GfSetupParam (Scn, WinView, WinProc) and sets the view's mm::Col4 back color at 0x514.
  ml::WinProc *m_winProc;
  ml::Scn *m_scn;
  ml::WinView *m_winView;
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE;
  void *unknownb0; // Inferred role: launcher, from fw::Framework::unknown70; original member name unknown.
};

static_assert(offsetof(Applet, unknown08) == 0x08, "");
static_assert(offsetof(Applet, unknown0c) == 0x0c, "");
static_assert(offsetof(Applet, unknown8c) == 0x8c, "");
static_assert(offsetof(Applet, m_winProc) == 0x90, "");
static_assert(offsetof(Applet, m_scn) == 0x98, "");
static_assert(offsetof(Applet, m_winView) == 0xa0, "");
static_assert(offsetof(Applet, m_ALLOC_HANDLE) == 0xa8, "");
static_assert(offsetof(Applet, unknownb0) == 0xb0, "");
static_assert(sizeof(Applet) == 0xb8, "");

} // namespace fw
