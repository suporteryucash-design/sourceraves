#include "sinbaram/sinLinkHeader.h"
#include "CRelicHandler.h"
#include "Database/Database.h"
CRelicHandler cRelicHandler;


CRelicHandler* CRelicHandler::getInstance()
{
	return &cRelicHandler;
}

void CRelicHandler::SendRelicInfo(rsPLAYINFO* lpPlayInfo)
{
	PacketRelicInfo sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_RELIC_INFO;

	char PlayerName[32];
	wsprintf(PlayerName, "%s", lpPlayInfo->getName().c_str());

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{


		if (db->Prepare("IF NOT EXISTS(SELECT * FROM Reliquias WHERE PlayerName=?) BEGIN INSERT INTO Reliquias VALUES (?, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) END"))
		{
			db->BindInputParameter(PlayerName, 1, PARAMTYPE_String);
			db->BindInputParameter(PlayerName, 2, PARAMTYPE_String);
			db->Execute();
		}

		char query[256] = { 0 };
		int i = 0;
		while (i <= 11)
		{

			wsprintf(query, "SELECT Relic%d From Reliquias Where PlayerName=?", i);

			//if (db->Prepare("SELECT Relic0, Relic1, Relic2, Relic3, Relic4,Relic5,Relic6,Relic7,Relic8,Relic9,Relic10,Relic11 From Reliquias Where PlayerName=?"))
			if (db->Prepare(query))
			{
				db->BindInputParameter(PlayerName, 1, PARAMTYPE_String);

				if (db->Execute())
				{
					db->GetData(&Relic[i], 4, 1, PARAMTYPE_Integer);
					lpPlayInfo->relic[i] = Relic[i];
				}

			}
			i++;
		}

		memcpy(sPacket.bRelic, Relic, sizeof(int) * 12);
		lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
		db->Close();
	}


}

void CRelicHandler::UnlockRelic(rsPLAYINFO* lpPlayInfo, char* RelicCode)
{
	//char* Relics[] = { "rr101", "rr102", "rr103", "rr104", "rr105", "rr106", "rr107", "rr108", "rr109", "rr110", "rr111" };

	//for (int i = 0; i < _countof(Relics); i++)
	//{
	//	if (!lstrcmpi(RelicCode, Relics[i]))
	//	{
	//		lpPlayInfo->bRelic[i] = true;
	//		SendRelicInfo(lpPlayInfo);
	//		break;
	//	}
	//}
}


void CRelicHandler::UnlockRelic(rsPLAYINFO* lpPlayInfo, int Kind)
{
	char PlayerName[32];
	wsprintf(PlayerName, "%s", lpPlayInfo->getName().c_str());

	if (Kind >= 0 && Kind <= 11)
	{
		std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

		if (db->Open())
		{
			char query[256] = { 0 };

			wsprintf(query, "UPDATE Reliquias SET Relic%d=1 WHERE PlayerName=?", Kind);

			if (db->Prepare(query))
			{
				db->BindInputParameter(PlayerName, 1, PARAMTYPE_String);

				db->Execute();

				SendRelicInfo(lpPlayInfo);
			}

			db->Close();
		}

	}

}

extern int CreateCommandItem(rsPLAYINFO* lpPlayInfo, rsPLAYINFO* lpPlayInfo2, char* szItem);
extern int rsSendMessageBoxUser(rsPLAYINFO* lpPlayInfo, char* szText);

void CRelicHandler::BlockRelic(rsPLAYINFO* lpPlayInfo, int Kind)
{
	char PlayerName[32];
	wsprintf(PlayerName, "%s", lpPlayInfo->getName().c_str());
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (Kind >= 0 && Kind <= 11)
	{
		if (db->Open())
		{
			char query[256] = { 0 };

			wsprintf(query, "UPDATE Reliquias SET Relic%d=0 WHERE PlayerName=?", Kind);

			if (db->Prepare(query))
			{
				db->BindInputParameter(PlayerName, 1, PARAMTYPE_String);

				db->Execute();

				SendRelicInfo(lpPlayInfo);
			}

			db->Close();
		}

	}

	char Item[256] = { 0 };
	if (Kind >= 0 && Kind < 9)
		wsprintf(Item, "RR10%d", Kind + 1);
	else if (Kind >= 9 && Kind <= 11)
		wsprintf(Item, "RR1%d", Kind + 1);

	CreateCommandItem(lpPlayInfo, lpPlayInfo, Item);


}