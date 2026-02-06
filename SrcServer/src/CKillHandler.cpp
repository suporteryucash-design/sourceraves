#include "CKillHandler.h"

CKillHandler cKillHandler;

CKillHandler * CKillHandler::getInstance()
{
	return &cKillHandler;
}

void CKillHandler::HandleKill(rsPLAYINFO * lpPlayInfo, rsPLAYINFO * lpPlayInfo2)
{
	int streak = 0;
	if (lpPlayInfo->dwKillTime)
	{
		if (lpPlayInfo->dwKillTime + 30000 > GetCurrentTime())
		{
			if (lpPlayInfo->iStreak[0] < 5)
				lpPlayInfo->iStreak[0]++;
			lpPlayInfo->iStreak[1]++;
			streak = lpPlayInfo->iStreak[0];
		}
		else
		{
			lpPlayInfo->iStreak[0] = 1;
			lpPlayInfo->iStreak[1]++;
			if (lpPlayInfo->iStreak[1] >= 8)
				streak = 8;
			else if (lpPlayInfo->iStreak[1] == 7)
				streak = 7;
		}

		lpPlayInfo->dwKillTime = GetCurrentTime();
	}
	else
	{
		lpPlayInfo->iStreak[0] = 1;
		lpPlayInfo->iStreak[1] = 1;
		lpPlayInfo->dwKillTime = GetCurrentTime();
	}

	if (streak < 2)
		return;

	PacketKill sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_KILL;
	sPacket.iKillerClass = lpPlayInfo->smCharInfo.JOB_CODE;
	sPacket.iKilledClass = lpPlayInfo2->smCharInfo.JOB_CODE;
	sPacket.iStreak = streak;

	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

void CKillHandler::HandleDeath(rsPLAYINFO * lpPlayInfo, rsPLAYINFO* lpPlayInfo2)
{
	lpPlayInfo->dwKillTime = 0;
	lpPlayInfo->iStreak[0] = 0;
	lpPlayInfo->iStreak[1] = 0;

	if (lpPlayInfo->iStreak[1] > 1)
	{
		PacketKill sPacket;
		sPacket.code = OpCode::OPCODE_KILL;
		sPacket.size = sizeof(sPacket);
		sPacket.iKillerClass = lpPlayInfo2->smCharInfo.JOB_CODE;
		sPacket.iKilledClass = lpPlayInfo->smCharInfo.JOB_CODE;
		sPacket.iStreak = 6;
		lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
	}
}
