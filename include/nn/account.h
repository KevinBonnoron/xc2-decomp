#pragma once
#include "nn/result.h"
#include "types.h"

// Follows include/nn/account.h of open-ead/nnheaders (import _ZN2nn7account9CloseUserERKNS0_10UserHandleE).
namespace nn {
namespace account {

class Uid {
public:
  u64 m_Storage[2];
};

class UserHandle {
public:
  Uid m_Uid;
  void *m_Handle;
};

void CloseUser(const UserHandle &handle);
// The game imports _ZN2nn7account19OpenPreselectedUserEPNS0_10UserHandleE, _ZN2nn7account9GetUserIdEPNS0_3UidERKNS0_10UserHandleE
// and _ZN2nn7account12ListAllUsersEPiPNS0_3UidEi (ml::DevFileNxTh::initializeSave, 0x7100728b80).
Result OpenPreselectedUser(UserHandle *handle);
Result GetUserId(Uid *uid, const UserHandle &handle);
Result ListAllUsers(int *count, Uid *uids, int maxCount);

} // namespace account
} // namespace nn
