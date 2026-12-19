#include "ui/plugin/ui_object_sync_plugin.h"

#include "framework/memory/framework_memory.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec2.h"

namespace ui {

UIObjectSyncPlugin::UIObjectSyncPlugin() : m_targetObject(0), m_targetFlag(0) {}

UIObjectSyncPlugin::~UIObjectSyncPlugin() { ; }

UIObjectSyncPlugin *UIObjectSyncPlugin::create(u32 handle) {
// __LINE__ is the line argument of the operator new call.
#line 45
  UIObjectSyncPlugin *plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectSyncPlugin();
  plugin->addRef();
  UIObjectAcc acc(handle);
  if ((!acc.isValid() || !UIObjectPluginUtil::attachPlugin(handle, plugin)) && plugin != nullptr) {
    plugin->release();
    plugin = nullptr;
  }
  return plugin;
}

void UIObjectSyncPlugin::setTargetObject(u32 handle) { m_targetObject = handle; }

void UIObjectSyncPlugin::setTargetFlag(u32 flags) { m_targetFlag = flags; }

void UIObjectSyncPlugin::execute(UIObjectAcc &acc) {
  UIObjectAcc target(m_targetObject);
  if (target.isValid() && m_targetFlag != 0) {
    if (m_targetFlag & TARGET_POS) {
      mm::Pnt<s16> pos;
      target.getPos(pos);
      acc.setPos(pos);
    } else if (m_targetFlag & TARGET_POS_CENTER) {
      mm::Pnt<s16> pos;
      target.getPosCenter(pos);
      acc.setPosCenter(pos);
    }
    if (m_targetFlag & TARGET_SCALE) {
      mm::Vec2 scale;
      target.getScale(scale);
      acc.setScale(scale);
    }
    if (m_targetFlag & TARGET_ROT) {
      f32 rot;
      target.getRot(rot);
      acc.setRot(rot);
    }
    if (m_targetFlag & TARGET_ALPHA) {
      f32 alpha;
      target.getAlpha(alpha);
      acc.setAlpha(alpha);
    }
    if (m_targetFlag & TARGET_DISP) {
      acc.setDisp(target.isDisp());
    }
    if (m_targetFlag & TARGET_DISP_REVERSE) {
      acc.setDisp(!target.isDisp());
    }
  }
  UIObjectPlugin::execute(acc);
}

const mm::mtl::RTTI *UIObjectSyncPlugin::getRTTI() const { return &m_rtti; }

bool UIObjectSyncPlugin::isNeedUpdate(UIObjectAcc &acc) { return true; }

} // namespace ui
