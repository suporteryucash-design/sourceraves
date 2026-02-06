#include "sinbaram/sinLinkHeader.h"
#include "Server/onserver.h"
#include "cSorteio.h"
#include "Database/Database.h"
#include "CoinShop.h"
extern int srSetItemFromCode(psITEM* lpsItem, char* szCoed);
extern int	rsRegist_ItemSecCode(rsPLAYINFO *lpPlayInfo, TRANS_ITEMINFO *lpTransItemInfo, int NewItem);
extern int	rsSendServerChatMessageToUser(rsPLAYINFO* lpPlayInfo, int Color, char* msg, ...);
extern int	rsDeleteInvenItem(rsPLAYINFO *lpPlayInfo, DWORD dwCode, DWORD dwHead, DWORD dwChkSum);
extern int SendQuickMessage2(rsPLAYINFO* lpPlayInfo, char* szMessage);
char* FormatString(char* fmt, ...)
{
	static char buff[4096];

	ZeroMemory(buff, sizeof(buff));

	va_list args;

	va_start(args, fmt);
	vsprintf(buff, fmt, args);
	va_end(args);

	return buff;
}



void cSorteio::SendSorteio(rsPLAYINFO * lpPlayInfo)
{

	if (SQL::GetInstance()->IsConnected())
	{
		int QtnItens = 0;
		char szItem[50][16];
		char MsgPlayer[255] = { 0 };
		SQL::GetInstance()->EnterSqlSection();

		if (SQL::GetInstance()->Execute("SELECT * FROM [cServer].[dbo].[RoletaItens]"))
		{
			while (SQL::GetInstance()->Fetch())
			{
				SQL::GetInstance()->GetDataValue(1, szItem[QtnItens]);
				QtnItens++;
			}

			if (QtnItens <= 0) return;

			int cnt = rand() % QtnItens;

			psITEM* lpsItem = new psITEM;
			TRANS_ITEMINFO	TransItemInfo;


			cCoinShop.AddPlayerCoin(lpPlayInfo, -16000);

			if (srSetItemFromCode(lpsItem, szItem[cnt]))
			{
				TransItemInfo.code = OpCode::OPCODE_PUTITEM;
				TransItemInfo.size = sizeof(TRANS_ITEMINFO);
				memcpy(&TransItemInfo.Item, &lpsItem->ItemInfo, sizeof(sITEMINFO));

				rsRegist_ItemSecCode(lpPlayInfo, &TransItemInfo, 1);

				lpPlayInfo->lpsmSock->Send((char *)&TransItemInfo, TransItemInfo.size, TRUE);

				SendQuickMessage2(lpPlayInfo, FormatString("Roleta de Itens : Parabéns % s acaba de ganhar um % s!", lpPlayInfo->getName().c_str(), lpsItem->ItemInfo.ItemName));
				AddKeys(lpPlayInfo, 2);
			}

		}

	}
}

void cSorteio::RecvGetItemKeys(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	smTRANS_COMMAND smTransCommand = {};
	int QtnsChaves = 0;

	smTransCommand.size = sizeof(smTRANS_COMMAND);
	smTransCommand.code = OpCode::OPCODE_RECVKEYS_SORTEIO_ITENS;
	smTransCommand.WParam = QtnsChaves;
	lpPlayInfo->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);

}

void cSorteio::AddKeys(rsPLAYINFO* lpPlayInfo, int DB)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	char playerAccount[32];
	lstrcpy(playerAccount, lpPlayInfo->getAccount().c_str());

	if (!DB) // player logou e não está na tabela inseri ID E 0 Keys
	{
		if (db->Open())
		{
			if (db->Prepare("IF NOT EXISTS(SELECT * FROM RoletaItensKeys WHERE ID=?) BEGIN INSERT INTO RoletaItensKeys VALUES (?,0) END "))
			{
				db->BindInputParameter(playerAccount, 1, PARAMTYPE_String);
				db->BindInputParameter(playerAccount, 2, PARAMTYPE_String);
				db->Execute();
			}
			db->Close();
		}
	}
	else if (DB == 1) // ADD CHAVE NA DB
	{
		if (db->Open())
		{
			if (db->Prepare("UPDATE RoletaItensKeys SET Keys = Keys + 1 WHERE ID = ?"))
			{
				db->BindInputParameter(playerAccount, 1, PARAMTYPE_String);
				db->Execute();
			}

			db->Close();
		}
	}
	else if (DB == 2) // retira 1 chave da db
	{
		if (db->Open())
		{
			if (db->Prepare("UPDATE RoletaItensKeys SET Keys = Keys - 1 WHERE ID = ?"))
			{
				db->BindInputParameter(playerAccount, 1, PARAMTYPE_String);
				db->Execute();
			}

			db->Close();
		}
	}


}


void cSorteio::OpenNpcSorteio(rsPLAYINFO* lpPlayInfo)
{
	smTRANS_COMMAND sPacket;
	sPacket.code = OpCode::OPCODE_OPEN_SORTEIO_ITENS;
	sPacket.size = sizeof(smTRANS_COMMAND);
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

