#pragma once
class cSorteio
{
public:
	static cSorteio * getInstance() { static cSorteio instance; return &instance; };

	void SendSorteio(rsPLAYINFO * lpPlayInfo);
	void OpenNpcSorteio(rsPLAYINFO* lpPlayInfo);
	void RecvGetItemKeys(rsPLAYINFO * lpPlayInfo);
	void AddKeys(rsPLAYINFO* lpPlayInfo, int DB = 0);
};

#define Sorteio cSorteio::getInstance()

