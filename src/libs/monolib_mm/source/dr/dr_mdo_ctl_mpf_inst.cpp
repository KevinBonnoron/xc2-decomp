#include "dr/dr_mdo_ctl_mpf_inst.h"

#include <math.h>

#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_mdo_ctl_mpf_work.h"
#include "dr/dr_res_mdo_pnt_alpha.h"
#include "dr/dr_res_mdo_seam_wrk_pos_mpf.h"
#include "mm_math/mm_vec3.h"

namespace ml {

// Inferred role: header of an instance mpf resource; original type name unknown.
struct unknown064 {
  u8 _00[0x4];
  u32 unknown04; // Inferred role: offset of the instance data from the resource; original member name unknown.
};

DrMdoCtlMpfInst::DrMdoCtlMpfInst() {}

void DrMdoCtlMpfInst::setupInstMpf(const u8 *resource) { m_mdsMpfObjData = reinterpret_cast<const MdsMpfObjData *>(resource + reinterpret_cast<const unknown064 *>(resource)->unknown04); }

void DrMdoCtlMpfInst::calcMpfObjMdlList(int index, const u32 *list, int count, DrCalcViewWork *view) {
  const MdsMpfObjData &object = m_mdsMpfObjData[index];
  f32 range = object.unknown08;
  f32 farClip = object.unknown0c;
  f32 fadeRange = farClip * 0.05f;
  f32 fadeStart = farClip - fadeRange;
  f32 nearRange = range * 3.3f;
  f32 middleRange = range * 2.5f;
  f32 innerRange = range * 1.7f;
  f32 farClipSq = farClip * farClip;
  f32 nearSq = nearRange * nearRange;
  f32 fadeSq = fadeStart * fadeStart;
  f32 middleSq = middleRange * middleRange;
  f32 innerSq = innerRange * innerRange;
  for (int i = 0; i < count; i++, list++) {
    const MdsMpfPosData *pos = reinterpret_cast<const MdsMpfPosData *>(m_drResMdoSeamWrkPosMpf->unknown00) + (object.unknown10 + *list);
    f32 x = pos->unknown00 - view->unknown400.x;
    f32 y = pos->unknown04 - view->unknown400.y;
    f32 z = pos->unknown08 - view->unknown400.z;
    f32 distanceSq = x * x + y * y + z * z;
    if (farClipSq >= distanceSq && view->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(pos), object.unknown08)) {
      if (nearSq > distanceSq) {
        bool isReset = view->unknown9b0;
        DrResMdoPntAlphaMan *alphaMan = m_drMdoCtlMpfWork->unknown28;
        if (middleSq < distanceSq) {
          DrMdoCtlMpfWork *work;
          if (isReset) {
            alphaMan->setAlphaReset(pos, true);
            work = m_drMdoCtlMpfWork;
          } else {
            f32 alpha = alphaMan->getAlphaObj(pos, true);
            work = m_drMdoCtlMpfWork;
            if (!(alpha >= 1.0f)) {
              work->stockObj(index, pos, alpha);
              continue;
            }
          }
          work->stockObj(index, pos);
        } else if (isReset) {
          alphaMan->setAlphaReset(pos, false);
        } else {
          f32 alpha = alphaMan->getAlphaObj(pos, false);
          if (innerSq >= distanceSq || alpha == 0.0f) {
            continue;
          }
          m_drMdoCtlMpfWork->stockObj(index, pos, alpha);
        }
      } else if (fadeSq < distanceSq) {
        f32 fade = (sqrtf(distanceSq) - fadeStart) / fadeRange;
        m_drMdoCtlMpfWork->stockObj(index, pos, 1.0f - fade);
      } else {
        m_drMdoCtlMpfWork->stockObj(index, pos);
      }
    }
  }
}

// The child count is read once: the recursive call could change the node.
void DrMdoCtlMpfInst::calcMpfObjTree(const MdsMpfObjTreeData *tree, DrCalcViewWork *view, f32 range) {
  f32 radius = tree->unknown0c + range;
  f32 x = tree->unknown00[0] - view->unknown400.x;
  f32 y = tree->unknown00[1] - view->unknown400.y;
  f32 z = tree->unknown00[2] - view->unknown400.z;
  if (radius * radius >= x * x + y * y + z * z) {
    if (tree->unknown18) {
      calcMpfObjMdlList(tree->unknown1c, reinterpret_cast<const u32 *>(m_drResMdoSeamWrkPosMpf->unknown10 + tree->unknown10), tree->unknown18, view);
    } else {
      const u16 *child = reinterpret_cast<const u16 *>(m_drResMdoSeamWrkPosMpf->unknown10 + tree->unknown14);
      int count = tree->unknown1a;
      for (int i = 0; i < count; i++, child++) {
        const MdsMpfObjTreeData *node = m_drResMdoSeamWrkPosMpf->m_mdsMpfObjTreeData + *child;
        if (view->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(node->unknown00), node->unknown0c)) {
          calcMpfObjTree(node, view, range);
        }
      }
    }
  }
}

// Same as calcMpfObjMdlList, the list holding the position indices themselves.
void DrMdoCtlMpfInst::calcSeamMpfObjMdlList(int index, const u32 *list, int count, DrCalcViewWork *view) {
  const MdsMpfObjData &object = m_mdsMpfObjData[index];
  f32 range = object.unknown08;
  f32 farClip = object.unknown0c;
  f32 fadeRange = farClip * 0.05f;
  f32 fadeStart = farClip - fadeRange;
  f32 nearRange = range * 3.3f;
  f32 middleRange = range * 2.5f;
  f32 innerRange = range * 1.7f;
  f32 farClipSq = farClip * farClip;
  f32 nearSq = nearRange * nearRange;
  f32 fadeSq = fadeStart * fadeStart;
  f32 middleSq = middleRange * middleRange;
  f32 innerSq = innerRange * innerRange;
  for (int i = 0; i < count; i++, list++) {
    const MdsMpfPosData *pos = reinterpret_cast<const MdsMpfPosData *>(m_drResMdoSeamWrkPosMpf->unknown00) + *list;
    f32 x = pos->unknown00 - view->unknown400.x;
    f32 y = pos->unknown04 - view->unknown400.y;
    f32 z = pos->unknown08 - view->unknown400.z;
    f32 distanceSq = x * x + y * y + z * z;
    if (farClipSq >= distanceSq && view->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(pos), object.unknown08)) {
      if (nearSq > distanceSq) {
        bool isReset = view->unknown9b0;
        DrResMdoPntAlphaMan *alphaMan = m_drMdoCtlMpfWork->unknown28;
        if (middleSq < distanceSq) {
          DrMdoCtlMpfWork *work;
          if (isReset) {
            alphaMan->setAlphaReset(pos, true);
            work = m_drMdoCtlMpfWork;
          } else {
            f32 alpha = alphaMan->getAlphaObj(pos, true);
            work = m_drMdoCtlMpfWork;
            if (!(alpha >= 1.0f)) {
              work->stockObj(index, pos, alpha);
              continue;
            }
          }
          work->stockObj(index, pos);
        } else if (isReset) {
          alphaMan->setAlphaReset(pos, false);
        } else {
          f32 alpha = alphaMan->getAlphaObj(pos, false);
          if (innerSq >= distanceSq || alpha == 0.0f) {
            continue;
          }
          m_drMdoCtlMpfWork->stockObj(index, pos, alpha);
        }
      } else if (fadeSq < distanceSq) {
        f32 fade = (sqrtf(distanceSq) - fadeStart) / fadeRange;
        m_drMdoCtlMpfWork->stockObj(index, pos, 1.0f - fade);
      } else {
        m_drMdoCtlMpfWork->stockObj(index, pos);
      }
    }
  }
}

// Same as calcMpfObjTree with the seam callees.
void DrMdoCtlMpfInst::calcSeamMpfObjTree(const MdsMpfObjTreeData *tree, DrCalcViewWork *view, f32 range) {
  f32 radius = tree->unknown0c + range;
  f32 x = tree->unknown00[0] - view->unknown400.x;
  f32 y = tree->unknown00[1] - view->unknown400.y;
  f32 z = tree->unknown00[2] - view->unknown400.z;
  if (radius * radius >= x * x + y * y + z * z) {
    if (tree->unknown18) {
      calcSeamMpfObjMdlList(tree->unknown1c, reinterpret_cast<const u32 *>(m_drResMdoSeamWrkPosMpf->unknown10 + tree->unknown10), tree->unknown18, view);
    } else {
      const u16 *child = reinterpret_cast<const u16 *>(m_drResMdoSeamWrkPosMpf->unknown10 + tree->unknown14);
      int count = tree->unknown1a;
      for (int i = 0; i < count; i++, child++) {
        const MdsMpfObjTreeData *node = m_drResMdoSeamWrkPosMpf->m_mdsMpfObjTreeData + *child;
        if (view->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(node->unknown00), node->unknown0c)) {
          calcSeamMpfObjTree(node, view, range);
        }
      }
    }
  }
}

void DrMdoCtlMpfInst::calcInstMpf(DrCalcViewWork *view, DrMdoCtlMpfWork *work, DrResMdoSeamWrkPosMpf *pos) {
  if (pos->unknown18 != 0) {
    m_drMdoCtlMpfWork = work;
    m_drResMdoSeamWrkPosMpf = pos;
    for (int i = 0; i < pos->unknown18; i++) {
      // The game loads m_mdsMpfObjData before the load of the node's object index (0x71007fa020: ldr x9, [x21], then ldrh w8, [x1, #28]); the local places
      // that load.
      const MdsMpfObjData *objects = m_mdsMpfObjData;
      const MdsMpfObjTreeData *tree = &m_drResMdoSeamWrkPosMpf->m_mdsMpfObjTreeData[i];
      calcMpfObjTree(tree, view, objects[tree->unknown1c].unknown0c);
    }
  }
}

void DrMdoCtlMpfInst::calcSeamInstMpf(DrCalcViewWork *view, DrMdoCtlMpfWork *work, DrResMdoSeamWrkPosMpf *pos) {
  if (pos->unknown18 != 0) {
    m_drMdoCtlMpfWork = work;
    m_drResMdoSeamWrkPosMpf = pos;
    for (int i = 0; i < pos->unknown18; i++) {
      // Same load order as calcInstMpf, which this function repeats with the seam callee (the same instruction, 0x5c bytes into the function).
      const MdsMpfObjData *objects = m_mdsMpfObjData;
      const MdsMpfObjTreeData *tree = &m_drResMdoSeamWrkPosMpf->m_mdsMpfObjTreeData[i];
      calcSeamMpfObjTree(tree, view, objects[tree->unknown1c].unknown0c);
    }
  }
}

} // namespace ml
