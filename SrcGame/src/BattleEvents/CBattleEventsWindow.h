#pragma once

#include "..\\UILinker.h"

#define BattleEventWindow (CBattleEventsWindow::GetInstance())



class CBattleEventsWindow
{
public:	
	CBattleEventsWindow();
	~CBattleEventsWindow();

	static CBattleEventsWindow* GetInstance();

	void Init();
	void Draw();
	bool OnMouseClick(bool flag);
	void OnMouseMove();
	void OnMouseScroll(int zDelta);
	void Resize();
	void Open();
	void Close();
	void Accept();

	bool isOpen() { return ((m_pWindow && m_pWindow->isVisible()) ? true : false); }

	enum OBJID
	{
		OBJID_None,
		OBJID_ONBox,
		OBJID_OFFBox,
		OBJID_Main,
		OBJID_Close,
		OBJID_Accept,
	};

private:
	UIWindow* m_pWindow;

	void BuildMainWindow();
};

