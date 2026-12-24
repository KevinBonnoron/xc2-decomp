#pragma once
#include <stddef.h>

#include "framework/coli/coli_object.h" // IWYU pragma: keep
#include "framework/manager_object.h"
#include "framework/pointer_map.h"
#include "fw/fw_coli_check.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/list.h"
#include "mm_mtl/singleton.h"
#include "mm_mtl/unique_ptr.h"
#include "types.h"

namespace idcoli {
class IDColiManager;
} // namespace idcoli

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

class ColiManager : public ManagerObject, public mm::mtl::PtrSingleton<ColiManager> {
public:
  class Impl {
  public:
    static const u32 CONTACT_TABLE_UNKNOWN_512 = 512;                         // Inferred role: size of the contact table; original name unknown.
    static const u32 CONTACT_LIST_RESERVE_UNKNOWN_8 = 8;                      // Inferred role: reserved size of a contact list; original name unknown.
    static const u32 HANDLE_ID_UNKNOWN_2147483647 = 0x7fffffff;               // Inferred role: maximum handle id; original name unknown.
    static const u32 HANDLE_FLAG_UNKNOWN_31 = 0x80000000;                     // Inferred role: flag bit of a handle; original name unknown.
    static const u32 CONTACT_ATTRIBUTE_MASK_UNKNOWN_4293918719 = ~(1u << 20); // Inferred role: mask of the contact attributes, all bits but bit 20; original name unknown.

    static const u32 CONTACT_FLAG_UNKNOWN_0 = 1 << 0; // Inferred role: enter; original name unknown.
    static const u32 CONTACT_FLAG_UNKNOWN_1 = 1 << 1; // Inferred role: contact; original name unknown.
    static const u32 CONTACT_FLAG_UNKNOWN_2 = 1 << 2; // Inferred role: leave; original name unknown.
    static const u32 CONTACT_FLAG_UNKNOWN_3 = 1 << 3; // Inferred role: contacted; original name unknown.
    static const u32 CONTACT_FLAG_UNKNOWN_4 = 1 << 4; // Inferred role: entered; original name unknown.

    // Inferred role: flag word of a contact; original type name unknown. addContactList and makeContactList copy unknown30 and
    // unknown34 of ContactParam as one 8-byte block and unknown38 on its own (the same in xc1de): the flag word is not trivially copyable.
    struct unknown001 {
      unknown001(u32 flags) : unknown00(flags) {}
      unknown001(const unknown001 &other) : unknown00(other.unknown00) {}

      u32 unknown00; // Inferred role: flags; original member name unknown.
    };

    struct ContactParam {
      ContactParam() : unknown38(0) {}
      explicit ContactParam(u32 handle) : unknown30(handle), unknown38(0) {}

      mm::Vec3 unknown00;   // Inferred role: position; original member name unknown.
      u32 unknown10;        // Inferred role: frame; original member name unknown.
      mm::Vec3 unknown20;   // Inferred role: normal; original member name unknown.
      u32 unknown30;        // Inferred role: handle; original member name unknown.
      u32 unknown34;        // Inferred role: other handle; original member name unknown.
      unknown001 unknown38; // Inferred role: flags; original member name unknown.
    };

    struct ListParam {
      ListParam(u32 handle, mm::mtl::List<ContactParam> *contacts) : unknown00(handle), unknown08(contacts) {}

      u32 unknown00;                          // Inferred role: handle; original member name unknown.
      mm::mtl::List<ContactParam> *unknown08; // Inferred role: contacts; original member name unknown.
    };

    typedef mm::mtl::FixedList<ListParam, CONTACT_TABLE_UNKNOWN_512> ContactTable;

    Impl(mm::mtl::IAllocator *allocator, u32 capacity);
    ~Impl() { finalize(); }
    void initializeContact();
    bool initialize();
    bool finalize();
    void finalizeContact();
    void updateRelease();
    void update();
    void updateContact();
    void sendContactEvent();
    void postUpdate();
    void tail();
    u32 getFrameCount() const;
    void destroyContactTable();
    mm::mtl::List<ContactParam> *getContactList(u32 handle);
    void makeContactList(ColiObject *object, TColiCheckResult<256> &result, mm::mtl::List<ContactParam> *contacts);
    ColiObject *getObject(u32 handle, bool isCheck) const;
    void addContactList(ColiObject *object, ColiObject *other, const ContactParam &param);
    bool isContactList(mm::mtl::List<ContactParam> &contacts, u32 handle);
    void sendRemoveEvent(u32 handle);
    bool isValidObject(u32 handle);
    void registObject(ColiObject *object);
    void removeObject(ColiObject *object);
    void cleanupObject(ColiObject *object);
    void openDebugWindow();
    bool isGblId(u32 id);
    void setGblId(u32 id, bool isGlobal);
    void *getGblIdTbl();

    mm::mtl::IntrusiveList<ColiObject> unknown00; // Inferred role: objects; original member name unknown.
    ColiObject *m_groundObject;                   // Inferred role: ground object; named after the game accessor fw::ColiManager::getGroundObject.
    idcoli::IDColiManager *m_interface;           // Inferred role: manager; named after the game accessor fw::ColiManager::getInterface.
    u32 unknown28;                                // Inferred role: frame count; original member name unknown.
    mm::mtl::IAllocator *unknown30;               // Inferred role: allocator; original member name unknown.
    PointerMap m_pointerMap;                      // Inferred role: object map; original member name unknown.
    ContactTable unknown70;                       // Inferred role: contact table; original member name unknown.
  };

  ColiManager(mm::mtl::IAllocator *allocator, u32 capacity);
  ~ColiManager();
  bool initialize() override;
  bool finalize() override;
  void update();
  void postUpdate();
  void tail();
  void registObject(ColiObject *object);
  void removeObject(ColiObject *object);
  void cleanupObject(ColiObject *object);
  const idcoli::IDColiManager *getInterface() const;
  idcoli::IDColiManager *getInterface();
  void openDebugWindow();
  ColiObject *getGroundObject();
  ColiObject *getObject(u32 handle) const;
  bool isGblId(u32 id);
  void setGblId(u32 id, bool isGlobal);
  void *getGblIdTbl();

  mm::mtl::UniquePtr<Impl> unknown18; // Inferred role: impl; original member name unknown.
};

static_assert(offsetof(ColiManager::Impl::ContactParam, unknown10) == 0x10, "");
static_assert(offsetof(ColiManager::Impl::ContactParam, unknown20) == 0x20, "");
static_assert(offsetof(ColiManager::Impl::ContactParam, unknown38) == 0x38, "");
static_assert(sizeof(ColiManager::Impl::ContactParam) == 0x40, "");
static_assert(sizeof(mm::mtl::List<ColiManager::Impl::ContactParam>) == 0x80, "");
static_assert(offsetof(ColiManager::Impl, m_groundObject) == 0x18, "");
static_assert(offsetof(ColiManager::Impl, m_interface) == 0x20, "");
static_assert(offsetof(ColiManager::Impl, unknown28) == 0x28, "");
static_assert(offsetof(ColiManager::Impl, unknown30) == 0x30, "");
static_assert(offsetof(ColiManager::Impl, m_pointerMap) == 0x38, "");
static_assert(offsetof(ColiManager::Impl, unknown70) == 0x70, "");
static_assert(sizeof(ColiManager::Impl) == 0x3498, "");
static_assert(offsetof(ColiManager, unknown18) == 0x18, "");

} // namespace fw
