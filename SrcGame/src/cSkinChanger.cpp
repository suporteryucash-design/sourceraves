#pragma warning( disable : 4244 )
#include "sinbaram/sinLinkHeader.h"
#include "cSkinChanger.h"

extern bool isMousePos(int x, int y, int w, int h);

cSKINCHANGER cSkinChanger;

map<DWORD, DWORD> vSkinCodes = {

 { sinSK2 | sin01, sinWA1 | sin13 },
 { sinSK2 | sin02, sinWA1 | sin12 },
 { sinSK2 | sin03, sinWA1 | sin31 },
 { sinSK2 | sin04, sinWA1 | sin34 },
 { sinSK2 | sin05, sinWA1 | sin32 },
 { sinSK2 | sin06, sinWA1 | sin33 },
 { sinSK2 | sin07, sinWA1 | sin10 },
 { sinSK2 | sin08, sinWA1 | sin05 },
 { sinSK2 | sin09, sinWA1 | sin15 },
 { sinSK2 | sin10, sinWA1 | sin09 },
 { sinSK2 | sin11, sinWA1 | sin18 },
 { sinSK2 | sin12, sinWA1 | sin28 },
 { sinSK2 | sin13, sinWA1 | sin35 },
 { sinSK2 | sin95, sinWA1 | sin17 },
 { sinSK2 | sin96, sinWA1 | sin19 },
 { sinSK2 | sin97, sinWA1 | sin20 },
 { sinSK2 | sin98, sinWA1 | sin21 },
 { sinSK5 | sin01, sinWA1 | sin01 },
 { sinSK5 | sin08, sinWA1 | sin16 },
 { sinSK1 | sin16, sinWA1 | sin14 },
 { sinSK1 | sin17, sinWA1 | sin06 },
 { sinSK5 | sin15, sinWA1 | sin11 },
 { sinSK5 | sin22, sinWA1 | sin02 },
 { sinSK5 | sin29, sinWA1 | sin29 },
 { sinSK5 | sin36, sinWA1 | sin19 }, //
 { sinSK5 | sin37, sinWA1 | sin21 },
 { sinSK5 | sin38, sinWA1 | sin22 },
 { sinSK5 | sin39, sinWA1 | sin23 },
 { sinSK5 | sin40, sinWA1 | sin24 },
 { sinSK1 | sin62, sinWA1 | sin25 },
 { sinSK5 | sin81, sinWA1 | sin03 },
 { sinSK6 | sin03, sinWA1 | sin37 },
 { sinSK6 | sin04, sinWA1 | sin38 },
 { sinSK6 | sin05, sinWA1 | sin39 },
 { sinSK6 | sin06, sinWA1 | sin40 },
 { sinSK6 | sin07, sinWA1 | sin41 },
 { sinSK6 | sin08, sinWA1 | sin42 },
 { sinSK6 | sin09, sinWA1 | sin43 },
 { sinSK6 | sin10, sinWA1 | sin44 },
 { sinSK6 | sin11, sinWA1 | sin45 },
 { sinSK6 | sin12, sinWA1 | sin46 },
 { sinSK6 | sin75, sinWA1 | sin47 },
 //machado termina aqui
 { sinSK1 | sin01, sinWC1 | sin09 },
 { sinSK1 | sin02, sinWC1 | sin14 },
 { sinSK1 | sin03, sinWC1 | sin33 },
 { sinSK1 | sin04, sinWC1 | sin30 },
 { sinSK1 | sin05, sinWC1 | sin26 },
 { sinSK1 | sin06, sinWC1 | sin25 },
 { sinSK1 | sin07, sinWC1 | sin27 },
 { sinSK1 | sin08, sinWC1 | sin29 },
 { sinSK1 | sin10, sinWC1 | sin11 },
 { sinSK1 | sin09, sinWC1 | sin05 },
 { sinSK1 | sin11, sinWC1 | sin02 },
 { sinSK1 | sin12, sinWC1 | sin03 },
 { sinSK1 | sin18, sinWC1 | sin03 },
 { sinSK1 | sin19, sinWC1 | sin04 },
 { sinSK1 | sin20, sinWC1 | sin08 },
 { sinSK1 | sin63, sinWC1 | sin19 },
 { sinSK1 | sin64, sinWC1 | sin21 },
 { sinSK1 | sin65, sinWC1 | sin22 },
 { sinSK1 | sin66, sinWC1 | sin23 },
 { sinSK1 | sin67, sinWC1 | sin24 },
 { sinSK6 | sin69, sinWC1 | sin01 },


 // GARRAS ACABA AQUI
 { sinSK2 | sin31, sinWM1 | sin10 },
 { sinSK2 | sin32, sinWM1 | sin12 },
 { sinSK2 | sin33, sinWM1 | sin09 },
 { sinSK5 | sin03, sinWM1 | sin04 },
 { sinSK5 | sin10, sinWM1 | sin05 },
 { sinSK5 | sin17, sinWM1 | sin01 },
 { sinSK5 | sin24, sinWM1 | sin02 },
 { sinSK5 | sin31, sinWM1 | sin16 },
 { sinSK5 | sin41, sinWM1 | sin19 },
 { sinSK5 | sin42, sinWM1 | sin21 },
 { sinSK5 | sin43, sinWM1 | sin23 },
 { sinSK5 | sin44, sinWM1 | sin24 },
 { sinSK5 | sin45, sinWM1 | sin25 },
 /*{ sinSK1 | sin68, sinWM1 | sin03 },*/
 { sinSK1 | sin69, sinWM1 | sin22 },
 { sinSK1 | sin70, sinWM1 | sin26 },
 { sinSK5 | sin69, sinWM1 | sin36 },
 { sinSK5 | sin74, sinWM1 | sin30 },
 { sinSK5 | sin95, sinWM1 | sin14 },
 { sinSK5 | sin96, sinWM1 | sin06 },
 { sinSK5 | sin97, sinWM1 | sin07 },
 { sinSK5 | sin98, sinWM1 | sin08 },
 { sinSK6 | sin01, sinWM1 | sin11 },
 { sinSK6 | sin02, sinWM1 | sin18 },

 // cajado termina aqui
 { sinSK2 | sin46, sinWP1 | sin11 },
 { sinSK2 | sin47, sinWP1 | sin15 },
 { sinSK2 | sin48, sinWP1 | sin31 },
 { sinSK2 | sin49, sinWP1 | sin32 },
 { sinSK2 | sin50, sinWP1 | sin33 },
 { sinSK2 | sin51, sinWP1 | sin34 },
 { sinSK2 | sin52, sinWP1 | sin06 },
 { sinSK2 | sin53, sinWP1 | sin07 },
 { sinSK2 | sin54, sinWP1 | sin08 },
 { sinSK2 | sin55, sinWP1 | sin14 },
 { sinSK2 | sin56, sinWP1 | sin05 },
 { sinSK2 | sin57, sinWP1 | sin12 },
 { sinSK2 | sin58, sinWP1 | sin26 },
 { sinSK2 | sin59, sinWP1 | sin29 },
 { sinSK2 | sin60, sinWP1 | sin10 },
 { sinSK2 | sin89, sinWP1 | sin24 },
 { sinSK2 | sin90, sinWP1 | sin25 },
 { sinSK2 | sin91, sinWP1 | sin20 },
 { sinSK2 | sin92, sinWP1 | sin21 },
 { sinSK2 | sin93, sinWP1 | sin22 },
 { sinSK2 | sin94, sinWP1 | sin23 },
 { sinSK5 | sin04, sinWP1 | sin04 },
 { sinSK5 | sin11, sinWP1 | sin09 },
 { sinSK5 | sin18, sinWP1 | sin16 },
 { sinSK5 | sin25, sinWP1 | sin13 },
 { sinSK5 | sin32, sinWP1 | sin17 },
 { sinSK5 | sin70, sinWP1 | sin35 },
 { sinSK5 | sin75, sinWP1 | sin36 },
 { sinSK6 | sin70, sinWP1 | sin37 },
 // foice acaba aqui
 { sinSK2 | sin61, sinWS1 | sin16 },
 { sinSK2 | sin62, sinWS1 | sin15 },
 { sinSK2 | sin63, sinWS1 | sin32 },
 { sinSK2 | sin64, sinWS1 | sin33 },
 { sinSK2 | sin65, sinWS1 | sin34 },
 { sinSK2 | sin66, sinWS1 | sin35 },
 { sinSK2 | sin67, sinWS1 | sin36 },
 { sinSK2 | sin68, sinWS1 | sin07 },
 { sinSK2 | sin69, sinWS1 | sin31 },
 { sinSK2 | sin70, sinWS1 | sin32 },
 { sinSK2 | sin71, sinWS1 | sin11 },
 { sinSK2 | sin72, sinWS1 | sin06 },
 { sinSK2 | sin73, sinWS1 | sin28 },
 { sinSK2 | sin74, sinWS1 | sin18 },
 { sinSK2 | sin75, sinWS1 | sin29 },
 { sinSK5 | sin05, sinWS1 | sin01 },
 { sinSK5 | sin12, sinWS1 | sin12 },
 { sinSK5 | sin19, sinWS1 | sin13 },
 { sinSK5 | sin26, sinWS1 | sin14 },
 { sinSK5 | sin33, sinWS1 | sin08 },
 { sinSK5 | sin46, sinWS1 | sin21 },
 { sinSK5 | sin47, sinWS1 | sin23 },
 { sinSK5 | sin48, sinWS1 | sin24 },
 { sinSK5 | sin49, sinWS1 | sin25 },
 { sinSK5 | sin50, sinWS1 | sin26 },
 { sinSK5 | sin76, sinWS1 | sin19 },
 { sinSK6 | sin13, sinWS1 | sin38 }, //
 { sinSK6 | sin14, sinWS1 | sin39 },
 { sinSK6 | sin15, sinWS1 | sin40 },
 { sinSK6 | sin16, sinWS1 | sin41 },
 { sinSK6 | sin17, sinWS1 | sin42 },
 { sinSK6 | sin18, sinWS1 | sin43 },
 { sinSK6 | sin19, sinWS1 | sin44 },
 { sinSK6 | sin20, sinWS1 | sin45 },
 { sinSK6 | sin21, sinWS1 | sin46 },
 { sinSK6 | sin22, sinWS1 | sin47 },
 { sinSK6 | sin23, sinWS1 | sin48 },
 { sinSK6 | sin24, sinWS1 | sin49 },
 { sinSK6 | sin25, sinWS1 | sin50 },
 { sinSK6 | sin71, sinWS1 | sin05 },
 // arco termina aqui
 { sinSK2 | sin76, sinWS2 | sin13 },
 { sinSK2 | sin77, sinWS2 | sin31 },
 { sinSK2 | sin78, sinWS2 | sin10 },
 { sinSK2 | sin79, sinWS2 | sin34 },
 { sinSK2 | sin80, sinWS2 | sin35 },
 { sinSK2 | sin81, sinWS2 | sin18 },
 { sinSK2 | sin82, sinWS2 | sin16 },
 { sinSK2 | sin83, sinWS2 | sin32 },
 { sinSK2 | sin84, sinWS2 | sin33 },
 { sinSK2 | sin85, sinWS2 | sin38 },
 { sinSK2 | sin86, sinWS2 | sin15 },
 { sinSK2 | sin88, sinWS2 | sin37 },
 { sinSK2 | sin87, sinWS2 | sin30 },
 { sinSK5 | sin06, sinWS2 | sin05 },
 { sinSK5 | sin13, sinWS2 | sin07 },
 { sinSK1 | sin13, sinWS2 | sin17 },
 { sinSK1 | sin14, sinWS2 | sin11 },
 { sinSK1 | sin15, sinWS2 | sin07 },
 { sinSK5 | sin20, sinWS2 | sin19 },
 { sinSK5 | sin27, sinWS2 | sin34 },
 { sinSK5 | sin34, sinWS2 | sin14 },
 { sinSK5 | sin51, sinWS2 | sin21 }, //
 { sinSK5 | sin52, sinWS2 | sin24 }, //
 { sinSK5 | sin53, sinWS2 | sin25 }, //
 { sinSK5 | sin54, sinWS2 | sin26 }, //
 { sinSK5 | sin55, sinWS2 | sin27 }, //
 { sinSK1 | sin68, sinWS2 | sin28 }, //
 { sinSK5 | sin71, sinWS2 | sin39 },
 { sinSK5 | sin77, sinWS2 | sin19 },
 { sinSK5 | sin83, sinWS2 | sin40 },
 { sinSK6 | sin26, sinWS2 | sin41 },
 { sinSK6 | sin27, sinWS2 | sin42 },
 { sinSK6 | sin28, sinWS2 | sin43 },
 { sinSK6 | sin29, sinWS2 | sin44 },
 { sinSK6 | sin30, sinWS2 | sin45 },
 { sinSK6 | sin31, sinWS2 | sin46 },
 { sinSK6 | sin32, sinWS2 | sin47 },
 { sinSK6 | sin33, sinWS2 | sin48 },
 { sinSK6 | sin34, sinWS2 | sin49 },
 { sinSK6 | sin35, sinWS2 | sin50 },
 { sinSK6 | sin36, sinWS2 | sin51 },
 { sinSK6 | sin37, sinWS2 | sin52 },
 { sinSK6 | sin38, sinWS2 | sin53 },
 { sinSK6 | sin39, sinWS2 | sin54 },
 { sinSK6 | sin40, sinWS2 | sin55 },
 { sinSK6 | sin41, sinWS2 | sin56 },
 { sinSK6 | sin42, sinWS2 | sin57 },
 { sinSK6 | sin43, sinWS2 | sin58 },
 { sinSK6 | sin72, sinWS2 | sin07 },
 { sinSK6 | sin73, sinWS2 | sin02 },
 // espada termina aqui
 { sinSK1 | sin21, sinWT1 | sin16 },
 { sinSK1 | sin22, sinWT1 | sin15 },
 { sinSK1 | sin23, sinWT1 | sin32 },
 { sinSK1 | sin24, sinWT1 | sin33 },
 { sinSK1 | sin25, sinWT1 | sin03 },
 { sinSK1 | sin26, sinWT1 | sin04 },
 { sinSK1 | sin27, sinWT1 | sin05 },
 { sinSK1 | sin28, sinWT1 | sin10 },
 { sinSK1 | sin31, sinWT1 | sin01 },
 { sinSK1 | sin32, sinWT1 | sin27 },
 { sinSK1 | sin33, sinWT1 | sin30 },
 { sinSK1 | sin34, sinWT1 | sin36 },
 { sinSK1 | sin35, sinWT1 | sin34 },
 { sinSK1 | sin36, sinWT1 | sin02 },
 { sinSK1 | sin37, sinWT1 | sin06 },
 { sinSK1 | sin38, sinWT1 | sin07 },
 { sinSK1 | sin39, sinWT1 | sin08 },
 { sinSK1 | sin40, sinWT1 | sin09 },
 { sinSK1 | sin51, sinWT1 | sin11 },
 { sinSK1 | sin52, sinWT1 | sin12 },
 { sinSK1 | sin53, sinWT1 | sin14 },
 { sinSK1 | sin54, sinWT1 | sin17 },
 { sinSK1 | sin55, sinWT1 | sin18 },
 { sinSK1 | sin56, sinWT1 | sin19 },
 { sinSK1 | sin57, sinWT1 | sin20 },
 { sinSK1 | sin58, sinWT1 | sin22 },
 { sinSK1 | sin59, sinWT1 | sin23 },
 { sinSK1 | sin60, sinWT1 | sin24 },
 { sinSK1 | sin61, sinWT1 | sin25 },
 // lança termina aqui
 { sinSK1 | sin41, sinDS1 | sin14 },
 { sinSK1 | sin42, sinDS1 | sin15 },
 { sinSK1 | sin43, sinDS1 | sin05 },
 { sinSK1 | sin44, sinDS1 | sin06 },
 { sinSK1 | sin45, sinDS1 | sin07 },
 { sinSK1 | sin46, sinDS1 | sin08 },
 { sinSK1 | sin47, sinDS1 | sin09 },
 { sinSK1 | sin48, sinDS1 | sin13 },
 { sinSK1 | sin49, sinDS1 | sin12 },
 { sinSK5 | sin07, sinDS1 | sin45 },
 { sinSK5 | sin14, sinDS1 | sin01 },
 { sinSK5 | sin21, sinDS1 | sin02 },
 { sinSK5 | sin28, sinDS1 | sin03 },
 { sinSK5 | sin35, sinDS1 | sin10 },
 { sinSK1 | sin71, sinDS1 | sin19 },
 { sinSK1 | sin72, sinDS1 | sin21 },
 { sinSK1 | sin73, sinDS1 | sin22 },
 { sinSK1 | sin74, sinDS1 | sin23 },
 { sinSK1 | sin75, sinDS1 | sin24 },
 { sinSK1 | sin77, sinDS1 | sin46 }, //
 { sinSK1 | sin78, sinDS1 | sin47 },
 { sinSK1 | sin79, sinDS1 | sin48 },
 { sinSK1 | sin80, sinDS1 | sin49 },
 { sinSK1 | sin81, sinDS1 | sin50 },
 { sinSK1 | sin82, sinDS1 | sin51 },
 { sinSK1 | sin83, sinDS1 | sin53 },
 { sinSK1 | sin84, sinDS1 | sin54 },
 { sinSK1 | sin85, sinDS1 | sin55 },
 { sinSK1 | sin86, sinDS1 | sin56 },
 { sinSK1 | sin87, sinDS1 | sin57 },
 { sinSK1 | sin88, sinDS1 | sin58 },
 { sinSK1 | sin89, sinDS1 | sin59 },
 { sinSK1 | sin90, sinDS1 | sin60 },
 { sinSK1 | sin91, sinDS1 | sin61 },
 { sinSK1 | sin92, sinDS1 | sin62 },
 { sinSK1 | sin93, sinDS1 | sin63 },
 { sinSK1 | sin94, sinDS1 | sin64 },
 { sinSK1 | sin95, sinDS1 | sin65 },
 { sinSK1 | sin96, sinDS1 | sin66 },
 { sinSK1 | sin97, sinDS1 | sin67 },
 { sinSK1 | sin98, sinDS1 | sin68 },
 { sinSK5 | sin61, sinDS1 | sin69 }, //
 { sinSK5 | sin62, sinDS1 | sin70 },
 { sinSK5 | sin63, sinDS1 | sin71 },
 { sinSK5 | sin64, sinDS1 | sin72 },
 { sinSK5 | sin65, sinDS1 | sin73 },
 { sinSK5 | sin66, sinDS1 | sin74 },
 { sinSK5 | sin67, sinDS1 | sin75 },
 { sinSK5 | sin68, sinDS1 | sin76 },
 { sinSK5 | sin73, sinDS1 | sin44 },
 { sinSK5 | sin79, sinDS1 | sin40},
 { sinSK6 | sin74, sinDS1 | sin59 },
 //shield termina aqui
 { sinSK3 | sin01, sinDA3 | sin04 },
 { sinSK3 | sin02, sinDA3 | sin05 },
 { sinSK3 | sin03, sinDA3 | sin06 },
 { sinSK3 | sin04, sinDA1 | sin03 },
 { sinSK3 | sin05, sinDA1 | sin05 },
 { sinSK3 | sin06, sinDA1 | sin09 },
 { sinSK3 | sin07, sinDA3 | sin01 },
 { sinSK3 | sin08, sinDA3 | sin02 },
 { sinSK3 | sin09, sinDA3 | sin03 },
 { sinSK3 | sin10, sinDA1 | sin29 },
 { sinSK3 | sin11, sinDA3 | sin08 },
 { sinSK3 | sin14, sinDA1 | sin08 },
 { sinSK3 | sin15, sinDA1 | sin11 },
 { sinSK3 | sin12, sinDA1 | sin04 },
 { sinSK3 | sin13, sinDA3 | sin09 },
 { sinSK3 | sin14, sinDA1 | sin21 },
 { sinSK3 | sin16, sinDA1 | sin18 },
 { sinSK3 | sin17, sinDA1 | sin22 },
 { sinSK3 | sin18, sinDA1 | sin12 },
 { sinSK3 | sin19, sinDA1 | sin06 },
 { sinSK3 | sin20, sinDA1 | sin10 },
 { sinSK3 | sin21, sinDA1 | sin13 },
 { sinSK3 | sin22, sinDA1 | sin07 },
 { sinSK3 | sin23, sinDA1 | sin14 },
 { sinSK3 | sin24, sinDA1 | sin15 },
 { sinSK3 | sin25, sinDA1 | sin16 },
 { sinSK3 | sin26, sinDA1 | sin17 },
 { sinSK5 | sin82, sinDA1 | sin20 },
 { sinSK5 | sin84, sinDA1 | sin02 },
 { sinSK5 | sin85, sinDA1 | sin07 },
 { sinSK5 | sin86, sinDA1 | sin16 },
 { sinSK5 | sin87, sinDA1 | sin19 },
 { sinSK5 | sin88, sinDA1 | sin20 },
 { sinSK5 | sin89, sinDA1 | sin23 },
 { sinSK5 | sin90, sinDA1 | sin24 },
 { sinSK5 | sin91, sinDA1 | sin25 },
 { sinSK5 | sin92, sinDA1 | sin26 },
 { sinSK5 | sin93, sinDA1 | sin27 },
 { sinSK5 | sin94, sinDA1 | sin28 },

 // armadura termina aqui]
  { sinSK4 | sin01, sinDA4 | sin04 },
  { sinSK4 | sin02, sinDA4 | sin05 },
  { sinSK4 | sin03, sinDA4 | sin06 },
  { sinSK4 | sin04, sinDA2 | sin03 },
  { sinSK4 | sin05, sinDA2 | sin04 },
  { sinSK4 | sin06, sinDA4 | sin05 },
  { sinSK4 | sin07, sinDA2 | sin09 },
  { sinSK4 | sin08, sinDA4 | sin01 },
  { sinSK4 | sin09, sinDA4 | sin02 },
  { sinSK4 | sin10, sinDA4 | sin03 },
  { sinSK4 | sin11, sinDA4 | sin08 },
  { sinSK4 | sin12, sinDA4 | sin09 },
  { sinSK5 | sin80, sinDA2 | sin21 },
  { sinSK6 | sin44, sinDA2 | sin02 },
  { sinSK6 | sin45, sinDA2 | sin05 },
  { sinSK6 | sin46, sinDA2 | sin06 },
  { sinSK6 | sin47, sinDA2 | sin07 },
  { sinSK6 | sin48, sinDA2 | sin08 },
  { sinSK6 | sin49, sinDA2 | sin10 },
  { sinSK6 | sin50, sinDA2 | sin11 },
  { sinSK6 | sin51, sinDA2 | sin12 },
  { sinSK6 | sin52, sinDA2 | sin13 },
  { sinSK6 | sin53, sinDA2 | sin14 },
  { sinSK6 | sin54, sinDA2 | sin15 },
  { sinSK6 | sin55, sinDA2 | sin16 },
  { sinSK6 | sin56, sinDA2 | sin17 },
  { sinSK6 | sin57, sinDA2 | sin18 },
  { sinSK6 | sin58, sinDA2 | sin19 },
  { sinSK6 | sin59, sinDA2 | sin20 },
  /*{ sinSK6 | sin60, sinDA2 | sin21 },*/
  { sinSK6 | sin61, sinDA2 | sin22 },
  { sinSK6 | sin62, sinDA2 | sin23 },
  { sinSK6 | sin63, sinDA2 | sin24 },
  { sinSK6 | sin64, sinDA2 | sin25 },
  { sinSK6 | sin65, sinDA2 | sin26 },
  { sinSK6 | sin66, sinDA2 | sin27 },
  { sinSK6 | sin67, sinDA2 | sin28 },
  { sinSK6 | sin68, sinDA2 | sin29 },

  //roupao termina aqui
   { sinSK2 | sin16, sinWH1 | sin15 },
   { sinSK2 | sin17, sinWH1 | sin06 },
   { sinSK2 | sin18, sinWH1 | sin24 },
   { sinSK5 | sin02, sinWH1 | sin11 },
   { sinSK5 | sin09, sinWH1 | sin08 },
   { sinSK5 | sin16, sinWH1 | sin10 },
   { sinSK5 | sin23, sinWH1 | sin13 },
   { sinSK5 | sin30, sinWH1 | sin12 },
   { sinSK5 | sin56, sinWH1 | sin20 },
   { sinSK5 | sin57, sinWH1 | sin22 },
   { sinSK5 | sin58, sinWH1 | sin23 },
   { sinSK5 | sin59, sinWH1 | sin24 },
   { sinSK5 | sin60, sinWH1 | sin25 },
   { sinSK1 | sin76, sinWH1 | sin26 },
   { sinSK5 | sin72, sinWH1 | sin36 },
   { sinSK5 | sin78, sinWH1 | sin14 },
   // martelo termina aqui





};

void cSKINCHANGER::Init()
{
	lpBackground = LoadDibSurfaceOffscreen("image\\sinimage\\shopall\\modifyitem\\skinchange.bmp");
	lpButton = LoadDibSurfaceOffscreen("image\\sinimage\\shopall\\modifyitem\\button.bmp");
}

void cSKINCHANGER::Draw()
{
	if (!OpenFlag)
		return;

	BaseX = 50;
	BaseY = 40;

	DrawSprite(BaseX, BaseY, lpBackground, 0, 0, 352, 362);

	if (isMousePos(BaseX + 162, BaseY + 166, 26, 26))
		DrawSprite(BaseX + 162, BaseY + 166, lpButton, 0, 0, 26, 26);

	if (scItem.Flag)
	{
		if (scItem.lpItem)
			DrawSprite(scItem.x, scItem.y, scItem.lpItem, 0, 0, scItem.w, scItem.h);
	}

	if (scStone.Flag)
	{
		if (scStone.lpItem)
			DrawSprite(scStone.x, scStone.y, scStone.lpItem, 0, 0, scStone.w, scStone.h);
	}

	if (isMousePos(BaseX + 62, BaseY + 137, 66, 88))
	{
		if (scItem.Flag)
		{
			cItem.ShowItemInfo(&scItem, 1);
			sinShowItemInfoFlag = 1;
		}

		if (MouseItem.Flag)
		{
			if (!SetSkinChangerItemAreaCheck(&MouseItem, 1))
				dsDrawColorBoxFloat(D3DCOLOR_RGBA(255, 0, 0, 128), BaseX + 62, BaseY + 137, 66, 88);
			else
				dsDrawColorBoxFloat(D3DCOLOR_RGBA(0, 255, 0, 128), BaseX + 62, BaseY + 137, 66, 88);
		}
	}

	if (isMousePos(BaseX + 163, BaseY + 243, 22, 22))
	{
		if (scStone.Flag)
		{
			cItem.ShowItemInfo(&scStone, 1);
			sinShowItemInfoFlag = 1;
		}

		if (MouseItem.Flag)
		{
			if (!SetSkinChangerItemAreaCheck(&MouseItem, 2))
				dsDrawColorBoxFloat(D3DCOLOR_RGBA(255, 0, 0, 128), BaseX + 163, BaseY + 243, 22, 22);
			else
				dsDrawColorBoxFloat(D3DCOLOR_RGBA(0, 255, 0, 128), BaseX + 163, BaseY + 243, 22, 22);
		}
	}

	if (scStone.Flag && scItem.Flag)
	{
		auto it = vSkinCodes.find(scStone.CODE);

		if (it != vSkinCodes.end())
		{
			sITEM* pItem = GetItem(it->second);
			LPDIRECT3DTEXTURE9 lpItem;

			lpItem = GetItemImage(pItem);

			if (lpItem)
			{
				DrawSprite(BaseX + 222 + ((66 - pItem->w) / 2), BaseY + 137 + ((88 - pItem->h) / 2), lpItem, 0, 0, pItem->w, pItem->h);
			}
		}
	}
}

bool cSKINCHANGER::LButtonDown()
{
	if (!OpenFlag)
		return false;

	if (isMousePos(BaseX + 162, BaseY + 166, 26, 26))
	{
		if (scItem.Flag && scStone.Flag)
		{
			SKINCHANGE_INFO sPacket;
			sPacket.size = sizeof(SKINCHANGE_INFO);
			sPacket.code = OpCode::OPCODE_SKINCHANGE;
		
			memcpy(&sPacket.scItem, &scItem, sizeof(sITEM));
			memcpy(&sPacket.scStone, &scStone, sizeof(sITEM));


			auto it = vSkinCodes.find(scStone.CODE);
			if (it != vSkinCodes.end())
			{
				sPacket.newCode = it->second;
			}

			smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

			scItem.Flag = false;
			scStone.Flag = false;
			Close();
		}
		return true;
	}

	if (isMousePos(BaseX + 62, BaseY + 137, 66, 88))
	{
		if (MouseItem.Flag)
		{
			if (SetSkinChangerItemAreaCheck(&MouseItem, 1))
			{
				if (!scItem.Flag)
				{
					memcpy(&scItem, &MouseItem, sizeof(sITEM));
					ZeroMemory(&MouseItem, sizeof(sITEM));

					scItem.x = scItem.SetX = (BaseX + 62 + ((66 - scItem.w) / 2));
					scItem.y = scItem.SetY = (BaseY + 137 + ((88 - scItem.h) / 2));
				}
				else
				{
					sITEM backup;

					memcpy(&backup, &scItem, sizeof(sITEM));
					memcpy(&scItem, &MouseItem, sizeof(sITEM));
					memcpy(&MouseItem, &backup, sizeof(sITEM));

					scItem.x = scItem.SetX = (BaseX + 62 + ((66 - scItem.w) / 2));
					scItem.y = scItem.SetY = (BaseY + 137 + ((88 - scItem.h) / 2));
				}
			}
		}
		else
		{
			if (scItem.Flag)
			{
				memcpy(&MouseItem, &scItem, sizeof(sITEM));
				ZeroMemory(&scItem, sizeof(sITEM));
			}
		}
		return true;
	}

	if (isMousePos(BaseX + 163, BaseY + 243, 22, 22))
	{
		if (MouseItem.Flag)
		{
			if (SetSkinChangerItemAreaCheck(&MouseItem, 2))
			{
				if (!scStone.Flag)
				{
					memcpy(&scStone, &MouseItem, sizeof(sITEM));
					ZeroMemory(&MouseItem, sizeof(sITEM));

					scStone.x = scStone.SetX = (BaseX + 163 + ((22 - scStone.w) / 2));
					scStone.y = scStone.SetY = (BaseY + 243 + ((22 - scStone.h) / 2));
				}
				else
				{
					sITEM backup;

					memcpy(&backup, &scStone, sizeof(sITEM));
					memcpy(&scStone, &MouseItem, sizeof(sITEM));
					memcpy(&MouseItem, &backup, sizeof(sITEM));

					scStone.x = scStone.SetX = (BaseX + 163 + ((22 - scStone.w) / 2));
					scStone.y = scStone.SetY = (BaseY + 243 + ((22 - scStone.h) / 2));
				}
			}
		}
		else
		{
			if (scStone.Flag)
			{
				memcpy(&MouseItem, &scStone, sizeof(sITEM));
				ZeroMemory(&scStone, sizeof(sITEM));
			}
		}
		return true;
	}

	if (isMousePos(BaseX + 329, BaseY + 0, 23, 21))
	{
		Close();
		return true;
	}

	if (isMousePos(BaseX, BaseY, 352, 362))
		return true;

	return false;
}

void cSKINCHANGER::Open()
{
	if (!cCraftItem.OpenFlag || !cAging.OpenFlag || !cTrade.OpenFlag || !cMixtureReset.OpenFlag || !ManufactureItem.m_OpenFlag ||
		!cWareHouse.OpenFlag || !SmeltingItem.OpenFlag || !cShop.OpenFlag)
	OpenFlag = true;
}

void cSKINCHANGER::Close()
{
	OpenFlag = false;

	if (scItem.Flag)
	{
		scItem.ItemPosition = 0;
		cInvenTory.LastSetInvenItem(&scItem, 1);
	}
	if (scStone.Flag)
	{
		scStone.ItemPosition = 0;
		cInvenTory.LastSetInvenItem(&scStone, 1);
	}
}

bool cSKINCHANGER::SetSkinChangerItemAreaCheck(sITEM * pItem, int Pos)
{
	if (Pos == 1)
	{
		if ((pItem->CODE&sinITEM_MASK2) == sinSK1)
			return false;

		if ((pItem->CODE&sinITEM_MASK2) != sinWA1 
			&& (pItem->CODE&sinITEM_MASK2) != sinWC1 
			&& (pItem->CODE&sinITEM_MASK2) != sinWH1 
			&& (pItem->CODE&sinITEM_MASK2) != sinWM1 
			&& (pItem->CODE&sinITEM_MASK2) != sinWP1  
			&& (pItem->CODE&sinITEM_MASK2) != sinWS1
			&& (pItem->CODE&sinITEM_MASK2) != sinWS2
			&& (pItem->CODE&sinITEM_MASK2) != sinWT1
			&& (pItem->CODE&sinITEM_MASK2) != sinDS1
			&& (pItem->CODE&sinITEM_MASK2) != sinDA1
			&& (pItem->CODE&sinITEM_MASK2) != sinDA3
			&& (pItem->CODE&sinITEM_MASK2) != sinDA4
			&& (pItem->CODE&sinITEM_MASK2) != sinDA2)
			return false;

		if (scStone.Flag)
		{
			if (!isCompatible(pItem, &scStone))
				return false;
		}
	}
	else if (Pos == 2)
	{
		if ((pItem->CODE&sinITEM_MASK2) != sinSK1 && (pItem->CODE&sinITEM_MASK2) != sinSK2 && (pItem->CODE&sinITEM_MASK2) != sinSK3 && (pItem->CODE&sinITEM_MASK2) != sinSK4 && (pItem->CODE & sinITEM_MASK2) != sinSK5 && (pItem->CODE & sinITEM_MASK2) != sinSK6)
			return false;

		if (scItem.Flag)
		{
			if (!isCompatible(&scItem, pItem))
				return false;
		}
	}

	return true;
}

bool cSKINCHANGER::isCompatible(sITEM * pItem, sITEM * pStone)
{
	auto it = vSkinCodes.find(pStone->CODE);

	if (it != vSkinCodes.end())
	{
		for (int i = 0; i < MAX_ITEM; i++)
		{
			if (sItem[i].CODE == it->second)
			{
				if ( (pItem->CODE & sinITEM_MASK2) == sinWA1 && (sItem[i].CODE & sinITEM_MASK2) == sinWA1 && pItem->Class == sItem[i].Class || 
					(pItem->CODE & sinITEM_MASK2) == sinWC1 && (sItem[i].CODE & sinITEM_MASK2) == sinWC1 && pItem->Class == sItem[i].Class || 
					(pItem->CODE & sinITEM_MASK2) == sinWH1 && (sItem[i].CODE & sinITEM_MASK2) == sinWH1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinWM1 && (sItem[i].CODE & sinITEM_MASK2) == sinWM1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinWP1 && (sItem[i].CODE & sinITEM_MASK2) == sinWP1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinWS1 && (sItem[i].CODE & sinITEM_MASK2) == sinWS1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinWS2 && (sItem[i].CODE & sinITEM_MASK2) == sinWS2 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinWT1 && (sItem[i].CODE & sinITEM_MASK2) == sinWT1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinDS1 && (sItem[i].CODE & sinITEM_MASK2) == sinDS1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinDA1 && (sItem[i].CODE & sinITEM_MASK2) == sinDA1 || (sItem[i].CODE & sinITEM_MASK2) == sinDA3 && pItem->Class == sItem[i].Class || 
					(pItem->CODE & sinITEM_MASK2) == sinDA3 && (sItem[i].CODE & sinITEM_MASK2) == sinDA3 || (sItem[i].CODE & sinITEM_MASK2) == sinDA1 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinDA4 && (sItem[i].CODE & sinITEM_MASK2) == sinDA4 || (sItem[i].CODE & sinITEM_MASK2) == sinDA2 && pItem->Class == sItem[i].Class ||
					(pItem->CODE & sinITEM_MASK2) == sinDA2 && (sItem[i].CODE & sinITEM_MASK2) == sinDA2 || (sItem[i].CODE & sinITEM_MASK2) == sinDA4 && pItem->Class == sItem[i].Class)
					return true;


				//if (/*(pItem->CODE&sinITEM_MASK2) == (sItem[i].CODE&sinITEM_MASK2) &&*/ pItem->Class == sItem[i].Class)
				//	return true;
			}
		}
	}

	return false;
}

LPDIRECT3DTEXTURE9 cSKINCHANGER::GetItemImage(sITEM* pItem)
{
	char szFilePath[255];

	if (pItem)
	{
		if (pItem->lpTempItem)
			return pItem->lpTempItem;
		wsprintf(szFilePath, "Image\\sinImage\\Items\\%s\\it%s.bmp", pItem->ItemFilePath, pItem->LastCategory);

		pItem->lpTempItem = LoadDibSurfaceOffscreen(szFilePath);
		return pItem->lpTempItem;
	}

	return nullptr;
}

sITEM * cSKINCHANGER::GetItem(DWORD CODE)
{
	for (int i = 0; i < MAX_ITEM; i++)
	{
		if (sItem[i].CODE == CODE)
		{
			return &sItem[i];
		}
	}
	return nullptr;
}
