#pragma once
#include "UILinker.h"



class LoteriaCoins
{
public:
	static LoteriaCoins * GetInstance() { static LoteriaCoins instance; return &instance; };
	~LoteriaCoins();

	void Open() { return pWindow1->show(); };
	void Close() { return pWindow1->hide(); };
	void ConfirmEnterLottery();
	void RecvConfirm();
	void Init();
	void Draw();
	bool isOpen() { return ((pWindow1 && pWindow1->isVisible()) ? true : false); }

	void BuildImages();
	bool OnMouseClick(bool flag = false);
	

private:
	UIWindow* pWindow1;
	int BaseX, BaseY;
};

#define Loteria LoteriaCoins::GetInstance()