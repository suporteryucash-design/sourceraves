#include "sinbaram/sinLinkHeader.h"
#include "cPostBoxWindow.h"
#include "cDistribuidorWindow.h"

extern bool isMousePos(int x, int y, int w, int h);

int PriceChangePostBox = 1000;
cPostBox::~cPostBox()
{
	if (pWindow1)
		delete pWindow1;
}

void cPostBox::Init()
{
	ClearLoadedImages();

	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}

	BuildImages();

}

void cPostBox::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	auto Price = pWindow1->GetElement<UIText>(PRICEGOLD);
	Price->setText((char*)FormatString("%d", PriceChangePostBox));

	pWindow1->Render(0, 0, WinSizeX, WinSizeY, 0, 0);

}

void cPostBox::BuildImages()
{

	pWindow1 = new UIWindow(POST_WINDOWN, "game\\images\\Distribuidor\\background_postbox.png", 0, 0);
	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);

	pWindow1->AddElement(new UIButton(POST_CLOSE, "game\\images\\Distribuidor\\fechar.png", "game\\images\\Distribuidor\\fechar_.png", 356, 6, true, false, std::bind(&cPostBox::Close, this)));

	pWindow1->AddElement(new UIButton(POST_DISTRIBUIDOR, "game\\images\\Distribuidor\\menu_dist.png", "game\\images\\Distribuidor\\menu_dist_.png", 24, 42, true, false, std::bind(&cPostBox::OpenDistribuidor, this)));
	pWindow1->AddElement(new UIImage(POST_ENVIARITEM, "game\\images\\Distribuidor\\menu_invitem_.png", 204, 42));

	pWindow1->AddElement(new UIButton(BNT_ENVIAR, "game\\images\\Distribuidor\\enviar.png", "game\\images\\Distribuidor\\enviar_.png", 123, 324, true, false, std::bind(&cPostBox::SendItem, this)));
	pWindow1->AddElement(new UIButton(CHECKPOSTBOX, "game\\images\\Distribuidor\\verificar.png", "game\\images\\Distribuidor\\verificar_.png", 234, 291, true, false, std::bind(&cPostBox::CheckPostBox, this)));

	pWindow1->AddElement(new UIText(PRICEGOLD, (char*)FormatString("%d", PriceChangePostBox), 156, 229, true, RGB(224, 224, 224)));

	auto pMainFrame = new UIItemFrame(PUTITEM, 161, 109, 66, 88);
	pMainFrame->setPutItem(true);
	pWindow1->AddElement(pMainFrame);

	auto Nick = new UIInput(BOXNICKNAME, "game\\images\\Distribuidor\\boxnick.png", 0, 291, 0, "game\\images\\Distribuidor\\boxnick_.png");
	Nick->setX(51);
	Nick->setTextArea(30, 5, 110, 29);
	Nick->setCursor(false);
	pWindow1->AddElement(Nick);

	pWindow1->hide();
}

void cPostBox::SendItem()
{
	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(PUTITEM);
	auto Nick = pWindow1->GetElement<UIInput>(BOXNICKNAME);
	sITEM* pItem = pMainFrame->getItem();

	if (!isTrue)
	{
		cMessageBox.ShowMessageEvent("Verifique o Nick.");
		return;

	}
	if (sinChar->Money < PriceChangePostBox)
	{
		cMessageBox.ShowMessageEvent("Você não tem gold suficiente.");
		return;
	}
	if ((pItem->sItemInfo.CODE & sinITEM_MASK2) == sinPM1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinPL1 || (pItem->sItemInfo.CODE & sinITEM_MASK2) == sinPS1)
	{
		cMessageBox.ShowMessageEvent("Poções não podem ser enviado.");
		return;
	}
	
	PacketPostBox sPacket = {};
	sPacket.code = OpCode::OPCODE_POSTBOX;
	sPacket.size = sizeof(sPacket);

	if (pItem->Flag)
	{
		//Info dos Itens
		lstrcpy(sPacket.ItemCode, pItem->LastCategory);
		lstrcpy(sPacket.ItemName, pItem->sItemInfo.ItemName);
		sPacket.Head = pItem->sItemInfo.ItemHeader.Head;
		sPacket.ChkSum = pItem->sItemInfo.ItemHeader.dwChkSum;
		sPacket.Code = pItem->sItemInfo.CODE;

;		sPacket.Tamanho = Nick->getText().length();
		ZeroMemory(sPacket.NickName, sizeof(sPacket.NickName));
		memcpy(sPacket.NickName, Nick->getText().c_str(), sizeof(sPacket.NickName));
		memcpy(&sPacket.pbItem, pItem, sizeof(sITEM));

		ZeroMemory(pItem, sizeof(sITEM));

		sinMinusMoney(PriceChangePostBox);

		smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);
		Nick->setText("");
		isTrue = FALSE;
	}

	Close();

}

void cPostBox::CheckPostBox()
{

	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(PUTITEM);
	auto Nick = pWindow1->GetElement<UIInput>(BOXNICKNAME);

	sITEM* pItem = pMainFrame->getItem();
	PacketPostBox sPacket = {};
	sPacket.code = OpCode::OPCODE_GET_POSTBOX;
	sPacket.size = sizeof(sPacket);

	if (pItem->Flag)
	{
		sPacket.Tamanho = Nick->getText().length();
		ZeroMemory(sPacket.NickName, sizeof(sPacket.NickName));
		memcpy(sPacket.NickName, Nick->getText().c_str(), sizeof(sPacket.NickName));
		smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);
	}

}

bool cPostBox::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	bool bRet = false;

	if (pWindow1->OnMouseClick(flag ? Down : Up, 0, 0, WinSizeX, WinSizeY, 0, 0))
		bRet = true;


	return bRet;
}


bool cPostBox::OnKeyChar(char Code)
{
	if (!pWindow1)
		return false;

	if (POSTBOXWINDOW->isOpen())
	{
		auto Nick = pWindow1->GetElement<UIInput>(BOXNICKNAME);

		switch (Code)
		{
		case '*':
			Nick->setText("");
			cMessageBox.ShowMessage(" Não Permitido.");
			break;
		case VK_SPACE:
			Nick->setText("");
			cMessageBox.ShowMessage("Espaço Não Permitido.");
			break;
		case '/':
			Nick->setText("");
			cMessageBox.ShowMessage("/ Não Permitido.");
			break;
		case '-':
			Nick->setText("");
			cMessageBox.ShowMessage("- Não Permitido.");
			break;
		case '.':
			Nick->setText("");
			cMessageBox.ShowMessage(". Não Permitido.");
			break;
		case '=':
			Nick->setText("");
			cMessageBox.ShowMessage("= Não Permitido.");
			break;
		case '{':
			Nick->setText("");
			cMessageBox.ShowMessage("{ Não Permitido.");
			break;
		case '}':
			Nick->setText("");
			cMessageBox.ShowMessage("} Não Permitido.");
			break;
		case '?':
			Nick->setText("");
			cMessageBox.ShowMessage("? Não Permitido.");
			break;
		case ':':
			Nick->setText("");
			cMessageBox.ShowMessage(": Não Permitido.");
			break;
		case '<':
			Nick->setText("");
			cMessageBox.ShowMessage("< Não Permitido.");
			break;
		case '>':
			Nick->setText("");
			cMessageBox.ShowMessage("> Não Permitido.");
			break;
		case '|':
			Nick->setText("");
			cMessageBox.ShowMessage("| Não Permitido.");
			break;
		case ' \ ':
			Nick->setText("");
			cMessageBox.ShowMessage("\ Não Permitido.");
			break;
		case '!':
			Nick->setText("");
			cMessageBox.ShowMessage("! Não Permitido.");
			break;
		case '(':
			Nick->setText("");
			cMessageBox.ShowMessage("( Não Permitido.");
			break;
		case ')':
			Nick->setText("");
			cMessageBox.ShowMessage(") Não Permitido.");
			break;
		case ',':
			Nick->setText("");
			cMessageBox.ShowMessage(", Não Permitido.");
			break;
		case ';':
			Nick->setText("");
			cMessageBox.ShowMessage("; Não Permitido.");
			break;
		case '+':
			Nick->setText("");
			cMessageBox.ShowMessage("+ Não Permitido.");
			break;
		case '_':
			Nick->setText("");
			cMessageBox.ShowMessage("_ Não Permitido.");
			break;
		}

	}

	return pWindow1->OnKeyChar(Code);
}

void cPostBox::OpenDistribuidor()
{
	DISTRIBUIDORWINDOW->Open();
	Close();
}