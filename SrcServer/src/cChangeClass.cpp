#include "Server/onserver.h"
#include "cChangeClass.h"
#include "CoinShop.h"
#include "Database/Database.h"

int PriceChangeClass = 15000; //preço classe
extern void changePlayerClass(char ID[32], char szName[32], int Class);
extern bool checkDataServer(char nick[32]);

void SendMessageEvent3(rsPLAYINFO* lpPlayInfo, char* Message)
{
	TRANS_CHATMESSAGE sPacket;
	sPacket.code = OpCode::OPCODE_MESSAGEBOX;
	lstrcpy(sPacket.szMessage, Message);
	sPacket.size = lstrlen(sPacket.szMessage) + 32;
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}


int GetUserCode(const char* szName)
{
	int cnt, len;
	BYTE ch;
	BYTE* lpData = (BYTE*)szName;

	len = lstrlen(szName);

	ch = 0;


	for (cnt = 0; cnt < len; cnt++)
	{
		if (lpData[cnt] >= 'a' && lpData[cnt] <= 'z')
		{
			ch += (lpData[cnt] - 0x20);
		}
		else
			ch += lpData[cnt];
	}

	return ch;
}

extern int RecordLog(char* lpLogName, char* lpBuff);
extern char* FormatString(char* fmt, ...);


void cChangeClass::RecvChange(rsPLAYINFO* lpPlayInfo, ChangeClassPlayer* psPacket)
{

	if (cCoinShop.GetPlayerCoin(lpPlayInfo) < PriceChangeClass)
	{
		SendMessageEvent3(lpPlayInfo, "Coins Insufificientes!");
		return;
	}
	else
		cCoinShop.AddPlayerCoin(lpPlayInfo, -PriceChangeClass);

	char szFile[255] = { 0 };
	char NickPlayer[32];  lstrcpy(NickPlayer, lpPlayInfo->getName().c_str());
	char ID[32];  lstrcpy(ID, lpPlayInfo->getAccount().c_str());


	wsprintf(szFile, "DataServer\\%s\\%d\\%s.dat", "userdata", GetUserCode(NickPlayer), NickPlayer);

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (db->Open())
	{
		if (db->Prepare("INSERT INTO ChangeClass VALUES (?,?,?,?,GETDATE())"))
		{
			db->BindInputParameter(ID, 1, PARAMTYPE_String);
			db->BindInputParameter(NickPlayer, 2, PARAMTYPE_String);
			db->BindInputParameter(&psPacket->Class, 3, PARAMTYPE_Integer);
			db->BindInputParameter(szFile, 4, PARAMTYPE_String);
			db->Execute();
		}
		db->Close();
	}



	auto Classe = lpPlayInfo->smCharInfo.JOB_CODE;
	RecordLog("ChangeClass", FormatString("Player: [%s] Trocou sua classe [%d] para [%d] ", NickPlayer, Classe, psPacket->Class));



	DISCONNECTUSER(lpPlayInfo->lpsmSock);
}


void cChangeClass::ChangeClass(char* ID)
{
	char IDPLAYER[32]; char NICKPLAYER[32]; int CLASS;

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (db->Open())
	{
		if (db->Prepare("SELECT * FROM ChangeClass WHERE ID=?"))
		{

			db->BindInputParameter(ID, 1, PARAMTYPE_String);

			if (db->Execute(false))
			{
				while (db->NextRow())
				{
					db->GetData(IDPLAYER, 32, 1, PARAMTYPE_String);
					db->GetData(NICKPLAYER, 32, 2, PARAMTYPE_String);
					db->GetData(&CLASS, 4, 3, PARAMTYPE_Integer);

					changePlayerClass(IDPLAYER, NICKPLAYER, CLASS);
					DBS(NICKPLAYER, IDPLAYER, CLASS);
					//UpdateDbTopLevel(NICKPLAYER);

					if (db->Prepare("DELETE FROM ChangeClass WHERE ID=?"))
					{
						db->BindInputParameter(ID, 1, PARAMTYPE_String);
						db->Execute(false);
					}
				}
			}

		}
		db->Close();
	}


}

void cChangeClass::DBS(char* Nick, char* ID, int Class)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	std::shared_ptr<Database> db2 = Database::GetConnection(DATABASEID_SoD2DB);
	std::shared_ptr<Database> db3 = Database::GetConnection(DATABASEID_rPTDB);



	if (db->Open())
	{
		if (db->Prepare("UPDATE PVP SET Class = ? WHERE Name = ?"))
		{
			db->BindInputParameter(&Class, 1, PARAMTYPE_Integer);
			db->BindInputParameter(Nick, 2, PARAMTYPE_String);
			db->Execute();
		}


		if (db->Prepare("UPDATE LevelList SET CharClass = ? WHERE CharName = ?"))
		{
			db->BindInputParameter(&Class, 1, PARAMTYPE_Integer);
			db->BindInputParameter(Nick, 2, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE LevelList SET ChangeClass = 1 WHERE CharName = ?"))
		{
			db->BindInputParameter(Nick, 1, PARAMTYPE_String);
			db->Execute();
		}

		if (db->Prepare("UPDATE LevelList SET TimeEndChangeClass = DATEADD(DAY, 7, Getdate()) WHERE CharName = ?"))
		{
			db->BindInputParameter(Nick, 1, PARAMTYPE_String);
			db->Execute();
		}

		db->Close();
	}


	if (db2->Open())
	{
		if (db2->Prepare("UPDATE CharType SET Class = ? WHERE CharName = ?"))
		{
			db2->BindInputParameter(&Class, 1, PARAMTYPE_Integer);
			db2->BindInputParameter(Nick, 2, PARAMTYPE_String);
			db2->Execute();
		}
		db2->Close();
	}

	if (db3->Open())
	{
		if (db3->Prepare("UPDATE LevelList SET CharClass = ? WHERE CharName = ?"))
		{
			db3->BindInputParameter(&Class, 1, PARAMTYPE_Integer);
			db3->BindInputParameter(Nick, 2, PARAMTYPE_String);
			db3->Execute();
		}
		db3->Close();
	}
}

void cChangeClass::OpenNpc(rsPLAYINFO* lpPlayInfo)
{

	smTRANS_COMMAND sPacket;
	sPacket.code = OpCode::OPCODE_OPEN_CHANGE_CLASS;
	sPacket.size = sizeof(smTRANS_COMMAND);
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}


void cChangeClass::SetDbTopLevel(char* Nick)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{

		if (db->Prepare("UPDATE LevelList SET ChangeClass = 0 Where GetDate() >= TimeEndChangeClass"))
		{
			db->BindInputParameter(Nick, 1, PARAMTYPE_String);
			db->Execute();
		}

		db->Close();
	}
}