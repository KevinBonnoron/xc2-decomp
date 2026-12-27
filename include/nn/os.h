#pragma once
#include <stddef.h>

#include "nn/result.h"
#include "nn/time_span.h"
#include "types.h"

namespace nn {
namespace os {

struct alignas(8) MutexType {
  u8 _00[0x20];
};

struct alignas(8) EventType {
  u8 _00[0x28];
};

struct alignas(8) ReaderWriterLockType {
  u8 _00[0x20];
};

// The type name comes from the import _ZN2nn2os19ReceiveMessageQueueEPmPNS0_16MessageQueueTypeE. Its size is 0x48,
// the layout of nnheaders include/nn/os/os_MessageQueueTypes.h (two 16 byte wait lists, the buffer pointer, three ints,
// the state byte and three 4 byte storages). MovieDecoderPlayer keeps its two queues at 0xa68 and 0xab8, 0x50 apart:
// the pointer to the buffer of the second queue (0xab0) sits between them.
struct alignas(8) MessageQueueType {
  u8 _00[0x48];
};

// The sizes of the MultiWait types come from MovieDecoderPlayer: it keeps one MultiWaitType at 0x80 (the next member
// starts at 0xb0) and holders 0x40 bytes apart (0x40, 0x230, 0x270...).
struct alignas(8) MultiWaitType {
  u8 _00[0x30];
};

struct alignas(8) MultiWaitHolderType {
  u8 _00[0x40];
};

struct alignas(8) ThreadType {
  u8 _00[0x1c0];
};

// The type name comes from the imports (_ZN2nn2os20InitializeTimerEventEPNS0_14TimerEventTypeENS0_14EventClearModeE and
// the other timer event functions); the size is that of the game symbol ml::pad_detail::g_TimerEvent.
struct alignas(8) TimerEventType {
  u8 _00[0x40];
};

static_assert(sizeof(TimerEventType) == 0x40, "");

typedef void (*ThreadFunction)(void *argument);

const int HighestThreadPriority = 0;
const int DefaultThreadPriority = 16;
const int LowestThreadPriority = 31;

enum EventClearMode {
  EventClearMode_ManualClear,
  EventClearMode_AutoClear,
};

// The type name comes from the import _ZN2nn2os15QueryMemoryInfoEPNS0_10MemoryInfoE. nninitStartup (0x710069fabc) gives
// it 0x38 bytes of stack and subtracts the second word from the first; the rest is unknown.
struct MemoryInfo {
  u64 unknown00; // Inferred role: total size of the memory the process may use; original member name unknown.
  u64 unknown08; // Inferred role: size already used; original member name unknown.
  u8 unknown10[0x28];
};

static_assert(offsetof(MemoryInfo, unknown08) == 0x8, "");
static_assert(sizeof(MemoryInfo) == 0x38, "");

class Tick {
public:
  Tick() {}
  explicit Tick(s64 value) : value(value) {}
  s64 GetInt64Value() const { return value; }

private:
  s64 value;
};

// Public SDK names, as in open-ead nnheaders include/nn/os.h (https://github.com/open-ead/nnheaders). The destructor
// of SystemEvent is the code inlined in the destructor of ssd::SystemCorePlatform (0x710099748c).
struct SystemEventType {
  enum State {
    State_NotInitialized = 0,
    State_InitializedAsEvent = 1,
    State_InitializedAsInterProcessEvent = 2,
  };

  EventType event;
  u8 state;
};

static_assert(offsetof(SystemEventType, state) == 0x28, "");
static_assert(sizeof(SystemEventType) == 0x30, "");

void DestroySystemEvent(SystemEventType *event);
void WaitSystemEvent(SystemEventType *event);

struct SystemEvent {
  // The constructor is the code inlined in the constructor of ssd::SystemCore (0x710099210c).
  SystemEvent() { m_SystemEventType.state = SystemEventType::State_NotInitialized; }

  ~SystemEvent() {
    if (m_SystemEventType.state != SystemEventType::State_NotInitialized) {
      DestroySystemEvent(&m_SystemEventType);
    }
  }

  SystemEventType m_SystemEventType;
};

void InitializeMutex(MutexType *mutex, bool recursive, int lockLevel);
void FinalizeMutex(MutexType *mutex);
void LockMutex(MutexType *mutex);
bool TryLockMutex(MutexType *mutex);
void UnlockMutex(MutexType *mutex);
bool IsMutexLockedByCurrentThread(const MutexType *mutex);

void InitializeReaderWriterLock(ReaderWriterLockType *lock);
void FinalizeReaderWriterLock(ReaderWriterLockType *lock);
void AcquireReadLock(ReaderWriterLockType *lock);
void ReleaseReadLock(ReaderWriterLockType *lock);
void AcquireWriteLock(ReaderWriterLockType *lock);
void ReleaseWriteLock(ReaderWriterLockType *lock);
bool IsReadLockHeld(const ReaderWriterLockType *lock);
bool IsWriteLockHeldByCurrentThread(const ReaderWriterLockType *lock);

void InitializeEvent(EventType *event, bool initiallySignaled, EventClearMode clearMode);
void FinalizeEvent(EventType *event);
void SignalEvent(EventType *event);
void WaitEvent(EventType *event);
bool TimedWaitEvent(EventType *event, TimeSpan timeout);
void ClearEvent(EventType *event);

void SendMessageQueue(MessageQueueType *queue, size_t message);
void InitializeMessageQueue(MessageQueueType *queue, size_t *buffer, size_t count);
void FinalizeMessageQueue(MessageQueueType *queue);
void ReceiveMessageQueue(size_t *message, MessageQueueType *queue);

// MultiWait functions: names and signatures come from the game's imports (for example
// _ZN2nn2os25InitializeMultiWaitHolderEPNS0_19MultiWaitHolderTypeEPNS0_9EventTypeE); nnheaders has no declaration of
// them.
void InitializeMultiWait(MultiWaitType *multiWait);
void FinalizeMultiWait(MultiWaitType *multiWait);
void InitializeMultiWaitHolder(MultiWaitHolderType *holder, EventType *event);
void FinalizeMultiWaitHolder(MultiWaitHolderType *holder);
void LinkMultiWaitHolder(MultiWaitType *multiWait, MultiWaitHolderType *holder);
void UnlinkMultiWaitHolder(MultiWaitHolderType *holder);
MultiWaitHolderType *WaitAny(MultiWaitType *multiWait);

Tick GetSystemTick();
Tick GetSystemTickFrequency();
TimeSpan ConvertToTimeSpan(Tick tick);
Tick ConvertToTick(TimeSpan span);

Result CreateThread(ThreadType *thread, ThreadFunction function, void *argument, void *stack, size_t stackSize, int priority, int idealCore);
Result CreateThread(ThreadType *thread, ThreadFunction function, void *argument, void *stack, size_t stackSize, int priority);
void DestroyThread(ThreadType *thread);
void WaitThread(ThreadType *thread);
void StartThread(ThreadType *thread);
void SetThreadName(ThreadType *thread, const char *name);
void YieldThread();
void SleepThread(TimeSpan timeSpan);
ThreadType *GetCurrentThread();
int GetCurrentCoreNumber();
const char *GetThreadNamePointer(const ThreadType *thread);
void SetThreadCoreMask(ThreadType *thread, int idealCore, u64 affinityMask);
u64 GetThreadAvailableCoreMask();

// Public SDK names, as in the game's imported symbols (nn::os::InitializeFiber and the other fiber functions). The
// size of FiberType is bounded by ml::MicroThreadNx::FiberParam, which keeps its stack pointer at 0x58.
struct alignas(8) FiberType {
  u8 _00[0x58];
};

typedef FiberType *(*FiberFunction)(void *argument);

void InitializeFiber(FiberType *fiber, FiberFunction function, void *argument, void *stack, size_t stackSize, int option);
void FinalizeFiber(FiberType *fiber);
void SwitchToFiber(FiberType *fiber);
FiberType *GetCurrentFiber();

void FlushDataCache(const void *address, size_t size);

// The game imports _ZN2nn2os15QueryMemoryInfoEPNS0_10MemoryInfoE, _ZN2nn2os17SetMemoryHeapSizeEm and
// _ZN2nn2os19AllocateMemoryBlockEPmm; nninitStartup (0x710069fabc) tests the results of the last two.
void QueryMemoryInfo(MemoryInfo *info);
Result SetMemoryHeapSize(u64 size);
Result AllocateMemoryBlock(u64 *address, u64 size);

// Timer events: names and signatures come from the game's imports; nnheaders has no declaration of them.
void InitializeTimerEvent(TimerEventType *event, EventClearMode clearMode);
void FinalizeTimerEvent(TimerEventType *event);
void StartPeriodicTimerEvent(TimerEventType *event, TimeSpan first, TimeSpan interval);
void StopTimerEvent(TimerEventType *event);
void WaitTimerEvent(TimerEventType *event);

} // namespace os
} // namespace nn
