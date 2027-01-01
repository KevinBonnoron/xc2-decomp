#include <algorithm>
#include <new>
#include <stddef.h>
#include <stdlib.h>

#include "mm_math/mm_math.h"

#include "ml/critical_section.h"
#include "ml/stack_trace.h"
#include "mm/mm_std_base.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/internal/fixed_object_allocator.h"
#include "mm_mtl/internal/heap_allocator.h"
#include "mm_mtl/noncopyable.h" // IWYU pragma: keep
#include "mm_thread/mm_thread_util.h"
#include "mtl/alloc_handle.h"
#include "mtl/allocator_wrapper.h"
#include "mtl/asset_allocator.h"
#include "mtl/call_stack_manager.h"
#include "mtl/dl_allocator.h"
#include "mtl/mem_allocator.h"
#include "mtl/mem_handlebase_allocator.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_manager_region.h"
#include "mtl/null_allocator.h"
#include "nn/diag.h"
#include "types.h"

#include "mtl/dlmalloc.inl"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace mtl {

AllocatorWrapper::AllocatorWrapper() : m_allocator(nullptr), m_buffer(nullptr), m_capacity(0), unknown18(0) {}

AllocatorWrapper::~AllocatorWrapper() {}

void AllocatorWrapper::init(IMemAllocator *allocator, void *buffer, size_t size, const char *name) {
  m_allocator = allocator;
  m_buffer = buffer;
  m_capacity = size;
  unknown18 = 0;
  m_name = name != nullptr ? name : "no name";
  if (allocator != nullptr) {
    allocator->create(buffer, size, name);
  }
}

const char *AllocatorWrapper::getName() const { return m_name.c_str(); }

void *AllocatorWrapper::allocate(size_t size) {
  if (m_allocator == nullptr) {
    return nullptr;
  }
  void *pointer = m_allocator->allocate(size, 16);
  if (pointer != nullptr) {
    unknown18++;
  }
  return pointer;
}

void *AllocatorWrapper::allocate(size_t size, size_t alignment, const char *file, int line) {
  if (m_allocator == nullptr) {
    return nullptr;
  }
  void *pointer = m_allocator->allocate(size, alignment, file, line);
  if (pointer != nullptr) {
    unknown18++;
  }
  return pointer;
}

void *AllocatorWrapper::allocate_tail(size_t size, size_t alignment, const char *file, int line) {
  if (m_allocator == nullptr) {
    return nullptr;
  }
  void *pointer = m_allocator->allocate_tail(size, alignment, file, line);
  if (pointer != nullptr) {
    unknown18++;
  }
  return pointer;
}

void AllocatorWrapper::deallocate(void *pointer, size_t size) {
  if (pointer != nullptr && m_allocator != nullptr) {
    m_allocator->deallocate(pointer, size);
    unknown18--;
  }
}

void *AllocatorWrapper::reallocate(void *pointer, size_t size) {
  if (m_allocator == nullptr) {
    return nullptr;
  }
  return m_allocator->reallocate(pointer, size);
}

void AllocatorWrapper::log(MemoryInfo *info, bool isDetail) const {
  if (m_allocator != nullptr) {
    m_allocator->log(info, isDetail);
  }
}

void AllocatorWrapper::log_callSTack(void *callStack) const {
  if (m_allocator != nullptr) {
    m_allocator->log_callSTack(callStack);
  }
}

void AllocatorWrapper::checkLeakMemory() {
  if (m_allocator != nullptr) {
    m_allocator->checkLeakMemory();
  }
}

bool AllocatorWrapper::hasMemory(const void *pointer) const {
  if (m_allocator == nullptr) {
    return false;
  }
  return m_allocator->hasMemory(pointer);
}

size_t AllocatorWrapper::getAllocSize(const void *pointer) const {
  if (m_allocator == nullptr) {
    return 0;
  }
  return m_allocator->getAllocSize(pointer);
}

bool AllocatorWrapper::isArea(const void *pointer) const {
  if (m_allocator == nullptr) {
    return false;
  }
  if (pointer < m_buffer) {
    return false;
  }
  return m_capacity + reinterpret_cast<size_t>(m_buffer) > reinterpret_cast<size_t>(pointer);
}

size_t AllocatorWrapper::getCapacity() const { return m_capacity; }

void AllocatorWrapper::memoryInfo(MemoryInfo *info) const {
  if (m_allocator != nullptr) {
    m_allocator->memoryInfo(info);
  }
}

void AllocatorWrapper::getMemImage(MEMIMAGE_HEAD *head) const {
  if (m_allocator != nullptr) {
    m_allocator->getMemImage(head);
  }
}

bool AllocatorWrapper::getMemInfo1(MemoryInfo1 *info, u32 num) const {
  if (m_allocator == nullptr) {
    return false;
  }
  return m_allocator->getMemInfo1(info, num);
}

bool AllocatorWrapper::valid() const {
  if (m_allocator == nullptr) {
    return false;
  }
  return m_allocator->valid();
}

bool AllocatorWrapper::empty() const { return m_allocator == nullptr; }

bool AllocatorWrapper::dummy() const {
  if (m_allocator == nullptr) {
    return true;
  }
  return m_allocator->dummy();
}

void AllocatorWrapper::clear() {}

void NullAllocator::create(void *buffer, size_t size, const char *name) { m_name = name; }

void NullAllocator::destroy() {}

void *IMemAllocator::allocate_tail(size_t size, size_t alignment, const char *file, int line) { return nullptr; }

void IMemAllocator::log_callSTack(void *callStack) const {}

void IMemAllocator::checkLeakMemory() {}

AllocatorType NullAllocator::getType() const { return ALLOCATOR_TYPE_UNKNOWN_0; }

void *NullAllocator::allocate(size_t size, size_t alignment) { return nullptr; }

void *NullAllocator::allocate(size_t size, size_t alignment, const char *file, int line) { return nullptr; }

void *NullAllocator::allocate_tail(size_t size, size_t alignment, const char *file, int line) { return nullptr; }

void NullAllocator::deallocate(void *pointer, size_t size) {}

void *NullAllocator::reallocate(void *pointer, size_t size) { return nullptr; }

void NullAllocator::log(MemoryInfo *info, bool isDetail) const {}

const char *NullAllocator::getName() const { return m_name.c_str(); }

bool NullAllocator::hasMemory(const void *pointer) const { return false; }

size_t NullAllocator::getAllocSize(const void *pointer) const { return 0; }

void NullAllocator::memoryInfo(MemoryInfo *info) const {}

void NullAllocator::getMemImage(MEMIMAGE_HEAD *head) const {}

bool NullAllocator::getMemInfo1(MemoryInfo1 *info, u32 num) const { return false; }

bool NullAllocator::empty() const { return m_name.c_str()[0] == '\0'; }

bool NullAllocator::valid() const { return m_name.c_str()[0] != '\0'; }

bool NullAllocator::dummy() const { return m_name.c_str()[0] != '\0'; }

u32 NullAllocator::getMemSize(const void *pointer) const { return 0; }

void MemManager::Region::initialize(IMemAllocator *allocator, void *buffer, size_t size, const char *name, bool isSection, bool isCritical) {
  m_blockSize = 1;
  if (isCritical) {
    unknownb0 |= UNKNOWN001_UNKNOWN_1;
  } else {
    unknownb0 &= ~UNKNOWN001_UNKNOWN_1;
  }
  if (isSection) {
    unknownb0 |= UNKNOWN001_UNKNOWN_0;
  } else {
    unknownb0 &= ~UNKNOWN001_UNKNOWN_0;
  }
  m_parent = ALLOC_HANDLE();
  unknown68 = ALLOC_HANDLE();
  m_topAdr = buffer;
  m_iMemAllocator = allocator;
  unknown08 = buffer;
  unknownb0 |= UNKNOWN001_UNKNOWN_3 | UNKNOWN001_UNKNOWN_4 | UNKNOWN001_UNKNOWN_5;
  unknown10 = size;
  m_allocs = 0;
  m_name = name != nullptr ? name : "no name";
  if (allocator != nullptr) {
    allocator->create(buffer, size, name);
  }
}

void MemManager::Region::addChild(ALLOC_HANDLE handle) { unknownb4.push_back(handle); }

void MemManager::Region::removeChild(ALLOC_HANDLE handle) {
  mm::mtl::FixedList<ALLOC_HANDLE, 128>::iterator it = mm::mtl::find(unknownb4.begin(), unknownb4.end(), handle);
  if (it != unknownb4.end()) {
    unknownb4.erase(it);
  }
}

void MemManager::Region::checkLeakMemory() {
  if (m_name.c_str()[0] != '\0' && m_iMemAllocator != nullptr) {
    m_iMemAllocator->checkLeakMemory();
  }
}

bool MemManager::Region::hasMemory(const void *pointer) const {
  if (m_iMemAllocator == nullptr) {
    return false;
  }
  return m_iMemAllocator->hasMemory(pointer);
}

bool MemManager::Region::getMemInfo1(MemoryInfo1 *info, u32 num) const {
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator == nullptr) {
    return false;
  }
  return m_iMemAllocator->getMemInfo1(info, num);
}

void *MemManager::Region::allocate(size_t size, bool isBack) {
  if (m_blockSize > 1) {
    size = (size + m_blockSize - 1) / m_blockSize * m_blockSize;
  }
  if (!(unknownb0 & UNKNOWN001_UNKNOWN_1) || isBack) {
    if (m_iMemAllocator == nullptr) {
      return nullptr;
    }
    void *pointer = m_iMemAllocator->allocate(size, 16);
    if (pointer != nullptr) {
      m_allocs++;
    }
    return pointer;
  }
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator == nullptr) {
    return nullptr;
  }
  void *pointer = m_iMemAllocator->allocate(size, 16);
  if (pointer != nullptr) {
    m_allocs++;
  }
  return pointer;
}

void *MemManager::Region::allocate(size_t size, size_t alignment, bool isBack, const char *file, int line) {
  if (m_blockSize > 1) {
    size = (size + m_blockSize - 1) / m_blockSize * m_blockSize;
  }
  if (!(unknownb0 & UNKNOWN001_UNKNOWN_1) || isBack) {
    if (m_iMemAllocator == nullptr) {
      return nullptr;
    }
    void *pointer = m_iMemAllocator->allocate(size, alignment, file, line);
    if (pointer != nullptr) {
      m_allocs++;
    }
    return pointer;
  }
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator == nullptr) {
    return nullptr;
  }
  void *pointer = m_iMemAllocator->allocate(size, alignment, file, line);
  if (pointer != nullptr) {
    m_allocs++;
  }
  return pointer;
}

void *MemManager::Region::allocate_tail(size_t size, size_t alignment, bool isBack, const char *file, int line) {
  if (m_blockSize > 1) {
    size = (size + m_blockSize - 1) / m_blockSize * m_blockSize;
  }
  if (!(unknownb0 & UNKNOWN001_UNKNOWN_1) || isBack) {
    if (m_iMemAllocator == nullptr) {
      return nullptr;
    }
    void *pointer = m_iMemAllocator->allocate(size, alignment, file, line);
    if (pointer != nullptr) {
      m_allocs++;
    }
    return pointer;
  }
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator == nullptr) {
    return nullptr;
  }
  void *pointer = m_iMemAllocator->allocate_tail(size, alignment, file, line);
  if (pointer != nullptr) {
    m_allocs++;
  }
  return pointer;
}

void MemManager::Region::alloc(size_t size) {
  if (m_iMemAllocator != nullptr && m_iMemAllocator->allocate(size, 16) != nullptr) {
    m_allocs++;
  }
}

void MemManager::Region::alloc(size_t size, size_t alignment, const char *file, int line) {
  if (m_iMemAllocator != nullptr && m_iMemAllocator->allocate(size, alignment, file, line) != nullptr) {
    m_allocs++;
  }
}

void MemManager::Region::alloc_tail(size_t size, size_t alignment, const char *file, int line) {
  if (m_iMemAllocator != nullptr && m_iMemAllocator->allocate_tail(size, alignment, file, line) != nullptr) {
    m_allocs++;
  }
}

void *MemManager::Region::reallocate(void *pointer, size_t size, bool isBack) {
  if (!(unknownb0 & UNKNOWN001_UNKNOWN_1) || isBack) {
    if (m_iMemAllocator == nullptr) {
      return nullptr;
    }
    return m_iMemAllocator->reallocate(pointer, size);
  }
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator == nullptr) {
    return nullptr;
  }
  return m_iMemAllocator->reallocate(pointer, size);
}

size_t MemManager::Region::maxAllocSize() {
  ml::CSNC lock(m_criticalSectionNC);
  MemoryInfo info;
  memoryInfo(&info);
  size_t size = info.unknown18;
  if (size > 0x38) {
    size -= 0x38;
  }
  return size;
}

bool MemManager::Region::empty() const { return m_iMemAllocator == nullptr; }

void MemManager::Region::memoryInfo(MemoryInfo *info) {
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator != nullptr) {
    m_iMemAllocator->memoryInfo(info);
  }
  info->unknown30 = m_topAdr;
}

size_t MemManager::Region::getAllocSize(void *pointer) {
  if (m_iMemAllocator == nullptr) {
    return 0;
  }
  return m_iMemAllocator->getAllocSize(pointer);
}

void MemManager::Region::log_callSTack(void *callStack) {
  if (m_name.c_str()[0] != '\0' && m_iMemAllocator != nullptr) {
    m_iMemAllocator->log_callSTack(callStack);
  }
}

void MemManager::Region::log(MemoryInfo *info, bool isDetail) {
  if (m_name.c_str()[0] != '\0' && m_iMemAllocator != nullptr) {
    m_iMemAllocator->log(info, isDetail);
  }
}

void MemManager::Region::getMemImage(MEMIMAGE_HEAD *head) {
  ml::CSNC lock(m_criticalSectionNC);
  if (m_iMemAllocator != nullptr) {
    m_iMemAllocator->getMemImage(head);
  }
}

void *MemManager::Region::getTopAdr() const { return m_topAdr; }

u32 MemManager::Region::getAllocs() const { return m_allocs; }

void MemManager::tchk() {}

void *MemManager::getAllocatorList() { return &_existHandle; }

bool MemManager::isCollectCallStack() { return m_collectCallstack; }

bool MemManager::isInitialized() { return s_bInitialize; }

void MemManager::setCollectCallStack(bool collect) { m_collectCallstack = collect; }

ALLOC_HANDLE MemManager::create(void *buffer, size_t size, const char *name, bool isCritical) { return create(buffer, size, name, isCritical, ALLOCATOR_TYPE_UNKNOWN_1); }

ALLOC_HANDLE MemManager::create(ALLOC_HANDLE parent, size_t size, const char *name, bool isCritical, const char *file, int line) {
  return create(parent, size, name, isCritical, ALLOCATOR_TYPE_UNKNOWN_1, 0x10, file, line);
}

void MemManager::deallocate(void *pointer, size_t size, bool isBack) {
  if (s_bInitialize) {
    deallocate_section(pointer, size, isBack);
  }
}

bool MemManager::isArea(ALLOC_HANDLE handle, const void *pointer) { return getArea(handle, pointer) != nullptr; }

ALLOC_HANDLE MemManager::getParent(ALLOC_HANDLE handle) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    return region->m_parent;
  }
  return ALLOC_HANDLE();
}

void MemManager::setHaltAlloc(ALLOC_HANDLE handle, bool halt) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    region->unknownb0 = !halt ? region->unknownb0 & ~Region::UNKNOWN001_UNKNOWN_3 : region->unknownb0 | Region::UNKNOWN001_UNKNOWN_3;
  }
}

void MemManager::setWarnAlloc(ALLOC_HANDLE handle, bool warn) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    region->unknownb0 = !warn ? region->unknownb0 & ~Region::UNKNOWN001_UNKNOWN_4 : region->unknownb0 | Region::UNKNOWN001_UNKNOWN_4;
  }
}

void MemManager::setLogAlloc(ALLOC_HANDLE handle, bool log) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    region->unknownb0 = !log ? region->unknownb0 & ~Region::UNKNOWN001_UNKNOWN_5 : region->unknownb0 | Region::UNKNOWN001_UNKNOWN_5;
  }
}

// Inferred role: heap of the memory manager records (named "MemManagerHeap" at creation); original name unknown.
static mm::mtl::HeapAllocator unknown003;

void MemManager::destroyAllocator(AllocatorType type, IMemAllocator *allocator) {
  if (allocator != nullptr) {
    allocator->~IMemAllocator();
    unknown003.deallocate(allocator);
  }
}

void MemManager::terminate() {
  clear();
  if (CallStackManager::m_buffer != nullptr) {
    CallStackManager::m_allocator.destroy(false);
    free(CallStackManager::m_buffer);
    CallStackManager::m_buffer = nullptr;
    CallStackManager::m_bufferSize = 0;
  }
  s_bInitialize = false;
  _region->clear();
  unknown003.deallocate(_region);
  _region = nullptr;
  unknown026();
  unknown003.destroy(true);
}

void AllocatorWrapper::destroy() {
  if (m_allocator != nullptr) {
    MemManager::destroyAllocator(m_allocator->getType(), m_allocator);
    m_capacity = 0;
    unknown18 = 0;
    m_allocator = nullptr;
    m_buffer = nullptr;
  }
}

MemManager::Region *MemManager::Region::getArea(const void *pointer) {
  Region *area = nullptr;
  if (m_iMemAllocator != nullptr && unknown08 <= pointer) {
    area = this;
    if (unknown10 + reinterpret_cast<size_t>(unknown08) <= reinterpret_cast<size_t>(pointer)) {
      area = nullptr;
    }
  }
  return area;
}

void MemManager::Region::destroy() {
  if (m_parent.isValid()) {
    if (!MemManager::valid_section(m_parent, false)) {
      unknownb0 &= ~UNKNOWN001_UNKNOWN_0;
    }
  }
  if (unknownb0 & UNKNOWN001_UNKNOWN_0) {
    unknownb0 |= UNKNOWN001_UNKNOWN_2;
    MemManager::deallocate_section(m_topAdr, 0, false);
  }
  if (m_iMemAllocator != nullptr) {
    MemManager::destroyAllocator(m_iMemAllocator->getType(), m_iMemAllocator);
    unknown10 = 0;
    m_allocs = 0;
    m_iMemAllocator = nullptr;
    unknown08 = nullptr;
  }
}

// Evidence: the cases are written in the order of their blocks in the game (0x710077f5b8); an if chain compares in another order.
IMemAllocator *MemManager::createAllocator(AllocatorType type) {
  IMemAllocator *allocator = nullptr;
  switch (type) {
  case ALLOCATOR_TYPE_UNKNOWN_1:
    allocator = new (unknown003.allocate(sizeof(DlAllocator), 8)) DlAllocator;
    break;
  case ALLOCATOR_TYPE_UNKNOWN_0:
    allocator = new (unknown003.allocate(sizeof(NullAllocator), 8)) NullAllocator;
    break;
  case ALLOCATOR_TYPE_UNKNOWN_2:
    allocator = new (unknown003.allocate(sizeof(AssetAllocator<1024>), 8)) AssetAllocator<1024>;
    break;
  }
  return allocator;
}

void *MemManager::allocate_section(ALLOC_HANDLE handle, size_t size, size_t alignment, bool isBack, const char *file, int line) {
  void *region = s_ptrMap.unknown003(handle);
  if (region != nullptr) {
    void *pointer = static_cast<Region *>(region)->allocate(size, alignment, isBack, file, line);
    if (pointer != nullptr) {
      return pointer;
    }
  }
  mlStackTrace(nullptr);
  // Read through a second pointer: one Region pointer for the whole function gives 111 instructions against 105.
  Region *failed = static_cast<Region *>(region);
  // The game tests bits 3 and 5 together here (0x28) and reads the flags of a null region when the handle is unknown.
  if (failed->unknownb0 & (Region::UNKNOWN001_UNKNOWN_3 | Region::UNKNOWN001_UNKNOWN_5)) {
    failed->log(nullptr, true);
  }
  if (failed->unknownb0 & Region::UNKNOWN001_UNKNOWN_3) {
    nn::diag::detail::AbortImpl("", "", "", 0);
  }
  return nullptr;
}

void *MemManager::allocate_tail_section(ALLOC_HANDLE handle, size_t size, size_t alignment, bool isBack, const char *file, int line) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    void *pointer = region->allocate_tail(size, alignment, isBack, file, line);
    if (pointer != nullptr) {
      return pointer;
    }
    mlStackTrace(nullptr);
    if (region->unknownb0 & Region::UNKNOWN001_UNKNOWN_5) {
      region->log(nullptr, true);
    }
    if (region->unknownb0 & Region::UNKNOWN001_UNKNOWN_3) {
      nn::diag::detail::AbortImpl("", "", "", 0);
    }
  }
  return nullptr;
}

void MemManager::log_section(ALLOC_HANDLE handle, bool isDetail, MemoryInfo *info) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    region->log(info, isDetail);
  }
}

bool MemManager::valid_section(const ALLOC_HANDLE &handle, bool) {
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr && region->m_iMemAllocator != nullptr && region->m_iMemAllocator->valid()) {
    MemoryInfo info;
    region->memoryInfo(&info);
    return true;
  }
  return false;
}

namespace {

// Inferred role: backing range registered by create (0x710077fde0), tested by deallocate_section (0x7100781dfc); original name unknown.
struct unknown017 {
  // Inferred role: half-open range membership; original name unknown.
  bool unknown001(const void *pointer) const { return unknown00 <= pointer && reinterpret_cast<size_t>(pointer) < unknown08 + reinterpret_cast<size_t>(unknown00); }

  const void *unknown00; // Inferred role: start of the buffer; original member name unknown.
  size_t unknown08;      // Inferred role: buffer size; original member name unknown.
};

// The initializer at 0x710078638c clears the count at +0x120, registers the destructor at 0x710077eef8 for +0x20
// and constructs a SpinLock at the base. The three static guards share this base at +8, +0x10 and +0x18.
mm::mtl::FixedVector<unknown017, 16> unknown018; // Inferred role: root region ranges; original name unknown.
mm::threading::SpinLock unknown019;              // No other use found; original name unknown.

// Inferred role: region registry lock (0x7101bc7900); original name unknown.
ml::CriticalSection &unknown020() {
  static ml::CriticalSection section;
  return section;
}

// Inferred role: range list lock (0x7101bc7928); original name unknown.
ml::CriticalSection &unknown021() {
  static ml::CriticalSection section;
  return section;
}

// Inferred role: allocation and lookup lock (0x7101bc7950); original name unknown.
ml::CriticalSection &unknown022() {
  static ml::CriticalSection section;
  return section;
}

} // namespace

void MemManager::clear() {
  ml::CS lock(unknown020());
  for (int i = _existHandle.size(); i > 0; --i) {
    Region *region = _existHandle[i - 1].m_region;
    if (region != nullptr) {
      region->destroy();
      _region->deallocate(region);
    }
  }
  _existHandle.clear();
  s_hLastFree = ALLOC_HANDLE();
}

ALLOC_HANDLE MemManager::create(const char *name) {
  ml::CS lock(unknown020());
  ALLOC_HANDLE handle;
  IMemAllocator *allocator = createAllocator(ALLOCATOR_TYPE_UNKNOWN_0);
  if (allocator != nullptr) {
    Region *region = _region->allocate();
    region->initialize(allocator, nullptr, 0, name, false, false);
    handle.unknown00 = s_ptrMap.unknown004();
    region->unknown68 = handle;
    s_ptrMap.unknown005(handle, region);
    _existHandle.push_back(HandleRegion(handle, region));
  }
  return handle;
}

ALLOC_HANDLE MemManager::create(void *buffer, size_t size, const char *name, bool isCritical, AllocatorType type) {
  ml::CS lock(unknown020());
  ALLOC_HANDLE handle;
  IMemAllocator *allocator = createAllocator(type);
  if (allocator != nullptr) {
    Region *region = _region->allocate();
    region->initialize(allocator, buffer, size, name, false, isCritical);
    region->unknownb0 |= Region::UNKNOWN001_UNKNOWN_6;
    {
      ml::CS rangeLock(unknown021());
      unknown018.push_back({buffer, size});
    }
    handle.unknown00 = s_ptrMap.unknown004();
    region->unknown68 = handle;
    s_ptrMap.unknown005(handle, region);
    _existHandle.push_back(HandleRegion(handle, region));
  }
  return handle;
}

ALLOC_HANDLE MemManager::create(ALLOC_HANDLE parent, size_t size, const char *name, bool isCritical, AllocatorType type, size_t alignment, const char *file, int line) {
  ml::CS lock(unknown020());
  ALLOC_HANDLE handle;
  IMemAllocator *allocator = createAllocator(type);
  if (allocator != nullptr) {
    if (alignment < 16) {
      alignment = 16;
    }
    void *buffer = allocate_section(parent, size, alignment, false, file, line);
    if (buffer == nullptr) {
      return ALLOC_HANDLE();
    }
    Region *region = _region->allocate();
    region->initialize(allocator, buffer, size, name, true, isCritical);
    region->unknownb0 &= ~Region::UNKNOWN001_UNKNOWN_6;
    handle.unknown00 = s_ptrMap.unknown004();
    region->unknown68 = handle;
    s_ptrMap.unknown005(handle, region);
    Region *parentRegion = static_cast<Region *>(s_ptrMap.unknown003(parent));
    if (parentRegion != nullptr) {
      parentRegion->addChild(handle);
    }
    region->m_parent = parent;
    _existHandle.push_back(HandleRegion(handle, region));
  }
  return handle;
}

void MemManager::erase(ALLOC_HANDLE handle) {
  ml::CS lock(unknown020());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region == nullptr) {
    return;
  }
  {
    // Each recursive erase removes its handle from the parent's live list.
    auto children = region->unknownb4;
    for (const ALLOC_HANDLE &child : children) {
      erase(child);
    }
  }
  Region *parent = static_cast<Region *>(s_ptrMap.unknown003(region->m_parent));
  log_section(handle, true, nullptr);
  region->checkLeakMemory();
  if (parent != nullptr) {
    parent->removeChild(handle);
  }
  if (region->unknownb0 & Region::UNKNOWN001_UNKNOWN_6) {
    void *pointer = region->getTopAdr();
    ml::CS rangeLock(unknown021());
    for (auto it = unknown018.begin(); it != unknown018.end(); ++it) {
      if (it->unknown001(pointer)) {
        unknown018.erase(it);
        break;
      }
    }
  }
  auto it = mm::mtl::find(_existHandle.begin(), _existHandle.end(), HandleRegion(handle, region));
  if (it != _existHandle.end()) {
    _existHandle.erase(it);
  }
  if (s_hLastFree == handle) {
    s_hLastFree = ALLOC_HANDLE();
  }
  region->destroy();
  _region->deallocate(region);
  if (s_ptrMap.unknown2000 != 0) {
    u32 key = handle.unknown00 & s_ptrMap.unknown2010;
    unknown002 &slot = s_ptrMap.unknown00[key % s_ptrMap.unknown2000];
    if (slot.m_region != nullptr) {
      slot.m_region = nullptr;
      slot.unknown08 = 0;
    }
  }
}

mm::mtl::IAllocator *MemManager::getAllocator(const ALLOC_HANDLE &handle) {
  ml::CS lock(unknown020());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr) {
    auto it = mm::mtl::find(_existHandle.begin(), _existHandle.end(), HandleRegion(handle, region));
    if (it != _existHandle.end()) {
      return &it->m_memHandlebaseAllocator;
    }
  }
  return nullptr;
}

bool MemManager::hasMemory(const ALLOC_HANDLE &handle, const void *pointer) {
  ml::CS lock(unknown020());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr && region->hasMemory(pointer);
}

MemManager::Region *MemManager::getArea(const ALLOC_HANDLE &handle, const void *pointer) {
  ml::CS lock(unknown022());
  return getArea_section(handle, pointer);
}

bool MemManager::getDebInfo(MemoryInfo1 *info, u32 num, ALLOC_HANDLE handle) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr && region->getMemInfo1(info, num);
}

void *MemManager::allocate(ALLOC_HANDLE handle, size_t size, size_t alignment, bool isBack, const char *name, int line) {
  ml::CS lock(unknown022());
  return allocate_section(handle, size, alignment, isBack, name, line);
}

void *MemManager::allocate_tail(ALLOC_HANDLE handle, size_t size, size_t alignment, bool isBack, const char *name, int line) {
  ml::CS lock(unknown022());
  return allocate_tail_section(handle, size, alignment, isBack, name, line);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// deallocate_section (0x7100781d60): a range-for or iterator loop in the caller reverses the two loop increments;
// a bool result gives tbz instead of cbz after the range lock is released at 0x7100781e40.
static int isManagedAddress(const void *pointer) {
  ml::CS lock(unknown021());
  for (const unknown017 &range : unknown018) {
    if (range.unknown001(pointer)) {
      return 1;
    }
  }
  return 0;
}

void MemManager::deallocate_section(void *pointer, size_t size, bool isBack) {
  if (pointer == nullptr) {
    return;
  }
  if (!isManagedAddress(pointer)) {
    free(pointer);
    return;
  }
  ml::CS lock(unknown022());
  Region *region = getArea_section(ALLOC_HANDLE(), pointer);
  if (region != nullptr) {
    region->deallocate(pointer, size, isBack);
    s_hLastFree = region->unknown68;
  } else {
    free(pointer);
  }
}

// Defining Region::deallocate first lets clang discard the size argument in the callers of deallocate_section
// (operator delete(void*) at 0x710077d4e0: 7 instructions instead of 8).
void MemManager::Region::deallocate(void *pointer, size_t size, bool isBack) {
  if (!(unknownb0 & UNKNOWN001_UNKNOWN_1) || isBack) {
    if (pointer != nullptr && m_iMemAllocator != nullptr) {
      m_iMemAllocator->deallocate(pointer, 0);
      m_allocs--;
    }
  } else {
    ml::CSNC lock(m_criticalSectionNC);
    if (pointer != nullptr && m_iMemAllocator != nullptr) {
      m_iMemAllocator->deallocate(pointer, 0);
      m_allocs--;
    }
  }
}

size_t MemManager::maxAllocSize(ALLOC_HANDLE handle) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr ? region->maxAllocSize() : 0;
}

bool MemManager::getMemoryInfo(ALLOC_HANDLE handle, MemoryInfo *info) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region == nullptr || region->empty()) {
    return false;
  }
  region->memoryInfo(info);
  return true;
}

bool MemManager::isHandleMemory(void *pointer) {
  ml::CS lock(unknown022());
  Region *region = getArea_section(ALLOC_HANDLE(), pointer);
  return region != nullptr && region->getTopAdr() == pointer;
}

size_t MemManager::getAllocSize(void *pointer) {
  ml::CS lock(unknown022());
  if (pointer != nullptr) {
    Region *region = getArea_section(ALLOC_HANDLE(), pointer);
    if (region != nullptr) {
      return region->getAllocSize(pointer);
    }
  }
  return 0;
}

bool MemManager::empty(ALLOC_HANDLE handle) {
  ml::CS lock(unknown022());
  return s_ptrMap.unknown003(handle) == nullptr;
}

void MemManager::log(ALLOC_HANDLE handle, bool isDetail, MemoryInfo *info) {
  ml::CS lock(unknown022());
  log_section(handle, isDetail, info);
}

void MemManager::log_callSTack(ALLOC_HANDLE handle, void *callStack) {
  if (callStack != nullptr && handle.isValid()) {
    ml::CS lock(unknown022());
    Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
    if (region != nullptr) {
      region->log_callSTack(callStack);
    }
  }
}

bool MemManager::isExistCallStack(ALLOC_HANDLE handle) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr && !region->empty() && region->m_iMemAllocator->getType() == ALLOCATOR_TYPE_UNKNOWN_1;
}

bool MemManager::valid(const ALLOC_HANDLE &handle, bool check) {
  ml::CS lock(unknown022());
  return valid_section(handle, check);
}

void MemManager::setBlockSize(const ALLOC_HANDLE &handle, size_t blockSize) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region != nullptr && blockSize != 0) {
    region->m_blockSize = blockSize;
  }
}

u32 MemManager::getAllocs(const ALLOC_HANDLE &handle) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region == nullptr) {
    return 0;
  }
  MemoryInfo info;
  region->memoryInfo(&info);
  return info.unknown28;
}

void *MemManager::getTopAdr(const ALLOC_HANDLE &handle) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr ? region->getTopAdr() : nullptr;
}

size_t MemManager::getTotalSize(ALLOC_HANDLE handle) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr ? region->unknown10 : 0;
}

const char *MemManager::getName(ALLOC_HANDLE handle) {
  ml::CS lock(unknown022());
  if (!handle.isValid()) {
    return nullptr;
  }
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  return region != nullptr ? region->m_name.c_str() : "";
}

// 0x7100783644 reserves one extra block; it counts the image itself only when allocated from the region being inspected.
MEMIMAGE_HEAD *MemManager::getMemImage(ALLOC_HANDLE handle, ALLOC_HANDLE image) {
  ml::CS lock(unknown022());
  Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
  if (region == nullptr) {
    return nullptr;
  }
  size_t allocs = getAllocs(handle);
  if (allocs == 0) {
    return nullptr;
  }
  size_t size = sizeof(MEMIMAGE_HEAD) + (allocs + 1) * sizeof(MEMIMAGE_HEAD::unknown001);
#line 1522
  MEMIMAGE_HEAD *head = static_cast<MEMIMAGE_HEAD *>(allocate(image, size, 16, false, __FILE__, __LINE__));
  size_t count = handle == image ? allocs + 1 : allocs;
  head->unknown08 = size;
  head->unknown10 = count;
  head->unknown00 = getTotalSize(handle);
  region->getMemImage(head);
  return head;
}

// isMemParent (0x7100783760) and its two inlined copies in logMemTree branch to the size comparison on pointer equality.
// With integer addresses clang puts the hasMemory path last instead.
bool MemManager::isMemParent(ALLOC_HANDLE handle, ALLOC_HANDLE parent) {
  if (getTopAdr(handle) == getTopAdr(parent)) {
    return getTotalSize(handle) < getTotalSize(parent);
  }
  return hasMemory(parent, getTopAdr(handle));
}

void MemManager::logMemTree(ALLOC_HANDLE handle, MemoryInfo *info, int depth) {
  for (auto it = _existHandle.begin(); it != _existHandle.end(); ++it) {
    ALLOC_HANDLE current = it->m_ALLOC_HANDLE;
    if (current == handle) {
      MemoryInfo memory;
      if (getMemoryInfo(current, &memory)) {
        // The build retains the FixStr append and its length assertion (0x710078391c), but no log output.
        mm::mtl::FixStr<64> indent;
        for (int i = 0; i < depth; ++i) {
          indent += "  ";
        }
      }
    }
    if (isMemParent(current, handle)) {
      logMemTree(current, info, depth + 1);
    }
  }
}

MemManager::Region *MemManager::getAreaChild(Region *region, const void *pointer) {
  auto it = region->unknownb4.begin();
  bool more = it != region->unknownb4.end();
  while (more) {
    Region *child = static_cast<Region *>(s_ptrMap.unknown003(*it));
    if (child != nullptr && child->getArea(pointer) != nullptr) {
      region = child;
      it = region->unknownb4.begin();
      more = it != region->unknownb4.end();
    } else {
      // 0x71007810c0 tests the next node index against the sentinel (0), not the advanced iterator against end().
      more = it.node()->mNext != 0;
      ++it;
    }
  }
  return region;
}

// Inferred role: the innermost region which holds the pointer, null when it is outside the region; original name unknown.
static inline MemManager::Region *unknown027(MemManager::Region *region, const void *pointer) {
  region = region->getArea(pointer);
  return region != nullptr ? MemManager::getAreaChild(region, pointer) : nullptr;
}

MemManager::Region *MemManager::getArea_section(const ALLOC_HANDLE &handle, const void *pointer) {
  if (!handle.isValid()) {
    if (s_hLastFree.isValid()) {
      Region *region = static_cast<Region *>(s_ptrMap.unknown003(s_hLastFree));
      if (region != nullptr) {
        Region *area = unknown027(region, pointer);
        if (area != nullptr) {
          return area;
        }
      }
    }
    for (u32 i = 0; i < _existHandle.size(); i++) {
      Region *region = _existHandle[i].m_region;
      if (region != nullptr && (region->unknownb0 & Region::UNKNOWN001_UNKNOWN_6)) {
        Region *area = unknown027(region, pointer);
        if (area != nullptr) {
          return area;
        }
      }
    }
  } else {
    Region *region = static_cast<Region *>(s_ptrMap.unknown003(handle));
    if (region != nullptr) {
      Region *area = getAreaChild(region, pointer);
      if (area != nullptr) {
        return area;
      }
    }
  }
  return nullptr;
}

ALLOC_HANDLE MemManager::getHandle(const void *pointer) {
  ALLOC_HANDLE handle;
  ml::CS lock(unknown022());
  Region *region = getArea_section(ALLOC_HANDLE(), pointer);
  if (region != nullptr) {
    handle = region->unknown68;
  }
  return handle;
}

void *MemManager::reallocate(void *pointer, size_t size, bool isBack) {
  ml::CS lock(unknown022());
  Region *region = getArea_section(ALLOC_HANDLE(), pointer);
  return region != nullptr ? region->reallocate(pointer, size, isBack) : nullptr;
}

void *MemManager::reallocate_section(void *pointer, size_t size, bool isBack) {
  Region *region = getArea_section(ALLOC_HANDLE(), pointer);
  return region != nullptr ? region->reallocate(pointer, size, isBack) : nullptr;
}

size_t getMemoryChunkSize(void *pointer) {
  size_t size = 0;
  if (pointer != nullptr) {
    mchunkptr p = mem2chunk(pointer);
    if (is_inuse(p)) {
      size = chunksize(p) - overhead_for(p);
    }
  }
  return size;
}

void DlAllocator::create(void *buffer, size_t size, const char *name) {
  m_name = name;
  unknown30 = nullptr;
  unknown38 = buffer;
  unknown40 = size;
  if (buffer != nullptr) {
    unknown30 = static_cast<mstate>(create_mspace_with_base(buffer, size));
    mspace_set_stats(unknown30, name);
  }
}

void DlAllocator::swap(DlAllocator &other) {
  mm::mtl::FixStr<32> name(m_name);
  m_name = other.m_name;
  other.m_name = name;
  void *buffer = unknown38;
  unknown38 = other.unknown38;
  other.unknown38 = buffer;
  mstate space = unknown30;
  unknown30 = other.unknown30;
  other.unknown30 = space;
  size_t size = unknown40;
  unknown40 = other.unknown40;
  other.unknown40 = size;
}

DlAllocator::DlAllocator() : unknown30(nullptr), unknown38(nullptr), unknown40(0) {}

DlAllocator::~DlAllocator() {}

void DlAllocator::destroy() {
  unknown38 = nullptr;
  unknown40 = 0;
  unknown30 = nullptr;
}

const char *DlAllocator::getName() const { return m_name.c_str(); }

void *DlAllocator::allocate(size_t size, size_t alignment) { return allocate(size, 16, "no name", 0); }

size_t DlAllocator::getAllocSize(size_t size) const {
  size_t total = size + sizeof(unknown001);
  if ((total & 0xf) != 0) {
    total = total + 16 - (total & 0xf);
  }
  return total;
}

void DlAllocator::finalizeFooter(void *footer) {
  unknown001 *info = static_cast<unknown001 *>(footer);
  if (info != nullptr && info->m_callStackInfo != nullptr) {
    m_callStackManager.remove(info->m_callStackInfo);
    info->m_callStackInfo = nullptr;
  }
}

void DlAllocator::initFooter(void *footer, const char *file, int line, int size) {
  unknown001 *info = static_cast<unknown001 *>(footer);
  if (info != nullptr) {
    int length = file != nullptr ? __builtin_strlen(file) : 0;
    int separator = -1;
    for (int i = 0; i < length; i++) {
      if (file[i] == '\\' || file[i] == '/') {
        separator = i;
      }
    }
    info->unknown00 = 0x44434241;
    info->unknown08 = size;
    if (MemManager::isCollectCallStack()) {
      info->m_callStackInfo = m_callStackManager.regist(4, separator < 0 ? file : file + (separator + 1), line);
    } else {
      info->m_callStackInfo = nullptr;
    }
  }
}

CallStackInfo::CallStackInfo() : unknown10(0x43534931), unknown14(0), unknown98("noname"), unknowna0(0), unknowna4(0) {}

CallStackInfo::CallStackInfo(void **stack, u32 count, mm::mtl::IAllocator *allocator, const char *file, u32 line) : unknown10(0x43534931), unknown14(0), unknowna0(line), unknowna4(count) {
  u32 length = count < 16 ? count : 15;
  unknown98 = file == nullptr ? "noname" : file;
  for (u32 i = 0; i < length; i++) {
    unknown18[i] = stack[i];
  }
  unknown18[length] = nullptr;
}

int CallStackInfo::addRef() const { return ++unknown14; }

int CallStackInfo::release() { return --unknown14; }

bool CallStackInfo::equal(void **stack, u32 count, const char *file, u32 line) const {
  if (unknown98 == file && unknowna0 == line) {
    u32 length = unknowna4;
    if (count <= length) {
      length = count;
    }
    for (u32 i = 0; i < length; i++) {
      if (stack[i] != unknown18[i]) {
        return false;
      }
    }
    return true;
  }
  return false;
}

void CallStackInfo::log() {
  if (unknowna4 != 0) {
    mlStackTrace(unknown18);
  }
}

void CallStackManager::initialize() {
  m_maxAllocate = 0;
  m_nowAllocate = 0;
  m_maxAllocateSize = 0;
  m_nowAllocateSize = 0;
  m_bufferSize = 0;
  m_maxRefCount = 0;
  size_t size = MAX_ALLOCATE_SIZE * sizeof(CallStackInfo);
  m_buffer = malloc(size);
  if (m_buffer != nullptr) {
    m_allocator.create(m_buffer, size, "CallStackAllocator");
    m_bufferSize = size;
  }
}

// Inferred role: backing store of unknown003, the heap of the memory manager records (0x71014c7900); original name unknown.
static u8 unknown025[0x700000];

void MemManager::initialize() {
  CallStackManager::initialize();
  unknown003.create(unknown025, sizeof(unknown025), "MemManagerHeap");
  unknown026();
  _region = new (unknown003.allocate(sizeof(mm::mtl::FixedObjectAllocator<Region, 512>), 8)) mm::mtl::FixedObjectAllocator<Region, 512>;
  s_bInitialize = true;
}

void CallStackManager::finalize() {
  if (m_buffer != nullptr) {
    m_allocator.destroy(false);
    free(m_buffer);
    m_buffer = nullptr;
    m_bufferSize = 0;
  }
}

// The two symbols force the conversion: GetBacktrace fills a u64 * (_ZN2nn4diag12GetBacktraceEPmi), CallStackInfo reads a void ** (_ZNK3mtl13CallStackInfo5equalEPPvjPKcj).
CallStackInfo *CallStackManager::regist(u32 skip, const char *file, u32 line) {
  if (m_buffer == nullptr) {
    return nullptr;
  }
  u64 addresses[31];
  u32 count = nn::diag::GetBacktrace(addresses, 30);
  if (count == 0) {
    return nullptr;
  }
  u32 first = count > skip ? skip : count - 1;
  u32 length = count - first;
  if (length > 14) {
    length = 14;
  }
  for (iterator it = begin(); it != end(); ++it) {
    if (it->equal(reinterpret_cast<void **>(&addresses[first]), length, file, line)) {
      if (it->addRef() > m_maxRefCount) {
        m_maxRefCount = it->unknown14;
      }
      return it.get();
    }
  }
  ml::CS lock(m_criticalSection);
  void *memory = m_allocator.allocate(sizeof(CallStackInfo), 8);
  CallStackInfo *info = nullptr;
  if (memory != nullptr) {
    info = new (memory) CallStackInfo(reinterpret_cast<void **>(&addresses[first]), length, &m_allocator, file, line);
    info->addRef();
    push_back(info);
    m_nowAllocate++;
    m_nowAllocateSize += sizeof(CallStackInfo);
    if (m_nowAllocate > m_maxAllocate) {
      m_maxAllocate = m_nowAllocate;
    }
    if (m_nowAllocateSize > m_maxAllocateSize) {
      m_maxAllocateSize = m_nowAllocateSize;
    }
  }
  return info;
}

bool CallStackManager::validMemoryRange(void *pointer) {
  if (pointer == nullptr) {
    return true;
  }
  if (pointer < m_buffer) {
    return false;
  }
  return reinterpret_cast<size_t>(pointer) < m_bufferSize + reinterpret_cast<size_t>(m_buffer);
}

void CallStackManager::remove(CallStackInfo *info) {
  if (info != nullptr) {
    if (info->unknown14 == 1) {
      erase(info);
    }
    if (info->release() == 0) {
      ml::CS lock(m_criticalSection);
      m_allocator.deallocate(info);
    }
  }
}

// Inferred role: offset of the footer written by initFooter from the memory of an allocation: the end of the usable
// size of its chunk, the size of the footer backwards when the chunk is not in use; original name unknown.
static size_t unknown015(const void *memory) { return mspace_usable_size(memory) - sizeof(DlAllocator::unknown001); }

// Inferred role: footer written by initFooter at the end of the memory of an allocation; original name unknown.
static DlAllocator::unknown001 *unknown016(mchunkptr p) { return reinterpret_cast<DlAllocator::unknown001 *>(static_cast<u8 *>(chunk2mem(p)) + unknown015(chunk2mem(p))); }

void *DlAllocator::allocate(size_t size, size_t alignment, const char *file, int line) {
  // The game asserts alignment <= 0x10000000 here with the assertion of mm::clamp ("mi<=ma", line 819 of mm_math.h) whose result is not used.
  mm::clamp<size_t>(16, alignment, 0x10000000);
  if (unknown30 == nullptr) {
    return nullptr;
  }
  size_t total = getAllocSize(size);
  void *memory = mspace_memalign(unknown30, alignment, total);
  if (memory != nullptr) {
    if (total < 16) {
      mm::mtl::unknown001(memory, 0xf3f3f3f3, total);
    } else {
      mm::mtl::unknown001(memory, 0xf3f3f3f3, 16);
    }
    size_t offset = unknown015(memory);
    initFooter(static_cast<u8 *>(memory) + offset, file, line, offset);
  }
  return memory;
}

void *DlAllocator::getNewInfo(const void *pointer, size_t &size) {
  size = 0;
  size_t address = reinterpret_cast<size_t>(pointer);
  if (address != 0) {
    size_t offset = unknown015(pointer);
    address = offset + address;
    size = static_cast<int>(offset) > 0 ? offset : 0;
    address = static_cast<int>(offset) > 0 ? address : 0;
  }
  return reinterpret_cast<void *>(address);
}

void DlAllocator::deallocate(void *pointer, size_t size) {
  if (pointer != nullptr && unknown30 != nullptr) {
    size_t address = reinterpret_cast<size_t>(pointer);
    size_t offset = unknown015(pointer);
    unknown001 *info = reinterpret_cast<unknown001 *>(offset + address);
    if (info != nullptr && static_cast<int>(offset) > 0 && info->m_callStackInfo != nullptr) {
      m_callStackManager.remove(info->m_callStackInfo);
      info->m_callStackInfo = nullptr;
    }
    mspace_free(unknown30, pointer);
  }
}

void *DlAllocator::reallocate(void *pointer, size_t size) {
  if (pointer == nullptr || unknown30 == nullptr) {
    return nullptr;
  }
  CallStackInfo *callStack = reinterpret_cast<unknown001 *>(static_cast<u8 *>(pointer) + unknown015(pointer))->m_callStackInfo;
  const char *file = callStack != nullptr ? callStack->unknown98 : "noname";
  u32 line = callStack != nullptr ? callStack->unknowna0 : 0;
  void *memory = mspace_realloc(unknown30, pointer, getAllocSize(size));
  if (memory == nullptr) {
    return nullptr;
  }
  size_t offset = unknown015(memory);
  initFooter(static_cast<u8 *>(memory) + offset, file, line, offset);
  return memory;
}

// Inferred macro name; macros leave no trace in the binary. A log which the game's build compiles to nothing.
#define MTL_DL_LOG(...) ((void)0)

// Inferred role: the walk of internal_mallinfo and internal_malloc_stats of dlmalloc 2.8 filling a MemoryInfo; original
// name unknown.
static void unknown028(mstate m, MemoryInfo *info, bool isLog, bool isDetail) {
  ensure_initialization();
  if (is_initialized(m)) {
    size_t nfree = 0;
    size_t maxFree = 0;
    msegmentptr s = &m->seg;
    size_t maxFootprint = m->max_footprint;
    s64 used = m->footprint - (m->topsize + TOP_FOOT_SIZE);
    size_t sum = TOP_FOOT_SIZE;
    size_t usedSum = TOP_FOOT_SIZE;
    int count = 0;
    int allocations = 0;
    while (s != nullptr) {
      mchunkptr q = align_as_chunk(s->base);
      while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
        void *memory = chunk2mem(q);
        size_t size = chunksize(q);
        sum += size;
        if (!is_inuse(q)) {
          used -= size;
          nfree++;
          maxFree = std::max(maxFree, size);
        } else {
          usedSum += size;
          DlAllocator::unknown001 *footer = reinterpret_cast<DlAllocator::unknown001 *>(static_cast<u8 *>(memory) + unknown015(memory));
          // The first chunk of the space is its malloc_state.
          if (count > 0 && unknown015(memory) == footer->unknown08) {
            allocations++;
          }
        }
        // The game compiles the walk twice, on isLog && isDetail, with the same code: a loop stood here whose log is compiled to nothing. What it logged is
        // unknown; the call stack of the chunk, as in checkLeakMemory, is a guess. Without a loop the function is 94 instructions against 129.
        if (isLog && isDetail && is_inuse(q)) {
          CallStackInfo *callStack = unknown016(q)->m_callStackInfo;
          if (callStack != nullptr) {
            for (u32 i = 0; i < callStack->unknowna4; i++) {
              MTL_DL_LOG(callStack->unknown18[i]);
            }
          }
        }
        q = next_chunk(q);
        count++;
      }
      if (maxFootprint > sum && maxFootprint - sum > maxFree) {
        maxFree = maxFootprint - sum;
      }
      s = s->next;
    }
    if (info != nullptr) {
      info->unknown00 = maxFootprint;
      info->unknown08 = maxFootprint - usedSum;
      info->unknown10 = used;
      info->unknown18 = maxFree;
      info->unknown20 = used * 100.0f / maxFootprint;
      info->unknown24 = (count - nfree) * 100.0f / count;
      info->unknown28 = allocations;
    }
  }
}

void DlAllocator::log(MemoryInfo *info, bool isDetail) const {
  mstate m = unknown30;
  if (m != nullptr && ok_magic(m)) {
    unknown028(m, info, true, isDetail);
  }
}

void DlAllocator::log_callSTack(void *callStack) const {
  if (callStack != nullptr && unknown30 != nullptr) {
    size_t address = reinterpret_cast<size_t>(callStack);
    size_t offset = unknown015(callStack);
    unknown001 *info = reinterpret_cast<unknown001 *>(offset + address);
    if (static_cast<int>(offset) > 0 && info != nullptr && info->m_callStackInfo != nullptr && info->unknown00 == 0x44434241) {
      info->m_callStackInfo->log();
    }
  }
}

void DlAllocator::memoryInfo(MemoryInfo *info) const {
  mstate m = unknown30;
  if (m != nullptr) {
    if (ok_magic(m)) {
      unknown028(m, info, false, false);
    }
    if (info != nullptr) {
      info->unknown38 = reinterpret_cast<size_t>(getName());
    }
  }
}

bool DlAllocator::hasMemory(const void *pointer) const {
  mstate m = unknown30;
  if (pointer != nullptr && m != nullptr) {
    if (ok_magic(m)) {
      ensure_initialization();
      if (is_initialized(m)) {
        for (msegmentptr s = &m->seg; s != nullptr; s = s->next) {
          mchunkptr q = align_as_chunk(s->base);
          while (reinterpret_cast<char *>(q) >= s->base && q != m->top && reinterpret_cast<char *>(q) < s->base + s->size && q->head != FENCEPOST_HEAD) {
            void *memory = chunk2mem(q);
            q = next_chunk(q);
            if (memory == pointer) {
              return true;
            }
          }
        }
      }
    }
  }
  return false;
}

// The first three conditions of the match go through a local: written as one `&&` chain, the index is tested before the pointer (6 differing rows).
size_t DlAllocator::getAllocSize(const void *pointer) const {
  mstate m = unknown30;
  if (pointer != nullptr && m != nullptr) {
    if (ok_magic(m)) {
      ensure_initialization();
      if (is_initialized(m)) {
        int index = 0;
        for (msegmentptr s = &m->seg; s != nullptr; s = s->next) {
          mchunkptr q = align_as_chunk(s->base);
          while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
            void *memory = chunk2mem(q);
            size_t size = chunksize(q);
            bool match = memory == pointer && index > 0 && is_inuse(q);
            if (match && unknown015(memory) == unknown016(q)->unknown08) {
              return size;
            }
            q = chunk_plus_offset(q, size);
            index++;
          }
        }
      }
    }
  }
  return 0;
}

bool DlAllocator::getMemInfo1(MemoryInfo1 *info, u32 num) const {
  mstate m = unknown30;
  if (m != nullptr && ok_magic(m)) {
    ensure_initialization();
    if (is_initialized(m)) {
      u32 count = 0;
      int index = 0;
      msegmentptr s = &m->seg;
      do {
        mchunkptr q = align_as_chunk(s->base);
        while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
          if (is_inuse(q) && count < num && index > 0) {
            unknown001 *footer = unknown016(q);
            MemoryInfo1 &entry = info[count];
            entry.unknown00 = reinterpret_cast<size_t>(chunk2mem(q));
            entry.unknown08 = footer->unknown08;
            entry.unknown10 = footer->m_callStackInfo != nullptr ? footer->m_callStackInfo->unknown98 : "noname";
            entry.unknown18 = footer->m_callStackInfo != nullptr ? footer->m_callStackInfo->unknowna0 : 0;
            count++;
          }
          q = next_chunk(q);
          index++;
        }
        s = s->next;
      } while (s != nullptr);
    }
  }
  // Even the populated path reaches mov w0, wzr at 0x710077e844.
  return false;
}

void DlAllocator::checkLeakMemory() {
  mstate m = unknown30;
  if (m != nullptr) {
    ensure_initialization();
    if (is_initialized(m)) {
      int index = 0;
      for (msegmentptr s = &m->seg; s != nullptr; s = s->next) {
        mchunkptr q = align_as_chunk(s->base);
        while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
          if (index > 0 && is_inuse(q)) {
            CallStackInfo *info = unknown016(q)->m_callStackInfo;
            if (info != nullptr) {
              info->log();
            }
          }
          q = next_chunk(q);
          index++;
        }
      }
    }
  }
}

void DlAllocator::getMemImage(MEMIMAGE_HEAD *head) const {
  mstate m = unknown30;
  if (m != nullptr) {
    if (ok_magic(m)) {
      ensure_initialization();
      if (is_initialized(m)) {
        int index = 0;
        u32 count = 0;
        MEMIMAGE_HEAD::unknown001 *block = head->unknown18;
        for (msegmentptr s = &m->seg; s != nullptr; s = s->next) {
          mchunkptr q = align_as_chunk(s->base);
          while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
            size_t size = chunksize(q);
            if (index > 0 && is_inuse(q) && unknown015(chunk2mem(q)) == unknown016(q)->unknown08 && count < head->unknown10) {
              block->unknown00 = reinterpret_cast<size_t>(q);
              block->unknown08 = size;
              block++;
              count++;
            }
            q = next_chunk(q);
            index++;
          }
        }
        head->unknown10 = count;
      }
    }
  } else {
    head->unknown08 = 0;
    head->unknown10 = 0;
    head->unknown00 = 0;
  }
}

template <int N> void AssetAllocator<N>::create(void *buffer, size_t size, const char *name) {
  unknown11090 = buffer;
  unknown110a8 = size >> 4;
  unknown11098 = (size >> 4) << 4;
  unknown110a0 = 0x10;
  m_name = name != nullptr ? name : "no name";
  unknown30.clear();
  unknown8860.clear();
  SMemChunk chunk;
  chunk.unknown0c = 0;
  chunk.unknown10 = unknown110a8;
  unknown30.push_back(chunk);
}

template <int N> void AssetAllocator<N>::destroy() {
  unknown110a8 = 0;
  unknown11098 = 0;
  unknown11090 = nullptr;
  unknown30.clear();
  unknown8860.clear();
}

template <int N> AllocatorType AssetAllocator<N>::getType() const { return ALLOCATOR_TYPE_UNKNOWN_2; }

template <int N> void *AssetAllocator<N>::allocate(size_t size, size_t alignment) { return allocate(size, alignment, "", 0); }

template <int N> void *AssetAllocator<N>::allocate(size_t size, size_t alignment, const char *file, int line) {
  typedef typename mm::mtl::FixedList<SMemChunk, N>::iterator iterator;
  size_t blockSize = unknown110a0;
  size_t length = blockSize < size ? size : blockSize;
  size_t align = alignment > 4 ? alignment : 4;
  size_t blocks = length / blockSize + (length % blockSize != 0);
  size_t paddedBlocks = (length + align) / blockSize + ((length + align) % blockSize != 0);
  iterator best = unknown30.end();
  bool isBestAligned = false;
  for (iterator it = unknown30.begin(); it != unknown30.end(); ++it) {
    bool isAligned = align == 0 || reinterpret_cast<size_t>(unknown001(it->unknown0c)) % align == 0;
    size_t need = isAligned ? blocks : paddedBlocks;
    int rest = it->unknown10 - need;
    if (rest < 0) {
      continue;
    }
    if (best == unknown30.end()) {
      best = it;
      isBestAligned = isAligned;
    } else if (rest < static_cast<int>(best->unknown10 - need)) {
      best = it;
      isBestAligned = isAligned;
    }
  }
  if (unknown30.end() == best) {
    return nullptr;
  }
  u32 start = best->unknown0c;
  size_t buffer = reinterpret_cast<size_t>(unknown11090);
  size_t address = reinterpret_cast<size_t>(unknown001(start));
  if (isBestAligned) {
    SMemChunk chunk;
    chunk.unknown00 = file;
    chunk.unknown08 = line;
    chunk.unknown0c = start;
    chunk.unknown10 = blocks;
    unknown8860.push_back(chunk);
    best->unknown10 -= blocks;
    best->unknown0c += blocks;
    if (best->unknown10 == 0) {
      unknown30.erase(best);
    }
    return reinterpret_cast<void *>(address);
  }
  size_t misalignment = address % align;
  size_t pad = 0;
  if (misalignment != 0) {
    pad = (align - misalignment) / blockSize;
  }
  size_t whole = best->unknown10;
  if (pad + blocks > whole) {
    return nullptr;
  }
  u32 chunkStart = best->unknown0c + pad;
  // The game widens the index before push_back: `chunkStart * blockSize` at the end does not match.
  size_t index = chunkStart;
  SMemChunk chunk;
  chunk.unknown0c = chunkStart;
  chunk.unknown00 = file;
  chunk.unknown08 = line;
  chunk.unknown10 = blocks;
  unknown8860.push_back(chunk);
  int front = chunkStart - best->unknown0c;
  best->unknown10 = front;
  int back = whole - front;
  back -= blocks;
  if (back >= 1) {
    chunk.unknown0c = chunkStart + blocks;
    chunk.unknown00 = file;
    chunk.unknown08 = line;
    chunk.unknown10 = back;
    addFreeList(chunk);
  }
  address = index * blockSize + buffer;
  if (best->unknown10 == 0) {
    unknown30.erase(best);
  }
  return reinterpret_cast<void *>(address);
}

template <int N> void *AssetAllocator<N>::allocate_tail(size_t size, size_t alignment, const char *file, int line) {
  typedef typename mm::mtl::FixedList<SMemChunk, N>::iterator iterator;
  if (unknown30.size() == 0) {
    return nullptr;
  }
  size_t length = mm::max(unknown110a0, size);
  size_t align = mm::max<size_t>(4, alignment);
  int blocks = length / unknown110a0 + (length % unknown110a0 != 0);
  iterator stop = --unknown30.begin();
  iterator last = --unknown30.end();
  SMemChunk chunk;
  for (iterator it = last; it != stop; --it) {
    int rest = it->unknown10 - blocks;
    if (rest < 0) {
      continue;
    }
    int tail = it->unknown0c + rest;
    size_t misalignment = reinterpret_cast<size_t>(unknown001(tail)) % align;
    int back = 0;
    if (misalignment != 0) {
      back = misalignment / unknown110a0;
    }
    if (back > rest) {
      continue;
    }
    chunk.unknown00 = file;
    chunk.unknown08 = line;
    chunk.unknown0c = tail - back;
    chunk.unknown10 = blocks;
    int start = chunk.unknown0c;
    unknown8860.push_back(chunk);
    if (back >= 1) {
      chunk.unknown0c = start + blocks;
      chunk.unknown10 = back;
      addFreeList(chunk);
    }
    it->unknown10 -= back + blocks;
    if (it->unknown0c == start) {
      unknown30.erase(it);
    }
    return unknown001(start);
  }
  return nullptr;
}

template <int N> void AssetAllocator<N>::deallocate(void *pointer, size_t size) {
  if (pointer != nullptr) {
    SMemChunk chunk;
    chunk.unknown0c = (reinterpret_cast<size_t>(pointer) - reinterpret_cast<size_t>(unknown11090)) / unknown110a0;
    typename mm::mtl::FixedList<SMemChunk, N>::iterator it = mm::mtl::find(unknown8860.begin(), unknown8860.end(), chunk);
    if (unknown8860.end() != it) {
      chunk = *it;
      unknown8860.erase(it);
      MM_VERIFY(mm::mtl::find(unknown8860.begin(), unknown8860.end(), chunk));
      merge(pointer, chunk);
    }
  }
}

template <int N> void *AssetAllocator<N>::reallocate(void *pointer, size_t size) { return nullptr; }

template <int N> void AssetAllocator<N>::log(MemoryInfo *info, bool isDetail) const {}

template <int N> const char *AssetAllocator<N>::getName() const { return m_name.c_str(); }

template <int N> bool AssetAllocator<N>::empty() const { return m_name.c_str()[0] == '\0'; }

template <int N> bool AssetAllocator<N>::valid() const { return m_name.c_str()[0] != '\0'; }

template <int N> bool AssetAllocator<N>::dummy() const { return m_name.c_str()[0] != '\0'; }

template <int N> bool AssetAllocator<N>::hasMemory(const void *pointer) const {
  bool found = false;
  for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (unknown001(it->unknown0c) == pointer) {
      found = true;
      break;
    }
  }
  if (!found) {
    for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown8860.begin(); it != unknown8860.end(); ++it) {
      if (unknown001(it->unknown0c) == pointer) {
        found = true;
        break;
      }
    }
  }
  return found;
}

template <int N> size_t AssetAllocator<N>::getAllocSize(const void *pointer) const {
  size_t size = 0;
  for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown8860.begin(); it != unknown8860.end(); ++it) {
    if (unknown001(it->unknown0c) == pointer) {
      size = static_cast<size_t>(it->unknown10) << 4;
      break;
    }
  }
  return size;
}

template <int N> void AssetAllocator<N>::memoryInfo(MemoryInfo *info) const {
  if (info != nullptr) {
    size_t freeSize = 0;
    size_t maxFreeSize = 0;
    for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown30.begin(); it != unknown30.end(); ++it) {
      size_t size = unknown002(it->unknown10);
      freeSize += size;
      if (size > maxFreeSize) {
        maxFreeSize = size;
      }
    }
    size_t usedSize = 0;
    for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown8860.begin(); it != unknown8860.end(); ++it) {
      usedSize += unknown002(it->unknown10);
    }
    int freeChunks = unknown30.size();
    u32 usedChunks = unknown8860.size();
    u32 chunks = usedChunks + freeChunks;
    info->unknown38 = reinterpret_cast<u64>(getName());
    info->unknown00 = unknown11098;
    info->unknown08 = freeSize;
    info->unknown10 = usedSize;
    info->unknown18 = maxFreeSize;
    f32 usedPercent = usedSize * 100.0f / unknown11098;
    f32 usedChunksPercent = usedChunks * 100.0f / chunks;
    info->unknown20 = usedPercent;
    info->unknown24 = usedChunksPercent;
    info->unknown28 = unknown8860.size();
  }
}

template <int N> void AssetAllocator<N>::getMemImage(MEMIMAGE_HEAD *head) const {
  size_t count = 0;
  MEMIMAGE_HEAD::unknown001 *block = head->unknown18;
  for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown8860.begin(); it != unknown8860.end(); ++it) {
    if (count < head->unknown10) {
      count++;
      block->unknown00 = reinterpret_cast<size_t>(unknown001(it->unknown0c));
      block->unknown08 = unknown002(it->unknown10);
      block++;
    }
  }
  head->unknown10 = count;
}

template <int N> bool AssetAllocator<N>::getMemInfo1(MemoryInfo1 *info, u32 num) const {
  u32 count = 0;
  for (typename mm::mtl::FixedList<SMemChunk, N>::const_iterator it = unknown8860.begin(); it != unknown8860.end(); ++it) {
    if (count < num) {
      count++;
      info->unknown00 = reinterpret_cast<size_t>(unknown001(it->unknown0c));
      info->unknown08 = unknown002(it->unknown10);
      info->unknown10 = it->unknown00 != nullptr ? it->unknown00 : "";
      info->unknown18 = it->unknown08;
      info++;
    }
  }
  return count != 0;
}

template <int N> void AssetAllocator<N>::addFreeList(const SMemChunk &chunk) {
  typename mm::mtl::FixedList<SMemChunk, N>::iterator it = std::lower_bound(unknown30.begin(), unknown30.end(), chunk);
  if (unknown30.end() == it) {
    unknown30.push_back(chunk);
  } else {
    unknown30.insert(it, chunk);
  }
}

// Joins the freed chunk to the free chunk that ends where it starts and to the one that starts where it ends, or adds it to the list.
// Form evidence (1.0.0: 0x7100786108): the search for the previous chunk is a loop of its own followed by a test of the iterator, so
// that the loads of the merged chunk are first made in the merge block: the order of the operands of `start + count` follows the order
// of their loads (it->unknown10, chunk.unknown10, then it->unknown0c). The merged flag is an int: a bool gives tbnz, an int cbnz/cbz.
template <int N> void AssetAllocator<N>::merge(void *pointer, const SMemChunk &chunk) {
  typedef typename mm::mtl::FixedList<SMemChunk, N>::iterator iterator;
  int count = chunk.unknown10;
  int start = chunk.unknown0c;
  int end = start + count;
  iterator next = unknown30.begin();
  iterator prev = unknown30.end();
  int merged = 0;
  iterator it = next;
  for (; it != unknown30.end(); ++it) {
    if (chunk.unknown0c == it->unknown0c + it->unknown10) {
      break;
    }
  }
  if (it != unknown30.end()) {
    count = it->unknown10 + chunk.unknown10;
    merged = 1;
    start = it->unknown0c;
    end = start + count;
    it->unknown10 = count;
    prev = it;
    next = ++it;
  }
  for (it = next; it != unknown30.end(); ++it) {
    if (end == it->unknown0c) {
      it->unknown0c = start;
      it->unknown10 += count;
      if (merged) {
        unknown30.erase(prev);
      }
      return;
    }
  }
  if (!merged) {
    addFreeList(chunk);
  }
}

// The line argument of the allocation is the line of the original file.
#line 1906
void *MemHandlebaseAllocator::allocate(size_t size, size_t alignment) { return MemManager::allocate(m_ALLOC_HANDLE, size, alignment, false, __FILE__, __LINE__); }

void MemHandlebaseAllocator::deallocate(void *pointer) { MemManager::deallocate(pointer, 0, false); }

const char *MemHandlebaseAllocator::getName() const { return "MemHandlebaseAllocator"; }

} // namespace mtl

template mm::mtl::Noncopyable<mtl::MemManager>::~Noncopyable();

template mm::mtl::FixedVector<mtl::MemManager::HandleRegion, 512>::~FixedVector();

// Inferred helper: allocates with the size, the alignment and the line as ints; original name unknown. Users: operator new (1.0.0: 0x7100783dfc) and operator new[] (0x7100783e40), whose
// size parameter is a size_t that the game passes as an int sign extended to 64 bits (sxtw x1, w0 at 0x7100783e14 and 0x7100783e58, the alignment likewise: sxtw x2, w4). With the size passed
// as it is, both have 18 instructions against the game's 17 (a mov instead of the sxtw, and the order of the handle copy).
inline void *unknown102(mtl::ALLOC_HANDLE handle, int size, int alignment, bool isBack, const char *file, int line) { return mtl::MemManager::allocate(handle, size, alignment, isBack, file, line); }

void *operator new(size_t size, mtl::ALLOC_HANDLE handle, const char *file, size_t line, int alignment, bool isBack) { return unknown102(handle, size, alignment, isBack, file, line); }

void *operator new[](size_t size, mtl::ALLOC_HANDLE handle, const char *file, size_t line, int alignment, bool isBack) { return unknown102(handle, size, alignment, isBack, file, line); }

void *operator new(size_t size) { return malloc(size); }

void *operator new[](size_t size) { return malloc(size); }

void *operator new(size_t size, const char *, size_t) { return malloc(size); }

void *operator new[](size_t size, const char *, size_t) { return malloc(size); }

void operator delete[](void *pointer) noexcept { mtl::MemManager::deallocate(pointer, 0, false); }

void operator delete(void *pointer, const std::nothrow_t &) noexcept { mtl::MemManager::deallocate(pointer, 0, false); }

void operator delete[](void *pointer, const std::nothrow_t &) noexcept { mtl::MemManager::deallocate(pointer, 0, false); }

void operator delete(void *pointer) noexcept { mtl::MemManager::deallocate(pointer, 0, false); }

void operator delete(void *pointer, mtl::ALLOC_HANDLE, const char *, size_t, int, bool) noexcept { mtl::MemManager::deallocate(pointer, 0, false); }

void operator delete[](void *pointer, mtl::ALLOC_HANDLE, const char *, size_t, int, bool) noexcept { mtl::MemManager::deallocate(pointer, 0, false); }

template class mtl::AssetAllocator<1024>;

template void mm::mtl::FixedObjectAllocator<mtl::MemManager::Region, 512>::clear();
