#pragma once

#include "Database/Database.h"

struct sod
{
	int cPoint[4];
};

class cSOD
{
public:

	void InsertClan(int ClassClan);
	void AddClanPoint(int ClassClan, int Point);
	void SaveSod();

	struct sCLAN
	{
		int ClassClan;
		int MemberCount;
		int ClanPoints;
	};

	std::map<int, sCLAN*> mClans;
	void Insert1stPlayerSod(rsPLAYINFO* lpPlayInfo);
	void MsgsTopsClanSod(rsPLAYINFO *lpPlayInfo, int TotalPoint);
	void UpdatePlayerSod(rsPLAYINFO* lpPlayInfo, int TotalPoint);

};

extern cSOD cSod;