#pragma once



struct sEventMonsterInfo
{
	int HourStart;
	int MinuteStart;
	int Field;
	char Monster[32];
	int Quantidade;
	int Duration;
	char MsgEvent[256];
};


class cEventMonsterHandler
{
public:
	static cEventMonsterHandler* getInstance() { static  cEventMonsterHandler instance; return &instance; };

	std::vector<sEventMonsterInfo>			m_vEventMonsterInfo;	//Informações do evento //SQL

	void Init();
	void Main();

};

#define EVENTMONSTERHANDLER cEventMonsterHandler::getInstance()