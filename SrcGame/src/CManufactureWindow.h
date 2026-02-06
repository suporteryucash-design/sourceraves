#pragma once

#include "UILinker.h"
#include "UICheckbox.h" 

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

	// Níveis de Upgrade por Coin (Fixo para 3 níveis)
	sCOIN_UPGRADE_LEVEL CoinUpgrades[3];
};

struct PacketManufactureRecipe
{
	int size, code;

	RecipeItem Recipe;
	RecipeItem Runes[6];

	// Nível de upgrade escolhido (1, 2, 3 ou 0)
	int UpgradeLevel;
};

enum CraftObjects
{
	Craft_Receita = 1,
	Craft_ReviewItens = 2,
	Craft_ChanceCraftar = 3,
	Craft_Preco = 4,
	Craft_Slots = 0x100,
};

class CManufactureWindow
{
public:
	static CManufactureWindow* getInstance();

	void Init();
	void Render();

	void Resize();

	bool isOpen() { if (pWindow1) return pWindow1->isVisible(); else return false; }

	bool OnMouseClick(bool Type);
	void MouseWheel(short zDelta); // Do passo anterior
	void OnMouseMove();

	void HandlePacket(PacketOpenManufactureWindow* psPacket);
	void HandlePacket(PacketRecipeInfo* psPacket);

protected:
	void BuildWindow1();

	void Close();
	void Help();

	void OnCraftButtonClick();
	void OnFrameHover(UIItemFrame* pItemFrame, sITEM* pItem);
	void OnMainFrameHover(UIItemFrame* pItemFrame, sITEM* pItem);
	void OnPutRecipe(UIItemFrame* pItemFrame);
	void OnPreviewHover(sITEM* pItem);
	void OnPickRecipe();

	void ResetRuneFrames();

	// --- NOVAS FUNÇÕES DE DESENHO (Caminho 2) ---
	void DrawCustomUI(int BaseX, int BaseY);
	void DrawPopupButton(int BaseX, int BaseY);
	void DrawPopup(int BaseX, int BaseY);
	bool OnMouseClickCustomUI(int BaseX, int BaseY);

	// --- NOVA FUNÇÃO DE ATUALIZAÇÃO (Caminho 2) ---
	void UpdateChanceText();

private:
	UIWindow* pWindow1;
	char StoneCode[6][32];

	vector<sITEM*> vResultItems;

	int Price;

	sCOIN_UPGRADE_LEVEL vCoinUpgrades[3];

	int BaseChance = 0;

	int SelectedUpgradeLevel = 0;

	bool bUpgradePopupOpen = false;

	bool bHasUpgradesAvailable = false;

	RECT rMainUpgradeButton;
	RECT rPopupRect;
	RECT rPopupCloseButton;
	RECT rPopupCheckbox[3];

	// --- INÍCIO DA NOVA MUDANÇA (Ícone) ---
	int MatCoinIcon; // Variável para guardar a textura do coin.png
	// --- FIM DA NOVA MUDANÇA ---
};

#define	CRAFTWINDOW CManufactureWindow::getInstance()