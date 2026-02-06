#include "Roulette.h"           
#include "Database/Database.h" 
#include "Server/onserver.h"   
#include "SocketServer/smwsock.h" 

// Funções externas
extern int CreateCommandItem(rsPLAYINFO* lpPlayInfo, rsPLAYINFO* lpPlayInfo2, char* szItem);
extern int	rsSendServerChatMessageToUser(rsPLAYINFO* lpPlayInfo, int Color, char* msg, ...);
extern char* FormatString(char* fmt, ...);

// --- Início da Definição do Singleton ---
cRouletteHandler* pcRouletteHandler = nullptr;
cRouletteHandler* cRouletteHandler::getInstance()
{
	if (!pcRouletteHandler)
		pcRouletteHandler = new cRouletteHandler();
	return pcRouletteHandler;
}
// --- Fim da Definição do Singleton ---

void cRouletteHandler::Roul_Open(rsPLAYINFO* Player)
{
	printf("DEBUG: Roul_Open chamado para %s\n", Player->getName().c_str());

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (!db) return;

	if (db->Open())
	{
		char szQuery[512];
		int PlayerPoint = 0; // Variável temporária para ler as fichas
		char playerName[32];
		lstrcpy(playerName, Player->getName().c_str());

		// 1. PRIMEIRO: Buscar os pontos (fichas) do jogador no DB
		wsprintf(szQuery, "SELECT Point FROM [cServer].[dbo].[Roulette_Point] WHERE Character=?");
		if (db->Prepare(szQuery))
		{
			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			if (db->Execute(false))
			{
				if (db->NextRow())
				{
					db->GetData(&PlayerPoint, 4, 1, PARAMTYPE_Integer);
				}
			}
		}
		db->Close(); // Fechamos a conexão aqui

		// 2. ENVIA O PACOTE DE ABRIR JANELA
		//    (Não usamos Player->Coin, usamos a variável PlayerPoint que lemos do DB)
		smTRANS_COMMAND smPacket;
		smPacket.code = OPCODE_OPEN_ROULETTE_ITEM;
		smPacket.size = sizeof(smTRANS_COMMAND);
		smPacket.WParam = PlayerPoint; // Envia o número de fichas
		Player->lpsmSock->Send((char*)&smPacket, smPacket.size, TRUE);

		// 3. SEGUNDO: Enviar a lista de itens da roleta (agora com a janela já aberta)
		Roul_SendList(Player);
	}
}

void cRouletteHandler::Roul_SendList(rsPLAYINFO* Player)
{
	// Esta função agora SÓ envia a lista de itens.
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (!db) return;

	if (db->Open())
	{
		char szQuery[512];
		ROULETTE_ITEM packet;
		int i = 0;

		ZeroMemory(&packet, sizeof(ROULETTE_ITEM));
		packet.code = OPCODE_ROULETTE_ITEM;
		packet.size = sizeof(ROULETTE_ITEM);

		wsprintf(szQuery, "SELECT Id,ItemName,Code FROM [cServer].[dbo].[Roulette_List]");
		if (db->Prepare(szQuery))
		{
			if (db->Execute(false))
			{
				while (db->NextRow())
				{
					db->GetData(&packet.Id, 4, 1, PARAMTYPE_Integer);
					db->GetData(packet.Name, 32, 2, PARAMTYPE_String);
					db->GetData(packet.Code, 32, 3, PARAMTYPE_String); // Corrigido para varchar(32)
					packet.flag = 1;

					Player->lpsmSock->Send((char*)&packet, packet.size, TRUE);
					i++;
					if (i >= 100) break;
				}
			}
		}
		db->Close();
	}
}

void cRouletteHandler::Roul_SendRandomItem(rsPLAYINFO* Player)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (!db) return;

	if (db->Open())
	{
		char szQuery[512];
		char szName[32] = { 0 };
		char szCode[32] = { 0 };
		int itemChance = 0;
		int totalChance = 0; // O "peso" total de todos os itens

		// 1. Pega a SOMA de todas as chances da tabela
		wsprintf(szQuery, "SELECT SUM(Chance) FROM [cServer].[dbo].[Roulette_List] WHERE Chance > 0");
		if (db->Prepare(szQuery))
		{
			if (db->Execute(false))
			{
				if (db->NextRow())
				{
					db->GetData(&totalChance, 4, 1, PARAMTYPE_Integer);
				}
			}
		}

		// Se não houver itens com chance (totalChance = 0), saia.
		if (totalChance <= 0)
		{
			printf("DEBUG: Roleta ERRO! totalChance = 0. Não há itens para sortear.\n");
			rsSendServerChatMessageToUser(Player, 3, "Roleta> ERRO: Nenhum item disponível para sorteio.");
			db->Close();
			return;
		}

		// 2. Gera um "Sorteio" aleatório entre 0 e (totalChance - 1)
		int Roll = rand() % totalChance;
		printf("DEBUG: Sorteio iniciado. TotalChance=%d, Roll Sorteado=%d\n", totalChance, Roll);

		// 3. Itera pelos itens, subtraindo a chance até o "Roll" ser < 0
		wsprintf(szQuery, "SELECT ItemName, Code, Chance FROM [cServer].[dbo].[Roulette_List] WHERE Chance > 0 ORDER BY Id");
		if (db->Prepare(szQuery))
		{
			if (db->Execute(false))
			{
				while (db->NextRow())
				{
					db->GetData(szName, 32, 1, PARAMTYPE_String);
					db->GetData(szCode, 32, 2, PARAMTYPE_String);
					db->GetData(&itemChance, 4, 3, PARAMTYPE_Integer);

					// Subtrai a chance deste item do "sorteio"
					Roll -= itemChance;

					// Este é o item vencedor?
					if (Roll < 0)
					{
						printf("DEBUG: Item Sorteado! Nome=[%s], Code=[%s], Chance=[%d]\n", szName, szCode, itemChance);
						rsSendServerChatMessageToUser(Player, 3, "Roleta> Você ganhou %s", szName);

						printf("DEBUG: Executando CreateCommandItem com o código puro: [%s]\n", szCode);
						CreateCommandItem(Player, Player, szCode);

						break; // Sai do loop (já encontramos o vencedor)
					}
					// Se não, o loop continua e o 'Roll' continua sendo subtraído...
				}
			}
		}
	}
	db->Close();
}

void cRouletteHandler::Roul_RecvRequest(rsPLAYINFO* Player, smTRANS_COMMAND* packet)
{
	// Esta função é chamada quando o jogador clica em "Girar"
	// Esta parte está correta para usar "Point"

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	if (!db) return;

	if (db->Open())
	{
		char szQuery[512];
		int Point = 0;

		char playerName[32];
		lstrcpy(playerName, Player->getName().c_str());

		// 1. Verifica se o jogador tem fichas
		wsprintf(szQuery, "SELECT Point FROM [cServer].[dbo].[Roulette_Point] WHERE Character=?");
		if (db->Prepare(szQuery))
		{
			db->BindInputParameter(playerName, 1, PARAMTYPE_String);
			if (db->Execute(false))
			{
				if (db->NextRow())
				{
					db->GetData(&Point, 4, 1, PARAMTYPE_Integer);

					// 2. Se tiver, debita 1 ficha e sorteia o item
					if (Point >= 1)
					{
						wsprintf(szQuery, "UPDATE [cServer].[dbo].[Roulette_Point] SET Point=Point-1 WHERE [Character]=?");
						if (db->Prepare(szQuery))
						{
							db->BindInputParameter(playerName, 1, PARAMTYPE_String);
							db->Execute(false);
						}

						Roul_SendRandomItem(Player); // Sorteia e entrega o item
					}
					else
					{
						// 3. Se não tiver, avisa
						rsSendServerChatMessageToUser(Player, 3, "Roleta> Você não tem fichas suficientes.");
					}
				}
				else
				{
					// 3. Se não tiver registro, avisa
					rsSendServerChatMessageToUser(Player, 3, "Roleta> Você não tem fichas.");
				}
			}
		}
		db->Close();
	}
}