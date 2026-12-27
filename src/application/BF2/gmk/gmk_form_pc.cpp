#include "gmk/gmk_form_pc.h"
#include "framework/debug/debug_draw.h"
#include "gmk/gmk_form_impl.h" // IWYU pragma: keep
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "gmk/gmk_set.h"

namespace gmk {

template bool TGmkList<GmkFormPc, GmkFormPc::BdatInfo, 0x43505246, 3, GmkFormPcGob>::initGmkBdatInfo(GmkFormPc::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkFormPcnpc, GmkFormPcnpc::BdatInfo, 0x504e5246, 2, GmkFormPcnpcGob>::initGmkBdatInfo(GmkFormPcnpc::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkFormPcEv, GmkFormPcEv::BdatInfo, 0x43505246, 3, GmkFormPcGob>::initGmkBdatInfo(GmkFormPcEv::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkFormPcnpcEv, GmkFormPcnpcEv::BdatInfo, 0x504e5246, 2, GmkFormPcnpcGob>::initGmkBdatInfo(GmkFormPcnpcEv::BdatInfo &, int &, const AGmkBase &);

template <GmkType TYPE> TGmkFormPcnpc<TYPE>::~TGmkFormPcnpc() { dispose(); }

template <GmkType TYPE> GmkType TGmkFormPcnpc<TYPE>::getGmkType() const { return GMK_TYPE; }

template <GmkType TYPE> bool TGmkFormPcnpc<TYPE>::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

template <GmkType TYPE> void TGmkFormPcnpc<TYPE>::create(const CreateInfo &info) { AGmkBase::create(info); }

template <GmkType TYPE> void TGmkFormPcnpc<TYPE>::dispose() { AGmkBase::dispose(); }

template <GmkType TYPE> void TGmkFormPcnpc<TYPE>::debugUpdateMmf() {}

template <GmkType TYPE, typename FORM_PCNPC> TGmkFormPc<TYPE, FORM_PCNPC>::~TGmkFormPc() { dispose(); }

template <GmkType TYPE, typename FORM_PCNPC> GmkType TGmkFormPc<TYPE, FORM_PCNPC>::getGmkType() const { return GMK_TYPE; }

template <GmkType TYPE, typename FORM_PCNPC> bool TGmkFormPc<TYPE, FORM_PCNPC>::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

template <GmkType TYPE, typename FORM_PCNPC> void TGmkFormPc<TYPE, FORM_PCNPC>::create(const CreateInfo &info) { AGmkBase::create(info); }

template <GmkType TYPE, typename FORM_PCNPC> void TGmkFormPc<TYPE, FORM_PCNPC>::dispose() { AGmkBase::dispose(); }

template <GmkType TYPE, typename FORM_PCNPC> void TGmkFormPc<TYPE, FORM_PCNPC>::debugUpdateMmf() {}

template <GmkType TYPE, typename FORM_PCNPC> const IGmkList *TGmkFormPc<TYPE, FORM_PCNPC>::getBindedFormPcnpcList() const {
  return m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[FORM_PCNPC::GMK_TYPE];
}

template <GmkType TYPE, typename FORM_PCNPC> void TGmkFormPc<TYPE, FORM_PCNPC>::debugDraw() const {
  // The game calls isValid() twice.
  isValid();
  if (!isValid()) {
    return;
  }
  const Data *data = getData();
  // The block lets the first arrow's end point and colour give their stack slots to the temporaries below, as in the game.
  {
    mm::Vec3 direction = unknown017(mm::Vec3::unitZ, data->unknown0c);
    mm::Vec3 end = direction + data->unknown001();
    mm::Col4 color;
    color.r = mm::Col3::yellow.r;
    color.g = mm::Col3::yellow.g;
    color.b = mm::Col3::yellow.b;
    color.a = 1.0f;
    fw::debug::drawArrow(data->unknown001(), end, color);
  }
  const IGmkList *list = getBindedFormPcnpcList();
  if (list != nullptr && list->getInstNum() != 0) {
    u32 num = getData()->unknown14 - getData()->unknown10;
    for (u32 i = 0; i < num; i++) {
      const IGmkList *memberList = getBindedFormPcnpcList();
      u32 index = getData()->unknown10 + i;
      memberList->getInstNum();
      const typename FORM_PCNPC::Data *member = static_cast<const FORM_PCNPC *>(memberList->getInst(index))->getData();
      mm::Mat44 rotation;
      rotation.setRotY(member->unknown0c);
      mm::Vec3 directionM = rotation.unknown023(mm::Vec3::unitZ);
      fw::debug::drawArrow(member->unknown001(), member->unknown001() + directionM, mm::Col4(mm::Col3::cyan.r, mm::Col3::cyan.g, mm::Col3::cyan.b, 1.0f));
      fw::debug::drawLine(data->unknown001(), member->unknown001(), mm::Col4(mm::Col3::white.r, mm::Col3::white.g, mm::Col3::white.b, 1.0f));
    }
  }
}

template class TGmkFormPcnpc<GMK_TYPE_FORM_PCNPC>;
template class TGmkFormPcnpc<GMK_TYPE_UNKNOWN_27>;
template class TGmkFormPc<GMK_TYPE_FORM_PC, TGmkFormPcnpc<GMK_TYPE_FORM_PCNPC>>;
template class TGmkFormPc<GMK_TYPE_UNKNOWN_26, TGmkFormPcnpc<GMK_TYPE_UNKNOWN_27>>;

template void GmkFormPcnpcList::createGmk(void *);
template void GmkFormPcnpcEvList::createGmk(void *);
template void GmkFormPcList::createGmk(void *);
template void GmkFormPcEvList::createGmk(void *);

} // namespace gmk

template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)24, gmk::TGmkFormPcnpc<(gmk::GmkType)25>>::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)24, gmk::TGmkFormPcnpc<(gmk::GmkType)25>>::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)24, gmk::TGmkFormPcnpc<(gmk::GmkType)25>>::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)24, gmk::TGmkFormPcnpc<(gmk::GmkType)25>>>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)24, gmk::TGmkFormPcnpc<(gmk::GmkType)25>>>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)24, gmk::TGmkFormPcnpc<(gmk::GmkType)25>>>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)26, gmk::TGmkFormPcnpc<(gmk::GmkType)27>>::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)26, gmk::TGmkFormPcnpc<(gmk::GmkType)27>>::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)26, gmk::TGmkFormPcnpc<(gmk::GmkType)27>>::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)26, gmk::TGmkFormPcnpc<(gmk::GmkType)27>>>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)26, gmk::TGmkFormPcnpc<(gmk::GmkType)27>>>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPc<(gmk::GmkType)26, gmk::TGmkFormPcnpc<(gmk::GmkType)27>>>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)25>::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)25>::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)25>::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)25>>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)25>>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)25>>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)27>::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)27>::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)27>::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)27>>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)27>>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::TGmkFormPcnpc<(gmk::GmkType)27>>::resize(size_t);
