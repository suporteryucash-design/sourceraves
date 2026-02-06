#pragma once

struct RollPlayer
{
	DWORD dwObjectSerial;
	char PlayerName[32];
	int PlayerDamage;
	int iRoll;
	int iReroll;
};

struct RollItemInfo
{
	sITEMINFO sItemInfo;

	RollPlayer PlayerInfo[10];
};
struct PacketRollInfo
{
	int size, code;

	DWORD RollID;
	RollItemInfo rItem[6];
	int iCount;
	DWORD dwRemainTime;
};
struct PacketRoll
{
	int size, code;
	DWORD RollID;
	int iChoice;
	int iItem;
	int iRerollFlag;
};