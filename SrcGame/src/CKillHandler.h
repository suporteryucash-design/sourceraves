#pragma once

#include "UILinker.h"
struct PacketKill
{
	int size, code;

	int iStreak;
	int iKillerClass;
	int iKilledClass;
};

class CKillHandler
{
public:
	static CKillHandler* getInstance();

	void Init();
	void Main();
	void Render();

	void HandlePacket(PacketKill* psPacket);

protected:
	void BuildWindow1();

private:
	UIWindow* pWindow1;
	DWORD dwKillTime;
};

#define KILLHANDLER CKillHandler::getInstance()