#include "device/nx/th_dev_file_nx.h"

#include "device/nx/dev_file_nx_th.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "nn/account.h"
#include "nn/diag.h"
#include "nn/fs.h"
#include "nn/result.h"

namespace ml {

#line 427
void DevFileNxTh::initializeSave() {
  nn::account::Uid uid = {};
  if (nn::account::OpenPreselectedUser(&m_appuser).IsSuccess()) {
    m_validuser = true;
    NN_ASSERT(nn::account::GetUserId(&uid, m_appuser).IsSuccess());
  }
  if (uid.m_Storage[0] == 0 && uid.m_Storage[1] == 0) {
    uid = {};
    int count = 0;
    if (nn::account::ListAllUsers(&count, &uid, 1).IsSuccess() && count != 0) {
    } else {
      NN_LOG("error: user account not exist!!\n");
      return;
    }
  }
  if (nn::fs::IsSaveDataExisting(uid)) {
    nn::Result result = nn::fs::MountSaveData("save", uid);
    if (!result.IsSuccess()) {
      nn::diag::detail::AbortImpl("", "", "", 0, &result, "");
    }
    m_mountSave = true;
    return;
  }
  nn::Result ensure = nn::fs::EnsureSaveData(uid);
  if (ensure.GetModule() == 2 && ensure.GetDescription() >= 30 && ensure.GetDescription() <= 45) {
    return;
  }
  nn::Result result = nn::fs::MountSaveData("save", uid);
  if (!result.IsSuccess()) {
    nn::diag::detail::AbortImpl("", "", "", 0, &result, "");
  }
  m_mountSave = true;
}

namespace device_detail {

mtl::ALLOC_HANDLE hMemFile;

void *allocateFile(size_t size) { return mtl::MemManager::allocate(hMemFile, size, 4, false, "no name", 0); }

void deallocateFile(void *pointer, size_t size) { mtl::MemManager::deallocate(pointer, 0, false); }

void *allocateDebug(size_t size) { return mtl::MemManager::allocate(hMemFile, size, 4, false, "no name", 0); }

void deallocateDebug(void *pointer, size_t size) { mtl::MemManager::deallocate(pointer, 0, false); }

} // namespace device_detail
} // namespace ml
