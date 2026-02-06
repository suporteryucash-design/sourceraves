#include "sinbaram/sinLinkHeader.h"
#include "newSod.h"
#include "File/File.h"
#include <iostream>

using namespace std;

cSOD cSod;

extern int rsSendMessageAll(char* szText, DWORD dwColor);

void cSOD::InsertClan(int ClassClan)
{
	if (!ClassClan)
		return;

	sCLAN* sClan = 0;
	std::map<int, sCLAN*>::iterator it = mClans.find(ClassClan);

	if (it != mClans.end())
	{
		sClan = it->second;
		sClan->MemberCount++;
	}
	else
	{
		sClan = new sCLAN;
		sClan->ClassClan = ClassClan;
		sClan->MemberCount = 1;
		sClan->ClanPoints = 0;

		mClans.insert(std::pair<int, sCLAN*>(ClassClan, sClan));
	}
}

void cSOD::AddClanPoint(int ClassClan, int Point)
{
	if (!ClassClan)
		return;

	sCLAN* sClan = 0;
	std::map<int, sCLAN*>::iterator it = mClans.find(ClassClan);

	if (it != mClans.end())
	{
		sClan = it->second;
		sClan->ClanPoints += Point;
	}
}

void cSOD::SaveSod()
{
	File server("cServer/ConfigServer.ini");
	for (auto it : mClans)
	{
		sCLAN* sClan = it.second;
		if (sClan->MemberCount >= server.readInt("Server", "SodPlayerMin"))
		{
			std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_ClanDB);

			if (db->Open())
			{
				if (db->Prepare("UPDATE CL SET Cpoint = CASE WHEN Cpoint < ? THEN ? ELSE Cpoint END WHERE MIconCnt=?"))
				{
					db->BindInputParameter(&sClan->ClanPoints, 1, PARAMTYPE_Integer);
					db->BindInputParameter(&sClan->ClanPoints, 2, PARAMTYPE_Integer);
					db->BindInputParameter(&sClan->ClassClan, 3, PARAMTYPE_Integer);
					db->Execute();
				}

				db->Close();
			}

			delete sClan;
			sClan = 0;
		}
	}

	mClans.clear();
}

void cSOD::UpdatePlayerSod(rsPLAYINFO* lpPlayInfo, int TotalPoint)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	int GetScore;

	if (db->Open())
	{
		char playerName[32];
		lstrcpy(playerName, lpPlayInfo->getName().c_str());

		if (db->Prepare("SELECT * FROM PlayerSod WHERE Name=?"))
		{
			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			if (db->Execute())
				db->GetData(&GetScore, 0, 3, PARAMTYPE_Integer);
		}

		if (TotalPoint < GetScore) return;

		if (db->Prepare("UPDATE PlayerSod SET Points = ? WHERE Name = ?"))
		{
			db->BindInputParameter(&TotalPoint, 1, PARAMTYPE_Integer);
			db->BindInputParameter(playerName, 2, PARAMTYPE_String);
			db->Execute();
		}
		db->Close();
	}
}

void cSOD::Insert1stPlayerSod(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		if (db->Prepare("IF NOT EXISTS(SELECT * FROM PlayerSod WHERE Name=?) BEGIN INSERT INTO PlayerSod VALUES (?,?,0,?,GETDATE()) END "))
		{
			char playerAccount[32];
			char playerName[32];
			lstrcpy(playerAccount, lpPlayInfo->getAccount().c_str());
			lstrcpy(playerName, lpPlayInfo->getName().c_str());

			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			db->BindInputParameter(playerAccount, 2, PARAMTYPE_String);
			db->BindInputParameter(playerName, 3, PARAMTYPE_String);
			db->BindInputParameter(&lpPlayInfo->smCharInfo.JOB_CODE, 4, PARAMTYPE_Integer);
			db->Execute();
		}
		db->Close();
	}
}
