#include <stddef.h>

#include "nn/diag.h"
#include "nn/os.h"
#include "nn/result.h"
#include "nn/time_span.h"
#include "ssd/ssd_allocator.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_thread.h"
#include "types.h"

namespace ssd {
enum Result : long;

namespace {

// Name from the assertion text of Thread::CreateThreadImpl, u"CheckAlign( stackBuffer, STACK_ALIGNMENT_SIZE )";
// the original declaration is unknown.
constexpr u64 STACK_ALIGNMENT_SIZE = 0x1000;

} // namespace

Thread::Thread() : unknown208() {
  unknown00 = false;
  unknown01 = false;
  unknown02 = false;
  unknown03 = false;
  unknown08 = nullptr;
  unknown10 = 0;
}

Thread::Param::Param() : unknown00(nullptr), unknown08(0), unknown0c(-1), unknown10(nn::os::GetThreadAvailableCoreMask()), unknown18(nullptr), unknown20(0), unknown28(0.0f) {}

Thread::~Thread() {}

void Thread::ThreadEntryProc(void *argument) {
  Thread *thread = static_cast<Thread *>(argument);
  thread->unknown01 = true;
  thread->unknown208.unknown08(thread->unknown208.unknown00, thread->unknown208.unknown10);
  thread->unknown01 = false;
}

Result Thread::CreateThreadImpl(void *argument, void (*function)(void *, void *), const Param &param) {
  unknown208.unknown10 = param.unknown00;
  unknown208.unknown00 = argument;
  unknown208.unknown08 = function;
  nn::os::InitializeEvent(&unknown20, false, nn::os::EventClearMode_AutoClear);
  unknown02 = false;
  unknown03 = false;
  unknown18 = param.unknown28;
  size_t stackSize = param.unknown20 != 0 ? param.unknown20 : 0x8000;
  Allocator::Block *block = SoundMemory::allocator_->NewBufferImpl(stackSize, 1, STACK_ALIGNMENT_SIZE);
  void *stack = nullptr;
  if (block != nullptr) {
    stack = block->unknown08;
  }
  SSD_ASSERT((reinterpret_cast<u64>(stack) & (STACK_ALIGNMENT_SIZE - 1)) == 0,
             u"Assert : \"%s\", %s:%d",
             u"CheckAlign( stackBuffer, STACK_ALIGNMENT_SIZE )",
             u"D:/ssd/ssd51/ssd/sources/system/thread.nx.cpp",
             0x71);
  unknown08 = stack;
  unknown10 = stackSize;
  NN_ASSERT(nn::os::CreateThread(&unknown48, ThreadEntryProc, this, stack, stackSize, nn::os::DefaultThreadPriority).IsSuccess());
  unknown00 = true;
  unknown01 = true;
  nn::os::SetThreadCoreMask(&unknown48, param.unknown0c, param.unknown10);
  nn::os::StartThread(&unknown48);
  return static_cast<Result>(0);
}

Result Thread::CloseThread() {
  unknown02 = true;
  nn::os::WaitThread(&unknown48);
  unknown00 = false;
  unknown01 = false;
  nn::os::DestroyThread(&unknown48);
  nn::os::FinalizeEvent(&unknown20);
  if (unknown08 != nullptr) {
    Allocator *allocator = SoundMemory::allocator_;
    allocator->DeleteBufferImpl(allocator->GetMemoryBlock(unknown08));
    unknown08 = nullptr;
    unknown10 = 0;
  }
  return static_cast<Result>(0);
}

Result Thread::Wakeup() {
  unknown03 = false;
  nn::os::SignalEvent(&unknown20);
  return static_cast<Result>(0);
}

Result Thread::Sleep(f32 time) {
  unknown03 = true;
  if (time == 0.0f) {
    nn::os::WaitEvent(&unknown20);
  } else {
    nn::os::TimedWaitEvent(&unknown20, nn::TimeSpan::FromNanoSeconds(static_cast<u64>(time * 1000000.0) * 1000));
  }
  return static_cast<Result>(0);
}

Result Thread::TimerSleep() {
  unknown03 = true;
  nn::os::WaitEvent(&unknown20);
  return static_cast<Result>(0);
}

} // namespace ssd
