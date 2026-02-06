#include "sinbaram/sinLinkHeader.h"
#include "ReiPvP.h"
#include "Database/Database.h"
#include "File/File.h"
#include "CoinShop_Diamond.h"
cREI cRei;

extern rsPLAYINFO rsPlayInfo[CONNECTMAX];
extern int PremicaoCoin;
extern int rsSendMessageAll(char* szText, DWORD dwColor);
char* FormatString(char* fmt, ...);

void cREI::ReiPvPreset()
{
	SYSTEMTIME st;

	GetLocalTime(&st);

	if (st.wDayOfWeek == 0 && st.wHour == 23 && st.wMinute == 50 && State)
	{
		State = 0;
		
	}

	//Reset Bps automatico
	if (st.wDayOfWeek == 0 && st.wHour == 23 && st.wMinute == 59 && !State)
	{
		char ID[32] = { 0 };

		File server("cServer\\ConfigServer.ini");
		int Coins = server.readInt("Eventos", "PremiacaoDiaTopPvp");
		std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

		if (db->Open())
		{
			//Rei PvP FS
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =1 Order By Kills Desc"))
			{
				if (db->Execute())
				{
					
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
		
				}
			}
			//Rei PvP MS
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =2 Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}
			//Rei PvP AS
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =3  Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}
			//Rei PvP PS
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =4  Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}
			//Rei PvP ATA
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =5 Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}
			//Rei PvP KS
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =6  Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}
			//Rei PvP MG
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =7 Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}
			//Rei PvP SC
			if (db->Prepare("Select Top 1 ID From Pvp Where Class =8  Order By Kills Desc"))
			{
				if (db->Execute())
				{
					db->GetData(ID, 32, 1, PARAMTYPE_String);
					UpdateCoin(ID, Coins);
				}
			}

		}
		db->Close();

		if (SQL::GetInstance()->IsConnected())
		{
			char szQuery[512];
			SQL::GetInstance()->EnterSqlSection();
			wsprintf(szQuery, "TRUNCATE TABLE [cServer].[dbo].[PvP]");
			SQL::GetInstance()->Execute(szQuery);
			SQL::GetInstance()->LeaveSqlSection();
		}

		TRANS_CHATMESSAGE	TransChatMessage;
		wsprintf(TransChatMessage.szMessage, "Pontos de Batalha resetados. Vencedores receberam %d Diamantes", Coins);
		TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
		TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
		TransChatMessage.dwIP = 3;
		TransChatMessage.dwObjectSerial = 0;

		for (cnt = 0; cnt < CONNECTMAX; cnt++)
		{
			if (rsPlayInfo[cnt].lpsmSock && rsPlayInfo[cnt].dwObjectSerial)
			{
				rsPlayInfo[cnt].lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, true);
			}
		}

		State++;
	}


}

void cREI::UpdateCoin(char* ID, int Coins)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_CoinShopDB);

	if (db->Open())
	{
		if (db->Prepare("UPDATE UserInfo_Diamond SET UserDiamond=UserDiamond + ? WHERE UserID=?"))
		{
			db->BindInputParameter(&Coins, 1, PARAMTYPE_Integer);
			db->BindInputParameter(ID, 2, PARAMTYPE_String);
			db->Execute();
		}

		db->Close();
	}

}
