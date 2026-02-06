#include "sinbaram/sinLinkHeader.h"
#include "Database/Database.h"
#include "cRemoveSkinHandler.h"
#include "CoinShop.h"
#include "Server/onserver.h"

extern int	rsRegist_ItemSecCode(rsPLAYINFO* lpPlayInfo, TRANS_ITEMINFO* lpTransItemInfo, int NewItem);
extern int	rsDeleteInvenItem(rsPLAYINFO* lpPlayInfo, DWORD dwCode, DWORD dwHead, DWORD dwChkSum);

extern int PriceCoinsRemoveSkins;
extern int rsSendMessageBoxUser(rsPLAYINFO* lpPlayInfo, char* szText);
extern int	rsSendServerChatMessageToUser(rsPLAYINFO* lpPlayInfo, int Color, char* msg, ...);
int	rsSaveAgingItemToHDD(sITEMINFO* lpItem);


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

void cRemoveSkinHandler::SendOpenRemoveSkin(rsPLAYINFO* lpPlayInfo)
{
	if (!lpPlayInfo->lpsmSock)
		return;

	smTRANS_COMMAND sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_OPEN_REMOVESKIN;
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

extern int rsPutItem(rsPLAYINFO* lpPlayInfo, DWORD dwItemCode);
char* FormatString(char* fmt, ...);
extern int RecordLog(char* lpLogName, char* lpBuff);

void cRemoveSkinHandler::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketSendRemoveSkin* psPacket)
{

	char szBuff[4096];
	PacketSendRemoveSkin sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_SEND_REMOVESKIN;

	if (psPacket->Coins && cCoinShop.GetPlayerCoin(lpPlayInfo) < PriceCoinsRemoveSkins)
	{
		rsSendServerChatMessageToUser(lpPlayInfo,3, "Coins insuFicientes!");
		sPacket.SucessoCoins = false;
		lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
		return;
	}


	if (psPacket->Coins)
		cCoinShop.AddPlayerCoin(lpPlayInfo, -PriceCoinsRemoveSkins);

	sPacket.SucessoCoins = true;


	TRANS_ITEMINFO	TransItemInfo;

	TransItemInfo.code = OpCode::OPCODE_PUTITEM;
	TransItemInfo.size = sizeof(TRANS_ITEMINFO);

	memcpy(&TransItemInfo.Item, &psPacket->vInfoSkin, sizeof(sITEMINFO));
	
	for (int cnt = 0; cnt < DefaultItemCount; cnt++)
	{
		if (lstrcmpi(DefaultItems[cnt].Item.ItemName, psPacket->vInfoSkin.ItemName) == 0)
		{
			TransItemInfo.Item.CODE = DefaultItems[cnt].Item.CODE;
			break;
		}
	}

	if (TransItemInfo.Item.SpecialItemFlag[1] == ITEM_KIND_PERFECT)
		TransItemInfo.Item.SpecialItemFlag[1] = ITEM_KIND_PERFECT;
	else
		TransItemInfo.Item.SpecialItemFlag[0] = 0;

	TransItemInfo.Item.SpecialItemFlag[2] = NULL;



	ReformItem(&TransItemInfo.Item);

	rsRegist_ItemSecCode(lpPlayInfo, &TransItemInfo, 0);
	rsSaveAgingItemToHDD(&TransItemInfo.Item);

	for (auto it = vSkinCodes.begin(); it != vSkinCodes.end(); it++)
	{
		auto sLog = (*it);
		if (sLog.second == psPacket->vInfoSkin.CODE)
		{
			rsPutItem(lpPlayInfo, sLog.first);
			rsSendServerChatMessageToUser(lpPlayInfo, 3, "Skin Removida com Sucesso!");
			wsprintfA(szBuff, "Player: [%s] Removeu a Skin do seu Item [%s]", lpPlayInfo->getName().c_str(), psPacket->vInfoSkin.CODE);
			if(strlen(szBuff) < 200)
			RecordLog("RemoveSkin", szBuff);
			else
				RecordLog("RemoveSkin", "Skin Removida com Sucesso!");
			break;
		}
	}


	lpPlayInfo->lpsmSock->Send((char*)&TransItemInfo, TransItemInfo.size, TRUE);

	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);



}
