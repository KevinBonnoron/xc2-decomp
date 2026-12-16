#include "gf/object/component/animation/gf_debug_asm_util.h"

#include "anm/anm_animation.h"
#include "anm/anm_asm_blender.h"
#include "anm/anm_asm_control.h"
#include "anm/anm_asm_state.h"
#include "anm/anm_binding.h"
#include "anm/anm_res_clip_data.h"
#include "anm/anm_state_machine.h"
#include "anm/anm_util.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "mm_mtl/intrusive_ptr.h"

namespace anm {
class ResASM;
} // namespace anm

namespace gf {
namespace DebugAsmUtil {

u32 getFrameCount(const GfComAsm *comAsm, const char *state) {
  const anm::ResASM *resAsm = comAsm->getResource();
  if (resAsm != nullptr) {
    const anm::Binding *binding = anm::Util::getAsmBinding(*resAsm, state, 0);
    if (binding != nullptr) {
      return binding->m_pAnimation->unknown2c;
    }
  }

  return 0;
}

f32 getCurrentClipFrame(const GfComAsm *comAsm, u32 layer) {
  f32 frame = 0.0f;
  if (comAsm->unknown10 != nullptr) {
    anm::StateMachine *stateMachine = getStateMachine(comAsm->unknown10, static_cast<AnimLayer>(layer));
    if (stateMachine->unknown00.get() != nullptr) {
      const anm::AsmClip *clip = stateMachine->unknown00->getBaseClip();
      const anm::Binding *binding = clip->unknown18->m_pBinding;
      if (binding != nullptr) {
        frame = clip->getLocalTime() * binding->m_pAnimation->unknown24;
      }
    }
  }

  return frame;
}

void setCurrentClipFrame(const GfComAsm *comAsm, u32 layer, f32 frame) {
  // The game (0x71004fbbdc) reads the asm control once (`ldr x8, [x0, #16]` at 0x71004fbbec, no reload after the virtual `getBaseClip` call at 0x71004fbc20) and computes
  // `layer < LAYER_MAX` as a value after that call (`cmp w20, #6; cset w9, hi` at 0x71004fbc2c) that the binding test `cbz x8` (0x71004fbc34) is followed by (`tbnz w9`, 0x71004fbc38);
  // the tail call is on the unselected `&unknown70[layer]` (x19). The local and the control pointer give that order: written in the condition the layer test comes first
  // (`cmp w20, #6; b.hi` before the loads, 35 instructions).
  anm::ASMControl *control = comAsm->unknown10;
  if (control != nullptr) {
    bool isValid = layer < anm::ASMControl::LAYER_MAX;
    anm::StateMachine *stateMachine = getStateMachine(control, static_cast<AnimLayer>(layer));
    if (stateMachine->unknown00.get() != nullptr) {
      const anm::AsmClip *clip = stateMachine->unknown00->getBaseClip();
      const anm::Binding *binding = clip->unknown18->m_pBinding;
      if (binding != nullptr && isValid) {
        control->unknown70[layer].setLocalTime(frame / binding->m_pAnimation->unknown24);
      }
    }
  }
}

} // namespace DebugAsmUtil
} // namespace gf
