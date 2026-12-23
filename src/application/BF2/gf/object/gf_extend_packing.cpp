#include "gf/object/gf_obj_factory.h"

#include "anm/anm_reference_object.h"
#include "anm/anm_res_asm.h"
#include "framework/effect/effect_clip.h"
#include "gf/asset/gf_extend_resource.h"
#include "mm_mtl/reference_object.h"

// Its own unit: the game calls the constructor from the factory (unknown007, 0x710059fe2c), so its body was not visible there.
namespace gf {

GfExtendPacking::GfExtendPacking() : GfExtendResource(1), unknown10(nullptr), unknown18(nullptr) {}

GfExtendPacking::~GfExtendPacking() {
  anm::unknown001(unknown10);
  mm::mtl::safeRelease(unknown18);
}

const mm::mtl::RTTI *GfExtendPacking::getRTTI() const { return &m_rtti; }

} // namespace gf
