#include "sinbaram/sinLinkHeader.h"
#include "Database/Database.h"
#include "cChangeNick.h"
#include "CoinShop.h"
#include "Server/onserver.h"
extern void changePlayerName(char ID[32], char sOldName[32], char newName[32]);
extern bool checkDataServer(char nick[32]);
rsRECORD_DBASE	*lpRecordBase;

int PriceChangeNick = 10000; //preço nick
extern int RecordLog(char* lpLogName, char *lpBuff);
extern char* FormatString(char* fmt, ...);

extern void SendMessageEvent2(rsPLAYINFO* lpPlayInfo, char* Message);



void cChangeNick::ChangeNick(rsPLAYINFO* lpPlayInfo, ChangeNickPlayer * psPacket)
{
	//std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	char NickPlayer[32];  lstrcpy(NickPlayer, lpPlayInfo->getName().c_str());
	char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());

	if (checkDataServer(psPacket->NickName))
	{
		SendMessageEvent2(lpPlayInfo, "Nick Já utilizado!");
		return;
	}

	if (psPacket->Tamanho > 15)
	{
		SendMessageEvent2(lpPlayInfo, "Maximo 15 Caracteres");
		return;
	}
	else if (psPacket->Tamanho < 2)
	{
		SendMessageEvent2(lpPlayInfo, "Minimo 2 Caracteres");
		return;
	}

	if (cCoinShop.GetPlayerCoin(lpPlayInfo) < PriceChangeNick)
	{
		SendMessageEvent2(lpPlayInfo, "Coins Insufificientes!");
		return;
	}
	else
		cCoinShop.AddPlayerCoin(lpPlayInfo, -PriceChangeNick);


	RecordLog("ChangeNick", FormatString("Player: [%s] Trocou seu Nick Para [%s] ", NickPlayer, psPacket->NickName));
	changePlayerName(ID, NickPlayer, psPacket->NickName);
	lpRecordBase->DeleteCharData(ID, NickPlayer);
	DBS(lpPlayInfo, psPacket);

	DISCONNECTUSER(lpPlayInfo->lpsmSock);
}


void cChangeNick::OpenNpc(rsPLAYINFO* lpPlayInfo)
{

	smTRANS_COMMAND sPacket;
	sPacket.code = OpCode::OPCODE_OPEN_CHANGE_NICK;
	sPacket.size = sizeof(smTRANS_COMMAND);
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}


void cChangeNick::DBS(rsPLAYINFO* lpPlayInfo, ChangeNickPlayer * psPacket)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	std::shared_ptr<Database> db2 = Database::GetConnection(DATABASEID_ClanDB);
	std::shared_ptr<Database> db3 = Database::GetConnection(DATABASEID_SoD2DB);
	std::shared_ptr<Database> db4 = Database::GetConnection(DATABASEID_rPTDB);
	std::shared_ptr<Database> db5 = Database::GetConnection(DATABASEID_QuestDB);

	char NickPlayer[32];  lstrcpy(NickPlayer, lpPlayInfo->getName().c_str());
	char NewNickPlayer[32]; lstrcpy(NewNickPlayer, psPacket->NickName);
	char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());

	//cServer
	if (db->Open())
	{
		if (db->Prepare("UPDATE AgingFailed SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE DistribuidorItem SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE Lottery SET Name = ? WHERE Name = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE PlayerSod SET Name = ? WHERE Name = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}


		if (db->Prepare("UPDATE PVP SET Name = ? WHERE Name = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}


		if (db->Prepare("UPDATE PVPKill SET NickName = ? WHERE NickName = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE SkinCaravana SET Name = ? WHERE Name = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE TopLevel SET NAME = ? WHERE Name = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE Reliquias SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE Vip SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->Execute();
		}

		db->Close();
	}

	//ClanDb
	if (db2->Open())
	{
		if (db2->Prepare("UPDATE CL SET ClanZang = ? WHERE ClanZang = ?"))
		{
			db2->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db2->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db2->Execute();
		}

		if (db2->Prepare("UPDATE CT SET ChName = ? WHERE ChName = ?"))
		{
			db2->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db2->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db2->Execute();
		}

		if (db2->Prepare("UPDATE UL SET ChName = ? WHERE ChName = ?"))
		{
			db2->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db2->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db2->Execute();
		}

		db2->Close();
	}

	//SODDB2
	if (db3->Open())
	{
		if (db3->Prepare("UPDATE SOD2RecBySandurr SET CharName = ? WHERE CharName = ?"))
		{
			db3->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db3->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			while (db3->NextRow())
				db3->Execute();
		}

		db3->Close();
	}

	//rPTDB
	if (db4->Open())
	{
		if (db4->Prepare("UPDATE LevelList SET CharName = ? WHERE CharName = ?"))
		{
			db4->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db4->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db4->Execute();
		}

		db4->Close();
	}

	//QuestsDB
	if (db5->Close())
	{
		if (db5->Prepare("UPDATE Complete SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db5->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db5->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db5->Execute();
		}

		if (db5->Prepare("UPDATE MonsterKilled SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db5->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db5->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db5->Execute();
		}

		if (db5->Prepare("UPDATE Progress SET PlayerName = ? WHERE PlayerName = ?"))
		{
			db5->BindInputParameter(NewNickPlayer, 1, PARAMTYPE_String);
			db5->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db5->Execute();
		}

		db5->Close();
	}
}


void cChangeNick::DelDB(rsPLAYINFO* lpPlayInfo)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());

	//cServer
	if (db->Open())
	{
		if (db->Prepare("SELECT * FROM ChangeNickDel WHERE ID=?"))
		{
			db->BindInputParameter(ID, 1, PARAMTYPE_String);
			if (db->Execute())
			{
				char Dir[255];
				db->GetData(Dir, sizeof(Dir), 3, PARAMTYPE_String);

				bool s = remove(Dir);


				if (db->Prepare("DELETE FROM ChangeNickDel WHERE ID=?"))
				{
					db->BindInputParameter(ID, 1, PARAMTYPE_String);
					db->Execute(false);
				}

			}
		}

		db->Close();
	}

}