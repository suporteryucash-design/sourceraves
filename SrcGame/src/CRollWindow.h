#pragma once

#include "UILinker.h"
#include "..\\..\\Shared\\roll.h"


class CRollWindow
{
public:
	static CRollWindow* getInstance();

	void Init();
	void Render();
	bool OnMouseClick(bool flag);
	void OnMouseMove();
	void Resize();

	bool isInside();

	void HandlePacket(PacketRollInfo* psPacket);
	void HandlePacket(smTRANS_COMMAND* psPacket);
protected:
	enum {
		RID_Roll = 1,
		RID_Unroll,
		RID_Timebar,
		RID_ItemImage,
		RID_ItemCount,
		RID_RollText,
		RID_Menu,
		RID_GoldButton,
		RID_CoinButton,
		RID_RollTitle,
		RID_TitleBox,
	};

	void BuildWindow1();
	void BuildWindow2();

	void OnClickRollButton();
	void OnClickUnrollButton();
	void OnClickLeftButton();
	void OnClickRightButton();
	void UpdateView();
	void OnHoverItemImage();
	void OnClickMenuButton();
	void OnClickGoldButton();
	void OnClickCoinButton();
	void RenderTitleBox(string text, Element* pAttachedElement);
	void HoverRollButton(UIButton* pRollButton);
	void HandleButtons();

private:
	UIWindow* pWindow1;
	UIWindow* pWindow2;
	RollItemInfo vItemInfo[6];
	int iSelected = 1;
	DWORD RollID;
	int iCount;
	DWORD dwEndTime;
	sITEM CurrentItem;
	int iRerollFlag;
	int iRerollCount;

	map<int, bool> bRolled;
};

#define ROLLWINDOW CRollWindow::getInstance()