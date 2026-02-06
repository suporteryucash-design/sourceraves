#pragma once

#include "..\\Shared\\roll.h"

struct ItemProperties
{
	bool bActive;
};

struct RollItem
{
	psITEM psItem;
	vector<RollPlayer> vPlayers;
	bool bRolled = false;
};

struct RollInfo
{
	DWORD RollID;
	vector<RollItem> vItems;
	map<DWORD, bool> vSerials;
	DWORD dwStartTime;
	STG_AREA* lpStgArea;
	int x, y, z;
};

class CRollHandler
{
public:
	static CRollHandler* getInstance();

	bool IsBoss(smCHAR* lpChar);

	void Main();
	void Load();

	void CreateRoll(smCHAR* lpChar, vector<psITEM> vpsItems, int x, int y, int z, STG_AREA* lpStgArea);
	void EndRoll(RollInfo* pInfo);

	bool CanRoll(DWORD Code) { return bCanRoll[Code].bActive = true; }

	void HandlePacket(rsPLAYINFO* lpPlayInfo, PacketRoll* psPacket);
private:
	vector<RollInfo> vRollInfo;
	unordered_map<DWORD, ItemProperties> bCanRoll;
};

#define ROLLHANDLER CRollHandler::getInstance()