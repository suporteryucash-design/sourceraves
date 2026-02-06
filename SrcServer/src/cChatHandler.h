#pragma once

class cChatHandler
{
public:
	static cChatHandler* getInstance() { static cChatHandler instance; return &instance; };


	void InsertBan(rsPLAYINFO* lpPlayInfo, int Tempo = 60);
	void DeleteBan(rsPLAYINFO* lpPlayInfo);
	bool BanChat(rsPLAYINFO* lpPlayInfo);

	bool FilterChat(char* szChatCommand);
};

#define ChatHandler cChatHandler::getInstance()
