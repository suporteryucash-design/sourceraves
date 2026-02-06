#include "LoteriaCoins.h"
#include "cSettingsWindow.h"
#include "Settings/Settings.h"
#include "ConfirmationBox\ConfirmationBox.h"

int returnID = 1;
LoteriaCoins::~LoteriaCoins()
{
	if (pWindow1)
		delete pWindow1;
}

void LoteriaCoins::Init()
{
	ClearLoadedImages();
	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}

	BuildImages();
}

void LoteriaCoins::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	BaseX = (WinSizeX - 404) / 2;
	BaseY = (WinSizeY - 414) / 2;

	pWindow1->Render(BaseX, BaseY, WinSizeX, WinSizeY, 0, 0);
}

void LoteriaCoins::BuildImages()
{
	pWindow1 = new UIWindow(-1, "game\\images\\Lottery\\window.png", 0, 0);
		
	pWindow1->AddElement(new UIButton(-2, "game\\images\\Lottery\\btnclose.png", "game\\images\\Lottery\\btnclose_.png", 361, 17, true, false, std::bind(&LoteriaCoins::Close, this)));
	
	pWindow1->AddElement(new UIButton(-3, "game\\images\\Lottery\\Start.png", "game\\images\\Lottery\\Start_.png", 160, 372, true, false, std::bind(&LoteriaCoins::RecvConfirm, this)));

	pWindow1->AddElement(new UIText(0, "Bem vindo(a) a Loteria:", 140, 65, true));
	pWindow1->AddElement(new UIText(0, "Ao Participar do Evento será Retirado 100 coins.", 45, 95, true));
	pWindow1->AddElement(new UIText(0, "No final do Evento será Somado Todos Participantes.", 45, 115, true));

	pWindow1->AddElement(new UIText(0, "Exemplo:", 175, 145, true));
	pWindow1->AddElement(new UIText(0, "30 Participantes 30x100 = 3.000 - 15% Imposto.", 45, 175, true));
	pWindow1->AddElement(new UIText(0, "Então o Ganhador Receberá 2.550 coins.", 45, 195, true));

	pWindow1->AddElement(new UIText(0, "Regras:", 175, 225, true));
	pWindow1->AddElement(new UIText(0, "1-> Podendo participar apenas 1 vez a cada Evento.", 45, 245, true));
	pWindow1->AddElement(new UIText(0, "2-> Ter Coins Suficientes...", 45, 265, true));

	pWindow1->AddElement(new UIText(0, "#Boa Sorte!", 45, 305, true));

//	BuildTexts();

	pWindow1->hide();
}

bool LoteriaCoins::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	bool bRet = false;

	if (pWindow1->OnMouseClick(flag ? Down : Up, BaseX, BaseY, WinSizeX, WinSizeY, 0, 0))
		bRet = true;

	return bRet;
}

void LoteriaCoins::ConfirmEnterLottery()
{
	smTRANS_COMMAND sPacket;
	sPacket.size = sizeof(smTRANS_COMMAND);
	sPacket.code = OpCode::OPCODE_SEND_LOTTETY_COINS;
	sPacket.WParam = returnID ;
	smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

	pWindow1->hide();
}

void LoteriaCoins::RecvConfirm()
{
	cMessageBox.ShowMessage3(MESSAGE_PARTICIPAR_SORTEIO, "Deseja Participar?");
}

