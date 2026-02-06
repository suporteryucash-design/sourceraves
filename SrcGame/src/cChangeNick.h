#pragma once

#include "UILinker.h"
#include "..\\..\\Shared\\ChangeNick.h"

class cChangeNick
{
public:

	static cChangeNick * GetInstance() { static cChangeNick instance; return &instance; };
	~cChangeNick();

	void Open()
	{ 
		pWindow1->show();
		auto Nick = pWindow1->GetElement<UIInput>(NickName);
		Nick->setText("");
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
	bool OnKeyChar(char Code);
	enum
	{
		WindowMain,
		ChangeNick,
		CanChangeNick,
		PriceCoins,
		CLOSE,
		Text,
		NickName,
	};

private:
	UIWindow* pWindow1;
	int BaseX, BaseY;
	char Nick[32];
};

#define ChangeNickHandler cChangeNick::GetInstance()

