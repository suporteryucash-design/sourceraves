#include "sinbaram/sinLinkHeader.h"
#include "cChatHandler.h"
#include "Server/onserver.h"
#include "Database/Database.h"

const char* mystristr(const char* haystack, const char* needle)
{
	if (!*needle)
	{
		return haystack;
	}
	for (; *haystack; ++haystack)
	{
		if (toupper(*haystack) == toupper(*needle))
		{
			const char* h, * n;
			for (h = haystack, n = needle; *h && *n; ++h, ++n)
			{
				if (toupper(*h) != toupper(*n))
				{
					break;
				}
			}
			if (!*n)
			{
				return haystack;
			}
		}
	}
	return 0;
}


void cChatHandler::InsertBan(rsPLAYINFO* lpPlayInfo, int Tempo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		char query[255] = { 0 };

		wsprintf(query, "INSERT INTO BanChat ([PlayerID],[PlayerName],[IP],[TempoStart],[TempoEnd],[Status]) values (?,?,?,GetDate(),DATEADD(Minute, %d, Getdate()),%d)", Tempo, 1);

		if (db->Prepare(query))
		{
			char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());
			char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());
			db->BindInputParameter(ID, 1, PARAMTYPE_String);
			db->BindInputParameter(playerName, 2, PARAMTYPE_String);
			db->BindInputParameter(lpPlayInfo->lpsmSock->szIP, 3, PARAMTYPE_String);
			db->Execute(false);
		}
		db->Close();
	}
}

void cChatHandler::DeleteBan(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());

		if (db->Prepare("DELETE FROM BanChat WHERE PlayerID=?"))
		{
			db->BindInputParameter(ID, 1, PARAMTYPE_String);
			db->Execute(false);
		}

		db->Close();
	}
}

bool cChatHandler::BanChat(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	int Status = 0;
	if (db->Open())
	{
		char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());

		if (db->Prepare("DELETE FROM BanChat WHERE PlayerID=? And GetDate() >= TempoEnd"))
		{
			db->BindInputParameter(ID, 1, PARAMTYPE_String);
			db->Execute(false);
		}

		if (db->Prepare("SELECT Status FROM BanChat Where PlayerID=?"))
		{

			db->BindInputParameter(ID, 1, PARAMTYPE_String);

			if (db->Execute())
			{

				db->GetData(&Status, 0, 1, PARAMTYPE_Integer);

				if (Status > 0)
					return TRUE;
			}
		}

		db->Close();
	}

	return FALSE;
}

bool cChatHandler::FilterChat(char* szChatCommand)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);


	if (db->Prepare("SELECT Chat FROM FilterChat"))
	{
		if (db->Execute(false))
		{
			while (db->NextRow())
			{
				char Filter[128]{};
				db->GetData(Filter, 128, 1, PARAMTYPE_String);

				if (mystristr(szChatCommand, Filter))
					return true;
			}
		}

		db->Close();
	}

	return false;
}
