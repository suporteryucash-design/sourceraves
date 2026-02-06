#include "cSorteio.h"
#include "cSettingsWindow.h"
#include "Settings/Settings.h"
#include "ConfirmationBox\ConfirmationBox.h"
#include "CoinShop.h"
int ID = 1;
char KeysMsg[256] = { 0 };
#define MaxSorteioitens 40

cSorteio::~cSorteio()
{
	if (pWindow1)
		delete pWindow1;
}

void cSorteio::Init()
{
	ClearLoadedImages();
	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}

	BuildImages();
}

void cSorteio::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	if (pWindow1->isVisible())
	{
		sprintf_s(KeysMsg, "Quantidade de Coins: %d", cCoinShop.Coin);
		auto SetKeys = pWindow1->GetElement<UIText>(_Keys);
		SetKeys->setText(KeysMsg);
	}


	BaseX = (WinSizeX - 404) / 2;
	BaseY = (WinSizeY - 414) / 2;

	pWindow1->Render(BaseX, BaseY, WinSizeX, WinSizeY, 0, 0);
}

void cSorteio::RecvKeysFromServer(smTRANS_COMMAND * lpTransCommand)
{
	Keys = lpTransCommand->WParam;
}

void cSorteio::BuildImages()
{
	DWORD dwColor = RGB(224, 224, 224);
	char Itens[256] = { 0 };
	int cnt = 1;

	pWindow1 = new UIWindow(WindowMain, "game\\images\\SorteioItens\\window.png", 0, 0);

	pWindow1->AddElement(new UIButton(Buttons, "game\\images\\SorteioItens\\Trocar.png", "game\\images\\SorteioItens\\Trocar_.png", 145, 360, true, false, std::bind(&cSorteio::ConfirmSorteio, this)));
	pWindow1->AddElement(new UIButton(CLOSE, "game\\images\\SorteioItens\\btnclose.png", "game\\images\\SorteioItens\\btnclose_.png", 379, 6, true, false, std::bind(&cSorteio::Close, this)));
	
	for (int i = 1; i <= MaxSorteioitens; i++)
	{
		int b = i;
		if (cnt > 10) cnt = 1;  cnt++;
		sprintf_s(Itens, "game\\images\\SorteioItens\\Itens\\item%d.bmp", i);

		if (i <= 10)
		{
			auto pImage = new UIImage(ImageItens, Itens, 25 + 26 * cnt, 70);
			pWindow1->AddElement(pImage);
		}
		if (i > 10 && i <= 20)
		{
			auto pImage = new UIImage(ImageItens, Itens, 25 + 26 * cnt, 95);
			pWindow1->AddElement(pImage);
		}
		if (i > 20 && i <= 30)
		{
			auto pImage = new UIImage(ImageItens, Itens, 25 + 26 * cnt, 120);
			pWindow1->AddElement(pImage);
		}
		if (i > 30)
		{
			auto pImage = new UIImage(ImageItens, Itens, 25 + 26 * cnt, 145);
			pWindow1->AddElement(pImage);
		}
	}


	pWindow1->AddElement(new UIText(Text, "Roleta de Itens", 120, 200));
	pWindow1->AddElement(new UIText(Text, "Troque 16000 Coins Por um Item da nossa Lista", 50, 250, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "Ao Participar o Sistema Sorteará um Item", 50, 270, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "Desejo a Você uma Boa Sorte!", 50, 290, true, dwColor));
	
	
	sprintf_s(KeysMsg, "Quantidade de Chaves: %d", Keys);
	pWindow1->AddElement(new UIText(_Keys, KeysMsg, 50, 330, true));
	

	pWindow1->hide();
}

bool cSorteio::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	bool bRet = false;

	if (pWindow1->OnMouseClick(flag ? Down : Up, BaseX, BaseY, WinSizeX, WinSizeY, 0, 0))
		bRet = true;

	return bRet;
}

void cSorteio::ConfirmSorteio()
{
	sITEMINFO* lpItemInfo = 0;

	if (cCoinShop.Coin <= 16000) // coins preço
	{
		AddChatBuff("Coins Insuficientes");
		return;
	}

	
	smTRANS_COMMAND sPacket;
	sPacket.size = sizeof(smTRANS_COMMAND);
	sPacket.code = OpCode::OPCODE_SEND_SORTEIO_ITENS;
	sPacket.WParam = ID;
	smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

	pWindow1->hide();
}

