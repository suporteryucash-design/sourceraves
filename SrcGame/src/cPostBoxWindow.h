#pragma once

#include "UILinker.h"
#include "..\\..\\Shared\\PostBox.h"

enum PostBoxrID
{
	POST_WINDOWN = 0,
	POST_CLOSE,
	POST_DISTRIBUIDOR,
	POST_ENVIARITEM,
	BNT_ENVIAR,
	PUTITEM,
	BOXNICKNAME,
	CHECKPOSTBOX,
	PRICEGOLD,
};


class cPostBox
{
public:
	static cPostBox * getInstance() { static cPostBox instance; return &instance; };

	~cPostBox();

	void Init();
	void Draw();
	void Open() {
		pWindow1->show();
		auto Nick = pWindow1->GetElement<UIInput>(BOXNICKNAME);
		Nick->setText("");
	};
	void Close()
	{
		pWindow1->hide();
		auto pMainFrame = pWindow1->GetElement<UIItemFrame>(PUTITEM);
		if (pMainFrame)
		{
			if (pMainFrame->getItem()->Flag)
			{
				pMainFrame->pickItem(&MouseItem);
				cInvenTory.AutoSetInvenItem(&MouseItem);
			}
		}
	};

	bool isOpen() { return ((pWindow1 && pWindow1->isVisible()) ? true : false); }

	void BuildImages();
	void SendItem();
	bool OnMouseClick(bool flag = false);
	bool OnKeyChar(char Code);

	void RecvPostBoxFromServer(smTRANS_COMMAND * lpTransCommand) { isTrue = lpTransCommand->WParam; }
	void CheckPostBox();
	void OpenDistribuidor();
private:
	UIWindow* pWindow1;

	sITEM scItem;
	sITEM scStone;
	int isTrue;
};


#define POSTBOXWINDOW cPostBox::getInstance()
