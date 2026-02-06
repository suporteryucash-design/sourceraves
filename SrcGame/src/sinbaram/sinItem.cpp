

#include "sinLinkHeader.h"
#include "Language\\language.h"
#include "CManufactureWindow.h"

cITEM cItem;

sITEM TempItem;
sITEM MouseItem;

sITEMREQUIRE sRequire;
POINT ItemBoxPosi;
POINT ItemBoxSize;
POINT TextSetPosi;


char	szInfoBuff[5000];
char    szInfoBuff2[5000];

int sinShowItemInfoFlag = 0;

int tWeaponClass = 0;
int AgingGageFlag = 0;
int AgingBarLenght = 0;

DWORD sinItemTime = 0;

int NotSell_Item_CODECnt = 0;
int NotSell_Item_MASKCnt = 0;
int NotSell_Item_KINDCnt = 0;

int NotDrow_Item_CODECnt = 0;
int NotDrow_Item_MASKCnt = 0;
int NotDrow_Item_KINDCnt = 0;

int NotSet_Item_CODECnt = 0;
int NotSet_Item_MASKCnt = 0;
int NotSet_Item_KINDCnt = 0;

int Ring1;
int Ring2;
int Ring3;
int Ring4;

int Amulet1;
int Amulet2;
int Amulet3;
int Amulet4;


int Efect1Line;
int Efect1Line2;
int Efect1Line3;

int Efect2Line;
int Efect2Line2;
int Efect2Line3;

int Efect3Line;
int Efect3Line2;
int Efect3Line3;

int Efect4Line;
int Efect4Line2;
int Efect4Line3;

int SetBoss = 0;
extern int LValRing;
extern int RValRing;
extern int KelAmulet;
extern int LShyRing;
extern int RShyRing;
extern int TullaAmulet;


extern int LThornRing;
extern int RThornRing;
extern int ThornAmulet;

extern int BootAldritch;
extern int LuvaAldritch;
extern int BraceAldritch;

extern int SetBonus1;
extern int SetBonus2;
extern int SetBonus3;
extern int SetBonus4;
DWORD NotSell_Item_CODE[] = { (sinQT1 | sin07),(sinQT1 | sin08),0 };
DWORD NotSell_Item_MASK[] = { 0 };
DWORD NotSell_Item_KIND[] = { ITEM_KIND_QUEST_WEAPON,0 };

DWORD NotDrow_Item_CODE[] = { (sinQT1 | sin07),(sinQT1 | sin08),0 };
DWORD NotDrow_Item_MASK[] = { 0 };
DWORD NotDrow_Item_KIND[] = { ITEM_KIND_QUEST_WEAPON,0 };

DWORD NotSet_Item_CODE[] = { (sinQT1 | sin07),(sinQT1 | sin08),0 };
DWORD NotSet_Item_MASK[] = { 0 };
DWORD NotSet_Item_KIND[] = { ITEM_KIND_QUEST_WEAPON,0 };


sITEM sItem[MAX_ITEM] = {
#include "items.h"
};

cITEM::cITEM()
{

}

cITEM::~cITEM()
{

}

void cITEM::Init()
{
	for(int cnt = 0; cnt < MAX_ITEM; cnt++)
	{
		sItem[cnt].sItemInfo.CODE = sItem[cnt].CODE;
	}

	MatItemInfoBox = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	MatItemInfoBox_TopLeft = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxTopLeft.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	MatItemInfoBox_TopRight = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxTopRight.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	MatItemInfoBox_TopCenter = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxTopCenter.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	MatItemInfoBox_BottomLeft = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxBottomLeft.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	MatItemInfoBox_BottomRight = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxBottomRight.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	MatItemInfoBox_BottomCenter = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxBottomCenter.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	MatItemInfoBox_Left = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxLeft.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	MatItemInfoBox_Right = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxRight.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	MatItemInfoBox_Center = CreateTextureMaterial("Image\\SinImage\\Items\\ItemInfoBox\\BoxCenter.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	Load();


	int CheckCount = 0;
	while(1)
	{

		if(NotSell_Item_CODE[NotSell_Item_CODECnt])
			NotSell_Item_CODECnt++;
		else
			CheckCount++;

		if(NotSell_Item_MASK[NotSell_Item_MASKCnt])
			NotSell_Item_MASKCnt++;
		else
			CheckCount++;

		if(NotSell_Item_KIND[NotSell_Item_KINDCnt])
			NotSell_Item_KINDCnt++;
		else
			CheckCount++;


		if(NotDrow_Item_CODE[NotDrow_Item_CODECnt])
			NotDrow_Item_CODECnt++;
		else
			CheckCount++;

		if(NotDrow_Item_MASK[NotDrow_Item_MASKCnt])
			NotDrow_Item_MASKCnt++;
		else
			CheckCount++;

		if(NotDrow_Item_KIND[NotDrow_Item_KINDCnt])
			NotDrow_Item_KINDCnt++;
		else
			CheckCount++;


		if(NotSet_Item_CODE[NotSet_Item_CODECnt])
			NotSet_Item_CODECnt++;
		else
			CheckCount++;

		if(NotSet_Item_MASK[NotSet_Item_MASKCnt])
			NotSet_Item_MASKCnt++;
		else
			CheckCount++;

		if(NotSet_Item_KIND[NotSet_Item_KINDCnt])
			NotSet_Item_KINDCnt++;
		else
			CheckCount++;

		if(CheckCount >= 9)
			break;

	}

	memset(g_Manufacture_ItemInfo, 0, sizeof(SManufacture_ResultItemInfo));
}

void cITEM::Load()
{
	AgingBar = LoadDibSurfaceOffscreen("image\\Sinimage\\shopall\\Aging\\Bar.bmp");
	AgingGage = LoadDibSurfaceOffscreen("image\\Sinimage\\shopall\\Aging\\Bar_.bmp");
	AgingBar2 = LoadDibSurfaceOffscreen("image\\Sinimage\\shopall\\Aging\\Aging.bmp");
}

void cITEM::Release()
{
	if(AgingBar)
	{
		AgingBar->Release();
		AgingBar = 0;
	}
	if(AgingGage)
	{
		AgingGage->Release();
		AgingGage = 0;
	}
	if(AgingBar2)
	{
		AgingBar2->Release();
		AgingBar2 = 0;
	}
}

void cITEM::Draw()
{
	int t = 0, i = 0;
	char TempBuff[64];
	int len = 0, len2 = 0;
	int tSetTextXposi = 0;
	int x, y;
	len = lstrlen(szInfoBuff);

	memset(&TempBuff, 0, sizeof(TempBuff));
	for(i = 0; i < len; i++)
	{
		if(szInfoBuff[i] == '\r')
		{
			memcpy(TempBuff, szInfoBuff, i);
			break;
		}

	}
	len2 = lstrlen(TempBuff);
	tSetTextXposi = (int)(ItemBoxPosi.x) + (ItemBoxSize.x * 10.8);

	if(MouseItem.Flag)
	{
		if(!MouseItem.lpItem)
			dsDrawColorBox(D3DCOLOR_RGBA(125, 125, 255, 125), MouseItem.x, MouseItem.y, MouseItem.w, MouseItem.h);

		x = pCursorPos.x - (MouseItem.w / 2);
		y = pCursorPos.y - (MouseItem.h / 2);

		dsDrawOffsetArray = dsARRAY_TOP;
		DrawSprite(x, y, MouseItem.lpItem, 0, 0, MouseItem.w, MouseItem.h);
		if((MouseItem.sItemInfo.CODE & sinITEM_MASK2) == sinPZ1 || (MouseItem.sItemInfo.CODE & sinITEM_MASK2) == sinPZ2)
		{
			if(MouseItem.sItemInfo.PotionCount == 2)
			{
				if(MouseItem.w == 44)
					DrawSprite(x, y, cInvenTory.lpPuzzlewidth, 0, 0, 44, 22);
				if(MouseItem.w == 22)
					DrawSprite(x, y, cInvenTory.lpPuzzleHeight, 0, 0, 22, 44);
			}
		}

		if(cMyShop.OpenFlag)
			dsDrawColorBox(D3DCOLOR_RGBA(0, 0, 128, 125), x, y, MouseItem.w, MouseItem.h);
	}

	if(sinShowItemInfoFlag)
	{


		if(sinShowItemInfoFlag == 1)dsDrawOffsetArray = dsARRAY_TOP;
		else dsDrawOffsetArray = dsARRAY_BOTTOM;
		for(i = 0; i < ItemBoxSize.x; i++)
		{
			for(int j = 0; j < ItemBoxSize.y; j++)
			{
				if (i == 0 && j == 0)
					dsDrawTexImage(MatItemInfoBox_TopLeft, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (j == 0 && i != 0 && i + 1 < ItemBoxSize.x)
					dsDrawTexImage(MatItemInfoBox_TopCenter, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (j == 0 && i + 1 == ItemBoxSize.x)
					dsDrawTexImage(MatItemInfoBox_TopRight, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (i == 0 && j != 0 && j + 1 != ItemBoxSize.y)
					dsDrawTexImage(MatItemInfoBox_Left, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (i != 0 && j != 0 && i + 1 != ItemBoxSize.x && j + 1 != ItemBoxSize.y)
					dsDrawTexImage(MatItemInfoBox_Center, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (i + 1 == ItemBoxSize.x && j != 0 && j + 1 != ItemBoxSize.y)
					dsDrawTexImage(MatItemInfoBox_Right, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (i == 0 && j + 1 == ItemBoxSize.y)
					dsDrawTexImage(MatItemInfoBox_BottomLeft, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (i != 0 && j + 1 == ItemBoxSize.y && i + 1 != ItemBoxSize.x)
					dsDrawTexImage(MatItemInfoBox_BottomCenter, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
				if (j + 1 == ItemBoxSize.y && i + 1 == ItemBoxSize.x)
					dsDrawTexImage(MatItemInfoBox_BottomRight, ItemBoxPosi.x + (i * 13), ItemBoxPosi.y + (j * 15), 13, 15, 255);
			}
		}

		if (tWeaponClass == 1)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[0], 0, 0, 18, 16);

		if (tWeaponClass == 2)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[1], 0, 0, 18, 16);

		if (tWeaponClass == 3)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[2], 0, 0, 18, 16);

		if (tWeaponClass == 4)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[3], 0, 0, 18, 16);

		if (tWeaponClass == 5)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[4], 0, 0, 18, 16);

		if (tWeaponClass == 6)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[5], 0, 0, 18, 16);

		if (tWeaponClass == 7)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[6], 0, 0, 18, 16);

		if (tWeaponClass == 8)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[7], 0, 0, 18, 16);

		if (tWeaponClass == 9)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[8], 0, 0, 18, 16);

		if (tWeaponClass == 10)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[9], 0, 0, 18, 16);

		if (tWeaponClass == 11)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[10], 0, 0, 18, 16);

		if (tWeaponClass == 12)
			DrawSprite(tSetTextXposi, ItemBoxPosi.y + 14, cInvenTory.lpShowWeaponClass[11], 0, 0, 18, 16);

		

		if(AgingGageFlag) //barra age
		{
			if (AgingGageFlag == 1)
				DrawSprite(ItemBoxPosi.x + 19, ItemBoxPosi.y + 35, AgingBar, 0, 0, 129, 19);
			if (AgingGageFlag == 2)
				DrawSprite(ItemBoxPosi.x + 17 + 53, ItemBoxPosi.y + 35, AgingBar2, 0, 0, 25, 19);
			if (AgingBarLenght)
				DrawSprite(ItemBoxPosi.x + 19 + 2, ItemBoxPosi.y + 42, AgingGage, 0, 0, AgingBarLenght, 4);
		}
	}
}

void cITEM::Main()
{

	sinShowItemInfoFlag = 0;
	if(MouseItem.Flag)
	{
		if(!sinMessageBoxShowFlag)
		{
			MouseItem.x = pCursorPos.x - (MouseItem.w / 2);
			MouseItem.y = pCursorPos.y - (MouseItem.h / 2);
		}

	}
	if(cMyShop.OpenFlag)
	{
		if(MyShopMouseItem.Flag)
		{
			MyShopMouseItem.x = pCursorPos.x - (MyShopMouseItem.w / 2);
			MyShopMouseItem.y = pCursorPos.y - (MyShopMouseItem.h / 2);
		}
	}

	CheckItemTable();

}

void cITEM::GetMousePos(int *MouseX, int *MouseY)
{
	if(MouseItem.Flag)
	{
		if(!sinMessageBoxShowFlag)
		{
			*MouseX = pCursorPos.x - (MouseItem.w / 2);
			*MouseY = pCursorPos.y - (MouseItem.h / 2);
		}
	}
	if(cMyShop.OpenFlag)
	{
		if(MyShopMouseItem.Flag)
		{
			*MouseX = pCursorPos.x - (MyShopMouseItem.w / 2);
			*MouseY = pCursorPos.y - (MyShopMouseItem.h / 2);
		}
	}

}

void cITEM::Close()
{

}

void cITEM::LButtonDown(int x, int y)
{

}

void cITEM::LButtonUp(int x, int y)
{

}

void cITEM::RButtonDown(int x, int y)
{
	if(!MouseItem.Flag)
		CursorClass = 1;
}

void cITEM::RButtonUp(int x, int y)
{

}

void cITEM::KeyDown()
{

}

int sinLineCount = 0;
int RedLine[10] = { 0,0,0,0,0,0,0,0,0,0 };
int SpecialItemLine = 0;
int CountSpecialName = 0;
int   ItemInfoCol = 0;
int UniFlag = 0;
DWORD sinItemKindFlag = 0;
sITEMINFO sInfo;
sITEMPRICE sinItemPrice;


int RequireLine[10] = { 0,0,0,0,0,0,0,0,0 };
int MixItemLine[10] = { 0,0,0,0,0,0,0,0,0,0 };
int AgingItemLine[10] = { 0,0,0,0,0,0,0,0,0,0 };
int AgingLevel4 = 0;
int QuestItemLine = 0;
int MyShopItemPriceLine = 0;
int MyShopItemPriceLineRED = 0;
int MyShopItemPriceLineGREEN = 0;
int ItemPerfLine = 0;
int ItemSkinLine = 0;
int ItemBossLine = 0;
bool bItemInfoPerf = false;
int trajeM = 0, trajeF = 0;
int iItemBoss = 0;
int iItemNome = 0;
int MixNameLine = 0;

struct MixTypeColor
{
	int	iMixType;
	int	iRow;
};

MixTypeColor sMixTypeColor = { 0 };

extern void SendLogCheatsAndDc(char* msg1);
int cITEM::ShowItemInfo(sITEM *pItem, int Flag, int Index)
{
	int   cnt = 0;
	int   BlockRate = 0;
	int   sinSpeed = 0;
	int   sinAbsorb = 0;
	int   sinLeftSpot = 0;
	int   sinRightSpot = 0;
	int   sinRegen = 0;

	char	szTemp[128];
	char    szTemp2[128];
	tWeaponClass = 0;
	AgingGageFlag = 0;
	AgingBarLenght = 0;
	AgingLevel4 = 0;
	QuestItemLine = 0;

	int AgingCnt = 0;

	UniFlag = 0;
	sinItemKindFlag = 0;


	ItemInfoCol = 0;
	SpecialItemLine = 0;

	//adicionnado
	if (pItem->sItemInfo.ItemHeader.Head && pItem->sItemInfo.ItemHeader.dwChkSum && !CheckItemForm(&pItem->sItemInfo) && !CRAFTWINDOW->isOpen() && !cWareHouse.OpenFlag)
	{
		SendLogCheatsAndDc("Banido por Edit Item");
		return 0;
	}

	if(pItem->Class == ITEM_CLASS_WEAPON_ONE)
		tWeaponClass = 1;

	if(pItem->Class == ITEM_CLASS_WEAPON_TWO)
		tWeaponClass = 2;

	if((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA1)
		tWeaponClass = 3;
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA3)
		tWeaponClass = 3;
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinCA1)
		tWeaponClass = 3;
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinCA5)
		tWeaponClass = 3;
	if((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA2)
		tWeaponClass = 4;
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA4)
		tWeaponClass = 4;
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinCA2)
		tWeaponClass = 4;
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinCA6)
		tWeaponClass = 4;

	if((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOM1)
		tWeaponClass = 4;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDS1)
		tWeaponClass = 5;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDB1)
		tWeaponClass = 6;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDG1)
		tWeaponClass = 7;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOA2)
		tWeaponClass = 8;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOS1)
		tWeaponClass = 9;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOR1)
		tWeaponClass = 10;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOA1)
		tWeaponClass = 11;

	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOE1)
		tWeaponClass = 12;


	for(int t = 0; t < 10; t++)
	{
		RedLine[t] = 0;
		RequireLine[t] = 0;
	}
	for(int t = 0; t < 10; t++)
	{
		MixItemLine[t] = 0;
		AgingItemLine[t] = 0;

	}


	sRequire.rDexterity = 0;
	sRequire.rHealth = 0;
	sRequire.rLevel = 0;
	sRequire.rSpirit = 0;
	sRequire.rStrength = 0;
	sRequire.rTalent = 0;

	memset(&szTemp, 0, sizeof(szTemp));
	memset(&szTemp2, 0, sizeof(szTemp2));
	memset(&szInfoBuff, 0, sizeof(szInfoBuff));
	memset(&szInfoBuff2, 0, sizeof(szInfoBuff2));

	bItemInfoPerf = false;

	if (VRKeyBuff['P'] && !bSendGetItemInfoPerf && (
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWA1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWC1 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWH1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWM1 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWP1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWS1 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWS2 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinWT1 ||

		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDB1 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDG1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDS1 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA2 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA3 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinDA4 ||

		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOA1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOA2 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOM1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOR1 ||
		(pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOR2 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinOS1))
	{
		std::unordered_map<DWORD, sITEMINFO>::iterator it = mapItemInfo.find(pItem->sItemInfo.CODE);

		if (it == mapItemInfo.end())
		{
			SendGetItemInfoPerf(pItem->sItemInfo.CODE);
			bSendGetItemInfoPerf = true;
		}
		else
		{
			memcpy(&sInfo, &it->second, sizeof(sITEMINFO));
			bItemInfoPerf = true;
		}
	}

	if (!bItemInfoPerf)
	{
		if (pItem->Class == ITEM_CLASS_WEAPON_TWO && pItem->ItemPosition)
			memcpy(&sInfo, &cInvenTory.InvenItem[sInven[0].ItemIndex - 1].sItemInfo, sizeof(sITEMINFO));
		else
			memcpy(&sInfo, &pItem->sItemInfo, sizeof(sITEMINFO));
	}


#ifdef	_LANGUAGE_CHINESE 
	{
		if(sInfo.CODE == (sinWA1 | sin20))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[0]);
		}

		if(sInfo.CODE == (sinWC1 | sin20))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[1]);
		}

		if(sInfo.CODE == (sinWH1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[2]);
		}

		if(sInfo.CODE == (sinWM1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[7]);
		}

		if(sInfo.CODE == (sinWP1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[3]);
		}

		if(sInfo.CODE == (sinWS1 | sin22))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[4]);
		}

		if(sInfo.CODE == (sinWS2 | sin23))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[5]);
		}

		if(sInfo.CODE == (sinWT1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[6]);
		}

	}
#endif
#ifdef	_LANGUAGE_ENGLISH 
	{
		if(sInfo.CODE == (sinWA1 | sin20))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[0]);
		}

		if(sInfo.CODE == (sinWC1 | sin20))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[1]);
		}

		if(sInfo.CODE == (sinWH1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[2]);
		}

		if(sInfo.CODE == (sinWM1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[7]);
		}

		if(sInfo.CODE == (sinWP1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[3]);
		}

		if(sInfo.CODE == (sinWS1 | sin22))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[4]);
		}

		if(sInfo.CODE == (sinWS2 | sin23))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[5]);
		}

		if(sInfo.CODE == (sinWT1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[6]);
		}



	}
#endif
#ifdef	_LANGUAGE_VEITNAM 
	{
		if(sInfo.CODE == (sinWA1 | sin20))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[0]);
		}

		if(sInfo.CODE == (sinWC1 | sin20))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[1]);
		}

		if(sInfo.CODE == (sinWH1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[2]);
		}

		if(sInfo.CODE == (sinWM1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[7]);
		}

		if(sInfo.CODE == (sinWP1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[3]);
		}

		if(sInfo.CODE == (sinWS1 | sin22))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[4]);
		}

		if(sInfo.CODE == (sinWS2 | sin23))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[5]);
		}

		if(sInfo.CODE == (sinWT1 | sin21))
		{
			strcpy(sInfo.ItemName, ha100LVQuestItemName[6]);
		}

	}
#endif

	if(sInfo.UniqueItem)
		UniFlag = 1;
	if(sInfo.ItemKindCode)
		sinItemKindFlag = sInfo.ItemKindCode;


	if(sInfo.CODE == (sinQT1 | sin06))
	{
		sinItemKindFlag = 100;
	}

	// nome do item
	wsprintf(szInfoBuff, "%s\r", sInfo.ItemName);


	if((sInfo.CODE & sinITEM_MASK2) == sinPZ1 || (sInfo.CODE & sinITEM_MASK2) == sinPZ2)
	{
		if(sInfo.PotionCount <= 1)
		{
			wsprintf(szInfoBuff, "%s\r", sinLuckyBox);

		}
	}


	strcpy_s(szInfoBuff2, "\r");
	ItemInfoCol++;

	if (sInfo.ItemKindCode == ITEM_KIND_AGING)
	{
		if (sInfo.ItemAgingCount[1]) AgingGageFlag = 1;
		else AgingGageFlag = 2;

		lstrcat(szInfoBuff, "\r\r");
		lstrcat(szInfoBuff2, "\r\r");
		ItemInfoCol++;
		ItemInfoCol++;

		if (sInfo.ItemAgingCount[0])
		{
			AgingBarLenght = (int)((float)((float)125 * (((float)sInfo.ItemAgingCount[0] / (float)sInfo.ItemAgingCount[1]))));
		}

		AgingLevel4 = sInfo.ItemAgingNum[0];
	}
	
	if(sInfo.ItemKindCode == ITEM_KIND_QUEST_WEAPON && sInfo.ItemAgingNum[0] < 4 &&
		(sInfo.CODE & sinITEM_MASK2) != sinOR2)
	{
		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		wsprintf(szTemp, "%s:%d/%d  \r", QuestMonsterName[sInfo.ItemAgingNum[1]], sInfo.ItemAgingCount[1] - sInfo.ItemAgingCount[0], sInfo.ItemAgingCount[1]);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		QuestItemLine = ItemInfoCol;

		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;
	}


	char* RelicBuffs[] = {
	 "",
	 "Poder de Ataque +10\r",
	 "Absorção +15\r",
	 "Critico +3\r",
	 "Poder de Ataque +20\r",
	 "STM +400\r",
	 "HP +75\r",
	 "HP +200\r",
	 "Poder de Ataque +40\r",
	 "Velocidade de Movimento +1\r",
	 "Poder de Ataque +10\r",
	 "Poder de Ataque +10\r",
	};

	char* RelicName[] = {
	"Foice do Babel\r",
	"Juba do Fúria\r",
	"Elmo do Valento\r",
	"Chifres do Kelvezu\r",
	"Máscara do Mokova\r",
	"Vestido do Shy\r",
	"Vestes do Tulla\r",
	"Espada do Draxos\r",
	"Aeronave do Greedy\r",
	"Tridente do Yagditha\r",
	"Asa do Midranda\r",
	};


	switch (pItem->CODE)
	{

		//Reliquia
	case (sinRR1 | sin01):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		break;

	case (sinRR1 | sin02):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[2]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin03):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[3]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin04):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[4]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin05):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[5]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin06):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[6]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin07):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[7]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin08):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[8]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin09):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[9]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin10):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[10]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin11):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicBuffs[11]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar, o item ficará ligado ao\npersonagem. Para desligar o item\nuse o Removedor de Relíquia.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;
		/////// Fim Reliquia

		//iNICIO REMOVEDOR RELIQUIA
	case (sinRR1 | sin20):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[0]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin21):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin22):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[2]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin23):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[3]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin24):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[4]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin25):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[5]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin26):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[6]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin27):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[7]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin28):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[8]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin29):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[9]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;

	case (sinRR1 | sin30):
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao usar esse item a relíquia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, RelicName[10]);
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "retornará ao seu inventario.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		break;


	}

	ItemPerfLine = 0;

	if (sInfo.SpecialItemFlag[1] == ITEM_KIND_PERFECT)
	{
		wsprintfA(szTemp, "%s\r", "Item Perfeito");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		ItemPerfLine = ItemInfoCol;
	}

	iItemBoss = 0;

	if (pItem->CODE == (sinOA1 | sin25) || pItem->CODE == (sinOA1 | sin26) || pItem->CODE == (sinOR1 | sin25) ||
		pItem->CODE == (sinOR1 | sin26) || pItem->CODE == (sinOS1 | sin35) || pItem->CODE == (sinOS1 | sin36) || 
		pItem->CODE == (sinDB1 | sin30) || pItem->CODE == (sinDB1 | sin35) || pItem->CODE == (sinDG1 | sin30) ||
		pItem->CODE == (sinOE1 | sin04) || pItem->CODE == (sinOE1 | sin06) || pItem->CODE == (sinDG1 | sin40) ||
		pItem->CODE == (sinDB1 | sin40) || pItem->CODE == (sinOA2 | sin43) )
	{
		wsprintfA(szTemp, "%s\r", "Item Boss");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		iItemBoss = ItemInfoCol;

		/*if (!sInfo.ItemKindCode == ITEM_KIND_CRAFT) {
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}*/	
	}


	

	sMixTypeColor = { 0 };

	//Tipo do Mix no Item
	if (sInfo.ItemKindCode == ITEM_KIND_CRAFT && pItem->sItemInfo.iMixType > 0)
	{
		char *pszMixName = 0;

		switch (pItem->sItemInfo.iMixType)
		{
		case 1:		
			pszMixName = "Mix Iniciante";
			break;
		case 2:			
			pszMixName = "Mix Devine";
			break;
		case 3:		
			pszMixName = "Mix Celesto";
			break;
		case 4:	
			pszMixName = "Mix Místico";
			break;
		case 5:
			pszMixName = "Mix Bellum";
			break;
		case 6:
			pszMixName = "Mix Ordo";
			break;
		case 7:
			pszMixName = "Mix Purus";
			break;
		}

		if (pszMixName[0] != 0 && lstrlen(pszMixName) > 0)
		{
			wsprintfA(szTemp, "%s\r", pszMixName);
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);

			sMixTypeColor.iMixType = pItem->sItemInfo.iMixType;
			sMixTypeColor.iRow = ItemInfoCol;

			ItemInfoCol++;
		}
	}



	//MixNameLine = 0;
	//if (sInfo.ItemKindCode == 1) // Se esse itemKindCode for 1 é pq o item é mixado
	//{
	//	strcpy_s(szTemp, sInfo.CraftName);
	//	lstrcat(szTemp, "\r");
	//	lstrcat(szInfoBuff, szTemp);
	//	strcpy_s(szTemp2, "\r");
	//	lstrcat(szInfoBuff2, szTemp2);
	//	ItemInfoCol++;
	//	MixNameLine = ItemInfoCol;
	//}

	ItemSkinLine = 0;

	if (sInfo.SpecialItemFlag[2] == ITEM_KIND_SKIN)
	{
		wsprintfA(szTemp, "%s\r", "Skin Aplicada");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		ItemSkinLine = ItemInfoCol;
	}

	trajeM = 0;
	//descrição dos itens
	if (pItem->CODE == (sinCA1 | sin31) || pItem->CODE == (sinCA1 | sin35) || pItem->CODE == (sinCA1 | sin43) ||
		pItem->CODE == (sinCA1 | sin54) || pItem->CODE == (sinCA1 | sin66) || pItem->CODE == (sinCA1 | sin67) ||
		pItem->CODE == (sinCA1 | sin85) || pItem->CODE == (sinCA1 | sin86) || pItem->CODE == (sinCA1 | sin89) ||
		pItem->CODE == (sinCA1 | sin90) || pItem->CODE == (sinCA1 | sin93) || pItem->CODE == (sinCA1 | sin94) ||
		pItem->CODE == (sinCA2 | sin32) || pItem->CODE == (sinCA2 | sin35) || pItem->CODE == (sinCA2 | sin43) ||
		pItem->CODE == (sinCA2 | sin54) || pItem->CODE == (sinCA2 | sin66) || pItem->CODE == (sinCA2 | sin67) ||
		pItem->CODE == (sinCA2 | sin85) || pItem->CODE == (sinCA2 | sin86) || pItem->CODE == (sinCA2 | sin89) ||
		pItem->CODE == (sinCA2 | sin90) || pItem->CODE == (sinCA2 | sin93) || pItem->CODE == (sinCA2 | sin94) ||
		pItem->CODE == (sinCA5 | sin01) || pItem->CODE == (sinCA5 | sin03) || pItem->CODE == (sinCA5 | sin04) ||
		pItem->CODE == (sinCA5 | sin07) || pItem->CODE == (sinCA5 | sin09) || pItem->CODE == (sinCA5 | sin10) ||
		pItem->CODE == (sinCA5 | sin15) || pItem->CODE == (sinCA5 | sin17) || /*pItem->CODE == (sinCA5 | sin18) ||*/
		pItem->CODE == (sinCA5 | sin21) || pItem->CODE == (sinCA5 | sin22) || pItem->CODE == (sinCA5 | sin25) ||
		pItem->CODE == (sinCA5 | sin26) || pItem->CODE == (sinCA5 | sin31) || pItem->CODE == (sinCA5 | sin32) ||
		pItem->CODE == (sinCA5 | sin35) || pItem->CODE == (sinCA5 | sin36) || pItem->CODE == (sinCA5 | sin39) ||
		pItem->CODE == (sinCA5 | sin40) || /*pItem->CODE == (sinCA5 | sin43)*/  pItem->CODE == (sinCA5 | sin44) ||
		pItem->CODE == (sinCA5 | sin47) || pItem->CODE == (sinCA6 | sin01) || pItem->CODE == (sinCA6 | sin03) ||
		pItem->CODE == (sinCA6 | sin04) || pItem->CODE == (sinCA6 | sin07) || pItem->CODE == (sinCA6 | sin09) ||
		pItem->CODE == (sinCA6 | sin10) || pItem->CODE == (sinCA6 | sin15) || pItem->CODE == (sinCA6 | sin17) ||
		/*pItem->CODE == (sinCA6 | sin18) ||*/ pItem->CODE == (sinCA6 | sin21) || pItem->CODE == (sinCA6 | sin22) ||
		pItem->CODE == (sinCA6 | sin25) || pItem->CODE == (sinCA6 | sin26) || pItem->CODE == (sinCA6 | sin31) ||
		pItem->CODE == (sinCA6 | sin32) || pItem->CODE == (sinCA6 | sin36) || pItem->CODE == (sinCA6 | sin35) ||
		pItem->CODE == (sinCA6 | sin39) || pItem->CODE == (sinCA6 | sin40) || /*pItem->CODE == (sinCA6 | sin43)*/ 
		pItem->CODE == (sinCA6 | sin44) || pItem->CODE == (sinCA6 | sin47) || pItem->CODE == (sinCA6 | sin49)) {

		wsprintfA(szTemp, "%s\r", "Traje Masculino");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);

		ItemInfoCol++;
		trajeM = ItemInfoCol;
	}

	trajeF = 0;

	if (pItem->CODE == (sinCA5 | sin37) || pItem->CODE == (sinCA5 | sin38) || pItem->CODE == (sinCA5 | sin33) ||
		pItem->CODE == (sinCA5 | sin34) || pItem->CODE == (sinCA5 | sin27) || pItem->CODE == (sinCA5 | sin28) ||
		pItem->CODE == (sinCA5 | sin24) || pItem->CODE == (sinCA5 | sin23) || pItem->CODE == (sinCA5 | sin19) ||
		/*pItem->CODE == (sinCA5 | sin20) || */ pItem->CODE == (sinCA5 | sin16) || pItem->CODE == (sinCA5 | sin11) ||
		pItem->CODE == (sinCA5 | sin12) || pItem->CODE == (sinCA5 | sin08) || pItem->CODE == (sinCA5 | sin05) ||
		pItem->CODE == (sinCA5 | sin06) || pItem->CODE == (sinCA5 | sin02) || pItem->CODE == (sinCA2 | sin95) ||
		pItem->CODE == (sinCA2 | sin96) || pItem->CODE == (sinCA2 | sin91) || pItem->CODE == (sinCA2 | sin92) ||
		pItem->CODE == (sinCA2 | sin87) || pItem->CODE == (sinCA2 | sin88) || pItem->CODE == (sinCA2 | sin68) ||
		pItem->CODE == (sinCA2 | sin69) || pItem->CODE == (sinCA2 | sin55) || pItem->CODE == (sinCA2 | sin34) ||
		pItem->CODE == (sinCA2 | sin37) || pItem->CODE == (sinCA2 | sin45) || pItem->CODE == (sinCA1 | sin33) ||
		pItem->CODE == (sinCA1 | sin37) || pItem->CODE == (sinCA1 | sin45) || pItem->CODE == (sinCA1 | sin55) ||
		pItem->CODE == (sinCA1 | sin91) || pItem->CODE == (sinCA1 | sin92) || pItem->CODE == (sinCA1 | sin87) ||
		pItem->CODE == (sinCA1 | sin88) || pItem->CODE == (sinCA1 | sin68) || pItem->CODE == (sinCA1 | sin69) ||
		pItem->CODE == (sinCA1 | sin95) || pItem->CODE == (sinCA1 | sin96) || pItem->CODE == (sinCA6 | sin02) ||
		pItem->CODE == (sinCA6 | sin05) || pItem->CODE == (sinCA6 | sin06) || pItem->CODE == (sinCA6 | sin08) ||
		pItem->CODE == (sinCA6 | sin11) || pItem->CODE == (sinCA6 | sin12) || pItem->CODE == (sinCA6 | sin16) ||
		pItem->CODE == (sinCA6 | sin19) || /*pItem->CODE == (sinCA6 | sin20) ||*/ pItem->CODE == (sinCA6 | sin23) ||
		pItem->CODE == (sinCA6 | sin24) || pItem->CODE == (sinCA6 | sin27) || pItem->CODE == (sinCA6 | sin28) ||
		pItem->CODE == (sinCA6 | sin33) || pItem->CODE == (sinCA6 | sin34) || pItem->CODE == (sinCA6 | sin37) ||
		pItem->CODE == (sinCA6 | sin38) || pItem->CODE == (sinCA6 | sin41) || pItem->CODE == (sinCA6 | sin42) ||
		/*pItem->CODE == (sinCA6 | sin45)*/  pItem->CODE == (sinCA6 | sin46) || pItem->CODE == (sinCA6 | sin48) ||
		pItem->CODE == (sinCA6 | sin50) || pItem->CODE == (sinCA5 | sin41) || pItem->CODE == (sinCA5 | sin42) ||
		/*pItem->CODE == (sinCA5 | sin45)*/  pItem->CODE == (sinCA5 | sin46) || pItem->CODE == (sinCA5 | sin48)) {
		
		wsprintfA(szTemp, "%s\r", "Traje Feminino");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);

		ItemInfoCol++;
		trajeF = ItemInfoCol;
	}


	//tava aqui

	if(pItem->CODE == (sinEC1 | sin01))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta para Ricarten\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(pItem->CODE == (sinEC1 | sin02))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta para Navisko\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(pItem->CODE == (sinEC1 | sin04))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta para Pilai\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if (pItem->CODE == (sinEC1 | sin03))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta para Atlantis\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinEC1 | sin06))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta para Vila Ruinen\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinEC1 | sin09))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta para Ilha da Morte\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinEC1 | sin09)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Drop de Itens\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "de Evento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Mapa FULL PVP\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinEC1 | sin10)) { 
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporte-se para o\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Coração de Fogo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	} 

	if (pItem->CODE == (sinDR1 | sin09)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Elixir Sagrado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Elixir de Mel\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Cristal dos Dragões\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Elixir Divino\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	
		lstrcpy(szTemp, "Sopa Sagrada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Alma do Aldritch\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Chance de Sucesso : 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Gold : 500.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinGP2 | sin01) || pItem->CODE == (sinGP2 | sin02) || pItem->CODE == (sinGP2 | sin03) || pItem->CODE == (sinGP2 | sin04) || pItem->CODE == (sinGP2 | sin05)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "mas cuidado,pois\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "irá alerta o\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Continente inteiro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}


	if (pItem->CODE == (sinGB1 | sin01)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Vale 3.000.000 (3kk)\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao ser vendido no NPC\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinGB1 | sin02)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Vale 1.000.000 (1kk) \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao ser vendido no NPC\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinGB1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Vale 500.000 (500k)\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao ser vendido no NPC\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinGB1 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Vale 100.000.000 (100kk)\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao ser vendido no NPC\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin01)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui pontos de Status\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin02)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui pontos de Habil.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui pontos de Status\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "e habilidade\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin26) || pItem->CODE == (sinPR3 | sin27) || pItem->CODE == (sinPR3 | sin28) || pItem->CODE == (sinPR3 | sin29) || pItem->CODE == (sinPR3 | sin30) || pItem->CODE == (sinPR3 | sin31)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingrediente Final\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Quest Suprema\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ressuscita o personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin05)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invencibilidade temporária\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "reduz o ATQ em 50%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin06)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumento de 5% no Crítico\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Não usado com Perg. da Caça\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin07)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumento de 5% na Esquiva\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Não usado com Perg. de Dion\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin08)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Use para teletransporta-se\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "para vários mapas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBC1 | sin21) || pItem->CODE == (sinBC1 | sin22) || pItem->CODE == (sinBC1 | sin23)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Regeneração de HP em 15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBC1 | sin24) || pItem->CODE == (sinBC1 | sin25) || pItem->CODE == (sinBC1 | sin26)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Regeneração de MP em 15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBC1 | sin27) || pItem->CODE == (sinBC1 | sin28) || pItem->CODE == (sinBC1 | sin29)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Regeneração de RES em 15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin45)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui os pontos de força\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin46)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui os pontos de inteligência\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin47)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui os pontos de talento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin48)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui os pontos de agilidade\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin49)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Redistribui os pontos de vitalidade\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin39)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Treina em 100% todas as\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "habilidades da 1º classe\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin40)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Treina em 100% todas as\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "habilidades da 2º classe\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin41)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Treina em 100% todas as\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "habilidades da 3º classe\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if ((sInfo.CODE & sinITEM_MASK2) == sinGP1) {
		if (pItem->CODE == (sinGP1 | sin09)) {
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Invoca um monstro aliado\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "para auxiliar nas batalhas\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Possíveis monstros:\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Hopi, D. Macabro, Decoy,\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Bargon, Decapitador, Figon,\r"); 
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Rei Hopi, Hulk\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin17)) {
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Invoca um monstro aliado\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "para auxiliar nas batalhas\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Possíveis monstros:\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Arqueiro do Mal, Guer. do Mal,\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Patr. do Mal, Cav. do Mal\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin18)) {
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Invoca um monstro aliado\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "para auxiliar nas batalhas\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Possíveis monstros:\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Naz, Duende Guerreiro,\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Sereia Profana, Máquina-D\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin19)) {
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Invoca um monstro aliado\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "para auxiliar nas batalhas\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Possíveis monstros:\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Ratoo, Grotesco,\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "Punhos de Aço, Gelo\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin20)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Um convite que permite\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "participar do evento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "do Game Master\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Entregue no dia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "ao Participar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		} 
		else if (pItem->CODE == (sinGP1 | sin21)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um monstro aliado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Possíveis monstros:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Bargon, Decapitador, Figon,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec. Negro, Rei Hopi, Hulk\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin23)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um monstro aliado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Possíveis monstros:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Quimera, Pássaro Demoníaco,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cavaleiro Sanguinário, Seto\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin24)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um monstro aliado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Possíveis monstros:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Olho de Gelo, Golem de Gelo,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Tartaruga Blindada, Valento,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Verme de Fogo, Mokova,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Guardião do Templo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin25)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Invoca um monstro aliado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Possíveis monstros:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Naz das Cinzas, Gorgon,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Arqueira das Cinzas,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Guardião do Templo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin26)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um monstro aliado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Possíveis monstros:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "PS, AS, PRS, MG, ATA, FS\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "KS e MS das Cinzas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		}
		else if (pItem->CODE == (sinGP1 | sin27)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um monstro aliado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Possíveis monstros:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Golem de Metal, Wolverine,\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chama Elemental\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		}
		else if (pItem->CODE == (sinGP1 | sin35)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss Fúria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin36)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss Babel\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin37)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss Valento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin38)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin39)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss Mokova\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin40)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss Robô Mutante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else if (pItem->CODE == (sinGP1 | sin41)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca o Boss DevilShy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para auxiliar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		}
		else {
			lstrcpy(szTemp, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Invoca um monstro aliado\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			lstrcpy(szTemp, "para auxiliar nas batalhas\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}		
	}

	if (((sInfo.CODE & sinITEM_MASK2) == sinSK1) || ((sInfo.CODE & sinITEM_MASK2) == sinSK2) ||
		((sInfo.CODE & sinITEM_MASK2) == sinSK5) ||
		((sInfo.CODE & sinITEM_MASK2) == sinSK3) || ((sInfo.CODE & sinITEM_MASK2) == sinSK4) || ((sInfo.CODE & sinITEM_MASK2) == sinSK6)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usado para aplicar skin\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "em um determinado item\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obs: aplicação permanente\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if ((sInfo.CODE & sinITEM_MASK2) == sinQW1) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta o alcance do Portal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin01)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 2 Pedras\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSK2 | sin01) || pItem->CODE == (sinSK1 | sin01) || pItem->CODE == (sinSK2 | sin31) || pItem->CODE == (sinSK2 | sin61) || pItem->CODE == (sinSK2 | sin76) || pItem->CODE == (sinSK2 | sin46) || pItem->CODE == (sinSK1 | sin21) || pItem->CODE == (sinSK1 | sin41) || pItem->CODE == (sinSK3 | sin06) || pItem->CODE == (sinSK4 | sin07) || pItem->CODE == (sinSK2 | sin16)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aragonian!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSK1 | sin33) || pItem->CODE == (sinSK6 | sin69) || pItem->CODE == (sinSK6 | sin75) || pItem->CODE == (sinSK6 | sin70) || pItem->CODE == (sinSK6 | sin71) || pItem->CODE == (sinSK2 | sin76) || pItem->CODE == (sinSK6 | sin72) || pItem->CODE == (sinSK6 | sin73) || pItem->CODE == (sinSK5 | sin16) || pItem->CODE == (sinSK6 | sin74) || pItem->CODE == (sinSK5 | sin85) || pItem->CODE == (sinSK6 | sin44)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "na Quest Baú de Pandora\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSK1 | sin11) || pItem->CODE == (sinSK1 | sin31) || pItem->CODE == (sinSK5 | sin02) || pItem->CODE == (sinSK5 | sin03) || pItem->CODE == (sinSK5 | sin04) || pItem->CODE == (sinSK5 | sin05) || pItem->CODE == (sinSK5 | sin06) || pItem->CODE == (sinSK5 | sin07)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aldritch!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	
	}



	if (pItem->CODE == (sinSK5 | sin10) || pItem->CODE == (sinSK5 | sin11) || pItem->CODE == (sinSK5 | sin12) || pItem->CODE == (sinSK5 | sin13) || pItem->CODE == (sinSK1 | sin19) || pItem->CODE == (sinSK5 | sin28) || pItem->CODE == (sinSK1 | sin36) || pItem->CODE == (sinSK5 | sin81)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Madalena!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinSK5 | sin01) || pItem->CODE == (sinSK1 | sin03) || pItem->CODE == (sinSK5 | sin74) || pItem->CODE == (sinSK5 | sin75) || pItem->CODE == (sinSK5 | sin76) || pItem->CODE == (sinSK5 | sin77) || pItem->CODE == (sinSK5 | sin78) || pItem->CODE == (sinSK5 | sin79) || pItem->CODE == (sinSK1 | sin57)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Kelvezu!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}



	if (pItem->CODE == (sinSK5 | sin80) || pItem->CODE == (sinSK5 | sin82)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Eragon!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinSK2 | sin13) || pItem->CODE == (sinSK1 | sin04) || pItem->CODE == (sinSK5 | sin69) || pItem->CODE == (sinSK5 | sin70) || pItem->CODE == (sinSK2 | sin67) || pItem->CODE == (sinSK1 | sin32) || pItem->CODE == (sinSK5 | sin71) || pItem->CODE == (sinSK5 | sin72) || pItem->CODE == (sinSK5 | sin73) || pItem->CODE == (sinSK3 | sin11) || pItem->CODE == (sinSK4 | sin11)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Skin pode ser adquirida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Draxos!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin02)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 2 Pedras\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 2 Pedras\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 2 Pedras\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin05)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Lutador\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin06)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Mecânico\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin07)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Pike\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin08)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Arqueira\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin09)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Cavaleiro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin10)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Atalanta\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin11)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Mago\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin12)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Spec alvo: Sacerdotiza\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 1 pedra\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinSE1 | sin13)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Re-Spec\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Utilize 2 Pedras\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin89)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de reversão do mix ou aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin90)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no processo de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Re-Spec para obter status\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "100% perfeitos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (((sInfo.CODE & sinITEM_MASK2) == sinQT1) || ((sInfo.CODE & sinITEM_MASK2) == sinMA1) || ((sInfo.CODE & sinITEM_MASK2) == sinMA2)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Item de Desafio\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinQT1 | sin06)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usado para o desafio Nv. 40\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinQT1 | sin09) || pItem->CODE == (sinQT1 | sin10) || pItem->CODE == (sinQT1 | sin11)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usado para o desafio Nv. 80\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinQT1 | sin07)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Adiciona 40 pontos de Vida\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinQT1 | sin08)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Reduz para 2%% a penalidade\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Experiência ao morrer\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinCH1 | sin01)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usa a Habilidade Vida Virtual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "da Sacerdotisa no Nível 4\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Apenas personagens Masc.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "podem usar este item\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinCH1 | sin02)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usa a Habilidade Vida Virtual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "da Sacerdotisa no Nível 8\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Apenas personagens Masc.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "podem usar este item\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinCH1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usa a Habilidade Vida Virtual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "da Sacerdotisa no Nível 4\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Apenas personagens Fem.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "podem usar este item\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinCH1 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Usa a Habilidade Vida Virtual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "da Sacerdotisa no Nível 8\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Apenas personagens Fem.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "podem usar este item\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3| sin34)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Fragmento de runa usado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "na receita da luva Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin35)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Fragmento de runa usado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "na receita da Bota Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinDR1 | sin11)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Receita da Luva do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ingredientes Necessários:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x Fragmento do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 30%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin05)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Receita da Bota do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ingredientes Necessários:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x Fragmento do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 30%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin10)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a chance de sucesso\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "no processo de aging em 10%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aging até o +20 100% \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin11)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a chance de sucesso\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "no processo de aging em 15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aging até o +20 100% \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin60)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a chance de sucesso\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "no processo de aging em 20%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aging até o +20 100% \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin61)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a chance de sucesso\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "no processo de aging em 25%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aging até o +20 100% \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	


	if (pItem->CODE == (sinBI1 | sin85)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Concede 100% de sucesso no\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "processo de Aging do item\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin16)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin17)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin18)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin13)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin14)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin15)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin16)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin17)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin18)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin19)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin20)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin21)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin22)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin40)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin41)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin42)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin43)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin44)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin47)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin48)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin49)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Altera o visual\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin23)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Lança fogos de artifício\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "para o céu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin36)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Matura uma Arma que passou\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "pelo processo de Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin37)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Matura um Escudo ou Orbital\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "que passou pelo processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin38)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Matura uma Armadura ou Roupão\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "que passou pelo processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin42)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre uma loja para a\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "venda de itens a distância\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin90)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin91)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin92)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin93)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin94)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin95)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin96)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Abre o respectivo NPC de onde\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "estiver para realizar o processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin62)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Matura um Bracelete que passou\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "pelo processo de Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin63)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Matura uma Luva que passou\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "pelo processo de Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin64)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Matura uma Bota que passou\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "pelo processo de Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin95)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "expressão de Felicidade\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin96)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "expressão Amorosa\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin97)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "expressão de Tristeza\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin98)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "expressão de Fofura\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin45)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "máscara de halloween\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin46)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com um\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "chápeu de Carneiro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin50)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cartola na cabeça\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}


	if (pItem->CODE == (sinBI2 | sin51)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com um\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "chapéu de Bola\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}


	if (pItem->CODE == (sinBI2 | sin52)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com um\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "chápeu de Girafa\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin53)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O personagem fica com uma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "touca de Natal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin73)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +8\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin74)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +15\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin75)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +18\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin76)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +20\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin77)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +21\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin78)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +22\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin79)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +23\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin80)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +24\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin81)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +25\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin82)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Leva o item direto ao\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "nível de Aging +26\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin09)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Deixa o personagem inchado e\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "aumenta 15% do poder de ATQ\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin12) || pItem->CODE == (sinBI1 | sin14) || pItem->CODE == (sinBI1 | sin78)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta 20% na chance de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "drops de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin13) || pItem->CODE == (sinBI1 | sin15)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 30% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin19) || pItem->CODE == (sinBI1 | sin20) || pItem->CODE == (sinBI1 | sin81)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Converte % do dano em HP\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin21) || pItem->CODE == (sinBI1 | sin22) || pItem->CODE == (sinBI1 | sin82)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Converte % do dano em MP\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin56) || pItem->CODE == (sinBI1 | sin57) || pItem->CODE == (sinBI1 | sin58)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Converte % do dano em RES\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin24) || pItem->CODE == (sinBI1 | sin25) || pItem->CODE == (sinBI1 | sin79)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 50% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin28) || pItem->CODE == (sinBI1 | sin29) || pItem->CODE == (sinBI1 | sin83)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Reduz o uso de MP em 30%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin32) || pItem->CODE == (sinBI1 | sin33) || 
		pItem->CODE == (sinBI1 | sin34) || pItem->CODE == (sinBI1 | sin51) || pItem->CODE == (sinBI1 | sin77)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca uma Fênix para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ajudar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Bônus de +20% na Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "e +50% na chance de drop\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "de todos os monstros\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin43) || pItem->CODE == (sinBI1 | sin44) || pItem->CODE == (sinBI1 | sin50) || pItem->CODE == (sinBI1 | sin80)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 100% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}



	if (pItem->CODE == (sinBI2 | sin01) || pItem->CODE == (sinBI2 | sin02) || pItem->CODE == (sinBI2 | sin03) || pItem->CODE == (sinBI2 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta 20% na chanche de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "drops de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Aumenta em 10% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinBI2 | sin05) || pItem->CODE == (sinBI2 | sin06) || pItem->CODE == (sinBI2 | sin07) || pItem->CODE == (sinBI2 | sin08)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta 30% na chanche de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "drops de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 20% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinBI2 | sin09) || pItem->CODE == (sinBI2 | sin10) || pItem->CODE == (sinBI2 | sin11) || pItem->CODE == (sinBI2 | sin12)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta 40% na chanche de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "drops de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 30% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinBI2 | sin23) || pItem->CODE == (sinBI2 | sin24) || pItem->CODE == (sinBI2 | sin25)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta 20% na chance de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "drops de um monstro\r");	
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 40% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin26) || pItem->CODE == (sinBI2 | sin27) || pItem->CODE == (sinBI2 | sin28)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Reduz o uso de MP em 10%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 10% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinBI2 | sin29) || pItem->CODE == (sinBI2 | sin30) || pItem->CODE == (sinBI2 | sin31)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Reduz o uso de MP em 20%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 20% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinBI2 | sin32) || pItem->CODE == (sinBI2 | sin33) || pItem->CODE == (sinBI2 | sin34)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Reduz o uso de MP em 30%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 30% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if (pItem->CODE == (sinBI2 | sin35) || pItem->CODE == (sinBI2 | sin36) || pItem->CODE == (sinBI2 | sin37)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Reduz o uso de MP em 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta em 40% a Exp\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "adquirida de um monstro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin52) || pItem->CODE == (sinBI1 | sin65) ||
		pItem->CODE == (sinBI1 | sin69) || pItem->CODE == (sinBI1 | sin73))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um pequeno dragão\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "com o poder de fogo para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "ajudar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin53) || pItem->CODE == (sinBI1 | sin66) ||
		pItem->CODE == (sinBI1 | sin70) || pItem->CODE == (sinBI1 | sin74))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um pequeno dragão\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "com o poder de gelo para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "ajudar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin54) || pItem->CODE == (sinBI1 | sin67) ||
		pItem->CODE == (sinBI1 | sin71) || pItem->CODE == (sinBI1 | sin75))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um pequeno dragão\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "com o poder de raio para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "ajudar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin55) || pItem->CODE == (sinBI1 | sin68) ||
		pItem->CODE == (sinBI1 | sin72) || pItem->CODE == (sinBI1 | sin76))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Invoca um pequeno dragão\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "com o poder de cura para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "ajudar nas batalhas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin84)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta +50 no peso total\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "do personagem permanente\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Limite de uso: 5 vezes\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin26) || pItem->CODE == (sinBI1 | sin27) ||
		pItem->CODE == (sinBI1 | sin30) || pItem->CODE == (sinBI1 | sin31)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta temporariamente\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "o peso do personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin86) || pItem->CODE == (sinBI1 | sin87) || pItem->CODE == (sinBI1 | sin88)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Converte % do dano em HP\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin60) || pItem->CODE == (sinBI2 | sin61) || pItem->CODE == (sinBI2 | sin62)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a regeneração de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "HP em +15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin63) || pItem->CODE == (sinBI2 | sin64) || pItem->CODE == (sinBI2 | sin65)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a regeneração de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "MP em +15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI2 | sin66) || pItem->CODE == (sinBI2 | sin67) || pItem->CODE == (sinBI2 | sin68)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta a regeneração de\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "RES em +15%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI1 | sin91) || pItem->CODE == (sinBI1 | sin92)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Reduz o uso de STM em 30%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin32) || pItem->CODE == (sinBI3 | sin33) || pItem->CODE == (sinBI3 | sin34)
		|| pItem->CODE == (sinBI3 | sin35))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Adicional Damage +5%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
	}

	if (pItem->CODE == (sinPR1 | sin01) || pItem->CODE == (sinPR1 | sin02) || pItem->CODE == (sinPR1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao fundir 3\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "fragmentos,pode-se\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "evoluir para um Cristal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR2 | sin01) || pItem->CODE == (sinPR2 | sin02) || pItem->CODE == (sinPR2 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 3\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cristais,pode-se\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "evoluir por uma Runa\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	/*if (pItem->CODE == (sinPR3 | sin01) || pItem->CODE == (sinPR3 | sin02) || pItem->CODE == (sinPR3 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 2\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "almas de cada dragão\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "pode-se craftar o\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cristal dos Dragões\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}*/

	if (pItem->CODE == (sinPR3 | sin15)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da foice do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Babel , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Babel\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin16)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da Juba do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Furia , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Babel\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin17)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas do Elmo do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Valento , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Valento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin18)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da Chifre do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Kelvezu , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin19)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da Mascara do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Mokova , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Mokova\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin20)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas do Vestido do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Shy , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Shy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin21)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas das Vestes do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Tulla , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Tulla\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin22)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da Espada do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Draxos , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin23)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da Aeronave do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Greedy , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin24)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas do Tridente do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Yagditha , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Yagditha\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin25)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "runas da Asa do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Midranda , pode-se tentar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Craftar a Reliquia do Midranda\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance : 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	

	if (pItem->CODE == (sinWR1 | sin12)) {

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. de Foice do Babel\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Foice do Babel\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinWR1 | sin01)) {

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x Pétalas de Sakura\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 15.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria o Elixir Divino\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	

	}

	if (pItem->CODE == (sinDR1 | sin10)) {

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "2x Almas do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "2x Almas do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "2x Almas do Aragonian\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 15.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria o Cristal dos Dragões\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


	}

	if (pItem->CODE == (sinWR1 | sin23)) {
		
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Ferreiro - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Lenhador - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Mineirador - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Artesão - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 300.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 25%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria o Item :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Anel Thorn\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinWR1 | sin24)) {

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Ferreiro - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Lenhador - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Mineirador - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Artesão - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 300.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 30%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria o Item :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Amuleto Thorn\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinWR1 | sin25)) {

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Ferreiro - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Lenhador - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Mineirador - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa do Artesão - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 500.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 35%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Linha Mortal 123\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinWR1 | sin13)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. de Juba do Furia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Juba do Furia\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin14)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. de Elmo do Valento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Elmo do Valento\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin15)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. de Chifres do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Chifres do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin16)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. da Mascara do Mokova\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Mascara do Mokova\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin17)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. do Vestido do Shy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Vestido do Shy \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin18)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. da Vestes do Tulla\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Vestes do Tulla\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin19)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. da Espada do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Espada do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin20)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. da Aeronave do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Aeronave do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin21)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. do Tridente do Yagditha\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Tridente do Yagditha\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin22)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "6x R. da Asa do Midranda\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 50.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 40%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria a Reliquia :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " - Asa do Midranda\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin02) || pItem->CODE == (sinDR1 | sin02)) {
		
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa de Ouro\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa de Topázio\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Runa de Safira\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 2.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		
		
	}

	if (pItem->CODE == (sinWR1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "3x Fragmentos Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Aragonian\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 300.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Machado - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Garra - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Martelo - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Cajado - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Foice - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Arco - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Espada - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Lança - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Escudo - Skin Corvinal\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "3x Fragmentos Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Aragonian\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 300.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Machado - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Garra - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Martelo - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Cajado - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Foice - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Arco - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Espada - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Lança - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Escudo - Skin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin52)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Caixa de Presente Dragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Receberá 1x Traje Dragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "o traje virá de acordo \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "com a sua Classe! \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinWR1 | sin06)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "3x Fragmentos Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Kelvezu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Aragonian\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 300.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Machado - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Garra - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Martelo - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Cajado - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Foice - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Arco - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Espada - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Lança - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Escudo - Skin Frost\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	

	if (pItem->CODE == (sinDR1 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Metal Fundido \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Pedra Mitologica\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Cristal Fundido\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Múmia Real \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia do Billy \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Lena \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Chave Secreta - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinDR1 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Reliquia do Kelvezu  \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Reliquia do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Reliquia do Aragonian \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Múmia Real \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia do Billy \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Lena \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Chave Secreta - III\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinDR1 | sin05)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Pétala de Sakura  \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Ovo de Pascoa - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Ovo de Pascoa - II \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Ovo Raro de Lagarto \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Múmia Real \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia do Billy \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Chave Secreta - IV\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinDR1 | sin06)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Kelvezu   \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Aragonian \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Lena \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia da Múmia Real \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Essencia do Billy \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Chave Secreta - V\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinDR1 | sin07)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ingredientes da Receita:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Kelvezu   \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Eragon\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Alma do Aragonian \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Sopa Sagrada \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Elixir Sagrado \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Elixir de Mel \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 150.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Chave Secreta - VI\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinDR1 | sin08)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Báu trancado!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Chave Secreta - I   \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Chave Secreta - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Chave Secreta - III \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Chave Secreta - IV \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Chave Secreta - V \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "1x Chave Secreta - VI \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 400.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Sucesso: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria todas as skins Zeus \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "As skins virão de acordo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "com sua classe!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR1 | sin15) || pItem->CODE == (sinPR1 | sin16) || pItem->CODE == (sinPR1 | sin17) || pItem->CODE == (sinPR1 | sin18) || pItem->CODE == (sinPR1 | sin19) || pItem->CODE == (sinPR1 | sin20)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Chave usada para abrir\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "o baú de skin Zeus   \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		
	}
	


	if (pItem->CODE == (sinWR1 | sin09)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Bau Premium:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Para desbloquear o bau\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "recupere os 6 ovos roubados\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "do Bunny,derrotando o Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ancião Jack!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - III\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - IV\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - V\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - VI\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Gold: 100.000.000\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Chance de Abrir: 100%\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Cria os Itens :\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Sheltom do Jack\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, " Brinco do Jack\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin41)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de armadura,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin42)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Roupão,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin43)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Foice,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin44)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Arco,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin45)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Machado,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin46)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Garra,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin47)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Martelo,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin48)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Lança,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin49)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Espada,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin50)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Cajado,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin51)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obtenha uma skin aleatoria\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "de Escudo,pode-se obter\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "skin Boss!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin02)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Pacote de ovos roubados\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "do coelho Bunny\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - III\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - IV\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - V\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Ovo de Pascoa - VI\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	
		
	}

	if (pItem->CODE == (sinBI3 | sin22)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Sistema Vip\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "Duração 30 Dias!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


	}



	/*if (((sInfo.CODE & sinITEM_MASK2) == sinDR1)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item usado no\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "processo de Criação\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}*/

	if (pItem->CODE == (sinBI2 | sin83)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ressuscita o personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	/*if (pItem->CODE == (sinBI2 | sin98)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Aumenta +1 nível do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "personagem ao ser usado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}*/

	if (pItem->CODE == (sinBI3 | sin26)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Prêmio para quem sobreviveu\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao Hell's Gate.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Premios Disponiveis:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pedras do Age\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2 Ordos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2 Gemmas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinBI3 | sin30)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		

		lstrcpy(szTemp, "Premios Disponiveis:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		

		lstrcpy(szTemp, "4x Gemma\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "4x Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2x Veritas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "Pedra do Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Hiper Pedra do Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Super Pedra do Aging\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "3x Vale Coin Esmeralda\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "3x Vale Coin Ametista\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "2x Vale Coin Safira\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2x Vale Coin Dourado\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Poção Cabeção\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2x Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Caixa de Skins\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


	}

	if (pItem->CODE == (sinBI3 | sin03)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Runas para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "criação de Craft do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Anel Thorn.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Ferreiro - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Lenhador - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Mineirador - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Artesão - I\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "1x Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinBI3 | sin04)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Runas para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "criação de Craft do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Amuleto Thorn.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Ferreiro - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Lenhador - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Mineirador - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Artesão - II\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "1x Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin05)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Runas para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "criação de Craft do\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Linha de Item Mortal.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Ferreiro - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Lenhador - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Mineirador - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Runa do Artesão - Aprimorada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "1x Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin06)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de fragmentos para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "criação de Craft da\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Luva Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "6x Fragmento do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin07)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de fragmentos para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "criação de Craft da\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Bota Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "6x Fragmento do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1x Barra de Diamante\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	

	

	if (pItem->CODE == (sinBI3 | sin08)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Level para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a evolução do Personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Level 125 - 130\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "5x Vale Level 125-130\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ATENÇÃO:Deixe 5 slots abertos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


	}

	if (pItem->CODE == (sinBI3 | sin38)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Itens\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "para iniciantes!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin39)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Itens \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "para char Full\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Esta caixa contém:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Item de ataque Mortal  +26\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "Armadura Mortal +26\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Escudo/Orb Mortal +26\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "Botas Draxos Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Luva do Greedy Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Bracelete Midranda Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2x Brinco do Jack Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Shelton do Jack Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2x Anel Thorn Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Amuleto Thorn Mix Purus\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Traje Exclusivo de Halloween\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Vip de 30D\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Lvl 125-140\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Todas as reliquias\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "As reliquias serão vinculadas \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao personagem após usar! \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Obs: Caso o personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ja tenha alguma das reliquias\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a que sobrar será enviada\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ao distribuidor!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if (pItem->CODE == (sinBI3 | sin09)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Level para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a evolução do Personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Level 130 - 135\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "5x Vale Level 130-135\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ATENÇÃO:Deixe 5 slots abertos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin10)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Level para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a evolução do Personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Level 135 - 140\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "5x Vale Level 135-140\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ATENÇÃO:Deixe 5 slots abertos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin11)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Level para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a evolução do Personagem\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Level 125 - 140\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "5x Vale Level 125-130\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "5x Vale Level 130-135\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		lstrcpy(szTemp, "5x Vale Level 135-140\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ATENÇÃO:Deixe 15 slots abertos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin29)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao utilizar o Vip\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "o personagem terá os\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "benefícios Vip por\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "30 Dias!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}



		

	if (pItem->CODE == (sinBI3 | sin12)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de sheltons para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a realização do processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "de Aging do nível +20.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "02 Celestos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "02 Mirages\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "02 Infernas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "02 Enigmas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "02 Bellums\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "02 Ordos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Os Sheltons podem vir com\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Especialização aleatória\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ou sem Especialização.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin13)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Caixa de itens premiuns Open-beta\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin24)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Caixa contendo 1\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "fragmento de cada Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin14)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de premiuns 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Olho mágico 20% 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Poção de exp. 30% 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Presa de Vampiro 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Drena Almas 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Poç. Redt. de MP 30% 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Poç. Redt. de RES 30% 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Fênix 12h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin15)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de premiuns 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Olho mágico 20% 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Poção de exp. 50% 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Presa de Vampiro 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Drena Almas 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Poç. Redt. de MP 30% 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Poç. Redt. de RES 30% 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Fênix 24h\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin16)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Recompensa da quest 103\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin17)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Use para ganhar \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "4 coins\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin18)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Use para ganhar \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "3 coins\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin19)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Use para ganhar \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2 coins\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin33)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6 Crâneos \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "de lagarto,pode-se\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "craftar a Sopa Sagrada!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinPR3 | sin32)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Ao juntar 6 Pétalas \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "de Sakura,pode-se\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "craftar o Elixir Divino!\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}



	if (pItem->CODE == (sinBI3 | sin20)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Use para ganhar \r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 coin\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin21)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de sheltons para\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "a realização do processo\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "de MIX Bellum.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "05 Bellums\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "04 Enigmas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "03 Infernas\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Os Sheltons podem vir com\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Especialização aleatória\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ou sem Especialização.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin31)) {
        lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Set Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Bracelete Midranda\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Luva do Greedy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Bota do Draxos\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Os Itens podem vir com\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Especialização aleatória\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ou sem Especialização.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin36)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Acessorios Boss\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Colar do Tulla\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2 Anéis do Shy\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Os Itens podem vir com\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Especialização aleatória\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ou sem Especialização.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->CODE == (sinBI3 | sin37)) {
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Pacote de Brincos e Sheltom\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "O Pacote possui:\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "2 Brincos do Jack\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "1 Sheltom do Jack\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;



		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Os Itens podem vir com\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Especialização aleatória\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "ou sem Especialização.\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if(pItem->CODE == (sinGP1 | sin10) || pItem->CODE == (sinGP1 | sin22))
	{
		strcpy_s(szTemp, ClanCristalName);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		for(cnt = 0; cnt < 10; cnt++)
		{
			if(!MixItemLine[cnt])
			{
				MixItemLine[cnt] = ItemInfoCol;
				break;
			}
		}
	}

	int len = lstrlen(pItem->sItemInfo.ItemName);
	char szLinkName[24];
	if (pItem->CODE == (sinEC1 | sin05))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Use para se teleportar\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "para outro membro do clan\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		if (pItem->sItemInfo.ItemName[len + 1] != NULL) {

			lstrcat(szInfoBuff, "\r");
			lstrcat(szInfoBuff2, "\r");
			ItemInfoCol++;

			lstrcpy(szLinkName, &pItem->sItemInfo.ItemName[len + 1]);
			lstrcpy(szTemp, szLinkName);
			lstrcat(szInfoBuff, DesLinkCore);
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff, szTemp2);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			for (cnt = 0; cnt < 10; cnt++)
			{
				if (!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}

			}
		}
	}

	int len2 = lstrlen(pItem->sItemInfo.ItemName);
	iItemNome = 0;
	if (pItem->CODE == (sinEC1 | sin08))
	{
		lstrcpy(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		lstrcpy(szTemp, "Teleporta-se a outro player\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcpy(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		if (pItem->sItemInfo.ItemName[len2 + 1] != NULL) {

			lstrcat(szInfoBuff, "\r");
			lstrcat(szInfoBuff2, "\r");
			ItemInfoCol++;

			lstrcat(szInfoBuff, DesLinkCore);
			lstrcpy(szTemp, &pItem->sItemInfo.ItemName[len2 + 1]);
			lstrcat(szInfoBuff, szTemp);
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff, szTemp2);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			iItemNome = ItemInfoCol;

			/*for (cnt = 0; cnt < 10; cnt++)
			{
				if (!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}

			}*/
		}
	}

	//if(sInfo.ItemKindCode == 1) // Se esse itemKindCode for 1 é pq o item é mixado
	//{
	//	/*lstrcat(szInfoBuff, "Item Mixado\r");
	//	lstrcat(szInfoBuff2, "\r");
	//	ItemInfoCol++;*/
	//	//lstrcat(szInfoBuff, "\r");
	//	//lstrcat(szInfoBuff2, "\r");
	//	//ItemInfoCol++;
	//}

	lstrcpy(szTemp, "\r");
	lstrcat(szInfoBuff, szTemp);
	lstrcpy(szTemp2, "\r");
	lstrcat(szInfoBuff2, szTemp2);
	ItemInfoCol++;

	if(sInfo.Damage[0] || sInfo.Damage[1])
	{
		strcpy_s(szTemp, sinAbilityName[0]);
		wsprintf(szTemp2, "%d-%d\r", sInfo.Damage[0], sInfo.Damage[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_DAMAGE_MIN) != 0 ||
			(sInfo.ItemKindMask & SIN_ADD_DAMAGE_MAX) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}

			}
		}

		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinWA1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWC1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWH1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWP1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS2 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWT1)

				AgingItemLine[AgingCnt++] = ItemInfoCol;

		}

	}

	if(sInfo.Attack_Speed)
	{
		strcpy_s(szTemp, sinAbilityName[1]);
		if(CheckQuestItemDownFlag && sInfo.ItemKindCode == ITEM_KIND_QUEST_WEAPON)
		{
			wsprintf(szTemp2, "%d\r", sInfo.Attack_Speed - 2);
			RedLine[9] = ItemInfoCol + 1;
		}
		else
		{
			wsprintf(szTemp2, "%d\r", sInfo.Attack_Speed);
		}
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_ATTACK_SPEED) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}

			}
		}

	}

	if(sInfo.Shooting_Range)
	{
		strcpy_s(szTemp, sinAbilityName[2]);
		wsprintf(szTemp2, "%d\r", sInfo.Shooting_Range);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;





	}
	if(sInfo.Critical_Hit)
	{
		strcpy_s(szTemp, sinAbilityName[3]);
		wsprintf(szTemp2, "%d%s\r", sInfo.Critical_Hit, "%");
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_CRITICAL) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}

		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinWC1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWP1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWT1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS2)
				AgingItemLine[AgingCnt++] = ItemInfoCol;

		}
	}


	if(sInfo.Defence)
	{
		strcpy_s(szTemp, sinAbilityName[4]);
		wsprintf(szTemp2, "%d\r", sInfo.Defence);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_DEFENCE) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}


		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinOM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA2 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA3 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA4 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDB1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDG1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinOA2)
			{
				AgingItemLine[AgingCnt++] = ItemInfoCol;
			}

		}

	}

	if(sInfo.Attack_Rating)
	{
		strcpy_s(szTemp, sinAbilityName[5]);
		wsprintf(szTemp2, "%d\r", sInfo.Attack_Rating);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_ATTACK_RATE) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}

		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinWA1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWC1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWH1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWP1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS2 ||
				(sInfo.CODE & sinITEM_MASK2) == sinOA2)
			{
				AgingItemLine[AgingCnt++] = ItemInfoCol;
			}
		}
	}

	if(sInfo.fAbsorb)
	{

		sinAbsorb = (int)(GetItemAbsorb(&sInfo)*10.001f);
		sinRightSpot = sinAbsorb % 10;
		sinLeftSpot = (sinAbsorb - sinRightSpot) / 10;
		strcpy_s(szTemp, sinAbilityName[6]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_ABSORB) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}

		}
		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinOM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDS1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA2 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA3 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA4 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDB1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDG1)
			{
				AgingItemLine[AgingCnt++] = ItemInfoCol;
			}
		}
	}

	if(sInfo.fBlock_Rating)
	{
		BlockRate = (int)(sInfo.fBlock_Rating);
		strcpy_s(szTemp, sinAbilityName[7]);
		wsprintf(szTemp2, "%d%s\r", BlockRate, "%");
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		if((sInfo.ItemKindMask & SIN_ADD_BLOCK_RATE) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}

			}
		}


		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinDS1)
				AgingItemLine[AgingCnt++] = ItemInfoCol;

		}


	}


	if(sInfo.fSpeed)
	{
		sinSpeed = (int)(sInfo.fSpeed *10.001f);
		sinRightSpot = sinSpeed % 10;
		sinLeftSpot = (sinSpeed - sinRightSpot) / 10;
		strcpy_s(szTemp, sinAbilityName[8]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_MOVE_SPEED) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}

		}

	}

	if(sInfo.Durability[0] || sInfo.Durability[1])
	{
		strcpy_s(szTemp, sinAbilityName[9]);
		wsprintf(szTemp2, "%d/%d\r", sInfo.Durability[0], sInfo.Durability[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinWA1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWC1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWH1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS2 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWT1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDS1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinOM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA2 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA3 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDA4 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDB1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinDG1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinOA2)
			{
				AgingItemLine[AgingCnt++] = ItemInfoCol;
			}

		}

	}


	if(sInfo.Mana[0] || sInfo.Mana[1])
	{
		strcpy_s(szTemp, sinAbilityName[10]);
		wsprintf(szTemp2, "%d-%d\r", sInfo.Mana[0], sInfo.Mana[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.Life[0] || sInfo.Life[1])
	{
		strcpy_s(szTemp, sinAbilityName[11]);
		wsprintf(szTemp2, "%d-%d\r", sInfo.Life[0], sInfo.Life[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.Stamina[0] || sInfo.Stamina[1])
	{
		strcpy_s(szTemp, sinAbilityName[12]);
		wsprintf(szTemp2, "%d-%d\r", sInfo.Stamina[0], sInfo.Stamina[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}


	if(sInfo.Resistance[0])
	{
		strcpy_s(szTemp, sinAbilityName[13]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[0]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_BIO) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}
	}
	if(sInfo.Resistance[1])
	{
		strcpy_s(szTemp, sinAbilityName[14]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.Resistance[2])
	{
		strcpy_s(szTemp, sinAbilityName[15]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[2]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_FIRE) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}

		}

	}

	if(sInfo.Resistance[3])
	{
		strcpy_s(szTemp, sinAbilityName[16]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[3]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_ICE) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}
	}
	if(sInfo.Resistance[4])
	{
		strcpy_s(szTemp, sinAbilityName[17]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[4]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_LIGHTNING) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}
	}
	if(sInfo.Resistance[5])
	{
		strcpy_s(szTemp, sinAbilityName[18]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[5]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_POISON) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}
	}
	if(sInfo.Resistance[6])
	{
		strcpy_s(szTemp, sinAbilityName[19]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[6]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.Resistance[7])
	{
		strcpy_s(szTemp, sinAbilityName[20]);
		wsprintf(szTemp2, "%d\r", sInfo.Resistance[7]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.fLife_Regen && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		sinRegen = (int)(sInfo.fLife_Regen*10.001f);
		sinRightSpot = sinRegen % 10;
		sinLeftSpot = (sinRegen - sinRightSpot) / 10;
		strcpy_s(szTemp, sinAbilityName[21]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_LIFEREGEN) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}

	}

	if(sInfo.fMana_Regen && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		sinRegen = (int)(sInfo.fMana_Regen*10.001f);
		sinRightSpot = sinRegen % 10;
		sinLeftSpot = (sinRegen - sinRightSpot) / 10;
		strcpy_s(szTemp, sinAbilityName[22]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		if((sInfo.ItemKindMask & SIN_ADD_MANAREGEN) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}

	}

	if(sInfo.fStamina_Regen && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		sinRegen = (int)(sInfo.fStamina_Regen*10.001f);
		sinRightSpot = sinRegen % 10;
		sinLeftSpot = (sinRegen - sinRightSpot) / 10;
		strcpy_s(szTemp, sinAbilityName[23]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_STAMINAREGEN) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}

	}
	int AddState;
	if(sInfo.fIncrease_Life)
	{
		AddState = (int)sInfo.fIncrease_Life;
		strcpy_s(szTemp, sinAbilityName[24]);
		wsprintf(szTemp2, "%d\r", AddState);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_LIFE) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}
	}
	if(sInfo.fIncrease_Mana)
	{
		AddState = (int)sInfo.fIncrease_Mana;
		strcpy_s(szTemp, sinAbilityName[25]);
		wsprintf(szTemp2, "%d\r", AddState);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_MANA) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}


		if(sInfo.ItemAgingNum[0])
		{
			if((sInfo.CODE & sinITEM_MASK2) == sinWM1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWS1 ||
				(sInfo.CODE & sinITEM_MASK2) == sinWT1)
			{
				AgingItemLine[AgingCnt++] = ItemInfoCol;
			}

		}

	}
	if(sInfo.fIncrease_Stamina)
	{
		AddState = (int)sInfo.fIncrease_Stamina;
		strcpy_s(szTemp, sinAbilityName[26]);
		wsprintf(szTemp2, "%d\r", AddState);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		if((sInfo.ItemKindMask & SIN_ADD_STAMINA) != 0)
		{
			for(cnt = 0; cnt < 10; cnt++)
			{
				if(!MixItemLine[cnt])
				{
					MixItemLine[cnt] = ItemInfoCol;
					break;
				}
			}
		}

	}
	if(sInfo.Potion_Space)
	{
		strcpy_s(szTemp, sinAbilityName[27]);
		wsprintf(szTemp2, "%d\r", sInfo.Potion_Space);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	ItemBossLine = 0;
	Efect1Line = 0;
	Efect2Line = 0;

	if (pItem->CODE == (sinOR1 | sin25) || pItem->CODE == (sinOA1 | sin25))
	{
		lstrcpy(szTemp2, "  \r");
		lstrcat(szInfoBuff, szTemp2);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Set Boss #1\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		ItemBossLine = ItemInfoCol;

		wsprintf(szTemp, "Anel do Valento (%d/2)\r", LValRing + RValRing);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Ring1 = ItemInfoCol;

		wsprintf(szTemp, "Colar do Kelvezu (%d/1)\r", KelAmulet);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Amulet1 = ItemInfoCol;

		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		wsprintf(szTemp, "Set Bônus #1\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect1Line = ItemInfoCol;

		wsprintf(szTemp, "2 - %d Defesa\r", SetBoss1Bonus1);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect1Line2 = ItemInfoCol;

		wsprintf(szTemp, "3 - %d Vida\r", SetBoss1Bonus2);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect1Line3 = ItemInfoCol;
	}

	if (pItem->CODE == (sinOR1 | sin26) || pItem->CODE == (sinOA1 | sin26))
	{
		lstrcpy(szTemp2, "  \r");
		lstrcat(szInfoBuff, szTemp2);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Set Boss #2\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		ItemBossLine = ItemInfoCol;

		wsprintf(szTemp, "Anel do Shy (%d/2)\r", LShyRing + RShyRing);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Ring2 = ItemInfoCol;

		wsprintf(szTemp, "Colar do Tulla (%d/1)\r", TullaAmulet);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Amulet2 = ItemInfoCol;

		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		wsprintf(szTemp, "Set Bônus #2\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect2Line = ItemInfoCol;

		wsprintf(szTemp, "2 - %d Defesa\r", SetBoss2Bonus1);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect2Line2 = ItemInfoCol;

		wsprintf(szTemp, "3 - %d Vida\r", SetBoss2Bonus2);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect2Line3 = ItemInfoCol;
	}


	if (pItem->CODE == (sinOR2 | sin01) || pItem->CODE == (sinOA1 | sin29))
	{
		lstrcpy(szTemp2, "  \r");
		lstrcat(szInfoBuff, szTemp2);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Set Boss Thorn\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		ItemBossLine = ItemInfoCol;

		wsprintf(szTemp, "Anel do Thorn (%d/2)\r", LThornRing + RThornRing);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Ring3 = ItemInfoCol;

		wsprintf(szTemp, "Colar do Thorn (%d/1)\r", ThornAmulet);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Amulet3 = ItemInfoCol;

		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		wsprintf(szTemp, "Set Bônus #3\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect3Line = ItemInfoCol;

		wsprintf(szTemp, "2 - %d Defesa\r", SetBoss3Bonus1);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect3Line2 = ItemInfoCol;

		wsprintf(szTemp, "3 - %d Vida\r", SetBoss3Bonus2);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect3Line3 = ItemInfoCol;
	}


	if (pItem->CODE == (sinDB1 | sin40) || pItem->CODE == (sinDG1 | sin40) || pItem->CODE == (sinOA2 | sin43))
	{
		lstrcpy(szTemp2, "  \r");
		lstrcat(szInfoBuff, szTemp2);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Set Boss Aldritch\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		ItemBossLine = ItemInfoCol;

		wsprintf(szTemp, "Luva+Bota do Thorn (%d/2)\r", BootAldritch + LuvaAldritch);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Ring4 = ItemInfoCol;

		wsprintf(szTemp, "Bracelete do Thorn (%d/1)\r", BraceAldritch);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Amulet4 = ItemInfoCol;

		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		wsprintf(szTemp, "Set Bônus #4\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect4Line = ItemInfoCol;

		wsprintf(szTemp, "2 - %d Defesa\r", SetBoss4Bonus1);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect4Line2 = ItemInfoCol;

		wsprintf(szTemp, "3 - %d Vida\r", SetBoss4Bonus2);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		Efect4Line3 = ItemInfoCol;
	}
	lstrcpy(szTemp2, "  \r");
	lstrcat(szInfoBuff, szTemp2);
	lstrcat(szInfoBuff2, szTemp2);
	ItemInfoCol++;

	if((sInfo.CODE & sinITEM_MASK2) == sinFO1)
	{
		for(int i = 0; i < 14; i++)
		{
			if((pItem->CODE&sinITEM_MASK3) == SheltomCode2[i])
			{
				strcpy_s(szTemp, sinAddDamageItem);
				wsprintf(szTemp2, "%d\r", ForceOrbDamage[i]);
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;

				if(i > 5 && i < 10)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 10, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if(i == 10)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 15, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if(i == 11)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 20, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if (i == 12)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 20, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if (i == 13)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 25, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if (i == 14)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 30, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}

				strcpy_s(szTemp, "Duração: \r");
				wsprintf(szTemp2, "%02d:%02d:%02d\r", (ForceOrbUseTime[i] / 60 / 60) % 24, (ForceOrbUseTime[i] / 60) % 60, (ForceOrbUseTime[i]) % 60);
				//wsprintf(szTemp2, "%d%s\r", ForceOrbUseTime[i], SecName);
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;
				break;
			}
			else if((pItem->CODE&sinITEM_MASK3) == MagicSheltomCode[i])
			{
				strcpy_s(szTemp, sinAddDamageItem);
				wsprintf(szTemp2, "%d\r", MagicForceOrbDamage[i]);
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;


				if(i > 5 && i < 10)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 10, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if(i == 10)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 15, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}
				else if(i == 11)
				{
					strcpy_s(szTemp, AddPercentDamage3);
					wsprintf(szTemp2, "%d%s\r", 20, "%");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
				}

				strcpy_s(szTemp, "Duração: \r");
				wsprintf(szTemp2, "%02d:%02d:%02d\r", (MagicForceOrbUseTime[i] / 60 / 60) % 24, (MagicForceOrbUseTime[i] / 60) % 60, (MagicForceOrbUseTime[i]) % 60);
				/*wsprintf(szTemp2, "%d%s\r", MagicForceOrbUseTime[i], SecName);*/
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;
				break;
			}
			else if((pItem->CODE&sinITEM_MASK3) == BillingMagicSheltomCode[i])
			{

				strcpy_s(szTemp, AddPercentDamage3);
				wsprintf(szTemp2, "%d%s\r", 15, "%");
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;

				strcpy_s(szTemp, "Duração: \r");
				wsprintf(szTemp2, "%02d:%02d:%02d\r", (BillingMagicForceOrbUseTime[i] / 60 / 60) % 24, (BillingMagicForceOrbUseTime[i] / 60) % 60, (BillingMagicForceOrbUseTime[i]) % 60);
				/*wsprintf(szTemp2, "%d%s\r", BillingMagicForceOrbUseTime[i], SecName);*/
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;
				break;
			}
		}
	}



	if(pItem->sItemInfo.CODE == (sinDA1 | sin48) || pItem->sItemInfo.CODE == (sinDA2 | sin48))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 14) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60) ;

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}






	if(pItem->sItemInfo.CODE == (sinOR2 | sin06) || pItem->sItemInfo.CODE == (sinOR2 | sin07) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin08) || pItem->sItemInfo.CODE == (sinOR2 | sin09) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin10) || pItem->sItemInfo.CODE == (sinOR2 | sin11) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin12) || pItem->sItemInfo.CODE == (sinOR2 | sin13) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin14) || pItem->sItemInfo.CODE == (sinOR2 | sin15) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin16) || pItem->sItemInfo.CODE == (sinOR2 | sin17) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin18) || pItem->sItemInfo.CODE == (sinOR2 | sin19) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin20) || pItem->sItemInfo.CODE == (sinOR2 | sin21) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin22) || pItem->sItemInfo.CODE == (sinOR2 | sin23) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin24) || pItem->sItemInfo.CODE == (sinOR2 | sin25))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 5) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}


	if (pItem->sItemInfo.CODE == (sinCA1 | sin54) || pItem->sItemInfo.CODE == (sinCA1 | sin55) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin66) || pItem->sItemInfo.CODE == (sinCA1 | sin68) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin85) || pItem->sItemInfo.CODE == (sinCA1 | sin87) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin89) || pItem->sItemInfo.CODE == (sinCA1 | sin91) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin93) || pItem->sItemInfo.CODE == (sinCA1 | sin95) ||
		/*pItem->sItemInfo.CODE == (sinCA2 | sin32) || pItem->sItemInfo.CODE == (sinCA2 | sin34) ||*/
		pItem->sItemInfo.CODE == (sinCA2 | sin35) || pItem->sItemInfo.CODE == (sinCA2 | sin37) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin43) || pItem->sItemInfo.CODE == (sinCA2 | sin45) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin54) || pItem->sItemInfo.CODE == (sinCA2 | sin55) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin66) || pItem->sItemInfo.CODE == (sinCA2 | sin68) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin85) || pItem->sItemInfo.CODE == (sinCA2 | sin87) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin89) || pItem->sItemInfo.CODE == (sinCA2 | sin91) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin93) || pItem->sItemInfo.CODE == (sinCA2 | sin95) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin01) || pItem->sItemInfo.CODE == (sinCA5 | sin02) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin03) || pItem->sItemInfo.CODE == (sinCA5 | sin05) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin07) || pItem->sItemInfo.CODE == (sinCA5 | sin08) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin09) || pItem->sItemInfo.CODE == (sinCA5 | sin11) ||
		//pItem->sItemInfo.CODE == (sinCA5 | sin15) || pItem->sItemInfo.CODE == (sinCA5 | sin16) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin17) || pItem->sItemInfo.CODE == (sinCA5 | sin19) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin21) || pItem->sItemInfo.CODE == (sinCA5 | sin23) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin25) || pItem->sItemInfo.CODE == (sinCA5 | sin27) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin31) || pItem->sItemInfo.CODE == (sinCA5 | sin33) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin35) || pItem->sItemInfo.CODE == (sinCA5 | sin37) ||
		/*pItem->sItemInfo.CODE == (sinCA5 | sin39) || pItem->sItemInfo.CODE == (sinCA5 | sin41) ||*/
		/*pItem->sItemInfo.CODE == (sinCA5 | sin43) pItem->sItemInfo.CODE == (sinCA5 | sin45)*/
		pItem->sItemInfo.CODE == (sinCA6 | sin01) || pItem->sItemInfo.CODE == (sinCA6 | sin02) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin03) || pItem->sItemInfo.CODE == (sinCA6 | sin05) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin07) || pItem->sItemInfo.CODE == (sinCA6 | sin08) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin09) || pItem->sItemInfo.CODE == (sinCA6 | sin11) || 
		//pItem->sItemInfo.CODE == (sinCA6 | sin15) || pItem->sItemInfo.CODE == (sinCA6 | sin16) || 
		pItem->sItemInfo.CODE == (sinCA6 | sin17) || pItem->sItemInfo.CODE == (sinCA6 | sin19) || 
		pItem->sItemInfo.CODE == (sinCA6 | sin21) || pItem->sItemInfo.CODE == (sinCA6 | sin23) || 
		pItem->sItemInfo.CODE == (sinCA6 | sin25) || pItem->sItemInfo.CODE == (sinCA6 | sin27) || 
		pItem->sItemInfo.CODE == (sinCA6 | sin31) || pItem->sItemInfo.CODE == (sinCA6 | sin33) || 
		pItem->sItemInfo.CODE == (sinCA6 | sin35) || pItem->sItemInfo.CODE == (sinCA6 | sin37)  )
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 1) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->sItemInfo.CODE == (sinCA1 | sin31) || pItem->sItemInfo.CODE == (sinCA1 | sin33) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin35) || pItem->sItemInfo.CODE == (sinCA1 | sin37)/* ||
		pItem->sItemInfo.CODE == (sinCA1 | sin43) || pItem->sItemInfo.CODE == (sinCA1 | sin45)*/)
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 8) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d\r", (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->sItemInfo.CODE == (sinCA1 | sin67) || pItem->sItemInfo.CODE == (sinCA1 | sin69) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin86) || pItem->sItemInfo.CODE == (sinCA1 | sin88) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin90) || pItem->sItemInfo.CODE == (sinCA1 | sin92) ||
		pItem->sItemInfo.CODE == (sinCA1 | sin94) || pItem->sItemInfo.CODE == (sinCA1 | sin96) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin67) || pItem->sItemInfo.CODE == (sinCA2 | sin69) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin86) || pItem->sItemInfo.CODE == (sinCA2 | sin88) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin90) || pItem->sItemInfo.CODE == (sinCA2 | sin92) ||
		pItem->sItemInfo.CODE == (sinCA2 | sin94) || pItem->sItemInfo.CODE == (sinCA2 | sin96) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin04) || pItem->sItemInfo.CODE == (sinCA5 | sin06) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin10) || pItem->sItemInfo.CODE == (sinCA5 | sin12) ||
		/*pItem->sItemInfo.CODE == (sinCA5 | sin18) || pItem->sItemInfo.CODE == (sinCA5 | sin20) ||*/
		pItem->sItemInfo.CODE == (sinCA5 | sin22) || pItem->sItemInfo.CODE == (sinCA5 | sin24) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin26) || pItem->sItemInfo.CODE == (sinCA5 | sin28) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin32) || pItem->sItemInfo.CODE == (sinCA5 | sin34) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin36) || pItem->sItemInfo.CODE == (sinCA5 | sin38) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin40) || pItem->sItemInfo.CODE == (sinCA5 | sin42) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin44) || pItem->sItemInfo.CODE == (sinCA5 | sin46) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin04) || pItem->sItemInfo.CODE == (sinCA6 | sin06) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin10) || pItem->sItemInfo.CODE == (sinCA6 | sin12) ||
		/*pItem->sItemInfo.CODE == (sinCA6 | sin18) || pItem->sItemInfo.CODE == (sinCA6 | sin20) ||*/
		pItem->sItemInfo.CODE == (sinCA6 | sin22) || pItem->sItemInfo.CODE == (sinCA6 | sin24) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin26) || pItem->sItemInfo.CODE == (sinCA6 | sin28) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin32) || pItem->sItemInfo.CODE == (sinCA6 | sin34) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin36) || pItem->sItemInfo.CODE == (sinCA6 | sin38) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin40) || pItem->sItemInfo.CODE == (sinCA6 | sin42) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin44) || pItem->sItemInfo.CODE == (sinCA6 | sin46))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 40) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->sItemInfo.CODE == (sinCA6 | sin47) || pItem->sItemInfo.CODE == (sinCA6 | sin48) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin47) || pItem->sItemInfo.CODE == (sinCA5 | sin48))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 2) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if(pItem->sItemInfo.CODE == (sinOR2 | sin27) || pItem->sItemInfo.CODE == (sinOA1 | sin32))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 3) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, " %02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}




	if(pItem->sItemInfo.CODE == (sinOR2 | sin28) || pItem->sItemInfo.CODE == (sinOA1 | sin33))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 7) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);



		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}




	if(pItem->sItemInfo.CODE == (sinOR2 | sin29) || pItem->sItemInfo.CODE == (sinOA1 | sin34))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else

			wsprintf(szTemp2, "%02d:%02d:%02d\r", (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}




	if(pItem->sItemInfo.CODE == (sinOR2 | sin30) || pItem->sItemInfo.CODE == (sinOA1 | sin35))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else

			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);


		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}




	if(pItem->sItemInfo.CODE == (sinOR2 | sin33) || pItem->sItemInfo.CODE == (sinOE1 | sin07))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 7) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);



		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}





	if(pItem->sItemInfo.CODE == (sinOA1 | sin36))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 7) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);

		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}





	if(pItem->sItemInfo.CODE == (sinOA1 | sin37))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 7) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);



		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}




	if(pItem->sItemInfo.CODE == (sinDB1 | sin33))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 1) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}


	if(pItem->sItemInfo.CODE == (sinDB1 | sin34))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}



	if(pItem->sItemInfo.CODE == (sinOA2 | sin33) || pItem->sItemInfo.CODE == (sinDS1 | sin32))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 1) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->sItemInfo.CODE == (sinOA1 | sin53) || pItem->sItemInfo.CODE == (sinOA1 | sin55) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin53) || pItem->sItemInfo.CODE == (sinOR2 | sin55) || pItem->sItemInfo.CODE == (sinOR2 | sin49))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 1) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}


	if(pItem->sItemInfo.CODE == (sinOA2 | sin34))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}



	if(pItem->sItemInfo.CODE == (sinOR2 | sin36) || pItem->sItemInfo.CODE == (sinOR2 | sin37) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin38) || pItem->sItemInfo.CODE == (sinOR2 | sin39) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin40))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 7) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);



		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}



	if(pItem->sItemInfo.CODE == (sinOA1 | sin39) || pItem->sItemInfo.CODE == (sinOA1 | sin40) ||
		pItem->sItemInfo.CODE == (sinOA1 | sin41) || pItem->sItemInfo.CODE == (sinOA1 | sin42))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 14) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);



		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}


	//TRAJES 14 DIA
	if( pItem->sItemInfo.CODE == (sinOR2 | sin34) || pItem->sItemInfo.CODE == (sinOR2 | sin35) ||
		pItem->sItemInfo.CODE == (sinOA1 | sin38) || pItem->sItemInfo.CODE == (sinOA1 | sin51) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin51) || pItem->sItemInfo.CODE == (sinOE1 | sin05) ||
		pItem->sItemInfo.CODE == (sinCA6 | sin43) || pItem->sItemInfo.CODE == (sinCA6 | sin45) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin43) ||
		pItem->sItemInfo.CODE == (sinCA5 | sin45) )
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 14) - (NowTime - pItem->sItemInfo.dwCreateTime);

		strcpy_s(szTemp, sinContinueTimeItem);

		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);



		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->sItemInfo.CODE == (sinOR2 | sin50) || pItem->sItemInfo.CODE == (sinOA1 | sin50) ||
		pItem->sItemInfo.CODE == (sinDS1 | sin33) || pItem->sItemInfo.CODE == (sinOR2 | sin54) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin56) || pItem->sItemInfo.CODE == (sinOA1 | sin54) || pItem->sItemInfo.CODE == (sinOA1 | sin56))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 7) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (pItem->sItemInfo.CODE == (sinOR2 | sin52) || pItem->sItemInfo.CODE == (sinOA1 | sin52)) 
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 30) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if (DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if(pItem->sItemInfo.CODE == (sinDA1 | sin31) || pItem->sItemInfo.CODE == (sinDA2 | sin31) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin33) || pItem->sItemInfo.CODE == (sinDA2 | sin33) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin35) || pItem->sItemInfo.CODE == (sinDA2 | sin35) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin37) || pItem->sItemInfo.CODE == (sinDA2 | sin37) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin39) || pItem->sItemInfo.CODE == (sinDA2 | sin39) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin41) || pItem->sItemInfo.CODE == (sinDA2 | sin41) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin43) || pItem->sItemInfo.CODE == (sinDA2 | sin43) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin45) || pItem->sItemInfo.CODE == (sinDA2 | sin45) ||
		pItem->sItemInfo.CODE == (sinDB1 | sin31) || pItem->sItemInfo.CODE == (sinOA2 | sin31) ||
		pItem->sItemInfo.CODE == (sinOR2 | sin31) || pItem->sItemInfo.CODE == (sinOR2 | sin32))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 1) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if( pItem->sItemInfo.CODE == (sinDA1 | sin32) || pItem->sItemInfo.CODE == (sinDA2 | sin32) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin34) || pItem->sItemInfo.CODE == (sinDA2 | sin34) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin36) || pItem->sItemInfo.CODE == (sinDA2 | sin36) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin38) || pItem->sItemInfo.CODE == (sinDA2 | sin38) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin40) || pItem->sItemInfo.CODE == (sinDA2 | sin40) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin42) || pItem->sItemInfo.CODE == (sinDA2 | sin42) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin44) || pItem->sItemInfo.CODE == (sinDA2 | sin44) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin46) || pItem->sItemInfo.CODE == (sinDA2 | sin46) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin54) || pItem->sItemInfo.CODE == (sinDA2 | sin54) ||
		pItem->sItemInfo.CODE == (sinDA1 | sin55) || pItem->sItemInfo.CODE == (sinDA2 | sin55) ||
		pItem->sItemInfo.CODE == (sinDB1 | sin32) || pItem->sItemInfo.CODE == (sinOA2 | sin32) ||
		pItem->sItemInfo.CODE == (sinSP1 | sin34) || pItem->sItemInfo.CODE == (sinBI2 | sin83))
	{
		DWORD NowTime = GetPlayTime_T();
		DWORD Time = (60 * 60 * 24 * 3) - (NowTime - pItem->sItemInfo.dwCreateTime);
		strcpy_s(szTemp, sinContinueTimeItem);
		if(DeleteEventItem_TimeOut(&pItem->sItemInfo) == TRUE)
			wsprintf(szTemp2, "%s\r", ExpireItem);
		else
			wsprintf(szTemp2, "%02d:%02d:%02d:%02d\r", (Time / 60 / 60) / 24, (Time / 60 / 60) % 24, (Time / 60) % 60, (Time) % 60);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	int i = 0;

	if((sInfo.CODE & sinITEM_MASK2) == sinSE1)
	{
		for(int i = 0; i < MAX_SEEL_COUNT; i++)
		{
			if(pItem->CODE == sReconItem[i].dwCODE)
			{
				strcpy_s(szTemp, sinAbilityName[28]);
				wsprintf(szTemp2, "%d-%d\r", sReconItem[i].iLevel[0], sReconItem[i].iLevel[1]);
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;
			}
		}
	}


	if((sInfo.CODE & sinITEM_MASK2) == sinBC1)
	{
		for(i = 0; i < 16; i++)
		{
			if((pItem->CODE&sinITEM_MASK3) == dwCastlItemCODE[i])
			{

				if(i == 5 || i == 6 || i == 7)
				{
					strcpy_s(szTemp, CastlItemInfo[5]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					strcpy_s(szTemp, CastlItemInfo2[5]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					wsprintf(szTemp, AttributeTower[3], 60);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					strcpy_s(szTemp, AttributeTower[i - 5]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
					RedLine[1] = ItemInfoCol;

					break;
				}
				else if(i > 7)
				{
					strcpy_s(szTemp, CastlItemInfo[6]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					strcpy_s(szTemp, CastlItemInfo2[6]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					wsprintf(szTemp, AttributeTower[3], 60);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					strcpy_s(szTemp, CharClassTarget[i - 8]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;
					RedLine[1] = ItemInfoCol;

					break;
				}
				else
				{
					strcpy_s(szTemp, CastlItemInfo[i]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					strcpy_s(szTemp, CastlItemInfo2[i]);
					wsprintf(szTemp2, "\r");
					lstrcat(szInfoBuff, szTemp);
					lstrcat(szInfoBuff2, szTemp2);
					ItemInfoCol++;

					if(i < 3)
					{

						wsprintf(szTemp, AttributeTower[3], 30);
						wsprintf(szTemp2, "\r");
						lstrcat(szInfoBuff, szTemp);
						lstrcat(szInfoBuff2, szTemp2);
						ItemInfoCol++;
					}
					break;
				}
			}
		}

	}


	if((sInfo.CODE & sinITEM_MASK2) == sinBC1)
	{
		for(i = 0; i < 9; i++)
		{
			if((pItem->CODE&sinITEM_MASK3) == dwBoosterItemCode[i])
			{
				int n = 0;
				/*strcpy_s(szTemp, BoosterItemInfo[m]);
				wsprintf(szTemp2, "\r");
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;

				strcpy_s(szTemp, BoosterItemInfo2[m]);
				wsprintf(szTemp2, "\r");
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;*/

				if(i == 0 || i == 3 || i == 6) n = 0;
				if(i == 1 || i == 4 || i == 7) n = 1;
				if(i == 2 || i == 5 || i == 8) n = 2;
				wsprintf(szTemp, AttributeTower[3], BoosterItem_UseTime[n]);
				wsprintf(szTemp2, "\r");
				lstrcat(szInfoBuff, szTemp);
				lstrcat(szInfoBuff2, szTemp2);
				ItemInfoCol++;

				break;
			}

		}

	}

	if (sInfo.Level)
	{
		strcpy_s(szTemp, sinAbilityName[28]);
		if ((sInfo.CODE & sinITEM_MASK2) == sinFO1)
		{
			for (i = 0; i < 14; i++)
			{
				if (((pItem->CODE & sinITEM_MASK3) == SheltomCode2[i]))
				{

					wsprintf(szTemp2, "%d-%d\r", ForceOrbUseLevel[i][0], ForceOrbUseLevel[i][1]);
					break;
				}
				else if (((pItem->CODE & sinITEM_MASK3) == MagicSheltomCode[i]))
				{

					wsprintf(szTemp2, "%d-%d\r", MagicForceOrbUseLevel[i][0], MagicForceOrbUseLevel[i][1]);
					break;
				}
				else if (((pItem->CODE & sinITEM_MASK3) == BillingMagicSheltomCode[i]))
				{
					wsprintf(szTemp2, "%d+\r", BillingMagicForceOrbUseLevel[i][0]);
					break;
				}
			}

			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			RequireLine[0] = ItemInfoCol;

			if (sinChar->Level < ForceOrbUseLevel[i][0] ||
				sinChar->Level > ForceOrbUseLevel[i][1])
			{
				sRequire.rLevel = 1;
				RedLine[0] = ItemInfoCol;
			}
		}
		else
		{
			wsprintf(szTemp2, "%d\r", sInfo.Level);
			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			RequireLine[0] = ItemInfoCol;

			if (sInfo.Level > sinChar->Level)
			{
				sRequire.rLevel = 1;
				RedLine[0] = ItemInfoCol;
			}
		}
	}

	if(sInfo.Strength)
	{
		strcpy_s(szTemp, sinAbilityName[29]);
		wsprintf(szTemp2, "%d\r", sInfo.Strength);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RequireLine[1] = ItemInfoCol;
		if(sInfo.Strength > sinChar->Strength)
		{
			sRequire.rStrength = 1;
			RedLine[1] = ItemInfoCol;

		}

	}

	if(sInfo.Spirit && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		strcpy_s(szTemp, sinAbilityName[30]);
		wsprintf(szTemp2, "%d\r", sInfo.Spirit);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RequireLine[2] = ItemInfoCol;
		if(sInfo.Spirit > sinChar->Spirit)
		{
			sRequire.rSpirit = 1;
			RedLine[2] = ItemInfoCol;

		}

	}

	if(sInfo.Talent)
	{
		strcpy_s(szTemp, sinAbilityName[31]);
		wsprintf(szTemp2, "%d\r", sInfo.Talent);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RequireLine[3] = ItemInfoCol;
		if(sInfo.Talent > sinChar->Talent)
		{
			sRequire.rTalent = 1;
			RedLine[3] = ItemInfoCol;

		}
	}

	if(sInfo.Dexterity)
	{
		strcpy_s(szTemp, sinAbilityName[32]);
		wsprintf(szTemp2, "%d\r", sInfo.Dexterity);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RequireLine[4] = ItemInfoCol;
		if(sInfo.Dexterity > sinChar->Dexterity)
		{
			sRequire.rDexterity = 1;
			RedLine[4] = ItemInfoCol;

		}

	}
	if(sInfo.Health)
	{
		strcpy_s(szTemp, sinAbilityName[33]);
		wsprintf(szTemp2, "%d\r", sInfo.Health);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RequireLine[5] = ItemInfoCol;
		if(sInfo.Health > sinChar->Health)
		{
			sRequire.rHealth = 1;
			RedLine[5] = ItemInfoCol;
		}

	}

	ShowItemInfo2(pItem, Flag, Index);
	return TRUE;
}

int cITEM::ShowItemInfo2(sITEM *pItem, int Flag, int Index)
{
	int   BlockRate = 0;
	int   sinSpeed = 0;
	int   sinAbsorb = 0;
	int   sinLeftSpot = 0;
	int   sinRightSpot = 0;
	int sinMagic_Mastery;

	int   sinRegen = 0;

	char	szTemp[64];
	char    szTemp2[64];

	sRequire.rDexterity = 0;
	sRequire.rHealth = 0;
	sRequire.rLevel = 0;
	sRequire.rSpirit = 0;
	sRequire.rStrength = 0;
	sRequire.rTalent = 0;

	memset(&szTemp, 0, sizeof(szTemp));
	memset(&szTemp2, 0, sizeof(szTemp2));



	if(sInfo.JobCodeMask && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		SearchSpecialItemJob(sInfo.JobCodeMask);

	}

	if(sInfo.JobItem.Add_Attack_Speed)
	{
		strcpy_s(szTemp, sinSpecialName[0]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Attack_Speed);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Critical_Hit)
	{
		strcpy_s(szTemp, sinSpecialName[1]);
		wsprintf(szTemp2, "%d%s\r", sInfo.JobItem.Add_Critical_Hit, "%");
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Defence)
	{
		strcpy_s(szTemp, sinSpecialName[2]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Defence);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_fAbsorb)
	{
		sinAbsorb = (int)(sInfo.JobItem.Add_fAbsorb*10.001f);
		sinRightSpot = sinAbsorb % 10;
		sinLeftSpot = (sinAbsorb - sinRightSpot) / 10;
		strcpy_s(szTemp, sinSpecialName[3]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_fBlock_Rating)
	{
		BlockRate = (int)(sInfo.JobItem.Add_fBlock_Rating);
		strcpy_s(szTemp, sinSpecialName[4]);
		wsprintf(szTemp2, "%d%s\r", BlockRate, "%");
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Add_fMagic_Mastery)
	{
		sinMagic_Mastery = (int)(sInfo.JobItem.Add_fMagic_Mastery);
		strcpy_s(szTemp, sinSpecialName[5]);
		wsprintf(szTemp2, "%d\r", sinMagic_Mastery);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Add_fSpeed)
	{
		sinSpeed = (int)(sInfo.JobItem.Add_fSpeed *10.001f);
		sinRightSpot = sinSpeed % 10;
		sinLeftSpot = (sinSpeed - sinRightSpot) / 10;
		strcpy_s(szTemp, sinSpecialName[6]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Add_Resistance[0])
	{
		strcpy_s(szTemp, sinSpecialName[7]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[0]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}
	if(sInfo.JobItem.Add_Resistance[1])
	{
		strcpy_s(szTemp, sinSpecialName[8]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if(sInfo.JobItem.Add_Resistance[2])
	{
		strcpy_s(szTemp, sinSpecialName[9]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[2]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Resistance[3])
	{
		strcpy_s(szTemp, sinSpecialName[10]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[3]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Resistance[4])
	{
		strcpy_s(szTemp, sinSpecialName[11]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[4]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Resistance[5])
	{
		strcpy_s(szTemp, sinSpecialName[12]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[5]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Resistance[6])
	{
		strcpy_s(szTemp, sinSpecialName[13]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[6]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Add_Resistance[7])
	{
		strcpy_s(szTemp, sinSpecialName[14]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Resistance[7]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Damage[1])
	{
		strcpy_s(szTemp, sinSpecialName[15]);
		wsprintf(szTemp2, "LV/%d\r", sInfo.JobItem.Lev_Damage[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Lev_Attack_Rating)
	{
		strcpy_s(szTemp, sinSpecialName[16]);
		wsprintf(szTemp2, "LV/%d\r", sInfo.JobItem.Lev_Attack_Rating);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Add_Shooting_Range)
	{
		strcpy_s(szTemp, sinSpecialName[17]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Add_Shooting_Range);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Lev_Attack_Resistance[0])
	{
		strcpy_s(szTemp, sinSpecialName[18]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[0]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Attack_Resistance[1])
	{
		strcpy_s(szTemp, sinSpecialName[19]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[1]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Attack_Resistance[2])
	{
		strcpy_s(szTemp, sinSpecialName[20]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[2]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Attack_Resistance[3])
	{
		strcpy_s(szTemp, sinSpecialName[21]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[3]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Attack_Resistance[4])
	{
		wsprintf(szTemp, sinSpecialName[22]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[4]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Lev_Attack_Resistance[5])
	{
		strcpy_s(szTemp, sinSpecialName[23]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[5]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;


	}
	if(sInfo.JobItem.Lev_Attack_Resistance[6])
	{
		strcpy_s(szTemp, sinSpecialName[24]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[6]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Attack_Resistance[7])
	{
		strcpy_s(szTemp, sinSpecialName[25]);
		wsprintf(szTemp2, "%d\r", sInfo.JobItem.Lev_Attack_Resistance[7]);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Life)
	{
		strcpy_s(szTemp, sinSpecialName[26]);
		wsprintf(szTemp2, "LV/%d\r", sInfo.JobItem.Lev_Life);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Lev_Mana)
	{
		strcpy_s(szTemp, sinSpecialName[27]);
		wsprintf(szTemp2, "LV/%d\r", sInfo.JobItem.Lev_Mana);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	int sinPer_Regen;
	if(sInfo.JobItem.Per_Life_Regen && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		sinPer_Regen = (int)(sInfo.JobItem.Per_Life_Regen *10.001f);
		sinRightSpot = sinPer_Regen % 10;
		sinLeftSpot = (sinPer_Regen - sinRightSpot) / 10;

		strcpy_s(szTemp, sinSpecialName[28]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}
	if(sInfo.JobItem.Per_Mana_Regen && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		sinPer_Regen = (int)(sInfo.JobItem.Per_Mana_Regen *10.001f);
		sinRightSpot = sinPer_Regen % 10;
		sinLeftSpot = (sinPer_Regen - sinRightSpot) / 10;
		strcpy_s(szTemp, sinSpecialName[29]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	if(sInfo.JobItem.Per_Stamina_Regen && (sInfo.CODE & sinITEM_MASK2) != sinFO1)
	{
		sinPer_Regen = (int)(sInfo.JobItem.Per_Stamina_Regen *10.001f);
		sinRightSpot = sinPer_Regen % 10;
		sinLeftSpot = (sinPer_Regen - sinRightSpot) / 10;
		strcpy_s(szTemp, sinSpecialName[30]);
		wsprintf(szTemp2, "%d.%d\r", sinLeftSpot, sinRightSpot);
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	char szTemp7[64];
	memset(szTemp7, 0, sizeof(szTemp7));
	if(cShop.OpenFlag)
	{
		/*strcpy_s(szTemp, "\r");
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;*/

		if(sInfo.Price && pItem->CODE != (sinGF1 | sin01) && pItem->CODE != (sinGF1 | sin02) && ((sInfo.CODE & sinITEM_MASK2) != sinGB1))
		{
			if(Flag == 2)
			{
				sinItemPrice = cInvenTory.GetInvenItemPrice(pItem);
				pItem->SellPrice = sinItemPrice.SellPrice;
				strcpy_s(szTemp, sinSpecialName[31]);

				NumLineComa(pItem->SellPrice, szTemp7);
				strcpy_s(szTemp2, szTemp7);
				lstrcat(szTemp2, "\r");
			}

			if(Flag == 1)
			{
				strcpy_s(szTemp, sinSpecialName[32]);

#ifdef HASIEGE_MODE

				NumLineComa(cShop.haShopItemPrice(sInfo.Price), szTemp7);
#else
				NumLineComa(sInfo.Price, szTemp7);
#endif

				strcpy_s(szTemp2, szTemp7);
				lstrcat(szTemp2, "\r");
			}

			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
		}

	}

	MyShopItemPriceLine = 0;
	MyShopItemPriceLineRED = 0;
	MyShopItemPriceLineGREEN = 0;

	if(cCharShop.OpenFlag) //shop outro player
	{
		if(Flag == 3)
		{
			strcpy_s(szTemp, "\r");
			strcpy_s(szTemp2, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			strcpy_s(szTemp, MyShopItemSell5);
			NumLineComa(MyShopItemSellMoney2, szTemp7);
			strcpy_s(szTemp2, szTemp7);
			lstrcat(szTemp2, "    \r");

			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			if (sinChar->Money < MyShopItemSellMoney2) {
				MyShopItemPriceLineRED = ItemInfoCol;
			}
			else
			{
				MyShopItemPriceLine = ItemInfoCol;
			}
			

		}
		else if (Flag == 4)
		{
			lstrcpy(szTemp, "\r");
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Coins: \r");
			NumLineComa(MyShopItemSellMoney2, szTemp7);
			lstrcpy(szTemp2, szTemp7);
			lstrcat(szTemp2, "    \r");

			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			MyShopItemPriceLine = ItemInfoCol;
		}
	}

	if (cMyShop.OpenFlag) //meu shop
	{
		if (Flag == 3)
		{
			strcpy_s(szTemp, "\r");
			strcpy_s(szTemp2, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			strcpy_s(szTemp, MyShopItemSell5);
			NumLineComa(MyShopItemSellMoney2, szTemp7);
			strcpy_s(szTemp2, szTemp7);
			lstrcat(szTemp2, "    \r");

			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			if (sinChar->Money < MyShopItemSellMoney2) {
				MyShopItemPriceLineGREEN = ItemInfoCol;
			}
			else
			{
				MyShopItemPriceLine = ItemInfoCol;
			}
		}
		else if (Flag == 4)
		{
			lstrcpy(szTemp, "\r");
			lstrcpy(szTemp2, "\r");
			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			lstrcpy(szTemp, "Coins: \r");
			NumLineComa(MyShopItemSellMoney2, szTemp7);
			lstrcpy(szTemp2, szTemp7);
			lstrcat(szTemp2, "    \r");

			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			MyShopItemPriceLine = ItemInfoCol;
		}
	}

	if(pItem->CODE == (sinGF1 | sin01))
	{
		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		wsprintf(szTemp, sinGold, sInfo.Price);
		lstrcat(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
	}

	if (((sInfo.CODE & sinITEM_MASK2) == sinGB1))
	{
		strcpy_s(szTemp, sinSpecialName[31]);

#ifdef HASIEGE_MODE
		NumLineComa(cShop.haShopItemPrice(sInfo.Price), szTemp7);
#else
		NumLineComa(sInfo.Price, szTemp7);
#endif

		strcpy_s(szTemp2, szTemp7);
		lstrcat(szTemp2, "\r");

		lstrcat(szInfoBuff, szTemp);
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;	
	}

	if(pItem->sItemInfo.SpecialItemFlag[0] == CHECK_COPY_ITEM)
	{
		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		strcpy_s(szTemp, sinCopyItem5);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RedLine[6] = ItemInfoCol;
	}

	if(pItem->sItemInfo.SpecialItemFlag[0] == CHECK_GIVE_ITEM)
	{
		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		strcpy_s(szTemp, sinGiveItem5);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RedLine[7] = ItemInfoCol;
	}

	if(cItem.GetItemLimitTime(pItem) == FALSE)
	{

		lstrcat(szInfoBuff, "\r");
		lstrcat(szInfoBuff2, "\r");
		ItemInfoCol++;

		strcpy_s(szTemp, sinItemLimitTimeOverMsg);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;
		RedLine[8] = ItemInfoCol;
	}

	if(MyShopItemIndex[Index])
	{
		if(Flag == 2)
		{
			lstrcat(szInfoBuff, "\r");
			lstrcat(szInfoBuff2, "\r");
			ItemInfoCol++;

			wsprintf(szTemp, "%s", NowMyShopSell);
			lstrcat(szInfoBuff, szTemp);
			strcpy_s(szTemp2, "\r");
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;

			RedLine[9] = ItemInfoCol;
		}
	}

	if(smConfig.getSecurity() >= AccountTypes::SEC_MODERATOR && VRKeyBuff[VK_CONTROL])
	{
		wsprintf(szTemp, "\r");
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Code: %s\r", pItem->LastCategory);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Code2: %s\r", pItem->DorpItem);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	/*	wsprintf(szTemp, "Code3: %d\r", pItem->sItemInfo.CodeSkin);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;*/

		wsprintf(szTemp, "Checksum: %d\r", pItem->sItemInfo.ItemHeader.dwChkSum);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

		wsprintf(szTemp, "Head: %d\r", pItem->sItemInfo.ItemHeader.Head);
		lstrcat(szInfoBuff, szTemp);
		strcpy_s(szTemp2, "\r");
		lstrcat(szInfoBuff2, szTemp2);
		ItemInfoCol++;

	}

	GetInfoBoxSize(pItem, ItemInfoCol);

	sinLineCount = ItemInfoCol;

	return TRUE;
}


int cITEM::GetInfoBoxSize(sITEM *pItem, int Col)
{
	int ty, tx;

	ItemBoxSize.x = 13;
	ItemBoxSize.y = Col + 1;

	ItemBoxPosi.x = (pItem->x + (pItem->w / 2)) - ((ItemBoxSize.x * 16) / 2);
	ItemBoxPosi.y = pItem->y - (ItemBoxSize.y * 16);


	ty = ItemBoxPosi.y + (ItemBoxSize.y * 16);
	tx = ItemBoxPosi.x + (ItemBoxSize.x * 16);


	if(ItemBoxPosi.y < 0)
		ItemBoxPosi.y = 0;
	if(ItemBoxPosi.x < 0)
		ItemBoxPosi.x = 0;

	if(ty > smScreenHeight)
		ItemBoxPosi.y -= (ty - smScreenHeight);
	if(tx > smScreenWidth)
		ItemBoxPosi.x -= (tx - smScreenWidth);

	return TRUE;
}

int cITEM::DrawItemText()
{
	if(!sinShowItemInfoFlag)return FALSE;
	if(sinShowItemInfoFlag == 1)dsDrawOffsetArray = dsARRAY_TOP;
	else dsDrawOffsetArray = dsARRAY_BOTTOM;
	//HDC	hdc = NULL;

	int i, Count = 0;
	int len = 0, len2 = 0;

	int TempLen = 0;
	int TempLen2 = 0;

	int Templen = 0;
	int TemplenNum = 0;

	int ImsiLen = 0;


	int Textlen = 0;
	int Textlen2 = 0;

	int SetTextXposi = 0;
	int SetTextXposi2 = 0;


	int CutLen = 0;
	int CutLen2 = 0;

	int j = 0;


	char *pItemInfo[40];
	char *pItemInfo2[40];



	int  BlodCheckFlag = 0;

	//SelectObject(hdc, sinFont);
	//SetBkMode(hdc, TRANSPARENT);


	len = lstrlen(szInfoBuff);
	len2 = lstrlen(szInfoBuff2);




	char szInfoBuffBack[5000] = { 0 };
	char szInfoBuff2Back[5000] = { 0 };
	char szAgingNum[32] = { 0 };

	lstrcpy(szInfoBuffBack, szInfoBuff);
	lstrcpy(szInfoBuff2Back, szInfoBuff2);

	for(i = 0; i < len; i++) {
		for(j = 0; j < len2; j++) {
			if(szInfoBuffBack[i] == '\r') {
				if(szInfoBuff2Back[j] == '\r') {
					pItemInfo[Count] = &szInfoBuffBack[TempLen];
					pItemInfo2[Count] = &szInfoBuff2Back[TempLen2];

					szInfoBuffBack[i] = 0;
					szInfoBuff2Back[j] = 0;

					TempLen = i + 1;
					TempLen2 = j + 1;

					Textlen = lstrlen(pItemInfo[Count]);
					Textlen2 = lstrlen(pItemInfo2[Count]);

					SetTextXposi = (ItemBoxPosi.x + (158 / 2)) - (Textlen * 6);
					SetTextXposi2 = (ItemBoxPosi.x + (158 / 2));



					SetTextXposi += 20;
					SetTextXposi2 += 17;


					if(*pItemInfo2[Count] == ' ' || Textlen2 < 1) {
						SetTextXposi = (ItemBoxPosi.x + (158 / 2)) - (Textlen * 3);
					}


					//char	test[1024];
					//ZeroMemory(test, sizeof(char) * 1024);

					//strcat(test, pItemInfo[Count]);
					//strcat(test, pItemInfo2[Count]);


					/*				SIZE sizecheck;
					GetTextExtentPoint32( test, lstrlen(test), &sizecheck);


					SIZE sizecheck = { 0 };
					GetTextExtentPoint32( pSkillInfo[Count], strlen(pSkillInfo[Count]), &sizecheck);

					SetTextXposi2 = SetTextXposi + sizecheck.cx + 2;


					SetTextXposi = ItemBoxPosi.x + (((ItemBoxSize.x * 16) - sizecheck.cx) / 2);*/

					char text[100] = { 0 };
					SIZE textsizecheck = { 0 };

					strcat_s(text, sizeof(text), pItemInfo[Count]);
					strcat_s(text, sizeof(text), pItemInfo2[Count]);


					// ALINHAMENTO DE ITEM BOX OROGINAL
					//GetTextExtentPoint32( text, strlen(text), &textsizecheck);

					//SetTextXposi = ItemBoxPosi.x + (((ItemBoxSize.x * 16) - textsizecheck.cx) / 2);
					
					// TEST
					GetFontTextExtentPoint( text, strlen(text), &textsizecheck);

					SetTextXposi = ItemBoxPosi.x + 10/*+ (((ItemBoxSize.x * 16) - textsizecheck.cx) / 2)*/; //meio

					GetFontTextExtentPoint( pItemInfo[Count], strlen(pItemInfo[Count]), &textsizecheck);
					SetTextXposi2 = SetTextXposi + textsizecheck.cx + 5;

					//SIZE sizecheck = { 0 };
					//GetTextExtentPoint32( pItemInfo[Count], strlen(pItemInfo[Count]), &sizecheck);

					//SetTextXposi = ItemBoxPosi.x + (((ItemBoxSize.x * 14) - sizecheck.cx) / 2);
					//SetTextXposi2 = SetTextXposi + sizecheck.cx;
					/*		if(Textlen2 > 0)
					{
					if(Textlen > 8)
					SetTextXposi--;
					if(Textlen > 10)
					SetTextXposi -= 2;
					}
					if(Textlen2 < 1)
					SetTextXposi = (ItemBoxPosi.x) + (((ItemBoxSize.x * 16) - ((Textlen / 2) * 11)) / 2) - 10;


					if(Textlen2 > 12)
					{
					SetTextXposi -= 12;
					SetTextXposi2 -= 12;

					}*/



					// CORES DA ITEM BOX
					SetFontTextColor(RGB(255, 255, 255));

					if(Count + 1 == 1)
					{
						//SetBkMode(hdc, TRANSPARENT);
						//SelectObject(hdc, sinBoldFont);

						if(UniFlag)
						{
							SetFontTextColor(RGB(128, 255, 128));
						}
						else
						{
							SetFontTextColor(RGB(222, 231, 255));

							if(sinItemKindFlag)
							{
								switch(sinItemKindFlag)
								{
								case ITEM_KIND_CRAFT:
								{
									SetFontTextColor(RGB(150, 255, 255));
								}
								break;

								case ITEM_KIND_AGING:
								{
									SetFontTextColor(RGB(255, 255, 0));
								}
								break;

								case ITEM_KIND_QUEST_WEAPON:
								{
									SetFontTextColor(RGB(132, 50, 254));
								}
								break;

								case 100:
								{
									SetFontTextColor(RGB(255, 100, 29));
								}
								break;

								}
							}
						}

						dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 27 + ((Count - 1) * 14), pItemInfo[Count], Textlen);

						if(AgingGageFlag){ //barra age
							//SelectObject(hdc, sinBoldFont);
							SetFontTextColor(RGB(255, 255, 255));
							//SetBkMode(hdc, TRANSPARENT);
							wsprintf(szAgingNum, "%d", AgingLevel4);

							if(AgingLevel4 < 10)
								dsTextLineOut( ItemBoxPosi.x + 79, ItemBoxPosi.y + 36, szAgingNum, lstrlen(szAgingNum));
							else
								dsTextLineOut( ItemBoxPosi.x + 76, ItemBoxPosi.y + 36, szAgingNum, lstrlen(szAgingNum));

							//SelectObject(hdc, sinFont);
						}


						BlodCheckFlag = 1;
					}

					SetFontTextColor(RGB(255, 255, 255)); // Status do item sem mix / age
			
					for(j = 0; j < 10; j++)
					{
						int perfectItemId = 2;

						if(AgingGageFlag && AgingGageFlag == 1)
						{
							perfectItemId = 4;
						}

						// FUNÇÃO QUE O LEO TENTOU IMPLANTAR DE ITEM PERFEITO, PORÉM ESTÁ BUGANDO OS ITENS DA QUEST DO 40
						//if(Count + 1 == MixItemLine[j] && Count + 1 == perfectItemId)
						//{
						//	SetFontTextColor(RGB(110, 165, 250)); // Colour Perfect Item
						//	dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);
						//	BlodCheckFlag = TRUE;
						//}


						else if(Count + 1 == MixItemLine[j])
						{
							SetFontTextColor(RGB(110, 165, 250)); // Colour mixed item
						}

						if(AgingGageFlag)
						{
							if(Count + 1 == AgingItemLine[j])
							{
								SetFontTextColor(RGB(119, 200, 254)); // Cor do atributo Aging
							}


						}

					}

					//if (MixNameLine)
					//{
					//	if (Count + 1 == MixNameLine)
					//	{
					//		SelectObject(0, sinBoldFont);
					//		SetTextColor(0, RGB(160, 70, 160)); // Cor do nome do Mix
					//		SetBkMode(0, TRANSPARENT);

					//		dsTextLineOut(SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);

					//		SelectObject(0, sinFont);

					//		BlodCheckFlag = TRUE;
					//	}
					//}

					if(SpecialItemLine) {
						if(SpecialItemLine <= Count + 2) {
							SetFontTextColor(RGB(164, 199, 41)); // Spec adicional

						}
						if(SpecialItemLine == Count + 2 || (SpecialItemLine + (CountSpecialName - 1)) == Count + 2)
						{
							SetFontTextColor(RGB(255, 220, 0)); // Spec colour adicional ( ex: Pike, Archer, Magician )
							dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);
							BlodCheckFlag = TRUE;
						}

					}
					for(j = 0; j < 10; j++)
					{
						if(Count + 1 == RequireLine[j])
						{
							if(Count + 1 != RedLine[j])
							{
								SetFontTextColor(RGB(125, 120, 100)); // Required status true
								dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);
								dsTextLineOut( SetTextXposi2, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo2[Count], Textlen2);
								BlodCheckFlag = TRUE;
							}
						}

						if(Count + 1 == RedLine[j])
						{
							SetFontTextColor(RGB(255, 0, 0)); // Required status false
							dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);
							dsTextLineOut( SetTextXposi2, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo2[Count], Textlen2);
							BlodCheckFlag = TRUE;
						}

					}

					if(cShop.OpenFlag) {
						if(Count == sinLineCount - 1)
							SetFontTextColor(RGB(247, 243, 193));
					}

					//SelectObject(hdc, sinFont);
					//SetBkMode(hdc, TRANSPARENT);

					if(Count + 1 == QuestItemLine) {
						//SelectObject(hdc, sinBoldFont);
						//SetBkMode(hdc, TRANSPARENT);
						SetFontTextColor(RGB(125, 180, 175));

					}

					if (Count + 1 == MyShopItemPriceLine) {
						SetFontTextColor(RGB(65, 177, 255));
					}

					if (Count + 1 == MyShopItemPriceLineRED) {
						SetFontTextColor(RGB(255, 0, 0));
					}

					if (Count + 1 == MyShopItemPriceLineGREEN) {
						SetFontTextColor(RGB(0, 255, 0));
					}

					if (Count + 1 == ItemPerfLine)
					{
						SetFontTextColor(RGB(0, 191, 255));
						dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);
						BlodCheckFlag = TRUE;
					}
				
					if(!BlodCheckFlag)
					{
						dsTextLineOut( SetTextXposi2, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo2[Count], Textlen2);
						SetFontTextColor(RGB(255, 255, 255));

						//Aplicar cor no nome do mix
						if (sMixTypeColor.iRow == Count)
						{
							switch (sMixTypeColor.iMixType)
							{
							case 1:	
								SetFontTextColor(RGB(112, 219, 219));
								break;
							case 2:	
								SetFontTextColor(RGB(190, 30, 150));
								break;
							case 3:	
								SetFontTextColor(RGB(212, 189, 32));  
								break;
							case 4:	
								SetFontTextColor(RGB(0, 255, 153));
								break;
							case 5:	
								SetFontTextColor(RGB(255, 153, 153));
								break;
							}
						}

						if (Count + 1 == trajeM) {
							SetFontTextColor(RGB(40, 122, 210));
						}

						if (Count + 1 == trajeF) {
							SetFontTextColor(RGB(240, 120, 176));
						}


						if (Count + 1 == iItemBoss)
						{
							SetFontTextColor(RGB(160, 85, 160));
						}

						if (Count + 1 == ItemSkinLine)
						{
							SetFontTextColor(RGB(215, 125, 50));
						}

						if (Count + 1 == iItemNome)
						{
							SetFontTextColor(RGB(0, 191, 255));
						}


						if (Count + 1 == ItemBossLine) {
							SetFontTextColor(RGB(160, 85, 160));
						}

						if (Count + 1 == Efect1Line) {
							SetFontTextColor(RGB(164, 199, 41));
						}

						if (Count + 1 == Efect2Line) {
							SetFontTextColor(RGB(164, 199, 41));
						}

						dsTextLineOut( SetTextXposi, ItemBoxPosi.y + 28 + ((Count - 1) * 14), pItemInfo[Count], Textlen);
						//SetFontTextColor( colour);
						//SetFontTextColor(RGB(255, 255, 255));
					}

					BlodCheckFlag = 0;

					Count++;
					break;
				}
			}

		}

		BlodCheckFlag = 0;
	}


	return TRUE;

}



int cITEM::SearchSpecialItemJob(DWORD SpecialJob_CODE)
{
	int cnt = 0;
	char szTemp[64];
	char szTemp2[64];

	CountSpecialName = 0;

	lstrcpy(szTemp2, "\r");
	lstrcat(szInfoBuff, szTemp2);
	lstrcat(szInfoBuff2, szTemp2);
	ItemInfoCol++;

	while(1)
	{
		if(JobDataBase[cnt].JobBitCode == 0)
			break;

		if(JobDataBase[cnt].JobBitCode & SpecialJob_CODE)
		{
			wsprintf(szTemp, SpecialName3, JobDataBase[cnt].szName2);
			lstrcpy(szTemp2, "  \r");
			lstrcat(szInfoBuff, szTemp);
			lstrcat(szInfoBuff2, szTemp2);
			ItemInfoCol++;
			SpecialItemLine = ItemInfoCol + 1;

			CountSpecialName++;
			SpecialItemLine -= (CountSpecialName - 1);
		}
		cnt++;
	}

	return FALSE;
}

int ItemTableCheckDelayTime = 0;

int cITEM::CheckItemTable()
{
	ItemTableCheckDelayTime++;
	if(ItemTableCheckDelayTime < 70 * 10)return FALSE;
	ItemTableCheckDelayTime = 0;


	DWORD CheckSumItemDataADD = 0;

	for(int j = 0; j < INVENTORY_MAX_POS; j++)
	{
		if(sInven[j].Position)
		{
			CheckSumItemDataADD += sInven[j].Position * j;
		}
	}

	for(int i = 0; i < MAX_ITEM; i++)
	{
		if(sItem[i].CODE)
		{
			CheckSumItemDataADD += sItem[i].CODE * i;
			CheckSumItemDataADD += sItem[i].h * i;
			CheckSumItemDataADD += sItem[i].w * i;
			CheckSumItemDataADD += sItem[i].Class * i;
			CheckSumItemDataADD += sItem[i].ItemPosition * i;
		}
	}
	const DWORD CheckSumItemData = 3977515816;

	// Checksum item table here




	return TRUE;
}


int cITEM::GetItemLimitTime(sITEM *pItem)
{


	return TRUE;
}
 