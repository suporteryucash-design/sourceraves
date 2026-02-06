#include "CRollWindow.h"
#include "Settings\Settings.h"
using namespace std;

CRollWindow cRollWindow;

CRollWindow* CRollWindow::getInstance()
{
	return &cRollWindow;
}

void CRollWindow::Init()
{
	BuildWindow1();
	BuildWindow2();
}

int B_X, B_Y;
void CRollWindow::Render()
{
	if (!pWindow1 || !pWindow2)
		return;

	if (pWindow1->isVisible())
	{
		auto pTimeBar = pWindow1->GetElement<UIImage>(RID_Timebar);
		if (pTimeBar && dwEndTime > GetCurrentTime())
		{
			pTimeBar->setWidth(pTimeBar->getTrueWidth() * (float)((dwEndTime - GetCurrentTime()) / 3000.0f));
		}
	}



	pWindow1->Render(0, 0, WinSizeX, WinSizeY, 0, 0);
	pWindow2->Render(0, 0, WinSizeX, WinSizeY, 0, 0);

}

bool CRollWindow::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow2)
		return false;
	return pWindow2->OnMouseClick(flag ? Down : Up, 0, 0, WinSizeX, WinSizeY, 0, 0) || pWindow1->OnMouseClick(flag ? Down : Up, 0, 0, WinSizeX, WinSizeY, 0, 0);
}

void CRollWindow::OnMouseMove()
{
	if (!pWindow1 || !pWindow2)
		return;

	pWindow1->OnMouseMove(0, 0, WinSizeX, WinSizeY, 0, 0);
	pWindow2->OnMouseMove(0, 0, WinSizeX, WinSizeY, 0, 0);
}

void CRollWindow::Resize()
{

	if (!pWindow1 || !pWindow2)
		return;


	if (pWindow2->isVisible())
	{
		pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
		pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);
	}
	else
	{
		pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);
		pWindow2->setY((WinSizeY - pWindow2->getHeight()) / 2);
		pWindow1->setX((WinSizeX / 2) - pWindow1->getWidth());
		pWindow2->setX(WinSizeX / 2);
	}
}

bool CRollWindow::isInside()
{
	if (!pWindow1 || !pWindow2)
		return false;
	return (pWindow1->isVisible() && isMousePos(pWindow1->getX(), pWindow1->getY(), pWindow1->getWidth(), pWindow1->getHeight())) || (pWindow2->isVisible() && isMousePos(pWindow2->getX(), pWindow2->getY(), pWindow2->getWidth(), pWindow2->getHeight()));
}

void CRollWindow::HandlePacket(PacketRollInfo* psPacket)
{
	memcpy(&vItemInfo, psPacket->rItem, sizeof(vItemInfo));
	iCount = psPacket->iCount;

	if (RollID != psPacket->RollID)
	{
		iSelected = 1;
		bRolled.clear();
	}

	RollID = psPacket->RollID;
	dwEndTime = psPacket->dwRemainTime + GetCurrentTime();

	UpdateView();
}

void CRollWindow::HandlePacket(smTRANS_COMMAND* psPacket)
{
	if (!pWindow1 || !pWindow2)
		return;

	if (psPacket->WParam == RollID)
	{
		pWindow1->hide();
		pWindow2->hide();
	}
}

void CRollWindow::BuildWindow1()
{
	pWindow1 = new UIWindow(0, "game\\Images\\Roll\\background.png", 0, 0, false);
	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);

	auto pRollText = new UIText(RID_RollTitle, "Deseja jogar o dado?", 0, 0);
	pRollText->setX(146 + (131 - pRollText->getWidth()) / 2);
	pRollText->setY(33 + (12 - pRollText->getHeight()) / 2);
	pWindow1->AddElement(pRollText);

	pWindow1->AddElement(new UIImage(RID_Timebar, "game\\Images\\Roll\\bar.png", 159, 154));

	auto pImage = new UIImage(RID_ItemImage, "image\\Sinimage\\Items\\Defense\\itca123.bmp", 0, 0, 0, 0, bind(&CRollWindow::OnHoverItemImage, this));
	pImage->setX(32 + (91 - pImage->getWidth()) / 2);
	pImage->setY(45 + (88 - pImage->getHeight()) / 2);
	pWindow1->AddElement(pImage);

	pWindow1->AddElement(new UIButton(0, "game\\Images\\Roll\\left.png", "game\\Images\\Roll\\left_.png", 45, 138, true, false, bind(&CRollWindow::OnClickLeftButton, this)));
	pWindow1->AddElement(new UIButton(0, "game\\Images\\Roll\\right.png", "game\\Images\\Roll\\right_.png", 99, 138, true, false, bind(&CRollWindow::OnClickRightButton, this)));

	auto pItemCount = new UIText(RID_ItemCount, "1/4", 127, 225);
	pItemCount->setX(57 + (42 - pItemCount->getWidth()) / 2);
	pItemCount->setY(139 + (12 - pItemCount->getHeight()) / 2);
	pWindow1->AddElement(pItemCount);

	pWindow1->AddElement(new UIText(RID_RollText, "100", 0, 0));

	auto pRollButton = new UIButton(RID_Roll, "game\\Images\\Roll\\roll.png", "game\\Images\\Roll\\roll_.png", 156, 65, true, false, bind(&CRollWindow::OnClickRollButton, this));
	pWindow1->AddElement(pRollButton);

	auto pUnrollButton = new UIButton(RID_Unroll, "game\\Images\\Roll\\unroll.png", "game\\Images\\Roll\\unroll_.png", 219, 64, true, false, bind(&CRollWindow::OnClickUnrollButton, this));
	pWindow1->AddElement(pUnrollButton);

	auto pMenuButton = new UIButton(RID_Menu, "game\\Images\\Roll\\menu.png", "game\\Images\\Roll\\menu_.png", 255, 114, true, false, bind(&CRollWindow::OnClickMenuButton, this));
	pWindow1->AddElement(pMenuButton);

	OnClickGoldButton();

	pWindow1->hide();
}

void CRollWindow::BuildWindow2()
{
	pWindow2 = new UIWindow(0, "game\\Images\\Roll\\statistics.png", 0, 0, false);

	for (int i = 0; i < 10; i++)
	{
		pWindow2->AddElement(new UIText((i << 2) + 1, "", 0, 0));
		pWindow2->AddElement(new UIText((i << 2) + 2, "", 0, 0));
		pWindow2->AddElement(new UIText((i << 2) + 3, "", 0, 0));
	}

	pWindow2->hide();
}

void CRollWindow::OnClickRollButton()
{
	PacketRoll sPacket;
	sPacket.code = OPCODE_ROLL;
	sPacket.size = sizeof(sPacket);
	sPacket.iChoice = 1;
	sPacket.iItem = iSelected;
	sPacket.RollID = RollID;
	sPacket.iRerollFlag = iRerollFlag;
	smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

	bRolled[iSelected] = true;

	if (iSelected < iCount)
		iSelected++;

	UpdateView();
}

void CRollWindow::OnClickUnrollButton()
{
	PacketRoll sPacket;
	sPacket.code = OPCODE_ROLL;
	sPacket.size = sizeof(sPacket);
	sPacket.iChoice = 0;
	sPacket.iItem = iSelected;
	sPacket.RollID = RollID;
	sPacket.iRerollFlag = iRerollFlag;
	smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

	bRolled[iSelected] = true;

	if (iSelected < iCount)
		iSelected++;

	UpdateView();
}

void CRollWindow::OnClickLeftButton()
{
	if (iSelected > 1)
		iSelected--;

	UpdateView();
}

void CRollWindow::OnClickRightButton()
{
	if (iSelected < iCount)
		iSelected++;

	UpdateView();
}

void CRollWindow::UpdateView()
{
	if (!iSelected)
		return;

	auto pItemImage = pWindow1->GetElement<UIImage>(RID_ItemImage);
	auto pItemCount = pWindow1->GetElement<UIText>(RID_ItemCount);
	auto pRollText = pWindow1->GetElement<UIText>(RID_RollText);

	sITEM* pItem = nullptr;
	for (int cnt = 0; cnt < MAX_ITEM; cnt++)
	{
		if (sItem[cnt].CODE == vItemInfo[iSelected - 1].sItemInfo.CODE)
		{
			pItem = &sItem[cnt];
			break;
		}
	}

	if (!pItem)
		return;


	memcpy(&CurrentItem, pItem, sizeof(sITEM));
	memcpy(&CurrentItem.sItemInfo, &vItemInfo[iSelected - 1].sItemInfo, sizeof(sITEMINFO));

	char Direc[255];
	wsprintf(Direc, "image\\Sinimage\\Items\\%s\\it%s.bmp", pItem->ItemFilePath, pItem->LastCategory);
	pItemImage->SetImage(Direc);
	pItemImage->setX(32 + (91 - pItemImage->getWidth()) / 2);
	pItemImage->setY(45 + (88 - pItemImage->getHeight()) / 2);

	pItemCount->setText(FormatString("%d/%d", iSelected, iCount));
	pItemCount->setX(57 + (42 - pItemCount->getWidth()) / 2);
	pItemCount->setY(139 + (12 - pItemCount->getHeight()) / 2);


	for (int i = 0; i < 10; i++)
	{
		auto playerInfo = vItemInfo[iSelected - 1].PlayerInfo[i];
		auto pName = pWindow2->GetElement<UIText>((i << 2) + 1);
		auto pDamage = pWindow2->GetElement<UIText>((i << 2) + 2);
		auto pRoll = pWindow2->GetElement<UIText>((i << 2) + 3);

		if (playerInfo.PlayerName[0])
		{
			pName->setText(playerInfo.PlayerName);
			pDamage->setText(FormatString("%d", playerInfo.PlayerDamage));
			pRoll->setText(FormatString("%d", playerInfo.iRoll));

			pName->setX(37 + (150 - pName->getWidth()) / 2);
			pName->setY(95 + (27 * i) + (27 - pName->getHeight()) / 2);

			pDamage->setX(191 + (59 - pDamage->getWidth()) / 2);
			pDamage->setY(95 + (27 * i) + (27 - pDamage->getHeight()) / 2);

			pRoll->setX(254 + (66 - pRoll->getWidth()) / 2);
			pRoll->setY(95 + (27 * i) + (27 - pRoll->getHeight()) / 2);
		}
		else
		{
			pName->setText("");
			pDamage->setText("");
			pRoll->setText("");
		}

		if (playerInfo.dwObjectSerial == lpCurPlayer->dwObjectSerial)
		{
			pRollText->setText(FormatString("%d", playerInfo.iRoll));
			pRollText->setX(191 + (44 - pRollText->getWidth()) / 2);
			pRollText->setY(118 + (17 - pRollText->getHeight()) / 2);

			iRerollCount = playerInfo.iReroll;
		}
	}

	HandleButtons();

	pWindow1->show();
}

void CRollWindow::OnHoverItemImage()
{
	CurrentItem.x = pCursorPos.x;
	CurrentItem.y = pCursorPos.y;
	cItem.ShowItemInfo(&CurrentItem, 1);
	sinShowItemInfoFlag = 1;
}

void CRollWindow::OnClickMenuButton()
{
	if (pWindow2->isVisible())
	{
		pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
		pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);
		pWindow2->hide();
	}
	else
	{
		pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);
		pWindow2->setY((WinSizeY - pWindow2->getHeight()) / 2);
		pWindow1->setX((WinSizeX / 2) - pWindow1->getWidth());
		pWindow2->setX(WinSizeX / 2);

		pWindow2->show();
	}
}

void CRollWindow::OnClickGoldButton()
{
	auto pGoldButton = pWindow1->GetElement<UIButton>(RID_GoldButton);
	auto pCoinButton = pWindow1->GetElement<UIButton>(RID_CoinButton);

	if (pGoldButton && pCoinButton)
	{
		pGoldButton->setSelected(true);
		pCoinButton->setSelected(false);

		iRerollFlag = 1;
	}
}

void CRollWindow::OnClickCoinButton()
{
	auto pGoldButton = pWindow1->GetElement<UIButton>(RID_GoldButton);
	auto pCoinButton = pWindow1->GetElement<UIButton>(RID_CoinButton);

	if (pGoldButton && pCoinButton)
	{
		pGoldButton->setSelected(false);
		pCoinButton->setSelected(true);

		iRerollFlag = 2;
	}
}

void CRollWindow::RenderTitleBox(string text, Element* pAttachedElement)
{
}

void CRollWindow::HoverRollButton(UIButton* pRollButton)
{
	RenderTitleBox("Jogar", pRollButton);
}

void CRollWindow::HandleButtons()
{
	auto pRollButton = pWindow1->GetElement<UIButton>(RID_Roll);
	auto pUnrollButton = pWindow1->GetElement<UIButton>(RID_Unroll);

	if (!bRolled[iSelected])
	{
		pRollButton->show();
		pUnrollButton->show();
	}
	else
	{

		pRollButton->hide();
		pUnrollButton->hide();
	}
}
