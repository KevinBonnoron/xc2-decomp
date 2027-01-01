#include "navi/nvmsh_res_obj.h"

#include "navi/nvmsh_res_mem_man.h"

namespace navi {

NvmshResObj::NvmshResObj()
    : unknown00(0), unknown08(nullptr), unknown10(nullptr), unknown18(nullptr), unknown20(nullptr), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(nullptr),
      unknown50(nullptr) {}

NvmshResObj::~NvmshResObj() {}

NvmshResData::NvmshResData() : unknown00(0), unknown04(0), m_readData(nullptr), unknownc0(0), unknownc8(nullptr) {}

NvmshResData::~NvmshResData() {}

void NvmshResObj::createNavi(const u8 *data) {
  const unknown001 *header = reinterpret_cast<const unknown001 *>(data);
  unknown08 = data;
  unknown10 = header;
  unknown18 = reinterpret_cast<const unknown030 *>(data + header->unknown28);
  unknown20 = reinterpret_cast<const unknown033 *>(data + header->unknown30);
  unknown28 = reinterpret_cast<const unknown099 *>(data + header->unknown54);
  unknown48 = data + header->unknown40;
  unknown30 = data + header->unknown48;
  unknown50 = data + header->unknown50;
  unknown38 = reinterpret_cast<const unknown031 *>(data + header->unknown6c);
  unknown40 = reinterpret_cast<const unknown032 *>(data + header->unknown74);
  unknown00 |= 1;
}

// The game has both functions, with the same body.
void NvmshResObj::releaseNavi() {
  unknown00 = 0;
  unknown08 = nullptr;
}

void NvmshResObj::resetNavi() {
  unknown00 = 0;
  unknown08 = nullptr;
}

void NvmshResData::createNavi() {
  if ((m_readData->unknown00 & 1) != 0) {
    unknown10[0].createNavi(static_cast<const u8 *>(unknownc8->unknown18));
    if ((m_readData->unknown00 & 2) != 0) {
      unknown10[1].createNavi(static_cast<const u8 *>(unknownc8->unknown18) + m_readData->unknown0c);
    }
  } else if ((m_readData->unknown00 & 2) != 0) {
    unknown10[1].createNavi(static_cast<const u8 *>(unknownc8->unknown18));
  }
  unknown04 = 0;
  unknown00 = 0x11;
}

void NvmshResData::resetNavi() {
  unknown10[0].resetNavi();
  unknown10[1].resetNavi();
  if ((m_readData->unknown00 & 1) != 0) {
    unknown10[0].createNavi(static_cast<const u8 *>(unknownc8->unknown18));
    if ((m_readData->unknown00 & 2) != 0) {
      unknown10[1].createNavi(static_cast<const u8 *>(unknownc8->unknown18) + m_readData->unknown0c);
    }
  } else if ((m_readData->unknown00 & 2) != 0) {
    unknown10[1].createNavi(static_cast<const u8 *>(unknownc8->unknown18));
  }
}

void NvmshResData::setReadData(const _NvMhAllReadObj *readData, int offset) {
  m_readData = readData;
  unknownc0 = offset;
}

void NvmshResData::releaseNavi(NvmshResMemMan *memMan) {
  NvmshResMemObj *object = unknownc8;
  unknown00 = 0;
  unknown04 = 0;
  unknown10[0].releaseNavi();
  unknown10[1].releaseNavi();

  if (object != nullptr) {
    memMan->releaseFreeObj(object);
    unknownc8 = nullptr;
  }
}

void NvmshResData::update(NvmshResMemMan *memMan) {
  if ((unknown00 & 1) == 0) {
    return;
  }

  if ((unknown00 & 4) != 0) {
    if (++unknown04 >= 4) {
      releaseNavi(memMan);
    }
  } else if ((unknown00 & 0x10) != 0) {
    unknown04 = 0;
    if ((unknownc8->unknown10 & 4) != 0) {
      resetNavi();
      unknownc8->unknown10 &= ~4;
    }
  } else if (++unknown04 >= 0x10) {
    unknown04 = 0;
    unknown00 |= 4;
  } else {
    if ((unknownc8->unknown10 & 4) != 0) {
      resetNavi();
      unknownc8->unknown10 &= ~4;
    }
  }
  unknown00 &= ~0x10;
}

void NvmshResData::releaseCall() {
  unknown00 |= 4;
  unknown04 = 0;
}

} // namespace navi

// The game builds these files in the same unit, after this one and in this order: nvmsh_res_man.cpp (0x71008eeb90 to 0x71008f0858, NvmshResMan::tail at 0x71008ef3a8), then
// nvmsh_res_mem_man.cpp (0x71008f0858 to 0x71008f0b28). releaseFreeObj (0x71008eeb44) is inlined by the game in releaseNavi; keep its definition visible in this unit.
#include "nvmsh_res_man.cpp"
#include "nvmsh_res_mem_man.cpp"
