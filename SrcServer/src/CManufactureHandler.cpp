#include "sinbaram/sinLinkHeader.h"
#include "CManufactureHandler.h"
#include "Database/Database.h"
#include "Server/onserver.h"
#include "CRelicHandler.h"
#include "CoinShop.h" //

extern int srSetItemFromCode(psITEM* lpsItem, char* szCoed);
extern cCOINSHOP cCoinShop; //

void CManufactureHandler::SendOpenManufactureWindow(rsPLAYINFO* lpPlayInfo)
{
	if (!lpPlayInfo->lpsmSock)
		return;

	PacketOpenManufactureWindow sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_OPEN_MANUFACTURE;
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

void CManufactureHandler::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketGetRecipe* psPacket)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);
	PacketRecipeInfo sPacket = {};

	sPacket.code = OpCode::OPCODE_GET_RECIPE;
	sPacket.size = sizeof(sPacket);

	int index = 1;
	char ItemCode[12][32];


	psITEM psItem;

	if (db->Open())
	{
		// QUERY ATUALIZADA: Adicionado 6 novos campos para os 3 níveis de upgrade
		if (db->Prepare("SELECT  Slot1, Slot2, Slot3, Slot4, Slot5, Slot6, cItem1, cItem2, cItem3, cItem4, cItem5, cItem6, cItem7, cItem8, cItem9, cItem10, cItem11, Chance, Price, ExtraChance1, CoinPrice1, ExtraChance2, CoinPrice2, ExtraChance3, CoinPrice3 FROM CraftRecipe Where RecipeCode = ?"))
		{
			db->BindInputParameter(psPacket->RecipeCode, 1, PARAMTYPE_String);

			if (db->Execute())
			{

				if (!sPacket.StoneCode[0][0])
				{
					// MAPEAMENTO DAS RUNAS (Slots 1 a 6) - Index 1 a 6
					for (int i = 0; i < 6; i++)
						db->GetData(sPacket.StoneCode[i], 32, i + index, PARAMTYPE_String);

					index += 6; // index agora é 7

					// MAPEAMENTO DOS ITENS DE RESULTADO (cItem 1 a 11) - Index 7 a 17
					for (int i = 0; i < 11; i++)
					{
						db->GetData(ItemCode[i], 32, i + index, PARAMTYPE_String);

						if (srSetItemFromCode(&psItem, ItemCode[i]))
						{
							memcpy(&sPacket.ResultItem[sPacket.Count++], &psItem.ItemInfo, sizeof(sITEMINFO));
						}
					}

					index += 11; // index agora é 18

					// MAPEAMENTO DA CHANCE (Chance) - Index 18
					db->GetData(&sPacket.Chance, 4, index, PARAMTYPE_Integer);

					index += 1; // index agora é 19

					// MAPEAMENTO DO PREÇO (Price) - Index 19
					db->GetData(&sPacket.Price, 4, index, PARAMTYPE_Integer);

					index += 1; // index agora é 20

					// MAPEAMENTO DOS 3 NÍVEIS DE UPGRADE (ExtraChance1... CoinPrice3) - Index 20 a 25
					db->GetData(&sPacket.CoinUpgrades[0].ExtraChance, 4, index++, PARAMTYPE_Integer);
					db->GetData(&sPacket.CoinUpgrades[0].CoinPrice, 4, index++, PARAMTYPE_Integer);

					db->GetData(&sPacket.CoinUpgrades[1].ExtraChance, 4, index++, PARAMTYPE_Integer);
					db->GetData(&sPacket.CoinUpgrades[1].CoinPrice, 4, index++, PARAMTYPE_Integer);

					db->GetData(&sPacket.CoinUpgrades[2].ExtraChance, 4, index++, PARAMTYPE_Integer);
					db->GetData(&sPacket.CoinUpgrades[2].CoinPrice, 4, index++, PARAMTYPE_Integer);
				}

			}
		}
		db->Close();
	}

	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

extern int rsDeleteInvenItem(rsPLAYINFO* lpPlayInfo, DWORD dwCode, DWORD dwHead, DWORD dwChkSum);
extern int SendQuickMessage2(rsPLAYINFO* lpPlayInfo, char* szMessage);
extern int CreateCommandItem(rsPLAYINFO* lpPlayInfo, rsPLAYINFO* lpPlayInfo2, char* szItem);
extern int spJobCode;
extern int SendToAll(char* Buff, int Size);
int RecordLog(char* lpLogName, char* lpBuff);
extern char* FormatString(char* fmt, ...);
void CManufactureHandler::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketManufactureRecipe* psPacket)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	char StoneCode[6][32] = {};
	char ItemCode[12][32] = {};
	int Chance = 0;
	int Price = 0;
	int ExtraChance[3] = { 0, 0, 0 };
	int CoinPrice[3] = { 0, 0, 0 };
	int Count = 0;

	int index = 1;
	vector<string> vItemCodes;

	if (db->Open())
	{
		// QUERY ATUALIZADA: Adicionado 6 novos campos para os 3 níveis de upgrade
		if (db->Prepare("SELECT  Slot1, Slot2, Slot3, Slot4, Slot5, Slot6, cItem1, cItem2, cItem3, cItem4, cItem5, cItem6, cItem7, cItem8, cItem9, cItem10, cItem11, Chance, Price, ExtraChance1, CoinPrice1, ExtraChance2, CoinPrice2, ExtraChance3, CoinPrice3 FROM CraftRecipe Where RecipeCode = ?"))
		{
			db->BindInputParameter(psPacket->Recipe.ItemCode, 1, PARAMTYPE_String);

			if (db->Execute())
			{
				if (!StoneCode[0][0])
				{
					for (int i = 0; i < 6; i++)
					{
						db->GetData(StoneCode[i], 32, i + index, PARAMTYPE_String);
					}

					index += 6;

					for (int i = 0; i < 11; i++)
					{
						db->GetData(ItemCode[i], 32, i + index, PARAMTYPE_String);

						if (strlen(ItemCode[i]) > 3)
							vItemCodes.push_back(ItemCode[i]);
					}

					index += 11;

					db->GetData(&Chance, 4, index, PARAMTYPE_Integer);

					index += 1;

					db->GetData(&Price, 4, index, PARAMTYPE_Integer);

					index += 1;

					// MAPEAMENTO DOS 3 NÍVEIS DE UPGRADE
					db->GetData(&ExtraChance[0], 4, index++, PARAMTYPE_Integer);
					db->GetData(&CoinPrice[0], 4, index++, PARAMTYPE_Integer);

					db->GetData(&ExtraChance[1], 4, index++, PARAMTYPE_Integer);
					db->GetData(&CoinPrice[1], 4, index++, PARAMTYPE_Integer);

					db->GetData(&ExtraChance[2], 4, index++, PARAMTYPE_Integer);
					db->GetData(&CoinPrice[2], 4, index++, PARAMTYPE_Integer);
				}

			}
		}
		db->Close();
	}

	// ----------------------------------------------------
	// --- INÍCIO DAS VALIDAÇÕES (antes de deletar itens) ---
	// ----------------------------------------------------

	// 1. VALIDAÇÃO DE GOLD
	if (Price > lpPlayInfo->ServerMoney)
	{
		SendQuickMessage2(lpPlayInfo, "Você não tem gold suficiente.");
		return;
	}

	// 2. VALIDAÇÃO DE RUNAS (Corretas)
	for (int i = 0; i < 6; i++)
	{
		if (lstrcmpi(StoneCode[i], psPacket->Runes[i].ItemCode))
		{
			SendQuickMessage2(lpPlayInfo, "Runas incorretas.");
			return;
		}
	}

	// 3. VALIDAÇÃO E UPGRADE DE CHANCE POR COINS
	int SelectedLevel = psPacket->UpgradeLevel;
	int iExtraChance = 0;
	int iCoinPrice = 0;

	if (SelectedLevel >= 1 && SelectedLevel <= 3)
	{
		int idx = SelectedLevel - 1;
		iExtraChance = ExtraChance[idx];
		iCoinPrice = CoinPrice[idx];

		if (iCoinPrice > 0 && iExtraChance > 0)
		{
			// VALIDAÇÃO: Jogador tem os coins necessários?
			if (cCoinShop.GetPlayerCoin(lpPlayInfo) >= iCoinPrice)
			{
				// A chance é calculada agora, mas o pagamento é feito depois.
				Chance += iExtraChance;
				if (Chance > 100)
				{
					Chance = 100;
				}
			}
			else
			{
				SendQuickMessage2(lpPlayInfo, FormatString("Coins insuficientes. Necessário: %d Coins (Nível %d).", iCoinPrice, SelectedLevel));
				return;
			}
		}
		else if (SelectedLevel != 0)
		{
			SendQuickMessage2(lpPlayInfo, "Nível de upgrade por Coin inválido ou não configurado para esta receita.");
			return;
		}
	}
	else if (SelectedLevel != 0)
	{
		SendQuickMessage2(lpPlayInfo, "Nível de upgrade por Coin inválido.");
		return;
	}

	// --------------------------------------------------------
	// --- FIM DAS VALIDAÇÕES / INÍCIO DA EXCLUSÃO DE RECURSOS ---
	// --------------------------------------------------------

	// 4. SUBTRAI O GOLD
	lpPlayInfo->SubServerMoney(Price);

	// 5. SUBTRAI A RECEITA
	if (rsDeleteInvenItem(lpPlayInfo, psPacket->Recipe.Code, psPacket->Recipe.Head, psPacket->Recipe.ChkSum) < 0)
	{
		SendQuickMessage2(lpPlayInfo, "Falha ao deletar a receita.");
		RecordLog("Craft", FormatString("%s Falha CRITICA ao deletar a receita!", lpPlayInfo->getName().c_str()));
		return;
	}

	// 6. SUBTRAI AS RUNAS
	for (int i = 0; i < 6; i++)
	{
		if (!psPacket->Runes[i].Code)
			break;

		if (rsDeleteInvenItem(lpPlayInfo, psPacket->Runes[i].Code, psPacket->Runes[i].Head, psPacket->Runes[i].ChkSum) < 0)
		{
			SendQuickMessage2(lpPlayInfo, "Falha ao deletar runas. Craft cancelado.");
			RecordLog("Craft", FormatString("%s Falha ao deletar runas!", lpPlayInfo->getName().c_str()));
			return;
		}
	}

	// 7. SUBTRAI OS COINS (Pagamento)
	if (iCoinPrice > 0)
	{
		cCoinShop.AddPlayerCoin(lpPlayInfo, -iCoinPrice);
		RecordLog("Craft", FormatString("%s PAGAMENTO COINS: %d Coins (Nivel %d) para %d%% extra. Chance Final: %d%%", lpPlayInfo->getName().c_str(), iCoinPrice, SelectedLevel, iExtraChance, Chance));
		SendQuickMessage2(lpPlayInfo, FormatString("Chance de sucesso aumentada em %d%%. Custo: %d Coins.", iExtraChance, iCoinPrice));
	}

	// ----------------------------------------------------
	// --- EXECUÇÃO DO CRAFT COM A CHANCE FINAL ---
	// ----------------------------------------------------
	if (Chance < 100)
	{
		if ((rand() % 100) > Chance)
		{
			SendQuickMessage2(lpPlayInfo, "O Craft falhou, tente novamente!");
			RecordLog("Craft", FormatString("%s O Craft falhou!", lpPlayInfo->getName().c_str()));
			return;
		}
	}

	psITEM psItem;
	if (srSetItemFromCode(&psItem, psPacket->Recipe.ItemCode))
	{
		TRANS_CHATMESSAGE sPacket;
		sPacket.code = OpCode::OPCODE_WHISPERMESSAGE;
		wsprintf(sPacket.szMessage, "Craft: [ %s ] craftou com sucesso [ %s ]!", lpPlayInfo->getName().c_str(), psItem.ItemInfo.ItemName);
		sPacket.size = lstrlen(sPacket.szMessage) + 32;
		sPacket.dwIP = 17;
		sPacket.dwObjectSerial = 0;
		SendToAll((char*)&sPacket, sPacket.size);

		RecordLog("Craft", sPacket.szMessage);
	}

	if (vItemCodes.size())
	{
		int rnd = (rand() % vItemCodes.size());
		char temp[32];
		lstrcpy(temp, vItemCodes[rnd].c_str());

		CreateCommandItem(lpPlayInfo, lpPlayInfo, temp);

		SendQuickMessage2(lpPlayInfo, "Craft bem sucedido, parabéns!");
	}
}