#include "sinbaram/sinLinkHeader.h"
#include "Server/onserver.h"
#include "cModHandler.h"
#include "Database/Database.h"



void cModHandler::InsertDB(char* playerName, int IdMod)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		char query[255] = { 0 };

		if (db->Prepare("INSERT INTO Moderadores ([PlayerName],[IdMod]) values (?,?)"))
		{
			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			db->BindInputParameter(&IdMod, 2, PARAMTYPE_Integer);
			db->Execute(false);
		}
		db->Close();
	}
}

void cModHandler::DeleteDB(char* playerName)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		if (db->Prepare("DELETE FROM Moderadores WHERE PlayerName=?"))
		{
			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			db->Execute();
		}

		db->Close();
	}
}


void cModHandler::IsMod(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	smTRANS_MODERADORES sPacket;
	sPacket.code = OpCode::OPCODE_MODERADORES;
	sPacket.size = sizeof(sPacket);

	if (db->Open())
	{
		
		if (db->Prepare("SELECT * FROM Moderadores Where PlayerName = ?"))
		{
			char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());

			db->BindInputParameter(playerName, 1, PARAMTYPE_String);

			if (db->Execute())
			{

				db->GetData(&IdMod, 4, 2, PARAMTYPE_Integer);

				sPacket.Mod = IdMod;
				sPacket.Ativo = TRUE;

				lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
			}
		}

		db->Close();
	}

}



bool cModHandler::returnMod(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{

		if (db->Prepare("SELECT * FROM Moderadores Where PlayerName = ?"))
		{
			char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());

			db->BindInputParameter(playerName, 1, PARAMTYPE_String);

			if (db->Execute()) return true;
		}

		db->Close();
	}

	return false;
}

extern int SendQuickMessage(rsPLAYINFO* lpPlayInfo, char* szMessage);
extern char* FormatString(char* fmt, ...);

void cModHandler::ModOn(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);


	if (db->Open())
	{

		if (db->Prepare("SELECT PlayerName FROM Moderadores"))
		{
			if (db->Execute(false))
			{

				while (db->NextRow())
				{
					char playerName[32];

					db->GetData(playerName, 32, 1, PARAMTYPE_String);

					rsPLAYINFO* lpPlayInfo1 = FindUserFromName(playerName);

					if (lpPlayInfo1)
						SendQuickMessage(lpPlayInfo, FormatString("Moderador[%s] está Online!", playerName));

				}

			}
		}

		db->Close();
	}
}


