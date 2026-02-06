#include "cChangeItem.h"
#include "ConfirmationBox\ConfirmationBox.h"

cChangeItem::~cChangeItem()
{
	if (pWindow1)
		delete pWindow1;
}

void cChangeItem::Init()
{
	ClearLoadedImages();
	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}


	BuildImages();
}


bool cChangeItem::OnMouseScroll(int zDelta)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;
	return pWindow1->OnMouseScroll(zDelta, 0, 0, WinSizeX, WinSizeY, 0, 0);
}

bool cChangeItem::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	return pWindow1->OnMouseClick(flag ? Down : Up, 0, 0, WinSizeX, WinSizeY, 0, 0);
}

void cChangeItem::Open(PacketChangeItem* psPacket)
{
	pWindow1->show();
	Coins = psPacket->Coins;
	cMessageBox.ShowMessage("Obs: O item virá com respec do seu personagem");
}

void cChangeItem::Resize()
{
	if (!pWindow1)
		return;

	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);
}


void cChangeItem::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;


	auto pFichas = pWindow1->GetElement<UIText>(Change_Coins);
	auto pPriceFichas = pWindow1->GetElement<UIText>(Change_PriceCoins);
	pFichas->setText(FormatString("%d", Coins));
	pPriceFichas->setText(FormatString("%d", PriceChangeItem));

	pWindow1->Render(0, 0, WinSizeX, WinSizeY, 0, 0);
}

void cChangeItem::Close()
{

	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(Change_GetItem);
	if (pMainFrame)
	{
		if (pMainFrame->getItem()->Flag)
		{
			pMainFrame->pickItem(&MouseItem);
			cInvenTory.AutoSetInvenItem(&MouseItem);

		}
	}

	auto pPreviewWindow = pWindow1->GetElement<UIWindow>(Change_ReviewItens);
	if (pPreviewWindow)
	{
		for (int i = 0; i < 8; i++)
			pPreviewWindow->RemoveElementByID(i);

		vResultItems.clear();

	}

	start = false;
	pWindow1->hide();

}

void cChangeItem::HandlePacket(PacketChangeItem* psPacket)
{

	int count = 0;
	auto pPreviewWindow = pWindow1->GetElement<UIWindow>(Change_ReviewItens);
	sITEM Item;

	if (pPreviewWindow)
	{
		for (int i = 0; i < 8; i++)
			pPreviewWindow->RemoveElementByID(i);

		vResultItems.clear();
		ZeroMemory(&Item, sizeof(sITEMINFO));

		for (int i = 0; i < psPacket->Count; i++)
		{

			for (int cnt = 0; cnt < MAX_ITEM; cnt++)
			{
				if (sItem[cnt].CODE == psPacket->InfoChangeItem[i].ResultItem.CODE)
				{

					memcpy(&Item, &sItem[cnt], sizeof(sITEM));
					memcpy(&Item.sItemInfo, &psPacket->InfoChangeItem[i].ResultItem, sizeof(sITEMINFO));
					break;
				}
			}


			int w = (Item.w * 21) / 100;
			int h = (Item.h * 21) / 100;


			vResultItems.push_back(Item);
			auto pItem = (vResultItems.end() - 1)._Ptr;
			auto pTitle = new UIText(Change_NameItem, pItem->sItemInfo.ItemName, 30 + (168 * (count % 2)), 18 + (145 * (count / 2)));
			auto pBgItem = new UIImage(Change_BgItem, "Game\\Images\\ChangeItem\\bg_item.png", 5 + (168 * (count % 2)), 15 + (145 * (count / 2)));
			auto pImage = new UIImage(Change_DrawItens, (char*)FormatString("image\\Sinimage\\Items\\%s\\it%s.bmp", pItem->ItemFilePath, pItem->DorpItem), 86 + (168 * (count % 2)), 20 + (145 * (count / 2)), pItem->w - w, pItem->h - h/*, std::bind(&cChangeItem::OnPreviewHover, this, pItem)*/);
			auto pButton = new UIButton(Change_Button, "Game\\Images\\ChangeItem\\xxx.png", "Game\\Images\\ChangeItem\\xxx.png", 48 + (168 * (count % 2)), 124 + (145 * (count / 2)), true, false, std::bind(&cChangeItem::OnButtonGetClick, this, pItem));

			pImage->setX(pImage->getX() + ((0 - pImage->getWidth()) / 2));
			pImage->setY(pImage->getY() + ((96 - pImage->getHeight()) / 2));

			pPreviewWindow->AddElement(pBgItem);
			pPreviewWindow->AddElement(pImage);
			pPreviewWindow->AddElement(pButton);
			pPreviewWindow->AddElement(pTitle);

			count++;
		}

	}





}


void cChangeItem::BuildImages()
{
	pWindow1 = new UIWindow(Change_Window, "Game\\Images\\ChangeItem\\background.png", 0, 0);
	pWindow1->setHeight(pWindow1->getHeight() + 50);
	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);

	pWindow1->AddElement(new UIButton(Change_Close, "Game\\Images\\ChangeItem\\close.png", "Game\\Images\\ChangeItem\\close_.png", 342, 6, true, false, std::bind(&cChangeItem::Close, this)));
	//pWindow1->AddElement(new UIButton(0, "Game\\GUI\\Manufacture\\help.png", "Game\\GUI\\Manufacture\\help_.png", 303, 19, true, false, std::bind(&CManufactureWindow::Help, this)));


	pWindow1->AddElement(new UIText(Change_Coins, "Seus Coins", 230, 82, true));
	pWindow1->AddElement(new UIText(Change_PriceCoins, "Preco da troca de item em Coins", 230, 128, true));

	auto pMainFrame = new UIItemFrame(Change_GetItem, 81, 60, 70, 95);
	pMainFrame->setPutItem(true);
	pMainFrame->setPutFunc(std::bind(&cChangeItem::onPutItem, this, pMainFrame));
	pMainFrame->setPickFunc(std::bind(&cChangeItem::OnPickRecipe, this));
	pWindow1->AddElement(pMainFrame);

	auto pPreviewWindow = new UIWindow(Change_ReviewItens, 12, 184, 351, 254);
	auto pScroll = new UIVerticalScroll(Change_Scroll, 341, 5, 0, 250, 0, 0);
	pScroll->hide();
	pPreviewWindow->SetScrollBar(pScroll);
	pWindow1->AddElement(pPreviewWindow);


	pWindow1->hide();
}

void cChangeItem::onPutItem(UIItemFrame* pItemFrame)
{
	sITEM* pItem = pItemFrame->getItem();

	PacketChangeItem sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_GET_ITEM;

	memcpy(&sPacket.GetChangeItem.vInfoItem, &pItem->sItemInfo, sizeof(sITEMINFO));
	lstrcpy(sPacket.GetChangeItem.ItemCode, pItem->LastCategory);

	smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

}

void cChangeItem::OnPickRecipe()
{
	auto pPreviewWindow = pWindow1->GetElement<UIWindow>(Change_ReviewItens);

	if (pPreviewWindow)
	{
		for (int i = 0; i < 8; i++)
			pPreviewWindow->RemoveElementByID(i);

		vResultItems.clear();
	}

}

void cChangeItem::OnButtonGetClick(sITEM* pItem)
{
	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(Change_GetItem);
	sITEM* sItem = pMainFrame->getItem();

	if (sItem->Flag)
	{
		if (!cInvenTory.CheckSetEmptyArea(pItem))
		{
			cMessageBox.ShowMessageEvent("Você não tem Espaço no Inventario!");
			return;
		}

		if (!cInvenTory.CheckSetOk(pItem, 1))
		{
			cMessageBox.ShowMessageEvent("Você ja ultrapassou o limite do peso!");
			return;
		}

		if (sItem->sItemInfo.SpecialItemFlag[2] == ITEM_KIND_SKIN)
		{
			cMessageBox.ShowMessageEvent("O item não pode ter Skin!");
			return;
		}

		if (sItem->sItemInfo.ItemAgingNum[0] < 9 && sItem->sItemInfo.ItemKindCode != 1)
		{
			cMessageBox.ShowMessageEvent("O item tem que estar Mixado ou aging + 10!");
			return;
		}


		PacketCreateChangeItem sPacket;
		sPacket.code = OpCode::OPCODE_CHANGEITEM_ITEM;
		sPacket.size = sizeof(sPacket);

		lstrcpy(sPacket.GetChangeItem.ItemCode, pItem->LastCategory);

		smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

	}


}


void cChangeItem::Reset(PacketCreateChangeItem* psPacket)
{
	if (psPacket->GetChangeItem.Sucesso)
	{
		auto pMainFrame = pWindow1->GetElement<UIItemFrame>(Change_GetItem);
		sITEM* sItem = pMainFrame->getItem();
		if (sItem->Flag)
			ZeroMemory(sItem, sizeof(sITEM));

		Close();
	}
	else
		Close();
}


void cChangeItem::OnPreviewHover(sITEM* pItem)
{
	int bkpx = pItem->x;
	int bkpy = pItem->y;
	pItem->x = pCursorPos.x;
	pItem->y = pCursorPos.y;
	cItem.ShowItemInfo(pItem, 1);
	sinShowItemInfoFlag = 1;
	pItem->x = bkpx;
	pItem->y = bkpy;
}

