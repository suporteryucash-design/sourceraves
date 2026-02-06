#pragma once

// Estrutura para descrever um nível de upgrade por Coin (Chance e Preço)
struct sCOIN_UPGRADE_LEVEL
{
	int ExtraChance;
	int CoinPrice;
};

struct RecipeItem
{
	char ItemCode[32];
	DWORD Code, Head, ChkSum;
};

struct PacketOpenManufactureWindow
{
	int size, code;
};

struct PacketGetRecipe
{
	int size, code;

	char RecipeCode[32];
};

struct PacketRecipeInfo
{
	int size, code;

	int Chance;
	char StoneCode[6][32];
	sITEMINFO ResultItem[11];
	int Count;
	int Price;

	// Níveis de Upgrade por Coin (Fixo para 3 níveis) - Adicionado
	sCOIN_UPGRADE_LEVEL CoinUpgrades[3];
};

struct PacketManufactureRecipe
{
	int size, code;

	RecipeItem Recipe;
	RecipeItem Runes[6];

	// Nível de upgrade escolhido pelo jogador - Adicionado
	int UpgradeLevel;
};

class CManufactureHandler
{
public:
	static CManufactureHandler* getInstance() { static CManufactureHandler instance; return &instance; };

	void CManufactureHandler::SendOpenManufactureWindow(rsPLAYINFO* lpPlayInfo);
	void CManufactureHandler::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketGetRecipe* psPacket);
	void CManufactureHandler::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketManufactureRecipe* psPacket);
};

#define CRAFTHANDLER CManufactureHandler::getInstance()