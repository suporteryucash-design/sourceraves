#pragma once

class cModHandler
{
public:
	static cModHandler* getInstance() { static cModHandler instance; return &instance; };


	void InsertDB(char * playerName, int IdMod = 1);
	void DeleteDB(char* playerName);
	void IsMod(rsPLAYINFO* lpPlayInfo);

	bool returnMod(rsPLAYINFO* lpPlayInfo);

	void ModOn(rsPLAYINFO* lpPlayInfo);

	int IdMod;

};


#define MODHANDLER cModHandler::getInstance()