#pragma once
#include "UILinker.h"
#include "..\\..\\Shared\\ChangeClass.h"

class cChangeClass
{
public:

	static cChangeClass * GetInstance() { static cChangeClass instance; return &instance; };
	~cChangeClass();

	void Open()
	{
		pWindow1->show();
	};
	void Close()
	{
		pWindow1->hide();
	};
	void Init();
	void Draw();
	void BuildImages();

	bool isOpen() { return ((pWindow1 && pWindow1->isVisible()) ? true : false); }
	bool OnMouseClick(bool flag = false);
	void Change();

	enum
	{

		CHECKBOXID_FS = 1,
		CHECKBOXID_MS = 2,
		CHECKBOXID_AS = 3,
		CHECKBOXID_PS = 4,
		CHECKBOXID_ATA = 5,
		CHECKBOXID_KS = 6,
		CHECKBOXID_MGS = 7,
		CHECKBOXID_PRS = 8,
		CHECKBOXID_ASS = 9,
		CHECKBOXID_SHM = 10,
		CHECKBOXID_GUE = 11,

		WindowMain,
		ChangeClass,
		PriceCoins,
		CLOSE,
		Text,
	};

private:
	UIWindow* pWindow1;
	int BaseX, BaseY;
	char Nick[32];
};
#define ChangeClassHandler cChangeClass::GetInstance()
