// No game string names this file: named after VwTaskRoot, which it defines.
#include "dir/vw_process.h"
#include "ml/work_util.h"
#include "mtl/alloc_handle.h"

namespace ml {
class WinView;
} // namespace ml

namespace dir {

namespace {

// Inferred class: the root process registered four times by Reset, with empty overrides of the five VwProcess virtuals (the vtable at
// 0x7101176cb8 has no symbol); original name unknown.
class unknown001 : public VwProcess {
public:
  void Init() override {}
  void Term() override {}
  void Move() override {}
  void Draw() override {}
  void Tail() override {}
};

} // namespace

VwTaskRoot::VwTaskRoot() {
  m_vwProcessMan.Init();
  Reset();
}

// The four registrations are written out (ruling 8): a helper that creates, links and registers one root process (also with the member passed by reference) gives the same 96
// instructions but a 64 byte frame against the game's 80 (0x7100141eb4: four separate handle temporaries), measured.
void VwTaskRoot::Reset() {
  m_vwProcessMan.Reset();
  unknown001 *process = new (ml::WorkUtil::getWorkMem()) unknown001;
  process->m_vwProcessMan = &m_vwProcessMan;
  unknown58 = process;
  process->Regist(nullptr, false, nullptr, 0);
  process = new (ml::WorkUtil::getWorkMem()) unknown001;
  process->m_vwProcessMan = &m_vwProcessMan;
  unknown50 = process;
  process->Regist(nullptr, false, nullptr, 0);
  process = new (ml::WorkUtil::getWorkMem()) unknown001;
  process->m_vwProcessMan = &m_vwProcessMan;
  unknown60 = process;
  process->Regist(nullptr, false, nullptr, 0);
  process = new (ml::WorkUtil::getWorkMem()) unknown001;
  process->m_vwProcessMan = &m_vwProcessMan;
  unknown68 = process;
  process->Regist(nullptr, false, nullptr, 0);
}

void VwTaskRoot::Release() {
  m_vwProcessMan.Delete();
  m_vwProcessMan.Term();
  unknown60 = nullptr;
  unknown68 = nullptr;
  unknown50 = nullptr;
  unknown58 = nullptr;
}

void VwTaskRoot::Move() { m_vwProcessMan.Move(); }

void VwTaskRoot::Draw() { m_vwProcessMan.Draw(); }

void VwTaskRoot::Tail() {
  m_vwProcessMan.Tail();
  m_vwProcessMan.Delete();
}

void VwTaskRoot::DebugDraw(ml::WinView *view) {}

void VwTaskRoot::DebugDrawRecursive(VwProcess *process, ml::WinView *view, int &depth) {}

VwTaskRoot *VwTaskManager::Create() { return new (ml::WorkUtil::getWorkMem()) VwTaskRoot(); }

void VwTaskManager::Release(VwTaskRoot *root) {
  if (root != nullptr) {
    root->Release();
    delete root;
  }
}

} // namespace dir
