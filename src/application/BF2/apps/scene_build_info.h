#pragma once
#include <stddef.h>

#include "ml/scn.h"
#include "mm_math/mm_col4.h"
#include "types.h"

namespace apps {

// Name given by the xc2 symbol _ZN4apps17FrameworkLauncher12getBuildInfoEv. Layout from the defaults that apps::LauncherApp::LauncherApp (1.0.0: 0x7100001c90,
// the copy at 0x6a8 of the object) and tl::TitleApp::wkStandbyLogin (0x71001423ec, a stack copy) store, and from apps::FrameworkLauncher::mlthFnBuild (0x71000009f8):
// it copies the 0x48 bytes at 0x08 into a ml::ScnSetup with the implicit copy assignment (a 12 byte run, the handle, the FixStr<32>, the run of three words, the
// handle and the flag) and the 16 bytes at 0x50 into the back colour of the view. The constructor stores the defaults of ScnSetup (0x300000, 0x14000000, 0x80, 0x1000,
// true) and never the colour. The members are otherwise unknown.
struct SceneBuildInfo {
  SceneBuildInfo() : unknown00(0x7e), unknown60(0x40) {}

  u32 unknown00;          // Inferred role: flags; original member name unknown.
  ml::ScnSetup unknown08; // Inferred role: scn setup; original member name unknown.
  mm::Col4 unknown50;     // Inferred role: back color of the view, copied when bit 0 of the flags is set; original member name unknown.
  u32 unknown60;          // Inferred role: child count of the view; original member name unknown.
};

static_assert(offsetof(SceneBuildInfo, unknown08) == 0x08, "");
static_assert(offsetof(SceneBuildInfo, unknown50) == 0x50, "");
static_assert(offsetof(SceneBuildInfo, unknown60) == 0x60, "");
static_assert(sizeof(SceneBuildInfo) == 0x68, "");

} // namespace apps
