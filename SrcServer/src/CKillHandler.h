#pragma once

#include "sinbaram/sinLinkHeader.h"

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

	void HandleKill(rsPLAYINFO* lpPlayInfo, rsPLAYINFO* lpPlayInfo2);
	void HandleDeath(rsPLAYINFO* lpPlayInfo, rsPLAYINFO* lpPlayInfo2);
};

#define KILLHANDLER CKillHandler::getInstance()