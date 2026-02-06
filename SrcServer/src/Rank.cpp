#include "sinbaram\sinLinkHeader.h"
#include "server\OnServer.h"
#include <Database/Database.h>
#include <memory>
#include "Database/Database.h"
#include <Rank.h>
#include "boost/algorithm/string.hpp"

const char* szClasseList_Rank[12]
{ "",
	"[ Guerreiro Imortal ]",
	"[ Metaleiro ]",
	"[ Sagitária ]",
	"[ Lancelot ]",
	"[ Valhala ]",
	"[ Cavaleiro Santo ]",
	"[ Mago Arcano ]",
	"[ Celestial ]"
};
extern AccountTypes GetIsGm(rsPLAYINFO* playInfo);
extern int rsSendMessageAll(char* szText, DWORD dwColor);

void Rank::Update_Char_levelUp(rsPLAYINFO* Player, SocketData* lpsmSock)
{
	TRANS_CHATMESSAGE TransChatMessage;
	int jobcode = Player->smCharInfo.JOB_CODE;
	INT64 Xp = GetExp64(&Player->smCharInfo);
	int Level = Player->smCharInfo.Level;
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (db->Open())
	{
		if (db->Prepare("UPDATE TopLevel set Class =?, LVL=?, XP=? where name=?"))
		{
			char accountId[32] = { 0 };
			char name[32] = { 0 };
			int jobcode = Player->smCharInfo.JOB_CODE;
			wsprintf(accountId, "%s", Player->getAccount().c_str());
			wsprintf(name, "%s", Player->getName().c_str());
			db->BindInputParameter(&jobcode, 1, PARAMTYPE_Integer);
			db->BindInputParameter(&Level, 2, PARAMTYPE_Integer);
			db->BindInputParameter(&Xp, 3, PARAMTYPE_Int64);
			db->BindInputParameter(name, 4, PARAMTYPE_String);
			db->Execute();
		}
		db->Close();
	}
}

void Rank::SetAllRank() {
	int i = 0;
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (db->Open())
	{
		if (db->Prepare("DELETE FROM TopLevel"))
		{
			db->Execute();
		}
		db->Close();
	}

	for (i = 1; i <= 8; i++) {

		if (db->Open())
		{
			if (db->Prepare("INSERT INTO TopLevel ([ID], [NAME], [CLASS], [LVL], [XP]) select top (1) ID, CharName, CharClass, CharLevel, CharXP from [rPTDB].[dbo].[LevelList] where ID not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) and CharClass <> 0 and CharClass=? order by CharLevel desc,CharXP desc "))
			{
				db->BindInputParameter(&i, 1, PARAMTYPE_Integer);
				db->Execute();
			}
			db->Close();
		}
	}
}

void Rank::RecvRankclassToServer(rsPLAYINFO* Player, Rank_Job* infos)
{
	ranktype = infos->type;
	rankjob_code = infos->job_code;

	Rank::GetInstance()->SendRankclassToGame(Player);
}

void Rank::Verifica_Player_Rank(rsPLAYINFO* Player, SocketData* lpsmSock) {
	if (Player == NULL || lpsmSock == NULL)
		return;
	if (Player->smCharInfo.JOB_CODE == NULL || Player->smCharInfo.JOB_CODE == 0)
		return;

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		if (db->Prepare("IF NOT EXISTS(SELECT TOP 1 FROM [rPTDB].[dbo].[LevelList] ID, CharName, CharClass, CharLevel, CharXP WHERE CharName=?) BEGIN INSERT INTO TopLevel ([ID], [NAME], [CLASS], [LVL], [XP]) VALUES (?,?,?,?,?) END ELSE BEGIN UPDATE TopLevel set CLASS = ?, LVL = ? where NAME = ? END"))
		{
			char accountId[32] = { 0 };
			char name[32] = { 0 };
			int jobcode;
			int level = Player->smCharInfo.Level;
			INT64 EXP = Player->smCharInfo.Exp;
			sprintf_s(accountId, sizeof(accountId), Player->getAccount().c_str());
			sprintf_s(name, sizeof(name), Player->getName().c_str());

			jobcode = Player->smCharInfo.JOB_CODE;

			db->BindInputParameter(name, 1, PARAMTYPE_String);
			db->BindInputParameter(accountId, 2, PARAMTYPE_String);
			db->BindInputParameter(name, 3, PARAMTYPE_String);
			db->BindInputParameter(&jobcode, 4, PARAMTYPE_Integer);
			db->BindInputParameter(&level, 5, PARAMTYPE_Integer);
			db->BindInputParameter(&EXP, 6, PARAMTYPE_Int64);
			db->BindInputParameter(&jobcode, 7, PARAMTYPE_Integer);
			db->BindInputParameter(&level, 8, PARAMTYPE_Integer);
			db->BindInputParameter(name, 9, PARAMTYPE_String);
			db->Execute();
		}
		db->Close();
	}

	if (db->Open())
	{
		int cnt = 0;
		TRANS_CHATMESSAGE TransChatMessage;
		smTRANS_COMMAND	smTransCommand;
		if (db->Prepare("Select NAME from TopLevel where CLASS = ?"))
		{
			char szString[32] = { 0 };
			char Top_Level[32] = { 0 };
			int job = Player->smCharInfo.JOB_CODE;
			strcpy_s(szString, sizeof(szString), Player->getName().c_str());
			db->BindInputParameter(&job, 1, PARAMTYPE_Integer);

			if (db->Execute()) {
				db->GetData(Top_Level, sizeof(Top_Level), 1, PARAMTYPE_String);
				string top_ = Top_Level;
				boost::trim(top_);

				if (Player->getName().compare(top_.c_str()) == 0) {

					smTransCommand.code = OpCode::PLAYER_TOP_LEVEL;
					smTransCommand.size = sizeof(smTRANS_COMMAND);
					smTransCommand.EParam = job;
					smTransCommand.SParam = 1;
					if (Player)
						if (Player->lpsmSock)
							Player->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
					char buff[60];
					wsprintf(buff, "%s %s está online", szClasseList_Rank[Player->smCharInfo.JOB_CODE], Player->getName().c_str());
					rsSendMessageAll(buff, 10);
				}

			}
			db->Close();
		}
	}
}

void Rank::Verifica_Player_PVP(rsPLAYINFO* Player, SocketData* lpsmSock) {
	if (Player == NULL || lpsmSock == NULL)
		return;
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		if (db->Prepare("IF NOT EXISTS(SELECT * FROM PVP WHERE Name=?) BEGIN INSERT INTO PVP ([ID], [Name], [Class], [Lvl], [Kills], [Deads])  VALUES (?,?,?,?,0,0) END ELSE BEGIN update PVP set class = ? ,lvl = ?, where Name = ? END"))
		{
			char accountId[32] = { 0 };
			char name[32] = { 0 };
			int jobcode = Player->smCharInfo.JOB_CODE;
			int level = Player->smCharInfo.Level;
			sprintf_s(accountId, sizeof(accountId), Player->getAccount().c_str());
			sprintf_s(name, sizeof(name), Player->getName().c_str());

			db->BindInputParameter(name, 1, PARAMTYPE_String);
			db->BindInputParameter(accountId, 2, PARAMTYPE_String);
			db->BindInputParameter(name, 3, PARAMTYPE_String);
			db->BindInputParameter(&jobcode, 4, PARAMTYPE_Integer);
			db->BindInputParameter(&level, 5, PARAMTYPE_Integer);
			db->BindInputParameter(&jobcode, 6, PARAMTYPE_Integer);
			db->BindInputParameter(&level, 7, PARAMTYPE_Integer);
			db->BindInputParameter(name, 8, PARAMTYPE_String);
			db->Execute();
		}
		db->Close();
	}

	if (db->Open())
	{
		int iBPs = 0;
		char szNick[32] = { 0 };
		smTRANS_COMMAND	smTransCommand;
		std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

		if (db->Open())
		{
			if (db->Prepare("SELECT Kills FROM PVP WHERE Name=?"))
			{

				char name[32] = { 0 };

				sprintf_s(name, sizeof(name), Player->getName().c_str());

				db->BindInputParameter(name, 1, PARAMTYPE_String);

				if (db->Execute())
				{
					db->GetData(&iBPs, 0, 1, PARAMTYPE_Integer);
				}
			}

			if (db->Prepare("SELECT TOP 1 Name FROM PVP WHERE id not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) and Kills  > 0"))

			{
				if (db->Execute())
				{
					db->GetData(szNick, 32, 1, PARAMTYPE_String);
				}
				db->Close();
			}

			smTransCommand.code = OpCode::BATTLE_POINTS;
			smTransCommand.size = sizeof(smTRANS_COMMAND);

			smTransCommand.WParam = iBPs;

			if (Player->getName().compare(szNick) == 0)
				smTransCommand.SParam = 1;
			else
				smTransCommand.SParam = 0;
			smTransCommand.EParam = 0;
			// comando para emviar para o game 
			lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
			TRANS_CHATMESSAGE    TransChatMessage;
			wsprintf(TransChatMessage.szMessage, "", iBPs, szNick);
			TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
			TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
			TransChatMessage.dwIP = 3;
			TransChatMessage.dwObjectSerial = 0;

			if (Player->lpsmSock)
				Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
			if (Player->getName().compare(szNick) == 0)
			{
				wsprintf(TransChatMessage.szMessage, "> O Rei do PvP %s está online", Player->getName().c_str());
				TransChatMessage.code = OPCODE_WHISPERMESSAGE;
				TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
				TransChatMessage.dwIP = 10;
				TransChatMessage.dwObjectSerial = 0;
				int cnt = 0;
				for (cnt = 0; cnt < CONNECTMAX; cnt++)
				{
					if (rsPlayInfo[cnt].lpsmSock)
					{
						rsPlayInfo[cnt].lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
					}
				}
			}
		}
	}
}

int	Rank::AtualizaRank(int PlayerCount) {

	//if (PlayerCount < 1) return 0;
	SYSTEMTIME	st;
	TRANS_CHATMESSAGE smTransChatMessage;
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (!db)
		return FALSE;

	GetLocalTime(&st);


	if (RankTime < dwPlayServTime && PlayerCount)
	{
		LastCheckHour = st.wHour;
		RankTime = dwPlayServTime + 1000 * 60 * RankDelay;
		if (First_run_rank)
			return 	First_run_rank = FALSE;
		//rsSendMessageAll("Sistema> Atualização do Ranking Iniciada", 3);
		int i = 0;
		char top_antigo[32] = { 0 }, top_novo[32] = { 0 };
		for (i = 1; i <= 8; i++)
		{
			if (db->Open())
			{
				if (db->Prepare("select NAME from TopLevel where CLASS = ?"))
				{
					db->BindInputParameter(&i, 1, PARAMTYPE_Integer);
					if (db->Execute()) {
						db->GetData(top_antigo, sizeof(top_antigo), 1, PARAMTYPE_String);
					}
					else {
						if (db->Prepare("INSERT INTO TopLevel ([ID], [NAME], [CLASS], [LVL], [XP]) select top (1) ID, CharName, CharClass, CharLevel, CharXP from [rPTDB].[dbo].[LevelList] where ID not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) and CharClass <> 0 and CharClass=? order by CharLevel desc, CharXP desc "))
						{
							db->BindInputParameter(&i, 1, PARAMTYPE_Integer);
							db->Execute();
						}
						db->Close();
					}
					db->Close();
				}
				if (db->Open())
				{
					if (db->Prepare("select top (1) NAME, CLASS, LVL, XP from TopLevel where ID not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) and CLASS <> 0 and CLASS=? order by LVL desc,XP desc"))
					{
						db->BindInputParameter(&i, 1, PARAMTYPE_Integer);
						if (db->Execute())
							db->GetData(top_novo, sizeof(top_novo), 1, PARAMTYPE_String);
					}
					db->Close();
				}
				string tp_a = top_antigo;
				string tp_n = top_novo;
				boost::trim(tp_a);
				boost::trim(tp_n);
				wsprintf(top_novo, tp_n.c_str());
				wsprintf(top_antigo, tp_a.c_str());
				if (strcmp(top_novo, top_antigo) != 0)
				{
					char message[100];
					rsPLAYINFO* lpPlayInfo1 = FindUserFromName(top_novo);
					smTRANS_COMMAND	smTransCommand;
					if (strcmp(top_novo, "") != 0) {
						if (lpPlayInfo1) {
							ZeroMemory(&smTransCommand, sizeof(smTRANS_COMMAND));
							smTransCommand.code = OpCode::PLAYER_TOP_LEVEL;
							smTransCommand.size = sizeof(smTRANS_COMMAND);
							smTransCommand.EParam = i;
							smTransCommand.SParam = 1;

							if (lpPlayInfo1)
								if (lpPlayInfo1->lpsmSock)
									lpPlayInfo1->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
						}
					}
					//Enviar velho TOP para remover
					rsPLAYINFO* lpPlayInfo2 = FindUserFromName(top_antigo);

					if (strcmp(top_antigo, "") != 0) {
						if (lpPlayInfo2) {
							ZeroMemory(&smTransCommand, sizeof(smTRANS_COMMAND));
							smTransCommand.code = OpCode::PLAYER_TOP_LEVEL;
							smTransCommand.size = sizeof(smTRANS_COMMAND);
							smTransCommand.EParam = i;
							smTransCommand.SParam = 0;

							if (lpPlayInfo2)
								if (lpPlayInfo2->lpsmSock)
									lpPlayInfo2->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
						}
					}
					//wsprintf(message, "Sistema>%s agora é o novo %s", top_novo, szClasseList_Rank[i]);
					//rsSendMessageAll(message, 3);
					//rsSendMessageAll("Sistema>Parabéns ^^", 3);
					if (db->Open()) {
						if (db->Prepare("delete from TopLevel where CLASS = ?")) {
							db->BindInputParameter(&i, 1, PARAMTYPE_Integer);
							db->Execute();
						}
						if (db->Prepare("INSERT INTO TopLevel ([ID], [NAME], [CLASS], [LVL], [XP]) select top (1) ID, CharName, CharClass, CharLevel, CharXP from [rPTDB].[dbo].[LevelList] where ID not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) and CharClass <> 0 and CharClass=? order by CharLevel desc, CharXP desc  "))
						{
							db->BindInputParameter(&i, 1, PARAMTYPE_Integer);
							db->Execute();
						}
						db->Close();

					}


				}

			}
			memset(top_antigo, 0, sizeof(top_antigo));
			memset(top_novo, 0, sizeof(top_novo));
		}
		//rsSendMessageAll("Sistema> Atualização do Ranking Finalizada", 3);
	}
	return 1;
}

//int Rank::NovoTop(char* TopA, char* TopAa) {
//	std::string a = TopA, b = TopAa;
//	if (a.empty() || b.empty())
//		return FALSE;
//	int cnt = 0;
//	if (strcmp(TopA, "") != 0)
//	{
//		if (strcmp(TopAa, "") != 0)
//		{
//			if (strcmp(TopA, TopAa) != 0)
//			{
//
//				char Classe[32] = { 0 };
//
//				rsPLAYINFO* lpPlayInfo1 = FindUserFromName(TopA);
//
//				smTRANS_COMMAND	smTransCommand;
//				//Enviar novo top
//				ZeroMemory(&smTransCommand, sizeof(smTRANS_COMMAND));
//				smTransCommand.code = OpCode::PLAYER_TOP_LEVEL;
//				smTransCommand.size = sizeof(smTRANS_COMMAND);
//				smTransCommand.EParam = lpPlayInfo1->smCharInfo.JOB_CODE;
//				smTransCommand.SParam = 1;
//
//				if (lpPlayInfo1) {
//					if (lpPlayInfo1->lpsmSock) {
//						lpPlayInfo1->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
//					}
//				}
//
//				TRANS_CHATMESSAGE	TransChatMessage;
//				wsprintf(TransChatMessage.szMessage, "%s foi proclamado como %s", TopA, szClasseList_Rank[lpPlayInfo1->smCharInfo.JOB_CODE]);
//				TransChatMessage.code = OPCODE_WHISPERMESSAGE;
//				TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
//				TransChatMessage.dwIP = 3;
//				TransChatMessage.dwObjectSerial = 0;
//
//				for (cnt = 0; cnt < CONNECTMAX; cnt++)
//				{
//					if (rsPlayInfo[cnt].lpsmSock)
//					{
//						rsPlayInfo[cnt].lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
//					}
//				}
//
//				//Enviar velho TOP para remover
//				rsPLAYINFO* lpPlayInfo2 = FindUserFromName(TopAa);
//
//				if (strcmp(TopAa, "") != 0) {
//					if (lpPlayInfo2) {
//
//						ZeroMemory(&smTransCommand, sizeof(smTRANS_COMMAND));
//						smTransCommand.code = OpCode::PLAYER_TOP_LEVEL;
//						smTransCommand.size = sizeof(smTRANS_COMMAND);
//
//						smTransCommand.SParam = 0;
//
//						if (lpPlayInfo2) {
//							if (lpPlayInfo2->lpsmSock) {
//								lpPlayInfo2->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
//							}
//						}
//					}
//				}
//			}
//		}
//	}
//	return TRUE;
//}

void	Rank::SendRankclassToGame(rsPLAYINFO* Player)
{
	if (Player == NULL)
		return;
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	//retorna rank somente se tiver a db DATABASEID_cServer
	if (db->Open())
	{
		int i = 0;
		Rank_PACK packet;
		ZeroMemory(&packet, sizeof(Rank_PACK));
		packet.size = sizeof(Rank_PACK);
		packet.code = RANK_PACKET_RECV_RANKCLASS;
		if (ranktype == 1)
		{
			if (rankjob_code == 0)
			{
				db->Prepare("SELECT * FROM [TopLevel] where id not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb..GameMasters where active =1) and class <> 0 Order By LVL Desc, XP Desc");
				if (db->Execute())
				{
					do
					{
						db->GetData(packet.infos[i].Name, sizeof(packet.infos[i].Name), 2, PARAMTYPE_String);
						db->GetData(&packet.infos[i].Job_code, sizeof(packet.infos[i].Job_code), 3, PARAMTYPE_Integer);
						db->GetData(&packet.infos[i].Level, sizeof(packet.infos[i].Level), 4, PARAMTYPE_Int64);
						i++;

						if (i > 50) break;
					} while (db->NextRow());

					if (Player->lpsmSock)
						Player->lpsmSock->Send((char*)&packet, packet.size, TRUE);


				}
				db->Close();
			}
			else
			{
				db->Prepare("SELECT * FROM [TopLevel] WHERE [CLASS]=? and ID not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) Order By LVL Desc ,XP desc");
				if (!db->BindInputParameter(&rankjob_code, 1, PARAMTYPE_Integer)) return;
				if (db->Execute())
				{
					do
					{

						db->GetData(packet.infos[i].Name, sizeof(packet.infos[i].Name), 2, PARAMTYPE_String);
						db->GetData(&packet.infos[i].Job_code, sizeof(packet.infos[i].Job_code), 3, PARAMTYPE_Integer);
						db->GetData(&packet.infos[i].Level, sizeof(packet.infos[i].Level), 4, PARAMTYPE_Int64);


						i++;

						if (i > 50) break;
					} while (db->NextRow());

					if (Player->lpsmSock)
						Player->lpsmSock->Send((char*)&packet, packet.size, TRUE);
				}
				db->Close();
			}
		}
		else if (ranktype == 2)
		{
			if (rankjob_code == 0)
			{


				db->Prepare("SELECT * FROM [PVP] where id not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) AND Kills > 0 Order By Kills Desc");
				if (db->Execute())
				{
					do
					{

						db->GetData(packet.infos[i].Name, 32, 2, PARAMTYPE_String);
						db->GetData(&packet.infos[i].Job_code, sizeof(int), 3, PARAMTYPE_Integer);
						db->GetData(&packet.infos[i].Kills, sizeof(int), 5, PARAMTYPE_Integer);


						i++;

						if (i > 50) break;
					} while (db->NextRow());

					if (Player->lpsmSock)
						Player->lpsmSock->Send((char*)&packet, packet.size, TRUE);
				}
				db->Close();
			}
			else
			{
				db->Prepare("SELECT * FROM [PVP] WHERE [Class]=? and id not in (Select accountId COLLATE Latin1_General_CI_AI From accountdb.dbo.GameMasters where active =1) AND Kills > 0  Order By Kills Desc");
				db->BindInputParameter(&rankjob_code, 1, PARAMTYPE_Integer);
				if (db->Execute())
				{
					do
					{
						db->GetData(packet.infos[i].Name, 32, 2, PARAMTYPE_String);
						db->GetData(&packet.infos[i].Job_code, sizeof(int), 3, PARAMTYPE_Integer);
						db->GetData(&packet.infos[i].Kills, sizeof(int), 5, PARAMTYPE_Integer);


						i++;

						if (i > 50) break;
					} while (db->NextRow());

					if (Player->lpsmSock)
						Player->lpsmSock->Send((char*)&packet, packet.size, TRUE);
				}
				db->Close();
			}
		}

	}

}

