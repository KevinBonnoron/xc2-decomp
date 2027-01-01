#include "ml/work_cpu.h"
#include "mtl/mem_release.h"

#include <algorithm>

#include "ml/critical_section.h"
#include "ml/dev_clock.h"
#include "ml/dev_file_th.h"
#include "ml/dev_graph.h"
#include "ml/dev_perf.h"
#include "ml/error_cb.h"
#include "ml/fixed_size_alloc.h"
#include "ml/ml_mem.h"
#include "ml/reslist.h"
#include "ml/thread_util.h"
#include "ml/threadval.h"
#include "ml/work_background.h"
#include "ml/work_control.h"
#include "ml/work_cpu_thread.h"
#include "ml/work_infomation.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm/mm_std_base.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep
#include "mtl/mem_manager.h"
#include "nn/diag.h"
#include "nn/oe.h"
#include "nn/os.h"
#include "nn/time_span.h"

// The imports of ml::WorkCpu::updateMessage (0x7100775464) that include/nn does not declare, from their mangled names; the names and signatures follow
// open-ead/nnheaders.
namespace nn {
namespace oe {

enum Message {
  MessageExitRequest = 4,
  MessageFocusStateChanged = 15,
  MessageResume = 16,
  MessageOperationModeChanged = 30,
  MessagePerformanceModeChanged = 31,
};

bool TryPopNotificationMessage(u32 *message);
void LeaveExitRequestHandlingSection();

} // namespace oe
} // namespace nn

namespace ml {

WorkCpuThread *WorkCpu::getCpuThread(CPUID cpuId) {
  WorkCpu *cpu = get();
  u32 index = cpuId - CPUID_UNKNOWN_1;
  return cpu->unknown1740[index];
}

void WorkCpu::removeCpu(CPUID cpu, WorkCpuThread *) { get()->unknown1740[cpu - CPUID_UNKNOWN_1] = nullptr; }

namespace _mlwcpu {

bool s_bEnableLib;
bool s_bEShop;
bool s_bStallRender;
long s_aHearBeat[3];
s32 s_cpuStall;
bool s_bBackGround;
bool s_aInfinite[3];
bool s_bErrorCB;

CriticalSection &getSwapLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getHeartBeatLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getListGrpLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getJobBufLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getListenerLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getSuspendJobLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getTermThreadLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getAutoExecLock() {
  static CriticalSection lock;
  return lock;
}

CriticalSection &getWaitingJobLock() {
  static CriticalSection lock;
  return lock;
}

} // namespace _mlwcpu

// Evidence for the body statements (0x710076eedc): the game calls CriticalSectionNC::CriticalSectionNC for the last member (0x710076f77c) and only
// afterwards zeroes m_jobTrans (0x2028), unknown1740 and the eight clocks from unknown2048 to m_syncClock (0x710076f780-0x710076f7b4, stores
// that cannot move over the call): they are statements of the body, not member initialisers. Measured: with them in the initialiser list ours
// stores unknown1738 and m_thread (both 1) as one 64-bit store and writes the clocks as a memset call (689 instructions); as body statements
// the two stay separate 32-bit stores like in the game's 0x710076effc and the function has the game's 672 instructions.
WorkCpu::WorkCpu(const char *name, WorkObj *parent)
    : WorkObj(name, parent, 0x10), unknown1b0(0), unknown1b4(), unknown1b8(), m_cpuNum(0), unknown1738(DO_THREAD_UNKNOWN_1), m_thread(DO_THREAD_UNKNOWN_1), unknown1758(-1), unknown175c(-1),
      unknown1760(false), m_even(0), m_TJOB(nullptr), unknown1958(0), unknown195c(0), unknown2020(0), unknown2030(0.0f), unknown2034(0.0f), unknown2038(0.0f), unknown203c(0.0f), unknown2040(false),
      unknown2088(0), m_frameCount(0) {
  for (int i = 0; i < 2; i++) {
    m_jobTrans[i] = 0;
  }
  for (int i = 0; i < 3; i++) {
    unknown1740[i] = nullptr;
  }
  for (int i = 0; i < 5; i++) {
    unknown2048[i] = 0;
  }
  m_tailStartClock = 0;
  m_tailEndClock = 0;
  m_syncClock = 0;
  for (int i = 0; i < 3; i++) {
    _mlwcpu::s_aHearBeat[i] = 0;
  }
  // The game stores s_aInfinite[0..1] as one strh and s_aInfinite[2] as one strb (0x710076f7c4-0x710076f7c8), which three statements in index order
  // reproduce. Forms tried with clang 3.9.1, all measured: a loop over the three flags, memset, std::fill and `a[0] = a[1] = a[2] = false` expand
  // as strb [2] then strh [0] (first difference at 0x710076f7c4), and memset placed before the s_aHearBeat loop moves the load of the s_aInfinite
  // address (0x710076f788); the loop over s_aHearBeat (24 bytes, str then stp) matches.
  _mlwcpu::s_aInfinite[0] = false;
  _mlwcpu::s_aInfinite[1] = false;
  _mlwcpu::s_aInfinite[2] = false;
  unknown2020 = ThreadUtil::getCurrentID();
  _mlwcpu::getSuspendJobLock().setCostIgnore(true);
  _mlwcpu::getListGrpLock().setCostIgnore(true);
  _mlwcpu::getJobBufLock().setCostIgnore(true);
  _mlwcpu::getAutoExecLock().setCostIgnore(true);
  unknown2098 = std::chrono::system_clock::now();
}

WorkCpu::~WorkCpu() {
  if (unknown1b4.isValid()) {
    mtl::MemManager::erase(unknown1b4);
    unknown1b4 = mtl::ALLOC_HANDLE();
  }
  if (unknown1b8.isValid()) {
    mtl::MemManager::erase(unknown1b8);
    unknown1b8 = mtl::ALLOC_HANDLE();
  }
}

bool WorkCpu::s_bRenderSubCpu;

bool WorkCpu::isInitialized() {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return false;
  }

  for (u32 i = 0; i < cpu->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (thread == nullptr || thread->wkIsWaitException() || !thread->wkIsActive()) {
      return false;
    }
  }

  return true;
}

void WorkCpu::stallRender() { _mlwcpu::s_bStallRender = true; }

bool WorkCpu::isGotoEShop() { return _mlwcpu::s_bEShop; }

void WorkCpu::gotoEShop() { _mlwcpu::s_bEShop = true; }

void WorkCpu::setEnableSystem() { _mlwcpu::s_bEnableLib = true; }

bool WorkCpu::isEnableSystem() { return _mlwcpu::s_bEnableLib; }

u64 WorkCpu::getCurrentThreadId() { return ThreadUtil::getCurrentID(); }

u64 WorkCpu::getMainThreadId() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return cpu->unknown2020;
  }

  return 0;
}

bool WorkCpu::checkTermThread() { return true; }

void WorkCpu::setProfiler(bool isProfiler) {}

f32 WorkCpu::getAllCostSec() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return cpu->unknown2034;
  }

  return 0.0f;
}

void WorkCpu::setRenderSubCpu(bool isRenderSubCpu) { s_bRenderSubCpu = isRenderSubCpu; }

mtl::ALLOC_HANDLE WorkCpu::getMemWork() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return cpu->unknown1b4;
  }

  return mtl::ALLOC_HANDLE();
}

mtl::ALLOC_HANDLE WorkCpu::getMemStack() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return cpu->unknown1b8;
  }

  return mtl::ALLOC_HANDLE();
}

CPUID WorkCpu::getMainCPUID() { return CPUID_UNKNOWN_1; }

CPUID WorkCpu::getRenderCPUID() {
  if (s_bRenderSubCpu) {
    u32 cpuNum = get()->m_cpuNum;
    if (cpuNum > 2) {
      return CPUID_UNKNOWN_3;
    }

    if (cpuNum == 2) {
      return CPUID_UNKNOWN_2;
    }
  }

  return CPUID_UNKNOWN_1;
}

CPUID WorkCpu::getSubWorkCPUID() {
  for (u32 id = 2; id <= 3; id++) {
    if (id <= get()->m_cpuNum && id != getRenderCPUID()) {
      return static_cast<CPUID>(id);
    }
  }
  return CPUID_UNKNOWN_1;
}

u32 WorkCpu::getCpuNum() { return get()->m_cpuNum; }

// 0x7100775b50, 85 instructions: the inlined getRenderCPUID tests the render flag in every iteration, so the loop is unswitched into the two
// mask loops of the game. The bit of the cpu is its index (the main cpu has bit 0 and is never part of the mask).
u32 WorkCpu::getUnuseCpuBit() {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return 0;
  }
  u32 bits = 0;
  for (u32 i = 1; i < cpu->m_cpuNum; i++) {
    if (i + 1 != getRenderCPUID()) {
      bits |= 1 << i;
    }
  }
  return bits;
}

void WorkCpu::setThread(DO_THREAD thread) { get()->m_thread = thread; }

DO_THREAD WorkCpu::getThread() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return cpu->unknown1738;
  }

  return static_cast<DO_THREAD>(0);
}

u32 WorkCpu::getEven() { return get()->m_even; }

bool WorkCpu::isShutdown() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return (cpu->unknown1b0 & 0x2) != 0;
  }

  return false;
}

u32 WorkCpu::getFrameCountU32() { return get()->m_frameCount; }

const unsigned long &WorkCpu::getFrameCount() { return get()->m_frameCount; }

u32 WorkCpu::getOdd() { return get()->m_even == 0; }

bool WorkCpu::isBackground() { return _mlwcpu::s_bBackGround; }

void WorkCpu::syncSubCpu() {}

void WorkCpu::setHeartBeatCpu(CPUID cpu) { DevClock::getClockNow(_mlwcpu::s_aHearBeat[cpu - 1]); }

u32 WorkCpu::getJobTrans() { return get()->m_jobTrans[getOdd()]; }

const long &WorkCpu::getBeginClock(bool isCurrent) {
  WorkCpu *cpu = get();
  int index = isCurrent ? 0 : 4;
  return cpu->unknown2048[index];
}

const long &WorkCpu::getTailStartClock() { return get()->m_tailStartClock; }

const long &WorkCpu::getTailEndClock() { return get()->m_tailEndClock; }

const long &WorkCpu::getSyncClock() { return get()->m_syncClock; }

void WorkCpu::errorCB() {
  WorkCpu *cpu = get();
  if (cpu != nullptr && !_mlwcpu::s_bErrorCB) {
    _mlwcpu::s_bErrorCB = true;
    CPUID cpuId = getCurrentCPUID();
    u64 threadId = ThreadUtil::getCurrentID();
    CSNC lock(cpu->m_criticalSectionNC);
    for (mm::mtl::FixedList<IErrorCB *, 32>::iterator it = cpu->unknown20a0.begin(); it != cpu->unknown20a0.end(); ++it) {
      (*it)->errcbCallback(cpuId, threadId);
    }
  }
}

CPUID WorkCpu::getCurrentCPUID() {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return CPUID_UNKNOWN_0;
  }

  u64 threadId = ThreadUtil::getCurrentID();
  for (u32 i = 0; i < cpu->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (thread != nullptr && thread->getThreadID() == threadId) {
      return thread->getCPUID();
    }
  }

  return ThreadUtil::getCurrentCPUID();
}

bool WorkCpu::isStackAdr(void *address, CPUID cpuId) {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    for (u32 i = 0; i < cpu->m_cpuNum; i++) {
      WorkCpuThread *thread = cpu->unknown1740[i];
      if (thread != nullptr && (cpuId == CPUID_UNKNOWN_0 || thread->getCPUID() == cpuId)) {
        u64 stackAddress;
        u64 stackSize;
        thread->getStackInfo(stackAddress, stackSize);
        u64 target = reinterpret_cast<u64>(address);
        if (stackAddress <= target && stackAddress + stackSize > target) {
          return true;
        }
      }
    }
  }

  return false;
}

bool WorkCpu::getStackInfo(u64 threadId, u64 &address, u64 &size) {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return false;
  }

  for (u32 i = 0; i < cpu->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (thread != nullptr && thread->getThreadID() == threadId) {
      thread->getStackInfo(address, size);
      return true;
    }
  }

  return true;
}

u64 WorkCpu::getThreadId(CPUID cpuId) {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return 0;
  }

  if (cpuId == CPUID_UNKNOWN_1) {
    return cpu->unknown2020;
  }

  for (u32 i = 1; i < cpu->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (thread == nullptr) {
      continue;
    }
    if (thread->getCPUID() == cpuId) {
      return thread->getThreadID();
    }
  }

  return 0;
}

bool WorkCpu::isStackOverFlow() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    u64 threadId = ThreadUtil::getCurrentID();
    for (u64 i = 0; i < cpu->m_cpuNum; i++) {
      WorkCpuThread *thread = cpu->unknown1740[i];
      if (thread != nullptr && thread->getThreadID() == threadId) {
        return thread->isStackOverFlow();
      }
    }
    ThreadUtil::getCurrentCPUID();
  }

  return false;
}

CPUID WorkCpu::getJobCPUID() {
  WorkCpu *cpu = get();
  CPUID result = CPUID_UNKNOWN_0;
  u32 minJobNum = 10000;
  for (u32 i = 0; i < cpu->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (i == 0 && cpu->unknown1738 == DO_THREAD_UNKNOWN_2) {
      continue;
    }
    u32 jobNum = thread->getJobNum();
    if (minJobNum > jobNum) {
      result = thread->getCPUID();
      minJobNum = jobNum;
    }
  }

  return result;
}

WorkCpu::GRPLIST *WorkCpu::getListGrp(int handle) {
  MM_VERIFY(_mlwcpu::getListGrpLock().isLocked());
  for (mm::mtl::FixedList<GRPLIST, 128>::iterator it = unknown280.begin(); it != unknown280.end(); ++it) {
    if (it->unknown00 == handle) {
      return &*it;
    }
  }

  return nullptr;
}

TJOB *WorkCpu::allocJob() {
  CS lock(_mlwcpu::getJobBufLock());
  u32 *bits = unknown1768.unknown10;
  for (u32 word = 0; word < unknown1768.unknown20; word++, bits++) {
    u32 value = *bits;
    if (value != 0xffffffff) {
      u32 bit = (value & 0xffff) == 0xffff ? 16 : 0;
      for (u32 mask = 1 << bit; bit < 32; bit++, mask <<= 1) {
        if ((mask & value) == 0) {
          unknown1768.unknown24++;
          *bits |= mask;
          return unknown1768.unknown18 + (word * 32 + bit);
        }
      }
    }
  }
  return nullptr;
}

void WorkCpu::freeJob(TJOB *job) {
  CS lock(_mlwcpu::getJobBufLock());
  u32 index = job - unknown1768.unknown18;
  u32 word = index / 32;
  u32 bit = 1 << (index % 32);
  if ((unknown1768.unknown10[word] & bit) != 0) {
    unknown1768.unknown10[word] &= ~bit;
    unknown1768.unknown24--;
  }
}

bool WorkCpu::removeAutoExecGrp(int group) {
  WorkCpu *instance = get();
  if (instance == nullptr) {
    return false;
  }

  CS lock(_mlwcpu::getAutoExecLock());
  for (mm::mtl::FixedList<AUTO_EXEC, 32>::iterator it = instance->unknown17a0.begin(); it != instance->unknown17a0.end(); ++it) {
    if ((*it).unknown00 == group) {
      instance->unknown17a0.erase(it);
      return true;
    }
  }

  return false;
}

bool WorkCpu::entryAutoExecGrp(int handle, CPUID cpu, u32 priority) {
  WorkCpu *instance = get();
  if (instance == nullptr) {
    return false;
  }

  CS lock(_mlwcpu::getAutoExecLock());
  AUTO_EXEC value;
  value.unknown00 = handle;
  value.unknown04 = priority;
  // The game walks the list to its end before the insertion (a loop without a body), like registErrorCB.
  mm::mtl::FixedList<AUTO_EXEC, 32>::iterator last = instance->unknown17a0.begin();
  for (; last != instance->unknown17a0.end(); ++last) {
  }
  if (!instance->unknown17a0.empty() && priority <= (*instance->unknown17a0.begin()).unknown04) {
    instance->unknown17a0.push_front(value);
  } else {
    for (mm::mtl::FixedList<AUTO_EXEC, 32>::iterator it = instance->unknown17a0.begin(); it != instance->unknown17a0.end(); ++it) {
      if (priority <= (*it).unknown04) {
        instance->unknown17a0.insert(it, value);
        return true;
      }
    }
    instance->unknown17a0.push_back(value);
  }
  return true;
}

bool WorkCpu::entryJobThread(int handle, u32 (*function)(void *, void *), u32 priority, void *argument, void *userData, CPUID cpu, bool isDebug, bool isBackground) {
  CS lock(_mlwcpu::getListGrpLock());
  GRPLIST *group = get()->getListGrp(handle);
  TJOB *job = get()->allocJob();
  job->unknown08 = priority;
  job->unknown00 = function;
  job->unknown10 = argument;
  job->unknown18 = userData;
  job->unknown24 = handle;
  job->unknown28 = unknown001(mm::Col3::yellow);
  job->unknown30 = cpu;
  job->unknown38 = cpu;
  job->unknown34 = isDebug;
  job->unknown3c = isBackground;
  u32 next = ++group->unknown04;
  if (next >= get()->m_cpuNum) {
    next = 1;
  }
  group->unknown04 = next;
  u32 index;
  if (cpu == CPUID_UNKNOWN_0) {
    index = 0;
    if (get()->unknown1738 != DO_THREAD_UNKNOWN_0) {
      index = next;
    }
  } else {
    index = cpu - 1;
  }
  // The list is kept in priority order, a new job going before those of its priority.
  reslist<TJOB *> *jobs = group->unknown08[index];
  reslist<TJOB *>::Node *first = jobs->begin();
  if (jobs->size() != 0 && first->value->unknown08 >= priority) {
    jobs->insert(jobs->begin(), job);
  } else {
    // The two insertions stay apart: one test `it == jobs->m_end || ...` gives 214 instructions against 231.
    for (reslist<TJOB *>::Node *it = first;; it = it->getNext()) {
      if (it == jobs->m_end) {
        jobs->insert(it, job);
        break;
      }
      if (priority <= it->value->unknown08) {
        jobs->insert(it, job);
        break;
      }
    }
  }
  get()->m_TJOB = job;
  return true;
}

void WorkCpu::setJobSuspendEnable(u32 mask, bool isEnable) {
  WorkCpu *instance = get();
  if (instance != nullptr) {
    CS lock(_mlwcpu::getSuspendJobLock());
    if (isEnable) {
      instance->unknown1958 |= mask;
    } else {
      instance->unknown1958 &= ~mask;
    }
  }
}

bool WorkCpu::isJobSuspendEnable(CPUID cpu) {
  WorkCpu *instance = get();
  if (instance == nullptr) {
    return false;
  }

  CS lock(_mlwcpu::getSuspendJobLock());
  return (instance->unknown1958 & (1 << (cpu - 1))) != 0;
}

// 0x7100771460, 156 instructions: WorkCpuThread::isBusyJob is inlined in the loop. The early return for a missing group and the `continue` for
// a missing thread give the cleanup dispatch of the game; `thread != nullptr && thread->isBusyJob(handle)` gives 151 instructions.
bool WorkCpu::isBusyJob(int handle) {
  WorkCpu *cpu = get();
  CS lock(_mlwcpu::getListGrpLock());
  GRPLIST *group = cpu->getListGrp(handle);
  if (group == nullptr) {
    return false;
  }
  for (u32 i = 0; i < get()->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (thread == nullptr) {
      continue;
    }
    if (thread->isBusyJob(handle)) {
      return true;
    }
  }
  return false;
}

// Inferred role: whether a job group (all of them for handle -1) still has a busy job; original name unknown.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. User: WorkCpu::sync (0x71007723d0), in its two loops. The caller holds the lock. Forms tried: the loop written in sync (flag and break; 312 instructions) and
// a helper that takes the lock itself (not inlined, 202).
static bool hasBusyGrp(WorkCpu *cpu, int handle) {
  for (mm::mtl::FixedList<WorkCpu::GRPLIST, 128>::iterator it = cpu->unknown280.begin(); it != cpu->unknown280.end(); ++it) {
    if (handle == -1 || it->unknown00 == handle) {
      if (WorkCpu::isBusyJob(it->unknown00)) {
        return true;
      }
    }
  }
  return false;
}

void WorkCpu::sync(int handle, WKCPU_SYNC sync, CPUID cpuid) {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return;
  }
  WorkCpuThread *mainThread = cpu->unknown1740[0];
  if (mainThread == nullptr) {
    return;
  }

  CPUID current = getCurrentCPUID();
  if (current == CPUID_UNKNOWN_0) {
    for (;;) {
      bool isBusy;
      {
        CS lock(_mlwcpu::getListGrpLock());
        isBusy = hasBusyGrp(cpu, handle);
      }
      if (!isBusy) {
        return;
      }
      nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(10000000));
    }
  }

  while (!_wroot::s_bErrorStop) {
    bool isBusy;
    {
      CS lock(_mlwcpu::getListGrpLock());
      isBusy = hasBusyGrp(cpu, handle);
    }
    if (!isBusy) {
      return;
    }
    if (cpu->unknown1738 == DO_THREAD_UNKNOWN_1 && current == CPUID_UNKNOWN_1 && (cpuid == CPUID_UNKNOWN_0 || current == cpuid)) {
      mainThread->updateDirect(true);
    }
    for (u32 i = 1; i < get()->m_cpuNum; i++) {
      WorkCpuThread *thread = get()->unknown1740[i];
      if (thread->getJobNum() != 0 || thread->hasWorkingJob()) {
        thread->setEvent(true);
      }
    }
    if (sync == WKCPU_SYNC_UNKNOWN_1) {
      nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(1000000));
    } else if (sync == WKCPU_SYNC_UNKNOWN_2) {
      nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(30000000));
    }
  }
}

// 0x710077291c, 158 instructions: the cpus are ordered by the number of waiting jobs of their thread (bubble sort of the 1-based ids kept in an
// array of CPUID, whose lookup is the inlined getCpuThread: a u32 index and the instance read again for every lookup), then the first thread
// that gives a job wins. The counter of the job transfers is indexed through the instance read at the head (0x7100772b3c).
bool WorkCpu::getWaitingJob(TJOB *&job, WorkCpuThread *thread) {
  WorkCpu *cpu = get();
  job = nullptr;
  if (cpu->unknown1738 == DO_THREAD_UNKNOWN_0) {
    return false;
  }
  CS lock(_mlwcpu::getWaitingJobLock());
  CPUID order[16];
  for (int i = 0; i < static_cast<int>(cpu->m_cpuNum); i++) {
    order[i] = static_cast<CPUID>(i + 1);
  }
  bool isSwapped;
  do {
    isSwapped = false;
    for (int i = 0; i < static_cast<int>(cpu->m_cpuNum) - 1; i++) {
      WorkCpuThread *first = getCpuThread(order[i]);
      WorkCpuThread *second = getCpuThread(order[i + 1]);
      if (first != nullptr && second != nullptr && first->m_aboutJobNumC < second->m_aboutJobNumC) {
        CPUID value = order[i];
        order[i] = order[i + 1];
        order[i + 1] = value;
        isSwapped = true;
      }
    }
  } while (isSwapped);
  for (int i = 0; i < static_cast<int>(cpu->m_cpuNum); i++) {
    WorkCpuThread *candidate = getCpuThread(order[i]);
    if (candidate != nullptr) {
      job = candidate->transferJob(thread);
      if (job != nullptr) {
        break;
      }
    }
  }
  if (job == nullptr) {
    return false;
  }
  cpu->m_jobTrans[get()->m_even]++;
  return true;
}

void WorkCpu::wakeup(int cpu) {
  WorkCpu *instance = get();
  if (instance == nullptr) {
    return;
  }
  WorkCpuThread *mainThread = instance->unknown1740[0];
  if (mainThread == nullptr) {
    return;
  }

  if (instance->unknown1738 == DO_THREAD_UNKNOWN_0) {
    {
      CS lock(_mlwcpu::getListGrpLock());
      for (mm::mtl::FixedList<GRPLIST, 128>::iterator it = instance->unknown280.begin(); it != instance->unknown280.end(); ++it) {
        if (cpu == -1 || it->unknown00 == cpu) {
          GRPLIST *group = instance->getListGrp(cpu);
          for (u32 i = 0; i < get()->m_cpuNum; i++) {
            mainThread->addJobThreadList(group->unknown08[i], 1);
          }
          for (u32 i = 0; i < get()->m_cpuNum; i++) {
            instance->unknown1740[i]->addJobThreadList(group->unknown08[i], 2);
          }
        }
      }
    }
    mainThread->updateDirect(false);
  } else {
    bool isAdded[16] = {};
    {
      CS lock(_mlwcpu::getListGrpLock());
      for (mm::mtl::FixedList<GRPLIST, 128>::iterator it = instance->unknown280.begin(); it != instance->unknown280.end(); ++it) {
        if (cpu == -1 || it->unknown00 == cpu) {
          GRPLIST *group = instance->getListGrp(cpu);
          for (u32 i = 0; i < get()->m_cpuNum; i++) {
            isAdded[i] = instance->unknown1740[i]->addJobThreadList(group->unknown08[i], 0);
          }
        }
      }
    }
    for (u32 i = 1; i < instance->m_cpuNum; i++) {
      if (isAdded[i]) {
        instance->unknown1740[i]->setEvent(true);
      }
    }
  }
}

f32 WorkCpu::getJobCost(CPUID cpuId) { return getCpuThread(cpuId)->getJobCost(); }

bool WorkCpu::isSuspendThread(CPUID cpuId) {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return false;
  }

  WorkCpuThread *thread = cpu->unknown1740[cpuId - CPUID_UNKNOWN_1];
  if (thread != nullptr) {
    return thread->isSuspendThread();
  }

  return false;
}

void WorkCpu::beginRender() {
  WorkCpu *cpu = get();
  if (cpu != nullptr && cpu->unknown1758 != -1 && !_mlwcpu::s_bStallRender && (cpu->unknown1b0 & 0x2) == 0) {
    wakeup(cpu->unknown1758);
  }
}

u32 WorkCpu::getCounter() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    return cpu->unknown195c;
  }

  return 0;
}

void WorkCpu::gotoBackground() {}

void WorkCpu::gotoForeground() {}

void WorkCpu::backgroundProcess() {}

void WorkCpu::backgroundProcess(CPUID cpu) {}

u32 WorkCpu::thForeground(void *argument, void *userData) { return 0; }

u32 WorkCpu::thBackground(void *argument, void *userData) { return 0; }

u32 WorkCpu::thSwap(void *argument, void *userData) {
  reslist<IThreadValue *> &list = get()->unknown1c0[reinterpret_cast<u64>(argument)];
  for (reslist<IThreadValue *>::Node *node = list.begin(); node != list.end(); node = node->getNext()) {
    node->value->tvSwap();
  }
  return 0;
}

void WorkCpu::setAfterUpdateRender(bool isAfterUpdateRender) {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    if (isAfterUpdateRender) {
      cpu->unknown1b0 |= 0x10;
    } else {
      cpu->unknown1b0 &= ~0x10;
    }
  }
}

void WorkCpu::endUpdate() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    cpu->unknown1b0 |= 0x20;
    if (!WorkRootState::isThreadRender()) {
      if (cpu->unknown1758 != -1) {
        sync(cpu->unknown1758, WKCPU_SYNC_UNKNOWN_1, CPUID_UNKNOWN_0);
      }
      swapBank();
    }
  }
}

bool WorkCpu::isHomeMenuEnable() { return true; }

int WorkCpu::reqHomeMenuDisable() { return 9999; }

int WorkCpu::reqImm(bool isEnable) { return 9999; }

void WorkCpu::removeHomeMenuDisable(DEFHBM *&handle) {}

void WorkCpu::removeImm(DEFIMM *&handle) {}

void WorkCpu::attachJobCol(const mm::Col3 &color) {
  if (get()->m_TJOB != nullptr) {
    get()->m_TJOB->unknown28 = unknown001(color);
  }
}

s32 WorkCpu::getHeartBeatStall() { return _mlwcpu::s_cpuStall; }

void WorkCpu::clrHeartBeatStall() { _mlwcpu::s_cpuStall = 0; }

u32 WorkCpu::thRender(void *argument, void *userData) {
  WorkCpu *cpu = static_cast<WorkCpu *>(argument);
  if ((cpu->unknown1b0 & 0x10) != 0) {
    long clock;
    DevClock::getClockNow(clock);
    f32 time;
    for (;;) {
      if ((cpu->unknown1b0 & 0x20) != 0) {
        break;
      }
      DevClock::getTimeNow(time, clock);
      if (time > 0.1f) {
        break;
      }
    }
  }
  cpu->unknown1760 = true;
  long clock;
  DevClock::getClockNow(clock);
  WorkRootState::renderWork();
  DevClock::getTimeNow(cpu->unknown2030, clock);
  cpu->unknown1760 = false;
  return 0;
}

void WorkCpu::resumeThread() {
  WorkCpu *cpu = get();
  if (cpu != nullptr && getCurrentCPUID() == CPUID_UNKNOWN_1) {
    for (u32 i = 1; i < cpu->m_cpuNum; i++) {
      cpu->unknown1740[i]->setEvent(true);
    }
  }
}

void WorkCpu::swapBank() {
  CS lock(_mlwcpu::getSwapLock());
  WorkCpu *cpu = get();
  cpu->m_even = cpu->m_even == 0;
  if (cpu->unknown175c != -1) {
    wakeup(cpu->unknown175c);
    sync(cpu->unknown175c, WKCPU_SYNC_UNKNOWN_0, CPUID_UNKNOWN_0);
  }
}

void WorkCpu::beginFrame() {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return;
  }
  cpu->m_jobTrans[cpu->m_even] = 0;
  if ((cpu->unknown1b0 & 0x2) == 0) {
    if (!_mlwcpu::s_bStallRender) {
      DevGraph::cmdExecDisplayList();
    }
  } else if (_mlwcpu::s_bBackGround && !_mlwcpu::s_bStallRender) {
    DevGraph::cmdExecDisplayList();
  }
  DevClock::getClockNow(cpu->unknown2048[0]);
  for (u32 i = 0; i < get()->m_cpuNum; i++) {
    WorkCpuThread *thread = cpu->unknown1740[i];
    if (thread != nullptr) {
      thread->beginUpdate();
    }
  }
  DevGraph::cb(RCB_UNKNOWN_0);
}

void WorkCpu::beginUpdate() {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    for (mm::mtl::FixedList<AUTO_EXEC, 32>::iterator it = cpu->unknown17a0.begin(); it != cpu->unknown17a0.end(); ++it) {
      wakeup((*it).unknown00);
    }
  }
}

void WorkCpu::endRender() {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return;
  }
  if (!WorkRoot::isErrorStop()) {
    if (cpu->unknown1758 != -1 && (cpu->unknown1b0 & 0x2) == 0) {
      sync(cpu->unknown1758, WKCPU_SYNC_UNKNOWN_0, CPUID_UNKNOWN_0);
    }
    if (!WorkRoot::isErrorStop()) {
      DevGraph::cb(RCB_UNKNOWN_4);
      if (!WorkRoot::isErrorStop()) {
        for (mm::mtl::FixedList<AUTO_EXEC, 32>::iterator it = cpu->unknown17a0.begin(); it != cpu->unknown17a0.end(); ++it) {
          sync((*it).unknown00, WKCPU_SYNC_UNKNOWN_0, CPUID_UNKNOWN_0);
        }
      }
    }
  }
  bool isBusy;
  do {
    isBusy = false;
    for (u32 i = 0; i < get()->m_cpuNum; i++) {
      WorkCpuThread *thread = cpu->unknown1740[i];
      if (thread != nullptr && thread->getJobNum() != 0) {
        resumeThread();
        isBusy = true;
      }
    }
  } while (isBusy);
  DevClock::getClockNow(cpu->unknown2048[1]);
}

void WorkCpu::endFrame() {
  WorkCpu *cpu = get();
  if (cpu != nullptr && DevClock::get() != nullptr) {
    DevClock::getClockNow(cpu->unknown2048[2]);
    DevClock::getTimeNow(cpu->unknown2038, cpu->unknown2048[1]);
    DevClock::getTimeNow(cpu->unknown203c, cpu->unknown2048[0]);
    for (u32 i = 0; i < get()->m_cpuNum; i++) {
      WorkCpuThread *thread = cpu->unknown1740[i];
      if (thread != nullptr) {
        thread->calcPerformance(true);
      }
    }
    if (!WorkRoot::isErrorStop()) {
      if (WorkRootState::isThreadRender()) {
        swapBank();
      }
      if (!isShutdown() && !_mlwcpu::s_bStallRender) {
        DevGraph::renderSync();
      }
    }
    cpu->unknown1b0 &= ~0x20;
    get()->unknown1738 = get()->m_thread;
    DevClock::getClockNow(cpu->unknown2048[3]);
    DevGraph::cb(RCB_UNKNOWN_3);
    WorkControl::endFrame();
    DevClock::getTimeNow(cpu->unknown2034, cpu->unknown2048[0]);
    cpu->unknown2048[4] = cpu->unknown2048[0];
    cpu->m_tailStartClock = cpu->unknown2048[1];
    cpu->m_tailEndClock = cpu->unknown2048[2];
    cpu->m_syncClock = cpu->unknown2048[3];
    cpu->unknown195c++;
    cpu->m_frameCount++;
    cpu->updateMessage();
    DevClock::getClockNow(_mlwcpu::s_aHearBeat[0]);
  }
}

bool WorkCpu::wkStandbyLogout() {
  if (unknown1758 != -1 && releaseGroupHandle(unknown1758)) {
    unknown1758 = -1;
    unknown2098 = std::chrono::system_clock::now();
  }
  if (unknown175c != -1 && releaseGroupHandle(unknown175c)) {
    unknown175c = -1;
  }
  bool busy = false;
  for (u32 i = 0; i < get()->m_cpuNum; i++) {
    busy |= unknown1c0[i].size() != 0;
  }
  if (unknown60.size() == 0 && WorkControl::get() == nullptr) {
    // Measured: with the seconds compared directly the compiler folds the division into a 64-bit compare against 30999999 (277 instructions);
    // the game truncates the count to an int first (smulh, lsr, add w8 then cmp w8,#30), which the int local gives. isBusyJob is called whenever
    // the time test passes (orr of the two results), hence the non short-circuit `|` (the game's busy flag is already a bool).
    int elapsed = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - unknown2098).count();
    if (elapsed < 31 && (isBusyJob(-1) | busy || unknown280.size() != 0)) {
      return false;
    }
    unknown1768.unknown002();
    unknown17a0.clear();
    for (u32 i = 0; i < get()->m_cpuNum; i++) {
      unknown1c0[i].release();
    }
    unknown280.clear();
    return WorkObj::wkStandbyLogout();
  }
  return false;
}

bool WorkCpu::wkStandbyLogin() {
  u32 cpuNum = ThreadUtil::getCpuNum();
  m_cpuNum = cpuNum < 4 ? cpuNum : 3;
  unknown1b4 = mtl::MemManager::create(MlMem::getProductMem(), m_cpuNum * 0x14000, "WorkCpu", false);
  mtl::MemManager::log(MlMem::getProductMem(), true, nullptr);
  unknown1b8 = mtl::MemManager::create(MlMem::getProductMem(), 0x3c0000, "WorkCpuStack", false);
  unknown1768.unknown001(getMemWork(), 0x400);
  for (u32 i = 0; i < m_cpuNum; i++) {
    unknown1c0[i].create(0x54c, getMemWork());
  }
  for (u32 i = 0; i < m_cpuNum; i++) {
    WorkCpuThread::create(&unknown1740[i], static_cast<CPUID>(i + 1), this);
  }
  unknown1758 = createGroupHandle(1);
  entryJobThread(unknown1758, thRender, 0, this, nullptr, getRenderCPUID(), true, false);
  attachJobCol(mm::Col3::salmon);
  unknown175c = createGroupHandle(m_cpuNum);
  if (m_cpuNum != 0) {
    entryJobThread(unknown175c, thSwap, 0, nullptr, nullptr, CPUID_UNKNOWN_0, false, false);
    for (u32 i = 1; i < m_cpuNum; i++) {
      entryJobThread(unknown175c, thSwap, 0, reinterpret_cast<void *>(i), nullptr, CPUID_UNKNOWN_0, false, false);
    }
  }
  return WorkObj::wkStandbyLogin();
}

// 0x71007758e0, 119 instructions: moves the jobs whose executed cpu id (1-based) is another cpu to the list of that cpu. The next node is copied
// through an iterator before the erase, which then reloads the links of the node (the same shape as DevGraph::removeCb); the game does not
// use `this` but the instance.
void WorkCpu::wkTail() {
  WorkCpu *instance = get();
  CS lock(_mlwcpu::getListGrpLock());
  for (mm::mtl::FixedList<GRPLIST, 128>::iterator it = instance->unknown280.begin(); it != instance->unknown280.end(); ++it) {
    for (u32 i = 0; i < get()->m_cpuNum; i++) {
      reslist<TJOB *> *list = it->unknown08[i];
      reslist<TJOB *>::iterator job = list->begin();
      while (job != list->end()) {
        reslist<TJOB *>::iterator next = job;
        ++next;
        TJOB *entry = *job;
        if (entry->unknown38 != 0 && static_cast<s32>(i + 1) != entry->unknown38) {
          list->erase(job);
          it->unknown08[entry->unknown38 - 1]->push_back(entry);
        }
        job = next;
      }
    }
  }
}

void WorkCpu::entrySwap(IThreadValue *value) {
  CS lock(_mlwcpu::getSwapLock());
  WorkCpu *cpu = get();
  value->tvSwap();
  u32 index = 0;
  u32 minSize = 0xfffff;
  u32 cpuNum = get()->m_cpuNum;
  for (u32 i = 0; i < cpuNum; i++) {
    u32 size = cpu->unknown1c0[i].size();
    if (minSize > size) {
      index = i;
      minSize = size;
    }
  }
  value->setCpuBank(index);
  cpu->unknown1c0[index].push_back(value);
}

int WorkCpu::createGroupHandle(u32 count) {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return -1;
  }

  CS lock(_mlwcpu::getListGrpLock());
  GRPLIST group;
  group.unknown00 = ++cpu->unknown2088;
  group.unknown04 = 1;
  for (u32 i = 0; i < get()->m_cpuNum; i++) {
    reslist<TJOB *> *jobs = new (getMemWork()) reslist<TJOB *>;
    group.unknown08[i] = jobs;
    jobs->create(count, getMemWork());
  }
  cpu->unknown280.push_back(group);
  return cpu->unknown2088;
}

bool WorkCpu::releaseGroupHandle(int handle) {
  WorkCpu *cpu = get();
  if (cpu == nullptr) {
    return false;
  }

  sync(handle, WKCPU_SYNC_UNKNOWN_0, CPUID_UNKNOWN_0);
  if (!isBusyJob(handle)) {
    CS lock(_mlwcpu::getListGrpLock());
    GRPLIST *group = cpu->getListGrp(handle);
    for (u32 i = 0; i < get()->m_cpuNum; i++) {
      reslist<TJOB *> *jobs = group->unknown08[i];
      for (reslist<TJOB *>::Node *node = jobs->begin(); node != jobs->end(); node = node->getNext()) {
        cpu->freeJob(node->value);
      }
    }

    for (mm::mtl::FixedList<GRPLIST, 128>::iterator it = cpu->unknown280.begin(); it != cpu->unknown280.end(); ++it) {
      if (&*it == group) {
        for (u32 i = 0; i < get()->m_cpuNum; i++) {
          it->unknown08[i]->release();
          MTL_SAFE_DELETE(it->unknown08[i]);
        }
        cpu->unknown280.erase(it);
        break;
      }
    }
  }

  return true;
}

u32 WorkCpu::getResult(int handle) {
  CS lock(_mlwcpu::getListGrpLock());
  WorkCpu *cpu = get();
  GRPLIST *group = cpu->getListGrp(handle);
  for (u32 i = 0; i < get()->m_cpuNum; i++) {
    reslist<TJOB *> *jobs = group->unknown08[i];
    for (reslist<TJOB *>::Node *node = jobs->begin(); node != jobs->end(); node = node->getNext()) {
      if (node->value->unknown24 == handle) {
        return node->value->unknown20;
      }
    }
  }

  return 0;
}

u32 WorkCpu::runThread(CPUID cpu, u32 (*function)(void *, void *), void *argument, void *userData, const mm::Col3 *color, bool isDebug, WKCPU_SYNC sync) {
  WorkCpu *instance = get();
  if (instance != nullptr && (instance->unknown1b0 & 0x2) != 0 && getRenderCPUID() == cpu) {
    return 0;
  }

  CPUID current = getCurrentCPUID();
  if (current != cpu) {
    int handle = createGroupHandle(1);
    entryJobThread(handle, function, 0, argument, userData, cpu, isDebug, true);
    if (current == CPUID_UNKNOWN_0) {
      if (color != nullptr) {
        attachJobCol(*color);
      }
      wakeup(handle);
      WorkCpu::sync(handle, sync, CPUID_UNKNOWN_0);
    } else {
      if (color != nullptr) {
        attachJobCol(*color);
      }
      wakeup(handle);
      WorkCpu::sync(handle, sync, cpu);
    }
    u32 result = getResult(handle);
    releaseGroupHandle(handle);
    return result;
  }

  return function(argument, userData);
}

void WorkCpu::setBackground(bool isBackground) {
  if (_mlwcpu::s_bBackGround != isBackground) {
    _mlwcpu::s_bBackGround = isBackground;
    WorkCpu *cpu = get();
    if (cpu != nullptr) {
      CS lock(_mlwcpu::getListenerLock());
      if (isBackground) {
        for (mm::mtl::FixedList<IWorkBackground *, 32>::iterator it = cpu->unknown1ba0.begin(); it != cpu->unknown1ba0.end(); ++it) {
          (*it)->bkgHomeMenu(true);
        }
      } else {
        for (mm::mtl::FixedList<IWorkBackground *, 32>::iterator it = cpu->unknown1ba0.begin(); it != cpu->unknown1ba0.end(); ++it) {
          (*it)->bkgHomeMenu(false);
        }
      }
    }
  }
}

WorkCpu *WorkCpu::create(WorkObj *parent) { return WorkUtil::createWork<WorkCpu>("WorkCpu", parent, false); }

template class reslist<IThreadValue *>;
template class reslist<TJOB *>;
template class fixed_size_alloc<TJOB>;

void WorkCpu::removeSwap(IThreadValue *value) {
  CS lock(_mlwcpu::getSwapLock());
  WorkCpu *cpu = get();
  reslist<IThreadValue *> &list = cpu->unknown1c0[value->getCpuBank()];
  reslist<IThreadValue *>::iterator found = std::find<reslist<IThreadValue *>::iterator, IThreadValue *>(list.begin(), list.end(), value);
  if (found != list.end()) {
    list.erase(found);
  }
}

} // namespace ml

template mm::mtl::FixedList<ml::IWorkBackground *, 32>::iterator mm::mtl::FixedList<ml::IWorkBackground *, 32>::erase(mm::mtl::FixedList<ml::IWorkBackground *, 32>::iterator);

template mm::mtl::FixedList<ml::IWorkEvent *, 32>::iterator mm::mtl::FixedList<ml::IWorkEvent *, 32>::erase(mm::mtl::FixedList<ml::IWorkEvent *, 32>::iterator);

template mm::mtl::FixedList<ml::IWorkInfomation *, 32>::iterator mm::mtl::FixedList<ml::IWorkInfomation *, 32>::erase(mm::mtl::FixedList<ml::IWorkInfomation *, 32>::iterator);

template mm::mtl::FixedList<ml::IErrorCB *, 32>::iterator mm::mtl::FixedList<ml::IErrorCB *, 32>::erase(mm::mtl::FixedList<ml::IErrorCB *, 32>::iterator);

template mm::mtl::FixedList<ml::TJOB *, 64>::iterator mm::mtl::FixedList<ml::TJOB *, 64>::erase(mm::mtl::FixedList<ml::TJOB *, 64>::iterator);

template mm::mtl::FixedList<ml::WorkCpu::AUTO_EXEC, 32>::iterator mm::mtl::FixedList<ml::WorkCpu::AUTO_EXEC, 32>::erase(mm::mtl::FixedList<ml::WorkCpu::AUTO_EXEC, 32>::iterator);

template mm::mtl::FixedList<ml::WorkCpu::GRPLIST, 128>::iterator mm::mtl::FixedList<ml::WorkCpu::GRPLIST, 128>::erase(mm::mtl::FixedList<ml::WorkCpu::GRPLIST, 128>::iterator);

namespace ml {

void WorkCpu::addShutdownForceListener(IWorkEvent *listener) {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    CriticalSection &lock = _mlwcpu::getListenerLock();
    CriticalSection::enter(lock);
    cpu->unknown1960.push_back(listener);
    CriticalSection::leave(lock);
  }
}

void WorkCpu::addBackgroundListener(IWorkBackground *listener) {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    CriticalSection &lock = _mlwcpu::getListenerLock();
    CriticalSection::enter(lock);
    cpu->unknown1ba0.push_back(listener);
    CriticalSection::leave(lock);
  }
}

void WorkCpu::addSystemInfoListener(IWorkInfomation *listener) {
  WorkCpu *cpu = get();
  if (cpu != nullptr) {
    CriticalSection &lock = _mlwcpu::getListenerLock();
    CriticalSection::enter(lock);
    cpu->unknown1de0.push_back(listener);
    CriticalSection::leave(lock);
  }
}

void WorkCpu::removeShutdownForceListener(IWorkEvent *listener) {
  WorkCpu *cpu = get();
  if (cpu != nullptr && (cpu->unknown1b0 & 2) == 0) {
    CriticalSection &lock = _mlwcpu::getListenerLock();
    CriticalSection::enter(lock);
    mm::mtl::FixedList<IWorkEvent *, 32>::iterator it = mm::mtl::find(cpu->unknown1960.begin(), cpu->unknown1960.end(), listener);
    if (it != cpu->unknown1960.end()) {
      cpu->unknown1960.erase(it);
    }
    CriticalSection::leave(lock);
  }
}

void WorkCpu::removeBackgroundListener(IWorkBackground *listener) {
  WorkCpu *cpu = get();
  if (cpu != nullptr && (cpu->unknown1b0 & 2) == 0) {
    CriticalSection &lock = _mlwcpu::getListenerLock();
    CriticalSection::enter(lock);
    mm::mtl::FixedList<IWorkBackground *, 32>::iterator it = mm::mtl::find(cpu->unknown1ba0.begin(), cpu->unknown1ba0.end(), listener);
    if (it != cpu->unknown1ba0.end()) {
      cpu->unknown1ba0.erase(it);
    }
    CriticalSection::leave(lock);
  }
}

void WorkCpu::removeSystemInfoListener(IWorkInfomation *listener) {
  WorkCpu *cpu = get();
  if (cpu != nullptr && (cpu->unknown1b0 & 2) == 0) {
    CriticalSection &lock = _mlwcpu::getListenerLock();
    CriticalSection::enter(lock);
    mm::mtl::FixedList<IWorkInfomation *, 32>::iterator it = mm::mtl::find(cpu->unknown1de0.begin(), cpu->unknown1de0.end(), listener);
    if (it != cpu->unknown1de0.end()) {
      cpu->unknown1de0.erase(it);
    }
    CriticalSection::leave(lock);
  }
}

bool WorkCpu::registErrorCB(IErrorCB *callback) {
  WorkCpu *cpu = get();
  if (callback == nullptr || cpu == nullptr) {
    return false;
  }

  // The game calls ~CSNC twice, at 0x7100770834 when the list is full and at 0x71007708e0 after the insertion: the lock ends in its own block and
  // the function ends with `return false` after it. With the lock for the whole function and `if (size() == 32) return false;` ours has 78
  // instructions instead of 79 (measured). The loop without a body is the game's list walk at 0x7100770814-0x7100770820.
  {
    CSNC lock(cpu->m_criticalSectionNC);
    for (mm::mtl::FixedList<IErrorCB *, 32>::iterator it = cpu->unknown20a0.begin(); it != cpu->unknown20a0.end(); ++it) {
    }

    if (cpu->unknown20a0.size() != 32) {
      cpu->unknown20a0.push_back(callback);
      return true;
    }
  }

  return false;
}

bool WorkCpu::unregistErrorCB(IErrorCB *callback) {
  WorkCpu *cpu = get();
  if (callback == nullptr || cpu == nullptr) {
    return false;
  }

  CSNC lock(cpu->m_criticalSectionNC);
  mm::mtl::FixedList<IErrorCB *, 32>::iterator it = mm::mtl::find(cpu->unknown20a0.begin(), cpu->unknown20a0.end(), callback);
  if (it != cpu->unknown20a0.end()) {
    cpu->unknown20a0.erase(it);
  }

  return true;
}

// The game logs this line number (0x7100775514 stores 0xb45). The cases are written with the exit request last: with it first SimplifyCFG hoists the
// address of unknown2040, which the exit request and the final test share, above the test of the first message.
void WorkCpu::updateMessage() {
  u32 message;
  while (nn::oe::TryPopNotificationMessage(&message)) {
    switch (message) {
    case nn::oe::MessageFocusStateChanged: {
      nn::oe::FocusState state = nn::oe::GetCurrentFocusState();
      bool isBackground = false;
      switch (state) {
      case nn::oe::FocusState_OutOfFocus:
        isBackground = true;
        break;
      case nn::oe::FocusState_Background:
        isBackground = true;
        break;
      default:
        break;
      }
      bool wasBackground = _mlwcpu::s_bBackGround;
      _mlwcpu::s_bBackGround = isBackground;
      if (wasBackground != isBackground) {
        CS lock(_mlwcpu::getListenerLock());
        for (mm::mtl::FixedList<IWorkBackground *, 32>::iterator it = unknown1ba0.begin(); it != unknown1ba0.end(); ++it) {
          (*it)->bkgHomeMenu(isBackground);
        }
      }
      break;
    }
    case nn::oe::MessageResume: {
      CS lock(_mlwcpu::getListenerLock());
      for (mm::mtl::FixedList<IWorkInfomation *, 32>::iterator it = unknown1de0.begin(); it != unknown1de0.end(); ++it) {
        (*it)->resumeApplication();
      }
      for (mm::mtl::FixedList<IWorkBackground *, 32>::iterator it = unknown1ba0.begin(); it != unknown1ba0.end(); ++it) {
        (*it)->bkgHomeMenu(false);
      }
      break;
    }
    case nn::oe::MessageOperationModeChanged: {
      DevPerfOperationMode mode = nn::oe::GetOperationMode() == nn::oe::OperationMode_Console ? DEV_PERF_OPERATION_MODE_UNKNOWN_1 : DEV_PERF_OPERATION_MODE_UNKNOWN_0;
      CS lock(_mlwcpu::getListenerLock());
      for (mm::mtl::FixedList<IWorkInfomation *, 32>::iterator it = unknown1de0.begin(); it != unknown1de0.end(); ++it) {
        (*it)->changeOperationMode(mode);
      }
      break;
    }
    case nn::oe::MessagePerformanceModeChanged: {
      nn::oe::PerformanceMode performanceMode = nn::oe::GetPerformanceMode();
      DevPerfMode mode = performanceMode == nn::oe::PerformanceMode_Normal  ? DEV_PERF_MODE_UNKNOWN_1
                         : performanceMode == nn::oe::PerformanceMode_Boost ? DEV_PERF_MODE_UNKNOWN_2
                                                                            : DEV_PERF_MODE_UNKNOWN_0;
      CS lock(_mlwcpu::getListenerLock());
      for (mm::mtl::FixedList<IWorkInfomation *, 32>::iterator it = unknown1de0.begin(); it != unknown1de0.end(); ++it) {
        (*it)->changePerformanceMode(mode);
      }
      break;
    }
    case nn::oe::MessageExitRequest:
      if (DevFileTh::isNowSaving()) {
        unknown2040 = true;
      } else {
        nn::oe::LeaveExitRequestHandlingSection();
      }
      break;
    }
  }

  if (unknown2040 && !DevFileTh::isNowSaving()) {
#line 2885
    NN_LOG("save finish!! closing application\n");
    unknown2040 = false;
    nn::oe::LeaveExitRequestHandlingSection();
  }
}

} // namespace ml

template mm::mtl::PtrSingleton<ml::WorkCpu>::~PtrSingleton();
