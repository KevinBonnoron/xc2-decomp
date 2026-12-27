#include "dr/dr_mdo_nom_clone.h"

#include "dr/dr_man.h"
#include "dr/dr_mdo_ctl_nom.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_res_etc_params.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_mesh_obj.h"
#include "dr/dr_res_mdo_morp_obj.h"
#include "mm_math/mm_mat44.h"
#include "types.h"

namespace ml {

DrMdoNomClone::DrMdoNomClone() {}

DrMdoNomClone::~DrMdoNomClone() {}

// Inferred role: stores the current parameter of a morph; original name unknown.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. User: DrMdoNomClone::cloneMdlObj (0x710080fadc). Forms tried without it: plain assignments, element 0 before the loop or not, a getter of the source
// (by value or reference) and an element accessor, all with the loads of the two arrays in another order; the weight by value differs too.
static inline void setMorphWeight(DrResMdoMorpObj *morp, u32 index, const f32 &value) { morp->unknown08[index].unknown00 = value; }

// Inferred role: element of the etc params; original name unknown.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. User: DrMdoNomClone::cloneMdlObj (0x710080fadc). Form tried without it: m_drResEtcParams[i] on both objects (4 rows differ).
static inline DrResEtcParams *getEtcParams(DrResEtcPamObj *obj, u32 index) { return &obj->m_drResEtcParams[index]; }

bool DrMdoNomClone::cloneMdlObj(DrMdoCtlNom *clone, const DrMdoCtlNom *source) {
  if (source->m_nodeMax != clone->m_nodeMax) {
    return false;
  }
  MdoWrkMatRes *sourceRes = source->unknown30;
  MdoWrkMatRes *cloneRes = clone->unknown30;
  if (sourceRes->unknown20->unknown60 != cloneRes->unknown20->unknown60) {
    return false;
  }
  if (sourceRes->unknown30 != cloneRes->unknown30) {
    return false;
  }
  if (sourceRes->unknown34 != cloneRes->unknown34) {
    return false;
  }
  if (sourceRes->unknown20->unknown68 != cloneRes->unknown20->unknown68) {
    return false;
  }
  if (source->m_drResEtcPamObj != nullptr && clone->m_drResEtcPamObj != nullptr && source->m_drResEtcPamObj->unknown18 != clone->m_drResEtcPamObj->unknown18) {
    return false;
  }
  if (source->m_drResMdoMorpObj != nullptr && clone->m_drResMdoMorpObj != nullptr && source->m_drResMdoMorpObj->unknown10 != clone->m_drResMdoMorpObj->unknown10) {
    return false;
  }
  for (s32 i = 0; i < source->unknown30->unknown30; i++) {
    clone->unknown30->m_materialRes[i] = source->unknown30->m_materialRes[i];
  }
  if (clone->m_drResMdoMeshObj != nullptr) {
    *clone->m_drResMdoMeshObj = *source->m_drResMdoMeshObj;
  }
  clone->unknownd0[0] = source->unknownd0[0];
  clone->unknownd0[1] = source->unknownd0[1];
  clone->unknowne0 = source->unknowne0;
  clone->m_bloom = source->m_bloom;
  clone->m_frameSpd = source->m_frameSpd;
  clone->unknownfc = source->unknownfc;
  clone->unknown100 = source->unknown100;
  clone->m_matrix = source->m_matrix;
  if (clone->m_nodeMax != 0) {
    const mm::Mat44 *matrices = source->unknown60[DrMan::s_nDblMemIdx];
    for (s32 i = 0; i < source->m_nodeMax; i++) {
      for (s32 j = 0; j < 2; j++) {
        clone->unknown60[j][i] = matrices[i];
      }
    }
  }
  if (clone->m_drResMdoMorpObj != nullptr) {
    for (u32 i = 0; i < source->m_drResMdoMorpObj->unknown10; i++) {
      setMorphWeight(clone->m_drResMdoMorpObj, i, source->m_drResMdoMorpObj->unknown08[i].unknown00);
    }
  }
  DrResEtcPamObj *clonePam = clone->m_drResEtcPamObj;
  if (clonePam != nullptr) {
    for (s32 i = 0; i < static_cast<s32>(clonePam->unknown18); i++) {
      getEtcParams(clonePam, i)->setInitParams(getEtcParams(source->m_drResEtcPamObj, i)->getParams());
    }
  }
  return true;
}

} // namespace ml
