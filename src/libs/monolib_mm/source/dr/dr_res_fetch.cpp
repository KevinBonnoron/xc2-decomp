#include "dr/dr_res_fetch.h"

namespace ml {

// Inferred role: sets one vertex attribute; original name unknown.
static void unknown001(grlib::CGLibVtxAttr &attribute, unknown073 format, u32 location, u32 offset, u32 bufferIndex) {
  attribute.unknown00 = format;
  attribute.unknown04 = location;
  attribute.unknown08 = offset;
  attribute.unknown0c = bufferIndex;
}

DrResFetch::DrResFetch() {}

DrResFetch::~DrResFetch() { release(); }

void DrResFetch::clearWork() { release(); }

void DrResFetch::setMdlVertexParam(int num, const MdsMatVertexInfo *infos) {
  grlib::CGLibVtxAttr attributes[52];
  for (int i = 0; i < num; i++, infos++) {
    s_callSetVert[infos->type](infos->offset, i, attributes[i]);
  }

  createFetchObj(attributes, num);
}
void DrResFetch::setDefVertexParam(int type) { (this->*s_callDefVertex[type])(); }

void DrResFetch::setLgtVertexParam() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupTexture2D() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupPositionOnly() {
  grlib::CGLibVtxAttr attributes[1];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  createFetchObj(attributes, 1);
}

void DrResFetch::setupSkinWeightCalc() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_39, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupWeightVtx() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_42, 0, 0, 0);
  unknown001(attributes[1], unknown073_39, 1, 8, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupZBuffObj() {
  grlib::CGLibVtxAttr attributes[1];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  createFetchObj(attributes, 1);
}

void DrResFetch::setupZBuffObjTex() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupZBuffObjAL() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_10, 1, 0, 1);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupZBuffObjTexAL() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_10, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupZBuffMot() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupZBuffMotTex() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_22, 2, 16, 0);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupZBuffMotAL() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_10, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupZBuffMotTexAL() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_22, 2, 16, 0);
  unknown001(attributes[3], unknown073_10, 3, 0, 1);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupZBuffInst() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 16, 1);
  unknown001(attributes[3], unknown073_46, 3, 32, 1);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupZBuffInstTex() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupZBuffFw() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_37, 2, 20, 0);
  unknown001(attributes[3], unknown073_38, 3, 24, 0);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupZBuffFwAL() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_37, 2, 20, 0);
  unknown001(attributes[3], unknown073_38, 3, 24, 0);
  unknown001(attributes[4], unknown073_10, 4, 0, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupShadowObj() {
  grlib::CGLibVtxAttr attributes[1];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  createFetchObj(attributes, 1);
}

void DrResFetch::setupShadowObjTex() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupShadowMot() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupShadowMotTex() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_22, 2, 16, 0);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupShadowMotInst() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupShadowMotInstTex() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_22, 2, 16, 0);
  unknown001(attributes[3], unknown073_46, 3, 0, 1);
  unknown001(attributes[4], unknown073_46, 4, 16, 1);
  unknown001(attributes[5], unknown073_46, 5, 32, 1);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupShadowFw() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_37, 2, 20, 0);
  unknown001(attributes[3], unknown073_38, 3, 24, 0);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMpf_Stm_Bill() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 0, 1);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMpf_Stm_Bill_Wind() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_22, 2, 0, 1);
  unknown001(attributes[3], unknown073_11, 3, 8, 1);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMpf_Stm_Mdl_Wind() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_34, 1, 36, 0);
  unknown001(attributes[2], unknown073_11, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMpf_Stm_Mdl_Wind_NoNom() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_34, 1, 24, 0);
  unknown001(attributes[2], unknown073_11, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_34, 1, 44, 0);
  unknown001(attributes[2], unknown073_11, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind_VNom() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_43, 2, 32, 0);
  unknown001(attributes[3], unknown073_34, 3, 44, 0);
  unknown001(attributes[4], unknown073_11, 4, 0, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Bill() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 1);
  unknown001(attributes[1], unknown073_34, 1, 0, 2);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMpf_Pre_Bill_Nuki() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_34, 2, 0, 2);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMpf_Pre_Bill_Nuki_Layer() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_34, 2, 0, 2);
  unknown001(attributes[3], unknown073_17, 3, 16, 2);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMpf_Pre_Mdl() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 1);
  unknown001(attributes[1], unknown073_46, 1, 0, 2);
  unknown001(attributes[2], unknown073_46, 2, 16, 2);
  unknown001(attributes[3], unknown073_46, 3, 32, 2);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMpf_Pre_Mdl_Nuki() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 0, 2);
  unknown001(attributes[3], unknown073_46, 3, 16, 2);
  unknown001(attributes[4], unknown073_46, 4, 32, 2);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Mdl_Nuki_Layer() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 0, 2);
  unknown001(attributes[3], unknown073_46, 3, 16, 2);
  unknown001(attributes[4], unknown073_46, 4, 32, 2);
  unknown001(attributes[5], unknown073_17, 5, 52, 2);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupMpf_Pre_Mdl_Layer() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 1);
  unknown001(attributes[1], unknown073_46, 1, 0, 2);
  unknown001(attributes[2], unknown073_46, 2, 16, 2);
  unknown001(attributes[3], unknown073_46, 3, 32, 2);
  unknown001(attributes[4], unknown073_17, 4, 52, 2);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Mdl_Def() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 16, 1);
  unknown001(attributes[3], unknown073_46, 3, 32, 1);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMpf_Pre_Mdl_Def_Nuki() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Mdl_Def_Nuki_Layer() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  unknown001(attributes[5], unknown073_17, 5, 52, 1);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Bill() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 1);
  unknown001(attributes[1], unknown073_34, 1, 0, 2);
  unknown001(attributes[2], unknown073_37, 2, 12, 2);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_34, 2, 0, 2);
  unknown001(attributes[3], unknown073_37, 3, 12, 2);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki_Layer() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_34, 2, 0, 2);
  unknown001(attributes[3], unknown073_17, 3, 16, 2);
  unknown001(attributes[4], unknown073_37, 4, 12, 2);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 1);
  unknown001(attributes[1], unknown073_46, 1, 0, 2);
  unknown001(attributes[2], unknown073_46, 2, 16, 2);
  unknown001(attributes[3], unknown073_46, 3, 32, 2);
  unknown001(attributes[4], unknown073_37, 4, 48, 2);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 0, 2);
  unknown001(attributes[3], unknown073_46, 3, 16, 2);
  unknown001(attributes[4], unknown073_46, 4, 32, 2);
  unknown001(attributes[5], unknown073_37, 5, 48, 2);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki_Layer() {
  grlib::CGLibVtxAttr attributes[7];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 0, 2);
  unknown001(attributes[3], unknown073_46, 3, 16, 2);
  unknown001(attributes[4], unknown073_46, 4, 32, 2);
  unknown001(attributes[5], unknown073_17, 5, 52, 2);
  unknown001(attributes[6], unknown073_37, 6, 48, 2);
  createFetchObj(attributes, 7);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Layer() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_34, 0, 0, 1);
  unknown001(attributes[1], unknown073_46, 1, 0, 2);
  unknown001(attributes[2], unknown073_46, 2, 16, 2);
  unknown001(attributes[3], unknown073_46, 3, 32, 2);
  unknown001(attributes[4], unknown073_17, 4, 52, 2);
  unknown001(attributes[5], unknown073_37, 5, 48, 2);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Def() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 16, 1);
  unknown001(attributes[3], unknown073_46, 3, 32, 1);
  unknown001(attributes[4], unknown073_37, 4, 48, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  unknown001(attributes[5], unknown073_37, 5, 48, 1);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki_Layer() {
  grlib::CGLibVtxAttr attributes[7];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  unknown001(attributes[5], unknown073_17, 5, 52, 1);
  unknown001(attributes[6], unknown073_37, 6, 48, 1);
  createFetchObj(attributes, 7);
}

void DrResFetch::setupMpf_Drw_Bill() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_34, 2, 12, 1);
  unknown001(attributes[3], unknown073_34, 3, 0, 2);
  unknown001(attributes[4], unknown073_37, 4, 12, 2);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupMpf_Drw_Bill_Layer() {
  grlib::CGLibVtxAttr attributes[7];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 0, 1);
  unknown001(attributes[2], unknown073_34, 2, 12, 1);
  unknown001(attributes[3], unknown073_34, 3, 0, 2);
  unknown001(attributes[4], unknown073_37, 4, 12, 2);
  unknown001(attributes[5], unknown073_17, 5, 16, 2);
  unknown001(attributes[6], unknown073_38, 6, 20, 2);
  createFetchObj(attributes, 7);
}

void DrResFetch::setupMpf_Drw_Mdl() {
  grlib::CGLibVtxAttr attributes[9];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_37, 2, 32, 0);
  unknown001(attributes[3], unknown073_34, 3, 0, 1);
  unknown001(attributes[4], unknown073_34, 4, 12, 1);
  unknown001(attributes[5], unknown073_46, 5, 0, 2);
  unknown001(attributes[6], unknown073_46, 6, 16, 2);
  unknown001(attributes[7], unknown073_46, 7, 32, 2);
  unknown001(attributes[8], unknown073_37, 8, 48, 2);
  createFetchObj(attributes, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_Layer() {
  grlib::CGLibVtxAttr attributes[10];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_37, 2, 32, 0);
  unknown001(attributes[3], unknown073_34, 3, 0, 1);
  unknown001(attributes[4], unknown073_34, 4, 12, 1);
  unknown001(attributes[5], unknown073_46, 5, 0, 2);
  unknown001(attributes[6], unknown073_46, 6, 16, 2);
  unknown001(attributes[7], unknown073_46, 7, 32, 2);
  unknown001(attributes[8], unknown073_37, 8, 48, 2);
  unknown001(attributes[9], unknown073_17, 9, 52, 2);
  createFetchObj(attributes, 10);
}

void DrResFetch::setupMpf_Drw_Mdl_NoNom() {
  grlib::CGLibVtxAttr attributes[8];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_37, 1, 20, 0);
  unknown001(attributes[2], unknown073_34, 2, 0, 1);
  unknown001(attributes[3], unknown073_34, 3, 12, 1);
  unknown001(attributes[4], unknown073_46, 4, 0, 2);
  unknown001(attributes[5], unknown073_46, 5, 16, 2);
  unknown001(attributes[6], unknown073_46, 6, 32, 2);
  unknown001(attributes[7], unknown073_37, 7, 48, 2);
  createFetchObj(attributes, 8);
}

void DrResFetch::setupMpf_Drw_Mdl_NoNom_Layer() {
  grlib::CGLibVtxAttr attributes[9];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_37, 1, 20, 0);
  unknown001(attributes[2], unknown073_34, 2, 0, 1);
  unknown001(attributes[3], unknown073_34, 3, 12, 1);
  unknown001(attributes[4], unknown073_46, 4, 0, 2);
  unknown001(attributes[5], unknown073_46, 5, 16, 2);
  unknown001(attributes[6], unknown073_46, 6, 32, 2);
  unknown001(attributes[7], unknown073_37, 7, 48, 2);
  unknown001(attributes[8], unknown073_17, 8, 52, 2);
  createFetchObj(attributes, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_Def() {
  grlib::CGLibVtxAttr attributes[8];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_34, 2, 20, 0);
  unknown001(attributes[3], unknown073_37, 3, 32, 0);
  unknown001(attributes[4], unknown073_46, 4, 0, 1);
  unknown001(attributes[5], unknown073_46, 5, 16, 1);
  unknown001(attributes[6], unknown073_46, 6, 32, 1);
  unknown001(attributes[7], unknown073_37, 7, 48, 1);
  createFetchObj(attributes, 8);
}

void DrResFetch::setupMpf_Drw_Mdl_Def_Layer() {
  grlib::CGLibVtxAttr attributes[9];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_34, 2, 20, 0);
  unknown001(attributes[3], unknown073_37, 3, 32, 0);
  unknown001(attributes[4], unknown073_46, 4, 0, 1);
  unknown001(attributes[5], unknown073_46, 5, 16, 1);
  unknown001(attributes[6], unknown073_46, 6, 32, 1);
  unknown001(attributes[7], unknown073_37, 7, 48, 1);
  unknown001(attributes[8], unknown073_17, 8, 52, 1);
  createFetchObj(attributes, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_Def_NoNom() {
  grlib::CGLibVtxAttr attributes[7];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_37, 2, 20, 0);
  unknown001(attributes[3], unknown073_46, 3, 0, 1);
  unknown001(attributes[4], unknown073_46, 4, 16, 1);
  unknown001(attributes[5], unknown073_46, 5, 32, 1);
  unknown001(attributes[6], unknown073_37, 6, 48, 1);
  createFetchObj(attributes, 7);
}

void DrResFetch::setupMpf_Drw_Mdl_Def_NoNom_Layer() {
  grlib::CGLibVtxAttr attributes[8];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_37, 2, 20, 0);
  unknown001(attributes[3], unknown073_46, 3, 0, 1);
  unknown001(attributes[4], unknown073_46, 4, 16, 1);
  unknown001(attributes[5], unknown073_46, 5, 32, 1);
  unknown001(attributes[6], unknown073_37, 6, 48, 1);
  unknown001(attributes[7], unknown073_17, 7, 52, 1);
  createFetchObj(attributes, 8);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap() {
  grlib::CGLibVtxAttr attributes[9];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_34, 2, 20, 0);
  unknown001(attributes[3], unknown073_43, 3, 32, 0);
  unknown001(attributes[4], unknown073_37, 4, 40, 0);
  unknown001(attributes[5], unknown073_46, 5, 0, 1);
  unknown001(attributes[6], unknown073_46, 6, 16, 1);
  unknown001(attributes[7], unknown073_46, 7, 32, 1);
  unknown001(attributes[8], unknown073_37, 8, 48, 1);
  createFetchObj(attributes, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind() {
  grlib::CGLibVtxAttr attributes[10];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_43, 2, 32, 0);
  unknown001(attributes[3], unknown073_37, 3, 40, 0);
  unknown001(attributes[4], unknown073_34, 4, 0, 1);
  unknown001(attributes[5], unknown073_34, 5, 12, 1);
  unknown001(attributes[6], unknown073_46, 6, 0, 2);
  unknown001(attributes[7], unknown073_46, 7, 16, 2);
  unknown001(attributes[8], unknown073_46, 8, 32, 2);
  unknown001(attributes[9], unknown073_37, 9, 48, 2);
  createFetchObj(attributes, 10);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_Layer() {
  grlib::CGLibVtxAttr attributes[11];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_43, 2, 32, 0);
  unknown001(attributes[3], unknown073_37, 3, 40, 0);
  unknown001(attributes[4], unknown073_34, 4, 0, 1);
  unknown001(attributes[5], unknown073_34, 5, 12, 1);
  unknown001(attributes[6], unknown073_46, 6, 0, 2);
  unknown001(attributes[7], unknown073_46, 7, 16, 2);
  unknown001(attributes[8], unknown073_46, 8, 32, 2);
  unknown001(attributes[9], unknown073_37, 9, 48, 2);
  unknown001(attributes[10], unknown073_17, 10, 52, 2);
  createFetchObj(attributes, 11);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_VNom() {
  grlib::CGLibVtxAttr attributes[10];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 24, 1);
  unknown001(attributes[2], unknown073_46, 2, 36, 1);
  unknown001(attributes[3], unknown073_37, 3, 40, 0);
  unknown001(attributes[4], unknown073_34, 4, 0, 1);
  unknown001(attributes[5], unknown073_34, 5, 12, 1);
  unknown001(attributes[6], unknown073_46, 6, 0, 2);
  unknown001(attributes[7], unknown073_46, 7, 16, 2);
  unknown001(attributes[8], unknown073_46, 8, 32, 2);
  unknown001(attributes[9], unknown073_37, 9, 48, 2);
  createFetchObj(attributes, 10);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Layer() {
  grlib::CGLibVtxAttr attributes[10];
  unknown001(attributes[0], unknown073_22, 0, 12, 0);
  unknown001(attributes[1], unknown073_34, 1, 20, 0);
  unknown001(attributes[2], unknown073_43, 2, 32, 0);
  unknown001(attributes[3], unknown073_37, 3, 40, 0);
  unknown001(attributes[4], unknown073_34, 4, 0, 0);
  unknown001(attributes[5], unknown073_46, 5, 0, 1);
  unknown001(attributes[6], unknown073_46, 6, 16, 1);
  unknown001(attributes[7], unknown073_46, 7, 32, 1);
  unknown001(attributes[8], unknown073_37, 8, 48, 1);
  unknown001(attributes[9], unknown073_17, 9, 52, 1);
  createFetchObj(attributes, 10);
}

void DrResFetch::setupMpf_Cull_Fade_Mdl() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_46, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 16, 0);
  unknown001(attributes[2], unknown073_46, 2, 32, 0);
  unknown001(attributes[3], unknown073_47, 3, 48, 0);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupZBuffInstDith() {
  grlib::CGLibVtxAttr attributes[5];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 0, 1);
  unknown001(attributes[2], unknown073_46, 2, 16, 1);
  unknown001(attributes[3], unknown073_46, 3, 32, 1);
  unknown001(attributes[4], unknown073_10, 4, 48, 1);
  createFetchObj(attributes, 5);
}

void DrResFetch::setupZBuffInstDithTex() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_22, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  unknown001(attributes[5], unknown073_10, 5, 48, 1);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupZBuffInstBillDith() {
  grlib::CGLibVtxAttr attributes[6];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 0, 1);
  unknown001(attributes[3], unknown073_46, 3, 16, 1);
  unknown001(attributes[4], unknown073_46, 4, 32, 1);
  unknown001(attributes[5], unknown073_10, 5, 48, 1);
  createFetchObj(attributes, 6);
}

void DrResFetch::setupZBuffInstBillDithTex() {
  grlib::CGLibVtxAttr attributes[7];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_20, 1, 12, 0);
  unknown001(attributes[2], unknown073_22, 2, 16, 0);
  unknown001(attributes[3], unknown073_46, 3, 0, 1);
  unknown001(attributes[4], unknown073_46, 4, 16, 1);
  unknown001(attributes[5], unknown073_46, 5, 32, 1);
  unknown001(attributes[6], unknown073_10, 6, 52, 1);
  createFetchObj(attributes, 7);
}

void DrResFetch::setupDebugPosColor() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_37, 1, 12, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupXYZW() {
  grlib::CGLibVtxAttr attributes[1];
  unknown001(attributes[0], unknown073_46, 0, 0, 0);
  createFetchObj(attributes, 1);
}

void DrResFetch::setupOutLineObj() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_38, 1, 0, 1);
  unknown001(attributes[2], unknown073_37, 2, 4, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupGlassBrObj() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_45, 0, 0, 0);
  unknown001(attributes[1], unknown073_38, 1, 8, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMofSetObj() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_46, 0, 0, 0);
  unknown001(attributes[1], unknown073_47, 1, 16, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMeshVtxObj() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_45, 0, 0, 0);
  unknown001(attributes[1], unknown073_38, 1, 8, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMeshVtxAdd() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_37, 1, 12, 0);
  unknown001(attributes[2], unknown073_46, 2, 16, 0);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupOutMeshVtx() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_22, 0, 0, 0);
  unknown001(attributes[1], unknown073_37, 1, 8, 0);
  unknown001(attributes[2], unknown073_34, 2, 0, 1);
  unknown001(attributes[3], unknown073_37, 3, 12, 1);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMofZBuffObj() {
  grlib::CGLibVtxAttr attributes[1];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  createFetchObj(attributes, 1);
}

void DrResFetch::setupMofZBuffObjTex() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_22, 1, 0, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMofZBuffObjAL() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_10, 1, 0, 1);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMofZBuffObjTexAL() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_22, 1, 0, 0);
  unknown001(attributes[2], unknown073_10, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMofZBuffMot() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_20, 1, 0, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMofZBuffMotTex() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_20, 1, 0, 0);
  unknown001(attributes[2], unknown073_22, 2, 4, 0);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMofZBuffMotAL() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_20, 1, 0, 0);
  unknown001(attributes[2], unknown073_10, 2, 0, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupMofZBuffMotTexAL() {
  grlib::CGLibVtxAttr attributes[4];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_20, 1, 0, 0);
  unknown001(attributes[2], unknown073_22, 2, 4, 0);
  unknown001(attributes[3], unknown073_10, 3, 0, 1);
  createFetchObj(attributes, 4);
}

void DrResFetch::setupMofShadowObj() {
  grlib::CGLibVtxAttr attributes[1];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  createFetchObj(attributes, 1);
}

void DrResFetch::setupMofShadowObjTex() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_22, 1, 0, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMofShadowMot() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_20, 1, 0, 0);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupMofShadowMotTex() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_34, 0, 0, 2);
  unknown001(attributes[1], unknown073_20, 1, 0, 0);
  unknown001(attributes[2], unknown073_22, 2, 4, 0);
  createFetchObj(attributes, 3);
}

void DrResFetch::setupDepthCheck() {
  grlib::CGLibVtxAttr attributes[2];
  unknown001(attributes[0], unknown073_34, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 0, 1);
  createFetchObj(attributes, 2);
}

void DrResFetch::setupDebTexStm() {
  grlib::CGLibVtxAttr attributes[3];
  unknown001(attributes[0], unknown073_22, 0, 0, 0);
  unknown001(attributes[1], unknown073_46, 1, 0, 1);
  unknown001(attributes[2], unknown073_37, 2, 16, 1);
  createFetchObj(attributes, 3);
}

void DrResFetch::vert_set_VEC3(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_34, location, offset, 0); }

void DrResFetch::vert_set_BYTE(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_39, location, offset, 0); }

void DrResFetch::vert_set_USHORT2(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_20, location, offset, 0); }

void DrResFetch::vert_set_VEC2(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_22, location, offset, 0); }

void DrResFetch::vert_set_U32(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_37, location, offset, 0); }

void DrResFetch::vert_set_SHORT4(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_43, location, offset, 0); }

void DrResFetch::vert_set_GmPos4(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_34, location, offset, 1); }

void DrResFetch::vert_set_GmScl2(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_22, location, offset, 1); }

void DrResFetch::vert_set_GmCol4(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_37, location, offset, 1); }

void DrResFetch::vert_set_GmCal1(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_46, location, offset, 1); }

void DrResFetch::vert_set_GmCal2(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_46, location, offset, 1); }

void DrResFetch::vert_set_GmCal3(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_46, location, offset, 1); }

void DrResFetch::vert_set_GmInt(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_11, location, offset, 1); }

void DrResFetch::vert_set_S32(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_38, location, offset, 0); }

void DrResFetch::vert_set_GmFloat(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_10, location, offset, 1); }

void DrResFetch::vert_set_OutLineNom(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_38, location, offset, 1); }

void DrResFetch::vert_set_OutLineCol(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_37, location, offset, 1); }

void DrResFetch::vert_set_MofPos(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_34, location, offset, 2); }

void DrResFetch::vert_set_MofNom(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_37, location, offset, 2); }

void DrResFetch::vert_set_MofTan(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_46, location, offset, 2); }

void DrResFetch::vert_set_MofNewTan(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_37, location, offset, 2); }

void DrResFetch::vert_set_SHORT2(int offset, u32 location, grlib::CGLibVtxAttr &attribute) { unknown001(attribute, unknown073_19, location, offset, 0); }

void (*DrResFetch::s_callSetVert[52])(int, u32, grlib::CGLibVtxAttr &) = {
    vert_set_VEC3,      vert_set_VEC3,   vert_set_BYTE,   vert_set_USHORT2, vert_set_USHORT2,    vert_set_VEC2,       vert_set_VEC2,   vert_set_VEC2,   vert_set_VEC2,   vert_set_VEC2,
    vert_set_VEC2,      vert_set_VEC2,   vert_set_VEC2,   vert_set_VEC2,    vert_set_U32,        vert_set_VEC3,       vert_set_SHORT4, vert_set_U32,    vert_set_VEC3,   vert_set_SHORT4,
    vert_set_SHORT4,    vert_set_GmPos4, vert_set_GmScl2, vert_set_GmCol4,  vert_set_GmCal1,     vert_set_GmCal2,     vert_set_GmCal3, vert_set_GmInt,  vert_set_S32,    vert_set_S32,
    vert_set_GmFloat,   vert_set_BYTE,   vert_set_S32,    vert_set_S32,     vert_set_OutLineNom, vert_set_OutLineCol, vert_set_MofPos, vert_set_MofNom, vert_set_MofTan, vert_set_MofPos,
    vert_set_MofNewTan, vert_set_SHORT2, vert_set_SHORT2, vert_set_SHORT2,  vert_set_SHORT2,     vert_set_SHORT2,     vert_set_SHORT2, vert_set_SHORT2, vert_set_SHORT2, vert_set_SHORT2,
};

void (DrResFetch::*DrResFetch::s_callDefVertex[91])() = {
    &DrResFetch::setupTexture2D,
    &DrResFetch::setupPositionOnly,
    &DrResFetch::setupSkinWeightCalc,
    &DrResFetch::setupZBuffObj,
    &DrResFetch::setupZBuffObjTex,
    &DrResFetch::setupZBuffMot,
    &DrResFetch::setupZBuffMotTex,
    &DrResFetch::setupZBuffInst,
    &DrResFetch::setupZBuffInstTex,
    &DrResFetch::setupZBuffObjAL,
    &DrResFetch::setupZBuffObjTexAL,
    &DrResFetch::setupZBuffMotAL,
    &DrResFetch::setupZBuffMotTexAL,
    &DrResFetch::setupShadowObj,
    &DrResFetch::setupShadowObjTex,
    &DrResFetch::setupShadowMot,
    &DrResFetch::setupShadowMotTex,
    &DrResFetch::setupShadowMotInst,
    &DrResFetch::setupShadowMotInstTex,
    &DrResFetch::setupMpf_Stm_Bill,
    &DrResFetch::setupMpf_Stm_Bill_Wind,
    &DrResFetch::setupMpf_Stm_Mdl_Wind,
    &DrResFetch::setupMpf_Stm_Mdl_Wind_NoNom,
    &DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind,
    &DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind_VNom,
    &DrResFetch::setupMpf_Pre_Bill,
    &DrResFetch::setupMpf_Pre_Bill_Nuki,
    &DrResFetch::setupMpf_Pre_Bill_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Mdl,
    &DrResFetch::setupMpf_Pre_Mdl_Nuki,
    &DrResFetch::setupMpf_Pre_Mdl_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Mdl_Def,
    &DrResFetch::setupMpf_Pre_Mdl_Def_Nuki,
    &DrResFetch::setupMpf_Pre_Mdl_Def_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Bill,
    &DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki,
    &DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Def,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki_Layer,
    &DrResFetch::setupMpf_Drw_Bill,
    &DrResFetch::setupMpf_Drw_Bill_Layer,
    &DrResFetch::setupMpf_Drw_Mdl,
    &DrResFetch::setupMpf_Drw_Mdl_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_NoNom,
    &DrResFetch::setupMpf_Drw_Mdl_NoNom_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_Def,
    &DrResFetch::setupMpf_Drw_Mdl_Def_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_Def_NoNom,
    &DrResFetch::setupMpf_Drw_Mdl_Def_NoNom_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_VNom,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Layer,
    &DrResFetch::setupZBuffInstDith,
    &DrResFetch::setupZBuffInstDithTex,
    &DrResFetch::setupZBuffInstBillDith,
    &DrResFetch::setupZBuffInstBillDithTex,
    &DrResFetch::setupDebugPosColor,
    &DrResFetch::setupXYZW,
    &DrResFetch::setupOutLineObj,
    &DrResFetch::setupGlassBrObj,
    &DrResFetch::setupMofSetObj,
    &DrResFetch::setupMeshVtxObj,
    &DrResFetch::setupOutMeshVtx,
    &DrResFetch::setupMpf_Cull_Fade_Mdl,
    &DrResFetch::setupMpf_Pre_Mdl_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Layer,
    &DrResFetch::setupWeightVtx,
    &DrResFetch::setupShadowFw,
    &DrResFetch::setupDepthCheck,
    &DrResFetch::setupDebTexStm,
    &DrResFetch::setupZBuffFw,
    &DrResFetch::setupZBuffFwAL,
    &DrResFetch::setupMofZBuffObj,
    &DrResFetch::setupMofZBuffObjTex,
    &DrResFetch::setupMofZBuffMot,
    &DrResFetch::setupMofZBuffMotTex,
    &DrResFetch::setupMofZBuffObjAL,
    &DrResFetch::setupMofZBuffObjTexAL,
    &DrResFetch::setupMofZBuffMotAL,
    &DrResFetch::setupMofZBuffMotTexAL,
    &DrResFetch::setupMofShadowObj,
    &DrResFetch::setupMofShadowObjTex,
    &DrResFetch::setupMofShadowMot,
    &DrResFetch::setupMofShadowMotTex,
    &DrResFetch::setupMeshVtxAdd,
};
} // namespace ml
