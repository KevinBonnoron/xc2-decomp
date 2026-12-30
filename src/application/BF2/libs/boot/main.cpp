#include <stdlib.h>
#include <string.h>

#include "boot/boot_option.h"
#include "device/nx/dev_graph_nx.h"
#include "device/nx/file_loader.h"
#include "ml/dev_file_th.h"
#include "ml/dev_perf.h"
#include "ml/device.h"
#include "ml/ini_parser.h"
#include "ml/ml_mem.h"
#include "ml/proc_desktop.h"
#include "ml/work_cpu.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm/mm_std_base.h"
#include "mm_mtl/fixstr.h"
#include "nn/init.h"
#include "nn/mem.h"
#include "nn/os.h"
#include "nn/result.h"
#include "types.h"
#include "vm/vm.h"

namespace _main {

extern mm::mtl::FixStr<256> g_AutorunApp;
extern ml::ProcDesktop::DESKTOP_ICON_DEF s_aIconDef[];

const char *getRevison() {
  static mm::mtl::FixStr<128> revision;
  // __DATE__ and __TIME__ of the original build.
  revision.format("%s %s", "Oct  3 2017", "18:52:23");
  return revision.c_str();
}

} // namespace _main

void AdjustLaunchDlgCpp() {}

void DebugWindowBattleCpp() {}

namespace main_detail {

u64 gCapableMemorySize;
int gMsgDisp;
int gInfDisp;

bool strToInt(const char *string, int &value) {
  char *end;
  value = strtol(string, &end, 0);
  return end != string;
}

} // namespace main_detail

// Inferred role: asks the allocator for its free sizes and drops them; original name unknown.
static inline void unknown001() {
  nn::mem::StandardAllocator *allocator = nn::init::GetAllocator();
  if (allocator != nullptr) {
    allocator->GetAllocatableSize();
    allocator->GetTotalFreeSize();
  }
}

extern "C" void nninitStartup() {
  nn::os::MemoryInfo info;
  nn::os::QueryMemoryInfo(&info);
  u64 size = (info.unknown00 - info.unknown08) & ~static_cast<u64>(0x1fffff);
  nn::Result result = nn::os::SetMemoryHeapSize(size);
  MM_ASSERT(result.IsSuccess());
  main_detail::gCapableMemorySize = size;
  size -= 0x6400000;
  u64 address;
  result = nn::os::AllocateMemoryBlock(&address, size);
  MM_ASSERT(result.IsSuccess());
  nn::init::InitializeAllocator(reinterpret_cast<void *>(address), size);
  unknown001();
}

extern "C" void nnMain() {
  ml::ProcDesktop::setBuildRevision(_main::getRevison());
  ml::MlMem::initialize();
  ml::Device::InitParam initParam;
  initParam.unknown00 = 1;
  initParam.unknown18 = 0x400000;
  initParam.unknown20 = 0x10;
  ml::Device::initializeSDK(initParam);

  mm::mtl::FixStr<128> iniPath("rom:/boot.ini");
  _main::g_AutorunApp = "Title";
  mm::mtl::FixStr<256> romdataPath;
  mm::mtl::FixStr<256> romdataPathLocal;
  mm::mtl::FixStr<256> romdataPathMaster;
  char currentPath[0x400] = {};

  static const mm::mtl::FixStr<32> switches[] = {"No", "Yes"};
  {
    ml::detail::FileLoader loader(iniPath.c_str());
    loader.readFile();
    if (loader.unknown08) {
      char *data = static_cast<char *>(loader.unknown10);
      int size = loader.unknown18;
      BootOption::get().m_iniParser.parse(data, size);
    }
  }
  romdataPath = BootOption::get().m_iniParser.getKeyValue("bootopt", "RomdataPath");
  romdataPathLocal = BootOption::get().m_iniParser.getKeyValue("bootopt", "RomdataPathLocal");
  romdataPathMaster = BootOption::get().m_iniParser.getKeyValue("bootopt", "RomdataPathMaster");
  const char *autorun = BootOption::get().m_iniParser.getKeyValue("release", "Autorun");
  if (*autorun != '\0') {
    _main::g_AutorunApp = autorun;
  }
  const char *message = BootOption::get().m_iniParser.getKeyValue("release", "MLMSG");
  if (*message != '\0') {
    if (strcmp(switches[1].c_str(), message) == 0) {
      main_detail::gMsgDisp = 1;
    } else if (strcmp(switches[0].c_str(), message) == 0) {
      main_detail::gMsgDisp = -1;
    }
  }
  const char *information = BootOption::get().m_iniParser.getKeyValue("release", "MLINF");
  if (*information != '\0') {
    if (strcmp(switches[1].c_str(), information) == 0) {
      main_detail::gInfDisp = 1;
    } else if (strcmp(switches[0].c_str(), information) == 0) {
      main_detail::gInfDisp = -1;
    }
  }

  if (romdataPath.empty()) {
    romdataPath = currentPath;
  }
  if (romdataPath.empty()) {
    romdataPath = "C:/MonolithSoft/BF2/romdata/";
  }
  ml::dvfl_detail::unknown108(romdataPath);
  ml::dvfl_detail::unknown108(romdataPathLocal);
  ml::dvfl_detail::unknown108(romdataPathMaster);

  ml::DevFileTh::initializePath("rom:/", true);
  ml::DevFileTh::SetupParam setupParam;
  setupParam.unknown00 = 4;
  setupParam.unknown05 = false;
  ml::DevFileTh::setup(setupParam);
  ml::DevFileTh::registArchive(ml::MEDIA_UNKNOWN_0, "bf2.arh", "bf2.ard", "rom:/");
  ml::ProcDesktop::dispInfo(true);
  ml::WorkUtil::setDispLogH(false);
  ml::WorkRoot::setThreadRender(true);
  ml::WorkCpu::setRenderSubCpu(true);
  ml::WorkRoot::setInfiniteLoop(false);
  ml::WorkRoot::setErrorRestart(false);
  ml::WorkRoot::setErrorLogSD(false);
  ml::WorkRoot::setBlueScreen(false);
  ml::ProcDesktop::autorun("");
  ml::WorkRoot::setBlueScreen(true);
  ml::WorkRoot::setInfiniteLoop(true);
  ml::WorkRoot::setErrorRestart(false);
  ml::WorkRoot::setInfiniteLoop(true);
  ml::WorkRoot::setBlueScreen(false);
  ml::WorkRoot::setErrorRestart(true);
  ml::ProcDesktop::dispInfo(false);
  if (!_main::g_AutorunApp.empty()) {
    ml::ProcDesktop::autorun(_main::g_AutorunApp.c_str());
  }
  ml::WorkCpu::setRenderSubCpu(true);
  ml::WorkRoot::setThreadRender(true);
  ml::ProcDesktop::entryTable(_main::s_aIconDef, false);
  ml::ProcDesktop::setStartNotify(
      [] {
        unknown001();
        ml::DevPerf::setPerfConfig(static_cast<ml::DevPerfMode>(1), static_cast<ml::DevPerfConfig>(1));
        vmInit();
      },
      [] {},
      [] {});
  ml::DevGraphNx::entrySasakiFont("/font/font_binary2.txt");

  ml::WorkRootParam rootParam = {false, nullptr, 0x8c400000, nullptr, 0xd800000, nullptr, 0x20000000, 0x2000000};
  ml::WorkRoot::run(&rootParam);
  ml::MlMem::terminate();
  ml::Device::finalizeSDK();
  quick_exit(0);
}
