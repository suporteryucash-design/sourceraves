#include "sinbaram/sinLinkHeader.h"
#include "Server/onserver.h"
#include "cVipHandler.h"
#include "Database/Database.h"

extern int SendQuickMessage(rsPLAYINFO* lpPlayInfo, char* szMessage);
extern int rsSendMessageAll(char* szText, DWORD dwColor);
extern char* FormatString(char* fmt, ...);

void cVipHandler::InsertDB(rsPLAYINFO* lpPlayInfo, int IdVip)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());

	if (db->Open())
	{
		char query[255] = { 0 };

		wsprintf(query, "INSERT INTO Vip  ([PlayerName],[IdVIp],[DateStart],[DateEnd]) values (?,?,GetDate(),DATEADD(DAY, %d, Getdate()))", 30);

		if (db->Prepare(query))
		{
			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			db->BindInputParameter(&IdVip, 2, PARAMTYPE_Integer);
			db->Execute(false);
		}
		db->Close();
	}

	smTRANS_VIP sPacket;
	sPacket.code = OpCode::OPCODE_VIP;
	sPacket.size = sizeof(sPacket);
	sPacket.Vip = IdVip;
	sPacket.Ativo = TRUE;

	SendQuickMessage(lpPlayInfo, "/comandos para ver suas recompensas do VIP.");

	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
	rsSendMessageAll(FormatString("Player[%s] faz parte da Classe VIP agora :)", playerName), 3);
}

void cVipHandler::IsVIp(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	smTRANS_VIP sPacket;
	sPacket.code = OpCode::OPCODE_VIP;
	sPacket.size = sizeof(sPacket);

	if (db->Open())
	{
		if (db->Prepare("DELETE FROM Vip Where PlayerName = ? And GetDate() >= DateEnd"))
		{
			char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());

			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			db->Execute(false);
		}

		if (db->Prepare("SELECT * FROM Vip Where PlayerName = ?"))
		{
			char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());

			db->BindInputParameter(playerName, 1, PARAMTYPE_String);

			if (db->Execute())
			{

				SYSTEMTIME ExpireVip;
				db->GetData(&IdVip, 4, 2, PARAMTYPE_Integer);
				db->GetData(&ExpireVip, sizeof(SYSTEMTIME), 4, PARAMTYPE_Time);
		
				sPacket.Vip = IdVip;
				sPacket.Ativo = TRUE;

				SendQuickMessage(lpPlayInfo, "/comandos para ver suas recompensas do VIP.");
				lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
				SendQuickMessage(lpPlayInfo, FormatString("Seu Vip Vence no Mes[%d] Dia[%d], Horas [%d:%d]", ExpireVip.wMonth, ExpireVip.wDay, ExpireVip.wHour, ExpireVip.wMinute));
			}
		}

		db->Close();
	}

}



bool cVipHandler::returnVip(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{

		if (db->Prepare("SELECT * FROM Vip Where PlayerName = ?"))
		{
			char playerName[32];  lstrcpy(playerName, lpPlayInfo->getName().c_str());

			db->BindInputParameter(playerName, 1, PARAMTYPE_String);

			if (db->Execute()) return true;
		}

		db->Close();
	}

	return false;
}
