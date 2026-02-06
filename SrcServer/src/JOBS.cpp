#include "sinbaram\sinLinkHeader.h"
#include "File\File.h"
#include "server\OnServer.h"
#include "JOBS.h"
#include "CoinShop.h"
#include <time.h>


int	rsRegist_ItemSecCode(rsPLAYINFO* lpPlayInfo, TRANS_ITEMINFO* lpTransItemInfo, int NewItem);
extern int srSetItemFromCode(psITEM* lpsItem, char* szCoed);
int	rsAddInvenItem(rsPLAYINFO* lpPlayInfo, DWORD dwCode, DWORD dwHead, DWORD dwChkSum);
int	rsSendMoneyToUser(rsPLAYINFO* lpPlayInfo, int Money);
DWORD GetServerTime();



//ENVIA AS INFORMAÇÕES DE EXPERIÊNCIA E NIVEL 
void JOBS::SendJOBInfoToGame(rsPLAYINFO* Player)
{
	if (SQL::GetInstance()->IsConnected())
	{
		JOBS_INFO packet;
		// BOA PRÁTICA: Zera a estrutura do pacote para não enviar lixo de memória (como o array itemResg)
		ZeroMemory(&packet, sizeof(JOBS_INFO));

		char szQuery[512];
		SQL::GetInstance()->EnterSqlSection();
		wsprintf(szQuery, "SELECT * FROM [JOBS].[dbo].[Jobs_Info] WHERE [ID]='%s'", Player->getAccount().c_str());
		if (SQL::GetInstance()->Execute(szQuery))
		{
			if (SQL::GetInstance()->Fetch())
			{
				SQL::GetInstance()->GetDataValue(3, &packet.Job);
				SQL::GetInstance()->GetDataValue(4, &packet.VTNClvl);
				SQL::GetInstance()->GetDataValue(5, &packet.exp);
				SQL::GetInstance()->GetDataValue(6, &packet.m_a);
				SQL::GetInstance()->GetDataValue(7, &packet.m_f);
				SQL::GetInstance()->GetDataValue(8, &packet.m_l);
				SQL::GetInstance()->GetDataValue(9, &packet.m_m);
				SQL::GetInstance()->GetDataValue(10, &packet.m_r);


				packet.size = sizeof(JOBS_INFO);
				packet.code = JOBS_PACKET_SEND_BPINFO_GAME;
				if (Player->lpsmSock)
					Player->lpsmSock->Send((char*)&packet, packet.size, TRUE);
			}
		}
		SQL::GetInstance()->LeaveSqlSection();
	}
}

//ENVIA O MERCADO
void JOBS::SendJOBmarketToGame(rsPLAYINFO* Player)
{
	if (SQL::GetInstance()->IsConnected())
	{
		int i = 0;
		char szQuery[512];
		JOBS_PACK packet;
		ZeroMemory(&packet, sizeof(JOBS_PACK));
		packet.size = sizeof(JOBS_PACK);
		packet.code = JOBS_PACKET_SEND_MARKET;
		SQL::GetInstance()->EnterSqlSection();
		wsprintf(szQuery, "SELECT * FROM [JOBS].[dbo].[Jobs_shop] Order By mine_type Asc, mine_qtd Asc, mine_price Asc");
		if (SQL::GetInstance()->Execute(szQuery))
		{
			while (SQL::GetInstance()->Fetch())
			{
				{
					SQL::GetInstance()->GetDataValue(1, packet.item[i].ID);
					SQL::GetInstance()->GetDataValue(2, packet.item[i].Name);
					SQL::GetInstance()->GetDataValue(3, &packet.item[i].mine_type);
					SQL::GetInstance()->GetDataValue(4, &packet.item[i].mine_qtd);
					SQL::GetInstance()->GetDataValue(5, &packet.item[i].mine_price);
					SQL::GetInstance()->GetDataValue(6, &packet.item[i].checksum);
				}

				i++;

				if (i > 69) break;
			}

			// NOTA DE PERFORMANCE: Este código envia a atualização do mercado para TODOS os jogadores online.
			// Em um servidor com muitos jogadores, isso pode causar lag.
			// O ideal é enviar apenas para os jogadores que estão com a janela do mercado aberta.
			for (int cnt = 0; cnt < CONNECTMAX; cnt++)
			{
				if (rsPlayInfo[cnt].lpsmSock)
				{
					rsPlayInfo[cnt].lpsmSock->Send((char*)&packet, packet.size, TRUE);
				}
			}
		}
		SQL::GetInstance()->LeaveSqlSection();
	}
}

// CORRIGIDO: Função de Venda com verificação de segurança
void JOBS::RecvJOBsellToClient(rsPLAYINFO* Player, JOBS_RESGATE* infos)
{
	if (!SQL::GetInstance()->IsConnected()) return;

	char szQuery[512];
	int	 rjob_auxmine = infos->item.job_auxmine;
	int	 rjob_contsellqtd = infos->item.job_contsellqtd;
	int	 rjob_contsellprice = infos->item.job_contsellprice;

	if (rjob_contsellqtd <= 0 || rjob_contsellprice < 0) return; // Impede venda de quantidade nula/negativa

	int rm_a = 0, rm_f = 0, rm_l = 0, rm_m = 0, rm_r = 0;
	int CHECKSUM = GetRandomPos(100000000, 999999999);

	SQL::GetInstance()->EnterSqlSection();
	wsprintf(szQuery, "SELECT M_A, M_F, M_L, M_M, M_R FROM [JOBS].[dbo].[Jobs_Info] WHERE [ID]='%s'", Player->getAccount().c_str());
	if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch())
	{
		SQL::GetInstance()->GetDataValue(1, &rm_a);
		SQL::GetInstance()->GetDataValue(2, &rm_f);
		SQL::GetInstance()->GetDataValue(3, &rm_l);
		SQL::GetInstance()->GetDataValue(4, &rm_m);
		SQL::GetInstance()->GetDataValue(5, &rm_r);
	}

	bool VendaValida = false;
	char* ColunaDB = NULL;
	int NovoValor = 0;

	switch (rjob_auxmine)
	{
	case 1: if (rm_a >= rjob_contsellqtd) { NovoValor = rm_a - rjob_contsellqtd; ColunaDB = "M_A"; VendaValida = true; } break;
	case 2: if (rm_f >= rjob_contsellqtd) { NovoValor = rm_f - rjob_contsellqtd; ColunaDB = "M_F"; VendaValida = true; } break;
	case 3: if (rm_l >= rjob_contsellqtd) { NovoValor = rm_l - rjob_contsellqtd; ColunaDB = "M_L"; VendaValida = true; } break;
	case 4: if (rm_m >= rjob_contsellqtd) { NovoValor = rm_m - rjob_contsellqtd; ColunaDB = "M_M"; VendaValida = true; } break;
	case 5: if (rm_r >= rjob_contsellqtd) { NovoValor = rm_r - rjob_contsellqtd; ColunaDB = "M_R"; VendaValida = true; } break;
	}

	if (VendaValida)
	{
		wsprintf(szQuery, "UPDATE [JOBS].[dbo].[Jobs_Info] SET %s=%d WHERE[ID] = '%s'", ColunaDB, NovoValor, Player->getAccount().c_str());
		if (SQL::GetInstance()->Execute(szQuery))
		{
			wsprintf(szQuery, "INSERT INTO  [JOBS].[dbo].[Jobs_shop] (ID, NICK, MINE_TYPE, MINE_QTD, MINE_PRICE, CHECKSUM) VALUES ('%s', '%s', %d, %d, %d, %d)", Player->getAccount().c_str(), Player->getName().c_str(), rjob_auxmine, rjob_contsellqtd, rjob_contsellprice, CHECKSUM);
			if (SQL::GetInstance()->Execute(szQuery))
			{
				TRANS_CHATMESSAGE	TransChatMessage;
				wsprintf(TransChatMessage.szMessage, "Você colocou %d materiais a venda por %d Coins!", rjob_contsellqtd, rjob_contsellprice);
				TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
				TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
				TransChatMessage.dwIP = 3;
				TransChatMessage.dwObjectSerial = 0;
				if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
			}
		}
	}
	else
	{
		TRANS_CHATMESSAGE	TransChatMessage;
		wsprintf(TransChatMessage.szMessage, "Você não tem materiais suficientes para vender!");
		TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
		TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
		TransChatMessage.dwIP = 3;
		TransChatMessage.dwObjectSerial = 0;
		if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
	}

	SQL::GetInstance()->LeaveSqlSection();

	JOBS::GetInstance()->SendJOBInfoToGame(Player);
	JOBS::GetInstance()->SendJOBmarketToGame(Player);
}

// CORRIGIDO: Função de Compra com o tipo de pacote correto para evitar crash
void JOBS::RecvJOBbuyToClient(rsPLAYINFO* Player, JOBS_RESGATE* Buy)
{
	if (SQL::GetInstance()->IsConnected())
	{
		int BuyerCoin = 0;
		int SellerCoin = 0;
		int Price = 0;
		int Qtd = 0;
		int Type = 0;
		int brm_a = 0, brm_f = 0, brm_l = 0, brm_m = 0, brm_r = 0;
		char szQuery[512];
		char ID[512] = { 0 };
		char NICK[512] = { 0 };

		SQL::GetInstance()->EnterSqlSection();

		// 1. Pega os coins do comprador
		sprintf_s(szQuery, sizeof(szQuery), "SELECT UserCoin FROM [CoinShopDB].[dbo].[UserInfo] WHERE [UserID]='%s'", Player->getAccount().c_str());
		if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch())
		{
			SQL::GetInstance()->GetDataValue(1, &BuyerCoin);
		}

		// 2. Pega os dados do item a venda
		sprintf_s(szQuery, sizeof(szQuery), "SELECT ID, NICK, MINE_TYPE, MINE_QTD, MINE_PRICE FROM [JOBS].[dbo].[Jobs_Shop] WHERE [CHECKSUM]='%d'", Buy->item.checksum);
		if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch())
		{
			SQL::GetInstance()->GetDataValue(1, ID);
			SQL::GetInstance()->GetDataValue(2, NICK);
			SQL::GetInstance()->GetDataValue(3, &Type);
			SQL::GetInstance()->GetDataValue(4, &Qtd);
			SQL::GetInstance()->GetDataValue(5, &Price);
		}

		// Se não encontrou o item (alguém comprou antes), sai da função
		if (strlen(ID) == 0) {
			SQL::GetInstance()->LeaveSqlSection();
			return;
		}

		// Proíbe a compra do próprio item
		if (lstrcmpi(Player->getAccount().c_str(), ID) == 0)
		{
			TRANS_CHATMESSAGE TransChatMessage;
			sprintf_s(TransChatMessage.szMessage, sizeof(TransChatMessage.szMessage), "Você não pode comprar seu próprio item.");
			TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
			TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
			TransChatMessage.dwIP = 3;
			TransChatMessage.dwObjectSerial = 0;
			if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);

			SQL::GetInstance()->LeaveSqlSection();
			return;
		}

		if (BuyerCoin >= Price)
		{
			// Transação de Coins
			BuyerCoin -= Price;
			sprintf_s(szQuery, sizeof(szQuery), "UPDATE [CoinShopDB].[dbo].[UserInfo] SET UserCoin = UserCoin - %d WHERE [UserID]='%s'", Price, Player->getAccount().c_str());
			if (SQL::GetInstance()->Execute(szQuery))
			{
				sprintf_s(szQuery, sizeof(szQuery), "UPDATE [CoinShopDB].[dbo].[UserInfo] SET UserCoin = UserCoin + %d WHERE [UserID]='%s'", Price, ID);
				if (SQL::GetInstance()->Execute(szQuery))
				{
					// Remove o item da loja
					sprintf_s(szQuery, sizeof(szQuery), "DELETE FROM [JOBS].[dbo].[Jobs_Shop] WHERE [CHECKSUM]='%d'", Buy->item.checksum);
					if (SQL::GetInstance()->Execute(szQuery))
					{
						// Adiciona os materiais ao comprador
						char* ColunaDB = NULL;
						switch (Type)
						{
						case 1: ColunaDB = "M_A"; break;
						case 2: ColunaDB = "M_F"; break;
						case 3: ColunaDB = "M_L"; break;
						case 4: ColunaDB = "M_M"; break;
						case 5: ColunaDB = "M_R"; break;
						}

						if (ColunaDB)
						{
							wsprintf(szQuery, "UPDATE [JOBS].[dbo].[Jobs_Info] SET %s = %s + %d WHERE[ID] = '%s'", ColunaDB, ColunaDB, Qtd, Player->getAccount().c_str());
							SQL::GetInstance()->Execute(szQuery);
						}

						// Mensagem de sucesso
						TRANS_CHATMESSAGE TransChatMessage;
						sprintf_s(TransChatMessage.szMessage, sizeof(TransChatMessage.szMessage), "Você comprou %d materiais de '%s' por %d Coins.", Qtd, NICK, Price);
						TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
						TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
						TransChatMessage.dwIP = 3;
						TransChatMessage.dwObjectSerial = 0;
						if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
					}
				}
			}
		}
		else
		{
			TRANS_CHATMESSAGE	TransChatMessage;
			sprintf_s(TransChatMessage.szMessage, sizeof(TransChatMessage.szMessage), "Você não possui créditos suficientes para comprar esses materiais.");
			TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
			TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
			TransChatMessage.dwIP = 3;
			TransChatMessage.dwObjectSerial = 0;
			if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
		}

		SQL::GetInstance()->LeaveSqlSection();

		JOBS::GetInstance()->SendJOBInfoToGame(Player);
		JOBS::GetInstance()->SendJOBmarketToGame(Player); // Atualiza mercado para todos
		cCoinShop.RecvGetItemCoin(Player);
	}
}


//RECEBE AS INFORMAÇÕES DO CLIENTE REFERENTE AO ITEM
void JOBS::RecvJOBItemToClient(rsPLAYINFO* Player, JOBS_RESGATE* item)
{

	time_t mytime;
	mytime = time(NULL);
	struct tm tm = *localtime(&mytime);


	if (SQL::GetInstance()->IsConnected())
	{
		psITEM* lpsItem;
		lpsItem = new psITEM;

		char CodItem1[32];
		char CodItem2[32];
		char Codname1[32];
		char Codname2[32];
		char szQuery[512];

		int exp = 0, VTNClvl = 0, Job = 0;
		int m_a = 0, m_f = 0, m_l = 0, m_m = 0, m_r = 0;
		int cm_a = 0, cm_f = 0, cm_l = 0, cm_m = 0, cm_r = 0;
		int c_all = 50;


		int job_code = item->item.job_code;
		int forgejob_code = item->item.Forje_code;

		if (job_code > 0)
		{
			SQL::GetInstance()->EnterSqlSection();
			// Verifica se já existe um registro para não duplicar
			wsprintf(szQuery, "SELECT COUNT(*) FROM [JOBS].[dbo].[Jobs_Info] WHERE [ID]='%s'", Player->getAccount().c_str());
			if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch()) {
				int count = 0;
				SQL::GetInstance()->GetDataValue(1, &count);
				if (count == 0) {
					wsprintf(szQuery, "INSERT INTO  [JOBS].[dbo].[Jobs_Info] (ID, NICK, JOB, job_Level, Job_xp, M_A, M_F, M_L, M_M, M_R) VALUES ('%s', '%s', %d, 1, 0, 0, 0, 0, 0, 0)", Player->getAccount().c_str(), Player->getName().c_str(), job_code);
					SQL::GetInstance()->Execute(szQuery);
				}
			}
			SQL::GetInstance()->LeaveSqlSection();
		}


		SQL::GetInstance()->EnterSqlSection();
		wsprintf(szQuery, "SELECT * FROM [JOBS].[dbo].[Jobs_Info] WHERE [ID]='%s'", Player->getAccount().c_str());
		if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch())
		{
			SQL::GetInstance()->GetDataValue(3, &Job);
			SQL::GetInstance()->GetDataValue(4, &VTNClvl);
			SQL::GetInstance()->GetDataValue(5, &exp);
			SQL::GetInstance()->GetDataValue(6, &m_a);
			SQL::GetInstance()->GetDataValue(7, &m_f);
			SQL::GetInstance()->GetDataValue(8, &m_l);
			SQL::GetInstance()->GetDataValue(9, &m_m);
			SQL::GetInstance()->GetDataValue(10, &m_r);

			bool hasMaterials = false;
			int chanceforja = 0;

			if (forgejob_code == 1)
			{
				switch (Job)
				{
				case 1: cm_a = c_all * 4; cm_f = c_all; cm_l = c_all; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "wr123"); wsprintf(Codname1, "Receita do Anel Thorn"); break;
				case 2: cm_a = c_all; cm_f = c_all * 4; cm_l = c_all; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "pr401"); wsprintf(Codname1, "Runa do Ferreiro - I"); break;
				case 3: cm_a = c_all; cm_f = c_all; cm_l = c_all * 4; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "pr404"); wsprintf(Codname1, "Runa do Lenhador - I"); break;
				case 4: cm_a = c_all; cm_f = c_all; cm_l = c_all; cm_m = c_all * 4; cm_r = c_all; wsprintf(CodItem1, "pr407"); wsprintf(Codname1, "Runa do Mineirador - I"); break;
				case 5: cm_a = c_all; cm_f = c_all; cm_l = c_all; cm_m = c_all; cm_r = c_all * 4; wsprintf(CodItem1, "pr410"); wsprintf(Codname1, "Runa do Artesão - I"); break;
				}
				chanceforja = (VTNClvl == 20) ? 55 : (VTNClvl >= 10 ? 60 : 70);
			}
			else if (forgejob_code == 2)
			{
				switch (Job)
				{
				case 1: cm_a = c_all * 8; cm_f = c_all; cm_l = c_all; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "wr124"); wsprintf(Codname1, "Receita do Amuleto Thorn"); break;
				case 2: cm_a = c_all; cm_f = c_all * 8; cm_l = c_all; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "pr402"); wsprintf(Codname1, "Runa do Ferreiro - II"); break;
				case 3: cm_a = c_all; cm_f = c_all; cm_l = c_all * 8; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "pr405"); wsprintf(Codname1, "Runa do Lenhador - II"); break;
				case 4: cm_a = c_all; cm_f = c_all; cm_l = c_all; cm_m = c_all * 8; cm_r = c_all; wsprintf(CodItem1, "pr408"); wsprintf(Codname1, "Runa do Mineirador - II"); break;
				case 5: cm_a = c_all; cm_f = c_all; cm_l = c_all; cm_m = c_all; cm_r = c_all * 8; wsprintf(CodItem1, "pr411"); wsprintf(Codname1, "Runa do Artesão - II"); break;
				}
				chanceforja = (VTNClvl == 20) ? 60 : (VTNClvl >= 5 ? 70 : 80);
			}
			else if (forgejob_code == 3)
			{
				switch (Job)
				{
				case 1: cm_a = c_all * 15; cm_f = c_all; cm_l = c_all; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "wr125"); wsprintf(Codname1, "Receita de Item Mortal"); break;
				case 2: cm_a = c_all; cm_f = c_all * 15; cm_l = c_all; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "pr403"); wsprintf(Codname1, "Runa do Ferreiro - Aprimorada"); break;
				case 3: cm_a = c_all; cm_f = c_all; cm_l = c_all * 15; cm_m = c_all; cm_r = c_all; wsprintf(CodItem1, "pr406"); wsprintf(Codname1, "Runa do Lenhador - Aprimorada"); break;
				case 4: cm_a = c_all; cm_f = c_all; cm_l = c_all; cm_m = c_all * 15; cm_r = c_all; wsprintf(CodItem1, "pr409"); wsprintf(Codname1, "Runa do Mineirador - Aprimorada"); break;
				case 5: cm_a = c_all; cm_f = c_all; cm_l = c_all; cm_m = c_all; cm_r = c_all * 15; wsprintf(CodItem1, "pr412"); wsprintf(Codname1, "Runa do Artesão - Aprimorada"); break;
				}
				chanceforja = (VTNClvl == 20) ? 70 : (VTNClvl >= 5 ? 80 : 90);
			}

			if (forgejob_code > 0) // Só continua se for uma ação de forja
			{
				if (m_a >= cm_a && m_f >= cm_f && m_l >= cm_l && m_m >= cm_m && m_r >= cm_r)
				{
					m_a -= cm_a; m_f -= cm_f; m_l -= cm_l; m_m -= cm_m; m_r -= cm_r;

					// CORRIGIDO: Atualiza todos os materiais em uma única query para garantir consistência.
					wsprintf(szQuery, "UPDATE [JOBS].[dbo].[Jobs_Info] SET M_A=%d, M_F=%d, M_L=%d, M_M=%d, M_R=%d WHERE [ID] = '%s'",
						m_a, m_f, m_l, m_m, m_r, Player->getAccount().c_str());

					if (SQL::GetInstance()->Execute(szQuery))
					{
						int sorteioforja = GetRandomPos(0, 100);
						// A chance na verdade é (100 - chanceforja). Ex: se chanceforja=70, sorteio tem que ser >= 70, então é 31% de chance.
						// Se a intenção era 70% de chance, a lógica deveria ser sorteioforja < chanceforja
						if (sorteioforja >= chanceforja) // Sucesso
						{
							if (srSetItemFromCode(lpsItem, CodItem1) == TRUE)
							{
								TRANS_ITEMINFO TransItemInfo;
								TransItemInfo.code = OpCode::OPCODE_PUTITEM;
								TransItemInfo.size = sizeof(TRANS_ITEMINFO);
								memcpy(&TransItemInfo.Item, &lpsItem->ItemInfo, sizeof(sITEMINFO));
								rsRegist_ItemSecCode(Player, &TransItemInfo, 1);
								rsAddInvenItem(Player, TransItemInfo.Item.CODE, TransItemInfo.Item.ItemHeader.Head, TransItemInfo.Item.ItemHeader.dwChkSum);
								if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransItemInfo, TransItemInfo.size, TRUE);
							}
							TRANS_CHATMESSAGE TransChatMessage;
							wsprintf(TransChatMessage.szMessage, "Você Forjou 1 %s.", Codname1);
							TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
							TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
							TransChatMessage.dwIP = 3;
							TransChatMessage.dwObjectSerial = 0;
							if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
						}
						else // Falha
						{
							TRANS_CHATMESSAGE TransChatMessage;
							wsprintf(TransChatMessage.szMessage, "Você Falhou no processo de Forja!");
							TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
							TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
							TransChatMessage.dwIP = 3;
							TransChatMessage.dwObjectSerial = 0;
							if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
						}
					}
				}
				else
				{
					TRANS_CHATMESSAGE TransChatMessage;
					wsprintf(TransChatMessage.szMessage, "Você não tem materiais suficientes para realizar a Forja!");
					TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
					TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
					TransChatMessage.dwIP = 3;
					TransChatMessage.dwObjectSerial = 0;
					if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
				}
			}
		}

		SQL::GetInstance()->LeaveSqlSection();
		JOBS::GetInstance()->SendJOBInfoToGame(Player);
		delete lpsItem;
	}
}


//ADICIONA EXPERIÊNCIA NA JOB
void JOBS::AddExpJOBS(rsPLAYINFO* Player, int valor)
{
	if (SQL::GetInstance()->IsConnected())
	{
		int JOBUser_Exp = 0;
		int JOB_LVL = 0;
		char szQuery[512];
		SQL::GetInstance()->EnterSqlSection();
		wsprintf(szQuery, "SELECT job_Level, Job_xp FROM [JOBS].[dbo].[Jobs_Info] WHERE [ID]='%s'", Player->getAccount().c_str());
		if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch())
		{
			SQL::GetInstance()->GetDataValue(1, &JOB_LVL);
			SQL::GetInstance()->GetDataValue(2, &JOBUser_Exp);

			if (JOB_LVL >= 20) {
				SQL::GetInstance()->LeaveSqlSection();
				return;
			}

			JOBUser_Exp += valor;

			if (JOBUser_Exp >= 999)
			{
				JOBUser_Exp -= 999;
				JOB_LVL++;
				if (JOB_LVL > 20) JOB_LVL = 20;

				TRANS_CHATMESSAGE	TransChatMessage;
				wsprintf(TransChatMessage.szMessage, "Parabéns você atingiu o nível %d em Especialização", JOB_LVL);
				TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
				TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
				TransChatMessage.dwIP = 3;
				TransChatMessage.dwObjectSerial = 0;
				if (Player->lpsmSock) Player->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);
			}

			wsprintf(szQuery, "UPDATE [JOBS].[dbo].[Jobs_Info] SET Job_xp=%d, Job_Level=%d WHERE[ID] = '%s'", JOBUser_Exp, JOB_LVL, Player->getAccount().c_str());
			SQL::GetInstance()->Execute(szQuery);
		}
		SQL::GetInstance()->LeaveSqlSection();
	}
}

//ADICIONA MINERIOS
void JOBS::AddminJOBS(rsPLAYINFO* Player, int valor, int type)
{
	if (SQL::GetInstance()->IsConnected())
	{
		char* ColunaDB = NULL;
		switch (type)
		{
		case 1: ColunaDB = "M_A"; break;
		case 2: ColunaDB = "M_F"; break;
		case 3: ColunaDB = "M_L"; break;
		case 4: ColunaDB = "M_M"; break;
		case 5: ColunaDB = "M_R"; break;
		}

		if (ColunaDB) {
			char szQuery[512];
			SQL::GetInstance()->EnterSqlSection();
			wsprintf(szQuery, "UPDATE [JOBS].[dbo].[Jobs_Info] SET %s = %s + %d WHERE [ID] = '%s'", ColunaDB, ColunaDB, valor, Player->getAccount().c_str());
			SQL::GetInstance()->Execute(szQuery);
			SQL::GetInstance()->LeaveSqlSection();
		}
	}
}

void JOBS::MonsterFarm(rsPLAYINFO* lprsPlayInfo, smCHAR* lpChar)
{
	int LVLJOB = 0;
	int Job = 0;
	char szQuery[512];

	// NOTA DE PERFORMANCE: Fazer uma query ao DB a cada monstro morto pode causar muito lag.
	// O ideal seria carregar essa informação na memória quando o jogador loga e salvar periodicamente.
	SQL::GetInstance()->EnterSqlSection();
	wsprintf(szQuery, "SELECT JOB, job_Level FROM [JOBS].[dbo].[Jobs_Info] WHERE [ID]='%s'", lprsPlayInfo->getAccount().c_str());
	if (SQL::GetInstance()->Execute(szQuery) && SQL::GetInstance()->Fetch())
	{
		SQL::GetInstance()->GetDataValue(1, &Job);
		SQL::GetInstance()->GetDataValue(2, &LVLJOB);
	}
	SQL::GetInstance()->LeaveSqlSection();

	if (Job == 0) return; // Se não tem job, não ganha nada.

	int Chancedrop = GetRandomPos(1, 100);
	int ChanceBase = (LVLJOB >= 5) ? 45 : 20;
	int ExpGain = 0;
	int MinGain = 0;

	// NOTA DE PERFORMANCE: Uma estrutura de dados como 'std::map' seria muito mais rápida
	// do que múltiplos 'strcmp' para encontrar o monstro.
	if (strcmp(lpChar->smCharInfo.szName, "Patrulheiro do Mal") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Cavaleiro Cíclope") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Centauro-S") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Titã") == 0)
	{
		ExpGain = 1;
		if (Chancedrop <= ChanceBase) MinGain = 1;
	}
	else if (strcmp(lpChar->smCharInfo.szName, "Flamo") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Igniculus") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Arqueiro de Lava") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Armadura de Lava") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Insec") == 0)
	{
		ExpGain = 1;
		if (Chancedrop <= ChanceBase) MinGain = 2;
	}
	else if (strcmp(lpChar->smCharInfo.szName, "Odin") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Sion") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Phantom") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Kraken") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Plank") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Kripto") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Azurite") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Oblivion") == 0 ||
		strcmp(lpChar->smCharInfo.szName, "Madalena") == 0)
	{
		ExpGain = 2;
		if (Chancedrop <= ChanceBase) MinGain = 2;
	}
	else if (strcmp(lpChar->smCharInfo.szName, "Evento Forja") == 0)
	{
		ExpGain = 5;
		if (Chancedrop <= ChanceBase) MinGain = 1;
	}

	if (ExpGain > 0)
	{
		AddExpJOBS(lprsPlayInfo, ExpGain);
	}
	if (MinGain > 0)
	{
		AddminJOBS(lprsPlayInfo, MinGain, Job);
	}

	if (ExpGain > 0 || MinGain > 0)
	{
		// NOTA DE PERFORMANCE: A mesma questão da query acima se aplica aqui.
		// Chamar essa função a cada monstro vai gerar muito tráfego de rede e queries.
		SendJOBInfoToGame(lprsPlayInfo);
	}
}