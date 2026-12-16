#include "dr/dr_res_mdo_morp_obj.h"

#include "dr/dr_mdo_morphing.h"

namespace ml {

DrResMdoMorpObj::DrResMdoMorpObj() : unknown00(0), unknown01(0), unknown02(0), unknown08(nullptr), unknown10(0) {}

DrResMdoMorpObj::~DrResMdoMorpObj() {}

void DrResMdoMorpObj::update(MdoWrkMatRes *matRes, DrResEtcPamObj *pamObj) {
  DrMdoMorphing morphing(matRes, this, pamObj);
  morphing.updateParms();
  int blend = morphing.isBlendCheck();
  if (blend == 0) {
    if (unknown01 != 0) {
      if (unknown02 != 0) {
        morphing.oldPosVertex();
      }
      unknown01 = 0;
    }
  } else {
    morphing.resetDefVertex();
    if (blend != 1) {
      morphing.blendVertex();
    }
    unknown01 = 1;
    morphing.parmsUpdate();
  }
}

u32 DrResMdoMorpObj::calcWorkSize(const u8 *resource) {
  const unknown001 *header = reinterpret_cast<const unknown001 *>(resource);
  const unknown002 *table = reinterpret_cast<const unknown002 *>(resource + header->unknown80);
  return table->unknown04 * 0x20 + sizeof(DrResMdoMorpObj);
}

int DrResMdoMorpObj::setup(const u8 *resource, u8 *work) {
  const unknown001 *header = reinterpret_cast<const unknown001 *>(resource);
  const u8 *table = resource + header->unknown80;
  const unknown002 *info = reinterpret_cast<const unknown002 *>(table);
  const unknown003 *entry = reinterpret_cast<const unknown003 *>(table + info->unknown00);
  unknown02 = info->unknown08 & 1;
  unknown00 = 0;
  unknown01 = 0;
  // The work block carves the entry array after the object (calcWorkSize: count * 0x20 + sizeof); same carved-array cast as DrMdoCtlNom::setupWorkMdl (decision 40).
  unknown08 = static_cast<unknown004 *>(static_cast<void *>(work));
  unknown10 = info->unknown04;
  for (int i = 0; i < info->unknown04; i++, entry++) {
    unknown004 &morph = unknown08[i];
    morph.unknown00 = 0.0f;
    morph.unknown04 = 0.0f;
    unknown08[i].setFirstBlock(table + entry->unknown00);
    unknown08[i].setSecondBlock(table + entry->unknown04);
    unknown08[i].unknown18 = entry;
  }
  return info->unknown04 * 0x20 + sizeof(DrResMdoMorpObj);
}

int DrResMdoMorpObj::create(u8 *work, const u8 *resource) {
  // Carved from the work block of DrMdoCtlNom (decision 40); the game builds no constructor call here (43 instructions, `new (work)` gives 47).
  DrResMdoMorpObj *object = static_cast<DrResMdoMorpObj *>(static_cast<void *>(work));
  return object->setup(resource, work + sizeof(DrResMdoMorpObj));
}

void DrResMdoMorpObj::release(DrResMdoMorpObj *&morpObj) {
  if (morpObj != nullptr) {
    morpObj = nullptr;
  }
}

} // namespace ml
