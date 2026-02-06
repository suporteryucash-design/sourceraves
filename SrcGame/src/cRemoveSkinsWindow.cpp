#include "cRemoveSkinsWindow.h"



cRemoveSkins::~cRemoveSkins()
{
	if (pWindow1)
		delete pWindow1;
}

void cRemoveSkins::Init()
{
	ClearLoadedImages();
	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}


	BuildImages();
}


bool cRemoveSkins::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	return pWindow1->OnMouseClick(flag ? Down : Up, 0, 0, WinSizeX, WinSizeY, 0, 0);
}


void cRemoveSkins::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	auto Coins = pWindow1->GetElement<UICheckbox>(2);
	auto Gold = pWindow1->GetElement<UICheckbox>(3);
	auto pPriceCoins = pWindow1->GetElement<UIText>(4);
	auto pPriceGold = pWindow1->GetElement<UIText>(5);

	if (Coins->getSelected()) Gold->setSelected(false);
	else if (Gold->getSelected()) Coins->setSelected(false);


	pPriceCoins->setText(FormatString("%d", PriceCoinsRemoveSkins));
	pPriceGold->setText(FormatString("%d", PriceGoldRemoveSkins));

	pWindow1->Render(0, 0, WinSizeX, WinSizeY, 0, 0);
}

void cRemoveSkins::Close()
{

	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(1);
	if (pMainFrame)
	{
		if (pMainFrame->getItem()->Flag)
		{
			pMainFrame->pickItem(&MouseItem);
			cInvenTory.AutoSetInvenItem(&MouseItem);

		}
	}


	pWindow1->hide();

}


void cRemoveSkins::BuildImages()
{
	pWindow1 = new UIWindow(0, "game\\Images\\RemoveSkins\\background.png", 0, 0);
	pWindow1->setHeight(pWindow1->getHeight() + 50);
	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);

	pWindow1->AddElement(new UIButton(0, "game\\Images\\RemoveSkins\\close.png", "game\\Images\\RemoveSkins\\close_.png", 345, 10, true, false, std::bind(&cRemoveSkins::Close, this)));
	//pWindow1->AddElement(new UIButton(0, "game\\Images\\Manufacture\\help.png", "game\\Images\\Manufacture\\help_.png", 303, 19, true, false, std::bind(&CManufactureWindow::Help, this)));
	pWindow1->AddElement(new UIButton(0, "game\\Images\\RemoveSkins\\bnt_remove.png", "game\\Images\\RemoveSkins\\bnt_remove_.png", 117, 189, true, false, std::bind(&cRemoveSkins::OnButtonGetClick, this)));

	pWindow1->AddElement(new UICheckbox(2, 277, 111, "game\\images\\RemoveSkins\\checkbox.png", "game\\images\\RemoveSkins\\checkbox_.png", "", true, true, true));

	pWindow1->AddElement(new UICheckbox(3, 277, 139, "game\\images\\RemoveSkins\\checkbox.png", "game\\images\\RemoveSkins\\checkbox_.png", "", true, false, true));

	pWindow1->AddElement(new UIText(4, "", 185, 111, true));
	pWindow1->AddElement(new UIText(5, "", 185, 139, true));

	auto pMainFrame = new UIItemFrame(1, 51, 82, 72, 92);
	pMainFrame->setPutItem(true);
	pMainFrame->setPickFunc(std::bind(&cRemoveSkins::OnPickRecipe, this));
	pWindow1->AddElement(pMainFrame);


	pWindow1->hide();
}



void cRemoveSkins::OnPickRecipe()
{
	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(1);
	if (pMainFrame)
	{
		if (pMainFrame->getItem()->Flag)
		{
			pMainFrame->pickItem(&MouseItem);
			cInvenTory.AutoSetInvenItem(&MouseItem);

		}
	}


}

void cRemoveSkins::OnButtonGetClick()
{
	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(1);
	auto Coins = pWindow1->GetElement<UICheckbox>(2);
	auto Gold = pWindow1->GetElement<UICheckbox>(3);
	sITEM* sItem = pMainFrame->getItem();

	if (sItem->Flag)
	{
		if (!cInvenTory.CheckSetEmptyArea(sItem))
		{
			cMessageBox.ShowMessageEvent("Você não tem Espaço no Inventario!");
			return;
		}

		if (!cInvenTory.CheckSetOk(sItem, 1))
		{
			cMessageBox.ShowMessageEvent("Você ja ultrapassou o limite do peso!");
			return;
		}


		if (sItem->sItemInfo.SpecialItemFlag[2] != ITEM_KIND_SKIN)
		{
			cMessageBox.ShowMessageEvent("Item sem Skin!");
			return;
		}

		if (Gold->getSelected() && sinChar->Money < PriceGoldRemoveSkins)
		{
			cMessageBox.ShowMessageEvent("Você não tem gold suficiente.");
			return;
		}

		if (Gold->getSelected())
			sinMinusMoney(PriceGoldRemoveSkins);

		PacketSendRemoveSkin sPacket;
		sPacket.code = OpCode::OPCODE_SEND_REMOVESKIN;
		sPacket.size = sizeof(sPacket);
		sPacket.Coins = Coins->getSelected() ? TRUE : FALSE;
		memcpy(&sPacket.vInfoSkin, &sItem->sItemInfo, sizeof(sITEMINFO));

		smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

	}


}


void cRemoveSkins::Reset(PacketSendRemoveSkin* psPacket)
{
	if (psPacket->SucessoCoins)
	{
		auto pMainFrame = pWindow1->GetElement<UIItemFrame>(1);
		sITEM* sItem = pMainFrame->getItem();
		if (sItem->Flag)
			ZeroMemory(sItem, sizeof(sITEM));

		Close();
	}
	else
		Close();
}