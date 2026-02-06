#pragma once

#include "..\\Shared\\ChangeNick.h"

class cChangeNick
{
public:
	static cChangeNick * getInstance() { static cChangeNick instance; return &instance; };


	void OpenNpc(rsPLAYINFO* lpPlayInfo);
	void ChangeNick(rsPLAYINFO* lpPlayInfo, ChangeNickPlayer * psPacket);
	void DBS(rsPLAYINFO* lpPlayInfo, ChangeNickPlayer * psPacket);
	void DelDB(rsPLAYINFO* lpPlayInfo);
};

#define ChangeNickHandler cChangeNick::getInstance()