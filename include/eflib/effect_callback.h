#pragma once
#include "types.h"

namespace ml {
class DrMdlObj;
} // namespace ml

namespace effect {

// Interface inferred from the base of fw::EffectCasterSend (1.0.0: _ZTVN2fw16EffectCasterSendE) and from the
// SystemManager::es_create and es_set_param overloads that take it. The virtual destructor is declared first.
// getStateName and getBindData are the slots 0x18 and 0x20 that ptlib::renderer::getFramePos calls
// (0x710093c3bc and 0x710093c380); their names and that of getMdl, in slot 0x10, are those of
// fw::EffectCasterSend's symbols.
class IEffectCallBack {
public:
  virtual ~IEffectCallBack() {}
  virtual ml::DrMdlObj *getMdl() = 0;
  virtual const char *getStateName() = 0;
  virtual void *getBindData(u32 &count) = 0;
};

} // namespace effect
