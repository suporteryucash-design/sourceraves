#include "cChangeNick.h"

int PriceChangeNick = 10000;
cChangeNick::~cChangeNick()
{
	if (pWindow1)
		delete pWindow1;
}

void cChangeNick::Init()
{
	ClearLoadedImages();
	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}

	BuildImages();
}

void cChangeNick::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	if (pWindow1->isVisible())
	{
	
		auto Price = pWindow1->GetElement<UIText>(PriceCoins);
		Price->setText((char*)FormatString("Preço: %d Coins", PriceChangeNick));
	}
	BaseX = (WinSizeX - 404) / 2;
	BaseY = (WinSizeY - 331) / 2;

	pWindow1->Render(BaseX, BaseY, WinSizeX, WinSizeY, 0, 0);
}

void cChangeNick::BuildImages()
{
	DWORD dwColor = RGB(224, 224, 224);
	DWORD dwColor2 = RGB(224, 0, 0);

	pWindow1 = new UIWindow(WindowMain, "game\\images\\ChangeNick\\window.png", 0, 0);

	pWindow1->AddElement(new UIButton(ChangeNick, "game\\images\\ChangeNick\\Trocar.png", "game\\images\\ChangeNick\\Trocar.png", 130, 359, true, false, std::bind(&cChangeNick::Change, this)));
	pWindow1->AddElement(new UIButton(CLOSE, "game\\images\\ChangeNick\\close.png", "game\\images\\ChangeNick\\close.png", 375, 9, true, false, std::bind(&cChangeNick::Close, this)));

	auto Nick = new UIInput(NickName, "game\\images\\ChangeNick\\boxnick_.png", 0, 266, 0, "game\\images\\ChangeNick\\boxnick.png");
	Nick->setX(118);
	Nick->setTextArea(25, 6, 321, 71);
	Nick->setCursor(false);
	pWindow1->AddElement(Nick);


	pWindow1->AddElement(new UIText(Text, "Olá! Aqui você poderá trocar o nome de seu personagem.", 40, 56, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "Para faze-lo é muito fácil, basta digitar o novo nome", 40, 76, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "desejado e clicar no botão TROCAR NICK.", 40, 96, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "ATENÇÃO! Após efetuar a troca de nome você será", 40, 116, true, dwColor2));
	pWindow1->AddElement(new UIText(Text, "desconectado para que o novo nome seja atualizado.", 40, 136, true, dwColor2));
	pWindow1->AddElement(new UIText(PriceCoins, (char*)FormatString("Preço: %d Coins", PriceChangeNick), 40, 156, true, dwColor));

	//caracteres não permitidos
	pWindow1->AddElement(new UIText(Text,  "/  ,  {  ,  }  ,  *  ,  =  ,  ?  ,  :  ,  <  ,  > ", 40, 207, true, dwColor));

	//caracteres não permitidos
	pWindow1->AddElement(new UIText(Text, "Digite um nome com no mínimo 2 caracteres e no máximo", 40, 295, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "15 caracteres. Após digitar clique em TROCAR NOME.", 40, 315, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "ATENÇÃO! Não utilizar os caracteres citados acima!", 40, 335, true, dwColor2));

	pWindow1->hide();
}


void cChangeNick::Change()
{

	auto Nick = pWindow1->GetElement<UIInput>(NickName);


	ChangeNickPlayer sPacket;
	sPacket.code = OpCode::OPCODE_CHANGE_NICK;
	sPacket.size = sizeof(sPacket);
	sPacket.Tamanho = Nick->getText().length();
	ZeroMemory(sPacket.NickName, sizeof(sPacket.NickName));
	memcpy(sPacket.NickName, Nick->getText().c_str(), sizeof(sPacket.NickName));

	if (smWsockDataServer)
		smWsockDataServer->Send((char*)&sPacket, sPacket.size, TRUE);

	Close();

}

bool cChangeNick::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	bool bRet = false;

	if (pWindow1->OnMouseClick(flag ? Down : Up, BaseX, BaseY, WinSizeX, WinSizeY, 0, 0))
		bRet = true;

	return bRet;
}


bool cChangeNick::OnKeyChar(char Code)
{
	if (!pWindow1)
		return false;

	if (ChangeNickHandler->isOpen())
	{
		auto Nick = pWindow1->GetElement<UIInput>(NickName);

		switch (Code)
		{
		case '*':
			Nick->setText("");
			cMessageBox.ShowMessage("* Não Permitido.");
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
		}

	}
	return pWindow1->OnKeyChar(Code);
}

