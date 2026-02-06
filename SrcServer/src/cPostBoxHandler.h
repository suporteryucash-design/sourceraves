#pragma once

#include "..\\Shared\\PostBox.h"

class cPostBoxHandler
{
public:
	static cPostBoxHandler* getInstance();

	void SendOpenPostBox(rsPLAYINFO* lpPlayInfo);
	void HandlePacket(rsPLAYINFO* lpPlayInfo, PacketPostBox* psPacket);
	void GetPostBox(rsPLAYINFO * lpPlayInfo, PacketPostBox* psPacket);

private:

	int IsTrue;
};


#define POSTBOXHANDLER cPostBoxHandler::getInstance()

