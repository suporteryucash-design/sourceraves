#pragma once

#include "UILinker.h"

struct PacketChangeItem
{
	int size, code;
	int Count;
	int Coins;

	struct Info
	{
		sITEMINFO ResultItem;

	} InfoChangeItem[11];


	struct GetItem
	{
		char ItemCode[32];
		sITEMINFO vInfoItem;

	} GetChangeItem;
};


struct PacketCreateChangeItem
{

	int size, code;


	struct GetItem
	{
		char ItemCode[32];

		bool Sucesso;


	} GetChangeItem;

};



enum ChangeItemObjects
{
	Change_Window = 0,
	Change_GetItem,
	Change_ReviewItens,
	Change_DrawItens,
	Change_NameItem,
	Change_Button,
	Change_BgItem,
	Change_Scroll,
	Change_Coins,
	Change_PriceCoins,
	Change_Close,

};

class cChangeItem
{

public:

	static cChangeItem* GetInstance() { static cChangeItem instance; return &instance; };
	~cChangeItem();

	void Init();
	void Draw();
	void BuildImages();

	void Open(PacketChangeItem* psPacket);
	void Resize();
	void Close();
	bool isOpen() { if (pWindow1) return pWindow1->isVisible(); else return false; }
	bool OnMouseScroll(int zDelta);
	bool OnMouseClick(bool Type);

	void HandlePacket(PacketChangeItem* psPacket);
	void Reset(PacketCreateChangeItem* psPacket);

private:
	UIWindow* pWindow1;
	vector<sITEM> vResultItems;
	void onPutItem(UIItemFrame* pItemFrame);
	void OnPickRecipe();
	void OnButtonGetClick(sITEM* pItem);
	void OnPreviewHover(sITEM* pItem);
	bool start = false;

	int Coins;
	int PriceChangeItem = 5000;
};

#define	CHANGEITEMWINDOW cChangeItem::GetInstance()