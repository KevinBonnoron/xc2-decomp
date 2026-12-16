#include "ssd/ssd_allocator.h"
#include "ssd/ssd_command_manager.h"
#include "ssd/ssd_sound.h"
#include "types.h"

namespace ssd {

void HandlePlay::Exec() { unknown08->Play(m_soundEntry, m_soundActor, unknown20, unknown24); }

void CommandManager::CommandBuffer::Init(int size) {
  // The game widens the slot count before it loads the allocator pointer (`sxtw x20, w1` at 0x710099b5fc, ahead of the GOT
  // load at 0x710099b604 of CommandManager::Init, which inlines this); written as the call argument the load comes first.
  u64 count = size;
  Allocator::Block *block = SoundMemory::allocator_->NewInstanceImpl(sizeof(unknown002), count, 16);
  unknown002 *slots;
  if (block != nullptr) {
    slots = static_cast<unknown002 *>(block->unknown08);
  } else {
    slots = nullptr;
  }
  unknown00 = slots;
  unknown08 = 0;
}

void CommandManager::CommandBuffer::Quit() {
  unknown002 *slots = unknown00;
  Allocator *allocator = SoundMemory::allocator_;
  Allocator::Block *block = allocator->GetMemoryBlock(slots);
  if (block != nullptr) {
    allocator->DeleteInstanceImpl(block);
  }
}

void CommandManager::Init(int size) {
  unknown30 = size;
  unknown00[0].Init(size);
  unknown00[1].Init(size);
  SwitchBuffer();
}

void CommandManager::Quit() {
  unknown00[0].Quit();
  unknown00[1].Quit();
}

void CommandManager::SwitchBuffer() {
  if (unknown20 != &unknown00[0]) {
    unknown20 = &unknown00[0];
    unknown28 = &unknown00[1];
  } else {
    unknown20 = &unknown00[1];
    unknown28 = &unknown00[0];
  }
  unknown20->unknown08 = 0;
}

void CommandManager::ExecuteCommands() {
  for (int i = 0; i < unknown28->unknown08; i++) {
    unknown001 *command = unknown28->unknown00[i].unknown00;
    command->Exec();
    command->~unknown001();
  }
}

} // namespace ssd
