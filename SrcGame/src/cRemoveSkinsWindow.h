#pragma once
#include "UILinker.h"

struct PacketSendRemoveSkin
{

	int size, code;

	int Coins;  bool SucessoCoins;

	sITEMINFO vInfoSkin;

};



class cRemoveSkins
{
public:

	static cRemoveSkins* GetInstance() { static cRemoveSkins instance; return &instance; };
	~cRemoveSkins();

	void Init();
	void Draw();
	void BuildImages();

	void Open() { pWindow1->show(); };
	void Close();
	bool isOpen() { if (pWindow1) return pWindow1->isVisible(); else return false; }
	bool OnMouseClick(bool Type);

	void Reset(PacketSendRemoveSkin* psPacket);
private:
	UIWindow* pWindow1;
	void OnPickRecipe();
	void OnButtonGetClick();

	int Coins;

	int PriceCoinsRemoveSkins = 3000;
	int PriceGoldRemoveSkins = 50000000;
};

#define	REMOVESKINWINDOW cRemoveSkins::GetInstance()
