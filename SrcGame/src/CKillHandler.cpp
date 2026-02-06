#include "CKillHandler.h"

CKillHandler cKillHandler;

CKillHandler * CKillHandler::getInstance()
{
	return &cKillHandler;
}

void CKillHandler::Init()
{
	BuildWindow1();
}

void CKillHandler::Main()
{
	if (!pWindow1)
		return;

	if (dwKillTime && dwKillTime + 3500 < GetCurrentTime())
	{
		if (pWindow1->isVisible())
			pWindow1->hide();

		dwKillTime = 0;
	}
}

void CKillHandler::Render()
{
	if (!pWindow1)
		return;
	
	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->Render(0, 0, WinSizeX, WinSizeY, 0, 0);
}

void CKillHandler::HandlePacket(PacketKill * psPacket)
{
	if (!pWindow1)
		return;
	dwKillTime = GetCurrentTime();

	auto pMyClass = pWindow1->GetElement<UIImage>(1);
	auto pStreak = pWindow1->GetElement<UIImage>(2);
	auto pOponentClass = pWindow1->GetElement<UIImage>(3);

	if (pMyClass && pStreak && pOponentClass)
	{
		char buff[255];
		wsprintf(buff, "game\\kill\\image\\class%d.png", psPacket->iKillerClass);
		pMyClass->SetImage(buff);
		wsprintf(buff, "game\\kill\\image\\class%d.png", psPacket->iKilledClass);
		pOponentClass->SetImage(buff);
		wsprintf(buff, "game\\kill\\image\\kt%d.png", psPacket->iStreak - 1);
		pStreak->SetImage(buff);

		PlayWav2(12 + psPacket->iStreak - 1,0, 400, 999999);

		pWindow1->show();
	}
}

void CKillHandler::BuildWindow1()
{
	pWindow1 = new UIWindow(0, (WinSizeX - 580) / 2, 50, 580, 120);

	pWindow1->AddElement(new UIImage(1, "game\\kill\\image\\class1.png", 0, 15));
	pWindow1->AddElement(new UIImage(2, "game\\kill\\image\\kt1.png", 90, 0));
	pWindow1->AddElement(new UIImage(3, "game\\kill\\image\\class1.png", 490, 15));

	pWindow1->hide();
}
