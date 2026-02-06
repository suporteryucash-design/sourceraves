#pragma once


struct sBossStart
{
	int DayStart;
	int HourStart;
	int MinuteStart;
	int HourAlertaBoss;
	int MinuteAlertaBoss;
	int Type;
};

struct sBossInfo
{
	int Field;
	POINT3D cord;
	char Boss[32];
	char AuxMobs[32];
	char MsgStart5minBoss[256];
	char MsgStartBoss[256];
	int Type;
};

class cBossHandler
{
public:
	static cBossHandler* getInstance() { static  cBossHandler instance; return &instance; };

	void Init();
	void Main();

	bool returnStatus() { return StartBoss; };
private:
	std::vector<sBossStart>			m_vBossInfo;
	std::vector<sBossInfo>          vecBoss;
	bool StartBoss = false;
	int TypeEvent;
};

#define BOSSHANDLER cBossHandler::getInstance()
