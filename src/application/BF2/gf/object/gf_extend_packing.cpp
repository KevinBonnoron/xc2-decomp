#include "anm/anm_array-inl.h"
#include "anm/anm_array.h"
#include "anm/anm_asm_listener.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_res_asm.h"
#include "framework/effect/effect_clip.h"
#include "framework/sound/sound_res_trigger.h"
#include "gf/asset/gf_extend_resource.h"
#include "gf/object/component/gf_com_sound.h"
#include "gf/object/gf_obj_factory.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/reference_object.h"
#include "types.h"

// Its own unit: the game calls the constructor from the factory (unknown007, 0x710059fe2c), so its body was not visible there.
namespace gf {

GfExtendPacking::GfExtendPacking() : GfExtendResource(1), unknown10(nullptr), unknown18(nullptr) {}

GfExtendPacking::~GfExtendPacking() {
  anm::unknown001(unknown10);
  mm::mtl::safeRelease(unknown18);
}

const mm::mtl::RTTI *GfExtendPacking::getRTTI() const { return &m_rtti; }

// Inferred role: makes the annotation which plays the sound of a trigger; original name unknown.
static inline void unknown001(anm::AsmAnnotetion &annotation, void *info) {
  annotation.unknown00 = SOUND_CALLBACK_EVENT_NAME;
  annotation.unknown08 = 4;
  annotation.unknown10_ptr = info;
}

void GfExtendPacking::registerSoundTrigger() {
  if (unknown10 != nullptr) {
    for (fw::SoundResTriggerImporter::unknown001 *trigger : unknown20) {
      for (fw::ResSoundTriggerInfo &info : trigger->unknown00) {
        anm::AsmAnnotetion annotation;
        unknown001(annotation, &info);
        unknown10->setEnterAnnotation(4, info.unknown00, annotation);
      }
      for (fw::ResSoundTriggerInfo &info : trigger->unknown10) {
        anm::AsmAnnotetion annotation;
        unknown001(annotation, &info);
        unknown10->setLeaveAnnotation(4, info.unknown00, annotation);
      }
      if (trigger->unknown20.size() != 0) {
        for (fw::unknown014 &info : trigger->unknown20) {
          f32 frame = info.unknown40;
          anm::AsmAnnotetion annotation;
          unknown001(annotation, &info);
          unknown10->setFrameAnnotation(4, info.unknown00, frame, annotation);
        }
        unknown10->sortAnnotation(4);
      }
    }
  }
}

} // namespace gf
