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
class unknown076;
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

  // The four members below are named after their game types (decision 58): each is the only member of its type in the class.
  // Evidence: apps::FrameworkLauncher::create<tl::TitleApplet>() (0x710014258c) fills them from Framework::unknown50, unknown58,
  // unknown60 and m_ALLOC_HANDLE, and tl::TitleApplet::initialize() (0x7100142c50) copies the first three into a gf::GfSetupParam
  // and sets the mm::Col4 of the view at 0x514.
  ml::WinProc *m_winProc;
  ml::Scn *m_scn;
  ml::WinView *m_winView;
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE;
  unknown076 *unknownb0; // Inferred role: launcher of the framework; original member name unknown.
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
