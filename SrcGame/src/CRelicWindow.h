#pragma once

#include "UILinker.h"

struct PacketRelicInfo
{
	int size, code;
	int bRelic[12];
};

class CRelicWindow
{
public:
	static CRelicWindow* getInstance();

	void Init();
	void Render();
	bool OnMouseClick(bool flag);
	void OnMouseMove();

	bool isOpen() { if (pWindow1) return pWindow1->isVisible(); else return false; }
	void Open();
	void Close();

	void HandlePacket(PacketRelicInfo* psPacket);

	bool GetRelic(int index) { return bRelic[index]; }

	bool RelicIsActivete(int Kind) { if (bRelic[Kind] == TRUE) return true;  return false; }

protected:
	void BuildWindow1();
	void Help();
	void UpdateRelicImages();
	void HoverRelic(int index);

private:
	UIWindow* pWindow1;
	int bRelic[12] = {};
};

#define RELICWINDOW CRelicWindow::getInstance()